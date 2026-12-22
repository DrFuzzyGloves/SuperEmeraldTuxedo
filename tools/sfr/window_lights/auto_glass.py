# auto_glass.py: finds window glass on the real maps and repaints only those pixels to a lit colour.
# Every layout that uses the tileset is drawn at pixel level; glass-coloured pixels (of the given
# palette) are grouped into connected areas across the whole map. A small area closed by a frame
# is a window; walls, roofs, water and sky that share the same blues form large or open areas.
# A tile pixel is repainted only if every place a map shows it is window glass, so walls, roofs
# and water keep their colour and their night tint.
import sys, os, json, struct, collections
import numpy as np
from scipy import ndimage
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tslib import Pair, ROOT
from PIL import Image

WINMETA = {}   # (secondary, metatile) -> window glass tile pixels seen in it

def framey(rgb):
    r, g, b = rgb; lum = (r * 3 + g * 6 + b) / 10
    return lum < 120 or (max(r, g, b) - min(r, g, b) < 45 and lum < 220)

def layouts_for(owner):
    L = [l for l in json.load(open(ROOT + 'data/layouts/layouts.json'))['layouts'] if 'id' in l]
    return [l for l in L if owner in (l['primary_tileset'], l['secondary_tileset'])]

def analyse(owner, pal, glass, maxpix=110, maxw=40, maxh=28, frame=0.6, only=None):
    votes = collections.defaultdict(lambda: [0, 0])   # (tilekey, tx, ty) -> [yes, no]
    pairs = {}
    for l in layouts_for(owner):
        if only and l['id'] not in only: continue
        k = (l['primary_tileset'], l['secondary_tileset'], l.get('layout_version') == 'frlg')
        if k not in pairs: pairs[k] = Pair(*k)
        p = pairs[k]
        d = open(ROOT + l['blockdata_filepath'], 'rb').read(); W, H = l['width'], l['height']
        P = np.full((H * 16, W * 16), -1, np.int16); I = np.zeros_like(P); T = np.full_like(P, -1, dtype=np.int32)
        M = np.zeros((H * 16, W * 16), np.int32)
        TX = np.zeros_like(P, dtype=np.int8); TY = np.zeros_like(TX)
        cache = {}
        for y in range(H):
            for x in range(W):
                m = struct.unpack_from('<H', d, (y * W + x) * 2)[0] & 0x3ff
                if m not in cache:
                    e = p.entries(m); cp = np.full((16, 16), -1, np.int16); ci = np.zeros((16, 16), np.int16)
                    ct = np.full((16, 16), -1, np.int32); cx = np.zeros((16, 16), np.int8); cy = np.zeros((16, 16), np.int8)
                    for layer in range(3):
                        for q in range(4):
                            v = e[layer * 4 + q]
                            if not v and layer: continue
                            n = v & 0x3ff; t = p.tile(n)
                            key = n if n < p.np else 100000 + (n - p.np)
                            for yy in range(8):
                                for xx in range(8):
                                    sy = 7 - yy if v & 0x800 else yy; sx = 7 - xx if v & 0x400 else xx
                                    c = t[sy][sx]
                                    if c:
                                        Y, X = (q // 2) * 8 + yy, (q % 2) * 8 + xx
                                        cp[Y, X] = v >> 12; ci[Y, X] = c; ct[Y, X] = key; cx[Y, X] = sx; cy[Y, X] = sy
                    cache[m] = (cp, ci, ct, cx, cy)
                cp, ci, ct, cx, cy = cache[m]
                sl = (slice(y * 16, y * 16 + 16), slice(x * 16, x * 16 + 16))
                P[sl] = cp; I[sl] = ci; T[sl] = ct; TX[sl] = cx; TY[sl] = cy; M[sl] = m
        G = (P == pal) & np.isin(I, list(glass))
        lab, n = ndimage.label(G)
        win = np.zeros(n + 1, bool); big = np.zeros(n + 1, bool)
        objs = ndimage.find_objects(lab)
        sizes = ndimage.sum(np.ones_like(lab), lab, index=np.arange(1, n + 1))
        for i, sl in enumerate(objs, 1):
            h = sl[0].stop - sl[0].start; w = sl[1].stop - sl[1].start
            if sizes[i - 1] > 300: big[i] = True
            if sizes[i - 1] > maxpix or w > maxw or h > maxh: continue
            # what surrounds the area
            y0, y1 = max(0, sl[0].start - 1), min(P.shape[0], sl[0].stop + 1); x0, x1 = max(0, sl[1].start - 1), min(P.shape[1], sl[1].stop + 1)
            sub = lab[y0:y1, x0:x1] == i
            ring = ndimage.binary_dilation(sub) & ~sub
            ys, xs = np.nonzero(ring)
            f = [framey(p.pal[P[y0 + a, x0 + b]][I[y0 + a, x0 + b]]) for a, b in zip(ys, xs) if P[y0 + a, x0 + b] >= 0]
            if f and sum(f) / len(f) >= frame: win[i] = True
        # votes for every visible pixel whose colour is a glass colour (any palette)
        cand = np.isin(I, list(glass)) & (T >= 0)
        ys, xs = np.nonzero(cand)
        sec = k[1]
        for a, b in zip(ys, xs):
            t = int(T[a, b]); key = (None, t) if t < 100000 else (sec, t - 100000)
            ok = P[a, b] == pal and win[lab[a, b]]
            if ok: WINMETA.setdefault((k[1], int(M[a, b])), set()).add((key, int(TX[a, b]), int(TY[a, b])))
            vv = votes[(key, int(TX[a, b]), int(TY[a, b]))]
            vv[0 if ok else 1] += 1
            if len(vv) == 2: vv += [0, 0, 0]
            vv[2 if (P[a, b] == pal and big[lab[a, b]]) else 3] += 1
            if P[a, b] == pal and not ok: vv[4] += 1
    return votes, pairs

def apply(votes, pairs, lit, glass, dry=False, twin=None):
    """glass pixels only ever seen in windows -> lit; with twin, lit pixels only ever seen in
    large wall/roof areas -> twin (an unlit colour that looks the same by day)"""
    any_p = next(iter(pairs.values()))
    by_sheet = collections.defaultdict(list)
    for (key, tx, ty), vv in votes.items():
        yes, no, bg, nbg = (vv + [0, 0])[:4]
        if yes and not no: by_sheet[key[0]].append((key[1], tx, ty, 'L'))
        elif twin is not None and bg and not nbg: by_sheet[key[0]].append((key[1], tx, ty, 'T'))
    total = sum(len(v) for v in by_sheet.values())
    print('pixels to light:', total, {(k or 'primary').replace('gTileset_', ''): len(v) for k, v in by_sheet.items()})
    if dry: return
    for sec, px_ in by_sheet.items():
        p = any_p if sec is None else next(q for kk, q in pairs.items() if kk[1] == sec)
        path = p.P['tiles'] if sec is None else p.S['tiles']
        im = Image.open(path); px = im.load(); w = im.size[0] // 8
        for n, tx, ty, what in px_:
            X, Y = (n % w) * 8 + tx, (n // w) * 8 + ty
            if what == 'L' and px[X, Y] & 15 in glass: px[X, Y] = (px[X, Y] & ~15) | lit
            if what == 'T' and px[X, Y] & 15 == lit: px[X, Y] = (px[X, Y] & ~15) | twin
        im.save(path)
    print('written')

def preview(votes, owner, pal, glass, layout_ids, out):
    pass
