"""
Write Ghidra marking rows (addr, name, plate) for the byte-exact functions of units that are not yet
marked [match] in the Ghidra export, for the MarkRows Ghidra script (run through MCP run_script_inline).

Usage: python tools/match/mark_rows.py --part arm9boot --out rows.tsv unit.c [unit.c ...]
       [--note "extra words for the plate"]
"""
import argparse
import datetime
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('--out', required=True)
    ap.add_argument('--note', default='')
    ap.add_argument('units', nargs='+')
    a = ap.parse_args()
    marked = set()
    for l in open(os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{a.part}.tsv'), encoding='utf-8', errors='replace'):
        c = l.rstrip('\n').split('\t')
        if len(c) >= 6 and '[match]' in c[5]:
            marked.add(c[1])
    today = datetime.date.today().isoformat()
    rows = []
    for u in a.units:
        r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'match', 'check.py'), '--part', a.part, u],
                           capture_output=True, text=True).stdout
        head = open(u, encoding='utf-8', errors='replace').read(2000)
        fl = ' '.join(re.findall(r'nioufw-flags:\s*([^*\n]+)', head)).strip()
        cc = (re.findall(r'nioufw-cc:\s*([^*\s]+)', head) or ['1.2/base'])[0]
        rel = os.path.relpath(os.path.abspath(u), ROOT).replace(os.sep, '/')
        for m in re.finditer(r'^OK +(\S+) +@([0-9a-f]{8})', r, re.M):
            name, addr = m.group(1), m.group(2)
            if name in marked:
                continue
            plate = f'MATCH: recompiled byte-exact from {rel} with mwccarm {cc}' + (f' {fl}' if fl else '') + f' ({today})'
            if a.note:
                plate += ' ' + a.note
            rows.append(f'{addr}\t-\t{plate} [match]')
    open(a.out, 'w', encoding='utf-8').write('\n'.join(rows) + '\n')
    print(f'{len(rows)} rows -> {a.out}')


if __name__ == '__main__':
    main()
