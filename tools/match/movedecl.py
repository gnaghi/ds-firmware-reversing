"""Run from the repository root.
movedecl.py PART UNIT FUNC "decl line substring" [--apply]
Moves one local declaration line of FUNC to every position of the declaration block (contiguous
lines after the opening brace up to the first blank line) and runs check.py for each; prints the
code diff of FUNC and the unit OK count. With --apply, keeps the best (exact first) placement."""
import subprocess, sys, re
part, unit, func, needle = sys.argv[1:5]
apply = '--apply' in sys.argv
src = open(unit, encoding='latin-1').read()
lines = src.split('\n')
# locate function definition
start = None
for i, l in enumerate(lines):
    if re.match(r'^\S.*\b' + re.escape(func) + r'\s*\(', l) and not l.rstrip().endswith(';'):
        j = i
        while '{' not in lines[j] and ';' not in lines[j]:
            j += 1
        if lines[j].strip() == '{':
            start = j + 1
assert start is not None, 'function not found'
end = start
while lines[end].strip() != '':
    end += 1
decls = lines[start:end]
idx = [k for k, l in enumerate(decls) if needle in l]
assert len(idx) == 1, idx
moved = decls.pop(idx[0])

def run(text):
    open(unit, 'w', encoding='latin-1').write(text)
    r = subprocess.run([sys.executable, 'tools/match/check.py', '--part', part, unit], capture_output=True, text=True)
    out = r.stdout
    nok = sum(1 for l in out.splitlines() if l.startswith('OK'))
    m = [l for l in out.splitlines() if re.search(r'\b' + re.escape(func) + r'\b', l)]
    d = 9999
    if m:
        mm = re.search(r'diff (\d+)\).*pool.*diff (\d+)\)', m[0])
        if mm:
            d = int(mm.group(1)) + int(mm.group(2))
        if m[0].startswith('OK'):
            d = 0
    return nok, d

best = None
try:
    for pos in range(len(decls) + 1):
        nd = decls[:pos] + [moved] + decls[pos:]
        text = '\n'.join(lines[:start] + nd + lines[end:])
        nok, d = run(text)
        print(f'pos {pos:2d}: diff {d} ok {nok}')
        if best is None or d < best[0]:
            best = (d, text, pos)
finally:
    if apply and best:
        open(unit, 'w', encoding='latin-1').write(best[1])
        print('applied pos', best[2], 'diff', best[0])
    else:
        open(unit, 'w', encoding='latin-1').write(src)
