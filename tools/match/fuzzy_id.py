"""
Fuzzy identification of the remaining FUN_xxxxxxxx functions from the SDK library objects
(all SDK versions in sdk/). Version differences change immediates, offsets and addresses, rarely
the instruction skeleton: every function is reduced to a sequence of opcode tokens (Thumb: high
bits of each halfword, "bl" pairs merged; ARM: condition + opcode bits of each word) and compared
with difflib after a cheap 4-gram pre-filter.

Output per part: <out>/fuzzy_<part>.tsv with
    addr \t ghidra_name \t size \t best_name \t score \t size_ratio \t lib \t tier
tier = "rename" (score >= --rename and size ratio in [0.75, 1.33]) or "hint" (score >= --hint).

Usage: python tools/match/fuzzy_id.py --out <dir> [--rename 0.86] [--hint 0.70] [--parts arm9boot,arm7gui]
"""
import argparse, glob, os, sys, struct, collections, difflib
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'sdk_match', 'cw_sweep'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'sdk_match'))
from sweep import elf_funcs          # noqa: E402
from copy_sources import ar_members  # noqa: E402
import check                         # noqa: E402

SDK = os.environ.get('NIOUFW_SDKDIR', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'sdk'))
SKIP = ('__MACOSX', 'IrisSDK', 'TwlSDK', 'NitroDWC', 'demos', 'tests')


def tokens_thumb(b):
    out = []
    i = 0
    while i + 1 < len(b):
        hw = b[i] | (b[i + 1] << 8)
        if (hw >> 11) == 0x1E and i + 3 < len(b) and ((b[i + 2] | (b[i + 3] << 8)) >> 11) == 0x1F:
            out.append(0x1000)          # bl pair
            i += 4
            continue
        t = hw >> 10
        if t == 0x10:                   # data processing / hi-reg ops: keep more bits
            t = 0x100 | (hw >> 6)
        elif t in (0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07):   # shift / add-sub / mov-cmp imm
            t = 0x200 | (hw >> 11)
        out.append(t)
        i += 2
    return out


def tokens_arm(b):
    return [((b[i + 3] << 8 | b[i + 2]) >> 4) & 0xFFF for i in range(0, len(b) - 3, 4)]


def ngrams(t, n=4):
    return {tuple(t[i:i + n]) for i in range(len(t) - n + 1)}


def load_sdk():
    """{(thumb): [(name, tokens, ngrams, lib), ...]} deduplicated by (name, tokens)."""
    libs = [l for l in glob.glob(SDK + '/**/*.a', recursive=True) if not any(s in l for s in SKIP)]
    seen = set()
    db = {True: [], False: []}
    for lib in libs:
        rel = os.path.relpath(lib, SDK).replace(os.sep, '/')
        thumb = '.thumb' in lib
        data = open(lib, 'rb').read()
        if data[:8] != b'!<arch>\n':
            continue
        for mname, obj in ar_members(data):
            try:
                funcs = elf_funcs(obj)
            except Exception:
                continue
            for name, (b, m) in funcs.items():
                if len(b) < 16 or name.startswith(('$', '.')):
                    continue
                t = tuple(tokens_thumb(b) if thumb else tokens_arm(b))
                key = (name, t)
                if key in seen:
                    continue
                seen.add(key)
                db[thumb].append((name, t, ngrams(t), rel))
    return db


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', required=True)
    ap.add_argument('--rename', type=float, default=0.86)
    ap.add_argument('--hint', type=float, default=0.70)
    ap.add_argument('--parts', default='arm9boot,arm7boot,arm9gui,arm7gui')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    db = load_sdk()
    print(f'SDK functions: thumb {len(db[True])}, arm {len(db[False])}')
    # index n-grams -> candidate ids for the pre-filter
    index = {}
    for thumb in (True, False):
        idx = collections.defaultdict(set)
        for i, (_, _, g, _) in enumerate(db[thumb]):
            for ng in g:
                idx[ng].add(i)
        index[thumb] = idx
    for part in a.parts.split(','):
        fw = open(check.DUMP + check.PARTS[part][0], 'rb').read()
        base = check.PARTS[part][1]
        rows = []
        stats = collections.Counter()
        for l in open(os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{part}.tsv'), encoding='utf-8', errors='replace'):
            c = l.rstrip('\n').split('\t')
            if len(c) < 6 or not c[1].startswith('FUN_') or c[4] == 'thunk':
                continue
            addr, size, thumb = int(c[0], 16), int(c[2]), c[3] == 'thumb'
            if size < 16:
                stats['short'] += 1
                continue
            b = fw[addr - base: addr - base + size]
            t = tokens_thumb(b) if thumb else tokens_arm(b)
            g = ngrams(t)
            votes = collections.Counter()
            for ng in g:
                for i in index[thumb].get(ng, ()):
                    votes[i] += 1
            best = (0.0, None)
            for i, v in votes.most_common(25):
                name, st, sg, lib = db[thumb][i]
                if not (0.6 <= len(st) / max(len(t), 1) <= 1.6):
                    continue
                r = difflib.SequenceMatcher(None, t, st, autojunk=False).ratio()
                if r > best[0]:
                    best = (r, (name, lib, len(st) / max(len(t), 1)))
            if best[1] is None or best[0] < a.hint:
                stats['none'] += 1
                continue
            name, lib, sr = best[1]
            tier = 'rename' if best[0] >= a.rename and 0.75 <= sr <= 1.33 else 'hint'
            stats[tier] += 1
            rows.append(f'{addr:08x}\t{c[1]}\t{size}\t{name}\t{best[0]:.3f}\t{sr:.2f}\t{lib}\t{tier}')
        open(os.path.join(a.out, f'fuzzy_{part}.tsv'), 'w', encoding='utf-8').write('\n'.join(rows))
        print(part, dict(stats))


if __name__ == '__main__':
    main()
