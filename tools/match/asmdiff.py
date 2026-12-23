"""
Side-by-side diff of one function (firmware vs compiled) with branch targets, literal-pool offsets
and call targets hidden, so that only the real instruction differences remain. Option --regs also
hides the register numbers (to see whether a mismatch is only the register allocation).

Usage: python tools/match/asmdiff.py --part arm9gui UNIT.c FUNCTION [--regs] [--context 2] [--score]
"""
import argparse
import difflib
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))


def norm(line, regs):
    line = re.sub(r'\s*@.*', '', line)
    line = re.sub(r'^(b[a-z]*(?:\.n|\.w)?|blx?)\s+.*', r'\1', line)
    line = re.sub(r'\[pc, #\d+\]', '[pc]', line)
    if regs:
        line = re.sub(r'\br\d+\b', 'r', line)
    return line.strip()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('unit')
    ap.add_argument('function')
    ap.add_argument('--regs', action='store_true')
    ap.add_argument('--context', type=int, default=2)
    ap.add_argument('--score', action='store_true', help='print only the number of differing instruction lines (exact / registers hidden)')
    a = ap.parse_args()
    out = subprocess.run([sys.executable, os.path.join(HERE, 'check.py'), '--part', a.part, a.unit, '--asm'],
                         capture_output=True, text=True).stdout
    m = re.search(r'^(DIFF|OK)\s+' + re.escape(a.function) + r'\s.*$', out, re.M)
    if not m:
        sys.exit('function not in the check output')
    if m.group(1) == 'OK':
        print('OK' if not a.score else 'score 0 0')
        return
    block = out[m.end():].split('\n')
    fw, co = [], []
    for l in block[1:]:
        if re.match(r'^(OK|DIFF)\s', l) or l.startswith('    firmware pool'):
            break
        if l.startswith('    ---') or l.startswith('    +++') or l.startswith('    @@'):
            continue
        if l.startswith('    -'):
            fw.append(l[5:])
        elif l.startswith('    +'):
            co.append(l[5:])
        elif l.startswith('     '):
            fw.append(l[5:])
            co.append(l[5:])
    if a.score:
        res = []
        for regs in (False, True):
            f2 = [norm(x, regs) for x in fw if not x.startswith('.word')]
            c2 = [norm(x, regs) for x in co if not x.startswith('.word')]
            res.append(sum(1 for d in difflib.unified_diff(f2, c2, lineterm='', n=0)
                           if d[:1] in '+-' and not d.startswith(('+++', '---'))))
        print('score %d %d' % tuple(res))
        return
    fw = [norm(x, a.regs) for x in fw if not x.startswith('.word')]
    co = [norm(x, a.regs) for x in co if not x.startswith('.word')]
    for d in difflib.unified_diff(fw, co, 'firmware', 'compiled', lineterm='', n=a.context):
        print(d)


if __name__ == '__main__':
    main()
