#!/usr/bin/env python3
"""Turn an ARM code range of a part into CodeWarrior inline-asm functions (phase 1 transcription of
hand-written assembler). Branches become local labels, calls to other ranges become `bl NAME`,
pc-relative loads stay raw (`ldr rX, [pc, #N]`) and the literal words of the range are emitted as
`dcd` in the function that holds them.

Usage: python tools/match/arm2cw.py --part arm9boot START:END:NAME [START:END:NAME ...] [--data A:B:NAME]
       (END exclusive; --data appends the words of [A, B) as dcd to function NAME)
"""
import argparse, os, re, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import check  # noqa: E402

OBJDUMP = os.environ.get('DEVKITARM', 'C:/devkitPro/devkitARM') + '/bin/arm-none-eabi-objdump'
REGS = {'sl': 'r10', 'fp': 'r11', 'ip': 'r12'}
SHIFTS = ('lsl', 'lsr', 'asr', 'ror')


CONDS = ('eq', 'ne', 'cs', 'cc', 'hs', 'lo', 'mi', 'pl', 'vs', 'vc', 'hi', 'ls', 'ge', 'lt', 'gt', 'le', 'al')


def preual(op):
    """UAL mnemonic (ldrheq, stmialt) to the pre-UAL CodeWarrior one (ldreqh, stmltia)."""
    m = re.match(r'(ldr|str)(sb|sh|b|h|d|t|bt)(%s)$' % '|'.join(CONDS), op)
    if m:
        return m.group(1) + m.group(3) + m.group(2)
    m = re.match(r'(ldm|stm)(ia|ib|da|db|fd|ed|fa|ea)(%s)$' % '|'.join(CONDS), op)
    if m:
        return m.group(1) + m.group(3) + m.group(2)
    return op


def conv(op, args):
    op = preual(op)
    a = args
    for k, v in REGS.items():
        a = re.sub(r'\b%s\b' % k, v, a)
    a = re.sub(r'#(-\d+)', lambda m: '#0x%x' % (int(m.group(1)) & 0xFFFFFFFF), a)
    base = op.rstrip('s') if False else op
    for sh in SHIFTS:
        if op.startswith(sh) and len(op) in (3, 5):     # lsl / lslne ...
            cond = op[3:]
            parts = [p.strip() for p in a.split(',')]
            return 'mov%s %s, %s, %s %s' % (cond, parts[0], parts[1], sh, parts[2])
    if op.startswith('pop') or op.startswith('push'):
        cond = op[3:] if op.startswith('pop') else op[4:]
        regs = a
        if ',' not in regs and '-' not in regs:     # single register: ldr / str with writeback
            r = regs.strip('{} ')
            if op.startswith('pop'):
                return 'ldr%s %s, [sp], #4' % (cond, r)
            return 'str%s %s, [sp, #-4]!' % (cond, r)
        if op.startswith('pop'):
            return 'ldmia%s sp!, %s' % (cond, regs)
        return 'stmdb%s sp!, %s' % (cond, regs)
    return '%s %s' % (op, a)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('ranges', nargs='+')
    ap.add_argument('--data', action='append', default=[])
    a = ap.parse_args()
    base = check.PARTS[a.part][1]
    data = open(check.DUMP + check.PARTS[a.part][0], 'rb').read()
    funcs = []
    for r in a.ranges:
        s, e, n = r.split(':')
        funcs.append((int(s, 16), int(e, 16), n))
    lo = min(f[0] for f in funcs)
    hi = max(f[1] for f in funcs)
    with tempfile.NamedTemporaryFile(delete=False, suffix='.bin') as t:
        t.write(data[lo - base:hi - base])
        tn = t.name
    out = subprocess.run([OBJDUMP, '-D', '-b', 'binary', '-marm', '--adjust-vma=0x%x' % lo, tn],
                         capture_output=True, text=True).stdout
    os.unlink(tn)
    ins = {}
    for l in out.splitlines():
        m = re.match(r'\s*([0-9a-f]+):\s+([0-9a-f]{8})\s+(\S+)\s*(.*)$', l)
        if m:
            addr = int(m.group(1), 16)
            txt = re.sub(r'\s*[@;].*$', '', m.group(4)).strip()
            ins[addr] = (int(m.group(2), 16), m.group(3), txt)
    names = {f[0]: f[2] for f in funcs}
    targets = set()
    for addr, (w, op, txt) in ins.items():
        if re.match(r'b(l)?[a-z]{0,2}$', op) and re.match(r'0x[0-9a-f]+$', txt):
            targets.add(int(txt, 16))
    for s, e, n in funcs:
        print('asm void %s(void)\n{' % n)
        for addr in range(s, e, 4):
            w, op, txt = ins[addr]
            lab = ''
            if addr in targets and addr != s:
                lab = '@%x:' % (addr & 0xFFFF)
            if re.match(r'b(l)?[a-z]{0,2}$', op) and re.match(r'0x[0-9a-f]+$', txt):
                t = int(txt, 16)
                if t in names and op.startswith('bl'):
                    line = '%s %s' % (op, names[t])
                elif s <= t < e:
                    line = '%s @%x' % (op, t & 0xFFFF)
                else:
                    line = '%s %s' % (op, names.get(t, 'FUN_%08x' % t))
            else:
                line = conv(op, txt)
            print('%-8s%s' % (lab, line) if lab else '        ' + line)
        for d in a.data:
            ds, de, dn = d.split(':')
            if dn == n:
                for p in range(int(ds, 16), int(de, 16), 4):
                    print('        dcd     0x%08x' % int.from_bytes(data[p - base:p - base + 4], 'little'))
        print('}\n')


if __name__ == '__main__':
    main()
