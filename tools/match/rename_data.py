"""
Readability pass: rename data symbols (Part 5 assets, boot / GUI tables) in the ARM9 sources.

Table (TSV, '#' comments): old name \t new name \t address (hex, empty for an `_end` alias)
- every occurrence of an old name is replaced (word boundary, simultaneous replacement);
- extern declarations are normalised: one declarator per line, and the address of the symbol in a
  trailing comment (`/* 0x023A5924 */`), which tools/match/extract_gui_data.py uses to split Part 5;
- identical declarations repeated in one file after the merge of two old names are dropped.

Usage: python tools/match/rename_data.py table.tsv [--dry-run]
"""
import argparse, glob, os, re

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
DIRS = ['src/match/arm9boot/user', 'src/match/arm9gui/user']
EXTERN = re.compile(r'^(\s*extern\s+)((?:const\s+)?[A-Za-z_]\w*(?:\s+const)?)\s+([^;(]+);(.*)$')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('table')
    ap.add_argument('--dry-run', action='store_true')
    a = ap.parse_args()
    mp, addr = {}, {}
    for l in open(a.table, encoding='utf-8'):
        if not l.strip() or l.startswith('#'):
            continue
        c = l.rstrip('\n').split('\t')
        mp[c[0]] = c[1]
        if len(c) > 2 and c[2]:
            addr[c[1]] = c[2].upper()
    rx = re.compile(r'\b(' + '|'.join(map(re.escape, sorted(mp, key=len, reverse=True))) + r')\b')
    for d in DIRS:
        for f in sorted(glob.glob(os.path.join(ROOT, d, '*.[ch]'))):
            raw = open(f, encoding='utf-8', newline='').read()
            crlf = '\r\n' in raw
            text = raw.replace('\r\n', '\n')
            new = rx.sub(lambda m: mp[m.group(1)], text)
            if new == text:
                continue
            out, seen = [], set()
            for line in new.split('\n'):
                m = EXTERN.match(line)
                names = re.findall(r'\b(\w+)\s*(?:\[[^\]]*\])*\s*(?:,|$)', m.group(3)) if m else []
                if m and any(n in addr or n.endswith('_end') and n[:-4] in addr for n in names):
                    decls = [x.strip() for x in m.group(3).split(',')]
                    comment = m.group(4).strip()
                    for decl in decls:
                        name = re.match(r'\**\s*(\w+)', decl).group(1)
                        body = f'{m.group(1)}{m.group(2)} {decl};'
                        cm = comment if len(decls) == 1 else ''
                        if name in addr and ('0x' + addr[name]).lower() not in cm.lower():
                            cm = (f'/* 0x{addr[name]} */' if not cm else
                                  re.sub(r'/\*\s*(0x[0-9A-Fa-f]{8}:?\s*)?', f'/* 0x{addr[name]}: ', cm, count=1))
                        lineout = body + (' ' * max(1, 40 - len(body)) + cm if cm else '')
                        if lineout.strip() in seen:
                            continue
                        seen.add(lineout.strip())
                        out.append(lineout)
                else:
                    out.append(line)
            new = '\n'.join(out)
            print('updated', os.path.relpath(f, ROOT))
            if not a.dry_run:
                open(f, 'w', encoding='utf-8', newline='').write(new.replace('\n', '\r\n') if crlf else new)


if __name__ == '__main__':
    main()
