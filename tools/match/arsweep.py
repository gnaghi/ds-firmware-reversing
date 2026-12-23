"""
Sweep every non-exact function of a part (FUN_, USER, SDK-name, FUZZY: no [match] / [sdkmatch] tag in
its Ghidra comment) against every function symbol of every SDK archive (.a members) and linked ELF
(.nef/.axf/.elf) under the SDK tree, BL instructions masked.

A firmware function matches a symbol when the symbol body is at least as long as the Ghidra body and
their first <Ghidra size> bytes are equal (BL masked); trailing literal pools are not compared, so
identical shapes (wrappers, getters) give several candidates: tell them apart by callees / pools.

Output: <out>/arsweep_<part>.tsv
    addr \t ghidra_name \t size \t mode \t n_candidates \t candidates (name@source, first 6)

Usage: python tools/match/arsweep.py --part arm9gui [--min 8] [--out dir]
"""
import argparse
import collections
import glob
import hashlib
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools', 'sdk_match'))
import check                                   # noqa: E402
from elf_runtime import elf_syms, same, SDK    # noqa: E402
from copy_sources import ar_members            # noqa: E402

EXACT_TAGS = ('[match]', '[sdkmatch', 'SDK-EXACT', 'byte-identical')
KEYLEN = 8


def key(b, thumb):
    """First KEYLEN bytes with BL instructions zeroed (index key)."""
    b = bytearray(b[:KEYLEN])
    if thumb:
        i = 0
        while i + 3 < len(b):
            h0, h1 = struct.unpack_from('<HH', b, i)
            if (h0 >> 11) == 0x1E and (h1 >> 11) in (0x1F, 0x1D):
                b[i:i + 4] = b'\0\0\0\0'
                i += 4
            else:
                i += 2
    else:
        for i in range(0, len(b) - 3, 4):
            if (b[i + 3] & 0x0F) == 0x0B:
                b[i:i + 4] = b'\0\0\0\0'
    return bytes(b)


def sources(arm7):
    """(label, data) of every archive member / ELF of the right processor family."""
    want = 'ARM7' if arm7 else 'ARM9'
    other = 'ARM9' if arm7 else 'ARM7'
    for p in glob.glob(SDK + '/**/*', recursive=True):
        low = p.lower()
        if '__macosx' in low or not os.path.isfile(p):
            continue
        if not low.endswith(('.a', '.nef', '.axf', '.elf', '.o')):
            continue
        norm = p.replace('\\', '/')
        if other in norm and want not in norm:
            continue
        try:
            data = open(p, 'rb').read()
        except OSError:
            continue
        rel = os.path.relpath(p, SDK).replace('\\', '/')
        if low.endswith('.a'):
            members = []
            try:
                for m, body in ar_members(data):
                    members.append((m, body))
            except (ValueError, IndexError):
                pass                    # not a GNU/SysV archive (or truncated): keep what was read
            for m, body in members:
                yield rel + '(' + m + ')', (body, None)
        else:
            sb = os.path.splitext(p)[0] + '.sbin'
            yield rel, (data, open(sb, 'rb').read() if low.endswith('.nef') and os.path.exists(sb) else None)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True, choices=check.PARTS)
    ap.add_argument('--min', type=int, default=8, help='minimum Ghidra size (bytes)')
    ap.add_argument('--out', default=os.path.join(ROOT, 'tools', 'match', 'out'))
    a = ap.parse_args()
    fw = open(check.DUMP + check.PARTS[a.part][0], 'rb').read()
    base = check.PARTS[a.part][1]
    todo = []
    for line in open(os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{a.part}.tsv'), encoding='utf-8',
                     errors='replace'):
        c = line.rstrip('\n').split('\t')
        if len(c) < 6 or c[4] == 'thunk' or int(c[2]) < a.min:
            continue
        if any(t in c[5] for t in EXACT_TAGS):
            continue
        addr = int(c[0], 16)
        thumb = c[3] == 'thumb'
        body = fw[addr - base:addr - base + int(c[2])]
        todo.append((addr, c[1], int(c[2]), thumb, body))
    index = collections.defaultdict(list)
    for t in todo:
        index[(key(t[4], t[3]), t[3])].append(t)
    hits = collections.defaultdict(dict)
    seen = set()
    arm7 = a.part.startswith('arm7')
    for label, (data, sbin) in sources(arm7):
        try:
            syms = list(elf_syms(data, sbin))
        except Exception:
            continue
        for name, body in syms:
            if len(body) < a.min or name.startswith('.') or name.startswith('$'):
                continue
            h = hashlib.sha1(name.encode() + body).digest()
            if h in seen:
                continue
            seen.add(h)
            for thumb in (True, False):
                for t in index.get((key(body, thumb), thumb), ()):
                    addr, gname, size, th, fbody = t
                    if len(body) >= size and same(body[:size], fbody, th):
                        hits[addr].setdefault(name, label)
    os.makedirs(a.out, exist_ok=True)
    out = os.path.join(a.out, f'arsweep_{a.part}.tsv')
    with open(out, 'w', encoding='utf-8') as w:
        for addr, gname, size, th, _ in todo:
            if addr in hits:
                c = hits[addr]
                cand = ' '.join(f'{n}@{l}' for n, l in list(c.items())[:6])
                w.write(f'{addr:08x}\t{gname}\t{size}\t{"thumb" if th else "arm"}\t{len(c)}\t{cand}\n')
    print(f'{len(todo)} candidates, {len(hits)} with SDK hits -> {out}')


if __name__ == '__main__':
    main()
