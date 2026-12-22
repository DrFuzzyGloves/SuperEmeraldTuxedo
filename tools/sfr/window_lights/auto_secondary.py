# auto_secondary.py: lights the window glass of the outdoor secondary tilesets' own palettes.
# For each glass-like colour (from auto_glass's map analysis):
#  - shown only inside windows on every map -> marked as a light in the palette's .pla;
#  - shown in windows and also elsewhere (walls, water...) -> copied to a free slot of the same
#    palette, the copy is the light, and only the window pixels are repainted to it.
# Johto tilesets are left as they are (they are the reference).
# Usage: python3 tools/sfr/window_lights/auto_secondary.py [--dry] [Tileset ...]
import sys, os, json, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from auto_glass import analyse, layouts_for
from tslib import Pair, ROOT, readpal
from used import PLACED
from PIL import Image
import pla as plamod
KW = {}            # extra analyse() limits (big windows pass)
MIN = 12
MAX = 3000        # more 'window' pixels than this is snow, panels or water, not windows
SKIP = {'gTileset_Facility', 'gTileset_Shop', 'gTileset_DepartmentStore', 'gTileset_Cave', 'gTileset_Cave_Sinnoh',
        'gTileset_BattleFrontierOutsideEast', 'gTileset_BattleFrontierOutsideWest', 'gTileset_VeilstoneDepartmentStore_Sinnoh',
        'gTileset_BerryForest', 'gTileset_Snowpoint_Sinnoh', 'gTileset_ViridianForest', 'gTileset_IndigoPlateau_Hns'}
def glassy(c):
    r, g, b = c
    return b >= 140 and b >= r + 40 and b >= g - 15
def outdoor_secondaries():
    L = {l['id']: l for l in json.load(open(ROOT + 'data/layouts/layouts.json'))['layouts'] if 'id' in l}
    import glob
    out = set()
    for mj in glob.glob(ROOT + 'data/maps/*/map.json'):
        j = json.load(open(mj))
        if j.get('map_type') not in ('MAP_TYPE_TOWN', 'MAP_TYPE_CITY', 'MAP_TYPE_ROUTE', 'MAP_TYPE_OCEAN_ROUTE'): continue
        l = L.get(j.get('layout'))
        if l and 'Johto' not in l['primary_tileset']: out.add(l['secondary_tileset'])
    return sorted(out)
def used_idx(sec, pi):
    used = set()
    for (prim, s, fr), ms in PLACED.items():
        if s != sec: continue
        p = Pair(prim, s, fr)
        for m in ms:
            for v in p.entries(m):
                if v and (v >> 12) == pi:
                    for row in p.tile(v & 0x3ff): used.update(row)
    return used
def merge_slot(sec, pi, p, protect, dry, maxd=48):
    """Frees a slot of a full palette by folding a colour into its nearest twin (at most a small
    step in RGB) on this tileset's own tiles; only tiles that are never drawn with another palette
    are touched. Returns the freed index or None."""
    tiles_pal = collections.defaultdict(set)   # (is_sec, tile) -> palettes drawing it
    for (prim, s_, fr), ms in PLACED.items():
        if s_ != sec: continue
        q = Pair(prim, s_, fr)
        for m in ms:
            for v in q.entries(m):
                if v: n = v & 0x3ff; tiles_pal[(n >= q.np, n - q.np if n >= q.np else n)].add(v >> 12)
    used = used_idx(sec, pi)
    pal = p.pal[pi]
    cands = []
    for b in sorted(used - protect - {0}):
        for a in sorted(used - {0, b} - protect):
            dist = sum(abs(x - y) for x, y in zip(pal[a], pal[b]))
            if dist <= maxd: cands.append((dist, b, a))
    for dist, b, a in sorted(cands):
        bad = False; touch = []
        for (is_sec, n), pals in tiles_pal.items():
            if pi not in pals: continue
            t = p.st[n] if is_sec else p.pt[n]
            if not any(c == b for row in t for c in row): continue
            if not is_sec or pals != {pi}: bad = True; break
            touch.append(n)
        if bad: continue
        if not dry:
            im = Image.open(p.S['tiles']); px = im.load(); w = im.size[0] // 8
            for n in touch:
                for y in range(8):
                    for x in range(8):
                        X, Y = (n % w) * 8 + x, (n // w) * 8 + y
                        if px[X, Y] & 15 == b: px[X, Y] = (px[X, Y] & ~15) | a
            im.save(p.S['tiles'])
            p.st = __import__('tslib').loadtiles(p.S['tiles'])
        return b, a, dist
    return None

def run(sec, dry, extra=None):
    """extra: {pal: {idx}} colours to treat as window glass too (dark panes)"""
    ls = layouts_for(sec)
    l = ls[0]; p = Pair(l['primary_tileset'], sec, l.get('layout_version') == 'frlg')
    d = os.path.dirname(p.S['pals'][0])[:-len('/palettes')] if p.S['pals'] else None
    log = []
    for pi in range(p.npal, 13):
        if pi >= len(p.S['pals']): continue
        if p.frlg and pi == 7: continue   # FRLG palette 7 = Poke Center/Mart roofs, its 'windows' are roof grids
        plaf = p.S['pals'][pi][:-4] + '.pla'
        lit = {int(x) for x in open(plaf) if x.strip() and not x.startswith('#')} if os.path.exists(plaf) else set()
        G = {c for c in range(1, 16) if glassy(p.pal[pi][c])}
        if extra is not None:
            if pi not in extra: continue
            G = set(extra[pi])
        if not G - lit: continue
        v, pairs = analyse(sec, pi, G, **KW)
        agg = collections.defaultdict(lambda: [0, 0]); pix = collections.defaultdict(list)
        for (key, tx, ty), vv in v.items():
            if key[0] != sec: continue          # only this tileset's own tiles are repainted
            c = p.st[key[1]][ty][tx] if key[1] < len(p.st) else 0
            if c not in G: continue
            agg[c][0] += vv[0]; agg[c][1] += vv[4]
            if vv[0] and not vv[1]: pix[c].append((key[1], tx, ty))
        # colours of the palette's primary-tile uses count too (their pixels are not repainted)
        for (key, tx, ty), vv in v.items():
            if key[0] is None:
                c = p.pt[key[1]][ty][tx] if key[1] < len(p.pt) else 0
                if c in G: agg[c][0] += vv[0]; agg[c][1] += vv[4]
        free = [f for f in range(1, 16) if f not in used_idx(sec, pi) and f not in lit]
        add = set(); paledit = {}; repaint = {}; folded = set()
        for c in sorted(G - lit):
            y, n = agg[c]
            if y < MIN or y > MAX: continue
            if n == 0: add.add(c); log.append('%d:%d light (%d px)' % (pi, c, y))
            elif pix[c] and not free and n > 0:
                r = merge_slot(sec, pi, p, G | lit | set(paledit) | add | folded, dry) \
                    or merge_slot(sec, pi, p, G | lit | set(paledit) | add | folded, dry, 64)
                if r:
                    folded |= {r[0], r[1]}; free.append(r[0]); log.append('%d: folded %d into %d (dRGB %d) to free a slot' % (pi, r[0], r[1], r[2]))
            if n and pix[c] and free and c not in add:
                f = free.pop(0); paledit[f] = p.pal[pi][c]; add.add(f); repaint[c] = (f, pix[c])
                log.append('%d:%d -> copy in %d (%d window px, %d other)' % (pi, c, f, y, n))
            elif n:
                # last resort: the window pixels take an existing light of the same palette
                L = [k for k in sorted(lit | add) if k in paledit or (p.pal[pi][k][2] >= p.pal[pi][k][0] + 40)]
                if pix[c] and L:
                    best = min(L, key=lambda k: sum(abs(a - b) for a, b in zip(paledit.get(k, p.pal[pi][k]), p.pal[pi][c])))
                    repaint[c] = (best, pix[c])
                    log.append('%d:%d -> window pixels to existing light %d (%d window px, %d other)' % (pi, c, best, y, n))
                else:
                    log.append('%d:%d mixed %d/%d, no free slot' % (pi, c, y, n))
        if dry or not (add or repaint): continue
        if paledit:
            pal = readpal(p.S['pals'][pi])
            for f, rgb in paledit.items(): pal[f] = rgb
            open(p.S['pals'][pi], 'w').write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % c for c in pal))
        if repaint:
            im = Image.open(p.S['tiles']); px = im.load(); w = im.size[0] // 8
            for c, (f, lst) in repaint.items():
                for n, tx, ty in lst:
                    X, Y = (n % w) * 8 + tx, (n // w) * 8 + ty
                    if px[X, Y] & 15 == c: px[X, Y] = (px[X, Y] & ~15) | f
            im.save(p.S['tiles'])
        plamod.edit(os.path.dirname(os.path.dirname(p.S['pals'][pi])), pi, add)
    print(sec.replace('gTileset_', ''), '; '.join(log) or '-')
if __name__ == '__main__':
    dry = '--dry' in sys.argv
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if args and ':' in args[0]:
        # Tileset:pal:idx[,idx] -> dark window panes given by hand
        for a in args:
            t, pi, cs = a.split(':'); run('gTileset_' + t, dry, {int(pi): [int(c) for c in cs.split(',')]})
        sys.exit(0)
    secs = args or outdoor_secondaries()
    for s in secs:
        if s not in SKIP: run(s, dry)
