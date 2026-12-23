"""Try every order of the given case labels (followed by a fixed tail) until FUNC matches.
   python tools/match/perm_cases.py --part arm9gui UNIT FUNC tail1,tail2 label...   (tail may be "")
"""
import itertools
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))


def main():
    a = sys.argv[1:]
    part = a[a.index('--part') + 1]
    del a[a.index('--part'):a.index('--part') + 2]
    unit, func, tail, labels = a[0], a[1], [t for t in a[2].split(',') if t], a[3:]
    for p in itertools.permutations(labels):
        order = list(p) + tail
        subprocess.run([sys.executable, os.path.join(HERE, 'reorder_cases.py'), unit, func] + order, check=True)
        out = subprocess.run([sys.executable, os.path.join(HERE, 'check.py'), '--part', part, unit],
                             capture_output=True, text=True, env=dict(os.environ, PYTHONUTF8='1')).stdout
        line = [l for l in out.splitlines() if l.split()[1:2] == [func]][0]
        print(order, line[:4])
        if line.startswith('OK'):
            return


if __name__ == '__main__':
    main()
