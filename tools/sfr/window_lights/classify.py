# classify.py: tells window glass from water/sky/ice by looking at what surrounds the glass pixels
# inside the metatile (window glass sits in a dark or grey frame; water meets sand, grass or rock)
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from used import pair, PLACED, LAYOUTS, drawers, sheet
from PIL import Image, ImageDraw
WATER_MB = {16,17,18,19,20,21,22,23,24,25,26,32,34,38,39,42,44,45,80,81,82,83,108,109,112,113,114,115,122,123,124,125,241,242}
def grid(p, m):
    e = p.entries(m); g = [[None] * 16 for _ in range(16)]
    for layer in range(3):
        for k in range(4):
            v = e[layer * 4 + k]
            if not v and layer: continue
            t = p.tile(v & 0x3ff); pi = v >> 12
            for y in range(8):
                for x in range(8):
                    c = t[7 - y if v & 0x800 else y][7 - x if v & 0x400 else x]
                    if c: g[(k // 2) * 8 + y][(k % 2) * 8 + x] = (pi, c)
    return g
def behavior(p, m):
    path = p.P['attr'] if m < p.np else p.S['attr']; i = m if m < p.np else m - p.np
    b = open(path, 'rb').read(); sz = 4 if p.frlg else 2
    if (i + 1) * sz > len(b): return 0
    v = struct.unpack_from('<I' if sz == 4 else '<H', b, i * sz)[0]
    return v & (0x1ff if sz == 4 else 0xff)
def framey(rgb):
    r, g, b = rgb; lum = (r * 3 + g * 6 + b) / 10
    if lum < 110: return True
    return max(r, g, b) - min(r, g, b) < 40 and lum < 215
def is_window(p, m, pi, glass):
    if not p.frlg and behavior(p, m) in WATER_MB: return False, 'water mb'
    g = grid(p, m)
    G = {(x, y) for y in range(16) for x in range(16) if g[y][x] and g[y][x][0] == pi and g[y][x][1] in glass}
    if not G: return False, 'none'
    if len(G) > 150: return False, 'big %d' % len(G)
    nb = []
    for x, y in G:
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            X, Y = x + dx, y + dy
            if 0 <= X < 16 and 0 <= Y < 16 and (X, Y) not in G and g[Y][X]:
                nb.append(p.pal[g[Y][X][0]][g[Y][X][1]])
    if not nb: return False, 'edge'
    f = sum(framey(c) for c in nb) / len(nb)
    return f >= 0.75, '%.2f' % f
if __name__ == '__main__':
    owner, pi, glass = sys.argv[1], int(sys.argv[2]), [int(x) for x in sys.argv[3].split(',')]
    h = drawers(owner, pi, glass)
    yes = [(k, m) for k, m in h if is_window(pair(*k), m, pi, glass)[0]]
    no = [(k, m) for k, m in h if not is_window(pair(*k), m, pi, glass)[0]]
    sy = sheet(yes, pi, glass, '/tmp/night/cls_yes.png'); sn = sheet(no, pi, glass, '/tmp/night/cls_no.png')
    print('windows', len(sy), 'other', len(sn))
