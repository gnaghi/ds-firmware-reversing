"""
Locate the compiled functions of a unit that check.py cannot place (their name is not the Ghidra name):
each function body (relocations masked) is searched in the whole part; a unique hit gives the address and
the current Ghidra name. Static functions and hand-named functions are found this way.

Usage: python tools/match/locate.py --part arm7boot <unit.c> [<unit.c> ...] [--tsv out.tsv]
       python tools/match/locate.py --part arm7boot <unit.c> --diff NAME@ADDR [--size N]
  --diff compares one compiled function with the firmware at ADDR (thumb) and prints a unified diff
  --tsv  also write ApplyMatch rows (addr, name, name, thumb, "[match]" comment) for unique exact hits
         whose Ghidra name differs or that are not yet marked.
"""
import argparse, datetime, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import check, harness

ROOT = os.path.dirname(os.path.dirname(HERE))


def ghidra_rows(part):
    rows = {}
    for l in open(os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{part}.tsv'), encoding='utf-8', errors='replace'):
        c = l.rstrip('\n').split('\t')
        if len(c) >= 6:
            rows[int(c[0], 16)] = c
    return rows


def elf_calls(obj):
    """{function: [(offset, callee name)]} from the BL-type relocations of an object."""
    import struct
    sh_off, = struct.unpack_from('<I', obj, 0x20)
    ent, num, _ = struct.unpack_from('<HHH', obj, 0x2e)
    sh = [struct.unpack_from('<IIIIIIIIII', obj, sh_off + i * ent) for i in range(num)]
    symtab = next(s for s in sh if s[1] == 2)
    strtab = sh[symtab[6]]
    def nm(o):
        e = obj.find(b'\0', strtab[4] + o)
        return obj[strtab[4] + o:e].decode('latin1')
    syms = []
    for j in range(symtab[5] // 16):
        st_name, val, size, info, _, shn = struct.unpack_from('<IIIBBH', obj, symtab[4] + j * 16)
        syms.append((shn, val & ~1, size, info & 0xf, nm(st_name)))
    out = {}
    for s in sh:
        if s[1] not in (9, 4):
            continue
        step = 8 if s[1] == 9 else 12
        target = s[7]
        funcs = sorted([x for x in syms if x[0] == target and x[3] in (0, 2) and x[4] and x[4][0] not in '$.'],
                       key=lambda x: x[1])
        for k in range(s[5] // step):
            r_off, r_info = struct.unpack_from('<II', obj, s[4] + k * step)
            rtype, rsym = r_info & 0xff, r_info >> 8
            if rtype not in (10, 28, 29, 1):         # THM_CALL, ARM_CALL, ARM_JUMP24, PC24
                continue
            callee = syms[rsym][4]
            owner = None
            for f in funcs:
                if f[1] <= r_off and (f[2] == 0 or r_off < f[1] + f[2]):
                    owner = f
            if owner:
                out.setdefault(owner[4], []).append((r_off - owner[1], callee))
    return out


def fw_call_target(fw, base, addr, thumb=True):
    import struct
    o = addr - base
    if thumb:
        h1, h2 = struct.unpack_from('<HH', fw, o)
        if (h1 >> 11) != 0x1E or (h2 >> 11) not in (0x1F, 0x1D):
            return None
        off = ((h1 & 0x7FF) << 12) | ((h2 & 0x7FF) << 1)
        if off & 0x400000:
            off -= 0x800000
        t = addr + 4 + off
        return t & ~3 if (h2 >> 11) == 0x1D else t
    w, = struct.unpack_from('<I', fw, o)
    off = w & 0xFFFFFF
    if off & 0x800000:
        off -= 0x1000000
    return addr + 8 + off * 4


def callee_check(calls, fw, base, addr, gh_names):
    """(verified, contradicted) callee counts of a candidate placed at addr."""
    ok = bad = 0
    norm = lambda s: s.lstrip('_')
    for off, callee in calls:
        t = fw_call_target(fw, base, addr + off)
        name = gh_names.get(t) if t is not None else None
        if not name or name.startswith(('FUN_', 'thunk_FUN_')):
            continue
        if norm(name) == norm(callee):
            ok += 1
        else:
            bad += 1
    return ok, bad


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('units', nargs='+')
    ap.add_argument('--tsv')
    ap.add_argument('--diff')
    ap.add_argument('--arm', action='store_true')
    ap.add_argument('--callees', action='store_true',
                    help='resolve several hits (and reject a single one) by the names of the called functions')
    a = ap.parse_args()
    fw = open(check.DUMP + check.PARTS[a.part][0], 'rb').read()
    base = check.PARTS[a.part][1]
    known = check.firmware_addrs(a.part)
    gh = ghidra_rows(a.part)
    gh_names = {ad: r[1] for ad, r in gh.items()}
    today = datetime.date.today().isoformat()
    out = []
    if a.diff:
        import difflib
        name, addr = a.diff.split('@'); addr = int(addr, 16)
        src = a.units[0]
        obj = os.path.join(harness.S, os.path.basename(src)[:-2] + '_loc.o')
        ok, log = check.compile_unit(a.part, src, obj, extra=[])
        if not ok:
            print(log[-1500:]); return
        b, m = harness.elf_funcs(open(obj, 'rb').read())[name]
        left = check.disasm_obj(obj, name)
        right = check.disasm_fw(a.part, addr, len(b), not a.arm)
        for l in difflib.unified_diff(right, left, 'firmware', 'compiled', lineterm='', n=1):
            print('  ' + l)
        tgt = fw[addr - base: addr - base + len(b)]
        same = all(mm != 0xff or tgt[k] == b[k] for k, mm in enumerate(m))
        print(f'{name}: {len(b)} B, {"EXACT" if same else "DIFF"}')
        return
    for src in a.units:
        obj = os.path.join(harness.S, os.path.basename(src)[:-2] + '_loc.o')
        ok, log = check.compile_unit(a.part, src, obj, extra=[])
        if not ok:
            print(log[-1500:]); continue
        calls = elf_calls(open(obj, 'rb').read()) if a.callees else {}
        rel = os.path.relpath(os.path.abspath(src), os.path.join(ROOT, 'src', 'match', a.part)).replace(os.sep, '/')
        for name, (b, m) in harness.elf_funcs(open(obj, 'rb').read()).items():
            if name in known:
                continue
            rx = re.compile(b''.join(re.escape(b[i:i + 1]) if m[i] == 0xff else b'.' for i in range(len(b))), re.DOTALL)
            hits = [x.start() for x in rx.finditer(fw) if x.start() % 2 == 0]
            note = ''
            if a.callees and hits and calls.get(name):
                checked = [(h, callee_check(calls[name], fw, base, base + h, gh_names)) for h in hits]
                good = [h for h, (ok, bad) in checked if ok > 0 and bad == 0]
                if len(good) == 1:
                    hits, note = good, ' (callee-verified)'
                elif len(hits) == 1 and any(bad for _, (ok, bad) in checked):
                    print(f'{name:32s} {len(b):4d} B  1 hit rejected by callee names')
                    continue
            if len(hits) != 1:
                print(f'{name:32s} {len(b):4d} B  {len(hits)} hits')
                continue
            addr = base + hits[0]
            row = gh.get(addr)
            cur = row[1] if row else '(no function)'
            marked = bool(row) and '[match]' in row[5]
            print(f'{name:32s} {len(b):4d} B  @{addr:08x}  ghidra: {cur}{"  [match]" if marked else ""}{note}')
            if not marked or cur != name:
                prev = f' [previous Ghidra name: {cur}]' if row and cur != name else ''
                out.append(f'{addr:08x}\t{name}\t{name}\t1\tMATCH: recompiled byte-exact from src/match/<part>/{rel} '
                           f'with mwccarm 1.2/base ({today}){note}{prev} [match]')
    if a.tsv:
        open(a.tsv, 'w', encoding='utf-8').write('\n'.join(out) + ('\n' if out else ''))
        print(f'{len(out)} rows -> {a.tsv}')


if __name__ == '__main__':
    main()
