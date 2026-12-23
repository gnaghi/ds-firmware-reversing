"""Run from the repository root.
linetry.py PART UNIT FUNC VARIANTS
VARIANTS: first block = exact text to replace (before the first '//== key' line), then blocks
'//== key' with the replacement text. Prints FUNC diff and the unit OK count per variant."""
import subprocess, sys, re
part, unit, func, vf = sys.argv[1:5]
orig = open(unit, encoding='latin-1').read()
parts = re.split(r'^//== *(\S+).*\n', open(vf, encoding='latin-1').read(), flags=re.M)
old = parts[0].rstrip('\n')
assert orig.count(old) == 1, ('old text count', orig.count(old))
try:
    for i in range(1, len(parts), 2):
        key, new = parts[i], parts[i + 1].rstrip('\n')
        open(unit, 'w', encoding='latin-1').write(orig.replace(old, new))
        r = subprocess.run([sys.executable, 'tools/match/check.py', '--part', part, unit], capture_output=True, text=True)
        out = r.stdout
        nok = sum(1 for l in out.splitlines() if l.startswith('OK'))
        m = [l.strip() for l in out.splitlines() if re.search(r'^(OK|DIFF) +' + re.escape(func) + r' ', l)]
        if not m:
            m = [(r.stdout + r.stderr)[-400:]]
        print(f'[{key}] ok={nok} {m[0][:110]}')
finally:
    open(unit, 'w', encoding='latin-1').write(orig)
