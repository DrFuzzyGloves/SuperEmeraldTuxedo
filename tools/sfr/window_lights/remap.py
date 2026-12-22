# remap.py helpers: repaint colour indices inside the tiles of chosen (window) metatiles only.
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tslib import Pair, ROOT
from PIL import Image

def tiles_of(p, ms, pi):
    """{(is_secondary, tile index)} drawn with palette pi by the metatiles ms"""
    out = set()
    for m in ms:
        for v in p.entries(m):
            if v and (v >> 12) == pi:
                n = v & 0x3ff
                out.add((n >= p.np, n - p.np if n >= p.np else n))
    return out

def users(p, tiles, pi_any=True):
    """metatiles (primary+secondary of the pair) that reference any of the tiles"""
    res = {}
    for m in list(range(len(p.pm) // 24)) + list(range(p.np, p.np + p.nsec)):
        for v in p.entries(m):
            if not v: continue
            n = v & 0x3ff; k = (n >= p.np, n - p.np if n >= p.np else n)
            if k in tiles: res.setdefault(k, set()).add((m, v >> 12))
    return res

def apply(p, ms, pi, mapping, check_secs=()):
    """Repaint mapping {old: new} in the tiles of metatiles ms that use palette pi. Returns conflicts:
    tiles also used by metatiles outside ms (in this pair or in check_secs pairs sharing the primary)."""
    T = tiles_of(p, ms, pi)
    conf = {k: u for k, u in users(p, T).items() if any(m not in ms for m, _ in u)}
    imgs = {False: Image.open(p.P['tiles']), True: Image.open(p.S['tiles'])}
    for sec, n in T:
        im = imgs[sec]; px = im.load(); w = im.size[0] // 8
        if n >= w * (im.size[1] // 8): continue
        for y in range(8):
            for x in range(8):
                X, Y = (n % w) * 8 + x, (n // w) * 8 + y
                c = px[X, Y] & 15
                if c in mapping: px[X, Y] = (px[X, Y] & ~15) | mapping[c]
    return imgs, conf
