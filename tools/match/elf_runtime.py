"""
Identify compiler-runtime functions of a firmware part by comparing them with the same symbols found in
linked ELF executables (.nef/.elf) of the SDK trees: the bytes of each candidate symbol are compared
with the firmware function, ARM/Thumb BL instructions masked (linked offsets differ).

Usage: python tools/match/elf_runtime.py --part arm7boot NAME@ADDR:SIZE ...
"""
import argparse, glob, os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import check

SDK = os.environ.get('NIOUFW_SDKDIR', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'sdk'))


def sbin_image(data, sbin):
    """Segments (vaddr, size, offset in sbin) of a symbol-only .nef whose bytes are in the .sbin beside it.

    The .sbin is the static module followed by the autoload blocks, in program-header order, without
    the .bss segments: take every other PT_LOAD segment (code/data, then its bss) and keep the first
    count whose sizes add up to the .sbin size."""
    e_phoff, = struct.unpack_from('<I', data, 0x1c)
    e_phentsize, e_phnum = struct.unpack_from('<HH', data, 0x2a)
    ph = []
    for i in range(e_phnum):
        p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz = struct.unpack_from('<IIIIII', data, e_phoff + i * e_phentsize)
        if p_type == 1:
            ph.append((p_vaddr, p_memsz))
    for n in range(len(ph), 0, -1):
        pick = ph[0:2 * n:2]
        if sum(sz for _, sz in pick) == len(sbin):
            segs, off = [], 0
            for vaddr, sz in pick:
                segs.append((vaddr, sz, off))
                off += sz
            return segs
    return []


def elf_syms(data, sbin=None):
    """(name, bytes) of the function/object symbols of an ELF (relocatable object or linked .nef).
    sbin: raw image of a symbol-only .nef (see sbin_image)."""
    if data[:4] != b'\x7fELF':
        return
    e_type, = struct.unpack_from('<H', data, 0x10)
    e_phoff, e_shoff = struct.unpack_from('<II', data, 0x1c)
    e_phentsize, e_phnum = struct.unpack_from('<HH', data, 0x2a)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from('<HHH', data, 0x2e)
    sh = [struct.unpack_from('<IIIIIIIIII', data, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    # Linked executables (.nef from the CodeWarrior linker) may describe their content only through
    # the program headers (section sizes 0): map symbol addresses through the PT_LOAD segments then.
    segs = []
    if sbin is not None:
        segs = sbin_image(data, sbin)
    elif e_type == 2:
        for i in range(e_phnum):
            p_type, p_offset, p_vaddr, p_paddr, p_filesz = struct.unpack_from('<IIIII', data, e_phoff + i * e_phentsize)
            if p_type == 1 and p_filesz:
                segs.append((p_vaddr, p_filesz, p_offset))

    def seg_off(addr, size):
        for vaddr, filesz, offset in segs:
            if vaddr <= addr and addr + size <= vaddr + filesz:
                return offset + addr - vaddr
        return None

    for s in sh:
        if s[1] != 2:
            continue
        strtab = sh[s[6]]
        for j in range(s[5] // 16):
            st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from('<IIIBBH', data, s[4] + j * 16)
            if st_shndx == 0 or st_shndx >= len(sh) or st_size == 0:
                continue
            e = data.index(b'\0', strtab[4] + st_name)
            name = data[strtab[4] + st_name:e].decode('latin1')
            sec = sh[st_shndx]
            if segs:
                off = seg_off(st_value & ~1, st_size)
                if off is None:
                    continue
            else:
                if sec[5] == 0:
                    continue                    # empty section: no bytes to compare
                off = sec[4] + (st_value & ~1) - sec[3]
            src = sbin if sbin is not None else data
            if 0 <= off < len(src):
                yield name, src[off:off + st_size]


def same(a, b, thumb):
    """Compare two code blobs, BL instructions masked."""
    if len(a) != len(b):
        return False
    i = 0
    while i < len(a):
        if thumb and i + 4 <= len(a):
            h0, h1 = struct.unpack_from('<HH', a, i)
            if (h0 >> 11) == 0x1E and (h1 >> 11) in (0x1F, 0x1D):
                i += 4
                continue
        if not thumb and i % 4 == 0 and i + 4 <= len(a) and (a[i + 3] & 0x0F) == 0x0B and (b[i + 3] & 0x0F) == 0x0B:
            i += 4
            continue
        if a[i] != b[i]:
            return False
        i += 1
    return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('funcs', nargs='+', help='NAME@ADDR:SIZE[:thumb]')
    a = ap.parse_args()
    fw = open(check.DUMP + check.PARTS[a.part][0], 'rb').read()
    base = check.PARTS[a.part][1]
    want = {}
    for f in a.funcs:
        n, rest = f.split('@')
        parts = rest.split(':')
        want[n] = (int(parts[0], 16), int(parts[1]), len(parts) > 2)
    files = [p for p in glob.glob(SDK + '/**/*.nef', recursive=True) + glob.glob(SDK + '/**/*.elf', recursive=True)
             if '__MACOSX' not in p]
    found = {}
    for p in files:
        try:
            data = open(p, 'rb').read()
            for name, body in elf_syms(data):
                key = name.lstrip('_')
                for n, (addr, size, thumb) in want.items():
                    if n.lstrip('_') != key:
                        continue
                    tgt = fw[addr - base:addr - base + len(body)]
                    if len(body) >= size and same(body[:size], tgt[:size], thumb):
                        found.setdefault(n, []).append((name, len(body), os.path.relpath(p, SDK)))
        except Exception:
            continue
    for n in want:
        hits = found.get(n, [])
        print(f'{n:28s} {"EXACT in " + str(len(hits)) + " ELF(s), e.g. " + hits[0][2] + " as " + hits[0][0] if hits else "no exact copy"}')


if __name__ == '__main__':
    main()
