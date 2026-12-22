#!/usr/bin/env python3
"""Super Emerald: convert the Galar, Paldea and Alola character art of the PWT expansion.

Inputs (not in the repo), the three folders of Oier's art:
  Alola/   <Name>.png (4x4 overworld sheet at 4x) and <Name> Large Sprite.png (80x80)
  Galar/   <Name>.png (overworld sheet, 1x with 32x48 frames or 4x) and
           "Leaders Large Sprite.png" (one strip with every leader, full body, left to right)
  Paldea/  <Name>.png (overworld sheet at 4x) and "Paldea Leaders Large Sprite.png"
           (8 cards on a stained-glass background, drawn at about 3x)

Output, like convert_alola_gfx.py:
  graphics/object_events/pics/people/se/<name>.png   9 frames of 16x32, 4bpp indexed
  graphics/object_events/palettes/se/<name>.pal      JASC palette (index 0 transparent)
  graphics/trainers/front_pics/se/<name>.png         64x64, 16 colours (index 0 transparent)

Usage: convert_pwt_gfx.py <folder with Alola/ Galar/ Paldea/>
"""
import os
import sys
from collections import Counter, deque

import numpy as np
from PIL import Image, ImageFilter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from convert_alola_gfx import quantize, put_palette, write_pal, portrait, ROOT  # noqa: E402

# Galar strip, left to right (the 15th is Leon, already in the game; the 16th has no overworld)
GALAR = ['milo', 'nessa', 'kabu', 'bea', 'allister', 'opal', 'bede', 'gordie', 'melony', 'piers',
         'marnie', 'raihan', 'avery', 'klara']
# Paldea cards, row by row
PALDEA = ['katy', 'brassius', 'iono', 'kofu', 'larry', 'ryme', 'tulip', 'grusha']
PALDEA_CARDS_X = [(23, 248), (272, 497), (522, 746), (771, 996)]
PALDEA_CARDS_Y = [(215, 440), (464, 689)]
ALOLA = ['ilima', 'kiawe', 'sophocles', 'molayne', 'kahili']


def reduce(im, k):
    """k-times pixel art -> 1x: majority colour of each kxk block (transparent if mostly transparent)."""
    w, h = im.size
    src = im.load()
    out = Image.new('RGBA', (w // k, h // k), (0, 0, 0, 0))
    dst = out.load()
    for y in range(h // k):
        for x in range(w // k):
            px = [src[k * x + dx, k * y + dy] for dy in range(k) for dx in range(k)]
            opaque = [p[:3] for p in px if p[3] >= 128]
            if 2 * len(opaque) >= k * k:
                dst[x, y] = Counter(opaque).most_common(1)[0][0] + (255,)
    return out


def overworld(path):
    im = Image.open(path).convert('RGBA')
    # 256x384 sheets are drawn at 4x (16x24 frames); 128x192 ones have 32x48 frames: halve them
    sheet = reduce(im, 4 if im.size[0] >= 256 else 2)
    fw, fh = sheet.size[0] // 4, sheet.size[1] // 4

    def frame(row, col):
        f = Image.new('RGBA', (16, 32), (0, 0, 0, 0))
        f.alpha_composite(sheet.crop((col * fw, row * fh, (col + 1) * fw, (row + 1) * fh)), (0, 32 - fh))
        return f
    # RPG Maker rows: 0 down, 1 left, 2 right, 3 up. Columns: 0 stand, 1 step, 2 stand, 3 step.
    # GBA order: S, N, W, S walk x2, N walk x2, W walk x2 (east = mirrored west).
    order = [(0, 0), (3, 0), (1, 0), (0, 1), (0, 3), (3, 1), (3, 3), (1, 1), (1, 3)]
    palette, idx = quantize([frame(r, c) for r, c in order])
    out = Image.new('P', (16 * 9, 32), 0)
    for i, f in enumerate(idx):
        out.paste(f, (16 * i, 0))
    return put_palette(out, palette), palette


def fit64(im):
    """A full-body figure (RGBA, transparent around) -> 64x64 front pic, feet at the bottom."""
    im = im.crop(im.getbbox())
    scale = min(62 / im.size[1], 64 / im.size[0], 1.0)
    pm = im.copy()
    px = pm.load()
    for y in range(pm.size[1]):
        for x in range(pm.size[0]):
            if px[x, y][3] == 0:
                px[x, y] = (0, 0, 0, 0)
    w, h = max(1, round(im.size[0] * scale)), max(1, round(im.size[1] * scale))
    small = pm.resize((w, h), Image.Resampling.LANCZOS)
    sp = small.load()
    for y in range(h):
        for x in range(w):
            r, g, b, a = sp[x, y]
            if a < 140:
                sp[x, y] = (0, 0, 0, 0)
            else:
                k = 255 / a
                sp[x, y] = (min(255, int(r * k)), min(255, int(g * k)), min(255, int(b * k)), 255)
    canvas = Image.new('RGBA', (64, 64), (0, 0, 0, 0))
    canvas.alpha_composite(small, ((64 - w) // 2, 64 - h))
    palette, (idx,) = quantize([canvas])
    return put_palette(idx, palette)


def galar_figures(path):
    im = Image.open(path).convert('RGBA')
    a = np.array(im)[..., 3] > 0
    cols = a.any(axis=0)
    figs, x = [], 0
    while x < len(cols):
        if cols[x]:
            s = x
            while x < len(cols) and cols[x]:
                x += 1
            figs.append(im.crop((s, 0, x, im.size[1])))
        else:
            x += 1
    return figs


def paldea_figure(sheet, col, row, dark_th=110, gap=3, regrow=2):
    """Cut a character out of its stained-glass card: the background is what can be reached from the
    card's edges without crossing the dark outline (thickened to close the gaps of the blurry art),
    then the light or golden halo left along the outline is peeled off."""
    x0, x1 = PALDEA_CARDS_X[col]
    y0, y1 = PALDEA_CARDS_Y[row]
    a = np.array(sheet.crop((x0 + 7, y0 + 7, x1 - 6, y1 - 6))).astype(int)
    h, w = a.shape[:2]
    lum = (a[..., 0] * 299 + a[..., 1] * 587 + a[..., 2] * 114) // 1000
    dark = lum < dark_th
    barrier = np.array(Image.fromarray((dark * 255).astype(np.uint8)).filter(ImageFilter.MaxFilter(2 * gap + 1))) > 0
    bg = np.zeros((h, w), bool)
    q = deque([(0, x) for x in range(w)] + [(h - 1, x) for x in range(w)]
              + [(y, 0) for y in range(h)] + [(y, w - 1) for y in range(h)])
    while q:
        y, x = q.popleft()
        if not (0 <= x < w and 0 <= y < h) or bg[y, x] or barrier[y, x]:
            continue
        bg[y, x] = True
        q.extend(((y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)))

    def grow(mask, allowed, times):
        for _ in range(times):
            nb = mask.copy()
            nb[1:, :] |= mask[:-1, :]
            nb[:-1, :] |= mask[1:, :]
            nb[:, 1:] |= mask[:, :-1]
            nb[:, :-1] |= mask[:, 1:]
            mask = mask | (nb & allowed)
        return mask
    bg = grow(bg, ~dark, regrow)
    mx, mn = a[..., :3].max(-1), a[..., :3].min(-1)
    bglike = ((lum > 170) & ((mx - mn) < 60)) | ((a[..., 0] > 170) & (a[..., 1] > 130) & (a[..., 2] < 140))
    bg = grow(bg, bglike & ~dark, gap + 2)
    a[bg] = [0, 0, 0, 0]
    return Image.fromarray(a.astype(np.uint8), 'RGBA')


def save(name, ow_path, front):
    img, pal = overworld(ow_path)
    img.save(os.path.join(ROOT, 'graphics/object_events/pics/people/se/%s.png' % name))
    write_pal(os.path.join(ROOT, 'graphics/object_events/palettes/se/%s.pal' % name), pal)
    front.save(os.path.join(ROOT, 'graphics/trainers/front_pics/se/%s.png' % name))
    print(name, 'ok')


def main():
    src = sys.argv[1]
    for name in ALOLA:
        d = os.path.join(src, 'Alola')
        save(name, os.path.join(d, '%s.png' % name.title()), portrait(os.path.join(d, '%s Large Sprite.png' % name.title())))
    d = os.path.join(src, 'Galar')
    figs = galar_figures(os.path.join(d, 'Leaders Large Sprite.png'))
    for name, fig in zip(GALAR, figs):
        save(name, os.path.join(d, '%s.png' % name.title()), fit64(fig))
    d = os.path.join(src, 'Paldea')
    sheet = Image.open(os.path.join(d, 'Paldea Leaders Large Sprite.png')).convert('RGBA')
    for i, name in enumerate(PALDEA):
        save(name, os.path.join(d, '%s.png' % name.title()), fit64(paldea_figure(sheet, i % 4, i // 4)))


if __name__ == '__main__':
    main()
