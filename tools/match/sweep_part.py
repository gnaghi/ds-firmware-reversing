"""
Compile every SDK unit of a part with check.py and write one line per function (name@addr unit
status) so that two sweeps can be diffed (before/after a header or structure change).

Usage: python tools/match/sweep_part.py --part arm7boot --out before.tsv
       ... change a private header ...
       python tools/match/sweep_part.py --part arm7boot --out after.tsv ; diff before.tsv after.tsv
"""
import argparse, glob, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('--out', required=True)
    ap.add_argument('--arm-units', default='crt0', help='comma list of unit basenames compiled as ARM')
    a = ap.parse_args()
    res = {}
    for f in sorted(glob.glob(os.path.join(ROOT, 'src', 'match', a.part, 'sdk', '*', '*.c'))):
        unit = os.path.relpath(f, ROOT).replace(os.sep, '/')
        cmd = [sys.executable, os.path.join(ROOT, 'tools', 'match', 'check.py'), '--part', a.part, f]
        if os.path.basename(f)[:-2] in a.arm_units.split(','):
            cmd.append('--arm')
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode == 1:
            res[unit + ' <COMPILE-FAIL>'] = 'FAIL'
        for l in r.stdout.splitlines():
            m = re.match(r'(OK |DIFF) (\S+)\s+@([0-9a-f]{8})', l)
            if m:
                res[f'{m.group(2)}@{m.group(3)} {unit}'] = m.group(1).strip()
    with open(a.out, 'w') as fo:
        fo.write(''.join(f'{k}\t{v}\n' for k, v in sorted(res.items())))
    n = lambda s: sum(1 for v in res.values() if v == s)
    print(f"{a.out}: OK {n('OK')}  DIFF {n('DIFF')}  FAIL {n('FAIL')}")


if __name__ == '__main__':
    main()
