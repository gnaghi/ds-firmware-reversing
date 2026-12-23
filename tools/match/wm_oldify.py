"""
Make the NIOUFW_WM_OLD variant of WM ARM7 functions (firmware WM, NITRO SDK 2.0RC3 era):
the old sources reach the status through the ARM7 buffer at every access
(`WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf; ... p->status->x`, seen in the 2.0RC3 mongoose
component) where the 3.x sources cache `WMStatus *status = WMSP_GetStatusStructure();`.

The function is duplicated as  #ifdef NIOUFW_WM_OLD <old copy> #else <original> #endif.
Extra literal replacements for the old copy: --sub 'old=>new' (repeatable).

Usage: python tools/match/wm_oldify.py <unit.c> FUNC [FUNC...] [--sub 'a=>b'] [--keep-sys]
"""
import argparse
import re


def find_func(s, name):
    m = re.search(r'\n((?:static\s+)?[A-Za-z_][\w \*]*?\b' + re.escape(name) + r'\s*\([^;{]*\)\s*)\{', s)
    if not m:
        raise SystemExit(f'{name}: definition not found')
    start = m.start() + 1
    i = m.end() - 1
    depth = 0
    j = i
    # comment- and string-aware: Shift-JIS comments can contain '{' / '}' bytes
    while True:
        c = s[j]
        if s.startswith('//', j):
            j = s.index('\n', j)
            continue
        if s.startswith('/*', j):
            j = s.index('*/', j) + 2
            continue
        if c in '"\'':
            k = j + 1
            while s[k] != c:
                k += 2 if s[k] == '\\' else 1
            j = k + 1
            continue
        if c == '{':
            depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0:
                return start, j + 1
        j += 1


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('unit')
    ap.add_argument('funcs', nargs='+')
    ap.add_argument('--sub', action='append', default=[])
    ap.add_argument('--keep-sys', action='store_true', help='keep a WMSPWork *sys declaration')
    a = ap.parse_args()
    s = open(a.unit, encoding='latin-1').read()
    for name in a.funcs:
        start, end = find_func(s, name)
        body = s[start:end]
        if '#ifdef NIOUFW_WM_OLD' in s[max(0, start - 30):start]:
            print(f'{name}: already done')
            continue
        old = body
        old = re.sub(r'WMStatus\s*\*\s*status\s*=\s*WMSP_GetStatusStructure\(\);',
                     'WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;', old)
        old = re.sub(r'(?<![\w>.])status->', 'p->status->', old)
        if not a.keep_sys:
            old = re.sub(r'\n\s*WMSPWork\s*\*\s*sys\s*=\s*WMSP_GetSystemWork\(\);', '', old)
        for sub in a.sub:
            x, y = sub.split('=>', 1)
            if x not in old:
                raise SystemExit(f'{name}: --sub pattern not found: {x}')
            old = old.replace(x, y)
        s = s[:start] + '#ifdef NIOUFW_WM_OLD\n' + old + '\n#else\n' + body + '\n#endif' + s[end:]
        print(f'{name}: done')
    open(a.unit, 'w', encoding='latin-1').write(s)


if __name__ == '__main__':
    main()
