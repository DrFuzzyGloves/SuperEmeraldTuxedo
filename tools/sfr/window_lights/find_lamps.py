# find_lamps.py: finds street lamps (and lanterns) on the outdoor maps by matching the shape and
# colours of known lamp heads, whatever tileset they are drawn from.
import sys, os, json, glob, struct, collections
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tslib import Pair, ROOT
from PIL import Image, ImageDraw
L = {l['id']: l for l in json.load(open(ROOT + 'data/layouts/layouts.json'))['layouts'] if 'id' in l}
_p = {}
def pair(l):
    k = (l['primary_tileset'], l['secondary_tileset'], l.get('layout_version') == 'frlg')
    if k not in _p: _p[k] = Pair(*k)
    return _p[k]
def layer_img(p, m, layers):
    e = p.entries(m); rgb = np.zeros((16, 16, 3), int); mask = np.zeros((16, 16), bool)
    for layer in layers:
        for q in range(4):
            v = e[layer * 4 + q]
            if not v: continue
            t = p.tile(v & 0x3ff); pal = p.pal[v >> 12]
            for y in range(8):
                for x in range(8):
                    c = t[7 - y if v & 0x800 else y][7 - x if v & 0x400 else x]
                    if c:
                        Y, X = (q // 2) * 8 + y, (q % 2) * 8 + x
                        rgb[Y, X] = pal[c]; mask[Y, X] = True
    return rgb, mask
def full(p, m): return layer_img(p, m, (0, 1, 2))[0]
# known lamp heads: (map, x, y) of the head tile
KNOWN = [('RustboroCity', 19, 15), ('JubilifeCity_sinnoh', 47, 11), ('SaffronCity_Frlg', 26, 11),
         ('SaffronCity_Frlg', 8, 19), ('SaffronCity_Frlg', 57, 21), ('GoldenrodCity_hns', 52, 14),
         ('OlivineCity_hns', 24, 44), ('OlivineCity_hns', 18, 11), ('OlivineCity_hns', 20, 11),
         ('EcruteakCity_hns', 16, 21), ('EcruteakCity_hns', 15, 24), ('VioletCity_hns', 12, 42),
         ('LilycoveCity', 61, 33), ('NationalPark_Normal_hns', 3, 12), ('NationalPark_Normal_hns', 11, 20)]
def mt_at(l, x, y):
    d = open(ROOT + l['blockdata_filepath'], 'rb').read(); return struct.unpack_from('<H', d, (y * l['width'] + x) * 2)[0] & 0x3ff
templates = []
for n, x, y in KNOWN:
    j = json.load(open(ROOT + 'data/maps/%s/map.json' % n)); l = L[j['layout']]; p = pair(l)
    m = mt_at(l, x, y)
    rgb = full(p, m)
    flat = rgb.reshape(-1, 3); vals, cnt = np.unique(flat, axis=0, return_counts=True)
    # ground = the colours of the plain ground tile next to it
    g = full(p, mt_at(l, x - 1, y)); gset = {tuple(c) for c in g.reshape(-1, 3)}
    mask = np.array([[tuple(rgb[yy, xx]) not in gset for xx in range(16)] for yy in range(16)])
    templates.append((n + '@%d,%d' % (x, y), m, rgb, mask))
def score(img, t):
    _, _, rgb, mask = t
    d = np.abs(img - rgb).sum(2)
    return (d[mask] < 40).mean() if mask.sum() >= 12 else 0
if __name__ == '__main__':
    hits = collections.defaultdict(list); seen = {}
    for mj in sorted(glob.glob(ROOT + 'data/maps/*/map.json')):
        j = json.load(open(mj))
        if j.get('map_type') not in ('MAP_TYPE_TOWN', 'MAP_TYPE_CITY', 'MAP_TYPE_ROUTE', 'MAP_TYPE_OCEAN_ROUTE'): continue
        l = L.get(j.get('layout'))
        if not l: continue
        p = pair(l); d = open(ROOT + l['blockdata_filepath'], 'rb').read(); W, H = l['width'], l['height']
        for y in range(H):
            for x in range(W):
                m = struct.unpack_from('<H', d, (y * W + x) * 2)[0] & 0x3ff
                key = (l['secondary_tileset'] if m >= p.np else l['primary_tileset'], m)
                if key not in seen:
                    img = full(p, m)
                    seen[key] = max((score(img, t), t[0]) for t in templates)
                s, tn = seen[key]
                if s >= 0.85: hits[j['name']].append((x, y, hex(m), round(s, 2), tn))
    json.dump(hits, open('/tmp/lamps.json', 'w'), indent=0)
    for n, h in sorted(hits.items()): print(n, len(h), h[:6])
