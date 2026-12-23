"""Reorder the case blocks of the first switch of function FUNC in UNIT:
   python tools/match/reorder_cases.py UNIT FUNC label1 label2 ...
CW lays case bodies out in source order, so this fixes jump-table / case-layout diffs.
A label is the first 'case X:' line of a block (e.g. EVENT_NONE, DL_EVENT_CONNECT_FAILED, default)."""
import re
import sys

f, func, order = sys.argv[1], sys.argv[2], sys.argv[3:]
s = open(f, encoding='utf-8').read()
i0 = re.search(r'\n[A-Za-z_][^\n;]*\b' + func + r'\([^\n;]*\)\n\{', s).start()
i1 = s.index('\n}\n', i0)
body = s[i0:i1]
m = re.search(r'(\n(\s+)switch \([^\n]*\)\n\s+\{\n)(.*?)(\n\2\}\n)', body, re.S)
blocks_txt = m.group(3)
lines = blocks_txt.split('\n')
blocks = []
cur = None
prev_case = False
for ln in lines:
    is_case = re.match(r'\s+(case .*:|default:)$', ln) is not None
    if is_case and not prev_case:
        cur = [ln]
        blocks.append(cur)
    else:
        cur.append(ln)
    prev_case = is_case


def key(b):
    t = b[0].strip()
    return 'default' if t == 'default:' else t[5:-1]


d = {key(b): b for b in blocks}
assert set(order) == set(d), (sorted(d), order)
new = '\n'.join('\n'.join(d[k]) for k in order)
body = body[:m.start(3)] + new + body[m.end(3):]
s = s[:i0] + body + s[i1:]
open(f, 'w', encoding='utf-8').write(s)
