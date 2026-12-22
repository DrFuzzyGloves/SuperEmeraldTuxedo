# building_glass.py: lights the glass of one building given by a rectangle of a map.
# Every glass pixel (palette pal, colours in GLASS) inside the rectangle is window glass. The tiles
# that hold it are copied to new tiles at the end of the secondary tileset, the copy's glass is
# repainted to a lit colour (TO) and the building's metatile entries point to the copies, so the
# same tiles elsewhere (roofs, water, other buildings) do not change. A palette switch (pal -> SW)
# lets a primary palette without lights use another one whose colours match.
#   building_glass.py MAP x0 y0 x1 y1 PAL GLASS(a,b,..) TO|a:b,.. [SW] [--dry]
# METS=2e1,2e3 (hex) takes these metatiles instead of the rectangle.
import sys, os, json, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tslib import Pair, ROOT, loadtiles
from PIL import Image
def main(a):
    dry = '--dry' in a; a = [x for x in a if x != '--dry']
    name = a[0]; x0, y0, x1, y1, pal = map(int, a[1:6]); glass = {int(c) for c in a[6].split(',')}
    to = {int(k): int(v) for k, v in (x.split(':') for x in a[7].split(','))} if ':' in a[7] else {c: int(a[7]) for c in glass}
    sw = int(a[8]) if len(a) > 8 else pal
    j = json.load(open(ROOT + 'data/maps/%s/map.json' % name))
    L = {l['id']: l for l in json.load(open(ROOT + 'data/layouts/layouts.json'))['layouts'] if 'id' in l}
    l = L[j['layout']]; p = Pair(l['primary_tileset'], l['secondary_tileset'], l.get('layout_version') == 'frlg')
    if sw != pal:
        same = [i for i in range(16) if p.pal[pal][i] == p.pal[sw][i]]
    d = open(ROOT + l['blockdata_filepath'], 'rb').read(); W = l['width']
    mets = sorted({struct.unpack_from('<H', d, (y * W + x) * 2)[0] & 0x3ff for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)})
    if os.environ.get('METS'): mets = sorted(int(x, 16) for x in os.environ['METS'].split(','))  # explicit metatiles
    sec = [m for m in mets if m >= p.np]; prim = [m for m in mets if m < p.np]
    meta = bytearray(open(p.S['meta'], 'rb').read())
    im = Image.open(p.S['tiles']); w = im.size[0] // 8
    ntiles = len(p.st); new_tiles = []; made = {}
    # where copies can go: after the last tile, then into tiles no metatile uses (never near an
    # animation destination of any tileset)
    import re, glob
    anim = set()
    for f in [ROOT + 'src/tileset_anims.c'] + glob.glob(ROOT + 'src/data/tilesets/*/tileset_anims.h'):
        for n in re.findall(r'TILE_OFFSET_4BPP\(NUM_TILES_IN_PRIMARY(?:_FRLG)? \+ (\d+)\)', open(f).read()):
            anim.update(range(int(n), int(n) + 32))
    ref = set()
    for mm in range(p.np, p.np + p.nsec):
        for vv in p.entries(mm):
            if vv and (vv & 0x3ff) >= p.np: ref.add((vv & 0x3ff) - p.np)
    slots = list(range(ntiles, 1024 - p.np)) + [t for t in range(1, ntiles) if t not in ref and t not in anim]
    changed = 0; skipped = []
    for m in sec:
        i = m - p.np
        for k in range(12):
            v = struct.unpack_from('<H', meta, (i * 12 + k) * 2)[0]
            if not v or (v >> 12) != pal: continue
            n = v & 0x3ff
            t = p.tile(n)
            if not any(c in glass for row in t for c in row): continue
            if sw != pal and not all(c in same or c in glass for row in t for c in row):
                skipped.append((hex(m), n)); continue
            if n not in made:
                nt = [[to.get(c, c) if c in glass else c for c in row] for row in t]
                if len(new_tiles) >= len(slots): sys.exit('no room for new tiles')
                made[n] = slots[len(new_tiles)]; new_tiles.append(nt)
            struct.pack_into('<H', meta, (i * 12 + k) * 2, (v & 0x0c00) | (sw << 12) | (p.np + made[n]))
            changed += 1
    print(name, 'metatiles', len(sec), 'sec,', len(prim), 'primary (not changed):', [hex(m) for m in prim][:12])
    print('entries', changed, 'new tiles', len(new_tiles), 'at', sorted(made.values())[:6], 'skipped', skipped[:8])
    if dry or not new_tiles: return
    top = max(list(made.values()) + [ntiles - 1]) + 1
    rows = (top + w - 1) // w
    if rows * 8 > im.size[1]:
        big = Image.new('P', (im.size[0], rows * 8), 0); big.putpalette(im.getpalette()); big.paste(im, (0, 0)); im = big
    px = im.load()
    for q, t in enumerate(new_tiles):
        nn = slots[q]
        for y in range(8):
            for x in range(8): px[(nn % w) * 8 + x, (nn // w) * 8 + y] = t[y][x]
    im.save(p.S['tiles']); open(p.S['meta'], 'wb').write(bytes(meta))
if __name__ == '__main__':
    main(sys.argv[1:])
