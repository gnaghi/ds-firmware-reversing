"""
Convert the stored addresses of one part after its Ghidra program has been moved to another base
(Ghidra side: Memory.moveBlock, see docs/prompts/arm9_continuation_prompt.md).

Converted (only addresses inside [old, old + image size[):
  - src/match/<part>/sdk/MANIFEST.tsv           (column 1)
  - tools/progress/plates_en/*<part>*.tsv        (column 1)
  - tools/sdk_match/matches.txt                  ("<part> 0x...." lines, base note in the header)
  - "Original: NAME @ 0xADDR" and "Original:     0xADDR" lines of src/match/<part>/**/*.c
Not converted: free text in docs and comments (ambiguous), the Ghidra export
tools/progress/ghidra_funcs_<part>.tsv (re-export it from Ghidra), the base constants of the tools
(check.py, gen_status.py, sdk_match/sdkmatch.py, sdk_match/object_pass.py,
ghidra_scripts/gen_hw_regmap.py, ghidra_scripts/annotate_dats.py): edit them by hand.

Usage: python tools/progress/rebase_part.py --part arm9boot --old 0x02321450 --new 0x02320000 \
           --image D:/projets/programmation/DS/firmware/dump/dumped/arm9boot.bin [--dry-run]
"""
import argparse
import glob
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('--old', required=True, type=lambda x: int(x, 16))
    ap.add_argument('--new', required=True, type=lambda x: int(x, 16))
    ap.add_argument('--image', required=True, help='dumped image of the part (gives the size)')
    ap.add_argument('--dry-run', action='store_true')
    a = ap.parse_args()
    size = os.path.getsize(a.image)
    lo, hi = a.old, a.old + size

    def conv(v):
        return v - a.old + a.new if lo <= v < hi else None

    counts = {}

    def write(path, text, n):
        counts[os.path.relpath(path, ROOT)] = n
        if n and not a.dry_run:
            open(path, 'w', encoding='utf-8', newline='').write(text)

    # TSV files: first column
    tsvs = [os.path.join(ROOT, 'src', 'match', a.part, 'sdk', 'MANIFEST.tsv')]
    tsvs += glob.glob(os.path.join(ROOT, 'tools', 'progress', 'plates_en', f'*{a.part}*.tsv'))
    for f in tsvs:
        if not os.path.exists(f):
            continue
        lines = open(f, encoding='utf-8').read().split('\n')
        n = 0
        for i, l in enumerate(lines):
            if not l or l.startswith('#'):
                continue
            c = l.split('\t')
            try:
                v = int(c[0], 16)
            except ValueError:
                continue
            w = conv(v)
            if w is not None:
                c[0] = f'{w:08x}'
                lines[i] = '\t'.join(c)
                n += 1
        write(f, '\n'.join(lines), n)

    # matches.txt
    f = os.path.join(ROOT, 'tools', 'sdk_match', 'matches.txt')
    if os.path.exists(f):
        s = open(f, encoding='utf-8').read()
        n = 0

        def rep(m):
            nonlocal n
            w = conv(int(m.group(1), 16))
            if w is None:
                return m.group(0)
            n += 1
            return f'{a.part} 0x{w:08x}'
        s = re.sub(r'^' + re.escape(a.part) + r' 0x([0-9a-fA-F]{8})', rep, s, flags=re.M)
        s = s.replace(f'{a.part} 0x{a.old:08X}', f'{a.part} 0x{a.new:08X}')
        write(f, s, n)

    # Original: lines of the part's sources
    for f in glob.glob(os.path.join(ROOT, 'src', 'match', a.part, '**', '*.c'), recursive=True):
        s = open(f, encoding='latin-1').read()
        n = 0

        def rep2(m):
            nonlocal n
            w = conv(int(m.group(2), 16))
            if w is None:
                return m.group(0)
            n += 1
            return f'{m.group(1)}0x{w:08X}'
        s = re.sub(r'(Original:\s*(?:[A-Za-z0-9_]+\s*@\s*)?)0x([0-9A-Fa-f]{8})', rep2, s)
        if n:
            counts[os.path.relpath(f, ROOT)] = n
            if not a.dry_run:
                open(f, 'w', encoding='latin-1', newline='').write(s)

    for k, v in sorted(counts.items()):
        if v:
            print(f'{v:5d}  {k}')
    print('total', sum(counts.values()), '(dry run)' if a.dry_run else '')


if __name__ == '__main__':
    main()
