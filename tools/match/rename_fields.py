"""
Readability pass: rename structure fields with the compiler as the guide, so that a generic
field name (w0, f8, rsv0...) shared by several structures is only renamed where it belongs to
the given structure.

Spec (one rename per line, '#' comments):
  header.h  STRUCT  old  new  [comment]
The header path is relative to the repository root. The tool renames the field in the
definition of STRUCT (typedef struct STRUCT { ... }), then compiles every unit of the parts and
fixes each access mwccarm reports as "'old' is not a member of class 'struct STRUCT'" (at the
caret column), until the units compile. With a comment, the field's trailing comment is set
(an existing "+0xNN:" offset prefix is kept).

Usage:
  python tools/match/rename_fields.py --parts arm9boot,arm9gui spec.txt
Then check with tools/match/objsnap.py cmp.
"""
import argparse, glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
from check import compile_unit  # noqa: E402

ERR_RX = re.compile(r"'(\w+)' is not a member of class 'struct (\w+)'")


def rename_in_struct(path, struct, old, new, comment):
    txt = open(path, encoding='utf-8', newline='').read()
    m = re.search(r'typedef\s+struct\s+' + re.escape(struct) + r'\b[^{]*\{', txt)
    if not m:
        m = re.search(r'\bstruct\s+' + re.escape(struct) + r'\s*\{', txt)
    if not m:
        sys.exit(f'{path}: struct {struct} not found')
    depth, i = 1, m.end()
    while depth:
        depth += {'{': 1, '}': -1}.get(txt[i], 0)
        i += 1
    body = txt[m.end():i]
    lines = body.split('\n')
    hit = 0
    for k, l in enumerate(lines):
        code = l.split('/*')[0]
        if re.search(r'\b' + re.escape(old) + r'\b\s*(\[[^\]]*\]\s*)*(:\s*\d+\s*)?[;,]', code) \
                or re.search(r'\(\s*\*\s*' + re.escape(old) + r'\s*\)', code):
            # keep the column of the comment when the new name is longer
            newcode = re.sub(r'\b' + re.escape(old) + r'\b', new, code, count=1)
            rest = l[len(code):]
            if rest and len(newcode) > len(code):
                pad = len(newcode) - len(code)
                stripped = newcode.rstrip()
                ws = len(newcode) - len(stripped)
                newcode = stripped + ' ' * max(1, ws - pad) if ws else stripped + ' '
            elif rest and len(newcode) < len(code):
                newcode = newcode + ' ' * (len(code) - len(newcode))
            if comment is not None:
                ofs = re.match(r'/\*\s*(\+0x[0-9A-Fa-f]+:?)', rest.strip())
                c = (ofs.group(1).rstrip(':') + ': ' if ofs and not comment.startswith('+0x') else '') + comment
                if not rest:
                    newcode = newcode.rstrip() + ' ' * max(1, 40 - len(newcode.rstrip()))
                rest = f'/* {c} */'
            lines[k] = newcode + rest
            hit += 1
    if hit == 0:
        if re.search(r'\b' + re.escape(new) + r'\b', body):
            return              # already renamed by an earlier run: only fix the accesses
        sys.exit(f'{path}: field {old} not found in {struct}')
    txt = txt[:m.end()] + '\n'.join(lines) + txt[i:]
    open(path, 'w', encoding='utf-8', newline='').write(txt)


def units(parts):
    out = []
    for p in parts:
        out += [(p, f) for f in sorted(glob.glob(os.path.join(ROOT, 'src', 'match', p, 'user', '*.c')))]
    return out


def parse_errors(log, unit):
    """[(file, line, col_text, caret_offset, field, struct)]"""
    out = []
    cur = unit
    lines = log.splitlines()
    for k, l in enumerate(lines):
        m = re.match(r'#\s+(?:File|In):\s+(.*\S)', l)
        if m:
            cur = m.group(1)
            continue
        m = ERR_RX.search(l)
        if m and k >= 2:
            code = re.match(r'#\s+(\d+):\s?(.*)$', lines[k - 2])
            caret = lines[k - 1]
            if not code or '^' not in caret:
                continue
            prefix = lines[k - 2][:lines[k - 2].index(code.group(2), lines[k - 2].index(':') + 1)] if code.group(2) else ''
            col = caret.index('^') - len(prefix)
            out.append((cur, int(code.group(1)), code.group(2).rstrip(), col, m.group(1), m.group(2)))
    return out


def resolve(path, unit):
    if os.path.isabs(path) and os.path.exists(path):
        return path
    for base in (ROOT, os.path.dirname(unit)):
        p = os.path.normpath(os.path.join(base, path))
        if os.path.exists(p):
            return p
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--parts', required=True)
    ap.add_argument('spec')
    a = ap.parse_args()
    parts = a.parts.split(',')
    table = {}
    for l in open(a.spec, encoding='utf-8'):
        if not l.strip() or l.lstrip().startswith('#'):
            continue
        c = l.rstrip('\n').split(None, 4)
        hdr, struct, old, new = c[:4]
        rename_in_struct(os.path.join(ROOT, hdr), struct, old, new, c[4] if len(c) > 4 else None)
        table[(old, struct)] = new
    obj = os.path.join(HERE, 'objsnap', '_field.o')
    for it in range(20):
        fixes = 0
        left = []
        for part, src in units(parts):
            ok, log = compile_unit(part, src, obj)
            errs = parse_errors(log, src)
            if not ok and not errs:
                left.append((src, log)); continue
            done = set()        # one fix per line and compile: later carets refer to the old line
            for f, ln, text, col, field, struct in errs:
                new = table.get((field, struct))
                path = resolve(f, src)
                if (path, ln) in done:
                    fixes += 1  # force another pass
                    continue
                done.add((path, ln))
                if not new or not path:
                    left.append((src, f'{f}:{ln}: {field} of {struct}')); continue
                lines = open(path, encoding='utf-8', newline='').read().split('\n')
                src_line = lines[ln - 1]
                frag = text.lstrip()
                at = src_line.find(frag[:40]) if frag else -1
                pos = (at + col - (len(text) - len(frag))) if at >= 0 else -1
                mm = re.compile(r'\b' + re.escape(field) + r'\b')
                cand = [x for x in mm.finditer(src_line)
                        if re.search(r'(\.|->)\s*$', src_line[:x.start()])]
                if pos >= 0 and cand:
                    cand = sorted(cand, key=lambda x: abs(x.start() - pos))[:1]
                if not cand:
                    left.append((src, f'{path}:{ln}: {field} not found')); continue
                x = cand[0]
                lines[ln - 1] = src_line[:x.start()] + new + src_line[x.end():]
                open(path, 'w', encoding='utf-8', newline='').write('\n'.join(lines))
                fixes += 1
        if os.path.exists(obj):
            os.remove(obj)
        print(f'pass {it + 1}: {fixes} accesses renamed')
        if not fixes:
            for src, why in left:
                print('unresolved', os.path.relpath(src, ROOT), why[-2000:])
            sys.exit(1 if left else 0)


if __name__ == '__main__':
    main()
