"""
Brute-force the declaration order of the locals of one function: mwccarm colours the registers in the
order of the declarations, so a function that differs only by its register allocation often matches
with another order. Every group of consecutive declaration lines of the function (the top block and
the inner blocks) is permuted; the combinations are tried until one matches (or --max is reached).

Usage: python tools/match/perm_decls.py --part arm9gui UNIT.c FUNCTION [--max 2000] [--apply]
       (--apply writes the first matching order into UNIT.c)
"""
import argparse
import itertools
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))

DECL = re.compile(r'^\s+(?:register\s+|static\s+|const\s+|volatile\s+|unsigned\s+|signed\s+)*'
                  r'[A-Za-z_]\w*(?:\s+const)?[\s\*]+\**\s*[A-Za-z_]\w*(?:\[[^\]]*\])?'
                  r'(?:\s*=\s*[^;]+)?(?:\s*,\s*\**\s*[A-Za-z_]\w*(?:\[[^\]]*\])?(?:\s*=\s*[^;,]+)?)*;\s*(?://.*|/\*.*\*/)?$')
NOT_DECL = re.compile(r'^\s+(return|goto|break|continue|case|default|else|if|for|while|do|switch)\b')


def find_function(src, name):
    m = re.search(r'^[A-Za-z_][^\n;#=]*\b' + re.escape(name) + r'\s*\([^;{]*\)\s*\n?\{', src, re.M)
    if not m:
        sys.exit(f'{name}: definition not found')
    # closing brace by depth (also handles the OpenSSL style with an indented brace)
    depth = 0
    for i in range(m.end() - 1, len(src)):
        if src[i] == '{':
            depth += 1
        elif src[i] == '}':
            depth -= 1
            if depth == 0:
                return m.start(), src.index('\n', i) + 1
    sys.exit(f'{name}: end of definition not found')


def decl_groups(lines):
    groups, cur = [], []
    for i, l in enumerate(lines):
        if DECL.match(l) and not NOT_DECL.match(l) and '(' not in l.split('=')[0]:
            cur.append(i)
        else:
            if len(cur) > 1:
                groups.append(cur)
            cur = []
    if len(cur) > 1:
        groups.append(cur)
    return groups


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('unit')
    ap.add_argument('function')
    ap.add_argument('--max', type=int, default=2000)
    ap.add_argument('--apply', action='store_true')
    a = ap.parse_args()
    src = open(a.unit, encoding='latin-1').read()
    i0, i1 = find_function(src, a.function)
    lines = src[i0:i1].split('\n')
    groups = decl_groups(lines)
    if not groups:
        sys.exit('no group of declarations to permute')
    for g in groups:
        print('group:', ' | '.join(lines[i].strip() for i in g))
    tmp = os.path.join(os.path.dirname(a.unit), '_pd_' + os.path.basename(a.unit))
    perms = [list(itertools.permutations(g)) for g in groups]
    best = None
    try:
        for n, combo in enumerate(itertools.product(*perms)):
            if n >= a.max:
                break
            new = list(lines)
            for g, order in zip(groups, combo):
                for dst, srcl in zip(g, order):
                    new[dst] = lines[srcl]
            body = '\n'.join(new)
            open(tmp, 'w', encoding='latin-1').write(src[:i0] + body + src[i1:])
            out = subprocess.run([sys.executable, os.path.join(HERE, 'check.py'), '--part', a.part, tmp],
                                 capture_output=True, text=True).stdout
            m = re.search(r'^(OK|DIFF)\s+' + re.escape(a.function) + r'\s.*?\(diff (\d+)\)', out, re.M)
            if not m:
                continue
            d = 0 if m.group(1) == 'OK' else int(m.group(2))
            if best is None or d < best[0]:
                best = (d, body)
                print(f'#{n}: diff {d}')
            if m.group(1) == 'OK':
                break
    finally:
        if os.path.exists(tmp):
            os.remove(tmp)
    if best and best[0] == 0 and a.apply:
        open(a.unit, 'w', encoding='latin-1').write(src[:i0] + best[1] + src[i1:])
        print('applied')


if __name__ == '__main__':
    main()
