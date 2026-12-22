# night.py MAPNAME [out_prefix] : renders a map layout as it looks by day and by night
# (night = TimeMixPalettes with TINT_NIGHT; colours flagged in the .pla sidecars blend three quarters
# to the window-light colour), so every exterior can be reviewed without the emulator.
import sys, os, json, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tslib import Pair, ROOT
from PIL import Image

LIGHT = (248, 224, 120)
def q5(c): return tuple((v >> 3) for v in c)
def night_color(c, lit):
    r, g, b = q5(c)
    if lit:
        L = q5(LIGHT)
        r, g, b = r + (((L[0] - r) * 24) >> 5), g + (((L[1] - g) * 24) >> 5), b + (((L[2] - b) * 24) >> 5)
    else:
        r = min(31, (r * 116) >> 8); g = min(31, (g * 116) >> 8); b = min(31, (b * 157) >> 8)
    return (r << 3, g << 3, b << 3)

def pla(path):
    p = path[:-4] + '.pla'
    if not os.path.exists(p): return set()
    return {int(l) for l in open(p) if l.strip() and not l.startswith('#')}

def layout_of(name):
    j = json.load(open(ROOT + 'data/maps/%s/map.json' % name))
    L = {l['id']: l for l in json.load(open(ROOT + 'data/layouts/layouts.json'))['layouts'] if 'id' in l}
    return j, L[j['layout']]

def render(name, scale=1):
    j, l = layout_of(name)
    p = Pair(l['primary_tileset'], l['secondary_tileset'], l.get('layout_version') == 'frlg')
    lit = []
    for i in range(16):
        src = p.P['pals'] if i < p.npal else p.S['pals']
        lit.append(pla(src[i]) if i < len(src) else set())
    day = p.pal
    nightp = [[night_color(c, k in lit[i]) for k, c in enumerate(pal)] for i, pal in enumerate(day)]
    d = open(ROOT + l['blockdata_filepath'], 'rb').read(); W, H = l['width'], l['height']
    cache = {}
    out = []
    for pals in (day, nightp):
        p.pal = pals; cache.clear()
        img = Image.new('RGB', (W * 16, H * 16))
        for y in range(H):
            for x in range(W):
                m = struct.unpack_from('<H', d, (y * W + x) * 2)[0] & 0x3ff
                if m not in cache: cache[m] = p.metatile(m)
                img.paste(cache[m], (x * 16, y * 16))
        out.append(img)
    p.pal = day
    return out, j, l

if __name__ == '__main__':
    (dimg, nimg), j, l = render(sys.argv[1])
    pre = sys.argv[2] if len(sys.argv) > 2 else '/tmp/night/' + sys.argv[1]
    os.makedirs(os.path.dirname(pre), exist_ok=True)
    dimg.save(pre + '_day.png'); nimg.save(pre + '_night.png')

def probe(name, pts):
    """(pal, colour index, rgb) of the visible pixel at each map pixel (x, y)."""
    j, l = layout_of(name)
    p = Pair(l['primary_tileset'], l['secondary_tileset'], l.get('layout_version') == 'frlg')
    d = open(ROOT + l['blockdata_filepath'], 'rb').read(); W = l['width']
    res = []
    for X, Y in pts:
        m = struct.unpack_from('<H', d, ((Y // 16) * W + X // 16) * 2)[0] & 0x3ff
        e = p.entries(m); k = ((Y % 16) // 8) * 2 + (X % 16) // 8; hit = None
        for layer in range(3):
            v = e[layer * 4 + k]; t = p.tile(v & 0x3ff)
            yy, xx = Y % 8, X % 8
            c = t[7 - yy if v & 0x800 else yy][7 - xx if v & 0x400 else xx]
            if c: hit = (v >> 12, c, p.pal[v >> 12][c], hex(m))
        res.append(hit)
    return res
