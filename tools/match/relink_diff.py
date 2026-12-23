"""
Analyse a relink (build/relink/<program>): compare the address of every function in the linker map
(.xMAP) with its firmware address, and list the first places where the layout drifts; then, for the
functions at the right address, count those whose bytes are identical, differ only in literal-pool
words, or differ in code.

Usage: python tools/match/relink_diff.py --program arm7 [--limit 20]
"""
import argparse, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import check  # noqa: E402
import relink  # noqa: E402


def read_map(path):
    out = {}
    for l in open(path, errors='replace'):
        m = re.match(r'\s+([0-9A-F]{8}) ([0-9A-F]{8}) \.(text|wram)\s+(\S+)\t\((\S+)\)', l)
        if m and not m.group(4).startswith('$'):
            out.setdefault((m.group(4), m.group(5)), int(m.group(1), 16))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--program', required=True)
    ap.add_argument('--limit', type=int, default=20)
    a = ap.parse_args()
    out = os.path.join(ROOT, 'build', 'relink', a.program)
    linked = read_map(os.path.join(out, f'{a.program}.nef.xMAP'))
    by_name = {}
    for (n, o), addr in linked.items():
        by_name.setdefault(n, []).append((addr, o))
    images = {}
    for seg, run, part, lo, hi, kind in relink.SEGMENTS[a.program]:
        name = (relink.SEGMENTS[a.program][0][0] if kind != 'overlay' else seg).lower() + '.sbin'
        images[seg] = (open(os.path.join(out, name), 'rb').read(), lo if kind != 'overlay' else run,
                       open(check.DUMP + check.PARTS[part][0], 'rb').read(), check.PARTS[part][1], run - lo)
    for seg, run, part, lo, hi, kind in relink.SEGMENTS[a.program]:
        funcs = relink.load_functions(part)
        img, img_base, fw, fw_base, delta = images[seg]
        rows = sorted((addr, name) for addr, (name, veneer) in funcs.items() if lo <= addr < hi and not veneer)
        drift, same, pool, code = [], 0, 0, 0
        for k, (addr, name) in enumerate(rows):
            want_run = addr + delta                      # run address in the program
            got = [x for x, _ in by_name.get(name, [])]
            if want_run not in got:
                drift.append((addr, name, got))
                continue
            end = rows[k + 1][0] if k + 1 < len(rows) else hi
            a0 = addr - (img_base if kind != 'overlay' else run) + (0 if kind == 'overlay' else 0)
            gi = img[addr - lo: end - lo] if kind != 'overlay' else img[addr - run: end - run]
            fi = fw[addr - fw_base: end - fw_base]
            if gi == fi:
                same += 1
            else:
                diffs = [i for i in range(min(len(gi), len(fi))) if gi[i] != fi[i]]
                size = funcs[addr][0] and None
                code += 1 if diffs and diffs[0] < (end - addr) - 8 else 0
                pool += 1 if diffs and diffs[0] >= (end - addr) - 8 else 0
        print(f'== {seg}: {len(rows)} functions, at the right address {len(rows) - len(drift)}, '
              f'identical {same}, other differences {pool + code}')
        for addr, name, got in drift[:a.limit]:
            print(f'   0x{addr + delta:08X} {name:36s} linked at ' + (', '.join(f'0x{g:08X}' for g in got) or 'nowhere'))


if __name__ == '__main__':
    main()
