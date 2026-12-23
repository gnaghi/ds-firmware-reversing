"""
Name the linker veneers that Ghidra left as `thunk_EXT_FUN_<address>` (a call from one ARM7 load
segment to the other: Part 2 in WRAM <-> Part 4 in main memory). The veneer is decoded from the binary
(tools/progress/rename_legacy.py: decode_veneer) and named `thunk_<target name>`.

Writes the new names into tools/progress/ghidra_funcs_<part>.tsv and appends the rows for
tools/ghidra_scripts/RenameDoc.java to tools/match/objsnap/rename_<part>.tsv.

Usage: python tools/progress/name_ext_veneers.py [--dry-run]
"""
import argparse, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import rename_legacy as rl  # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--dry-run', action='store_true')
    a = ap.parse_args()
    tsv = {p: rl.load_tsv(p) for p in rl.BINS}
    for p, rows in rl.MISSING_IN_GHIDRA.items():
        tsv[p].update(rows)
    for part in ('arm7boot', 'arm7gui'):
        path = os.path.join(HERE, f'ghidra_funcs_{part}.tsv')
        lines = open(path, encoding='utf-8', errors='replace').read().split('\n')
        ghidra_rows = []
        for k, l in enumerate(lines):
            c = l.split('\t')
            if len(c) < 2 or 'FUN_' not in c[1]:
                continue
            addr = int(c[0], 16)
            t = rl.decode_veneer(part, addr)
            name = rl.arm7_target_name(tsv, t) if t is not None else None
            if not name:
                print(f'{part} {c[0]} {c[1]}: target not resolved ({t if t is None else hex(t)})')
                continue
            new = 'thunk_' + name
            print(f'{part} {c[0]} {c[1]} -> {new}')
            ghidra_rows.append(f'{c[0]}\t{c[1]}\t{new}\tLinker veneer to {name} (0x{t & ~1:08X}, other ARM7 load segment).')
            c[1] = new
            lines[k] = '\t'.join(c)
        if not a.dry_run and ghidra_rows:
            open(path, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines))
            with open(os.path.join(rl.ROOT, 'tools', 'match', 'objsnap', f'rename_{part}.tsv'), 'a', encoding='utf-8') as fo:
                fo.write('\n'.join(ghidra_rows) + '\n')


if __name__ == '__main__':
    main()
