"""
PNG previews of the Part 5 blobs written by extract_gui_data.py: blobs of 1 KB or more that are a
whole number of 4bpp characters become tile sheets (32 characters per row, 16 grey levels); blobs
named *pltt* / *pal* become palette swatches (16 colours per row).

Usage: python tools/match/preview_gui_data.py [--dir src/match/arm9gui/data]
"""
import argparse
import os
import struct

from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def tiles_png(blob, path):
    n = len(blob) // 32
    cols = 32
    rows = (n + cols - 1) // cols
    img = Image.new('L', (cols * 8, rows * 8))
    px = img.load()
    for t in range(n):
        tx, ty = (t % cols) * 8, (t // cols) * 8
        for i in range(32):
            b = blob[t * 32 + i]
            y, x = i // 4, (i % 4) * 2
            px[tx + x, ty + y] = (b & 0xF) * 17
            px[tx + x + 1, ty + y] = (b >> 4) * 17
    img.save(path)


def pltt_png(blob, path):
    n = len(blob) // 2
    rows = (n + 15) // 16
    img = Image.new('RGB', (16 * 8, rows * 8))
    for i in range(n):
        c = struct.unpack_from('<H', blob, i * 2)[0]
        rgb = ((c & 31) << 3, ((c >> 5) & 31) << 3, ((c >> 10) & 31) << 3)
        img.paste(rgb, ((i % 16) * 8, (i // 16) * 8, (i % 16) * 8 + 8, (i // 16) * 8 + 8))
    img.save(path)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--dir', default='src/match/arm9gui/data')
    a = ap.parse_args()
    d = os.path.join(ROOT, a.dir)
    out = os.path.join(d, 'png')
    os.makedirs(out, exist_ok=True)
    n = 0
    for line in open(os.path.join(d, 'MANIFEST.tsv'), encoding='utf-8'):
        if line.startswith('#'):
            continue
        addr, size, names, fname = line.rstrip('\n').split('\t')
        blob = open(os.path.join(d, fname), 'rb').read()
        base = os.path.join(out, fname[:-4])
        if 'pltt' in names or '_pal' in names:
            pltt_png(blob, base + '_pltt.png'); n += 1
        elif len(blob) >= 1024 and len(blob) % 32 == 0 and not any(k in names for k in ('Text', 'Sound', 'Msg')):
            tiles_png(blob, base + '_chr.png'); n += 1
    print('%d previews -> %s' % (n, os.path.relpath(out, ROOT)))


if __name__ == '__main__':
    main()
