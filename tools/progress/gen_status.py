"""
Generate docs/progress.md (progress summary + complete function list per part) from:
  - tools/progress/ghidra_funcs_<part>.tsv : Ghidra export (tools/ghidra_scripts/ExportFuncs.java)
  - src/match/*/sdk/MANIFEST.tsv           : SDK sources already available (phase 1)
  - src/**/*.c                             : "Original: <name> @ 0xADDR" traceability comments

Status:
  SDK-exact : byte-identical to a NitroSDK library (plate "[sdkmatch") -> source in sdk/
  SDK-name  : SDK-style name (OS_/SND/MI_/PXI/RTC/SPI/PM/WM/MB/Wl_/...) without exact match -> check the source
  USER      : named (firmware-specific or manual identification)
  MATCH     : reconstructed in src/match/<part>/user and byte-exact after recompilation (plate "[match")
  PARTIAL   : reconstructed but not byte-exact yet (plate "[partial", see docs/method/partial_matches.md)
  FUZZY     : probable SDK function of an older version, named by instruction-skeleton similarity (plate "[fuzzy]")
  thunk     : veneer / stub still counted (target not byte-exact, outside the part, or not a linker pattern)
  VENEER    : linker veneer whose target is byte-exact -> left out of every count (the linker regenerates it)
  TODO      : still FUN_xxxxxxxx

Veneers: a thunk is left out of the counts only when (1) its bytes are one of the CodeWarrior linker
patterns below and decode to a target address, and (2) that target, followed through chained veneers,
is a function of the same part with status MATCH or SDK-exact:
  Thumb  bx pc ; nop ; <ARM veneer>               (Thumb -> ARM, the ARM part follows)
  ARM    ldr pc, [pc, #-4] ; .word target
  ARM    b target                                 (after a Thumb bx pc ; nop)
  ARM    ldr ip, [pc, #0] ; bx ip ; .word target  (ARM -> Thumb/ARM)
  Thumb  ldr rN, [pc, #0] ; bx rN ; .word target  (long Thumb call)

Usage: python tools/progress/gen_status.py   (from the repository root)
"""
import glob, os, re, collections, datetime, struct

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PARTS = [('arm9boot', 'Part 1 - ARM9 boot', 'arm9boot.bin @ 0x02320000'),
         ('arm7boot', 'Part 2 - ARM7 boot', 'arm7boot_rebased.bin @ 0x037FA800'),
         ('arm9gui', 'Part 3 - ARM9 GUI', 'arm9gui.bin @ 0x02358B20'),
         ('arm7gui', 'Part 4 - ARM7 WiFi/GUI', 'arm7gui.bin @ 0x02300200')]
DUMP = os.environ.get('DS_DUMP_DIR', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'dump', 'dumped')) + '/'
BINS = {'arm9boot': ('arm9boot.bin', 0x02320000), 'arm7boot': ('arm7boot_rebased.bin', 0x037FA800),
        'arm9gui': ('arm9gui.bin', 0x02358B20), 'arm7gui': ('arm7gui.bin', 0x02300200)}
# autoload sections (run address, size, image address): a veneer target given as a run address is
# looked up at its image address (crt0 copies these sections at start-up)
AUTOLOAD = {'arm7boot': [(0x037F8000, 0x424, 0x03805398), (0x0380F600, 0xF4, 0x038057BC),
                         (0x0380F6F8, 0x1DC, 0x038058B0)]}
# the ARM7 program is one link with two load segments: Part 2 (WRAM, 0x037FA800) and Part 4 (main memory,
# 0x02300200): a veneer of one part may target a function of the other (part, run base, Ghidra base)
CROSS = {'arm7boot': ('arm7gui', 0x02300200, 0x02300200),
         'arm7gui': ('arm7boot', 0x037FA800, 0x037FA800),
         # ARM9 boot + GUI are one link too: the GUI calls boot functions through literal pointers
         # (FUN_023236e0, VBlankIntr, MI_CpuFill8, PXI_Init, ... checked 2026-10-02)
         'arm9boot': ('arm9gui', 0x02358B20, 0x02358B20),
         'arm9gui': ('arm9boot', 0x02320000, 0x02320000)}
SDK_PREFIX = re.compile(r'^(OS_|OSi_|SND|SNDi_|MI_|MIi_|PXI|PXIi_|RTC|RTCi_|SPI|SPIi_|PM_|PMi_|WM_|WMi_|WMSP|MB_|MBi_|GX_|GXi_|G2_|G3_|FX_|FS_|CARD|CTRDG|EXI|NVRAM|TP_|MIC|DC_|IC_|CP_|SVC_|MATH|CRYPTO|DLInsert|DLExtract|_s32_|_u32_|_ll_|_ull_|_f|__|calc_|Wl|WlIntr|WlCmd|BBP_|RF_|FLASH_|InitBaseBand|CalcBbpCRC|WaitLoop)')


def load_original_refs():
    refs = {}
    for mf in glob.glob(os.path.join(ROOT, 'src', 'match', '*', 'sdk', 'MANIFEST.tsv')):
        for l in open(mf, encoding='utf-8'):
            if l.startswith('#') or not l.strip():
                continue
            c = l.rstrip('\n').split('\t')
            refs.setdefault(int(c[0], 16), set()).add(c[5] if c[5] != '-' else 'object:' + os.path.basename(c[2]))
    for f in glob.glob(os.path.join(ROOT, 'src', '**', '*.c'), recursive=True):
        if '_decomp' in f or '/legacy/' in f.replace(os.sep, '/'):        # archives are not sources
            continue
        rel = os.path.relpath(f, ROOT).replace('\\', '/')
        for m in re.finditer(r'Original:\s*([A-Za-z0-9_]+)\s*@\s*0x([0-9A-Fa-f]+)', open(f, encoding='utf-8', errors='replace').read()):
            refs.setdefault(int(m.group(2), 16), set()).add(rel)
    return refs


def classify(name, thunk, plate):
    if thunk or name.startswith('thunk_'):
        return 'thunk'
    if '[match' in plate:
        return 'MATCH'
    if '[partial' in plate:
        return 'PARTIAL'
    if '[fuzzy]' in plate:
        return 'FUZZY'
    if '[sdkmatch' in plate:
        return 'SDK-exact'
    if name.startswith('FUN_'):
        return 'TODO'
    if SDK_PREFIX.match(name):
        return 'SDK-name'
    return 'USER'


def veneer_target(fw, base, addr):
    """Decode a linker veneer at addr; return the target address (bit 0 cleared) or None."""
    o = addr - base
    if o < 0 or o + 12 > len(fw):
        return None
    h0, h1 = struct.unpack_from('<HH', fw, o)
    if h0 == 0x4778 and h1 == 0x46C0:                       # Thumb bx pc ; nop -> ARM veneer at +4
        return veneer_target(fw, base, addr + 4)
    w0, w1, w2 = struct.unpack_from('<III', fw, o)
    if w0 == 0xE51FF004:                                    # ldr pc, [pc, #-4] ; .word
        return w1 & ~1
    if (w0 >> 24) == 0xEA:                                  # ARM b target (after a Thumb bx pc ; nop)
        off = w0 & 0xFFFFFF
        if off & 0x800000:
            off -= 0x1000000
        return addr + 8 + off * 4
    if w0 == 0xE59FC000 and w1 == 0xE12FFF1C:               # ldr ip, [pc] ; bx ip ; .word
        return w2 & ~1
    if (h0 & 0xF8FF) == 0x4800 and (h1 & 0xFF87) == 0x4700 and ((h1 >> 3) & 7) == ((h0 >> 8) & 7):
        return struct.unpack_from('<I', fw, o + 4)[0] & ~1  # ldr rN, [pc, #0] ; bx rN ; .word
    return None


def exact_veneers(part, rows):
    """Addresses of the thunks that are linker veneers to a byte-exact function of the same part."""
    if part not in BINS or not os.path.exists(DUMP + BINS[part][0]):
        return set()
    fw = open(DUMP + BINS[part][0], 'rb').read()
    base = BINS[part][1]
    by_addr = {int(r[0], 16): r for r in rows}
    # address spaces searched for a target: this part, then the other load segment of the same link
    spaces = [(fw, base, by_addr)]
    if part in CROSS:
        opart, orun, oghidra = CROSS[part]
        of = os.path.join(os.path.dirname(os.path.abspath(__file__)), f'ghidra_funcs_{opart}.tsv')
        if os.path.exists(of) and os.path.exists(DUMP + BINS[opart][0]):
            other = {}
            for l in open(of, encoding='utf-8', errors='replace'):
                c = l.rstrip('\n').split('\t')
                if len(c) >= 6:
                    other[int(c[0], 16) - oghidra + orun] = c
            spaces.append((open(DUMP + BINS[opart][0], 'rb').read(), orun, other))
    autoload = AUTOLOAD.get(part, []) + AUTOLOAD.get(CROSS.get(part, ('',))[0], [])
    ok = set()
    for r in rows:
        a = int(r[0], 16)
        if not (r[4] == 'thunk' or r[1].startswith('thunk_')):
            continue
        tgt, seen = veneer_target(fw, base, a), {a}
        while tgt is not None and tgt not in seen:        # follow chained veneers, across load segments
            seen.add(tgt)
            for run, size, image in autoload:
                if run <= tgt < run + size:
                    tgt = image + (tgt - run)
                    break
            t = None
            for sfw, sbase, srows in spaces:
                if tgt in srows:
                    t = srows[tgt]
                    break
            if t is None:
                tgt = None
                break
            if t[4] == 'thunk' or t[1].startswith('thunk_'):
                tgt = veneer_target(sfw, sbase, tgt)
                continue
            if classify(t[1], False, t[5]) in ('MATCH', 'SDK-exact'):
                ok.add(a)
            break
    return ok


CAT = {'MATCH': 'matched', 'SDK-exact': 'matched', 'PARTIAL': 'partial',
       'USER': 'identified', 'SDK-name': 'identified', 'FUZZY': 'identified', 'thunk': 'identified', 'TODO': 'todo',
       'VENEER': None}
COLORS = {'matched': '#2ea043', 'partial': '#d29922', 'identified': '#388bfd', 'todo': '#6e7681'}


def text_bar(counts, width=40):
    """Text progress bar weighted by bytes: #=matched, +=partial, -=identified, .=todo."""
    total = sum(counts.values()) or 1
    cells = {k: int(round(width * counts[k] / total)) for k in ('matched', 'partial', 'identified')}
    cells['todo'] = max(0, width - sum(cells.values()))
    return '[' + '#' * cells['matched'] + '+' * cells['partial'] + '-' * cells['identified'] + '.' * cells['todo'] + ']'


def write_svg(path, rows):
    """rows: list of (label, counts_by_category_in_bytes)."""
    w, bar_x, bar_w, h = 720, 190, 480, 26
    out = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{20 + len(rows) * (h + 10) + 30}" '
           'font-family="Segoe UI, Helvetica, Arial, sans-serif" font-size="13">',
           f'<rect width="100%" height="100%" fill="#0d1117"/>']
    y = 12
    for label, c in rows:
        total = sum(c.values()) or 1
        out.append(f'<text x="8" y="{y + 17}" fill="#c9d1d9">{label}</text>')
        out.append(f'<rect x="{bar_x}" y="{y}" width="{bar_w}" height="{h}" rx="4" fill="#21262d"/>')
        x = bar_x
        for k in ('matched', 'partial', 'identified'):
            wk = bar_w * c[k] / total
            if wk > 0:
                out.append(f'<rect x="{x:.1f}" y="{y}" width="{wk:.1f}" height="{h}" fill="{COLORS[k]}"/>')
            x += wk
        pct = 100.0 * c['matched'] / total
        out.append(f'<text x="{bar_x + bar_w + 8}" y="{y + 17}" fill="#c9d1d9">{pct:.1f} %</text>')
        y += h + 10
    y += 8
    lx = 8
    for k, name in (('matched', 'byte-exact (MATCH + SDK-exact)'), ('partial', 'partial'), ('identified', 'identified, not recompiled'), ('todo', 'to do')):
        out.append(f'<rect x="{lx}" y="{y}" width="12" height="12" fill="{COLORS[k]}"/>')
        out.append(f'<text x="{lx + 16}" y="{y + 11}" fill="#8b949e">{name}</text>')
        lx += 190
    out.append('</svg>')
    open(path, 'w', encoding='utf-8').write('\n'.join(out))


def main():
    refs = load_original_refs()
    bars = []      # (label, bytes per category, functions per category)
    out = ['# Reversing / reconstruction progress (generated)', '',
           f'Generated on {datetime.date.today().isoformat()} by `tools/progress/gen_status.py` from the Ghidra exports '
           '`tools/progress/ghidra_funcs_*.tsv` (regenerate them with `tools/ghidra_scripts/ExportFuncs.java`), '
           'the `src/match/*/sdk/MANIFEST.tsv` files and the `Original: <name> @ 0xADDR` comments in `src/`.', '',
           'Status: **SDK-exact** = byte-identical to a NitroSDK library (source in `sdk/`, see '
           '`tools/sdk_match/matches.txt`); **SDK-name** = SDK-style name without exact match (check the source); '
           '**USER** = named function (firmware-specific or manual identification); **MATCH** = reconstructed in '
           '`src/match/<part>/user` and byte-exact after recompilation; **PARTIAL** = reconstructed but not byte-exact yet (`docs/method/partial_matches.md`); **FUZZY** = probable SDK function of an older version, named by skeleton similarity (`tools/match/fuzzy_id.py`); **thunk** = veneer still counted; **VENEER** = linker veneer to a byte-exact function, left out of every count (the linker regenerates it); **TODO** = still `FUN_`. '
           'Column `src` = source already available: `src/match/<part>/sdk/...` (copied SDK source, phase 1), '
           '`object:<lib>` (no source, link the library object), `src/match/<part>/user/...` (matching reconstruction) '
           'or `src/arm*/...` (clean-room reconstruction, phase 2).', '',
           '## Summary', '',
           '| Part | Ghidra program | Functions | SDK-exact | SDK-name | FUZZY | USER | MATCH | PARTIAL | thunk | VENEER (excluded) | TODO | in src/ | commented |',
           '|---|---|---|---|---|---|---|---|---|---|---|---|---|---|']
    tables = []
    for part, title, prog in PARTS:
        path = os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{part}.tsv')
        if not os.path.exists(path):
            continue
        rows = [l.rstrip('\n').split('\t') for l in open(path, encoding='utf-8', errors='replace') if l.strip()]
        c = collections.Counter(); insrc = 0; commented = 0
        bytes_by = collections.Counter(); funcs_by = collections.Counter()
        lines = [f'## {title} ({prog})', '', '| Address | Name | Size | Mode | Status | src | Comment (start) |', '|---|---|---|---|---|---|---|']
        veneers = exact_veneers(part, rows)
        for addr, name, size, mode, thunk, plate in rows:
            st = 'VENEER' if int(addr, 16) in veneers else classify(name, thunk == 'thunk', plate)
            c[st] += 1
            if CAT[st]:
                bytes_by[CAT[st]] += int(size); funcs_by[CAT[st]] += 1
            a = int(addr, 16)
            src = ', '.join(sorted(refs.get(a, [])))
            if src:
                insrc += 1
            if plate:
                commented += 1
            short = plate[:90].replace('|', '/') + ('...' if len(plate) > 90 else '')
            lines.append(f'| {addr} | `{name}` | {size} | {mode} | {st} | {src} | {short} |')
        total = len(rows)
        out.append(f"| {title} | `{prog}` | {total} | {c['SDK-exact']} | {c['SDK-name']} | {c['FUZZY']} | {c['USER']} | {c['MATCH']} | {c['PARTIAL']} | {c['thunk']} | {c['VENEER']} | "
                   f"{c['TODO']} ({100 * c['TODO'] // max(total - c['VENEER'], 1)} %) | {insrc} | {commented} |")
        tables += lines + ['']
        bars.append((title, bytes_by, funcs_by))
    # ---- progress bars (bytes of code, every function known to Ghidra in the 4 parts) ----
    tot_b = collections.Counter(); tot_f = collections.Counter()
    for _, b, f in bars:
        tot_b.update(b); tot_f.update(f)
    bars_all = [('All parts', tot_b, tot_f)] + bars
    out += ['', '## Progress bar (weighted by code bytes)', '',
            'Every function of the four Ghidra programs counts, except the linker veneers whose target is byte-exact '
            '(status VENEER; the remaining thunks still count). `#` = byte-exact '
            '(MATCH or SDK-exact), `+` = partial, `-` = identified (named, not recompiled), `.` = to do.', '',
            '| Part | Bar | Byte-exact | Partial | Identified | To do | Functions (exact / total) |', '|---|---|---|---|---|---|---|']
    for label, b, f in bars_all:
        tb = sum(b.values()) or 1
        out.append(f"| {label} | `{text_bar(b)}` | **{100.0 * b['matched'] / tb:.1f} %** | {100.0 * b['partial'] / tb:.1f} % | "
                   f"{100.0 * b['identified'] / tb:.1f} % | {100.0 * b['todo'] / tb:.1f} % | {f['matched']} / {sum(f.values())} |")
    out += ['', f'Code bytes: {sum(tot_b.values())} total, {tot_b["matched"]} byte-exact. SVG version: `docs/progress.svg`.']
    write_svg(os.path.join(ROOT, 'docs', 'progress.svg'), [(l, b) for l, b, _ in bars_all])
    out += ['', '## Milestones', '',
            '- Toolchain identified and calibrated: see `docs/method/toolchain_identification.md` (mwccarm 1.2/base, flags in section 5).',
            '- SDK functions: do not decompile, take the source from `sdk/` (NitroSDK 3.0/3.2 `build/libraries`, Marionea WL, NitroCrypto).',
            '- Matching reconstruction (phase 1): `src/match/<part>/user`, checked with `tools/match/check.py`; objdiff in `tools/objdiff/`.',
            '', '## Complete function list', ''] + tables
    open(os.path.join(ROOT, 'docs', 'progress.md'), 'w', encoding='utf-8').write('\n'.join(out))
    print('\n'.join(out[out.index('## Summary'):out.index('## Summary') + 4 + len(PARTS)]))


if __name__ == '__main__':
    main()
