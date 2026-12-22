#!/usr/bin/env python3
"""Super Emerald: full-colour trainer card badges.

Source: "16x16 Pokemon Badge Sprites: Gen 1-6" by JcFerggy (tools/sfr/se/data/jcferggy_badges_gen1-4.png,
rows Kanto, Johto, Hoenn, Sinnoh; 16x16 cells on a 17 px pitch). Reused with the author's permission
as provided by the project owner.

For each region writes graphics/trainer_card/color/<region>.png (4bpp, 128x16, each badge centred in
its 16x16 cell) and <region>.pal (8 palettes x 16 colours, one per badge: index 0 transparent, 1-15 sorted dark -> light).
"""
import os
from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')
SRC = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'data', 'jcferggy_badges_gen1-4.png')
OUT = os.path.join(ROOT, 'graphics', 'trainer_card', 'color')
REGIONS = ['kanto', 'johto', 'hoenn', 'sinnoh']


def snap(c):
    return tuple(v & 0xF8 for v in c)


def lum(c):
    return 0.3 * c[0] + 0.59 * c[1] + 0.11 * c[2]


def badge(src, row, col):
    cell = src.crop((1 + 17 * col, 1 + 17 * row, 17 + 17 * col, 17 + 17 * row))
    px = cell.load()
    pts = [(x, y) for y in range(16) for x in range(16) if px[x, y][3] > 128]
    x0 = min(p[0] for p in pts); x1 = max(p[0] for p in pts)
    y0 = min(p[1] for p in pts); y1 = max(p[1] for p in pts)
    dx = (15 - x0 - x1) // 2; dy = (15 - y0 - y1) // 2   # centre the icon in its cell
    cols = {}
    for x, y in pts:
        cols[(x + dx, y + dy)] = snap(px[x, y][:3])
    distinct = sorted(set(cols.values()), key=lum)
    if len(distinct) > 15:  # too many shades (Rainbow, Beacon): merge the closest ones
        img = Image.new('RGB', (16, 16))
        for (x, y), c in cols.items():
            img.putpixel((x, y), c)
        q = img.quantize(15, method=Image.MEDIANCUT)
        qp = q.getpalette()
        for (x, y) in cols:
            i = q.getpixel((x, y)); cols[(x, y)] = snap(tuple(qp[3 * i:3 * i + 3]))
        distinct = sorted(set(cols.values()), key=lum)
    pal = [(0, 0, 0)] + distinct + [(0, 0, 0)] * (15 - len(distinct))
    idx = {c: 1 + i for i, c in enumerate(distinct)}
    pix = {p: idx[c] for p, c in cols.items()}
    return pix, pal, len(distinct)


def main():
    src = Image.open(SRC).convert('RGBA')
    os.makedirs(OUT, exist_ok=True)
    for row, region in enumerate(REGIONS):
        out = Image.new('P', (128, 16)); op = out.load()
        pals = []
        for b in range(8):
            pix, pal, n = badge(src, row, b)
            for (x, y), i in pix.items():
                op[16 * b + x, y] = i
            pals.append(pal)
        out.putpalette([v for c in pals[0] for v in c] + [0] * (768 - 48))
        out.save(os.path.join(OUT, region + '.png'), bits=4)
        with open(os.path.join(OUT, region + '.pal'), 'w', newline='\r\n') as f:
            f.write('JASC-PAL\n0100\n%d\n' % (16 * len(pals)))
            for pal in pals:
                for c in pal:
                    f.write('%d %d %d\n' % c)
    print('ok')


if __name__ == '__main__':
    main()
