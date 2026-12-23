"""
Give the legacy reference files (raw decompilations and the first reconstructions, written before the
Ghidra programs were rebased and before the functions were understood) the function names of the
finished reverse engineering.

Every function is identified by its address, converted from the old base of the file to the real
address, and gets the name it has in tools/progress/ghidra_funcs_<part>.tsv (the Ghidra names after
the readability pass). This replaces the numbered placeholders (`gui_func_17`, `sys_util_5`,
`FUN_xxxxxxxx`, `sub_xxxxxxxx`) AND the early guesses that turned out wrong (`menu_compute` is
`gui_vblank_intr`).

Old bases:
  arm9boot_decomp.c   old = real + 0x1450        (program loaded at 0x02321450)
  arm9gui files       old = real - 0x358B20      (program loaded at 0x02000000)
  arm7gui files       old = real + 0x014F7E00    (program loaded at 0x037F8000)
In the old ARM7 GUI program the veneers to the ARM7 boot pointed INTO the wrongly placed GUI, so the
old decompilation named their targets wrongly: veneers are decoded from the binary (`ldr r12,[pc];
bx r12; .word T`, `ldr pc,[pc,#-4]; .word T`, optional Thumb `bx pc; nop`) and named
`thunk_<real target>`; a target in the shared-WRAM autoload section (0x037F8000..0x037F8423) is
looked up at its image address (+0xD398). `sub_xxxxxxxx` externs of the first ARM7 GUI
reconstruction already use the real ARM7 boot address of the target.
A block of the old decompilation that starts inside a function of the current Ghidra program (the
old analysis split it) becomes `<function>_part_<offset>`.

Usage: python tools/progress/rename_legacy.py [--dry-run]
Report: tools/progress/rename_legacy_report.txt (every rename, every name left as is and why).
"""
import argparse, glob, os, re
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

HEADER = re.compile(r'^/\* (\S+) @ 0x([0-9a-fA-F]{8}) \*/\s*$')
DEFN = re.compile(r'^(?!\s)(?!/\*)(?!#)[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\([^;]*$')
ADDR_TOKEN = re.compile(r'\b(FUN|sub|thunk_FUN)_([0-9a-fA-F]{8})\b')
GENERIC = re.compile(r'^(thunk_)?[a-z][a-z0-9]*_(func|util|helper|handler|proc|set|get|init|fn|sub|misc|op|'
                     r'compute|update|draw|load|wait|check|copy|calc)_?[0-9]+$|^(FUN|sub|thunk_FUN)_')

DECOMPS = [  # file, part, delta (real = old + delta)
    ('src/legacy/arm9/source/arm9boot_decomp.c', 'arm9boot', -0x1450),
    ('src/legacy/arm9/source/arm9gui_decomp.c', 'arm9gui', 0x358B20),
    ('src/legacy/arm7gui/arm7gui_decomp.c', 'arm7gui', -0x014F7E00),
]
# first reconstructions written from those decompilations: same old names, same old bases
FOLLOWERS = {
    'arm9gui': ['src/legacy/arm9/source/*.c', 'src/legacy/arm9/source/*.h', 'src/legacy/include/*.h'],
    'arm7gui': ['src/legacy/arm7gui/gui_*.c', 'src/legacy/arm7gui/*.h'],
}

BIN = os.environ.get('DS_DUMP_DIR', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'dump', 'dumped')) + '/'
BINS = {'arm9boot': ('arm9boot.bin', 0x02320000), 'arm9gui': ('arm9gui.bin', 0x02358B20),
        'arm7boot': ('arm7boot_rebased.bin', 0x037FA800), 'arm7gui': ('arm7gui.bin', 0x02300200)}
WRAM_AUTOLOAD = (0x037F8000, 0x037F8424, 0x03805398)     # ARM7 autoload section 1: run, end, image
OLD_RANGE = {'arm9gui': (0x02000000, 0x02010000), 'arm7gui': (0x037F8000, 0x0380594C)}   # old addresses of the followers
_bin = {}
# functions that exist in the binary but not (yet) in the Ghidra programs: create them in Ghidra
MISSING_IN_GHIDRA = {
    'arm7boot': {0x037FB754: ('GetHeapBufNextAdrs', 4),         # WL BufMan.c, `return header->Next`
                 0x037FE99C: ('OSi_AlarmHandler', 16)},         # os_alarm.c, ARM, reached only through a pointer
    'arm9boot': {0x02330800: ('slot2_device_identify', 0x64),   # ITCM 0x01FF8020 (spec 04 4.7.4)
                 0x02330864: ('slot2_device_handshake', 0x9C)},  # ITCM 0x01FF8084
}


def load_tsv(part):
    rows = {}
    for l in open(os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{part}.tsv'), encoding='utf-8', errors='replace'):
        c = l.rstrip('\n').split('\t')
        if len(c) >= 3:
            rows[int(c[0], 16)] = (c[1], int(c[2]) if c[2].isdigit() else 0)
    return rows


def containing(tsv_part, addr):
    """Function holding addr: the closest function start below it (the Ghidra size is sometimes too
    short, e.g. WSetWepKey stops at its first call), unless addr is past the end of the binary."""
    below = [a for a in tsv_part if a <= addr]
    if not below:
        return None
    a = max(below)
    return a, tsv_part[a][0]


def word(part, addr):
    if part not in _bin:
        _bin[part] = open(BIN + BINS[part][0], 'rb').read()
    off, d = addr - BINS[part][1], _bin[part]
    return int.from_bytes(d[off:off + 4], 'little') if 0 <= off <= len(d) - 4 else None


def arm7_target_name(tsv, t):
    t &= ~1
    if WRAM_AUTOLOAD[0] <= t < WRAM_AUTOLOAD[1]:
        t = t - WRAM_AUTOLOAD[0] + WRAM_AUTOLOAD[2]
    for part in ('arm7boot', 'arm7gui'):
        if t in tsv[part]:
            return tsv[part][t][0]
    return None


def decode_veneer(part, a):
    w = word(part, a)
    if w is None:
        return None
    if w & 0xFFFF == 0x4778:                    # Thumb `bx pc; nop` in front of the ARM veneer
        a += 4
    if word(part, a) == 0xE59FC000 and word(part, a + 4) == 0xE12FFF1C:
        return word(part, a + 8)
    if word(part, a) == 0xE51FF004:
        return word(part, a + 4)
    return None


def resolve(tsv, part, real):
    """New name of the function starting at `real`: (name, how) or (None, why)."""
    hit = tsv[part].get(real)
    if hit and not hit[0].startswith('thunk_'):
        return hit[0], 'tsv'
    t = decode_veneer(part, real) if part.startswith('arm7') else None
    if t is not None:
        n = arm7_target_name(tsv, t)
        if n:
            return 'thunk_' + n, f'veneer to 0x{t:08X} decoded'
    if hit:
        return hit[0], 'tsv'
    c = containing(tsv[part], real)
    if c:
        return f'{c[1]}_part_{real - c[0]:X}', f'fragment of {c[1]} @ 0x{c[0]:08X} (old analysis split it)'
    return None, 'no function there'


def parse_blocks(text):
    """(header name, old address, definition name, header line, end line) per function block."""
    lines = text.split('\n')
    heads = [(i, m.group(1), int(m.group(2), 16)) for i, l in enumerate(lines) for m in [HEADER.match(l)] if m]
    blocks = []
    for k, (i, hname, addr) in enumerate(heads):
        end = heads[k + 1][0] if k + 1 < len(heads) else len(lines)
        dname = None
        for j in range(i + 1, end):
            m = DEFN.match(lines[j])
            if m and not lines[j].lstrip().startswith(('typedef', 'extern', 'return', 'if', 'while')):
                dname = m.group(1)
                break
        blocks.append((hname, addr, dname, i, end))
    return lines, blocks


def word_sub(text, mp):
    if not mp:
        return text
    rx = re.compile(r'\b(' + '|'.join(sorted(map(re.escape, mp), key=len, reverse=True)) + r')\b')
    return rx.sub(lambda m: mp[m.group(1)], text)


def rename_decomp(tsv, path, part, delta, rep, dry):
    f = os.path.join(ROOT, path)
    text = open(f, encoding='utf-8', errors='surrogateescape', newline='').read()
    lines, blocks = parse_blocks(text)
    cand, kept, extra, done = {}, [], [], 0          # old name -> set of new names
    for hname, old, dname, i, end in blocks:
        real = old + delta
        new, how = resolve(tsv, part, real)
        if not new:
            kept.append(f'{path}: {dname or hname} @ old 0x{old:08X} = 0x{real:08X}: {how}')
            continue
        if how != 'tsv':
            extra.append(f'  {dname or hname} @ 0x{real:08X} -> {new} ({how})')
        done += 1
        # the definition of this block, whatever the other blocks of the same old name become
        if dname:
            for j in range(i + 1, end):
                if DEFN.match(lines[j]) and re.search(r'\b' + re.escape(dname) + r'\s*\(', lines[j]):
                    lines[j] = re.sub(r'\b' + re.escape(dname) + r'(?=\s*\()', new, lines[j], count=1)
                    break
        lines[i] = f'/* {new} @ 0x{real:08X} */'
        for oldname in {hname, dname} - {None}:
            if oldname != new:
                cand.setdefault(oldname, set()).add(new)
        if new.startswith('thunk_') and part == 'arm7gui':
            # the old program read the veneer literal right but named its target wrongly
            for j in range(i + 1, end):
                lines[j] = re.sub(r'/\*0x([0-9A-Fa-f]{8})\*/',
                                  lambda m: f'/* 0x{m.group(1)} = {arm7_target_name(tsv, int(m.group(1), 16)) or "?"} */',
                                  lines[j])
    mp = {o: next(iter(n)) for o, n in cand.items() if len(n) == 1}
    for o, n in cand.items():
        if len(n) > 1:
            kept.append(f'{path}: old name {o} was given to {len(n)} functions ({", ".join(sorted(n))}): '
                        'each definition renamed, other uses left')
    for pre, hexa in set(ADDR_TOKEN.findall(text)):
        new, _ = resolve(tsv, part, int(hexa, 16) + delta)
        if new:
            mp[f'{pre}_{hexa}'] = new
    new_text = word_sub('\n'.join(lines), mp)
    first, rest = new_text.split('\n', 1)
    new_text = (first + '\n/* Function names and addresses: real (rebased) Ghidra names, set by'
                ' tools/progress/rename_legacy.py (2026-10-10). */\n' + rest)
    rep.append(f'== {path}: {len(blocks)} functions, {done} renamed by address, {len(kept)} left')
    rep.extend(sorted(f'  {o} -> {n}' for o, n in mp.items()))
    rep.extend(extra)
    rep.extend('  LEFT ' + k for k in kept)
    if not dry:
        open(f, 'w', encoding='utf-8', errors='surrogateescape', newline='').write(new_text)
    return mp


def rename_followers(tsv, part, delta, old2new, rep, dry):
    for pat in FOLLOWERS[part]:
        for f in sorted(glob.glob(os.path.join(ROOT, pat))):
            if f.endswith('_decomp.c'):
                continue
            text = orig = open(f, encoding='utf-8', errors='surrogateescape', newline='').read()
            lo, hi = OLD_RANGE[part]
            local, fixed = {}, []

            # 1. "name @ 0xOLD" (Original: lines, comments): the address decides, and becomes the real one
            def at_addr(m):
                old = int(m.group(2), 16)
                if not lo <= old < hi:
                    return m.group(0)
                n, _ = resolve(tsv, part, old + delta)
                if not n:
                    return m.group(0)
                if GENERIC.search(m.group(1)) or m.group(1) != n:
                    local.setdefault(m.group(1), set()).add(n)
                fixed.append(f'  {m.group(1)} @ 0x{old:08X} -> {n} @ 0x{old + delta:08X}')
                return f'{n} @ 0x{old + delta:08X}'
            text = re.sub(r'(?<![.\w])([A-Za-z_]\w*) @ 0x([0-9a-fA-F]{8})\b', at_addr, text)   # not "arm9gui.bin @"

            # 2. declaration with its old address in a trailing comment: "name(...); /* 0xOLD"
            for m in re.finditer(r'\b([A-Za-z_]\w*)\s*\([^;\n]*\)\s*;[ \t]*/\*\s*0x([0-9a-fA-F]{8})', text):
                old = int(m.group(2), 16)
                if lo <= old < hi and GENERIC.search(m.group(1)):
                    n, _ = resolve(tsv, part, old + delta)
                    if n:
                        local.setdefault(m.group(1), set()).add(n)
            # only placeholders here: a phase-2 file may use an old decompiled name for a real C function
            mp = {k: v for k, v in old2new.items() if GENERIC.search(k)}
            for k, v in local.items():
                if len(v) == 1 and GENERIC.search(k):
                    mp[k] = next(iter(v))             # this file's own address wins over the old name
            rep.extend(fixed)
            for pre, hexa in set(ADDR_TOKEN.findall(text)):
                v = int(hexa, 16)
                if part == 'arm7gui' and pre == 'sub':
                    n = arm7_target_name(tsv, v)              # extern to the REAL ARM7 boot target
                else:
                    n, _ = resolve(tsv, part, v + delta)
                if n:
                    mp[f'{pre}_{hexa}'] = n
                else:
                    rep.append(f'  LEFT {os.path.relpath(f, ROOT)}: {pre}_{hexa} (no function there)')
            # the early "? guess" comments of the veneer externs named the wrong function
            text2 = re.sub(r'(extern [^;\n]*\bsub_([0-9A-Fa-f]{8})\b[^;\n]*;[ \t]*)/\*[^*\n]*\*/',
                           lambda m: m.group(1) + f'/* ARM7 boot 0x{int(m.group(2), 16) & ~1:08X}, through a veneer */',
                           text)
            used = {k: v for k, v in mp.items() if re.search(r'\b' + re.escape(k) + r'\b', text2)}
            new = word_sub(text2, used)
            if new != orig:
                rep.append(f'== {os.path.relpath(f, ROOT)}: {len(used)} names changed')
                rep.extend(sorted(f'  {o} -> {n}' for o, n in used.items()))
                if not dry:
                    open(f, 'w', encoding='utf-8', errors='surrogateescape', newline='').write(new)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--dry-run', action='store_true')
    a = ap.parse_args()
    tsv = {p: load_tsv(p) for p in BINS}
    for p, rows in MISSING_IN_GHIDRA.items():
        tsv[p].update(rows)
    rep, old2new = [], {}
    for path, part, delta in DECOMPS:
        old2new[part] = rename_decomp(tsv, path, part, delta, rep, a.dry_run)
    for part in FOLLOWERS:
        rename_followers(tsv, part, dict((p, d) for _, p, d in DECOMPS)[part], old2new[part], rep, a.dry_run)
    out = os.path.join(ROOT, 'tools', 'progress', 'rename_legacy_report.txt')
    open(out, 'w', encoding='utf-8').write('\n'.join(rep) + '\n')
    print('\n'.join(l for l in rep if l.startswith('==')))
    print('LEFT:', sum(1 for l in rep if 'LEFT' in l), ' report:', os.path.relpath(out, ROOT))


if __name__ == '__main__':
    main()
