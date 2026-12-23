"""
Byte-level diff of one compiled function against the firmware: lists the differing ranges (relocated
words masked, as check.py does) with the instructions of both sides around each range. Shorter than
check.py --asm for long functions.

Usage: python tools/match/bdiff.py --part arm9boot unit.c FUNC [--ctx 4] [--align]
       --align: diff of the instruction lists (branch / pc-relative offsets ignored), to find
       where a length difference starts
"""
import argparse
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import check  # noqa: E402
from sweep import elf_funcs  # noqa: E402


def dis(code, vma, thumb):
    import tempfile
    with tempfile.NamedTemporaryFile(delete=False, suffix='.bin') as t:
        t.write(code)
        name = t.name
    args = [check.OBJDUMP, '-D', '-b', 'binary', '-marm', '--adjust-vma=0x%x' % vma, name]
    if thumb:
        args.insert(4, '-Mforce-thumb')
    out = subprocess.run(args, capture_output=True, text=True).stdout
    os.unlink(name)
    res = {}
    for l in out.splitlines():
        p = l.split(':', 1)
        if len(p) == 2 and p[0].strip() and all(c in '0123456789abcdef' for c in p[0].strip()):
            res[int(p[0], 16)] = p[1].split('\t', 2)[-1].strip()
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('unit')
    ap.add_argument('func')
    ap.add_argument('--ctx', type=int, default=4)
    ap.add_argument('--align', action='store_true')
    a = ap.parse_args()
    obj = os.path.join(HERE, '_bdiff.o')
    ok, log = check.compile_unit(a.part, a.unit, obj)
    if not ok:
        print(log[-2000:])
        return
    b, m = elf_funcs(open(obj, 'rb').read())[a.func]
    addr, gsize, mode = check.firmware_addrs(a.part)[a.func]
    m = check.mask_blx(b, m, mode)
    base = check.PARTS[a.part][1]
    fw = open(check.DUMP + check.PARTS[a.part][0], 'rb').read()[addr - base: addr - base + len(b)]
    bad = [i for i in range(min(len(b), len(fw))) if (b[i] & m[i]) != (fw[i] & m[i])]
    print(f'{a.func}: compiled {len(b)} B, firmware size {gsize}, {len(bad)} differing bytes')
    if not bad:
        return
    thumb = mode != 'arm'
    dc, df = dis(b, 0, thumb), dis(fw, 0, thumb)
    if a.align:
        import difflib
        import re

        def norm(d):
            out = []
            for off in sorted(d):
                if off >= gsize:
                    break
                t = re.sub(r'\s*@.*$', '', d[off])
                t = re.sub(r'0x[0-9a-f]+|#-?\d+', '#', t) if re.match(r'(b|bl|blx|ldr)\b|b[a-z]{2}(\.n|\.w)?\b', t) else t
                out.append((off, t))
            return out
        nf, nc = norm(df), norm(dc)
        sm = difflib.SequenceMatcher(a=[t for _, t in nf], b=[t for _, t in nc], autojunk=False)
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == 'equal':
                continue
            print(f'--- {tag} fw[{nf[i1][0] if i1 < len(nf) else gsize:#x}] ours[{nc[j1][0] if j1 < len(nc) else len(b):#x}]')
            for k in range(i1, i2):
                print(f'  - {nf[k][0]:04x}  {nf[k][1]}')
            for k in range(j1, j2):
                print(f'  + {nc[k][0]:04x}  {nc[k][1]}')
        return
    ranges, s = [], bad[0]
    for x, y in zip(bad, bad[1:] + [None]):
        if y is None or y - x > 8:
            ranges.append((s, x))
            s = y
    for s, e in ranges[:12]:
        lo, hi = max(0, s - 2 * a.ctx), e + 2 * a.ctx
        print(f'--- bytes {s:#x}..{e:#x}')
        for off in range(lo & ~1, hi + 1, 2):
            if off in df or off in dc:
                mark = '*' if any(s <= q <= e for q in range(off, off + 4)) else ' '
                print(f' {mark}{off:04x}  fw: {df.get(off, ""):32s} | ours: {dc.get(off, "")}')
    if len(ranges) > 12:
        print(f'... {len(ranges) - 12} more ranges')


if __name__ == '__main__':
    main()
