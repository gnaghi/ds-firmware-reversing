#!/usr/bin/env python3
"""List probable function starts missing from the Ghidra export of a part.

Sources: Thumb BL / BLX targets and odd (Thumb) or even code pointers found
in literal pools, inside the code range, that are not a function entry of
tools/progress/ghidra_funcs_<part>.tsv and not inside a known function.

Usage: python tools/match/find_missing_funcs.py --part arm9boot [--end 0x0232F000]
"""
import argparse, bisect, os, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
import check  # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('--end', type=lambda s: int(s, 0), default=None, help='end of the code range')
    a = ap.parse_args()
    fname, base = check.PARTS[a.part][0], check.PARTS[a.part][1]
    data = open(check.DUMP + fname, 'rb').read()
    funcs = []
    for l in open(os.path.join(ROOT, 'tools', 'progress', 'ghidra_funcs_%s.tsv' % a.part), encoding='utf-8'):
        f = l.rstrip('\n').split('\t')
        funcs.append((int(f[0], 16), int(f[2]), f[1]))
    funcs.sort()
    starts = [f[0] for f in funcs]
    end = a.end or (funcs[-1][0] + funcs[-1][1])

    def known(x):
        i = bisect.bisect_right(starts, x) - 1
        return i >= 0 and (starts[i] == x or x < starts[i] + funcs[i][1])

    cand = {}
    # Thumb BL pairs
    for off in range(0, min(len(data), end - base) - 3, 2):
        h1, h2 = struct.unpack_from('<HH', data, off)
        if (h1 & 0xF800) == 0xF000 and (h2 & 0xE800) == 0xE800:
            imm = ((h1 & 0x7FF) << 12) | ((h2 & 0x7FF) << 1)
            if imm & 0x400000:
                imm -= 0x800000
            t = base + off + 4 + imm
            if (h2 & 0xF800) == 0xE800:      # BLX: ARM target
                t &= ~3
            if base <= t < end and not known(t):
                cand.setdefault(t, []).append('bl@%08x' % (base + off))
    # pointers in literal pools (aligned words)
    for off in range(0, min(len(data), end - base) - 3, 4):
        w = struct.unpack_from('<I', data, off)[0]
        if base <= w < end and (w & 1) and not known(w & ~1):
            cand.setdefault(w & ~1, []).append('ptr@%08x' % (base + off))
    for t in sorted(cand):
        print('%08x  %s' % (t, ' '.join(cand[t][:4])))
    print('%d candidates' % len(cand), file=sys.stderr)


if __name__ == '__main__':
    main()
