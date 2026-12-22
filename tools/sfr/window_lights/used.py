# used.py: which metatiles the map layouts actually place, and who draws a given palette colour.
import sys, os, json, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tslib import Pair, ROOT
from PIL import Image, ImageDraw
LAYOUTS = [l for l in json.load(open(ROOT + 'data/layouts/layouts.json'))['layouts'] if 'id' in l]
_pairs = {}
def pair(prim, sec, frlg):
    k = (prim, sec, frlg)
    if k not in _pairs: _pairs[k] = Pair(prim, sec, frlg)
    return _pairs[k]
def placed():
    """{(prim, sec, frlg): set(metatile ids)}"""
    out = collections.defaultdict(set)
    for l in LAYOUTS:
        k = (l['primary_tileset'], l['secondary_tileset'], l.get('layout_version') == 'frlg')
        for f in ('blockdata_filepath', 'border_filepath'):
            d = open(ROOT + l[f], 'rb').read()
            out[k].update(struct.unpack_from('<H', d, i * 2)[0] & 0x3ff for i in range(len(d) // 2))
    return out
PLACED = placed()
def drawers(owner, pi, idxs):
    """placed metatiles drawing colour(s) idxs of palette pi of tileset `owner` (primary or secondary):
    [(pair key, metatile)]"""
    res = []
    for k, ms in PLACED.items():
        prim, sec, frlg = k
        if owner not in (prim, sec): continue
        p = pair(*k)
        if (owner == prim) != (pi < p.npal): continue
        for m in sorted(ms):
            for v in p.entries(m):
                if v and (v >> 12) == pi and any(c in idxs for row in p.tile(v & 0x3ff) for c in row):
                    res.append((k, m)); break
    return res
def sheet(hits, pi, idxs, out, S=3, cols=24):
    seen = []; done = set()
    for k, m in hits:
        p = pair(*k); key = (k[1] if m >= p.np else k[0], m)
        if key in done: continue
        done.add(key); seen.append((k, m))
    img = Image.new('RGB', (cols * (32 * S + 4), ((len(seen) + cols - 1) // cols) * (16 * S + 12)), 'white'); d = ImageDraw.Draw(img)
    for i, (k, m) in enumerate(seen):
        p = pair(*k); x = (i % cols) * (32 * S + 4); y = (i // cols) * (16 * S + 12)
        img.paste(p.metatile(m).resize((16 * S, 16 * S), Image.NEAREST), (x, y))
        img.paste(p.metatile(m, {(pi, c) for c in idxs}).resize((16 * S, 16 * S), Image.NEAREST), (x + 16 * S, y))
        d.text((x, y + 16 * S), '%03x %s' % (m, '' if m < p.np else k[1].replace('gTileset_', '')[:10]), fill=0)
    img.save(out)
    return seen
if __name__ == '__main__':
    owner, pi, idxs = sys.argv[1], int(sys.argv[2]), [int(x) for x in sys.argv[3].split(',')]
    h = drawers(owner, pi, idxs)
    s = sheet(h, pi, idxs, sys.argv[4] if len(sys.argv) > 4 else '/tmp/night/used.png')
    print(len(s), ' '.join('%x' % m + ('' if m < pair(*k).np else ':' + k[1].replace('gTileset_', '')) for k, m in s))
