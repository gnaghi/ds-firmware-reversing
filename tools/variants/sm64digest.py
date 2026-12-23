"""
Map the 7 digests of the fw3-fw6 Super Mario 64 DS Download Play patch record (spec chapter 12
§12.6.2) to a game image's overlay table and overlays. Analysis only: prints indices and addresses.

  python tools/variants/sm64digest.py --part1 <fwN>/part1_arm9boot.bin ROM.nds [ROM.nds ...]

For each image: expands the ARM9 static (backward LZ, end taken from the NitroSDK module
parameters), finds the record of the image's game code (ASMJ = record 0, ASME = record 1; for any
other code both records are tried), takes the 64-byte HMAC key at the record's pointer P[7], and
reports which overlays and whether the overlay table match a record digest
(HMAC-SHA1(key, overlay file as stored in the ROM / overlay table)). It also prints the overlay
flags histogram (bit 1 = digest-check flag) and the size of the game's own overlay digest table
when the image carries the key at another address (pass --key-addr / --table ADDR,END).
"""
import argparse
import hashlib
import hmac
import struct

SIG = struct.pack('<2I', 0xDEC00621, 0x2106C0DE)
BLOCK_START = bytes.fromhex('1d0000ea00402de9')
RECORD_SIZE = 184


def blz_expand(data):
    """NitroSDK backward LZ (MI_UncompressBackward) of a whole buffer."""
    hdr_word, extra = struct.unpack_from('<II', data, len(data) - 8)
    enc_len, hdr_len = hdr_word & 0xFFFFFF, hdr_word >> 24
    out = bytearray(data) + bytearray(extra)
    src, dst, stop = len(data) - hdr_len, len(out), len(data) - enc_len
    while src > stop:
        src -= 1
        flags = out[src]
        for _ in range(8):
            if src <= stop:
                break
            if flags & 0x80:
                src -= 2
                v = out[src] | (out[src + 1] << 8)
                for _ in range((v >> 12) + 3):
                    dst -= 1
                    out[dst] = out[dst + (v & 0xFFF) + 3]
            else:
                src -= 1
                dst -= 1
                out[dst] = out[src]
            flags = (flags << 1) & 0xFF
    return bytes(out)


def arm9_image(rom):
    off, _entry, ram, size = struct.unpack_from('<4I', rom, 0x20)
    a9 = rom[off:off + size]
    i = a9.find(SIG)
    comp_end = struct.unpack_from('<I', a9, i - 8)[0] if i >= 8 else 0
    if comp_end:
        a9 = blz_expand(a9[:comp_end - ram]) + a9[comp_end - ram:]
    return ram, a9


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part1', required=True)
    ap.add_argument('roms', nargs='+')
    args = ap.parse_args()
    p1 = open(args.part1, 'rb').read()
    blk = p1.find(BLOCK_START)
    records = [p1[blk + 0x100 + k * RECORD_SIZE: blk + 0x100 + (k + 1) * RECORD_SIZE] for k in (0, 1)]
    for path in args.roms:
        rom = open(path, 'rb').read()
        code = rom[0x0C:0x10].decode('ascii', 'replace')
        ram, a9 = arm9_image(rom)
        o, s = struct.unpack_from('<2I', rom, 0x50)
        fat = struct.unpack_from('<I', rom, 0x48)[0]
        flags = {}
        print(f'== {path}: {code}, ROM version {rom[0x1E]}, {s // 32} ARM9 overlays')
        for e in (struct.unpack_from('<8I', rom, o + 32 * i) for i in range(s // 32)):
            flags[e[7] >> 24] = flags.get(e[7] >> 24, 0) + 1
        print('  overlay flags histogram:', {hex(k): v for k, v in sorted(flags.items())})
        for k in ({'ASMJ': [0], 'ASME': [1]}.get(code, [0, 1])):
            rec = records[k]
            digests = [rec[20 * n: 20 * n + 20] for n in range(7)]
            key_addr = struct.unpack_from('<I', rec, 0x8C + 7 * 4)[0]
            key = a9[key_addr - ram: key_addr - ram + 64]
            print(f'  record {k}: key at P[7] {key_addr:#010x}')
            hits = 0
            for i in range(s // 32):
                e = struct.unpack_from('<8I', rom, o + 32 * i)
                st, _en = struct.unpack_from('<2I', rom, fat + 8 * e[6])
                ln = (e[7] & 0xFFFFFF) if (e[7] >> 24) & 1 else e[2]
                d = hmac.new(key, rom[st:st + ln], hashlib.sha1).digest()
                if d in digests:
                    hits += 1
                    n = digests.index(d)
                    print(f'    overlay {e[0]} (ram {e[1]:#010x}) = digest {n}'
                          f'{"  (= id & 7)" if e[0] & 7 == n else ""}')
            if hmac.new(key, rom[o:o + s], hashlib.sha1).digest() in digests:
                print(f'    overlay table = digest {digests.index(hmac.new(key, rom[o:o + s], hashlib.sha1).digest())}')
            print(f'    {hits} overlay(s) matched')


if __name__ == '__main__':
    main()
