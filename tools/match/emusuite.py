"""Runs every test of tools/match/emucheck_suite.txt (or another file) and summarises the results.

Usage (repository root): python tools/match/emusuite.py [suite.txt] [--filter TEXT]
A test passes when every trial is identical, the compiled copy ran in at least one trial and at least
one trial returned normally (a fault common to both runs is not a pass)."""
import os, re, shlex, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
args = sys.argv[1:]
flt = None
if '--filter' in args:
    i = args.index('--filter'); flt = args[i + 1]; del args[i:i + 2]
suite = args[0] if args else os.path.join(HERE, 'emucheck_suite.txt')
fails = 0
for line in open(suite, encoding='utf-8'):
    line = line.strip()
    if not line or line.startswith('#') or (flt and flt not in line):
        continue
    r = subprocess.run([sys.executable, os.path.join(HERE, 'emucheck.py')] + shlex.split(line),
                       capture_output=True, text=True, stdin=subprocess.DEVNULL)
    last = (r.stdout.strip().splitlines() or [r.stderr.strip()[-200:]])[-1]
    m = re.search(r'(\d+)/(\d+) identical \(compiled copy executed in (\d+), normal return in (\d+)\)', last)
    ok = bool(m) and m.group(1) == m.group(2) and int(m.group(3)) > 0 and int(m.group(4)) > 0
    fails += not ok
    print(('PASS ' if ok else 'FAIL ') + last)
print(f'{fails} failing test(s)')
sys.exit(1 if fails else 0)
