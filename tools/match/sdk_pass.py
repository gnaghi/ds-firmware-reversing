"""
Global SDK pass: compile every copied SDK unit once per processor (ARM7 units from
src/match/arm7boot/sdk + src/match/arm7gui/sdk, ARM9 units from arm9boot + arm9gui), then search
every compiled function BY BYTES (relocated words masked) in both firmware parts of that processor.
A function found exactly once is a byte-exact match even when Ghidra still calls it FUN_xxxxxxxx.

Output per part: <out_dir>/sdkpass_<part>.tsv in the ApplySdkAnnot format
    addr \\t canonical name \\t names \\t thumb(0/1) \\t comment
(only functions not yet marked "[match]" / "[sdkmatch" in the Ghidra export), plus a summary.

Usage: python tools/match/sdk_pass.py --out <dir> [--min-bytes 12]
"""
import argparse, glob, os, re, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check  # noqa: E402

ROOT = check.ROOT
PROC_PARTS = {'arm7': ['arm7boot', 'arm7gui'], 'arm9': ['arm9boot', 'arm9gui']}
ARM_UNITS = {'crt0'}


def units_for(proc):
    """Deduplicated SDK units for a processor: hand-adapted ('nioufw:') copies win."""
    chosen = {}
    for part in PROC_PARTS[proc]:
        for f in glob.glob(os.path.join(ROOT, 'src', 'match', part, 'sdk', '*', '*.c')):
            key = os.path.relpath(f, os.path.join(ROOT, 'src', 'match', part, 'sdk')).replace(os.sep, '/')
            adapted = 'nioufw:' in open(f, encoding='utf-8', errors='replace').read(400)
            if key not in chosen or (adapted and not chosen[key][1]):
                chosen[key] = (f, adapted, part)
    return chosen


def to_regex(b, m):
    return re.compile(b''.join(re.escape(b[i:i + 1]) if m[i] == 0xff else b'.' for i in range(len(b))), re.DOTALL)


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
    ap.add_argument('--min-bytes', type=int, default=12)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    fw = {p: open(check.DUMP + check.PARTS[p][0], 'rb').read() for p in check.PARTS}
    gh = {p: ghidra_rows(p) for p in check.PARTS}
    starts = {p: sorted(gh[p]) for p in check.PARTS}
    results = {p: {} for p in check.PARTS}      # addr -> (name, unit, thumb)
    stats = collections.Counter()
    errors = []
    collisions = []
    for proc, parts in PROC_PARTS.items():
        units = units_for(proc)
        compiled = []
        for key, (src, adapted, part) in sorted(units.items()):
            thumb = os.path.basename(src)[:-2] not in ARM_UNITS
            obj = src[:-2] + '.o'
            ok, log = check.compile_unit(part, src, obj, thumb=thumb)
            if not ok:
                errors.append(f'{proc} {key}: ' + next((l for l in log.splitlines() if 'Error' in l or 'cannot' in l), log[-120:]))
                continue
            funcs = check.elf_funcs(open(obj, 'rb').read())
            os.remove(obj)
            for name, (b, m) in funcs.items():
                compiled.append((name, key, thumb, b, m))
        # Reverse uniqueness: two compiled functions that differ only in relocated words (a task
        # pointer, a lock id...) have the same masked pattern; a firmware hit of that pattern cannot
        # be attributed to either of them -> skipped as 'collision' (listed in <out>/collisions.txt).
        groups = collections.defaultdict(set)
        for name, key, thumb, b, m in compiled:
            groups[bytes(x if mm == 0xff else 0 for x, mm in zip(b, m)) + bytes(m)].add(name)
        for name, key, thumb, b, m in compiled:
            if sum(1 for x in m if x == 0xff) < a.min_bytes:
                stats['skipped_short'] += 1
                continue
            twins = groups[bytes(x if mm == 0xff else 0 for x, mm in zip(b, m)) + bytes(m)] - {name}
            if twins:
                stats['collision'] += 1
                collisions.append(f'{proc} {key} {name} == ' + ', '.join(sorted(twins)))
                continue
            if True:
                rx = to_regex(b, m)
                for p in parts:
                    hits = [mm.start() for mm in rx.finditer(fw[p])]
                    if len(hits) != 1:
                        stats['ambiguous' if len(hits) > 1 else 'absent'] += 1
                        continue
                    addr = check.PARTS[p][1] + hits[0]
                    if addr in results[p]:
                        continue
                    results[p][addr] = (name, key, thumb)
                    stats['found_' + p] += 1
    with open(os.path.join(a.out, 'collisions.txt'), 'w', encoding='utf-8') as fo:
        fo.write('\n'.join(sorted(set(collisions))) + '\n')
    # write per-part TSVs (only new marks)
    summary, elsewhere = [], []
    names_at = {p: {row[1]: addr for addr, row in gh[p].items()} for p in check.PARTS}
    for p in check.PARTS:
        rows = []
        for addr, (name, key, thumb) in sorted(results[p].items()):
            row = gh[p].get(addr)
            cur = row[1] if row else ''
            plate = row[5] if row else ''
            if '[match]' in plate or '[sdkmatch' in plate:
                stats['already_' + p] += 1
                continue
            # the canonical name already lives at another address of this part: the hit is a twin
            # (same bytes, another struct offset or version) -> listed in name_elsewhere.txt, not marked
            other = names_at[p].get(name)
            if other is not None and other != addr:
                stats['name_elsewhere_' + p] += 1
                elsewhere.append(f"{p} {addr:08x} {name}: name already at {other:08x} ({cur or 'no function'}) ({key})")
                continue
            status = 'entry' if row else 'no-function'
            if not row:
                # inside an existing function? (Ghidra merged it) -> ApplySdkAnnot will label it
                stats['create_' + p] += 1
            note = (f"MATCH: recompiled byte-exact from src/match/<part>/sdk/{key} with mwccarm 1.2/base "
                    f"(sdk_pass 2026-09-20){' [previous Ghidra name: ' + cur + ']' if cur and cur != name else ''} [match]")
            rows.append(f"{addr:08x}\t{name}\t{name}\t{1 if thumb else 0}\t{note}")
            summary.append(f"{p} {addr:08x} {cur or '-':30s} -> {name} ({key})")
        open(os.path.join(a.out, f'sdkpass_{p}.tsv'), 'w', encoding='utf-8').write('\n'.join(rows))
        print(f'{p}: {len(rows)} new byte-exact functions to mark ({stats["found_" + p]} found, {stats["already_" + p]} already marked)')
    open(os.path.join(a.out, 'sdkpass_summary.txt'), 'w', encoding='utf-8').write('\n'.join(summary))
    with open(os.path.join(a.out, 'name_elsewhere.txt'), 'w', encoding='utf-8') as fo:
        fo.write('\n'.join(elsewhere) + '\n')
    print('stats:', dict(stats))
    if errors:
        print(f'{len(errors)} units failed to compile:')
        for e in errors:
            print('   ' + e[:160])


if __name__ == '__main__':
    main()
