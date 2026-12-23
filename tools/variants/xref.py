"""
Find references to an address in a firmware version: Thumb BL/BLX pairs, ARM BL/BLX/B, and
literal words (address or address|1), in every part of the given version.

Usage: python tools/variants/xref.py --variants <dir> --ver N ADDR [ADDR ...]
"""
import argparse
import os
import struct

FILES = {'arm9boot': 'part1_arm9boot.bin', 'arm7boot': 'part2_arm7boot.bin',
         'arm9gui': 'part3_arm9gui.bin', 'arm7gui': 'part4_arm7wifi.bin'}
BASE = {'arm9boot': 0x02320000, 'arm7boot': 0x037FA800, 'arm7gui': 0x02300200}
PART3 = {1: 0x023591A0, 2: 0x023591C0, 3: 0x02358D00, 4: 0x02358DC0, 5: 0x02358DC0, 6: 0x02358E00,
         7: 0x02358B20}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--variants', required=True)
    ap.add_argument('--ver', type=int, required=True)
    ap.add_argument('addr', nargs='+')
    a = ap.parse_args()
    targets = {int(x, 16) for x in a.addr}
    base = dict(BASE, arm9gui=PART3[a.ver])
    for part, f in FILES.items():
        d = open(os.path.join(a.variants, f'fw{a.ver}', f), 'rb').read()
        b = base[part]
        for i in range(0, len(d) - 3, 2):
            hw, hw2 = d[i] | d[i + 1] << 8, d[i + 2] | d[i + 3] << 8
            if hw >> 11 == 0x1E and hw2 >> 11 in (0x1F, 0x1D):
                off = ((hw & 0x7FF) << 12) | ((hw2 & 0x7FF) << 1)
                if off & 0x400000:
                    off -= 0x800000
                t = b + i + 4 + off
                if t in targets or (t & ~3) in targets:
                    print(f'{part} {b + i:08X} thumb BL{"X" if hw2 >> 11 == 0x1D else ""} -> {t:08X}')
            if i % 4 == 0:
                w = struct.unpack_from('<I', d, i)[0]
                if (w >> 25) & 7 == 5:
                    t = b + i + 8 + ((((w & 0xFFFFFF) ^ 0x800000) - 0x800000) << 2)
                    if w >> 28 == 0xF:
                        t += ((w >> 24) & 1) << 1
                    if t in targets:
                        print(f'{part} {b + i:08X} arm branch {w:08X} -> {t:08X}')
                if w in targets or (w & ~1) in targets:
                    print(f'{part} {b + i:08X} literal {w:08X}')


if __name__ == '__main__':
    main()
