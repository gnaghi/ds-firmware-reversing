"""
Link audit of the phase-1 reconstruction: compile every unit (sdk/ and user/) of one PROGRAM and list,
for each symbol a unit references, where it is defined.

A program is what the original linker produced in one link:
  arm7 = arm7boot (Part 2, WRAM 0x037FA800) + arm7gui (Part 4, main memory 0x02300200)
  arm9 = arm9boot (Part 1, 0x02320000)      + arm9gui (Part 3, 0x02358B20)
A call from one load segment to the other cannot be a plain BL (out of Thumb BL range, or ARM/Thumb
change): the linker inserts a veneer next to the caller. The C source only declares the callee
(extern); it is DEFINED in the other part's sources.

Output: per program, the undefined references grouped by class:
  same-part      defined in another unit of the same part (ordinary C linkage)
  cross-segment  defined in the other part of the same program (linker veneer in the firmware)
  linker         linker-generated symbols (SDK_STATIC_BSS_START, SDK_AUTOLOAD..., __sinit...)
  MISSING        defined nowhere in src/match (needs a library object, a source, or is a bug)
and duplicated definitions (same global defined by two units).

Usage: python tools/match/link_audit.py --program arm7 [--out report.txt] [--verbose]
"""
import argparse, glob, os, re, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import check  # noqa: E402

NM = os.environ.get('DEVKITARM', 'C:/devkitPro/devkitARM') + '/bin/arm-none-eabi-nm'
PROGRAMS = {'arm7': ('arm7boot', 'arm7gui'), 'arm9': ('arm9boot', 'arm9gui')}
LINKER_SYMS = re.compile(r'^(SDK_|__sinit|_start_|__exception|NitroStaticInit|_etext|_end$|__bss|SDK_IRQ_STACKSIZE|SDK_SYS_STACKSIZE)')


def excluded(program):
    f = os.path.join(ROOT, 'src', 'match', 'link', f'{program}_exclude.txt')
    if not os.path.exists(f):
        return set()
    return {l.strip() for l in open(f, encoding='utf-8') if l.strip() and not l.startswith('#')}


def units(part):
    """Units of a part that take part in the program's single link (see src/match/link/*_exclude.txt)."""
    program = next(p for p, parts in PROGRAMS.items() if part in parts)
    skip = excluded(program)
    out = []
    for f in sorted(glob.glob(os.path.join(ROOT, 'src', 'match', part, '**', '*.c'), recursive=True)):
        rel = os.path.relpath(f, os.path.join(ROOT, 'src', 'match')).replace(os.sep, '/')
        if rel not in skip:
            out.append(f)
    return out


def symbols(obj):
    r = subprocess.run([NM, obj], capture_output=True, text=True)
    defined, undef = set(), set()
    for l in r.stdout.splitlines():
        p = l.split()
        if len(p) == 2 and p[0] == 'U':
            undef.add(p[1])
        elif len(p) == 3 and (p[1].isupper() or p[1] == '?'):   # global; '?' = CodeWarrior weak (binding 14)
            defined.add(p[2])
    return defined, undef


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--program', required=True, choices=PROGRAMS)
    ap.add_argument('--out')
    ap.add_argument('--verbose', action='store_true')
    a = ap.parse_args()
    tmp = tempfile.mkdtemp(prefix='link_audit_')
    defs = {}          # symbol -> [(part, unit)]
    refs = {}          # (part, unit) -> undefined symbols
    fails = []
    for part in PROGRAMS[a.program]:
        for src in units(part):
            unit = os.path.relpath(src, ROOT).replace(os.sep, '/')
            obj = os.path.join(tmp, f'{part}_{len(refs)}.o')
            ok, log = check.compile_unit(part, src, obj, thumb=os.path.basename(src) != 'crt0.c')
            if not ok:
                fails.append((unit, log.strip().splitlines()[-1:] if log.strip() else ''))
                continue
            d, u = symbols(obj)
            for s in d:
                defs.setdefault(s, []).append((part, unit))
            refs[(part, unit)] = u
    out = []
    w = out.append
    w(f'# link audit, program {a.program} = {" + ".join(PROGRAMS[a.program])}')
    w(f'# units compiled: {len(refs)}, compile failures: {len(fails)}')
    for unit, msg in fails:
        w(f'COMPILE-FAIL {unit} {msg}')
    classes = {'same-part': {}, 'cross-segment': {}, 'linker': {}, 'MISSING': {}}
    for (part, unit), us in refs.items():
        for s in us:
            where = defs.get(s, [])
            if any(p == part for p, _ in where):
                c = 'same-part'
            elif where:
                c = 'cross-segment'
            elif LINKER_SYMS.match(s):
                c = 'linker'
            else:
                c = 'MISSING'
            classes[c].setdefault(s, set()).add(unit)
    for c, syms in classes.items():
        w(f'\n## {c}: {len(syms)} symbols')
        if c != 'same-part' or a.verbose:
            for s in sorted(syms):
                where = ', '.join(sorted({u for _, u in defs.get(s, [])})) or '-'
                users = sorted(syms[s])
                w(f'{s}\tdefined in: {where}\tused by: {users[0]}' + (f' (+{len(users) - 1})' if len(users) > 1 else ''))
    dup = {s: v for s, v in defs.items() if len({u for _, u in v}) > 1}
    w(f'\n## duplicated definitions: {len(dup)}')
    for s in sorted(dup):
        w(f'{s}\t' + ', '.join(sorted({u for _, u in dup[s]})))
    text = '\n'.join(out) + '\n'
    if a.out:
        open(a.out, 'w', encoding='utf-8').write(text)
        print('\n'.join(l for l in out if l.startswith('#') or l.startswith('##') or l.startswith('COMPILE')))
    else:
        print(text)


if __name__ == '__main__':
    main()
