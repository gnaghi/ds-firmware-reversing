"""
Readability pass: scoped identifier renames in C sources, from a spec file.

Spec format:
  @file src/match/arm9gui/user/gui_main.c     # following sections apply to this file
  [gui_main]                                   # scope = body + parameter list of this function
  info=bootInfo                                # plain identifier (not after '.' or '->')
  .f8=isDsLite                                 # field access: only after '.' or '->'
  [*]                                          # scope = whole file
  sVBlankList=sVBlankFuncs
  @glob src/match/arm9gui/user/*.c             # several files (also *.h)
  [*]
  .rsv0=flags

Identifiers inside string and character literals are never touched; comments are renamed
too (they usually talk about the variable). A rename whose old name does not occur in its
scope is reported (typo guard). Use --dry-run to see the counts only.

Usage:
  python tools/match/rename_locals.py spec.txt [--dry-run]
"""
import argparse, glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))


def func_range(txt, name):
    """(start, end) of the definition of function `name`: from its name token on the definition
    line to the closing brace at column 0."""
    for m in re.finditer(r'^[A-Za-z_][^;{}()\n]*?\b' + re.escape(name) + r'\s*\(', txt, re.M):
        # definition: the next '{' at column 0 comes before any ';' at depth 0 after the ')'
        i = txt.find(')', m.end())
        depth = 1
        j = m.end()
        while depth and j < len(txt):
            if txt[j] == '(':
                depth += 1
            elif txt[j] == ')':
                depth -= 1
            j += 1
        k = j
        while k < len(txt) and txt[k] in ' \t\r\n':
            k += 1
        if k < len(txt) and txt[k] == '{':
            e = re.compile(r'^\}', re.M).search(txt, k)
            return m.start(), e.end()
    return None


def code_mask(txt):
    """True for characters inside string / char literals."""
    mask = bytearray(len(txt))
    i, n = 0, len(txt)
    while i < n:
        c = txt[i]
        if txt.startswith('//', i):
            j = txt.find('\n', i)
            i = n if j < 0 else j
        elif txt.startswith('/*', i):
            j = txt.find('*/', i + 2)
            i = n if j < 0 else j + 2
        elif c in '"\'':
            j = i + 1
            while j < n and txt[j] != c:
                j += 2 if txt[j] == '\\' else 1
            for k in range(i, min(j + 1, n)):
                mask[k] = 1
            i = j + 1
        else:
            i += 1
    return mask


def apply(txt, start, end, renames, report):
    seg = txt[start:end]
    mask = code_mask(seg)
    for old, new in renames:
        if old.startswith('.'):
            rx = re.compile(r'(?:(?<=\.)|(?<=->))\s*\b' + re.escape(old[1:]) + r'\b')
            new = new.lstrip('.')
        else:
            rx = re.compile(r'(?<![\w.])(?<!->)\b' + re.escape(old) + r'\b')
        if not old.startswith('.'):
            clash = re.compile(r'(?<![\w.])(?<!->)\b' + re.escape(new) + r'\b')
            if any(not mask[m.start()] for m in clash.finditer(seg)):
                report.append(f'  collision: {new} already used (rename {old} skipped)')
                continue
        out, last, cnt = [], 0, 0
        for m in rx.finditer(seg):
            if mask[m.start()]:
                continue
            out.append(seg[last:m.start()])
            out.append(m.group(0).replace(old.lstrip('.'), new) if old.startswith('.') else new)
            last = m.end()
            cnt += 1
        out.append(seg[last:])
        if cnt == 0:
            report.append(f'  not found: {old}')
        seg = ''.join(out)
        mask = code_mask(seg)
    return txt[:start] + seg + txt[end:]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('spec')
    ap.add_argument('--dry-run', action='store_true')
    a = ap.parse_args()
    jobs = []          # (files, scope, [(old, new)])
    files, scope = None, None
    for raw in open(a.spec, encoding='utf-8'):
        l = raw.split('#', 1)[0].strip() if not raw.lstrip().startswith('#') else ''
        if not l:
            continue
        if l.startswith('@file '):
            files = [os.path.join(ROOT, l[6:].strip())]
        elif l.startswith('@glob '):
            files = sorted(glob.glob(os.path.join(ROOT, l[6:].strip())))
        elif l.startswith('['):
            scope = l[1:-1].strip()
            jobs.append((files, scope, []))
        else:
            old, new = (x.strip() for x in l.split('=', 1))
            jobs[-1][2].append((old, new))
    texts = {}
    bad = 0
    for files, scope, ren in jobs:
        for f in files:
            if f not in texts:
                texts[f] = open(f, encoding='utf-8', newline='').read()
            txt = texts[f]
            if scope == '*':
                rng = (0, len(txt))
            else:
                rng = func_range(txt, scope)
                if not rng:
                    if len(files) == 1:
                        print(f'{os.path.basename(f)}: function {scope} not found'); bad += 1
                    continue
            report = []
            texts[f] = apply(txt, rng[0], rng[1], ren, report)
            if report and (len(files) == 1 or scope != '*'):
                print(f'{os.path.basename(f)} [{scope}]'); print('\n'.join(report)); bad += 1
    for f, txt in texts.items():
        if not a.dry_run and txt != open(f, encoding='utf-8', newline='').read():
            open(f, 'w', encoding='utf-8', newline='').write(txt)
            print('updated', os.path.relpath(f, ROOT))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
