"""
Readability pass: list the parameters and local variables with a non-descriptive name
(one or two letters, tmp, val, ptr, obj, w4, f8, rsv...) per function, to prepare the specs of
tools/match/rename_locals.py. Plain loop counters (i, j, k) are not listed.

Usage:
  python tools/match/scan_names.py FILE.c... [--all]
"""
import argparse, re, sys

BAD = re.compile(r'^([a-z]{1,2}\d?|[a-z]\d+|tmp\d*|val\d*|ptr\d*|obj\d*|ent|buf\d*|data\d*|w[0-9A-F]+|f\d+|rsv\w*|unk\w*|res|ret|num|cnt|idx|var\d*|arg\d*|param\d*|dummy|work|h|bg)$')
OK = {'i', 'j', 'k', 'x', 'y', 'id', 'ok'}
DECL = re.compile(r'^\s+(?:const\s+|volatile\s+|register\s+|static\s+|unsigned\s+|signed\s+|struct\s+)*'
                  r'[A-Za-z_]\w*(?:\s*\*+\s*|\s+)(?:const\s+)?\**\s*([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?:=|;|,)')
FUNC = re.compile(r'^(?!static\s+const)[A-Za-z_][\w \t\*]*?\b(\w+)\s*\(([^;{}]*?)\)\s*\n\{', re.M | re.S)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='+')
    ap.add_argument('--all', action='store_true', help='also list x, y, id')
    a = ap.parse_args()
    for f in a.files:
        txt = open(f, encoding='utf-8').read()
        out = []
        for m in FUNC.finditer(txt):
            name = m.group(1)
            if name in ('if', 'while', 'for', 'switch'):
                continue
            end = re.compile(r'^\}', re.M).search(txt, m.end())
            body = txt[m.end():end.start() if end else len(txt)]
            names = []
            for p in m.group(2).split(','):
                pm = re.search(r'([A-Za-z_]\w*)\s*(\[[^\]]*\])?\s*$', p.strip())
                if pm and pm.group(1) not in ('void',):
                    names.append(pm.group(1))
            for l in body.split('\n'):
                dm = DECL.match(l)
                if dm and not re.match(r'^\s+(return|goto|case|else)\b', l):
                    names.append(dm.group(1))
                    for extra in re.findall(r',\s*\**\s*([A-Za-z_]\w*)\s*(?=[,;=\[])', l.split('=')[0] if '(' not in l else ''):
                        names.append(extra)
            bad = [n for n in dict.fromkeys(names) if BAD.match(n) and (a.all or n not in OK)]
            if bad:
                out.append(f'  [{name}] ' + ' '.join(bad))
        if out:
            print(f.replace('\\', '/'))
            print('\n'.join(out))


if __name__ == '__main__':
    main()
