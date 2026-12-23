#!/usr/bin/env python3
"""List gaps between Ghidra functions of a part that are larger than their literal pools could be:
gap bytes that are not referenced as pc-relative literals by the previous function. Thumb only.

Usage: python tools/match/find_gaps.py --part arm9boot [--start A] [--end B]
"""
import argparse, os, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
import check  # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('--start', type=lambda s: int(s, 0), default=0)
    ap.add_argument('--end', type=lambda s: int(s, 0), default=0xFFFFFFFF)
    a = ap.parse_args()
    base = check.PARTS[a.part][1]
    data = open(check.DUMP + check.PARTS[a.part][0], 'rb').read()
    funcs = []
    for l in open(os.path.join(ROOT, 'tools', 'progress', 'ghidra_funcs_%s.tsv' % a.part), encoding='utf-8'):
        f = l.rstrip('\n').split('\t')
        funcs.append((int(f[0], 16), int(f[2]), f[3]))
    funcs.sort()
    for (s, n, mode), (ns, _, _) in zip(funcs, funcs[1:]):
        if mode != 'thumb' or not (a.start <= s < a.end):
            continue
        end = s + n
        # literal words referenced by ldr rX, [pc, #imm] in the function
        lits = set()
        for off in range(s, end, 2):
            h = struct.unpack_from('<H', data, off - base)[0]
            if (h & 0xF800) == 0x4800:
                lits.add(((off + 4) & ~3) + (h & 0xFF) * 4)
        p = (end + 3) & ~3
        while p in lits:
            p += 4
        # skip a 2-byte alignment nop
        if p < ns:
            print('%08x..%08x  %3d bytes after %08x' % (p, ns, ns - p, s))


if __name__ == '__main__':
    main()
