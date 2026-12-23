"""
Try several source variants of one function and report check.py results.

The variants file holds full function definitions, each preceded by a line '//== NAME'.
Each variant replaces FUNC in the unit (the unit is restored afterwards) and the unit is checked;
the status of every function of REPORT (comma list) and the total OK count are printed.

Usage: python tools/match/trybody.py <part> <unit.c> <FUNC> <variants.c> <REPORT1,REPORT2,...>
"""
import sys, subprocess, re
sys.path.insert(0, __import__('os').path.dirname(__import__('os').path.abspath(__file__)))
from wm_oldify import find_func
part, unit, func, vf, rep = sys.argv[1:6]
rep = rep.split(',')
orig = open(unit, encoding='latin-1').read()
s = '\n' + orig
a, b = find_func(s, func); a -= 1; b -= 1
blocks = re.split(r'^//== *(\S+)\s*$', open(vf, encoding='latin-1').read(), flags=re.M)[1:]
try:
    for name, body in zip(blocks[::2], blocks[1::2]):
        open(unit, 'w', encoding='latin-1').write(orig[:a] + body.strip('\n') + orig[b:])
        r = subprocess.run(['python', 'tools/match/check.py', '--part', part, unit], capture_output=True, text=True).stdout
        res = []
        for f in rep:
            ln = [l for l in r.splitlines() if re.match(r'^(OK|DIFF) +' + re.escape(f) + r' ', l)]
            res.append(f + ':' + ('OK' if ln and ln[0].startswith('OK') else (re.search(r'diff (\d+)', ln[0]).group(1) if ln else '?')))
        nok = sum(l.startswith('OK') for l in r.splitlines())
        print(f'{name:6s} OK={nok:3d} ' + ' '.join(res))
finally:
    open(unit, 'w', encoding='latin-1').write(orig)
