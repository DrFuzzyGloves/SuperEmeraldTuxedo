# repalette.py: lights window glass whose colour is shared with walls or water in a palette that
# has no free slot left. The window tiles (those whose glass pixels are only ever seen inside
# windows on the maps) are moved to another palette of the same tileset that has the same frame
# colours and either a lit colour close to the glass or a free slot for it. A tile that something
# else draws with a different palette is copied first (to a tile no metatile uses, or appended).
# Usage: python3 tools/sfr/window_lights/repalette.py [--dry] Tileset:pal:idx[,idx] ...
import sys, os, json, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from auto_glass import analyse, layouts_for
from tslib import Pair, ROOT, readpal, loadtiles
from used import PLACED
from PIL import Image
import pla as plamod
def dist(a, b): return sum(abs(x - y) for x, y in zip(a, b))
def glassy(c):
    r, g, b = c
    return b >= 140 and b >= r + 40 and b >= g - 15
def lit_of(p, pi):
    f = p.S['pals'][pi][:-4] + '.pla'
    return {int(x) for x in open(f) if x.strip() and not x.startswith('#')} if os.path.exists(f) else set()
def run(sec, A, cs, dry):
    l = layouts_for(sec)[0]; frlg = l.get('layout_version') == 'frlg'
    p = Pair(l['primary_tileset'], sec, frlg)
    pairs = {k: Pair(*k) for k in PLACED if k[1] == sec}
    G = {c for c in range(1, 16) if glassy(p.pal[A][c])} | set(cs)
    v, _ = analyse(sec, A, G)
    # window tiles: own tiles whose pixels of the colours cs are all only seen in windows
    winpx = collections.defaultdict(set)      # tile -> {(x, y)} glass pixels only ever seen in windows
    for (key, tx, ty), vv in v.items():
        if key[0] != sec: continue
        c = p.st[key[1]][ty][tx]
        if c in cs and vv[0] and not vv[1]: winpx[key[1]].add((tx, ty))
    tiles = sorted(t for t in winpx if len(winpx[t]) >= 2)
    if not tiles: print(sec, A, cs, 'no window tiles'); return
    # every reference of those tiles, in every metatile of every pair with this secondary
    refs = collections.defaultdict(list)
    for k, q in pairs.items():
        for m in range(q.np, q.np + q.nsec):
            for i, v_ in enumerate(q.entries(m)):
                if v_ and (v_ & 0x3ff) >= q.np and (v_ & 0x3ff) - q.np in tiles:
                    refs[(v_ & 0x3ff) - q.np].append((m, i, v_ >> 12))
    # candidate palettes B
    best = None
    from auto_secondary import used_idx
    def litp(B):
        if B >= p.npal: return lit_of(p, B)
        f = p.P['pals'][B][:-4] + '.pla'
        return {int(x) for x in open(f) if x.strip() and not x.startswith('#')} if os.path.exists(f) else set()
    for B in range(0, 13):
        if B == A or (B >= p.npal and B >= len(p.S['pals'])): continue
        palB = p.pal[B]; litB = litp(B)
        freeB = [f for f in range(1, 16) if f not in used_idx(sec, B) and f not in litB] if B >= p.npal else []
        mapping = {}; cost = 0; newslots = {}; ok = True
        U = sorted({c for t in tiles for row in p.st[t] for c in row if c})
        nonwin = {c for t in tiles for y, row in enumerate(p.st[t]) for x, c in enumerate(row) if c in cs and (x, y) not in winpx[t]}
        for u in nonwin:
            cand = sorted((dist(p.pal[A][u], palB[i]), i) for i in range(1, 16) if i not in litB)
            if cand[0][0] > 30: ok = False; break
            mapping[('n', u)] = cand[0][1]; cost += cand[0][0]
        if not ok: continue
        for u in U:
            col = p.pal[A][u]
            if u in cs:
                cand = sorted((dist(col, palB[i]), i) for i in litB)
                if cand and cand[0][0] <= 60: mapping[u] = cand[0][1]; cost += cand[0][0]
                elif freeB:
                    f = freeB.pop(0); newslots[f] = col; mapping[u] = f
                else: ok = False; break
            else:
                cand = sorted((dist(col, palB[i]), i) for i in range(1, 16) if i not in litB and i not in newslots)
                if cand[0][0] > 30: ok = False; break
                mapping[u] = cand[0][1]; cost += cand[0][0]
        if ok and (best is None or (cost, len(newslots)) < best[0]): best = ((cost, len(newslots)), B, mapping, newslots)
    if not best: print(sec, A, cs, '%d window tiles, no palette fits' % len(tiles)); return
    _, B, mapping, newslots = best
    shared = [t for t in tiles if any(pal != A for _, _, pal in refs[t])]
    print(sec.replace('gTileset_', ''), 'pal %d %s -> pal %d' % (A, cs, B), '%d tiles (%d copied)' % (len(tiles), len(shared)),
          'map', mapping, 'new lit slots', newslots)
    if dry: return
    # free tile slots for copies: tiles no metatile references, then appended ones
    allref = set()
    for k, q in pairs.items():
        for m in range(q.np, q.np + q.nsec):
            allref.update((v_ & 0x3ff) - q.np for v_ in q.entries(m) if v_ and (v_ & 0x3ff) >= q.np)
    im = Image.open(p.S['tiles']); w = im.size[0] // 8
    free = [t for t in range(len(p.st)) if t not in allref and all(c == 0 for row in p.st[t] for c in row)]
    cap = 1024 - p.np; nxt = len(p.st)
    dest = {}
    for t in tiles:
        if t in shared:
            if free: dest[t] = free.pop(0)
            elif nxt < cap: dest[t] = nxt; nxt += 1
            else: print('  no room to copy tile', t); continue
        else: dest[t] = t
    rows = (nxt + w - 1) // w
    if rows * 8 > im.size[1]:
        big = Image.new('P', (im.size[0], rows * 8), 0); big.putpalette(im.getpalette()); big.paste(im, (0, 0)); im = big
    px = im.load()
    for t, n in dest.items():
        for y in range(8):
            for x in range(8):
                c = p.st[t][y][x]
                if c in cs and (x, y) not in winpx[t]: c2 = mapping[('n', c)]
                else: c2 = mapping.get(c, 0) if c else 0
                px[(n % w) * 8 + x, (n // w) * 8 + y] = c2
    im.save(p.S['tiles'])
    b = bytearray(open(p.S['meta'], 'rb').read())
    for t, n in dest.items():
        for m, i, pal in refs[t]:
            if pal != A: continue
            off = ((m - p.np) * 12 + i) * 2
            v_ = struct.unpack_from('<H', b, off)[0]
            struct.pack_into('<H', b, off, (v_ & 0x0c00) | (B << 12) | (n + p.np))
    open(p.S['meta'], 'wb').write(bytes(b))
    if newslots:
        pal = readpal(p.S['pals'][B])
        for f, col in newslots.items(): pal[f] = col
        open(p.S['pals'][B], 'w').write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % c for c in pal))
        plamod.edit(os.path.dirname(os.path.dirname(p.S['pals'][B])), B, set(newslots))
if __name__ == '__main__':
    dry = '--dry' in sys.argv
    for a in sys.argv[1:]:
        if a.startswith('--'): continue
        s, A, cs = a.split(':')
        run('gTileset_' + s, int(A), [int(x) for x in cs.split(',')], dry)
