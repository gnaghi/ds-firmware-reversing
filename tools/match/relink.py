"""
Relink a program of the phase-1 reconstruction with the original linker (mwldarm) and compare the
images with the firmware parts, byte for byte.

The linker command file is generated from the Ghidra exports: EVERY function is placed explicitly with
`OBJECT(function, object)` at its firmware position (segment and order), which reproduces the
original placement, including the functions of one source file that the firmware put in different
segments (ARM7 WL hot paths in WRAM, boot_reset split over two autoloads). The linker regenerates the
veneers. Data sections follow per object, in the order of the objects' first function.

Symbols that no object defines yet (linker-made constants, firmware variables only declared
`extern`, a few runtime aliases) are recovered from the firmware through the relocations
(tools/match/fwsyms.py) and defined in the command file, in a block marked PROVISIONAL: each of them
is work left (a real definition in a unit, or the LCF expression of the SDK template).

ARM7 program (--program arm7):
  STATIC   0x037FA800  Part 2 image [0x037FA800, 0x03805398)
  WRAM     0x037F8000  autoload 1, image [0x03805398, 0x038057BC)
  HANDOVER 0x0380F600  autoload 2, image [0x038057BC, 0x038058B0)
  FINAL    0x0380F6F8  autoload 3, image [0x038058B0, 0x03805A8C), then the autoload table
  GUI      0x02300200  Part 4 (overlay)

Usage: python tools/match/relink.py --program arm7 [--rebuild]
Output: build/relink/<program>/ (objects, .lcf, .nef, .xMAP, images, link.log, report.txt)
"""
import argparse, glob, os, re, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools', 'progress'))
import check  # noqa: E402
import fwsyms  # noqa: E402
from link_audit import PROGRAMS, NM, units  # noqa: E402
import rename_legacy as rl  # noqa: E402

MWLD = check.SDKDIR + '/mwccarm/1.2/base/mwldarm.exe'
MWASM = check.SDKDIR + '/mwccarm/1.2/base/mwasmarm.exe'

SEGMENTS = {
    'arm7': [  # name, run address, part, image start, image end, kind
        ('STATIC', 0x037FA800, 'arm7boot', 0x037FA800, 0x03805398, 'static'),
        ('WRAM', 0x037F8000, 'arm7boot', 0x03805398, 0x038057BC, 'autoload'),
        ('HANDOVER', 0x0380F600, 'arm7boot', 0x038057BC, 0x038058B0, 'autoload'),
        ('FINAL', 0x0380F6F8, 'arm7boot', 0x038058B0, 0x03805A8C, 'autoload'),
        ('GUI', 0x02300200, 'arm7gui', 0x02300200, 0x02300200 + 55628, 'overlay'),
    ],
}


# Ghidra rows marked as veneers that are real functions of a library (shared by several callers)
NOT_VENEERS = {
    'arm7boot': {0x03801E50: 'PXI_Init'},     # Thumb stub of the firmware PXI library: ldr r3,=PXI_InitFifo; bx r3
}


def flat(src):
    rel = os.path.relpath(src, os.path.join(ROOT, 'src', 'match')).replace(os.sep, '/')
    return re.sub(r'[^A-Za-z0-9_]', '_', rel[:-2]) + '.o'


def obj_functions(obj, local=None):
    """Function symbols of an object; local=True/False keeps only static / global ones."""
    out = []
    r = subprocess.run([NM, obj], capture_output=True, text=True)
    for l in r.stdout.splitlines():
        p = l.split()
        if len(p) == 3 and p[1] in 'Tt?' and not p[2].startswith('$'):
            if local is None or (p[1] == 't') == local:
                out.append(p[2])
    return out


def text_runs(program, placed, objdir, rep):
    """Runs of consecutive functions of one object. Each function is placed with OBJECT(), except in
    the objects that define a static function whose name another object also uses (OBJECT() on such a
    name crashes mwldarm, ELF_ARM.c line 330): those objects are placed whole with `obj (.text)` at
    their run (they must then be contiguous, in object order)."""
    runs = []                                            # [seg, obj, [names]]
    for seg in [s[0] for s in SEGMENTS[program]]:
        for addr, name, o in placed[seg]:
            if runs and runs[-1][0] == seg and runs[-1][1] == o:
                runs[-1][2].append(name)
            else:
                runs.append([seg, o, [name]])
    statics = {}
    for o in {r[1] for r in runs}:
        for n in obj_functions(os.path.join(objdir, o), local=True):
            statics.setdefault(n, set()).add(o)
    whole = {o for n, objs in statics.items() if len(objs) > 1 for o in objs}
    count = {}
    for r in runs:
        count[r[1]] = count.get(r[1], 0) + 1
    for o in sorted(whole):
        if count.get(o, 0) > 1:
            rep.append(f'  {o}: placed whole but its functions are in {count[o]} separate runs')
    return runs, whole


def load_functions(part):
    """address -> (name, is_veneer) from the Ghidra export, plus the functions missing from Ghidra."""
    rows = {}
    for l in open(os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{part}.tsv'), encoding='utf-8', errors='replace'):
        c = l.rstrip('\n').split('\t')
        if len(c) >= 4:
            rows[int(c[0], 16)] = (c[1], c[1].startswith('thunk_') or (len(c) > 4 and c[4] == 'thunk'))
    for addr, (name, _) in rl.MISSING_IN_GHIDRA.get(part, {}).items():
        rows[addr] = (name, False)
    for addr, name in NOT_VENEERS.get(part, {}).items():
        rows[addr] = (name, False)
    return rows


def build_objects(program, objdir, rebuild, rep):
    """Compile the units (cached by modification time), assemble the .s units and copy the library
    objects of src/match/<part>/sdk/obj. Returns [(object path, part)]."""
    objects = []
    env = dict(os.environ, LM_LICENSE_FILE=check.win(check.SDKDIR + '/mwccarm/license.dat'))
    for part in PROGRAMS[program]:
        for src in units(part):
            o = os.path.join(objdir, flat(src))
            if rebuild or not os.path.exists(o) or os.path.getmtime(o) < os.path.getmtime(src):
                ok, log = check.compile_unit(part, src, o, thumb=os.path.basename(src) != 'crt0.c')
                if not ok:
                    rep.append(f'COMPILE-FAIL {src}: {log.strip().splitlines()[-1:]}')
                    continue
            objects.append((o, part))
        for asm in sorted(glob.glob(os.path.join(ROOT, 'src', 'match', part, '**', '*.s'), recursive=True)):
            o = os.path.join(objdir, flat(asm[:-2] + '.c'))
            if rebuild or not os.path.exists(o) or os.path.getmtime(o) < os.path.getmtime(asm):
                r = subprocess.run([check.win(MWASM), '-proc', 'arm4t' if part.startswith('arm7') else 'arm5TE',
                                    check.win(asm), '-o', check.win(o)], capture_output=True, text=True, env=env)
                if r.returncode:
                    rep.append(f'ASSEMBLE-FAIL {asm}: {(r.stdout + r.stderr).strip()[-200:]}')
                    continue
            objects.append((o, part))
        for lib in sorted(glob.glob(os.path.join(ROOT, 'src', 'match', part, 'sdk', 'obj', '*.o'))):
            o = os.path.join(objdir, os.path.basename(lib))
            shutil.copy2(lib, o)
            objects.append((o, part))
    return objects


def place(program, objects, funcs, rep):
    """Attribute every firmware function to the object that defines it. A name defined by several
    objects (static helpers such as WmspError) goes to the object of a neighbouring function."""
    defs = {}                                            # function -> [(object, part)]
    for o, part in objects:
        for n in obj_functions(o):
            defs.setdefault(n, []).append((os.path.basename(o), part))
    placed, where = {}, {}
    for seg, run, part, lo, hi, kind in SEGMENTS[program]:
        lst = []
        for addr in sorted(a for a in funcs[part] if lo <= a < hi):
            name, veneer = funcs[part][addr]
            if veneer:
                continue
            cands = sorted({c[0] for c in defs.get(name, [])})
            if not cands:
                rep.append(f'  no object defines {name} ({seg} 0x{addr:08X})')
                continue
            lst.append([addr, name, cands])
        for k, row in enumerate(lst):                    # ambiguous names: previous, else next neighbour
            if len(row[2]) == 1:
                continue
            near = [lst[j][2][0] for j in range(k - 1, -1, -1) if len(lst[j][2]) == 1][:1] +                    [lst[j][2][0] for j in range(k + 1, len(lst)) if len(lst[j][2]) == 1][:1]
            pick = next((o for o in near if o in row[2]), None)
            if pick is None:
                rep.append(f'  ambiguous {row[1]} ({seg} 0x{row[0]:08X}): {row[2]}')
                pick = row[2][0]
            row[2] = [pick]
        placed[seg] = [(addr, name, objs[0]) for addr, name, objs in lst]
        for addr, name, objs in lst:
            where[(part, name)] = addr
    return placed, where


def write_lcf(program, placed, provisional, path, objdir, rep):
    segs = SEGMENTS[program]
    first = segs[0][0]
    autoloads = [s for s in segs if s[5] == 'autoload']
    lcf = ['# Generated by tools/match/relink.py: every function at its firmware position.', 'MEMORY', '{']
    for seg, run, part, lo, hi, kind in segs:
        if kind == 'static':
            lcf.append(f'    {seg} (RWX) : ORIGIN = 0x{run:08X}, LENGTH = 0x0 > {seg.lower()}.sbin')
        elif kind == 'autoload':
            lcf.append(f'    {seg} (RWX) : ORIGIN = 0x{run:08X}, LENGTH = 0x0 >> {first.lower()}.sbin')
        else:
            lcf.append(f'    {seg} (RWXO) : ORIGIN = 0x{run:08X}, LENGTH = 0x0 > {seg.lower()}.sbin')
        if autoloads and seg == autoloads[-1][0]:
            lcf.append(f'    AUTOLOAD_INFO__ (RWX) : ORIGIN = 0, LENGTH = 0x0 >> {first.lower()}.sbin')
    lcf += ['}', '', 'SECTIONS', '{']
    runs, whole = text_runs(program, placed, objdir, rep)
    done = set()
    for seg, run, part, lo, hi, kind in segs:
        order = []
        for _, _, o in placed[seg]:
            if o not in order:
                order.append(o)
        lcf += [f'    .{seg}:', '    {', '        ALIGNALL(4); . = ALIGN(4);', f'        SDK_{seg}_START = .;']
        for i, (rseg, o, names) in enumerate(runs):
            if rseg != seg:
                continue
            if o in whole:
                if o not in done:
                    lcf.append(f'        {o} (.text)')
                    done.add(o)
            else:
                lcf += [f'        OBJECT({name}, {o})' for name in names]
        lcf.append('        . = ALIGN(4);')
        if kind == 'static':                             # exception tables, as the SDK template
            lcf += ['        * (.exception)', '        . = ALIGN(4);', '        SDK_STATIC_ETABLE_START = .;',
                    '        EXCEPTION', '        SDK_STATIC_ETABLE_END = .;', '        . = ALIGN(4);']
        for sect in ('.rodata', '.init', '.ctor', '.wram', '.sdata', '.data'):
            for o in order:
                lcf.append(f'        {o} ({sect})')
            lcf.append('        . = ALIGN(4);')
        lcf += [f'        SDK_{seg}_END = .;', f'    }} > {seg}',
                f'    .{seg}_bss:', '    {', '        ALIGNALL(4); . = ALIGN(4);', f'        SDK_{seg}_BSS_START = .;']
        for sect in ('.sbss', '.bss'):
            for o in order:
                lcf.append(f'        {o} ({sect})')
        lcf += ['        . = ALIGN(4);', f'        SDK_{seg}_BSS_END = .;', f'    }} >> {seg}']
        if autoloads and seg == autoloads[-1][0]:
            lcf += ['    .AUTOLOAD_INFO__:', '    {']
            for s in autoloads:
                lcf += [f'        WRITEW ADDR(.{s[0]});', f'        WRITEW SDK_{s[0]}_END - SDK_{s[0]}_START;',
                        f'        WRITEW SDK_{s[0]}_BSS_END - SDK_{s[0]}_BSS_START;']
            lcf += ['    } > AUTOLOAD_INFO__']
    if autoloads:                                        # as the SDK template: the table follows the autoload images
        size = ' + '.join(f'(SDK_{s[0]}_END - SDK_{s[0]}_START)' for s in autoloads)
        lcf += [f'    SDK_AUTOLOAD_START = SDK_{first}_END;',
                f'    SDK_AUTOLOAD_LIST = SDK_AUTOLOAD_START + {size};',
                f'    SDK_AUTOLOAD_LIST_END = SDK_AUTOLOAD_LIST + {12 * len(autoloads)};']
    if provisional:
        lcf.append('    # PROVISIONAL: values read from the firmware (tools/match/fwsyms.py), to be replaced by real definitions')
        for name, expr, why in provisional:
            lcf.append(f'    {name} = {expr};    # {why}')
    lcf.append('}')
    open(path, 'w', newline='\n').write('\n'.join(lcf) + '\n')


def link(program, out, objects):
    for f in glob.glob(os.path.join(out, '*.sbin')):
        os.remove(f)
    cmd = [check.win(MWLD), '-proc', 'arm7tdmi' if program == 'arm7' else 'arm946e', '-nopic', '-nopid',
           '-interworking', '-nostdlib', '-map', 'closure', '-main', '_start', '-msgstyle', 'std',
           '-o', f'{program}.nef'] + [os.path.join('obj', os.path.basename(o)) for o, _ in objects] + [f'{program}.lcf']
    env = dict(os.environ, LM_LICENSE_FILE=check.win(check.SDKDIR + '/mwccarm/license.dat'))
    r = subprocess.run(cmd, cwd=out, capture_output=True, text=True, env=env)
    log = r.stdout + r.stderr
    open(os.path.join(out, 'link.log'), 'w').write(log)
    return r.returncode, log, sorted(set(re.findall(r'Undefined\s*:\s*"([^"]+)"', log)))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--program', required=True, choices=SEGMENTS)
    ap.add_argument('--rebuild', action='store_true', help='recompile every unit')
    a = ap.parse_args()
    out = os.path.join(ROOT, 'build', 'relink', a.program)
    objdir = os.path.join(out, 'obj')
    os.makedirs(objdir, exist_ok=True)
    rep = []
    objects = build_objects(a.program, objdir, a.rebuild, rep)
    funcs = {p: load_functions(p) for p in PROGRAMS[a.program]}
    placed, where = place(a.program, objects, funcs, rep)
    lcf_path = os.path.join(out, f'{a.program}.lcf')

    # pass 1: find what is undefined; pass 2: define it from the firmware
    write_lcf(a.program, placed, [], lcf_path, objdir, [])
    code, log, undef = link(a.program, out, objects)
    provisional = []
    if undef:
        found = fwsyms.recover(objects, set(undef), lambda part, n: where.get((part, n)))
        by_addr = {}
        for part in PROGRAMS[a.program]:
            for addr, (name, veneer) in funcs[part].items():
                by_addr[addr] = (name, veneer, part)
        for sym in undef:
            if sym not in found:
                rep.append(f'  undefined, not recovered: {sym}')
                continue
            value, kind, ev = found[sym]
            target = by_addr.get(value & ~1)
            if target and target[1]:                     # call through a veneer: take the veneer's target
                part = target[2]
                t = rl.decode_veneer(part, value & ~1)
                target = by_addr.get(t & ~1) if t is not None else None
                value = t if t is not None else value
            if kind == 'call' and target and not target[1]:
                # an LCF alias of a function (X = Y;) crashes mwldarm (ELF_ARM.c line 330): use the address
                provisional.append((sym, f'0x{value & ~1:08X}', f'call target = {target[0]} (seen in {ev})'))
            else:
                provisional.append((sym, f'0x{value:08X}', f'{kind} in {ev}'))
        write_lcf(a.program, placed, provisional, lcf_path, objdir, rep)
        code, log, undef = link(a.program, out, objects)
    rep.append(f'link: exit {code}, {len(provisional)} provisional symbols, {len(undef)} still undefined')
    for name, expr, why in provisional:
        rep.append(f'  provisional {name} = {expr}  ({why})')
    errors = [l for l in log.splitlines() if 'Error' in l][:5]
    rep += ['  ' + e for e in errors]

    # compare the images
    for seg, run, part, lo, hi, kind in SEGMENTS[a.program]:
        if kind == 'autoload':
            continue
        img = os.path.join(out, f'{seg.lower()}.sbin')
        if not os.path.exists(img):
            rep.append(f'{seg}: no image produced')
            continue
        got = open(img, 'rb').read()
        want = open(check.DUMP + check.PARTS[part][0], 'rb').read()
        n = min(len(got), len(want))
        diff = [i for i in range(n) if got[i] != want[i]]
        rep.append(f'{seg}: image {len(got)} B, firmware {len(want)} B, {len(diff)} differing bytes in the first {n} B')
        if diff:
            base = check.PARTS[part][1]
            tsv = {k: (v[0], 0) for k, v in funcs[part].items()}
            c = rl.containing({k: (v[0], 1) for k, v in funcs[part].items()}, base + diff[0])
            rep.append(f'  first difference at 0x{base + diff[0]:08X}' + (f' (after {c[1]} @ 0x{c[0]:08X})' if c else ''))
    open(os.path.join(out, 'report.txt'), 'w').write('\n'.join(rep) + '\n')
    print('\n'.join(rep))


if __name__ == '__main__':
    main()
