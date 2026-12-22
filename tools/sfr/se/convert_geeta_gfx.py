#!/usr/bin/env python3
"""Super Emerald: convert Oier's Geeta sheet (Paldea's Champion) to the game's formats.

Input (not in the repo): Geeta.png, 326x288 indexed, index 0 transparent. Its third row holds the
9 overworld frames (16x32 each, from x=1, y=156) in the GBA order (S, N, W, S walk x2, N walk x2,
W walk x2), and the right cell of the second row the full-body sprite (32x64, at 1x).

Output, like convert_pwt_gfx.py:
  graphics/object_events/pics/people/se/geeta.png   9 frames of 16x32, 4bpp indexed
  graphics/object_events/palettes/se/geeta.pal      JASC palette (index 0 transparent)
  graphics/trainers/front_pics/se/geeta.png         64x64 (the 1x figure centred, no resampling)

Usage: convert_geeta_gfx.py Geeta.png
"""
import os
import sys

from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from convert_alola_gfx import quantize, put_palette, write_pal, ROOT  # noqa: E402

OW_X, OW_Y = 1, 156          # first overworld frame
BIG = (278, 91, 310, 155)     # full-body figure (x0, y0, x1, y1)


def rgba(sheet):
    """Indexed sheet -> RGBA with index 0 (background) and 1 (cell borders) transparent."""
    pal = sheet.getpalette()
    out = Image.new('RGBA', sheet.size, (0, 0, 0, 0))
    src, dst = sheet.load(), out.load()
    for y in range(sheet.size[1]):
        for x in range(sheet.size[0]):
            i = src[x, y]
            if i > 1:
                dst[x, y] = tuple(pal[3 * i:3 * i + 3]) + (255,)
    return out


def main():
    sheet = Image.open(sys.argv[1])
    assert sheet.mode == 'P' and sheet.size == (326, 288), sheet.size
    im = rgba(sheet)
    frames = [im.crop((OW_X + 16 * i, OW_Y, OW_X + 16 * (i + 1), OW_Y + 32)) for i in range(9)]
    palette, idx = quantize(frames)
    ow = Image.new('P', (16 * 9, 32), 0)
    for i, f in enumerate(idx):
        ow.paste(f, (16 * i, 0))
    put_palette(ow, palette).save(os.path.join(ROOT, 'graphics/object_events/pics/people/se/geeta.png'))
    write_pal(os.path.join(ROOT, 'graphics/object_events/palettes/se/geeta.pal'), palette)

    fig = im.crop(BIG)
    fig = fig.crop(fig.getbbox())
    canvas = Image.new('RGBA', (64, 64), (0, 0, 0, 0))
    canvas.alpha_composite(fig, ((64 - fig.size[0]) // 2, 64 - fig.size[1]))
    palette, (front,) = quantize([canvas])
    put_palette(front, palette).save(os.path.join(ROOT, 'graphics/trainers/front_pics/se/geeta.png'))
    print('geeta ok')


if __name__ == '__main__':
    main()
