"""
Disassemble a function of a reference SDK component (symbol-only .nef + .sbin, or a linked ELF) next to
the firmware function, to guide hand back-ports when no source of that version exists.

Usage: python tools/match/refdis.py <file.nef> NAME --part arm7boot --addr 03801354 --size 98 [--arm]
       (without --addr: only the reference)
"""
import argparse
import os
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import check                         # noqa: E402
from elf_runtime import elf_syms     # noqa: E402


def dis(blob, thumb):
    with tempfile.NamedTemporaryFile(delete=False, suffix='.bin') as t:
        t.write(blob)
    m = ['-M', 'force-thumb'] if thumb else []
    r = subprocess.run([check.OBJDUMP, '-D', '-b', 'binary', '-m', 'armv4t', '--no-show-raw-insn'] + m + [t.name],
                       capture_output=True, text=True)
    os.unlink(t.name)
    return [l.split('\t', 1)[1].strip() for l in r.stdout.splitlines() if l.startswith(' ') and '\t' in l]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('nef')
    ap.add_argument('name')
    ap.add_argument('--part')
    ap.add_argument('--addr')
    ap.add_argument('--size', type=int)
    ap.add_argument('--arm', action='store_true')
    a = ap.parse_args()
    data = open(a.nef, 'rb').read()
    sb = os.path.splitext(a.nef)[0] + '.sbin'
    sbin = open(sb, 'rb').read() if os.path.exists(sb) else None
    body = dict(elf_syms(data, sbin)).get(a.name)
    if body is None:
        sys.exit(f'{a.name} not found')
    ref = dis(body, not a.arm)
    fw = []
    if a.addr:
        img = open(check.DUMP + check.PARTS[a.part][0], 'rb').read()
        base = check.PARTS[a.part][1]
        off = int(a.addr, 16) - base
        fw = dis(img[off:off + a.size], not a.arm)
    for i in range(max(len(ref), len(fw))):
        l = ref[i] if i < len(ref) else ''
        r = fw[i] if i < len(fw) else ''
        print(f'{l[:44]:44s} | {r}')


if __name__ == '__main__':
    main()
