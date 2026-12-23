"""
Copy into src/match/<part>/sdk/<lib>/ the SDK sources of the functions identified byte-for-byte
(sdkmatch_details.json), and write src/match/<part>/sdk/MANIFEST.tsv:
    addr | function | lib | object | source (relative to sdk/) | copy (relative to the repo) | mode
Functions whose source does not exist (NitroCrypto: binary lib only) are listed with source = "-":
the library object will be linked directly.

Usage: python tools/sdk_match/copy_sources.py   (from anywhere)
"""
import json, os, glob, struct, shutil, collections, sys

SDK = os.environ.get('NIOUFW_SDKDIR', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'sdk'))
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
HERE = os.path.dirname(os.path.abspath(__file__))
# Library priority per part (lib path prefix)
PRIO = {
    # 2026-09-20: the firmware is NitroSDK 2.0 era; the 2.x libs identify more functions (libos, libspi,
    # libsnd, libmb, libwm). They rank after 3.x so that the existing 3.x copies stay (hand-adapted
    # units carry a 'nioufw:' note and are never overwritten); units only identified by 2.x come from 2.x.
    'arm9boot': ['NitroSDK-3_0-060125/NitroSDK/lib/ARM9-TS/Rom/', 'NitroSDK-3_2/lib/ARM9-TS/Rom/', 'NITRO SDK v2.0RC3/lib/ARM9-TS/Rom/', 'NitroSDK-2_2a-050826/NitroSDK/lib/ARM9-TS/Rom/', 'NitroCrypto/lib/ARM9-TS/Rom/', 'NitroSDK-1_0-040416/lib/ARM9-TEG/Rom/'],
    'arm9gui':  ['NitroSDK-3_0-060125/NitroSDK/lib/ARM9-TS/Rom/', 'NitroSDK-3_2/lib/ARM9-TS/Rom/', 'NITRO SDK v2.0RC3/lib/ARM9-TS/Rom/', 'NitroSDK-2_2a-050826/NitroSDK/lib/ARM9-TS/Rom/', 'NitroCrypto/lib/ARM9-TS/Rom/', 'NitroSDK-1_0-040416/lib/ARM9-TEG/Rom/'],
    'arm7boot': ['NitroSDK-3_2/lib/ARM7-TS/Rom/', 'NitroSDK-3_2/lib/NitroWireless/ARM7-TS/Rom/', 'NitroSDK-3_0-060125/NitroSDK/lib/ARM9-TS/Rom/', 'NITRO SDK v2.0RC3/lib/ARM9-TS/Rom/', 'NitroSDK-2_2a-050826/NitroSDK/lib/ARM9-TS/Rom/', 'NitroSDK-1_0-040416/lib/ARM7-TEG/Rom/'],
    'arm7gui':  ['NitroSDK-3_2/lib/ARM7-TS/Rom/', 'NitroSDK-3_2/lib/NitroWireless/ARM7-TS/Rom/', 'NitroSDK-3_0-060125/NitroSDK/lib/ARM9-TS/Rom/', 'NITRO SDK v2.0RC3/lib/ARM9-TS/Rom/', 'NitroSDK-2_2a-050826/NitroSDK/lib/ARM9-TS/Rom/', 'NitroSDK-1_0-040416/lib/ARM7-TEG/Rom/'],
}
# Source roots per SDK (preference order)
SRC_ROOTS = {
    'NitroSDK-3_0-060125': ['NitroSDK-3_0-060125/NitroSDK/build/libraries'],
    'NitroSDK-3_2': ['NitroSDK-3_2/build/libraries'],
    'NitroSDK-1_0-040416': ['NitroSDK-1_0-040416/build/libraries'],
    'NITRO SDK v2.0RC3': ['NITRO SDK v2.0RC3/build/libraries', 'NitroSDK-2_2a-050826/NitroSDK/build/libraries'],   # 2.0 RC3 has no snd/ sources
    'NitroSDK-2_2a-050826': ['NitroSDK-2_2a-050826/NitroSDK/build/libraries'],
    'NitroCrypto': [],
    # 2026-09-23: the firmware WL driver is Marionea 2.60 (24-version sweep, docs/method/partial_matches.md)
    'WL': ['NitroSDK-3_2/add-ins/NitroWireless/Marionea-2.60.00/WL/src', 'NitroSDK-3_2/add-ins/NitroWireless/Marionea-2.78.00/WL/src', 'Marionea-2.81.00/WL/src'],
}


def ar_members(data):
    off = 8
    longnames = b''
    while off + 60 <= len(data):
        hdr = data[off:off + 60]
        raw = hdr[:16].decode('latin1').strip()
        size = int(hdr[48:58])
        body = data[off + 60:off + 60 + size]
        off += 60 + size + (size & 1)
        if raw == '//':
            longnames = body
            continue
        if raw.startswith('/') and raw[1:].isdigit():   # GNU long name: "/offset"
            o = int(raw[1:])
            e = longnames.find(b'\n', o)
            name = longnames[o:e].decode('latin1').rstrip('/')
        elif raw.startswith('/'):
            continue
        else:
            name = raw.rstrip('/')
        if name:
            yield name, body


def elf_func_names(obj):
    if obj[:4] != b'\x7fELF':
        return set()
    e_shoff, = struct.unpack_from('<I', obj, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from('<HHH', obj, 0x2e)
    sh = [struct.unpack_from('<IIIIIIIIII', obj, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    symtab = next((s for s in sh if s[1] == 2), None)
    if not symtab:
        return set()
    strtab = sh[symtab[6]]
    names = set()
    for j in range(symtab[5] // 16):
        st_name, st_value, st_size, st_info, _, st_shndx = struct.unpack_from('<IIIBBH', obj, symtab[4] + j * 16)
        if (st_info & 0xf) == 2 and 0 < st_shndx < e_shnum:
            e = obj.find(b'\0', strtab[4] + st_name)
            names.add(obj[strtab[4] + st_name:e].decode('latin1'))
    return names


_member_cache = {}


def member_of(lib, func):
    if lib not in _member_cache:
        m = {}
        data = open(os.path.join(SDK, lib), 'rb').read()
        if data[:8] == b'!<arch>\n':
            for mname, obj in ar_members(data):
                for n in elf_func_names(obj):
                    m.setdefault(n, mname)
        else:
            for n in elf_func_names(data):
                m[n] = os.path.basename(lib)
        _member_cache[lib] = m
    return _member_cache[lib].get(func)


_src_index = {}


def find_source(sdk_key, member, proc):
    """Look for <member>.c under the source roots; prefer the directory of the right processor."""
    # Member names of the .a archives are truncated to 15 characters and sometimes lower-cased
    # (wlnic.o -> WlNic.c, wmsp_wl_control. -> wmsp_wl_control.c): case-insensitive comparison,
    # and prefix comparison when the name is truncated.
    base = (member[:-2] if member.endswith('.o') else member.rstrip('.')).lower()
    truncated = len(member) >= 15
    cands = []
    for root in SRC_ROOTS.get(sdk_key, []):
        if root not in _src_index:
            _src_index[root] = glob.glob(os.path.join(SDK, root, '**', '*.c'), recursive=True)
        for f in _src_index[root]:
            b = os.path.basename(f)[:-2].lower()
            if b == base or (truncated and b.startswith(base)):
                cands.append(os.path.relpath(f, SDK).replace('\\', '/'))
    if not cands:
        return None
    pref = [c for c in cands if f'/{proc}/' in c] + [c for c in cands if '/common/' in c] + cands
    return pref[0]


def main():
    d = json.load(open(os.path.join(HERE, 'sdkmatch_details.json')))
    per_part = collections.defaultdict(dict)  # part -> addr -> (name, lib, size)
    for lib, hits in d.items():
        for part, addr, name, size in hits:
            if size < 24:
                continue
            cur = per_part[part].get(addr)
            rank = next((i for i, p in enumerate(PRIO[part]) if lib.startswith(p) and ('.thumb' in lib or lib.endswith('crt0.o'))), 99)
            if cur is None or rank < cur[3]:
                per_part[part][addr] = (name, lib, size, rank)
    total = collections.Counter()
    for part, funcs in per_part.items():
        proc = 'ARM9' if part.startswith('arm9') else 'ARM7'
        outdir = os.path.join(ROOT, 'src', 'match', part, 'sdk')
        os.makedirs(outdir, exist_ok=True)
        rows = []
        copied = set()
        # Pass 1: resolve the source of every function; a destination copy is taken from the source of
        # its best-ranked function (PRIO), so that a unit matched by 3.x for most functions and by 2.x
        # for one of them keeps its 3.x copy (2026-09-20).
        resolved = {}
        best_src = {}
        for addr, (name, lib, size, rank) in sorted(funcs.items()):
            top = lib.split('/')[0]
            libname = os.path.basename(lib).replace('.thumb', '').replace('.a', '').replace('.o', '')
            sdk_key = 'WL' if 'NitroWireless' in lib else top
            member = member_of(lib, name) or '?'
            src = find_source(sdk_key, member, proc) if member != '?' else None
            mode = 'thumb' if '.thumb' in lib else 'arm'
            dst_rel = f'src/match/{part}/sdk/{libname}/{os.path.basename(src)}' if src else '-'
            resolved[addr] = (name, lib, member, src, dst_rel, mode)
            if src and (dst_rel not in best_src or rank < best_src[dst_rel][0]):
                best_src[dst_rel] = (rank, src)
        # Hand-adapted copies ("nioufw:" note) anywhere in the part: never overwritten, and a copy of
        # the same unit under another lib directory is not made (it would duplicate or fail to build).
        adapted = {}
        for f in glob.glob(os.path.join(outdir, '*', '*.c')):
            if 'nioufw:' in open(f, encoding='utf-8', errors='replace').read(400):
                adapted[os.path.basename(f)] = os.path.relpath(f, ROOT).replace(os.sep, '/')
        # Pass 2: copy and write the manifest rows.
        for addr, (name, lib, member, src, dst_rel, mode) in sorted(resolved.items()):
            if src:
                base = os.path.basename(src)
                if base in adapted:
                    if dst_rel != adapted[base] and dst_rel not in copied:
                        print('  skipped (hand-adapted twin exists):', dst_rel, '->', adapted[base])
                    dst_rel = adapted[base]
                    copied.add(dst_rel)
                elif dst_rel not in copied:
                    dst = os.path.join(ROOT, dst_rel)
                    os.makedirs(os.path.dirname(dst), exist_ok=True)
                    shutil.copyfile(os.path.join(SDK, best_src[dst_rel][1]), dst)
                    copied.add(dst_rel)
                total['source'] += 1
            else:
                total['object-only'] += 1
            rows.append(f'{addr:08x}\t{name}\t{lib}\t{member}\t{src or "-"}\t{dst_rel}\t{mode}')
        open(os.path.join(outdir, 'MANIFEST.tsv'), 'w', encoding='utf-8').write(
            '# addr\tfunction\tlib (sdk/)\tobject\tsource (sdk/)\tcopy (repo)\tmode\n' + '\n'.join(rows) + '\n')
        print(f'{part}: {len(rows)} functions, {len(copied)} source files copied -> src/match/{part}/sdk/')
    print(dict(total))


if __name__ == '__main__':
    main()
