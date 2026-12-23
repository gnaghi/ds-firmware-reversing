"""Run from the repository root.
subtry.py PART UNIT FUNC VARIANTS.py
VARIANTS.py defines VARIANTS = {key: function(text) -> text} applied to the whole unit text.
Prints FUNC diff and OK count per variant (--asm: also the instruction-line score of asmdiff.py); restores the unit."""
import subprocess, sys, re
part, unit, func, vf = sys.argv[1:5]
orig = open(unit, encoding='latin-1').read()
ns = {}
exec(open(vf).read(), ns)
try:
    for key, fn in ns['VARIANTS'].items():
        text = fn(orig)
        if text == orig:
            print(f'[{key}] (no change)')
            continue
        open(unit, 'w', encoding='latin-1').write(text)
        r = subprocess.run([sys.executable, 'tools/match/check.py', '--part', part, unit], capture_output=True, text=True)
        out = r.stdout
        nok = sum(1 for l in out.splitlines() if l.startswith('OK'))
        m = [l.strip() for l in out.splitlines() if re.search(r'^(OK|DIFF) +' + re.escape(func) + r' ', l)]
        if not m:
            m = [(r.stdout + r.stderr)[-300:]]
        sc = ''
        if '--asm' in sys.argv:
            r2 = subprocess.run([sys.executable, 'tools/match/asmdiff.py', '--part', part, unit, func, '--score'],
                                capture_output=True, text=True, stdin=subprocess.DEVNULL)
            sc = r2.stdout.strip()
        print(f'[{key}] ok={nok} {sc} {m[0][:110]}')
finally:
    open(unit, 'w', encoding='latin-1').write(orig)
