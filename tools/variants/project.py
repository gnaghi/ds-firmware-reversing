"""
Project every named function of the analysed firmware (v7, DS Lite "MACh" 2006-03-08) onto the
other Nintendo firmware versions (FlashMe "noflashme" pack fw1..fw7), part by part.

Input
  - v7 parts and other versions: <variants>/fwN/part{1..4}_*.bin (fw_extract output)
  - v7 function list: tools/progress/ghidra_funcs_<part>.tsv (addr, name, size, arm|thumb)

Method
  1. Every v7 function becomes a byte pattern with a per-byte care mask that hides the
     position-dependent fields: BL/BLX offsets (Thumb pairs, ARM BL/B to outside the function),
     PC-relative load / ADR immediates, and literal-pool words that look like main-memory / WRAM
     pointers (0x01FF8000..0x03FFFFFF). The literal pool of a function is the area between the end of
     its code (Ghidra size) and the next function.
  2. Exact search: the pattern is searched in the same part of the other version (anchor = the
     longest fully-cared byte run, then a full masked comparison), then in the other part of the
     same CPU (parts 1<->3, 2<->4). Several hits: the one closest to the expected position wins.
     Kinds: "identical" (raw bytes equal, pool included) or "masked-identical".
  3. Fuzzy: unmatched v7 functions are grouped in runs between matched neighbours; the run is
     aligned with the corresponding gap of the other version on opcode tokens (difflib). Each
     function gets the mapped start address and a similarity score ("similar NN%"), or "missing"
     when fewer than 35 % of its tokens align.
  4. Code of the other version that no v7 function covers (gaps with >= 16 unaligned tokens) is
     listed as "new" regions.
  5. Pointer correspondences (v7 pool value -> other pool value) are collected from the
     masked-identical pairs; they give the run addresses of parts 3 and 5 in each version.

Output (in --out): proj_fwN.tsv (one row per v7 function), new_fwN.tsv (unmatched regions),
ptrmap_fwN.tsv (pointer correspondences), summary.txt.

Usage: python tools/variants/project.py --variants D:/.../dump/variants --out D:/.../dump/variants/proj
"""
import argparse
import bisect
import collections
import difflib
import os
import struct

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))

PARTS = {
    # part key: (file name, v7 run address, cpu, tsv name)
    'arm9boot': ('part1_arm9boot.bin', 0x02320000, 9),
    'arm7boot': ('part2_arm7boot.bin', 0x037FA800, 7),
    'arm9gui': ('part3_arm9gui.bin', 0x02358B20, 9),
    'arm7gui': ('part4_arm7wifi.bin', 0x02300200, 7),
}
SIBLING = {'arm9boot': 'arm9gui', 'arm9gui': 'arm9boot', 'arm7boot': 'arm7gui', 'arm7gui': 'arm7boot'}


def is_ptr(v):
    return 0x01FF8000 <= v <= 0x03FFFFFF


def load_funcs(part):
    rows = []
    path = os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{part}.tsv')
    for line in open(path, encoding='utf-8', errors='replace'):
        c = line.rstrip('\n').split('\t')
        if len(c) < 4:
            continue
        try:
            addr = int(c[0], 16)
            size = int(c[2])
        except ValueError:
            continue
        rows.append((addr, c[1], size, c[3] == 'thumb'))
    rows.sort()
    return rows


class Func:
    __slots__ = ('addr', 'name', 'size', 'thumb', 'off', 'end', 'code', 'pat', 'mask', 'tok', 'pool')


def build_pattern(data, off, code_len, end, thumb, base):
    """Return (bytes, care mask, pool slots) for data[off:end]; code is the first code_len bytes."""
    pat = bytearray(data[off:end])
    mask = bytearray(b'\xff' * len(pat))
    pool = []                                   # relative offsets of masked pool words
    start_addr, end_addr = base + off, base + end
    if thumb:
        i = 0
        while i + 1 < code_len:
            hw = pat[i] | pat[i + 1] << 8
            if (hw >> 11) == 0x1E and i + 3 < len(pat):
                hw2 = pat[i + 2] | pat[i + 3] << 8
                if (hw2 >> 11) in (0x1F, 0x1D):          # BL / BLX pair: keep opcode bits only
                    mask[i] = 0x00; mask[i + 1] = 0xF8; mask[i + 2] = 0x00; mask[i + 3] = 0xF8
                    i += 4
                    continue
            if (hw >> 11) == 0x09 or (hw >> 11) == 0x14:  # LDR Rd,[PC,#] / ADD Rd,PC,#
                mask[i] = 0x00
            i += 2
    else:
        for i in range(0, code_len - 3, 4):
            w = struct.unpack_from('<I', pat, i)[0]
            if (w >> 25) & 7 == 5:                       # B / BL / BLX
                tgt = start_addr + i + 8 + ((((w & 0xFFFFFF) ^ 0x800000) - 0x800000) << 2)
                if (w >> 28) == 0xF or not (start_addr <= tgt < end_addr):
                    mask[i] = mask[i + 1] = mask[i + 2] = 0
            elif (w & 0x0E5F0000) == 0x041F0000:          # LDR/STR Rd,[PC,#imm12]
                mask[i] = 0; mask[i + 1] &= 0xF0
            elif (w & 0x0FEF0000) in (0x028F0000, 0x024F0000):   # ADR (ADD/SUB Rd, PC, #)
                mask[i] = 0
            elif (w & 0x0E5F00F0) == 0x005F00B0:          # LDRH Rd,[PC,#]
                mask[i] &= 0xF0; mask[i + 1] &= 0xF0
    # literal pool and everything past the code: pointer-like words are wildcards
    j0 = ((start_addr + code_len + 3) & ~3) - start_addr
    for j in range(j0, len(pat) - 3, 4):
        v = struct.unpack_from('<I', pat, j)[0]
        if is_ptr(v):
            mask[j:j + 4] = b'\x00\x00\x00\x00'
            pool.append(j)
    return bytes(pat), bytes(mask), pool


def tokens(b, thumb):
    out = []
    if thumb:
        i = 0
        while i + 1 < len(b):
            hw = b[i] | (b[i + 1] << 8)
            if (hw >> 11) == 0x1E and i + 3 < len(b) and ((b[i + 2] | (b[i + 3] << 8)) >> 11) in (0x1F, 0x1D):
                out.append(0x1000)
                i += 4
                continue
            t = hw >> 10
            if t == 0x10:
                t = 0x100 | (hw >> 6)
            elif t <= 0x07:
                t = 0x200 | (hw >> 11)
            elif (hw >> 11) == 0x09:
                t = 0x300 | ((hw >> 8) & 7)              # ldr rX,[pc]: keep the register
            out.append(t)
            i += 2
    else:
        for i in range(0, len(b) - 3, 4):
            w = struct.unpack_from('<I', b, i)[0]
            if (w >> 25) & 7 == 5:
                out.append(0x5000 | (w >> 24))
            else:
                out.append(((w >> 4) & 0xFFFF00) >> 8 | (w >> 28) << 16 | 0x10000000)
    return out


def masked_find(hay, pat, mask, start=0, end=None):
    """All offsets o (step 2) where hay matches pat under mask."""
    if end is None:
        end = len(hay)
    # anchor: longest run of 0xFF mask bytes
    best, run, rs = (0, 0), 0, 0
    for i, m in enumerate(mask):
        if m == 0xFF:
            if run == 0:
                rs = i
            run += 1
            if run > best[1]:
                best = (rs, run)
        else:
            run = 0
    a0, alen = best
    alen = min(alen, 16)
    if alen < 4:
        return []
    anchor = pat[a0:a0 + alen]
    hits = []
    pos = hay.find(anchor, start + a0, end)
    n = len(pat)
    while pos >= 0:
        o = pos - a0
        if o >= start and o + n <= end and o % 2 == 0:
            seg = hay[o:o + n]
            ok = True
            for k in range(n):
                m = mask[k]
                if m and (seg[k] & m) != (pat[k] & m):
                    ok = False
                    break
            if ok:
                hits.append(o)
        pos = hay.find(anchor, pos + 1, end)
    return hits


def load_v7(variants):
    parts = {}
    for key, (fname, base, cpu) in PARTS.items():
        data = open(os.path.join(variants, 'fw7', fname), 'rb').read()
        rows = load_funcs(key)
        funcs = []
        for idx, (addr, name, size, thumb) in enumerate(rows):
            off = addr - base
            if off < 0 or off >= len(data):
                continue
            nxt = rows[idx + 1][0] - base if idx + 1 < len(rows) else len(data)
            nxt = min(nxt, len(data))
            if nxt <= off:
                continue
            f = Func()
            f.addr, f.name, f.thumb, f.off = addr, name, thumb, off
            f.size = max(2, min(size, nxt - off))
            f.end = nxt
            f.pat, f.mask, f.pool = build_pattern(data, off, f.size, nxt, thumb, base)
            f.code = data[off:off + f.size]
            f.tok = tokens(f.code, thumb)
            funcs.append(f)
        parts[key] = (data, base, funcs)
    return parts


def project_version(v7, variants, n, bases):
    res = {}            # part -> list of rows
    ptrmap = collections.Counter()
    other = {}
    for key, (fname, base, cpu) in PARTS.items():
        other[key] = open(os.path.join(variants, f'fw{n}', fname), 'rb').read()
    new_regions = []
    for key, (data7, base7, funcs) in v7.items():
        od = other[key]
        obase = bases.get(key, base7)
        ratio = len(od) / len(data7)
        match = {}      # func index -> (part, off, kind, score)
        # pass 1: exact masked search, same part then sibling part. Unique hits first; a function
        # with several hits takes the free hit closest to the position interpolated from the
        # nearest uniquely matched neighbours.
        allhits = {}
        for i, f in enumerate(funcs):
            hits = masked_find(od, f.pat, f.mask)
            part = key
            if not hits:
                sib = SIBLING[key]
                hits = masked_find(other[sib], f.pat, f.mask)
                part = sib
            if hits:
                allhits[i] = (part, hits)
        uniq = sorted((i, h[1][0]) for i, h in allhits.items() if len(h[1]) == 1 and h[0] == key)
        uniq = lis_chain(uniq)
        ui = [u[0] for u in uniq]
        claimed = {u[1] for u in uniq}
        proj = {base7 + funcs[u].off: obase + uo for u, uo in uniq}
        chosen = {}
        cands = []          # (-agree, distance, i, hit) for every multi-hit function
        for i, f in enumerate(funcs):
            if i not in allhits:
                continue
            part, hits = allhits[i]
            if not (part == key and len(hits) > 1):
                chosen[i] = hits[0]
                continue
            k = bisect.bisect_left(ui, i)
            if 0 < k < len(ui):
                (ia, oa), (ib, ob) = uniq[k - 1], uniq[k]
                exp = oa + (ob - oa) * (f.off - funcs[ia].off) // max(1, funcs[ib].off - funcs[ia].off)
            elif k == 0 and uniq:
                exp = uniq[0][1] - (funcs[uniq[0][0]].off - f.off)
            elif uniq:
                exp = uniq[-1][1] + (f.off - funcs[uniq[-1][0]].off)
            else:
                exp = int(f.off * ratio)
            # prefer the copy whose calls land on the projections of the v7 callees
            t7 = bl_targets(f.pat, f.size, f.thumb, base7 + f.off)
            for h in hits:
                th = bl_targets(od[h:h + len(f.pat)], f.size, f.thumb, obase + h)
                ag = sum(1 for a, b in zip(t7, th) if proj.get(a) == b)
                cands.append((-ag, abs(h - exp), i, h))
        for _, _, i, h in sorted(cands):
            if i in chosen or h in claimed:
                continue
            chosen[i] = h
            claimed.add(h)
        for i, f in enumerate(funcs):
            if i not in chosen:
                continue        # every copy already taken: left to the fuzzy pass
            part = allhits[i][0]
            o = chosen[i]
            if True:
                src = od if part == key else other[part]
                kind = 'identical' if src[o:o + len(f.pat)] == f.pat else 'masked-identical'
                match[i] = (part, o, kind, 100)
                for j in f.pool:
                    v7v = struct.unpack_from('<I', f.pat, j)[0]
                    ov = struct.unpack_from('<I', src, o + j)[0]
                    ptrmap[(v7v, ov)] += 1
        # pass 2: anchored fuzzy alignment of unmatched runs (same part only)
        same = sorted((i, m[1]) for i, m in match.items() if m[0] == key)
        # keep a monotonic chain of anchors (longest increasing subsequence on other offsets)
        chain = lis_chain(same)
        anchors = [(-1, 0)] + chain + [(len(funcs), len(od))]
        aset = {i for i, _ in chain}
        for (ia, oa), (ib, ob) in zip(anchors, anchors[1:]):
            run = [i for i in range(ia + 1, ib) if i not in match]
            lo = oa + (funcs[ia].end - funcs[ia].off if ia >= 0 else 0)
            # the other version's gap ends where the next anchor starts
            hi = ob
            if lo > hi:
                lo = hi
            if not run:
                if hi - lo >= 32:
                    new_regions.append((key, lo, hi, None))
                continue
            thumb_major = sum(funcs[i].thumb for i in run) * 2 >= len(run)
            gap = od[lo:hi]
            # tokenize the gap; keep token -> byte offset
            gtok, gpos = tokens_with_pos(gap, thumb_major)
            atok, aown = [], []
            for i in run:
                t = funcs[i].tok if funcs[i].thumb == thumb_major else tokens(funcs[i].code, thumb_major)
                atok += t
                aown += [i] * len(t)
            if not gtok or not atok:
                for i in run:
                    match[i] = (key, None, 'missing', 0)
                if gtok and hi - lo >= 32:
                    new_regions.append((key, lo, hi, None))
                continue
            sm = difflib.SequenceMatcher(None, atok, gtok, autojunk=False)
            amap = {}
            used = [False] * len(gtok)
            for blk in sm.get_matching_blocks():
                for k in range(blk.size):
                    amap[blk.a + k] = blk.b + k
                    used[blk.b + k] = True
            cnt = collections.Counter()
            first = {}
            last = {}
            for ai, own in enumerate(aown):
                if ai in amap:
                    cnt[own] += 1
                    first.setdefault(own, amap[ai])
                    last[own] = amap[ai]
            for i in run:
                ntok = len(funcs[i].tok) or 1
                c = cnt[i]
                if c * 100 < 35 * ntok or i not in first:
                    match[i] = (key, None, 'missing', int(100 * c / ntok))
                    continue
                span = last[i] - first[i] + 1
                score = int(round(200 * c / (ntok + max(span, c))))
                o = lo + gpos[first[i]]
                kind = 'similar'
                fp, fm = funcs[i].pat, funcs[i].mask
                seg = od[o:o + len(fp)]
                if seg == fp:
                    kind, score = 'identical', 100
                elif len(seg) == len(fp) and all((x & m) == (y & m) for x, y, m in zip(seg, fp, fm)):
                    kind, score = 'masked-identical', 100
                match[i] = (key, o, kind, score)
            # unaligned token runs of the gap = new code
            k = 0
            while k < len(gtok):
                if not used[k]:
                    s = k
                    while k < len(gtok) and not used[k]:
                        k += 1
                    if k - s >= 16:
                        e = gpos[k] if k < len(gtok) else len(gap)
                        new_regions.append((key, lo + gpos[s], lo + e, k - s))
                else:
                    k += 1
        rows = []
        for i, f in enumerate(funcs):
            part, o, kind, score = match.get(i, (key, None, 'missing', 0))
            if o is None:
                oaddr = ''
            else:
                oaddr = '%08X' % (bases.get(part, PARTS[part][1]) + o)
                if part != key:
                    kind += f' (in {part})'
            if kind == 'similar':
                kind = f'similar {score}%'
            rows.append((f.addr, f.name, f.size, 'thumb' if f.thumb else 'arm', oaddr, kind))
        res[key] = rows
    return res, new_regions, ptrmap


def bl_targets(b, code_len, thumb, addr):
    """Absolute targets of the BL/BLX calls in the first code_len bytes of b (run address addr)."""
    out = []
    if thumb:
        i = 0
        while i + 3 < code_len:
            hw = b[i] | b[i + 1] << 8
            hw2 = b[i + 2] | b[i + 3] << 8
            if (hw >> 11) == 0x1E and (hw2 >> 11) in (0x1F, 0x1D):
                off = ((hw & 0x7FF) << 12 | (hw2 & 0x7FF) << 1)
                if off & 0x400000:
                    off -= 0x800000
                t = addr + i + 4 + off
                out.append(t & ~3 if (hw2 >> 11) == 0x1D else t)
                i += 4
            else:
                i += 2
    else:
        for i in range(0, code_len - 3, 4):
            w = struct.unpack_from('<I', b, i)[0]
            if (w >> 25) & 7 == 5 and (w >> 24) & 1:
                out.append(addr + i + 8 + ((((w & 0xFFFFFF) ^ 0x800000) - 0x800000) << 2))
    return out


def tokens_with_pos(b, thumb):
    toks, pos = [], []
    if thumb:
        i = 0
        while i + 1 < len(b):
            hw = b[i] | (b[i + 1] << 8)
            pos.append(i)
            if (hw >> 11) == 0x1E and i + 3 < len(b) and ((b[i + 2] | (b[i + 3] << 8)) >> 11) in (0x1F, 0x1D):
                toks.append(0x1000)
                i += 4
                continue
            toks.append(tokens(b[i:i + 2], True)[0])
            i += 2
    else:
        for i in range(0, len(b) - 3, 4):
            pos.append(i)
            toks.append(tokens(b[i:i + 4], False)[0])
    return toks, pos


def lis_chain(pairs):
    """Longest chain of (i, off) increasing in both coordinates (pairs sorted by i)."""
    if not pairs:
        return []
    tails, tidx, prev = [], [], [None] * len(pairs)
    for k, (_, o) in enumerate(pairs):
        j = bisect.bisect_left(tails, o)
        if j == len(tails):
            tails.append(o); tidx.append(k)
        else:
            tails[j] = o; tidx[j] = k
        prev[k] = tidx[j - 1] if j > 0 else None
    out, k = [], tidx[-1]
    while k is not None:
        out.append(pairs[k])
        k = prev[k]
    return out[::-1]


def find_bases(v7, variants, n):
    """Run addresses of parts 3 and 5 from the boot's pool words (pass 1 on part 1 only)."""
    data7, base7, funcs = v7['arm9boot']
    od = open(os.path.join(variants, f'fw{n}', PARTS['arm9boot'][0]), 'rb').read()
    found = {}
    for f in funcs:
        for j in f.pool:
            v = struct.unpack_from('<I', f.pat, j)[0]
            if v in (0x02358B20, 0x023A4760):
                hits = masked_find(od, f.pat, f.mask)
                if hits:
                    found[v] = struct.unpack_from('<I', od, hits[0] + j)[0]
    return {'arm9gui': found.get(0x02358B20, 0x02358B20)}, found.get(0x023A4760)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--variants', required=True)
    ap.add_argument('--out', required=True)
    ap.add_argument('--versions', default='1,2,3,4,5,6')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    v7 = load_v7(a.variants)
    summ = []
    for n in [int(x) for x in a.versions.split(',')]:
        bases, p5 = find_bases(v7, a.variants, n)
        res, newr, ptrmap = project_version(v7, a.variants, n, bases)
        with open(os.path.join(a.out, f'proj_fw{n}.tsv'), 'w', encoding='utf-8') as fo:
            fo.write('part\tv7_addr\tname\tsize\tmode\tfw%d_addr\tkind\n' % n)
            for key, rows in res.items():
                for r in rows:
                    fo.write('%s\t%08X\t%s\t%d\t%s\t%s\t%s\n' % ((key,) + r))
        with open(os.path.join(a.out, f'new_fw{n}.tsv'), 'w', encoding='utf-8') as fo:
            fo.write('part\tfw%d_start\tfw%d_end\tbytes\tunaligned_tokens\n' % (n, n))
            for key, lo, hi, nt in newr:
                b = bases.get(key, PARTS[key][1])
                fo.write('%s\t%08X\t%08X\t%d\t%s\n' % (key, b + lo, b + hi, hi - lo, nt if nt else 'whole gap'))
        with open(os.path.join(a.out, f'ptrmap_fw{n}.tsv'), 'w', encoding='utf-8') as fo:
            fo.write('v7_value\tfw%d_value\tdelta\tcount\n' % n)
            for (x, y), c in sorted(ptrmap.items()):
                fo.write('%08X\t%08X\t%+d\t%d\n' % (x, y, y - x, c))
        summ.append(f'fw{n}: part3 run address {bases["arm9gui"]:08X}, part5 run address '
                    f'{p5:08X}' if p5 else f'fw{n}: part3 {bases["arm9gui"]:08X}, part5 ?')
        for key, rows in res.items():
            c = collections.Counter()
            for r in rows:
                k = r[5]
                if k.startswith('similar'):
                    sc = int(k.split()[1].rstrip('%'))
                    k = 'similar>=90' if sc >= 90 else ('similar>=70' if sc >= 70 else 'similar<70')
                elif '(in ' in k:
                    k = 'moved-part'
                c[k] += 1
            nn = sum(1 for r in newr if r[0] == key)
            nb = sum(r[2] - r[1] for r in newr if r[0] == key)
            summ.append(f'  {key:9s} total {len(rows):4d}  ' + '  '.join(f'{k} {v}' for k, v in sorted(c.items()))
                        + f'  | new regions {nn} ({nb} bytes)')
        print('\n'.join(summ[-5:]), flush=True)
    open(os.path.join(a.out, 'summary.txt'), 'w').write('\n'.join(summ) + '\n')


if __name__ == '__main__':
    main()
