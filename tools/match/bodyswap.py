"""Tries the body of one function taken from every reference OpenSSL / SSLeay tree.

Usage (repository root): python tools/match/bodyswap.py PART UNIT.c FUNC
For every sdk/openssl-* and sdk/ssleay-* tree, the definition of FUNC (K&R or ANSI, found in any
crypto/bn/*.c file) replaces the active definition in UNIT.c (the one compiled, i.e. the
NIOUFW_NITROCRYPTO form when there is one), the unit is checked and the code diff and the
instruction scores (exact / registers hidden, asmdiff.py --score) are printed. The unit is restored."""
import glob, os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import check


def find_def(text, func):
    """(start, end) of the definition of func: header line(s) to the closing brace."""
    for m in re.finditer(r'^[A-Za-z_][^\n;]*\b' + re.escape(func) + r'\s*\(([^;{]*?)\)\s*\n((?:[^\n;{]*;\s*\n)*)\s*\{', text, re.M):
        a = m.start()
        depth = 0
        i = text.index('{', m.end() - 1)
        while i < len(text):
            if text[i] == '{':
                depth += 1
            elif text[i] == '}':
                depth -= 1
                if depth == 0:
                    return a, i + 1
            i += 1
    return None


def active_def(text, func):
    """The definition compiled under NIOUFW_NITROCRYPTO when the unit has two."""
    m = re.search(r'#ifdef NIOUFW_NITROCRYPTO\n', text)
    defs = []
    pos = 0
    while True:
        r = find_def(text[pos:], func)
        if not r:
            break
        defs.append((pos + r[0], pos + r[1]))
        pos += r[1]
    if not defs:
        return None
    for a, b in defs:
        before = text[:a]
        if before.rfind('#ifdef NIOUFW_NITROCRYPTO') > before.rfind('#else') and before.rfind('#ifdef NIOUFW_NITROCRYPTO') > before.rfind('#endif'):
            return a, b
    return defs[0]


def main():
    part, unit, func = sys.argv[1:4]
    orig = open(unit, encoding='latin-1').read()
    act = active_def(orig, func)
    assert act, 'definition not found in the unit'
    trees = sorted(glob.glob(os.path.join(check.SDKDIR, 'openssl-*')) + glob.glob(os.path.join(check.SDKDIR, 'ssleay-*')))
    try:
        for tree in trees:
            for f in sorted(glob.glob(os.path.join(tree, 'crypto', 'bn', '*.c'))):
                t = open(f, encoding='latin-1').read()
                r = find_def(t, func)
                if not r:
                    continue
                body = t[r[0]:r[1]]
                open(unit, 'w', encoding='latin-1').write(orig[:act[0]] + body + orig[act[1]:])
                out = subprocess.run([sys.executable, os.path.join(HERE, 'check.py'), '--part', part, unit],
                                     capture_output=True, text=True, stdin=subprocess.DEVNULL).stdout
                m = re.search(r'^(OK|DIFF) +' + re.escape(func) + r' .*?code +\d+ B \(diff (\d+)\)', out, re.M)
                sc = subprocess.run([sys.executable, os.path.join(HERE, 'asmdiff.py'), '--part', part, unit, func, '--score'],
                                    capture_output=True, text=True, stdin=subprocess.DEVNULL).stdout.strip()
                status = (m.group(1) + ' diff ' + m.group(2)) if m else 'compile error'
                print(f'{os.path.basename(tree):16s} {os.path.basename(f):12s} {status:14s} {sc}')
                break
    finally:
        open(unit, 'w', encoding='latin-1').write(orig)


if __name__ == '__main__':
    main()
