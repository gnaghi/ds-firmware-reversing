"""
Print C-like layouts of structures (offset, type, name, array dims) from the DWARF info of a linked
SDK component (.nef): the reference for older SDK structure layouts (e.g. the NITRO SDK v2.0RC3 WM
work structures, from components/mongoose).

Usage: python tools/match/dwarf_struct.py <file.nef> STRUCT [STRUCT...]
"""
import sys

from elftools.elf.elffile import ELFFile


def member_offset(die):
    loc = die.attributes.get('DW_AT_data_member_location')
    if loc is None:
        return 0
    v = loc.value
    if isinstance(v, int):
        return v
    if v and v[0] == 0x0C:                      # DW_OP_const4u
        return v[1] | v[2] << 8 | v[3] << 16 | v[4] << 24
    if v and v[0] == 0x23:                      # DW_OP_plus_uconst
        r, s = 0, 0
        for b in v[1:]:
            r |= (b & 0x7F) << s
            s += 7
            if not b & 0x80:
                break
        return r
    return v


def type_name(die):
    dims = ''
    while die is not None:
        t = die.tag
        if t in ('DW_TAG_base_type', 'DW_TAG_typedef', 'DW_TAG_structure_type', 'DW_TAG_union_type',
                 'DW_TAG_enumeration_type'):
            n = die.attributes.get('DW_AT_name')
            kind = {'DW_TAG_structure_type': 'struct ', 'DW_TAG_union_type': 'union ',
                    'DW_TAG_enumeration_type': 'enum '}.get(t, '')
            return (kind + (n.value.decode('latin1') if n else '<anon>')), dims
        if t == 'DW_TAG_pointer_type':
            inner = die.get_DIE_from_attribute('DW_AT_type') if 'DW_AT_type' in die.attributes else None
            n, d = type_name(inner) if inner is not None else ('void', '')
            return n + ' *', dims + d
        if t == 'DW_TAG_array_type':
            for sub in die.iter_children():
                if sub.tag == 'DW_TAG_subrange_type':
                    ub = sub.attributes.get('DW_AT_upper_bound')
                    dims += '[%d]' % (ub.value + 1 if ub else 0)
        if t == 'DW_TAG_subroutine_type':
            return 'void (*)()', dims
        if 'DW_AT_type' not in die.attributes:
            return 'void', dims
        die = die.get_DIE_from_attribute('DW_AT_type')
    return '?', dims


def main():
    path, want = sys.argv[1], set(sys.argv[2:])
    dwarf = ELFFile(open(path, 'rb')).get_dwarf_info()
    for cu in dwarf.iter_CUs():
        for die in cu.iter_DIEs():
            if die.tag not in ('DW_TAG_structure_type', 'DW_TAG_union_type'):
                continue
            n = die.attributes.get('DW_AT_name')
            if not n or n.value.decode('latin1') not in want or 'DW_AT_byte_size' not in die.attributes:
                continue
            name = n.value.decode('latin1')
            want.discard(name)
            print(f'struct {name} /* size 0x{die.attributes["DW_AT_byte_size"].value:x} */')
            for m in die.iter_children():
                if m.tag != 'DW_TAG_member':
                    continue
                mt, dims = type_name(m.get_DIE_from_attribute('DW_AT_type'))
                bits = ''
                if 'DW_AT_bit_size' in m.attributes:
                    bits = ' : %d' % m.attributes['DW_AT_bit_size'].value
                mn = m.attributes['DW_AT_name'].value.decode('latin1') if 'DW_AT_name' in m.attributes else ''
                print(f'    /* 0x{member_offset(m):04x} */ {mt} {mn}{dims}{bits};')
            print()
        if not want:
            break


if __name__ == '__main__':
    main()
