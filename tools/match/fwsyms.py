"""
Recover the value of symbols from the firmware itself, through the relocations of the compiled
objects: a function of an object sits at a known firmware address (Ghidra export), so the firmware
bytes at the position of a relocation give the value of the referenced symbol:
  R_ARM_ABS32        firmware word = symbol + addend (addend = the word in the object)
  R_ARM_THM_CALL / R_ARM_THM_PC22, R_ARM_PC24, R_ARM_CALL   branch target decoded from the firmware
A call that goes through a linker veneer gives the veneer address; the veneer is decoded too.

Used by relink.py for the symbols that no object defines yet (linker-made constants, firmware
variables only declared `extern`), and to check a definition once written.
"""
import os, struct, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import check  # noqa: E402

READELF = os.environ.get('DEVKITARM', 'C:/devkitPro/devkitARM') + '/bin/arm-none-eabi-readelf'


def elf_sections_and_symbols(obj):
    data = open(obj, 'rb').read()
    shoff, = struct.unpack_from('<I', data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', data, 0x2E)
    sh = [struct.unpack_from('<IIIIIIIIII', data, shoff + i * shentsize) for i in range(shnum)]
    strtab_sh = sh[shstrndx]

    def name(off, s):
        e = data.index(b'\0', s[4] + off)
        return data[s[4] + off:e].decode('latin1')
    sections = [name(s[0], strtab_sh) for s in sh]
    syms = []
    for i, s in enumerate(sh):
        if s[1] == 2:                                    # SYMTAB
            strs = sh[s[6]]
            for k in range(s[5] // 16):
                st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from('<IIIBBH', data, s[4] + k * 16)
                syms.append((name(st_name, strs), st_value, st_size, st_info, st_shndx))
    relocs = []
    for i, s in enumerate(sh):
        if s[1] in (4, 9):                               # RELA (CodeWarrior) or REL
            target = s[7]
            symtab = sh[s[6]]
            strs = sh[symtab[6]]
            esz = 12 if s[1] == 4 else 8
            for k in range(s[5] // esz):
                r_off, r_info = struct.unpack_from('<II', data, s[4] + k * esz)
                if s[1] == 4:
                    addend, = struct.unpack_from('<i', data, s[4] + k * esz + 8)
                else:
                    addend, = struct.unpack_from('<I', data, sh[target][4] + r_off) if sh[target][1] != 8 else (0,)
                symi, typ = r_info >> 8, r_info & 0xFF
                st_name, = struct.unpack_from('<I', data, symtab[4] + symi * 16)
                relocs.append((target, r_off, typ, name(st_name, strs), addend))
    return data, sh, sections, syms, relocs


def decode_branch(fw, base, at, thumb):
    if thumb:
        hi, lo = struct.unpack_from('<HH', fw, at - base)
        off = ((hi & 0x7FF) << 12) | ((lo & 0x7FF) << 1)
        if off & 0x400000:
            off -= 0x800000
        return at + 4 + off
    w, = struct.unpack_from('<I', fw, at - base)
    off = (w & 0xFFFFFF) << 2
    if off & 0x2000000:
        off -= 0x4000000
    return at + 8 + off


def recover(objects, wanted, func_addr):
    """objects: list of (object path, part); wanted: set of symbol names; func_addr(part, name) -> address
    or None. Returns {symbol: (value, kind, evidence)} for every symbol found."""
    found = {}
    for obj, part in objects:
        try:
            data, sh, sections, syms, relocs = elf_sections_and_symbols(obj)
        except Exception:
            continue
        # function symbols per section (CodeWarrior: one function per section)
        by_section = {}
        for n, v, size, info, shndx in syms:
            if info & 0xF == 2 and not n.startswith('$'):
                by_section.setdefault(shndx, []).append((v, n))
        binf, base = check.PARTS[part][0], check.PARTS[part][1]
        fw = None
        for target, off, typ, sym, addend in relocs:
            if sym not in wanted or sym in found:
                continue
            owners = [(v, n) for v, n in by_section.get(target, []) if v <= off]
            if not owners:
                continue
            v, fn = max(owners)
            fa = func_addr(part, fn)
            if fa is None:
                continue
            if fw is None:
                fw = open(check.DUMP + binf, 'rb').read()
            at = fa + off - v
            if typ == 2:                                 # R_ARM_ABS32
                w, = struct.unpack_from('<I', fw, at - base)
                found[sym] = ((w - addend) & 0xFFFFFFFF, 'abs32', f'{fn}+0x{off - v:X}')
            elif typ in (10, 30):                        # THM_CALL / THM_PC22
                found[sym] = (decode_branch(fw, base, at, True), 'call', f'{fn}+0x{off - v:X}')
            elif typ in (1, 28, 29):                     # PC24 / CALL / JUMP24
                found[sym] = (decode_branch(fw, base, at, False), 'call', f'{fn}+0x{off - v:X}')
    return found
