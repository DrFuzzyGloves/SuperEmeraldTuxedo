# Builds the open/close door frames for the two new Jubilife door designs (Flats: metatile 0x21F,
# School: 0x22F) straight from the closed door in the rustboro_sinnoh tileset, so the animation
# keeps the frame, the colours and the palette of the closed door.
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'window_lights'))
from tslib import Pair, ROOT
from PIL import Image

p = Pair('gTileset_General_Sinnoh', 'gTileset_Rustboro_Sinnoh')

def closed(m):
    e = p.entries(m)[4:8]
    pal = (e[0] >> 12) & 15
    assert all(((v >> 12) & 15) == pal for v in e)
    px = [[p.tile(e[(y // 8) * 2 + x // 8] & 0x3ff)[y % 8][x % 8] for x in range(16)] for y in range(16)]
    return px, pal

def frames(px, top, bottom, dark, edge, floor):
    # Like the old Jubilife doors, the panel swings into the building on its right hinge: its free
    # edge moves right and away from the viewer (so it looks shorter), uncovering the dark room and
    # a wedge of floor lit from the street.
    out = []
    for left, sink, ftop in ((6, 1, 10), (10, 2, 9), (12, 3, 8)):
        f = [row[:] for row in px]
        for y in range(top, bottom + 1):
            for x in range(1, 15):
                f[y][x] = dark
        for y in range(ftop, bottom + 1):
            w = round((y - ftop + 1) * (left - 1) / (bottom - ftop + 1))
            for x in range(1, 1 + w):
                f[y][x] = floor
        for x in range(left, 15):
            k = (14 - x) / (14 - left)          # 1 at the free edge, 0 at the hinge
            t = top + round(sink * k)
            bt = bottom - round(sink * k)
            src = 1 + round((x - left) * 13 / (14 - left))
            for y in range(t, bt + 1):
                yy = top + round((y - t) * (bottom - top) / max(1, bt - t))
                f[y][x] = edge if x == left else px[yy][min(14, src)]
        out.append(f)
    return out

def save(fs, pal, name):
    im = Image.new('P', (16, 16 * len(fs)))
    cols = p.pal[pal]
    im.putpalette([c for rgb in cols for c in rgb] + [0] * (768 - 48))
    for i, f in enumerate(fs):
        for y in range(16):
            for x in range(16):
                im.putpixel((x, i * 16 + y), f[y][x])
    im.save(ROOT + 'graphics/door_anims/sinnoh/' + name)

if __name__ == '__main__':
    px, pal = closed(0x21F)
    assert pal == 7
    save(frames(px, 1, 12, 1, 2, 10), pal, 'jubilife_flat.png')
    px, pal = closed(0x22F)
    assert pal == 11
    save(frames(px, 1, 13, 1, 2, 11), pal, 'jubilife_school.png')
