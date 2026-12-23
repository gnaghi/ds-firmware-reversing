"""
Readability pass: rename functions consistently in the sources, the Ghidra export TSVs and the
docs, and write the rows for tools/ghidra_scripts/RenameDoc.java (Ghidra side).

Input TSV (one row per function, '#' comments allowed):
  part \t addr \t old name \t new name \t description (one sentence, English)

ARM9 boot + GUI are one link (as are ARM7 boot + GUI): a rename is applied to the sources of both
parts of the processor (src/match/<part>/**), to tools/progress/ghidra_funcs_<part>.tsv (so check.py
maps the new name at once), docs/method/partial_matches.md and tools/match/emucheck_suite.txt.
The Ghidra rows go to tools/match/objsnap/rename_<part>.tsv; run RenameDoc.java on the program of
the part with that file, then re-export with MarkExport.java ("-" rows) to refresh the TSV.

Usage:
  python tools/match/rename_funcs.py renames.tsv [--dry-run]
"""
import argparse, collections, glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
LINK = {'arm9boot': ['arm9boot', 'arm9gui'], 'arm9gui': ['arm9boot', 'arm9gui'],
        'arm7boot': ['arm7boot', 'arm7gui'], 'arm7gui': ['arm7boot', 'arm7gui']}
TEXT_EXT = ('.c', '.h', '.s', '.inc', '.txt', '.md', '.tsv', '.py')


def tsv_names(part):
    rows = []
    for l in open(os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{part}.tsv'), encoding='utf-8', errors='replace'):
        c = l.rstrip('\n').split('\t')
        if len(c) >= 2:
            rows.append((int(c[0], 16), c[1]))
    return rows


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('renames')
    ap.add_argument('--dry-run', action='store_true')
    a = ap.parse_args()
    rows = []
    for l in open(a.renames, encoding='utf-8'):
        if not l.strip() or l.startswith('#'):
            continue
        c = l.rstrip('\n').split('\t')
        if len(c) < 4:
            sys.exit(f'bad row: {l!r}')
        rows.append((c[0], int(c[1], 16), c[2], c[3], c[4] if len(c) > 4 else ''))

    # sanity: old name at that address, new name unused in the link
    err = 0
    names = {p: tsv_names(p) for p in {r[0] for r in rows} | {q for r in rows for q in LINK[r[0]]}}
    for part, addr, old, new, _ in rows:
        here = dict(names[part])
        if here.get(addr) not in (old, new):
            print(f'{part} {addr:08x}: TSV has {here.get(addr)}, not {old}'); err += 1
        for q in LINK[part]:
            for ad, nm in names[q]:
                if nm == new and not (q == part and ad == addr):
                    print(f'{new}: already used in {q} at {ad:08x}'); err += 1
                if nm == old and not (q == part and ad == addr) and old.startswith(('FUN_', 'thunk_')) is False:
                    print(f'warning: {old} also names {q} {ad:08x} (text replace is global)')
    news = collections.Counter(r[3] for r in rows)
    for n, k in news.items():
        if k > 1:
            print(f'{n}: requested {k} times'); err += 1
    if err:
        sys.exit(1)

    # text replacement
    by_link = collections.defaultdict(dict)
    for part, addr, old, new, _ in rows:
        if old != new:
            by_link[tuple(LINK[part])][old] = new
    changed = []
    for link, mp in by_link.items():
        files = []
        for q in link:
            for f in glob.glob(os.path.join(ROOT, 'src', 'match', q, '**', '*'), recursive=True):
                if os.path.isfile(f) and f.endswith(TEXT_EXT):
                    files.append(f)
        files += [os.path.join(ROOT, 'docs', 'method', 'partial_matches.md'), os.path.join(HERE, 'emucheck_suite.txt')]
        rx = re.compile(r'\b(' + '|'.join(map(re.escape, sorted(mp, key=len, reverse=True))) + r')\b')
        for f in files:
            if not os.path.exists(f):
                continue
            txt = open(f, encoding='utf-8', errors='surrogateescape', newline='').read()
            new_txt = rx.sub(lambda m: mp[m.group(1)], txt)
            if new_txt != txt:
                changed.append(os.path.relpath(f, ROOT))
                if not a.dry_run:
                    open(f, 'w', encoding='utf-8', errors='surrogateescape', newline='').write(new_txt)

    # export TSVs (name column only, by address) + Ghidra rows
    for part in sorted({r[0] for r in rows}):
        prow = [r for r in rows if r[0] == part]
        tsvf = os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{part}.tsv')
        lines = open(tsvf, encoding='utf-8', errors='surrogateescape', newline='').read().split('\n')
        byaddr = {r[1]: r[3] for r in prow}
        for i, l in enumerate(lines):
            c = l.split('\t')
            if len(c) >= 2 and int(c[0], 16) in byaddr:
                c[1] = byaddr[int(c[0], 16)]
                lines[i] = '\t'.join(c)
        os.makedirs(os.path.join(HERE, 'objsnap'), exist_ok=True)
        gfile = os.path.join(HERE, 'objsnap', f'rename_{part}.tsv')
        if not a.dry_run:
            open(tsvf, 'w', encoding='utf-8', errors='surrogateescape', newline='').write('\n'.join(lines))
            with open(gfile, 'w', encoding='utf-8', newline='\n') as w:
                for _, addr, old, new, desc in prow:
                    w.write(f'{addr:08x}\t{old}\t{new}\t{desc}\n')
        print(f'{part}: {len(prow)} rows -> {os.path.relpath(gfile, ROOT)}')
    print('files changed:', len(changed))
    for f in changed:
        print('  ' + f)


if __name__ == '__main__':
    main()
