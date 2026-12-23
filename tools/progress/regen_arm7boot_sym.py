#!/usr/bin/env python3
"""Regenerate src/arm7/boot/arm7boot.sym.txt from the current Ghidra export.

The function names come from tools/progress/ghidra_funcs_arm7boot.tsv
(columns: address, name, size, mode, kind, comment); thunks/veneers are
skipped. The CLASS (SDK/USER) and COMPONENT columns of the existing sym.txt
are kept for every address already listed. A new address gets its CLASS/COMPONENT from
the library prefix of its name (PREFIX_RULES), else CLASS SDK when its
Ghidra comment says so ("SDK ..." / "[sdkmatch") and USER otherwise, and
the COMPONENT of the closest preceding address.
Addresses listed in sym.txt but absent from the export are kept as they are
(reported). The header comment block is kept; a "# Regenerated" line records
the run.

Usage:  python tools/progress/regen_arm7boot_sym.py [--dry-run]
"""
import datetime
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TSV = os.path.join(ROOT, 'tools', 'progress', 'ghidra_funcs_arm7boot.tsv')
SYM = os.path.join(ROOT, 'src', 'arm7', 'boot', 'arm7boot.sym.txt')


def read_export(path):
    """Returns {address: (name, comment)} for the non-thunk functions."""
    functions = {}
    with open(path, encoding='utf-8') as tsv:
        for line in tsv:
            fields = line.rstrip('\n').split('\t')
            if len(fields) < 2 or not fields[0].strip():
                continue
            kind = fields[4] if len(fields) > 4 else ''
            if kind == 'thunk':
                continue
            address = int(fields[0], 16)
            comment = fields[5] if len(fields) > 5 else ''
            functions[address] = (fields[1], comment)
    return functions


def read_sym(path):
    """Returns (header lines, {address: [class, component, name]})."""
    header, entries = [], {}
    with open(path, encoding='utf-8') as sym:
        for line in sym:
            stripped = line.strip()
            if stripped.startswith('#') or not stripped:
                if not entries:
                    header.append(line.rstrip('\n'))
                continue
            parts = stripped.split(None, 3)
            if len(parts) != 4:
                raise SystemExit('unexpected sym.txt line: %r' % line)
            entries[int(parts[0], 16)] = [parts[1], parts[2], parts[3]]
    while header and not header[-1].strip():
        header.pop()
    return header, entries


# Library name prefixes -> (CLASS, COMPONENT or None = closest neighbour's).
PREFIX_RULES = [
    ('boot_', 'USER', 'boot'), ('NitroSp', 'USER', 'boot'),
    ('OS_', 'SDK', None), ('OSi_', 'SDK', None),
    ('MI_', 'SDK', 'mi'), ('MIi_', 'SDK', 'mi'),
    ('SVC_', 'SDK', 'svc'), ('PAD', 'SDK', 'pad'),
    ('PM_', 'SDK', 'pm'), ('PMi_', 'SDK', 'pm'),
    ('Spi', 'SDK', 'spi'), ('SPI', 'SDK', 'spi'),
    ('Snd', 'SDK', 'snd'), ('SND', 'SDK', 'snd'),
    ('WMSP_', 'SDK', 'wireless'), ('Wl', 'USER', 'wireless'),
    ('Takeout', 'USER', 'wireless'), ('_start', 'SDK', 'boot'),
]


def classify_new(name, comment):
    """Returns (CLASS, COMPONENT or None) for an address not yet listed."""
    for prefix, cls, component in PREFIX_RULES:
        if name.startswith(prefix):
            return cls, component
    lowered = comment.lower()
    if comment.startswith('SDK ') or '[sdkmatch' in lowered:
        return 'SDK', None
    return 'USER', None


def main():
    dry_run = '--dry-run' in sys.argv[1:]
    functions = read_export(TSV)
    header, entries = read_sym(SYM)

    renamed, added, missing = [], [], []
    merged = {}
    for address in sorted(set(functions) | set(entries)):
        if address in functions:
            name = functions[address][0]
            if address in entries:
                cls, component, old_name = entries[address]
                if old_name != name:
                    renamed.append((address, old_name, name))
            else:
                cls, component = classify_new(name, functions[address][1])
                if component is None:
                    previous = [a for a in merged if a < address]
                    component = merged[max(previous)][1] if previous else 'boot'
                added.append((address, name, cls, component))
            merged[address] = [cls, component, name]
        else:
            merged[address] = entries[address]
            missing.append((address, entries[address][2]))

    stamp = '# Regenerated %s from tools/progress/ghidra_funcs_arm7boot.tsv ' \
            '(tools/progress/regen_arm7boot_sym.py): names = Ghidra.' \
            % datetime.date.today().isoformat()
    header = [line for line in header if not line.startswith('# Regenerated')]
    insert_at = next((i for i, line in enumerate(header) if line.startswith('# Format:')),
                     len(header))
    header.insert(insert_at, stamp)

    lines = header + ['']
    for address in sorted(merged):
        cls, component, name = merged[address]
        lines.append('0x%08x  %-4s  %-14s%s' % (address, cls, component, name))

    print('%d entries: %d renamed, %d added, %d kept without Ghidra entry'
          % (len(merged), len(renamed), len(added), len(missing)))
    for address, old, new in renamed:
        print('  rename 0x%08x  %s -> %s' % (address, old, new))
    for address, name, cls, component in added:
        print('  add    0x%08x  %-4s %-10s %s' % (address, cls, component, name))
    for address, name in missing:
        print('  keep   0x%08x  %s (not in the export)' % (address, name))

    if not dry_run:
        with open(SYM, 'w', encoding='utf-8', newline='\n') as sym:
            sym.write('\n'.join(lines) + '\n')


if __name__ == '__main__':
    main()
