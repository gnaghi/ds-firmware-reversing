"""
Run check.py on every SDK unit of a part and list the functions that recompile byte-exact but are
not yet marked in Ghidra ("[match]" or "[sdkmatch" in the plate comment). Writes a TSV
(addr \\t MATCH note) usable with tools/ghidra_scripts/AppendPlate-like marking (marker "[match]").

Usage: python tools/match/collect_sdk_matches.py --part arm7boot --out <file.tsv>
"""
import argparse, glob, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('--out', required=True)
    ap.add_argument('--arm-units', default='crt0', help='comma list of unit basenames compiled as ARM')
    a = ap.parse_args()
    tsv = os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{a.part}.tsv')
    rows = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(tsv, encoding='utf-8', errors='replace')}
    out, seen, stats = [], set(), {'ok': 0, 'diff': 0}
    for f in sorted(glob.glob(os.path.join(ROOT, 'src', 'match', a.part, 'sdk', '*', '*.c'))):
        unit = os.path.relpath(f, ROOT).replace(os.sep, '/')
        cmd = [sys.executable, os.path.join(ROOT, 'tools', 'match', 'check.py'), '--part', a.part, f]
        if os.path.basename(f)[:-2] in a.arm_units.split(','):
            cmd.append('--arm')
        r = subprocess.run(cmd, capture_output=True, text=True)
        for l in r.stdout.splitlines():
            m = re.match(r'(OK |DIFF) (\S+)\s+@([0-9a-f]{8})', l)
            if not m:
                continue
            st, name, addr = m.groups()
            stats['ok' if st == 'OK ' else 'diff'] += 1
            if st != 'OK ' or addr in seen:
                continue
            seen.add(addr)
            plate = rows.get(addr, [''] * 6)[5]
            if '[match]' in plate or '[sdkmatch' in plate:
                continue
            out.append(f"{addr}\tMATCH: recompiled byte-exact from {unit} with mwccarm 1.2/base [match]")
            print(addr, rows.get(addr, ['', name])[1], unit)
    for o in glob.glob(os.path.join(ROOT, 'src', 'match', a.part, 'sdk', '*', '*.o')):
        os.remove(o)
    open(a.out, 'w', encoding='utf-8').write('\n'.join(out))
    print(f"{len(out)} new exact functions (total OK {stats['ok']}, DIFF {stats['diff']}) -> {a.out}")


if __name__ == '__main__':
    main()
