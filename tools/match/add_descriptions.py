"""
Readability pass: add a "Description:" line to the function headers that have none, from the
rename tables of tools/match/rename_funcs.py (part, addr, old, new, description).

A header block is the NitroSDK-style comment before a function:
  /*-----...
    Name:         <name>
    (Description: ...)
    Original:     0x...
   *-----...*/
Only single-function headers (one name on the Name line) are completed.

Usage:
  python tools/match/add_descriptions.py renames.tsv... --dirs DIR... [--dry-run]
"""
import argparse, glob, os, re

CRLF, LF = '\r\n', '\n'
HDR = re.compile(r'(\n  Name:\s+(\w+)[ \t]*\n)((?:(?!  Description:)(?!\*-)[^\n]*\n)*?)(  Original:)', re.M)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('tables', nargs='+')
    ap.add_argument('--dirs', nargs='+', required=True)
    ap.add_argument('--dry-run', action='store_true')
    a = ap.parse_args()
    desc = {}
    for t in a.tables:
        for l in open(t, encoding='utf-8'):
            c = l.rstrip('\n').split('\t')
            if len(c) >= 5 and c[4] and not l.startswith('#'):
                d = c[4].strip()
                desc[c[3]] = d[0].lower() + d[1:] if d[:2] != d[:2].upper() else d
    total = 0
    for d in a.dirs:
        for f in sorted(glob.glob(os.path.join(d, '*.c'))):
            raw = open(f, encoding='utf-8', newline='').read()
            crlf = CRLF in raw
            txt = raw.replace(CRLF, LF)
            n = 0

            def fix(m):
                nonlocal n
                name = m.group(2)
                block = m.group(3)
                if name not in desc or 'Description:' in block:
                    return m.group(0)
                n += 1
                words = desc[name].split()
                lines, cur = [], ''
                for w in words:
                    if len(cur) + len(w) + 1 > 60 and cur:
                        lines.append(cur); cur = w
                    else:
                        cur = (cur + ' ' + w).strip()
                lines.append(cur)
                text = '  Description:  ' + lines[0] + '\n' + ''.join('                ' + x + '\n' for x in lines[1:])
                return m.group(1) + block + '\n' + text + '\n' + m.group(4) if not block.strip() else \
                    m.group(1) + block + text + '\n' + m.group(4)

            new = HDR.sub(fix, txt)
            # collapse a blank line doubled by the insertion
            new = new.replace('\n\n\n  Description:', '\n\n  Description:')
            if n:
                total += n
                print(f'{os.path.basename(f)}: {n}')
                if not a.dry_run:
                    open(f, 'w', encoding='utf-8', newline='').write(new.replace(LF, CRLF) if crlf else new)
    print('total', total)


if __name__ == '__main__':
    main()
