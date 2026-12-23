"""
Compile-and-compare helper used by the sweep scripts: run(part, src, extra) compiles one unit with
check.py's flags (extra = additional compiler options, e.g. -I of another SDK tree) and compares every
function with the firmware bytes at its Ghidra address; asm(part, src, extra, names) prints the assembly
diff of the named functions. Objects are written next to this file.
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check
from sweep import elf_funcs
S = os.path.dirname(os.path.abspath(__file__))
def run(part, src, extra=(), show=True, only=None):
    obj = os.path.join(S, os.path.basename(src)[:-2] + '.o')
    ok, log = check.compile_unit(part, src, obj, extra=list(extra))
    if not ok:
        print('COMPILE FAIL', src); print(log[-3000:]); return {}
    fw = open(check.DUMP + check.PARTS[part][0], 'rb').read(); base = check.PARTS[part][1]
    addrs = check.firmware_addrs(part); res = {}
    for name, (b, m) in elf_funcs(open(obj, 'rb').read()).items():
        if name not in addrs: continue
        if only and name not in only: continue
        addr, gsize, mode = addrs[name]
        m = check.mask_blx(b, m, mode)
        tgt = fw[addr - base: addr - base + len(b)]
        n = min(gsize, len(b))
        cd = sum(1 for x, y, mm in zip(b[:n], tgt[:n], m[:n]) if (x & mm) != (y & mm))
        pd = sum(1 for x, y, mm in zip(b[n:], tgt[n:], m[n:]) if (x & mm) != (y & mm))
        szok = len(b) >= gsize or (gsize - len(b) < 8 and cd == 0)
        st = 'OK' if cd == 0 and pd == 0 and szok else 'DIFF'
        res[name] = (st, cd, pd, gsize, len(b))
        if show: print(f'{st:4s} {name:34s} @{addr:08x} code {gsize} (diff {cd}) pool {len(b)-n} (diff {pd})')
    return res
if __name__ == '__main__':
    part = sys.argv[1]; extra = [a for a in sys.argv[3:]]
    run(part, sys.argv[2], extra)

def asm(part, src, extra=(), names=()):
    import difflib
    obj = os.path.join(S, os.path.basename(src)[:-2] + '.o')
    ok, log = check.compile_unit(part, src, obj, extra=list(extra))
    if not ok: print(log[-2000:]); return
    fw = open(check.DUMP + check.PARTS[part][0], 'rb').read(); base = check.PARTS[part][1]
    addrs = check.firmware_addrs(part)
    for name, (b, m) in elf_funcs(open(obj, 'rb').read()).items():
        if name not in names or name not in addrs: continue
        addr, gsize, mode = addrs[name]
        print('=====', name)
        left = check.disasm_obj(obj, name); right = check.disasm_fw(part, addr, gsize, mode == 'thumb')
        for l in difflib.unified_diff(right, left, 'firmware', 'compiled', lineterm='', n=1): print('  ' + l)
        n = min(gsize, len(b)); tgt = fw[addr - base: addr - base + len(b)]
        print('  fw pool  : ' + ' '.join(f'{int.from_bytes(tgt[i:i+4], "little"):08x}' for i in range(n, len(tgt), 4)))
        print('  obj pool : ' + ' '.join(f'{int.from_bytes(b[i:i+4], "little"):08x}' + ('*' if m[i] != 0xff else '') for i in range(n, len(b), 4)))
