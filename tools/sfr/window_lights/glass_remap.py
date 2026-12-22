# glass_remap.py: repaint the glass of chosen window metatiles to the palette's lit colour.
# Used where the glass blues of a shared primary palette are also water, roofs or walls and the
# palette has no free slot: only the window tiles change (a tile that something else also draws
# is first copied to a free tile), so the facade keeps its night tint and only the glass glows.
import sys, os, json, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tslib import Pair, ROOT
from PIL import Image

def run(P, frlg, pal, MAP, WINDOWS, FREE, dry=False):
    L = json.load(open(ROOT + 'data/layouts/layouts.json'))['layouts']
    SECS = sorted({l['secondary_tileset'] for l in L if l.get('primary_tileset') == P})
    pairs = {s: Pair(P, s, frlg) for s in SECS}
    prim_w = set(WINDOWS.get(None, []))
    glass_tile = lambda p, n: any(c in MAP for row in p.tile(n) for c in row)
    wins = lambda s: prim_w | set(WINDOWS.get(s.replace('gTileset_', ''), []))
    todo = set()
    for s, p in pairs.items():
        for m in wins(s):
            if m >= p.np and s.replace('gTileset_', '') not in WINDOWS: continue
            for v in p.entries(m):
                if v and (v >> 12) == pal and glass_tile(p, v & 0x3ff):
                    n = v & 0x3ff; todo.add((None, n) if n < p.np else (s, n - p.np))
    from used import PLACED
    bad = []
    for s, p in pairs.items():
        ms = wins(s)
        placed = PLACED.get((P, s, frlg), set())
        for m in sorted(placed):
            for v in p.entries(m):
                if not v: continue
                n = v & 0x3ff; k = (None, n) if n < p.np else (s, n - p.np)
                if k in todo and (m not in ms or (v >> 12) != pal): bad.append((s, m, k))
    # a glass tile that another placed metatile also draws is copied: primary tiles to a free
    # primary tile, secondary tiles to new tiles appended to the secondary sheet
    clone = {}; grow = {}
    for s_, m, k in bad:
        if k in clone: continue
        if k[0] is None:
            clone[k] = (None, FREE[len(clone)])
        else:
            p = pairs[k[0]]; base = len(p.st) + grow.get(k[0], 0)
            if base >= 512: raise SystemExit('no room in %s' % k[0])
            grow[k[0]] = grow.get(k[0], 0) + 1; clone[k] = (k[0], base)
    print(P, 'pal', pal, len(todo), 'tiles,', len(bad), 'shared uses ->', len(clone), 'copied', {k[1]: v[1] for k, v in clone.items()})
    if dry: return
    anyp = next(iter(pairs.values()))
    imgs = {}
    def img(k):
        path = anyp.P['tiles'] if k[0] is None else pairs[k[0]].S['tiles']
        if path not in imgs: imgs[path] = Image.open(path)
        return imgs[path]
    for sec, extra in grow.items():
        path = pairs[sec].S['tiles']; im = img((sec, 0)); w = im.size[0] // 8
        need = len(pairs[sec].st) + extra; rows = (need + w - 1) // w
        if rows * 8 > im.size[1]:
            big = Image.new('P', (im.size[0], rows * 8), 0); big.putpalette(im.getpalette()); big.paste(im, (0, 0))
            imgs[path] = big
    for o, n in clone.items():
        im = img(o); px = im.load(); w = im.size[0] // 8
        im2 = img(n); px2 = im2.load()
        for y in range(8):
            for x in range(8):
                px2[(n[1] % w) * 8 + x, (n[1] // w) * 8 + y] = px[(o[1] % w) * 8 + x, (o[1] // w) * 8 + y]
        todo.discard(o); todo.add(n)
    def repoint(path, ids, base, sec, np_):
        b = bytearray(open(path, 'rb').read())
        for m in ids:
            i = m - base
            for k in range(12):
                v = struct.unpack_from('<H', b, (i * 12 + k) * 2)[0]
                if not v or (v >> 12) != pal: continue
                n = v & 0x3ff; key = (None, n) if n < np_ else (sec, n - np_)
                if key in clone:
                    t = clone[key][1] + (0 if clone[key][0] is None else np_)
                    struct.pack_into('<H', b, (i * 12 + k) * 2, (v & ~0x3ff) | t)
        open(path, 'wb').write(bytes(b))
    if clone:
        anyp0 = anyp
        repoint(anyp.P['meta'], prim_w, 0, None, anyp.np)
        for s, p in pairs.items():
            if s.replace('gTileset_', '') in WINDOWS: repoint(p.S['meta'], WINDOWS[s.replace('gTileset_', '')], p.np, s, p.np)
    for k in todo:
        im = img(k); px = im.load(); w = im.size[0] // 8; n = k[1]
        for y in range(8):
            for x in range(8):
                X, Y = (n % w) * 8 + x, (n // w) * 8 + y
                if px[X, Y] & 15 in MAP: px[X, Y] = (px[X, Y] & ~15) | MAP[px[X, Y] & 15]
    for path, im in imgs.items(): im.save(path)
    print('written', len(imgs), 'tile sheets')
