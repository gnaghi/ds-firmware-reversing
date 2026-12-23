#!/usr/bin/env python3
"""Port the DS-Lite TV-out enable to another firmware's ARM7 boot code.

Behaviour reproduced (see docs/analysis/tvout_patch_analysis.md): in arm7_main, the
DS-Lite write  [0x04001080] = 0xFFFF  is replaced by
                [0x04001090] = 0x0001  and  [0x040010A0] = 0x4000.

Modes
  image : FlashMe "lite" image (256 KB). The relocated original ARM7 boot
          (part 2, plain LZ10) is located through the saved header at
          0x3F680, decompressed, patched, recompressed in place.
  raw   : already decompressed ARM7 boot binary (e.g. arm7boot_rebased.bin);
          --base gives its load address.

Usage
  tvout_port.py image <in.bin> <out.bin> [--cave ADDR] [--ips-compat]
  tvout_port.py raw   <in.bin> <out.bin> --base 0x037FA800 --cave ADDR [--ips-compat]

--ips-compat reproduces the 8-byte helper of ndstvout-patch.ips, which leaves
r0 = 0x04001080 so SIOCNT briefly receives 0x1080 instead of 0x1000 (it is
cleared two instructions later). Default helper restores r0 = 0x1000.
"""
import argparse
import struct
import sys

SAVED_HDR = 0x3F680     # FlashMe copy of the original firmware header
REG_DSL = 0x04001080    # DS-Lite ARM7 register written by arm7_main
OLD_VAL, NEW_VAL = 0xFFFF, 0x4000


def u16(d, o): return struct.unpack_from('<H', d, o)[0]
def u32(d, o): return struct.unpack_from('<I', d, o)[0]


# ---------------------------------------------------------------- LZ10 codec
def lz10_decode(d, o):
    size = u32(d, o) >> 8
    if d[o] != 0x10:
        raise ValueError('not an LZ10 stream at 0x%X' % o)
    p, out = o + 4, bytearray()
    while len(out) < size:
        flags = d[p]; p += 1
        for bit in range(8):
            if len(out) >= size:
                break
            if flags & (0x80 >> bit):
                b0, b1 = d[p], d[p + 1]; p += 2
                n, disp = (b0 >> 4) + 3, ((b0 & 15) << 8 | b1) + 1
                if disp > len(out):
                    raise ValueError('bad back-reference at 0x%X' % p)
                for _ in range(n):
                    out.append(out[-disp])
            else:
                out.append(d[p]); p += 1
    return bytes(out), p


def lz10_encode(src):
    """Optimal-parse LZ10 (min bits: literal 9, match 17), displacement >= 2
    (VRAM-safe, like the original streams)."""
    n = len(src)
    # longest match per position (and its displacement)
    heads, best = {}, [(0, 0)] * n
    for i in range(n):
        bl = bd = 0
        if i + 3 <= n:
            for j in reversed(heads.get(src[i:i + 3], ())):
                disp = i - j
                if disp > 0x1000:
                    break
                if disp < 2:
                    continue
                k = 3
                while k < 18 and i + k < n and src[j + k] == src[i + k]:
                    k += 1
                if k > bl:
                    bl, bd = k, disp
                    if k == 18:
                        break
            heads.setdefault(src[i:i + 3], []).append(i)
        best[i] = (bl, bd)
    # backward DP; a match of length L also allows any shorter length >= 3
    cost, choice = [0] * (n + 1), [0] * n
    for i in range(n - 1, -1, -1):
        c, ch = cost[i + 1] + 9, 1
        bl = best[i][0]
        for L in range(3, bl + 1):
            if cost[i + L] + 17 < c:
                c, ch = cost[i + L] + 17, L
        cost[i], choice[i] = c, ch
    out = bytearray(struct.pack('<I', 0x10 | n << 8))
    i = 0
    while i < n:
        flag_pos = len(out); out.append(0); flags = 0
        for bit in range(8):
            if i >= n:
                break
            L = choice[i]
            if L > 1:
                flags |= 0x80 >> bit
                v = (L - 3) << 12 | (best[i][1] - 1)
                out += bytes((v >> 8, v & 0xFF))
            else:
                out.append(src[i])
            i += L
        out[flag_pos] = flags
    while len(out) % 4:
        out.append(0)
    return bytes(out)


# ------------------------------------------------------------ patch logic
def find_site(code, base):
    """Thumb: ldr r1,=0xFFFF / ldr r0,=0x04001080 / strh r1,[r0] /
              ldr r0,=imm / ldr r2,=REG_SIOCNT / strh r0,[r2]"""
    def lit(pc_off, h):
        return ((pc_off + 4) & ~3) + (h & 0xFF) * 4
    hits = []
    for o in range(0, len(code) - 12, 2):
        h = [u16(code, o + 2 * k) for k in range(6)]
        if (h[0] & 0xFF00, h[1] & 0xFF00, h[2], h[3] & 0xFF00, h[4] & 0xFF00, h[5]) != \
                (0x4900, 0x4800, 0x8001, 0x4800, 0x4A00, 0x8010):
            continue
        l_val, l_reg = lit(o, h[0]), lit(o + 2, h[1])
        l_sio = lit(o + 8, h[4])
        if u32(code, l_reg) == REG_DSL and u32(code, l_sio) == 0x04000128:
            hits.append((o, l_val, lit(o + 6, h[3])))
    if len(hits) != 1:
        raise SystemExit('expected 1 arm7_main site, found %d%s'
                         % (len(hits), ' (already patched?)' if not hits else ''))
    o, l_val, l_imm = hits[0]
    if u32(code, l_val) & 0xFFFF != OLD_VAL:
        raise SystemExit('literal at 0x%X is 0x%X, expected 0xFFFF (already patched?)'
                         % (base + l_val, u32(code, l_val)))
    return o, l_val, u32(code, l_imm)


def thumb_bl(src, dst):
    off = dst - (src + 4)
    if not -0x400000 <= off < 0x400000:
        raise SystemExit('cave out of BL range')
    off &= 0x7FFFFF
    return struct.pack('<HH', 0xF000 | off >> 12, 0xF800 | (off >> 1) & 0x7FF)


def helper(ips_compat, sio_imm):
    h = [0x2201,   # movs r2,#1
         0x8202,   # strh r2,[r0,#0x10]   -> 0x04001090 = 1
         0x8401]   # strh r1,[r0,#0x20]   -> 0x040010A0 = 0x4000
    if not ips_compat:
        if sio_imm != 0x1000:
            raise SystemExit('SIOCNT value 0x%X unexpected; use --ips-compat' % sio_imm)
        h += [0x2001,   # movs r0,#1
              0x0300]   # lsls r0,r0,#12      -> r0 = 0x1000 (value the BL displaced)
    h.append(0x4770)   # bx lr
    return b''.join(struct.pack('<H', x) for x in h)


def default_cave(code, need):
    """Last zero run before the Nintendo entry at +0x400 (FlashMe padding)."""
    lim = min(0x400, len(code))
    end = lim
    while end > 0 and code[end - 1] == 0:
        end -= 1
    # FlashMe v8 embeds its ARM7 hook code in the prefix (live data up to ~+0x2E0).
    # Later builds keep only a 0x28-byte installer there and branch into the
    # zero area (filled at run time), so that area is NOT free.
    if end < 0x200:
        raise SystemExit('prefix holds no embedded hook code (non-v8 FlashMe layout): '
                         'zero area may be filled at run time; pass --cave explicitly')
    start = (end + 0x10 + 3) & ~3            # keep a margin after live data
    if lim - start < need:
        raise SystemExit('no free cave before +0x400; pass --cave')
    return start


def patch_code(code, base, cave, ips_compat):
    code = bytearray(code)
    o, l_val, sio_imm = find_site(code, base)
    h = helper(ips_compat, sio_imm)
    c = (cave - base) if cave is not None else default_cave(code, len(h))
    if c < 0 or c + len(h) > len(code) or any(code[c:c + len(h)]):
        raise SystemExit('cave 0x%X is not free (zero) space' % (base + c))
    code[c:c + len(h)] = h
    struct.pack_into('<I', code, l_val, (u32(code, l_val) & ~0xFFFF) | NEW_VAL)
    code[o + 4:o + 8] = thumb_bl(base + o + 4, base + c)  # replaces strh + ldr r0,=imm
    print('site      0x%08X (arm7_main: ldr/ldr/strh/ldr/ldr/strh)' % (base + o))
    print('literal   0x%08X : 0xFFFF -> 0x4000' % (base + l_val))
    print('BL        0x%08X -> helper 0x%08X (%d bytes)' % (base + o + 4, base + c, len(h)))
    return bytes(code)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('mode', choices=('image', 'raw'))
    ap.add_argument('inp'); ap.add_argument('out')
    ap.add_argument('--base', type=lambda s: int(s, 0))
    ap.add_argument('--cave', type=lambda s: int(s, 0))
    ap.add_argument('--ips-compat', action='store_true')
    a = ap.parse_args()
    data = open(a.inp, 'rb').read()

    if a.mode == 'raw':
        if a.base is None:
            raise SystemExit('--base required in raw mode')
        if a.cave is None:
            raise SystemExit('--cave required in raw mode (no FlashMe padding to reuse)')
        open(a.out, 'wb').write(patch_code(data, a.base, a.cave, a.ips_compat))
        return

    hdr = data[SAVED_HDR:SAVED_HDR + 0x20]
    if hdr[8:12] != b'MACh':
        raise SystemExit('no saved header at 0x3F680: not a FlashMe image')
    sh = u16(hdr, 0x14)
    p1_rom = u16(hdr, 0x0C) << (2 + (sh & 7))
    p2_rom = u16(hdr, 0x10) << (2 + (sh >> 6 & 7))
    p2_ram = 0x03810000 - (u16(hdr, 0x12) << (2 + (sh >> 9 & 7)))
    code, end = lz10_decode(data, p2_rom)
    limit = p1_rom if p1_rom > p2_rom else len(data)
    print('boot2     ROM 0x%05X-0x%05X  RAM 0x%08X  %d bytes' % (p2_rom, end, p2_ram, len(code)))

    new = patch_code(code, p2_ram, a.cave, a.ips_compat)
    comp = lz10_encode(new)
    if p2_rom + len(comp) > limit:
        raise SystemExit('recompressed boot2 (%d bytes) overflows into 0x%X' % (len(comp), limit))
    img = bytearray(data)
    img[p2_rom:p2_rom + len(comp)] = comp
    assert lz10_decode(img, p2_rom)[0] == new
    open(a.out, 'wb').write(img)
    print('written   %s (stream 0x%05X-0x%05X, %d bytes free)'
          % (a.out, p2_rom, p2_rom + len(comp), limit - p2_rom - len(comp)))


if __name__ == '__main__':
    sys.exit(main())
