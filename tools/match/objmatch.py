"""
Find which firmware functions correspond to the functions of a compiled unit whose names are not
the Ghidra ones (an SDK source of another version, for instance): compares the instruction
mnemonics (operands ignored) of each function of the object with every not yet matched firmware
function of a similar size, and prints the best candidates.

Usage: python tools/match/objmatch.py --part arm9gui UNIT.c [--min 0.6]
       (compiles UNIT.c with the same options as check.py)
"""
import argparse
import difflib
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import check  # noqa: E402

OBJDUMP = check.OBJDUMP


def mnemonics(listing):
    out = []
    for l in listing.splitlines():
        m = re.match(r'^\s*[0-9a-f]+:\s+(?:[0-9a-f]{4} ?)+\s*\t(\S+)', l)
        if m and not m.group(1).startswith('.'):
            out.append(m.group(1))
    return out


def object_functions(obj):
    out = subprocess.run([OBJDUMP, '-d', '-M', 'force-thumb', obj], capture_output=True, text=True).stdout
    funcs = {}
    name = None
    for l in out.splitlines():
        m = re.match(r'^[0-9a-f]+ <(.+)>:$', l)
        if m:
            name = m.group(1)
            funcs[name] = []
            continue
        if name:
            funcs[name].append(l)
    return {k: mnemonics('\n'.join(v)) for k, v in funcs.items()}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('unit')
    ap.add_argument('--min', type=float, default=0.6)
    a = ap.parse_args()
    obj = a.unit[:-2] + '.o'
    check.compile_unit(a.part, a.unit, obj)
    funcs = object_functions(obj)
    os.remove(obj)
    binf, base = check.PARTS[a.part][0], check.PARTS[a.part][1]
    rows = []
    for l in open(os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{a.part}.tsv'), encoding='utf-8',
                  errors='replace'):
        c = l.rstrip('\n').split('\t')
        if len(c) >= 6 and '[match]' not in c[5] and '[sdkmatch' not in c[5] and c[3] == 'thumb':
            rows.append((int(c[0], 16), c[1], int(c[2])))
    fw = {}
    for addr, name, size in rows:
        out = subprocess.run([OBJDUMP, '-D', '-b', 'binary', '-m', 'arm', '-M', 'force-thumb',
                              f'--adjust-vma=0x{base:x}', f'--start-address=0x{addr:x}',
                              f'--stop-address=0x{addr + size:x}', check.DUMP + binf],
                             capture_output=True, text=True).stdout
        fw[(addr, name)] = mnemonics(out)
    for fname, mn in funcs.items():
        best = []
        for (addr, name), fmn in fw.items():
            if not fmn or abs(len(fmn) - len(mn)) > max(8, len(mn) // 3):
                continue
            r = difflib.SequenceMatcher(None, mn, fmn, autojunk=False).ratio()
            best.append((r, addr, name))
        best.sort(reverse=True)
        cand = ' '.join(f'{n}@{ad:08x}:{r:.2f}' for r, ad, n in best[:3] if r >= a.min)
        print(f'{fname:40s} {len(mn):4d}  {cand}')


if __name__ == '__main__':
    main()
