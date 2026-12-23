"""
Resolve the version guards of src/match to the firmware branch (end of phase 1).

The SDK units copied into src/match keep the SDK 3.x code next to the code of the older libraries the
firmware was built with, selected by `#if SDK_VERSION_MAJOR ...` and `NIOUFW_*` macros. This tool
removes those conditionals and keeps only the branch the firmware build uses.

Which branch is active is decided by the preprocessor itself, not by evaluating the conditions:
  1. the whole src/match tree is copied to a temporary directory;
  2. in the copy, a probe token is put before every conditional chain of interest and after each of
     its branch directives;
  3. every unit of every part is preprocessed (mwccarm -E) from the copy; the probes found in the
     output tell, for each compilation, whether the chain was reached and which branch was active;
  4. a chain is resolved only when it was reached and every compilation agrees on the same active
     branch (or on "no branch"); other chains are left unchanged and listed.
Comments written on the directive lines (`/* nioufw: ... */`) are kept as plain comments, except
those that only repeat the condition (`#endif /* NIOUFW_WM_OLD */`).
The `#define NIOUFW_xxx` switches are kept: the file banners use their names to label the library
variant, and the few chains left (dead code, or headers whose branch depends on the unit) still test
them. Run on 2026-10-10: 507 chains resolved, 47 kept, every object unchanged.

Chains of interest: one of the branch conditions names SDK_VERSION_MAJOR or a NIOUFW_ switch
(include guards `..._H_` excluded). Files: src/match/<part>/** (*.c, *.h); the verbatim SDK headers
of src/match/sdk_include are not touched.

Usage: python tools/match/resolve_guards.py [--dry-run]
Check afterwards: tools/match/objsnap.py cmp --part <part> <all units>  (no object may change).
"""
import argparse, glob, os, re, shutil, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import check  # noqa: E402

INTEREST = re.compile(r'\bSDK_VERSION_MAJOR\b|\bNIOUFW_\w+')
INCLUDE_GUARD = re.compile(r'^\s*#\s*if(n?def)?\s+(!\s*defined\s*\(?\s*)?NIOUFW_\w*_H_?\b')
DIRECTIVE = re.compile(r'^\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)$')
PROBE = 'NIOUFW_PROBE_{}_{}_{}'


def logical_lines(text):
    """Split into logical lines: (first physical index, last physical index, text, in_comment_at_end).
    A directive continued with a backslash is one logical line. Tracks block comments so that a
    `#if` inside a comment is not taken for a directive."""
    phys = text.split('\n')
    out, i, in_c = [], 0, False
    while i < len(phys):
        start, line, start_in_c = i, phys[i], in_c
        while line.endswith('\\') and i + 1 < len(phys) and not start_in_c and line.lstrip().startswith('#'):
            i += 1
            line = line[:-1] + '\n' + phys[i]
        # update the comment state over this logical line (strings ignored: not used around directives)
        j = 0
        while j < len(line):
            if in_c:
                k = line.find('*/', j)
                if k < 0:
                    j = len(line)
                else:
                    in_c, j = False, k + 2
            else:
                k1, k2 = line.find('/*', j), line.find('//', j)
                if k2 >= 0 and (k1 < 0 or k2 < k1):
                    break
                if k1 < 0:
                    break
                in_c, j = True, k1 + 2
        out.append((start, i, line, start_in_c, in_c))
        i += 1
    return out


def parse_chains(text):
    """Conditional chains: list of dicts {branches: [(lline index, kind, cond)], end: lline index,
    interest: bool, ok: bool}; lines = logical lines."""
    lines = logical_lines(text)
    chains, stack = [], []
    for n, (_, _, line, start_in_c, end_in_c) in enumerate(lines):
        if start_in_c:
            continue
        m = DIRECTIVE.match(line)
        if not m:
            continue
        kind, cond = m.group(1), m.group(2)
        if kind in ('if', 'ifdef', 'ifndef'):
            c = {'branches': [(n, kind, cond)], 'end': None, 'ok': not end_in_c,
                 'interest': bool(INTEREST.search(cond)) and not INCLUDE_GUARD.match(line)}
            chains.append(c); stack.append(c)
        elif not stack:
            raise ValueError(f'unbalanced #{kind} at logical line {n}')
        elif kind in ('elif', 'else'):
            c = stack[-1]
            c['branches'].append((n, kind, cond))
            c['ok'] &= not end_in_c
            if kind == 'elif' and INTEREST.search(cond):
                c['interest'] = True
        else:
            c = stack.pop()
            c['end'] = n
            c['ok'] &= not end_in_c
    if stack:
        raise ValueError('unterminated #if')
    return lines, chains


def target_files():
    out = []
    for part in check.PARTS:
        for f in glob.glob(os.path.join(ROOT, 'src', 'match', part, '**', '*.[ch]'), recursive=True):
            out.append(f)
    return sorted(out)


def instrument(text, fid):
    lines, chains = parse_chains(text)
    before, after = {}, {}
    for cid, c in enumerate(chains):
        if not (c['interest'] and c['ok']):
            continue
        before.setdefault(c['branches'][0][0], []).append(PROBE.format(fid, cid, 'R'))
        for bid, (n, _, _) in enumerate(c['branches']):
            after.setdefault(n, []).append(PROBE.format(fid, cid, bid))
    phys = text.split('\n')
    out = []
    for n, (a, b, _, _, _) in enumerate(lines):
        out += before.get(n, [])
        out += phys[a:b + 1]
        out += after.get(n, [])
    return '\n'.join(out)


def directive_comment(line):
    """Comment written on a directive line, unless it only repeats a condition (`#endif // FOO`)."""
    m = re.search(r'/\*.*?\*/|//.*$', line, re.S)
    if not m:
        return None
    body = m.group(0)[2:-2] if m.group(0).startswith('/*') else m.group(0)[2:]
    if re.fullmatch(r'[\s!()&|<>=]*((defined|SDK_VERSION_MAJOR|NIOUFW_\w+|\d+)[\s!()&|<>=]*)*', body):
        return None
    return m.group(0)


def rewrite(text, fid, outcome):
    """outcome: cid -> active branch index or None. Returns the new text."""
    lines, chains = parse_chains(text)
    drop = [False] * len(lines)
    dead = [False] * len(lines)        # body of a branch that is not kept
    note = {}
    for cid, c in enumerate(chains):
        if cid not in outcome:
            continue
        active = outcome[cid]
        bounds = [n for n, _, _ in c['branches']] + [c['end']]
        for bid in range(len(c['branches'])):
            lo, hi = bounds[bid], bounds[bid + 1]
            drop[lo] = True
            if bid != active:
                for n in range(lo + 1, hi):
                    drop[n] = dead[n] = True
        drop[c['end']] = True
        # keep the explanatory comments of the directives, at the place of the chain
        indent = re.match(r'\s*', lines[c['branches'][0][0]][2]).group(0)
        com = [directive_comment(lines[n][2]) for n in bounds]
        com = [x for x in com if x]
        if com:
            note.setdefault(c['branches'][0][0], []).extend(indent + x for x in com)
    phys = text.split('\n')
    out = []
    for n, (a, b, _, _, _) in enumerate(lines):
        if n in note and not dead[n]:
            out += note[n]
        if not drop[n]:
            out += phys[a:b + 1]
    return '\n'.join(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--dry-run', action='store_true')
    a = ap.parse_args()
    files = target_files()
    fids = {f: i for i, f in enumerate(files)}
    texts = {f: open(f, encoding='utf-8', errors='surrogateescape', newline='').read() for f in files}
    # 1-2. instrumented copy of src/match
    tmp = tempfile.mkdtemp(prefix='guards_')
    troot = os.path.join(tmp, 'root')
    shutil.copytree(os.path.join(ROOT, 'src', 'match'), os.path.join(troot, 'src', 'match'),
                    ignore=shutil.ignore_patterns('*.o', '*.bin', '*.png'))
    nchain = 0
    for f, t in texts.items():
        lines, chains = parse_chains(t)
        nchain += sum(1 for c in chains if c['interest'])
        bad = [c for c in chains if c['interest'] and not c['ok']]
        for c in bad:
            print(f'skip (comment on directive spans lines): {os.path.relpath(f, ROOT)} chain at {c["branches"][0][0]}')
        dst = os.path.join(troot, os.path.relpath(f, ROOT))
        open(dst, 'w', encoding='utf-8', errors='surrogateescape', newline='').write(instrument(t, fids[f]))
    print(f'{len(files)} files, {nchain} chains of interest')
    # 3. preprocess every unit from the copy
    check.ROOT = troot
    seen = {}            # (fid, cid) -> set of outcomes
    probe_re = re.compile(r'NIOUFW_PROBE_(\d+)_(\d+)_(R|\d+)')
    for part in check.PARTS:
        for src in sorted(glob.glob(os.path.join(troot, 'src', 'match', part, '**', '*.c'), recursive=True)):
            out = os.path.join(tmp, 'pp.i')
            ok, log = check.compile_unit(part, src, out, extra=['-E'])
            if not os.path.exists(out):
                print('preprocess failed:', os.path.relpath(src, troot), log.strip().splitlines()[-1:])
                continue
            reached, active = set(), {}
            for m in probe_re.finditer(open(out, errors='replace').read()):
                key = (int(m.group(1)), int(m.group(2)))
                if m.group(3) == 'R':
                    reached.add(key)
                else:
                    active.setdefault(key, set()).add(int(m.group(3)))
            os.remove(out)
            for key in reached:
                act = active.get(key, set())
                seen.setdefault(key, set()).add(tuple(sorted(act)))
    # 4. decide and rewrite
    total_res = total_left = 0
    for f, t in texts.items():
        fid = fids[f]
        _, chains = parse_chains(t)
        outcome, left = {}, []
        for cid, c in enumerate(chains):
            if not c['interest']:
                continue
            s = seen.get((fid, cid))
            if s and len(s) == 1:
                (act,) = s
                if len(act) <= 1:
                    outcome[cid] = act[0] if act else None
                    continue
            left.append((c['branches'][0][0], 'never reached' if not s else f'outcomes {sorted(s)}'))
        # never reached chains inside a resolved, dropped branch disappear anyway
        total_res += len(outcome)
        total_left += len(left)
        for n, why in left:
            print(f'kept: {os.path.relpath(f, ROOT)} logical line {n + 1}: {why}')
        if outcome and not a.dry_run:
            open(f, 'w', encoding='utf-8', errors='surrogateescape', newline='').write(rewrite(t, fid, outcome))
    print(f'resolved {total_res} chains, kept {total_left}')
    shutil.rmtree(tmp, ignore_errors=True)


if __name__ == '__main__':
    main()
