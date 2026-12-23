"""
Check a NitroSDK card image against the firmware's game-compatibility patches (spec chapter 12
§12.6, chapter 3 §3.17). Analysis only: prints header fields, addresses and a few instruction words.

  python tools/variants/romcheck.py ROM.nds [ROM.nds ...]

For each image:
- header fields (title, game code, maker, ROM version, ARM9/ARM7 offset, load address, entry, size);
- where the firmware places the ARM7 binary at hand-over (0x022C0000 buffer if redirected, 01 §6.2);
- the "ac" block at the ROM used-size offset and the WL driver version string of the ARM7 binary;
- NitroSDK version signature words found in the ARM9 and ARM7 binaries (v7 searches from the ARM9
  entry); the "ac" block at the ROM used-size offset (v7's mark 0x027FF87A) and the WL driver
  version string of the ARM7 binary;
- v7's detection: version test + pattern A / pattern B search in the ARM7 binary, patch address;
- fw6's card list: matching entry, patch address(es) mapped to an ARM7 offset, the original words.
"""
import re
import struct
import sys

SIG = struct.pack('<2I', 0xDEC00621, 0x2106C0DE)
PATTERN_A = [0xe59f1028, 0xe59f2028, 0xe1d200b0, 0xe2100001, 0x1afffffc, 0xe1d100b0, 0xe3500006,
             0x0afffff9, 0xe1d100b0, 0xe3500005, 0x0afffff6, 0xe12fff1e, 0x04808214, 0x0480819c]
PATTERN_B = [0xe1d100b0, 0xe3500006, 0x0afffff9, 0xe1d100b0, 0xe3500005, 0x0afffff6, 0xe3a01000,
             0xe59f0068, 0xe1c010b0, 0xe59f0064, 0xe1c010b0, 0xe59f004c, 0xe5900000, 0xe2800c03]
BUF = 0x022C0000

# fw6 card list: code, version (0xFF = any < 8), mask, patch address, second address
FW6 = [('AYAJ', 0, 1, 0x022DB8EC, 0), ('AYAJ', 1, 1, 0x022DB8EC, 0), ('ATGJ', 0, 1, 0x022DBBAC, 0),
       ('ADMJ', 0xFF, 0, 0x022DE964, 0x022DAEDC), ('ADME', 0xFF, 0, 0x022DE964, 0x022DAEDC),
       ('ADMP', 0xFF, 0, 0x022DE964, 0x022DAEDC), ('ASCJ', 0, 0, 0x022DB8E8, 0),
       ('ASCE', 0, 0, 0x022DB8E8, 0), ('ASCP', 0, 0, 0x022DB8E8, 0),
       ('ABLJ', 0, 1, 0x022C39A4, 0x022DAE20), ('AM9J', 0, 0, 0x022C39A4, 0x022DAE20)]


def u32(d, o):
    return struct.unpack_from('<I', d, o)[0]


def find_words(d, pat):
    blob = struct.pack(f'<{len(pat)}I', *pat)
    hits, i = [], d.find(blob)
    while i >= 0:
        if i % 4 == 0:
            hits.append(i)
        i = d.find(blob, i + 1)
    return hits


def sdk_versions(d):
    out, i = [], d.find(SIG)
    while i >= 0:
        if i >= 4:
            out.append((i, u32(d, i - 4)))
        i = d.find(SIG, i + 1)
    return out


def needs_patch(v):
    return v < 0x02027533 or 0x03000000 <= v < 0x03004F4C


def fmt_ver(v):
    return f'{v:#010x} ({v >> 24}.{(v >> 16) & 0xFF} relstep {v & 0xFFFF})'


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    for path in sys.argv[1:]:
        rom = open(path, 'rb').read()
        title = rom[0:12].rstrip(b'\0').decode('ascii', 'replace')
        code = rom[0x0C:0x10].decode('ascii', 'replace')
        maker = rom[0x10:0x12].decode('ascii', 'replace')
        romver = rom[0x1E]
        a9off, a9ent, a9ram, a9size = struct.unpack_from('<4I', rom, 0x20)
        a7off, a7ent, a7ram, a7size = struct.unpack_from('<4I', rom, 0x30)
        banner = u32(rom, 0x68)
        print(f'== {path}')
        print(f'  header title "{title}", code {code}, maker {maker}, ROM version {romver}')
        if banner:
            jp = rom[banner + 0x240: banner + 0x340].decode('utf-16le', 'replace').split('\0')[0]
            en = rom[banner + 0x340: banner + 0x440].decode('utf-16le', 'replace').split('\0')[0]
            print(f'  banner JP: {jp!r}')
            print(f'  banner EN: {en!r}')
        print(f'  ARM9 rom {a9off:#x} entry {a9ent:#010x} ram {a9ram:#010x} size {a9size:#x}')
        print(f'  ARM7 rom {a7off:#x} entry {a7ent:#010x} ram {a7ram:#010x} size {a7size:#x}')
        arm9 = rom[a9off:a9off + a9size]
        arm7 = rom[a7off:a7off + a7size]
        used = u32(rom, 0x80)
        mark = rom[used:used + 2]
        print(f'  ROM used size {used:#x}: bytes there {mark!r} -> v7 "ac" mark 0x027FF87A = '
              f'{1 if mark == b"ac" else 2} ({"in-place" if mark == b"ac" else "entry-stub"} method)')
        wl = re.search(rb'\b2\.\d\d\.\d\d\x00', arm7)
        print(f'  ARM7 WL driver version string: {wl.group()[:-1].decode() if wl else "not found"}')
        redirected = a7ram >= 0x037F8000 or a7ram >= 0x02300000
        place = BUF if redirected else a7ram
        print('  ARM7 at hand-over: ' + (f'redirected to 0x022C0000..{BUF + a7size:#010x}, real address '
                                         f'{a7ram:#010x} saved at 0x027FF860' if redirected
                                         else 'loaded in place (not in the buffer)'))
        for name, binary in (('ARM9', arm9), ('ARM7', arm7)):
            for off, v in sdk_versions(binary):
                print(f'  {name} SDK signature at +{off:#x}: version {fmt_ver(v)}')
        # v7 detection: search from the ARM9 entry to the end of the ARM9 segment
        e = a9ent - a9ram
        v7sig = sdk_versions(arm9[e - 4 if e >= 4 else 0:])
        v7ver = v7sig[0][1] if v7sig else None
        need = v7ver is not None and needs_patch(v7ver)
        print(f'  v7: SDK version {fmt_ver(v7ver) if v7ver is not None else "none"} -> '
              f'{"patch needed" if need else "no patch"}')
        ha, hb = find_words(arm7, PATTERN_A), find_words(arm7, PATTERN_B)
        print(f'  pattern A at ARM7 +{[hex(h) for h in ha]}, pattern B at +{[hex(h) for h in hb]}')
        hit = (ha[0] + 24) if ha else ((hb[0] + 4) if hb else None)
        if hit is not None:
            print(f'  v7 patch point: ARM7 +{hit:#x} = buffer {BUF + hit:#010x}, final {a7ram + hit:#010x}'
                  f'{"" if need else " (not applied: version test fails)"}')
        for c, ver, mask, pa, sa in FW6:
            if c != code or not (ver == romver or (ver == 0xFF and romver < 8)):
                continue
            print(f'  fw6 entry {c} v{ver:#x} mask {mask}: patch {pa:#010x}, second {sa:#010x}')
            for label, a, n in (('patch', pa, 5), ('second', sa, 2)):
                if not a:
                    continue
                off = a - BUF
                w = struct.unpack_from(f'<{n}I', arm7, off) if 0 <= off < len(arm7) - 4 * n else ()
                print(f'    {label} {a:#010x} -> ARM7 +{off:#x} (final {a7ram + off:#010x}): '
                      + ' '.join(f'{x:08x}' for x in w))
            break


if __name__ == '__main__':
    main()
