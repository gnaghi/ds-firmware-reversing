"""
Decode the game-compatibility patch data of the firmware versions (spec chapter 12 §12.6).

  python tools/variants/gamepatch.py --variants <dir>            (all versions)
  python tools/variants/gamepatch.py --variants <dir> --scan     (also list aligned words that look
                                                                  like game codes or header-field
                                                                  literals, in every part)

Reports, for each version:
- the Super Mario 64 DS Download Play patch (ARM9 boot): the game-code table, the 0x100-byte ARM
  block and the two 184-byte records (7 SHA-1-sized digests + pointer table + hook);
- the fw6 ARM7 game list (card list and Download Play entry), with the replacement words.
Only data layouts are printed; no code is reproduced.
"""
import argparse
import os
import re
import struct

FILES = {'arm9boot': 'part1_arm9boot.bin', 'arm7boot': 'part2_arm7boot.bin',
         'arm9gui': 'part3_arm9gui.bin', 'arm7gui': 'part4_arm7wifi.bin'}
BASE = {'arm9boot': 0x02320000, 'arm7boot': 0x037FA800, 'arm7gui': 0x02300200}
WRAM_IMAGE_DELTA_FW6 = 0x038053A0 - 0x037F8000   # fw6 ARM7 autoload: image - run address

SM64_TABLE = b'01\0\0ASMJ\0\0\0\0ASME'
SM64_BLOCK_START = bytes.fromhex('1d0000ea00402de9')   # first two words of the 0x100-byte block
RECORD_SIZE = 184
PTR_NAMES = ['called on digest mismatch', 'called last (always)', 'memory copy', 'hash, 5 args (digest, data, len, key, 64)',
             'function A (BL written at +0x18)', 'function B (patched at +0x28, +0x3C, +0xFC)', 'compare 20 bytes',
             'hash key source (64 bytes)']


def words(d, off, n):
    return struct.unpack_from(f'<{n}I', d, off)


def sm64(ver, d):
    i = d.find(SM64_TABLE)
    if i < 0:
        print('  SM64DS patch: absent')
        return
    blk = d.find(SM64_BLOCK_START)
    rec = blk + 0x100
    b = BASE['arm9boot']
    print(f'  SM64DS patch: table {b + i:#010x} (maker "01", ASMJ, ASME), '
          f'block {b + blk:#010x} -> 0x02005000, records {b + rec:#010x} -> 0x02005200')
    for k, code in enumerate(('ASMJ', 'ASME')):
        r = d[rec + k * RECORD_SIZE: rec + (k + 1) * RECORD_SIZE]
        print(f'    {code}: digests 7 x 20 bytes at +0x00 (digest #5 at +0x64 = {r[0x64:0x78].hex()})')
        p = words(r, 0x8C, 8)
        for n, (name, v) in enumerate(zip(PTR_NAMES, p)):
            print(f'      +0x{0x8C + 4 * n:02X} {v:#010x} {name}')
        bl, hook_word, hook_addr = words(r, 0xAC, 3)
        tgt = (0x02005000 if bl >> 24 == 0xEB else 0)
        print(f'      +0xAC {bl:#010x} BL written at function A +0x18 (target {tgt:#010x})')
        dest = hook_addr + 8 + (((hook_word & 0xFFFFFF) ^ 0x800000) - 0x800000) * 4
        print(f'      +0xB0 {hook_word:#010x} B {dest:#010x}, stored at +0xB4 {hook_addr:#010x}')


def fw6_list(d):
    i = d.find(b'NTRJ')
    if i < 0 or d[i + 4] != 0x51:
        print('  ARM7 game list: absent')
        return
    run = lambda off: BASE['arm7boot'] + off - WRAM_IMAGE_DELTA_FW6
    code, val, addr = struct.unpack_from('<4sII', d, i)
    print(f'  ARM7 download entry (run {run(i):#010x}): {code.decode()} GGID {val:#x} patch {addr:#010x}')
    extra = words(d, i - 8, 2)
    repl = words(d, i + 12, 5)
    print(f'  extra words (run {run(i - 8):#010x}): ' + ' '.join(f'{w:08X}' for w in extra))
    print(f'  replacement (run {run(i + 12):#010x}): ' + ' '.join(f'{w:08X}' for w in repl))
    t = i + 32
    print(f'  card list (run {run(t):#010x}):')
    for n in range(11):
        code, ver, mask, a1, a2 = struct.unpack_from('<4sBBxxII', d, t + 16 * n)
        vs = 'any < 8' if ver == 0xFF else str(ver)
        print(f'    {code.decode()} version {vs:7s} mask {mask:#04x} patch {a1:#010x} second {a2:#010x}')


def scan(ver, variants):
    code_re = re.compile(rb'^A[A-Z0-9]{2}[JEPK]$|^NTRJ$')
    lits = {0x027FFE0C: 'header game code', 0x027FFE10: 'header maker code', 0x027FFE1E: 'header ROM version'}
    for part, f in FILES.items():
        p = os.path.join(variants, f'fw{ver}', f)
        if not os.path.exists(p) or part == 'arm9gui':
            continue
        d = open(p, 'rb').read()
        for o in range(0, len(d) - 3, 4):
            w = struct.unpack_from('<I', d, o)[0]
            if w in lits:
                print(f'    scan {part} {BASE[part] + o:#010x} literal {lits[w]}')
            if code_re.match(d[o:o + 4]):
                print(f'    scan {part} {BASE[part] + o:#010x} code-like word {d[o:o + 4].decode()}')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--variants', required=True)
    ap.add_argument('--scan', action='store_true')
    a = ap.parse_args()
    for ver in range(1, 8):
        d9 = open(os.path.join(a.variants, f'fw{ver}', FILES['arm9boot']), 'rb').read()
        d7 = open(os.path.join(a.variants, f'fw{ver}', FILES['arm7boot']), 'rb').read()
        print(f'fw{ver}')
        sm64(ver, d9)
        fw6_list(d7)
        if a.scan:
            scan(ver, a.variants)


if __name__ == '__main__':
    main()
