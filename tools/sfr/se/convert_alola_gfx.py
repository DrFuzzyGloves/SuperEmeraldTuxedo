#!/usr/bin/env python3
"""Super Emerald: convert the Alola/Galar character art into GBA graphics.

Input (not in the repo): a folder with RPG Maker style overworld sheets (4x4 frames of 32x48,
drawn at 2x) and "large sprites" (80x80 battle portraits, Leon's at 160x160 = 2x).

Output:
  graphics/object_events/pics/people/se/<name>.png   9 frames of 16x32, 4bpp indexed
  graphics/object_events/palettes/se/<name>.pal      JASC palette (index 0 transparent)
  graphics/trainers/front_pics/se/<name>.png         64x64, 16 colours (index 0 transparent)

Usage: convert_alola_gfx.py <input folder>
"""
import os
import sys
from collections import Counter

from PIL import Image

ROOT = os.path.join(os.path.dirname(__file__), '..', '..', '..')
BG = (115, 197, 164)

# output name -> (overworld sheet, large sprite or None)
CHARS = {
    'kukui': ('Kukui.png', 'Kukui Large Sprite.png'),
    'burnet': ('Professor Burnett.png', 'Burmett Large Sprite.png'),
    'hau': ('Hau.png', 'Hau Large Sprite.png'),
    'mallow': ('Mallow.png', 'Mallow Large Sprite.png'),
    'lana': ('Lana.png', 'Lana Large Sprite.png'),
    'olivia': ('Olivia.png', 'Olivia Large Sprite.png'),
    'mina': ('Mina.png', 'Mina Large Sprite.png'),
    'gladion': ('Gladion.png', 'Gladion Large Sprite.png'),
    'lusamine': ('Lussamine.png', 'Lusamine Large Sprite.png'),
    'hop': ('Hop.png', 'Trainer Sprite Hop.png'),
    'leon': ('Leon.png', 'Leon Large Sprite.png'),
    'magnolia': ('Magnolia.png', None),
}


def halve(im):
    """2x pixel art -> 1x: majority colour of each 2x2 block (transparent if mostly transparent)."""
    w, h = im.size
    src = im.load()
    out = Image.new('RGBA', (w // 2, h // 2), (0, 0, 0, 0))
    dst = out.load()
    for y in range(h // 2):
        for x in range(w // 2):
            px = [src[2 * x + dx, 2 * y + dy] for dy in (0, 1) for dx in (0, 1)]
            opaque = [p[:3] for p in px if p[3] >= 128]
            if len(opaque) >= 2:
                dst[x, y] = Counter(opaque).most_common(1)[0][0] + (255,)
    return out


def quantize(frames_rgba, ncol=15):
    """Shared 15-colour palette for a list of RGBA images; returns (palette, indexed images)."""
    w = sum(f.size[0] for f in frames_rgba)
    h = max(f.size[1] for f in frames_rgba)
    strip = Image.new('RGBA', (w, h), (0, 0, 0, 0))
    x = 0
    for f in frames_rgba:
        strip.alpha_composite(f, (x, 0))
        x += f.size[0]
    opaque = [p[:3] for p in strip.getdata() if p[3] >= 128]
    colours = sorted(set(opaque))
    if len(colours) > ncol:
        tmp = Image.new('RGB', (len(opaque), 1))
        tmp.putdata(opaque)
        q = tmp.quantize(ncol, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
        pal = q.getpalette()[:ncol * 3]
        colours = [tuple(pal[i * 3:i * 3 + 3]) for i in range(ncol)]
    # GBA colours are 5 bits per channel
    colours = [tuple((c >> 3) << 3 for c in col) for col in colours]
    palette = [BG] + colours + [(0, 0, 0)] * (15 - len(colours))

    def nearest(c):
        return 1 + min(range(len(colours)), key=lambda i: sum((a - b) ** 2 for a, b in zip(c, colours[i])))

    cache = {}
    outs = []
    for f in frames_rgba:
        o = Image.new('P', f.size, 0)
        sp, dp = f.load(), o.load()
        for y in range(f.size[1]):
            for x in range(f.size[0]):
                p = sp[x, y]
                if p[3] >= 128:
                    if p[:3] not in cache:
                        cache[p[:3]] = nearest(p[:3])
                    dp[x, y] = cache[p[:3]]
        outs.append(o)
    return palette, outs


def put_palette(im, palette):
    flat = [c for col in palette for c in col]
    im.putpalette(flat + [0] * (768 - len(flat)))
    return im


def overworld(path):
    sheet = halve(Image.open(path).convert('RGBA'))  # 64x96, frames 16x24
    fw, fh = sheet.size[0] // 4, sheet.size[1] // 4

    def frame(row, col):
        f = Image.new('RGBA', (16, 32), (0, 0, 0, 0))
        f.alpha_composite(sheet.crop((col * fw, row * fh, (col + 1) * fw, (row + 1) * fh)), (0, 32 - fh))
        return f
    # RPG Maker rows: 0 down, 1 left, 2 right, 3 up. Columns: 0 stand, 1 step, 2 stand, 3 step.
    # GBA standard order: S, N, W, S walk x2, N walk x2, W walk x2 (east = mirrored west).
    order = [(0, 0), (3, 0), (1, 0), (0, 1), (0, 3), (3, 1), (3, 3), (1, 1), (1, 3)]
    frames = [frame(r, c) for r, c in order]
    palette, idx = quantize(frames)
    out = Image.new('P', (16 * 9, 32), 0)
    for i, f in enumerate(idx):
        out.paste(f, (16 * i, 0))
    return put_palette(out, palette), palette


def portrait(path):
    im = Image.open(path).convert('RGBA')
    if im.size == (160, 160):
        im = halve(im)
    # 80x80 -> 64x64: premultiplied resample, then hard alpha
    pm = im.copy()
    px = pm.load()
    for y in range(pm.size[1]):
        for x in range(pm.size[0]):
            r, g, b, a = px[x, y]
            if a == 0:
                px[x, y] = (0, 0, 0, 0)
    small = pm.resize((64, 64), Image.Resampling.LANCZOS)
    sp = small.load()
    for y in range(64):
        for x in range(64):
            r, g, b, a = sp[x, y]
            if a < 140:
                sp[x, y] = (0, 0, 0, 0)
            else:
                k = 255 / a
                sp[x, y] = (min(255, int(r * k)), min(255, int(g * k)), min(255, int(b * k)), 255)
    palette, (idx,) = quantize([small])
    return put_palette(idx, palette)


def write_pal(path, palette):
    with open(path, 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n')
        for c in palette:
            f.write('%d %d %d\n' % c)


def main():
    src = sys.argv[1]
    for name, (ow, large) in CHARS.items():
        img, pal = overworld(os.path.join(src, ow))
        img.save(os.path.join(ROOT, 'graphics/object_events/pics/people/se/%s.png' % name))
        write_pal(os.path.join(ROOT, 'graphics/object_events/palettes/se/%s.pal' % name), pal)
        if large:
            portrait(os.path.join(src, large)).save(os.path.join(ROOT, 'graphics/trainers/front_pics/se/%s.png' % name))
        print(name, 'ok')


if __name__ == '__main__':
    main()
