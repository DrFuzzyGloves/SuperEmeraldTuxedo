# cand.py MAP... : night render of each map with unlit glass-like colours painted magenta and
# already-lit colours painted green, plus the list of candidates, for review.
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from night import *
def glassy(c):
    r, g, b = c
    return b >= 150 and b >= r + 25 and b >= g - 10
def run(name):
    j, l = layout_of(name)
    p = Pair(l['primary_tileset'], l['secondary_tileset'], l.get('layout_version') == 'frlg')
    lit = []
    for i in range(16):
        src = p.P['pals'] if i < p.npal else p.S['pals']
        lit.append(pla(src[i]) if i < len(src) else set())
    d = open(ROOT + l['blockdata_filepath'], 'rb').read(); W, H = l['width'], l['height']
    used = set()
    for i in range(W * H):
        m = struct.unpack_from('<H', d, i * 2)[0] & 0x3ff
        e = p.entries(m)
        for v in e:
            if v & 0x3ff == 0 and v == 0: continue
            t = p.tile(v & 0x3ff); pi = v >> 12
            for row in t:
                for c in row:
                    if c: used.add((pi, c))
    cand = sorted(k for k in used if glassy(p.pal[k[0]][k[1]]) and k[1] not in lit[k[0]])
    litu = sorted(k for k in used if k[1] in lit[k[0]])
    day = p.pal
    np_ = [[night_color(c, k in lit[i]) for k, c in enumerate(pal)] for i, pal in enumerate(day)]
    for (pi, c) in cand: np_[pi][c] = (255, 0, 255)
    for (pi, c) in litu: np_[pi][c] = (0, 255, 0) if False else np_[pi][c]
    p.pal = np_
    img = Image.new('RGB', (W * 16, H * 16)); cache = {}
    for y in range(H):
        for x in range(W):
            m = struct.unpack_from('<H', d, (y * W + x) * 2)[0] & 0x3ff
            if m not in cache: cache[m] = p.metatile(m)
            img.paste(cache[m], (x * 16, y * 16))
    print(name, l['secondary_tileset'], 'lit:', litu, 'cand:', [(a, b, day[a][b]) for a, b in cand])
    return img
if __name__ == '__main__':
    os.makedirs('/tmp/cand', exist_ok=True)
    for n in sys.argv[1:]:
        run(n).save('/tmp/cand/%s.png' % n)
