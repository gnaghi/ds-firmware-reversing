"""
Reconstructed link map of one ARM7/ARM9 program: every function of the firmware (Ghidra exports, real
addresses) attributed to the unit of src/match that defines it, in address order, compressed into
runs of consecutive functions from the same unit. This is the input for writing the linker command
file of a byte-identical relink (object order, segment boundaries, functions placed apart from the
rest of their object).

Usage: python tools/match/link_map.py --program arm7 [--out map.txt]
Output columns of a run: first address, last end, unit, number of functions, first..last name.
Functions defined by no unit are shown as "?" (veneers are shown as "veneer").
"""
import argparse, glob, os, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import check  # noqa: E402
from link_audit import PROGRAMS, NM, units  # noqa: E402


def defined_functions(obj):
    out = set()
    r = subprocess.run([NM, obj], capture_output=True, text=True)
    for l in r.stdout.splitlines():
        p = l.split()
        if len(p) == 3 and p[1] in 'Tt?':
            out.add(p[2])
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--program', required=True, choices=PROGRAMS)
    ap.add_argument('--out')
    a = ap.parse_args()
    tmp = tempfile.mkdtemp(prefix='link_map_')
    defs = {}                                   # (part, name) -> [unit]
    for part in PROGRAMS[a.program]:
        for k, src in enumerate(units(part)):
            obj = os.path.join(tmp, f'{part}_{k}.o')
            ok, _ = check.compile_unit(part, src, obj, thumb=os.path.basename(src) != 'crt0.c')
            if not ok:
                continue
            rel = os.path.relpath(src, os.path.join(ROOT, 'src', 'match')).replace(os.sep, '/')
            for n in defined_functions(obj):
                defs.setdefault((part, n), []).append(rel)
    out = []
    for part in PROGRAMS[a.program]:
        rows = []
        for l in open(os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{part}.tsv'), encoding='utf-8', errors='replace'):
            c = l.rstrip('\n').split('\t')
            if len(c) < 4:
                continue
            addr, name, size = int(c[0], 16), c[1], int(c[2]) if c[2].isdigit() else 0
            if name.startswith('thunk_') or (len(c) > 4 and c[4] == 'thunk'):
                unit = 'veneer'
            else:
                us = defs.get((part, name)) or [u for p in PROGRAMS[a.program] for u in defs.get((p, name), [])]
                unit = us[0] if len(us) == 1 else ('?' if not us else ' | '.join(sorted(set(us))))
            rows.append((addr, size, name, unit))
        rows.sort()
        out.append(f'## {part}: {len(rows)} functions')
        run = None
        for addr, size, name, unit in rows + [(None, 0, None, None)]:
            if run and unit == run[2] and addr is not None:
                run[1] = addr + size; run[3] += 1; run[5] = name
                continue
            if run:
                out.append(f'{run[0]:08X}-{run[1]:08X}  {run[2]:55s} {run[3]:4d}  {run[4]} .. {run[5]}')
            run = [addr, addr + size, unit, 1, name, name] if addr is not None else None
    text = '\n'.join(out) + '\n'
    if a.out:
        open(a.out, 'w', encoding='utf-8').write(text)
    print(text if not a.out else f'{a.out}: {len(out)} lines')


if __name__ == '__main__':
    main()
