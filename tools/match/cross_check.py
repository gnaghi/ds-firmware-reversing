"""
Compile a unit with the configuration of one part (--compile-part: include paths, flags) and compare
its functions with the firmware of the program at their addresses in ANY part of the same program
(both Ghidra exports). Used to merge the per-part copies of src/match into one copy per source file
for the single link of each program (ARM7: Part 2 + Part 4; ARM9: Part 1 + Part 3).

Usage: python tools/match/cross_check.py --compile-part arm7gui src/match/arm7gui/sdk/libwm_sp/wmsp_system.c
"""
import argparse, os, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import check  # noqa: E402
from sweep import elf_funcs  # noqa: E402

PROGRAM = {'arm7boot': ('arm7boot', 'arm7gui'), 'arm7gui': ('arm7boot', 'arm7gui'),
           'arm9boot': ('arm9boot', 'arm9gui'), 'arm9gui': ('arm9boot', 'arm9gui')}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--compile-part', required=True, choices=check.PARTS)
    ap.add_argument('src')
    ap.add_argument('--quiet', action='store_true', help='only print the summary line')
    a = ap.parse_args()
    obj = os.path.join(tempfile.mkdtemp(prefix='xchk_'), 'u.o')
    ok, log = check.compile_unit(a.compile_part, os.path.abspath(a.src), obj,
                                 thumb=os.path.basename(a.src) != 'crt0.c')
    if not ok:
        print(log); sys.exit(1)
    funcs = elf_funcs(open(obj, 'rb').read())
    n_ok = n_bad = n_none = 0
    for name, (b, m) in sorted(funcs.items()):
        hits = []
        for part in PROGRAM[a.compile_part]:
            addrs = check.firmware_addrs(part)
            if name in addrs:
                addr, gsize, mode = addrs[name]
                fw = open(check.DUMP + check.PARTS[part][0], 'rb').read()
                base = check.PARTS[part][1]
                mm = check.mask_blx(b, m, mode)
                tgt = fw[addr - base: addr - base + len(b)]
                diff = sum(1 for x, y, k in zip(b, tgt, mm) if (x & k) != (y & k)) + abs(len(tgt) - len(b))
                hits.append((part, addr, diff))
        if not hits:
            n_none += 1
            if not a.quiet:
                print(f'--   {name:36s} not in the firmware (dead-stripped)')
            continue
        for part, addr, diff in hits:
            st = 'OK ' if diff == 0 else 'DIFF'
            n_ok += diff == 0; n_bad += diff != 0
            if not a.quiet or diff:
                print(f'{st} {name:36s} {part} @{addr:08x}' + (f' ({diff} bytes differ)' if diff else ''))
    print(f'{a.src}: OK {n_ok}  DIFF {n_bad}  absent {n_none}')
    sys.exit(0 if n_bad == 0 else 2)


if __name__ == '__main__':
    main()
