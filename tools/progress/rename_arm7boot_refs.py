"""
Replace `FUN_<address>` / `thunk_FUN_<address>` / `thunk_EXT_FUN_<address>` references to ARM7 functions (real Part 2 / Part 4
addresses, also the shared-WRAM autoload section) in src/arm7/boot by their Ghidra names.
Usage: python tools/progress/rename_arm7boot_refs.py [--dry-run]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import rename_legacy as rl  # noqa: E402

tsv = {p: rl.load_tsv(p) for p in rl.BINS}
for p, rows in rl.MISSING_IN_GHIDRA.items():
    tsv[p].update(rows)
rx = re.compile(r'\b(thunk_)?(?:EXT_)?FUN_([0-9a-fA-F]{8})\b')
for f in sorted(glob.glob(os.path.join(rl.ROOT, 'src', 'arm7', 'boot', '**', '*.[ch]'), recursive=True)):
    t = open(f, encoding='utf-8', errors='surrogateescape', newline='').read()

    def sub(m):
        n = rl.arm7_target_name(tsv, int(m.group(2), 16))
        if not n:
            print(f'  LEFT {os.path.relpath(f, rl.ROOT)}: {m.group(0)}')
            return m.group(0)
        return (m.group(1) or '') + n
    new = rx.sub(sub, t)
    if new != t:
        print(os.path.relpath(f, rl.ROOT), sorted(set(rx.findall(t))))
        if '--dry-run' not in sys.argv:
            open(f, 'w', encoding='utf-8', errors='surrogateescape', newline='').write(new)
