"""
Disassemble firmware functions with their literal pools resolved, for writing matching C by hand.

Each instruction is printed as objdump gives it, plus:
  - for a pc-relative load, the loaded word and what it is (function name from the Ghidra export,
    hardware register / firmware variable name from src/dat_map_hw.txt, else the raw value);
  - for a bl/blx, the name of the target function.
The literal pool words that follow the code are not printed (they appear on the loads).

Usage: python tools/match/fwdis.py --part arm9boot ADDR|NAME [ADDR|NAME ...]
"""
import argparse
import os
import re
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import check  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(HERE))


def load_funcs(part):
    funcs = {}
    for l in open(os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{part}.tsv'), encoding='utf-8', errors='replace'):
        c = l.rstrip('\n').split('\t')
        if len(c) >= 4:
            funcs[int(c[0], 16)] = (c[1], int(c[2]), c[3] == 'thumb')
    return funcs


def load_regs():
    regs = {}
    p = os.path.join(ROOT, 'src', 'dat_map_hw.txt')
    if os.path.exists(p):
        for l in open(p, encoding='utf-8', errors='replace'):
            m = re.match(r'\s*DAT_\w+\s*=\s*0x([0-9a-fA-F]+)\s*->\s*PTR_(\w+)', l)
            if m:
                regs.setdefault(int(m.group(1), 16), m.group(2))
    return regs


# parts linked together: a call / pointer may target a function of the other part
LINKED = {'arm9boot': 'arm9gui', 'arm9gui': 'arm9boot', 'arm7boot': 'arm7gui', 'arm7gui': 'arm7boot'}


def describe(v, funcs, regs, base, size, other=None):
    if (v & ~1) in funcs and base <= v < base + size:
        return funcs[v & ~1][0] + ('' if v & 1 else ' (arm)')
    if other and (v & ~1) in other:
        return other[v & ~1][0] + ('' if v & 1 else ' (arm)')
    if v in regs:
        return regs[v]
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('funcs', nargs='+')
    a = ap.parse_args()
    binf, base = check.PARTS[a.part][0], check.PARTS[a.part][1]
    img = open(check.DUMP + binf, 'rb').read()
    funcs = load_funcs(a.part)
    byname = {v[0]: k for k, v in funcs.items()}
    other = load_funcs(LINKED[a.part]) if a.part in LINKED else {}
    regs = load_regs()
    for f in a.funcs:
        addr = byname[f] if f in byname else int(f, 16)
        name, size, thumb = funcs[addr]
        nxt = [k for k in funcs if k > addr]
        end = min(nxt) if nxt else addr + size      # Ghidra sizes are often short: go to the next function
        args = [check.OBJDUMP, '-D', '-b', 'binary', '-marm', '--adjust-vma=0x%x' % base,
                '--start-address=0x%x' % addr, '--stop-address=0x%x' % end, check.DUMP + binf]
        if thumb:
            args.insert(4, '-Mforce-thumb')
        out = subprocess.run(args, capture_output=True, text=True).stdout
        print(f'== {name} @{addr:08x} size {size} (to next: {end - addr}) {"thumb" if thumb else "arm"}')
        lines = []
        for l in out.splitlines():
            m = re.match(r'\s*([0-9a-f]+):\s+([0-9a-f ]+?)\s{2,}(.*)$', l)
            if m:
                lines.append((int(m.group(1), 16), m.group(3).split(';')[0].split('@')[0].strip()))
        pool = set()
        for ia, ins in lines:
            lm = re.search(r'\[pc, #(\d+)\]', ins)
            if lm and ins.startswith('ldr'):
                lit = ((ia + 4) & ~3 if thumb else ia + 8) + int(lm.group(1))
                pool.update(range(lit, lit + 4))
        skip = set()
        for k, (ia, ins) in enumerate(lines):
            # mwccarm Thumb switch: add r0, pc ; ldrh r0, [r0, #8] ; ... ; add r0, pc ; bx r0, then a halfword table
            if thumb and ins.startswith('bx') and k >= 4 and lines[k - 1][1].startswith('add') and 'pc' in lines[k - 1][1]:
                cm = [lines[j][1] for j in range(max(0, k - 12), k) if lines[j][1].startswith("cmp")]
                n = int(re.search(r'#(\d+)', cm[-1]).group(1)) + 1 if cm else 0
                tbl = ia + 2
                base_pc = lines[k - 1][0] + 4
                tg = []
                for j in range(n):
                    off = struct.unpack_from('<h', img, tbl + 2 * j - base)[0]
                    tg.append('%d:%04x' % (j, (base_pc + off) & 0xffff))
                    skip.update(range(tbl + 2 * j, tbl + 2 * j + 2))
                lines[k] = (ia, ins + '   ; switch ' + ' '.join(tg))
        for ia, ins in lines:
            if ia in pool or ia in skip:
                continue
            note = ''
            lm = re.search(r'\[pc, #(\d+)\]', ins)
            if lm and ins.startswith('ldr'):
                pc = (ia + 4) & ~3 if thumb else ia + 8
                lit = pc + int(lm.group(1))
                if base <= lit < base + len(img) - 3:
                    v = struct.unpack_from('<I', img, lit - base)[0]
                    d = describe(v, funcs, regs, base, len(img), other)
                    note = f'  ; ={v:#010x}' + (f' {d}' if d else '')
            bm = re.match(r'(bl|blx|b\w*)\s+0x([0-9a-f]+)', ins)
            if bm:
                t = int(bm.group(2), 16)
                if t in funcs and not (addr <= t < end):
                    note = f'  ; {funcs[t][0]}'
                elif t in other:
                    note = f'  ; {other[t][0]}'
            print(f'  {ia & 0xffff:04x}: {ins}{note}')


if __name__ == '__main__':
    main()
