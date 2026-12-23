"""Compiler-version sweep of a list of functions.

Usage (repository root): python tools/match/ccsweep.py out.tsv PART:UNIT:FUNC [...] [--flags "-O2" ...]
Compiles each unit with every mwccarm under SDKDIR/mwccarm (NIOUFW_CC) and every extra flag set given
with --flags (default: none), and writes one line per (function, compiler, flags) with the code diff
(-1 = compile error / function not found). The unit files are not modified."""
import os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check

args = sys.argv[1:]
out = args.pop(0)
flags = ['']
if '--flags' in args:
    i = args.index('--flags')
    flags = args[i + 1:]
    args = args[:i]
root = os.path.join(check.SDKDIR, 'mwccarm')
ccs = []
for major in sorted(os.listdir(root)):
    d = os.path.join(root, major)
    if os.path.isdir(d):
        for minor in sorted(os.listdir(d)):
            if os.path.exists(os.path.join(d, minor, 'mwccarm.exe')):
                ccs.append(major + '/' + minor)
with open(out, 'w') as f:
    for spec in args:
        part, unit, func = spec.split(':')
        for cc in ccs:
            for fl in flags:
                env = dict(os.environ, NIOUFW_CC=cc, NIOUFW_FLAGS=fl)
                r = subprocess.run([sys.executable, os.path.join(check.HERE, 'check.py'), '--part', part, unit],
                                   capture_output=True, text=True, env=env, stdin=subprocess.DEVNULL)
                m = re.search(r'^(OK|DIFF) +' + re.escape(func) + r' .*?code +\d+ B \(diff (\d+)\)', r.stdout, re.M)
                d = -1 if not m else (0 if m.group(1) == 'OK' else int(m.group(2)))
                f.write(f'{func}\t{cc}\t{fl}\t{d}\n')
                f.flush()
