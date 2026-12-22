# Super Emerald: Kanto and Sevii windows drawn with FRLG primary palette 3 use three glass blues
# (10, 11, 12). Only 10 can be a light: 11 and 12 are also the pond/sea water and the palette has
# no free slot to split them. So, as Johto's tileset does, the glass of the window metatiles is
# repainted to the lit blue 10 (the white glints stay), and nothing else changes.
# One-shot: run once on clean tilesets. Usage: python3 tools/sfr/window_lights/fix_frlg_primary_glass.py [--dry]
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tslib import Pair, ROOT
from PIL import Image
P = 'gTileset_General_Frlg'
r = lambda a, b: list(range(a, b + 1))
WINDOWS = {
    None: [0x006, 0x007, 0x020, 0x021, 0x042, 0x043, 0x047, 0x04f, 0x057, 0x150, 0x151, 0x155, 0x156, 0x15b,
           0x180, 0x181, 0x182, 0x18b, 0x18c, 0x19b, 0x19c, 0x1b5, 0x1b6, 0x1b7],
    'PalletTown': [0x299, 0x29a, 0x29b, 0x2a1, 0x2a2],
    'ViridianCity': [0x2a5, 0x2a6, 0x2c6],
    'CeruleanCity': [0x2b6, 0x2b7, 0x2bd, 0x2be, 0x2bf, 0x2c0, 0x2f4, 0x2f5, 0x2f6, 0x2f7],
    'CeladonCity': [0x294, 0x29d, 0x29e, 0x29f] + r(0x2e7, 0x2ec) + r(0x2f0, 0x2f4) + r(0x2f8, 0x300) + [0x303, 0x308, 0x30b] + r(0x310, 0x316),
    'SaffronCity_Hns': [0x2bc, 0x305, 0x336, 0x337],
    'FuchsiaCity': [0x2ab, 0x2b2, 0x2b3, 0x2b9, 0x2ba, 0x2bb, 0x2d8, 0x2d9],
    'CinnabarIsland': [0x2ad],
    'SeviiIslands123': [0x29b, 0x2a0, 0x2ad, 0x2ae, 0x2eb],
    'SeviiIslands45': [0x29b, 0x29c, 0x2b9, 0x30e, 0x30f],
    'SeviiIslands67': [0x29b, 0x29c],
}
MAP = {11: 10, 12: 10}
import json
L = json.load(open(ROOT + 'data/layouts/layouts.json'))['layouts']
SECS = sorted({l['secondary_tileset'] for l in L if l.get('primary_tileset') == P})
pairs = {s: Pair(P, s, True) for s in SECS}
prim_w = set(WINDOWS[None])
def glass_tile(p, n):
    return any(c in MAP for row in p.tile(n) for c in row)
# tiles to repaint: (secondary-or-None, tile)
todo = set()
for s, p in pairs.items():
    key = s.replace('gTileset_', '')
    ms = prim_w | set(WINDOWS.get(key, []))
    for m in ms:
        if m >= p.np and key not in WINDOWS: continue
        for v in p.entries(m):
            if v and (v >> 12) == 3 and glass_tile(p, v & 0x3ff):
                n = v & 0x3ff
                todo.add((None, n) if n < p.np else (s, n - p.np))
# conflicts: a repainted tile drawn with palette 3 by a metatile that is not a window
bad = []
for s, p in pairs.items():
    key = s.replace('gTileset_', '')
    ms = prim_w | set(WINDOWS.get(key, []))
    for m in list(range(len(p.pm) // 24)) + list(range(p.np, p.np + p.nsec)):
        if m in ms: continue
        for v in p.entries(m):
            if not v: continue
            n = v & 0x3ff; k = (None, n) if n < p.np else (s, n - p.np)
            if k in todo: bad.append((key, hex(m), k, v >> 12))
# a glass tile that other metatiles also draw (with any palette) is copied to a free primary tile
# (unreferenced and outside the animated ranges 416-511) and only the windows point to the copy
FREE = [535, 536, 551, 392, 413, 414]
clone = {}
for key, m, k, pal in bad:
    if k[0] is not None: sys.exit('secondary tile conflict %r' % ((key, m, k),))
    if k[1] not in clone: clone[k[1]] = FREE[len(clone)]
print(len(todo), 'tiles;', len(bad), 'shared uses ->', len(clone), 'tiles copied:', clone)
if '--dry' in sys.argv: sys.exit(0)
any_p = next(iter(pairs.values()))
pim = Image.open(any_p.P['tiles']); ppx = pim.load(); pw = pim.size[0] // 8
for o, n in clone.items():
    for y in range(8):
        for x in range(8):
            ppx[(n % pw) * 8 + x, (n // pw) * 8 + y] = ppx[(o % pw) * 8 + x, (o // pw) * 8 + y]
    todo.discard((None, o)); todo.add((None, n))
import struct
def repoint(path, ids, base):
    b = bytearray(open(path, 'rb').read())
    for m in ids:
        i = m - base
        for k in range(12):
            v = struct.unpack_from('<H', b, (i * 12 + k) * 2)[0]
            if v and (v >> 12) == 3 and (v & 0x3ff) in clone:
                struct.pack_into('<H', b, (i * 12 + k) * 2, (v & ~0x3ff) | clone[v & 0x3ff])
    open(path, 'wb').write(bytes(b))
repoint(any_p.P['meta'], WINDOWS[None], 0)
for s, p in pairs.items():
    key = s.replace('gTileset_', '')
    if key in WINDOWS: repoint(p.S['meta'], WINDOWS[key], p.np)
imgs = {any_p.P['tiles']: pim}
for s, n in todo:
    path = any_p.P['tiles'] if s is None else pairs[s].S['tiles']
    im = imgs.setdefault(path, Image.open(path)); px = im.load(); w = im.size[0] // 8
    for y in range(8):
        for x in range(8):
            X, Y = (n % w) * 8 + x, (n // w) * 8 + y
            if px[X, Y] & 15 in MAP: px[X, Y] = (px[X, Y] & ~15) | MAP[px[X, Y] & 15]
for path, im in imgs.items(): im.save(path)
print('written', len(imgs), 'tilesets')
