"""
From sdkmatch_details.json (tools/sdk_match/sdkmatch.py), list the firmware functions identified
byte-for-byte by the prebuilt SDK libraries (Rom builds, >= 24 bytes) and write, per part, the TSV
consumed by tools/ghidra_scripts/ApplySdkAnnot.java for the functions not yet marked in Ghidra:
    addr \t canonical name \t possible names (a|b) \t thumb(0/1) \t comment ("[sdkmatch <date>]")
Skipped (listed in <out>/sdkmatch_skipped.txt): addresses hit by several different names (twins that
differ only in relocated words), and names that Ghidra already holds at another address.
Usage: python tools/sdk_match/gen_matches.py --out <dir> [--min-bytes 24]
"""
import argparse, collections, datetime, json, os, re
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
PARTS = ('arm9boot', 'arm7boot', 'arm9gui', 'arm7gui')


def ghidra_rows(part):
    rows = {}
    p = os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{part}.tsv')
    for l in open(p, encoding='utf-8', errors='replace'):
        c = l.rstrip('\n').split('\t')
        if len(c) >= 6:
            rows[int(c[0], 16)] = c
    return rows


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', required=True)
    ap.add_argument('--min-bytes', type=int, default=24)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    d = json.load(open(os.path.join(HERE, 'sdkmatch_details.json'), encoding='utf-8'))
    hits = collections.defaultdict(lambda: collections.defaultdict(set))  # part -> addr -> {(name, lib)}
    for lib, rows in d.items():
        if '/Rom/' not in lib and not lib.endswith('crt0.o'):
            continue
        for part, addr, name, size in rows:
            if size >= a.min_bytes:
                hits[part][addr].add((name, lib, size))
    today = datetime.date.today().isoformat()
    skipped, summary = [], []
    for part in PARTS:
        gh = ghidra_rows(part)
        names_at = {row[1]: addr for addr, row in gh.items()}
        out = []
        for addr, s in sorted(hits[part].items()):
            names = sorted({n for n, lib, sz in s})
            libs = sorted({lib.split('/lib/')[0] + '/' + os.path.basename(lib) for n, lib, sz in s})
            size = max(sz for n, lib, sz in s)
            row = gh.get(addr)
            plate = row[5] if row else ''
            if '[sdkmatch' in plate or '[match]' in plate:
                continue
            if len(names) > 1:
                skipped.append(f'{part} {addr:08x} several names: {"|".join(names)} ({libs[0]})')
                continue
            name = names[0]
            other = names_at.get(name)
            if other is not None and other != addr:
                skipped.append(f'{part} {addr:08x} {name}: name already at {other:08x} ({libs[0]})')
                continue
            thumb = 1 if any('.thumb' in lib for n, lib, sz in s) else 0
            cur = row[1] if row else ''
            note = (f"SDK {name} — byte-identical (relocations masked), {size} B, to {', '.join(libs[:3])}"
                    f"{' [previous Ghidra name: ' + cur + ']' if cur and cur != name else ''} [sdkmatch {today}]")
            out.append(f'{addr:08x}\t{name}\t{name}\t{thumb}\t{note}')
        open(os.path.join(a.out, f'sdkmatch_{part}.tsv'), 'w', encoding='utf-8').write('\n'.join(out) + ('\n' if out else ''))
        summary.append(f'{part}: {len(out)} new SDK-exact functions to mark ({len(hits[part])} identified in total)')
    open(os.path.join(a.out, 'sdkmatch_skipped.txt'), 'w', encoding='utf-8').write('\n'.join(skipped) + '\n')
    print('\n'.join(summary))
    print(f'skipped: {len(skipped)} (see sdkmatch_skipped.txt)')


if __name__ == '__main__':
    main()
