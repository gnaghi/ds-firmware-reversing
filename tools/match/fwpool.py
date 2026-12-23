"""
Print the literal pool words of firmware functions (from the end of the Ghidra body to the next
function), to read the DAT_xxx values of a Ghidra decompilation.

Usage: python tools/match/fwpool.py --part arm9gui NAME|ADDR [NAME|ADDR ...]
"""
import argparse
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import check  # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('funcs', nargs='+')
    a = ap.parse_args()
    binf, base = check.PARTS[a.part][0], check.PARTS[a.part][1]
    data = open(check.DUMP + binf, 'rb').read()
    rows = []
    for l in open(os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{a.part}.tsv'), encoding='utf-8',
                  errors='replace'):
        c = l.rstrip('\n').split('\t')
        if len(c) >= 3:
            rows.append((int(c[0], 16), c[1], int(c[2])))
    rows.sort()
    names = {}
    for r in rows:
        names[r[0]] = r[1]
    for f in a.funcs:
        idx = None
        for i, r in enumerate(rows):
            if r[1] == f or (f.startswith('0x') and r[0] == int(f, 16)):
                idx = i
                break
        if idx is None:
            print(f, '?')
            continue
        start, name, size = rows[idx]
        end = rows[idx + 1][0] if idx + 1 < len(rows) else start + size
        p = (start + size + 3) & ~3
        words = []
        while p + 4 <= end:
            v = struct.unpack_from('<I', data, p - base)[0]
            tag = names.get(v & ~1, '')
            words.append(f'{p:08x}={v:08x}{"(" + tag + ")" if tag else ""}')
            p += 4
        print(f'{name}: ' + ' '.join(words))


if __name__ == '__main__':
    main()
