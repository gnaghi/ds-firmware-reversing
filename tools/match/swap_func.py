"""
Try another source version of one function inside a unit: copies <unit.c> to a temporary file next to it,
replaces the body of FUNC with the body taken from <other.c>, and diffs it against the firmware at ADDR.

Usage: python tools/match/swap_func.py --part arm7boot <unit.c> <other.c> FUNC ADDR [--keep]
"""
import argparse, os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))


def extract(text, func):
    """Return (start, end) of the definition of func; comments and strings are skipped when counting
    braces (Shift-JIS comments may contain brace bytes)."""
    m = re.search(r'^[^\n;{}]*\b' + re.escape(func) + r'\s*\([^;{]*\)\s*\{', text, re.M)
    if not m:
        raise SystemExit(f'{func} not found')
    i = m.start()
    j = m.end() - 1
    n = len(text)
    depth = 0
    while j < n:
        if text.startswith('//', j):
            k = text.find('\n', j)
            j = n if k < 0 else k
            continue
        if text.startswith('/*', j):
            j = text.find('*/', j + 2) + 2
            continue
        c = text[j]
        if c == '"' or c == "'":
            j += 1
            while j < n and text[j] != c:
                j += 2 if text[j] == '\\' else 1
        elif c == '{':
            depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0:
                return i, j + 1
        j += 1
    raise SystemExit(f'unbalanced braces in {func}')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('unit')
    ap.add_argument('other')
    ap.add_argument('func')
    ap.add_argument('addr')
    ap.add_argument('--keep', action='store_true')
    a = ap.parse_args()
    u = open(a.unit, encoding='latin-1').read()
    o = open(a.other, encoding='latin-1').read()
    i, j = extract(u, a.func)
    k, l = extract(o, a.func)
    tmp = os.path.join(os.path.dirname(a.unit), '_swap_' + os.path.basename(a.unit))
    open(tmp, 'w', encoding='latin-1', newline='\n').write(u[:i] + o[k:l] + u[j:])
    try:
        subprocess.run([sys.executable, os.path.join(HERE, 'locate.py'), '--part', a.part, tmp,
                        '--diff', f'{a.func}@{a.addr}'])
    finally:
        if not a.keep:
            os.remove(tmp)


if __name__ == '__main__':
    main()
