# unlight.py MAP METATILE[,..] [--dry] : turns off the night light of the given metatiles of a map's
# secondary tileset, where a lit colour is not glass (stone, emblems, water...). The tiles of those
# metatiles that draw a lit colour are copied, the copy draws the closest unlit colour of the same
# palette instead, and only these metatiles point to the copies, so real windows keep their light.
# Primary metatiles are reported, not changed. MAXD (default 24) caps the colour distance;
# QUADS (e.g. 23) limits the change to some 8x8 quarters of the metatiles.
import sys, os, json, struct, re, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tslib import Pair, ROOT
from night import pla
from PIL import Image

def lights_of(p):
    out = {}
    for pi in range(16):
        src = p.P['pals'] if pi < p.npal else p.S['pals']
        out[pi] = pla(src[pi]) if pi < len(src) else set()
    return out

def nearest_unlit(pal, lit, c):
    r, g, b = pal[c]
    best = min((k for k in range(1, 16) if k not in lit and k != c),
               key=lambda k: (pal[k][0] - r) ** 2 + (pal[k][1] - g) ** 2 + (pal[k][2] - b) ** 2)
    return best, sum((pal[best][i] - pal[c][i]) ** 2 for i in range(3)) ** 0.5

def main(a):
    dry = '--dry' in a; a = [x for x in a if x != '--dry']
    maxd = float(os.environ.get('MAXD', 24))  # farther unlit colours would change the day look
    quads = [int(q) for q in os.environ.get('QUADS', '0123')]  # 8x8 quarters to change: 0 1 / 2 3
    name = a[0]; mets = [int(x, 16) for x in a[1].split(',')]
    j = json.load(open(ROOT + 'data/maps/%s/map.json' % name))
    L = {l['id']: l for l in json.load(open(ROOT + 'data/layouts/layouts.json'))['layouts'] if 'id' in l}
    l = L[j['layout']]; p = Pair(l['primary_tileset'], l['secondary_tileset'], l.get('layout_version') == 'frlg')
    lights = lights_of(p)
    prim = [m for m in mets if m < p.np]; sec = [m for m in mets if m >= p.np]
    if prim: print('primary, not changed:', [hex(m) for m in prim])
    meta = bytearray(open(p.S['meta'], 'rb').read())
    im = Image.open(p.S['tiles']); w = im.size[0] // 8; ntiles = len(p.st)
    anim = set()
    for f in [ROOT + 'src/tileset_anims.c'] + glob.glob(ROOT + 'src/data/tilesets/*/tileset_anims.h'):
        for n in re.findall(r'TILE_OFFSET_4BPP\(NUM_TILES_IN_PRIMARY(?:_FRLG)? \+ (\d+)\)', open(f).read()):
            anim.update(range(int(n), int(n) + 32))
    ref = set()
    for mm in range(p.np, p.np + p.nsec):
        for vv in p.entries(mm):
            if vv and (vv & 0x3ff) >= p.np: ref.add((vv & 0x3ff) - p.np)
    maxsec = 1024 - p.np
    slots = list(range(ntiles, maxsec)) + [t for t in range(1, ntiles) if t not in ref and t not in anim]
    made = {}; new_tiles = []; changed = 0; maps = {}
    for m in sec:
        i = m - p.np
        for k in range(12):
            v = struct.unpack_from('<H', meta, (i * 12 + k) * 2)[0]
            if not v or k % 4 not in quads: continue
            pi = v >> 12; lit = lights[pi]
            n = v & 0x3ff; t = p.tile(n)
            tr = {c: nearest_unlit(p.pal[pi], lit, c) for c in {c for row in t for c in row if c in lit}}
            tr = {c: v for c, v in tr.items() if v[1] <= maxd}
            if not tr: continue
            if (n, pi) not in made:
                maps.update({(pi, c): v for c, v in tr.items()})
                if len(new_tiles) >= len(slots): sys.exit('no room for new tiles')
                made[(n, pi)] = slots[len(new_tiles)]
                new_tiles.append([[tr[c][0] if c in tr else c for c in row] for row in t])
            struct.pack_into('<H', meta, (i * 12 + k) * 2, (v & 0xfc00) | (p.np + made[(n, pi)]))
            changed += 1
    print(name, 'entries', changed, 'new tiles', len(new_tiles),
          'colours', {'%d:%d' % k: '%d d%.0f' % v for k, v in maps.items()})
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
