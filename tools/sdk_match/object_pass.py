"""
Whole-object identification: for every code section of every SDK library member (all SDK trees),
search the section bytes (relocations masked) in the firmware parts of the same processor. When the
section is found exactly once, every function symbol of that section is identified at
<hit> + <symbol offset>, including the tiny ones (< 24 bytes) that sdkmatch.py ignores (SVC stubs,
getters, veneer-sized helpers). Functions already marked in Ghidra ([match] / [sdkmatch) and names
already present at another address are skipped.

Output per part: <out>/objpass_<part>.tsv in the MarkBatch / ApplySdkAnnot format
    addr \t name \t name \t thumb(0/1) \t comment ("[sdkmatch <date>]")
Usage: python tools/sdk_match/object_pass.py --out <dir> [--min-section 32]
"""
import argparse, collections, datetime, glob, os, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
SDK = os.environ.get('NIOUFW_SDKDIR', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'sdk'))
FW = os.environ.get('DS_DUMP_DIR', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'dump', 'dumped'))
PARTS = {'arm9boot': (0x02320000, 'arm9boot.bin', 'ARM9'), 'arm7boot': (0x037FA800, 'arm7boot_rebased.bin', 'ARM7'),
         'arm9gui': (0x02358B20, 'arm9gui.bin', 'ARM9'), 'arm7gui': (0x02300200, 'arm7gui.bin', 'ARM7')}


def ar_members(data):
    off = 8
    while off + 60 <= len(data):
        hdr = data[off:off + 60]
        name = hdr[:16].decode('latin1').strip().rstrip('/')
        size = int(hdr[48:58])
        body = data[off + 60:off + 60 + size]
        off += 60 + size + (size & 1)
        if name.startswith('/') or not name:
            continue
        yield name, body


def code_sections(obj):
    """Yield (section bytes, mask, [(offset, name, thumb)]) for each executable section."""
    if obj[:4] != b'\x7fELF':
        return
    e_shoff, = struct.unpack_from('<I', obj, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from('<HHH', obj, 0x2e)
    sh = [struct.unpack_from('<IIIIIIIIII', obj, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    symtab = strtab = None
    for s in sh:
        if s[1] == 2:
            symtab, strtab = s, sh[s[6]]
    if symtab is None:
        return
    def nm(o):
        e = obj.index(b'\0', strtab[4] + o)
        return obj[strtab[4] + o:e].decode('latin1')
    syms = []
    for j in range(symtab[5] // 16):
        st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from('<IIIBBH', obj, symtab[4] + j * 16)
        syms.append((st_shndx, st_value, st_info & 0xf, nm(st_name)))
    relocs = collections.defaultdict(list)
    for s in sh:
        if s[1] == 9:
            for k in range(s[5] // 8):
                r_off, r_info = struct.unpack_from('<II', obj, s[4] + k * 8)
                relocs[s[7]].append(r_off)
        elif s[1] == 4:
            for k in range(s[5] // 12):
                r_off, r_info, _ = struct.unpack_from('<III', obj, s[4] + k * 12)
                relocs[s[7]].append(r_off)
    for shndx, s in enumerate(sh):
        if not (s[2] & 4) or s[1] == 8 or s[5] == 0:
            continue
        sec = obj[s[4]:s[4] + s[5]]
        mask = bytearray(b'\xff' * len(sec))
        for r_off in relocs[shndx]:
            for b in range(4):
                if r_off + b < len(sec):
                    mask[r_off + b] = 0
        maps = sorted((v & ~1, n) for i, v, t, n in syms if i == shndx and n in ('$t', '$a', '$d'))
        funcs = []
        for i, v, t, n in syms:
            if i != shndx or t not in (0, 2) or not n or n.startswith(('$', '.')):
                continue
            off = v & ~1
            thumb = bool(v & 1)
            prev = [m for o, m in maps if o <= off]
            if prev:
                thumb = prev[-1] == '$t'
            funcs.append((off, n, thumb))
        if funcs:
            yield sec, bytes(mask), sorted(funcs)


def ghidra_rows(part):
    rows = {}
    for l in open(os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{part}.tsv'), encoding='utf-8', errors='replace'):
        c = l.rstrip('\n').split('\t')
        if len(c) >= 6:
            rows[int(c[0], 16)] = c
    return rows


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', required=True)
    ap.add_argument('--min-section', type=int, default=32)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    fw = {p: open(os.path.join(FW, v[1]), 'rb').read() for p, v in PARTS.items()}
    libs = sorted(glob.glob(SDK + '/**/*.a', recursive=True))
    libs = [l for l in libs if '__MACOSX' not in l and 'IrisSDK' not in l and 'TwlSDK' not in l and 'mwccarm' not in l]
    found = collections.defaultdict(dict)       # part -> addr -> (name, thumb, lib)
    seen_sections = set()
    for lib in libs:
        rel = os.path.relpath(lib, SDK).replace(os.sep, '/')
        proc = 'ARM7' if ('ARM7' in rel or '_sp' in os.path.basename(rel)) else 'ARM9'
        try:
            data = open(lib, 'rb').read()
        except OSError:
            continue
        if data[:8] != b'!<arch>\n':
            continue
        for mname, obj in ar_members(data):
            try:
                secs = list(code_sections(obj))
            except Exception:
                continue
            for sec, mask, funcs in secs:
                if len(sec) < a.min_section or sum(1 for x in mask if x == 0xff) < 24:
                    continue
                key = (sec, mask)
                if key in seen_sections:
                    continue
                seen_sections.add(key)
                rx = re.compile(b''.join(re.escape(sec[i:i + 1]) if mask[i] == 0xff else b'.' for i in range(len(sec))), re.DOTALL)
                for part, (base, _, pproc) in PARTS.items():
                    if pproc != proc:
                        continue
                    hits = [m.start() for m in rx.finditer(fw[part]) if m.start() % 2 == 0]
                    if len(hits) != 1:
                        continue
                    for off, name, thumb in funcs:
                        addr = base + hits[0] + off
                        found[part].setdefault(addr, (name, thumb, f'{rel} ({mname})'))
    today = datetime.date.today().isoformat()
    for part in PARTS:
        gh = ghidra_rows(part)
        names_at = {row[1]: ad for ad, row in gh.items()}
        rows, skipped = [], []
        for addr, (name, thumb, src) in sorted(found[part].items()):
            row = gh.get(addr)
            plate = row[5] if row else ''
            if '[match]' in plate or '[sdkmatch' in plate:
                continue
            other = names_at.get(name)
            if other is not None and other != addr:
                skipped.append(f'{addr:08x} {name}: name already at {other:08x}')
                continue
            cur = row[1] if row else ''
            note = (f'SDK {name} -- whole object {src} byte-identical (relocations masked)'
                    f'{" [previous Ghidra name: " + cur + "]" if cur and cur != name else ""} [sdkmatch {today}]')
            rows.append(f'{addr:08x}\t{name}\t{name}\t{1 if thumb else 0}\t{note}')
        open(os.path.join(a.out, f'objpass_{part}.tsv'), 'w', encoding='utf-8').write('\n'.join(rows) + ('\n' if rows else ''))
        open(os.path.join(a.out, f'objpass_{part}_skipped.txt'), 'w', encoding='utf-8').write('\n'.join(skipped) + '\n')
        print(f'{part}: {len(rows)} new functions ({len(found[part])} located), {len(skipped)} skipped (name elsewhere)')


if __name__ == '__main__':
    main()
