"""
Disassemble functions / ranges of a firmware version, naming call targets and pool words with the
v7 names projected by project.py (proj/proj_fwN.tsv), or diff a v7 function against its projection.

Usage:
  python tools/variants/vdis.py --variants <dir> --ver N --part arm9boot ADDR[:END|+LEN] [--arm]
  python tools/variants/vdis.py --variants <dir> --ver N --part arm9boot NAME   (v7 name, projected)
  python tools/variants/vdis.py --variants <dir> --ver N --part arm9boot --diff NAME [NAME ...]
  python tools/variants/vdis.py --variants <dir> --ver N --part arm9boot --diff-all   (every
        "similar" function of the part)
In diff mode, branch targets become names (or offsets inside the function) and the other
version's pool pointers are translated back to v7 values through proj/ptrmap_fwN.tsv, so only real
differences remain. Thumb is the default for raw ranges; --arm forces ARM mode.
"""
import argparse
import difflib
import os
import re
import struct
import subprocess
import tempfile

OBJDUMP = os.environ.get('DEVKITARM', 'C:/devkitPro/devkitARM') + '/bin/arm-none-eabi-objdump'
FILES = {'arm9boot': 'part1_arm9boot.bin', 'arm7boot': 'part2_arm7boot.bin',
         'arm9gui': 'part3_arm9gui.bin', 'arm7gui': 'part4_arm7wifi.bin'}
BASE7 = {'arm9boot': 0x02320000, 'arm7boot': 0x037FA800, 'arm9gui': 0x02358B20, 'arm7gui': 0x02300200}


class Ctx:
    def __init__(self, variants, ver):
        self.variants, self.ver = variants, ver
        self.names, self.byname, self.rows = {}, {}, []
        path = os.path.join(variants, 'proj', f'proj_fw{ver}.tsv')
        for line in open(path, encoding='utf-8'):
            c = line.rstrip('\n').split('\t')
            if c[0] == 'part':
                continue
            self.rows.append(c)
            if not c[5]:
                continue
            part = c[0]
            m = re.search(r'\(in (\w+)\)', c[6])
            if m:
                part = m.group(1)
            a = int(c[5], 16)
            self.names[a] = c[2]
            self.byname.setdefault(c[2], (part, a, int(c[3]), c[4], c[6]))
        self.v7byname = {}
        for c in self.rows:
            self.v7byname.setdefault(c[2], (c[0], int(c[1], 16), int(c[3]), c[4]))
        self.back = {}
        pm = os.path.join(variants, 'proj', f'ptrmap_fw{ver}.tsv')
        if os.path.exists(pm):
            cnt = {}
            for line in open(pm):
                c = line.split('\t')
                if c[0].startswith('v7'):
                    continue
                v7v, ov, n = int(c[0], 16), int(c[1], 16), int(c[3])
                if n > cnt.get(ov, 0):
                    cnt[ov] = n
                    self.back[ov] = v7v
        self.anch = sorted(self.back.items())
        s = open(os.path.join(variants, 'proj', 'summary.txt')).read()
        m = re.search(rf'fw{ver}: part3 run address ([0-9A-F]+)', s)
        self.base = dict(BASE7)
        self.base['arm9gui'] = int(m.group(1), 16)
        self.data = {k: open(os.path.join(variants, f'fw{ver}', f), 'rb').read() for k, f in FILES.items()}


def disasm(ctx, part, start, end, arm):
    data, base = ctx.data[part], ctx.base[part]
    off, n = start - base, end - start
    with tempfile.NamedTemporaryFile(delete=False, suffix='.bin') as t:
        t.write(data[off:off + n])
        tmp = t.name
    cmd = [OBJDUMP, '-D', '-b', 'binary', '-m', 'arm', f'--adjust-vma=0x{start:x}']
    if not arm:
        cmd.insert(2, '-Mforce-thumb')
    r = subprocess.run(cmd + [tmp], capture_output=True, text=True)
    os.unlink(tmp)
    out = []
    for line in r.stdout.splitlines():
        mm = re.match(r'\s*([0-9a-f]+):\t([0-9a-f ]+?)\s*\t(.*)', line)
        if not mm:
            continue
        addr, ins = int(mm.group(1), 16), mm.group(3).split('\t@')[0].replace('\t', ' ')
        note, tgt, val = '', None, None
        b = re.search(r'\b(?:bl|blx|b|b\.n|b\.w|b[a-z]{2}(?:\.n)?)\s+(?:0x)?([0-9a-f]+)$', ins)
        if b:
            tgt = int(b.group(1), 16)
            note = ctx.names.get(tgt, ctx.names.get(tgt & ~1, ''))
        p = re.search(r'\[pc, #(\d+)\]', ins)
        if p:
            pc = (addr + (8 if arm else 4)) & ~3
            la = pc + int(p.group(1))
            if base <= la < base + len(data) - 3:
                val = struct.unpack_from('<I', data, la - base)[0]
                note = '=0x%08X %s' % (val, ctx.names.get(val & ~1, ''))
        out.append((addr, ins, note, tgt, val))
    return out


def back_translate(ctx, val):
    """Other-version pointer -> v7 value: exact pool correspondence, else the delta of the
    nearest lower known pointer within 0x1000 (same section, inferred)."""
    if val in ctx.back:
        return ctx.back[val]
    import bisect
    k = bisect.bisect_right(ctx.anch, (val, 0xFFFFFFFF)) - 1
    if k >= 0 and val - ctx.anch[k][0] < 0x1000 and 0x02000000 <= val < 0x04000000:
        return val - ctx.anch[k][0] + ctx.anch[k][1]
    return val


def normalise(ctx, lines, start, end, is_v7):
    res = []
    for addr, ins, note, tgt, val in lines:
        t = ins
        if tgt is not None:
            if start <= tgt < end:
                t = re.sub(r'(?:0x)?[0-9a-f]+$', 'L', t)
            else:
                t = re.sub(r'(?:0x)?[0-9a-f]+$', note or '?', t)
        if val is not None:
            v = val if is_v7 else back_translate(ctx, val)
            nm = ctx.v7names.get(v & ~1, '') if hasattr(ctx, 'v7names') else ''
            t = re.sub(r'\[pc, #\d+\]', '=0x%08X %s' % (v, nm), t)
        res.append(t)
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--variants', required=True)
    ap.add_argument('--ver', type=int, required=True)
    ap.add_argument('--part', required=True)
    ap.add_argument('--arm', action='store_true')
    ap.add_argument('--diff', action='store_true')
    ap.add_argument('--diff-all', action='store_true')
    ap.add_argument('what', nargs='*')
    a = ap.parse_args()
    ctx = Ctx(a.variants, a.ver)
    if a.diff or a.diff_all:
        c7 = Ctx(a.variants, 7)
        ctx.v7names = c7.names
        c7.v7names = c7.names
        todo = a.what
        if a.diff_all:
            todo = [c[2] for c in ctx.rows if c[0] == a.part and c[6].startswith('similar')]
        for w in todo:
            part7, s7, size7, mode = ctx.v7byname[w]
            arm = mode == 'arm'
            l7 = disasm(c7, part7, s7, s7 + size7, arm)
            if w not in ctx.byname:
                print(f'==== {w}: no counterpart in fw{a.ver}')
                continue
            part, so, sizeo, _, kind = ctx.byname[w]
            # the other version's function may be longer: take it up to the next named function
            nxt = min([x for x in ctx.names if x > so] + [so + size7 * 2])
            lo = disasm(ctx, part, so, min(nxt, so + size7 * 2), arm)
            n7 = normalise(c7, l7, s7, s7 + size7, True)
            no = normalise(ctx, lo, so, nxt, False)
            # cut the other side after its last return once it is past the v7 length
            last = None
            for k, t in enumerate(no):
                if re.match(r'(bx\b|pop \{.*pc\}|ldm\w* sp!?, \{.*pc\}|mov pc)', t):
                    last = k
                    if k >= len(n7) - 1:
                        break
            if last is not None:
                no = no[:last + 1]
            print(f'==== {w}: v7 {s7:08X} ({size7} B) vs fw{a.ver} {so:08X} [{kind}]')
            for d in difflib.unified_diff(n7, no, 'v7', f'fw{a.ver}', n=2, lineterm=''):
                print(d)
        return
    for w in a.what:
        arm = a.arm
        part = a.part
        if re.fullmatch(r'(?:0x)?[0-9A-Fa-f]{7,8}([:+](?:0x)?[0-9A-Fa-f]+)?', w):
            m = re.fullmatch(r'(?:0x)?([0-9A-Fa-f]+)(?:([:+])(?:0x)?([0-9A-Fa-f]+))?', w)
            start = int(m.group(1), 16)
            end = start + 0x40
            if m.group(2) == ':':
                end = int(m.group(3), 16)
            elif m.group(2) == '+':
                end = start + int(m.group(3), 16)
            title = w
        else:
            part, start, size, mode, kind = ctx.byname[w]
            arm = mode == 'arm'
            end = start + size
            title = f'{w} @ {start:08X} [{kind}]'
        print(f'==== fw{a.ver} {part} {title}')
        for addr, ins, note, _, _ in disasm(ctx, part, start, end, arm):
            print(f'{addr:08X}: {ins:40s} {note}')


if __name__ == '__main__':
    main()
