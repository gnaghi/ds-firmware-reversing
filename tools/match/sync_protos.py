"""
Readability pass: copy the parameter names of function definitions into the prototypes /
extern declarations of the same functions (headers and other units), when the parameter types
are the same (only the names differ). Parameters with a function-pointer type are left alone.

Usage:
  python tools/match/sync_protos.py DIR... [--dry-run]
  (e.g. src/match/arm9boot/user src/match/arm9gui/user: definitions are collected from every .c
  of all directories, declarations are updated in every .c and .h)
"""
import argparse, glob, os, re, sys

DEF_RX = re.compile(r'^([A-Za-z_][\w \t\*]*?)\b(\w+)\s*\(([^;{}()]*(?:\([^()]*\)[^;{}()]*)*)\)\s*\n\{', re.M)
DECL_RX = re.compile(r'^([ \t]*(?:extern\s+)?[A-Za-z_][\w \t\*]*?)\b(\w+)(\s*\()([^;{}()]*(?:\([^()]*\)[^;{}()]*)*)\)(\s*;)', re.M)


def split_params(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur); cur = ''
        else:
            cur += ch
    out.append(cur)
    return [p.strip() for p in out]


def type_and_name(p):
    if '(' in p or p in ('void', '...', ''):
        return None
    m = re.match(r'^(.*?[\s\*])(\w+)(\s*\[[^\]]*\])*$', p)
    if not m or not m.group(1).strip():
        return None
    return ' '.join(m.group(1).replace('*', ' * ').split()) + (m.group(3) or ''), m.group(2)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('dirs', nargs='+')
    ap.add_argument('--dry-run', action='store_true')
    a = ap.parse_args()
    files = [f for d in a.dirs for f in glob.glob(os.path.join(d, '*.[ch]'))]
    defs = {}
    for f in files:
        if f.endswith('.c'):
            for m in DEF_RX.finditer(open(f, encoding='utf-8').read()):
                if m.group(2) in ('if', 'while', 'for', 'switch', 'return'):
                    continue
                ps = [type_and_name(p) for p in split_params(m.group(3))]
                defs.setdefault(m.group(2), ps)
    total = 0
    for f in files:
        txt = open(f, encoding='utf-8', newline='').read()
        n = 0

        def fix(m):
            nonlocal n
            ref = defs.get(m.group(2))
            if not ref:
                return m.group(0)
            params = split_params(m.group(4))
            if len(params) != len(ref):
                return m.group(0)
            out = []
            for p, r in zip(params, ref):
                tn = type_and_name(p)
                taken = {t[1] for t in map(type_and_name, params) if t}
                if tn and r and (tn[0] == r[0] or ('*' in tn[0] and '*' in r[0])) and tn[1] != r[1] and r[1] not in taken:
                    p = re.sub(r'\b' + tn[1] + r'(\s*(\[[^\]]*\])*)$', r[1] + r'\1', p)
                    n += 1
                out.append(p)
            joined = ', '.join(out)
            if '\n' in m.group(4):          # keep the original line breaks when possible
                orig = m.group(4)
                for p, q in zip(params, out):
                    orig = orig.replace(p, q, 1)
                joined = orig
            return m.group(1) + m.group(2) + m.group(3) + joined + ')' + m.group(5)

        new = DECL_RX.sub(fix, txt)
        if new != txt:
            total += n
            print(f'{os.path.basename(f)}: {n} parameter names')
            if not a.dry_run:
                open(f, 'w', encoding='utf-8', newline='').write(new)
    print('total', total)


if __name__ == '__main__':
    main()
