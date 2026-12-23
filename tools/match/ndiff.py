"""Normalised diff of one compiled function against the firmware (addresses, pc-relative loads and branch
targets masked): shows only real code differences.
Usage: python tools/match/ndiff.py --part arm7boot <unit.c> NAME ADDR [--arm] [--fwsize N]"""
import argparse, difflib, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import check, harness

ap = argparse.ArgumentParser()
ap.add_argument('--part', required=True); ap.add_argument('unit'); ap.add_argument('name'); ap.add_argument('addr')
ap.add_argument('--arm', action='store_true'); ap.add_argument('--fwsize', type=int)
a = ap.parse_args()
obj = os.path.join(harness.S, 'ndiff.o')
ok, log = check.compile_unit(a.part, a.unit, obj, extra=[])
if not ok:
    print(log[-1500:]); sys.exit(1)
b, m = harness.elf_funcs(open(obj, 'rb').read())[a.name]
L = check.disasm_obj(obj, a.name)
R = check.disasm_fw(a.part, int(a.addr, 16), a.fwsize or len(b), not a.arm)
norm = lambda s: re.sub(r'\[pc, #\d+\].*|0x[0-9a-f]+|\b[0-9a-f]+ <[^>]*>|^\.word.*', 'X', s)
for l in difflib.unified_diff([norm(x) for x in R], [norm(x) for x in L], 'firmware', 'compiled', lineterm='', n=2):
    print(l)
