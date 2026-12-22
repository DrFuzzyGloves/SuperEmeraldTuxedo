# auto_clone.py SECONDARY PAL [--dry]: lights window glass of a palette that has no light and no
# free slot. The windows found on the maps (auto_glass) get their own copies of the tiles: in the
# copy the glass pixels are repainted, and the tile is drawn with another palette of the same
# tilesets whose other colours are identical and which has a lit glass colour. Only the window
# metatiles point to the copies.
import sys, os, json, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import auto_glass
from auto_glass import analyse, layouts_for
from tslib import Pair, ROOT
from PIL import Image
import re, glob
def glassy(c):
    r, g, b = c; return b >= 140 and b >= r + 40 and b >= g - 15
def lights(p, q):
    src = p.P['pals'] if q < p.npal else p.S['pals']
    f = src[q][:-4] + '.pla' if q < len(src) else ''
    return {int(x) for x in open(f) if x.strip() and not x.startswith('#')} if os.path.exists(f) else set()
def run(sec, pi, dry):
    l = layouts_for(sec)[0]; p = Pair(l['primary_tileset'], sec, l.get('layout_version') == 'frlg')
    G = {c for c in range(1, 16) if glassy(p.pal[pi][c])}
    auto_glass.WINMETA.clear()
    analyse(sec, pi, G)
    win = {m: px for (s_, m), px in auto_glass.WINMETA.items() if s_ == sec and m >= p.np}
    # candidate palettes with a lit glass colour
    cands = []
    for q in range(13):
        if q == pi: continue
        L = [k for k in lights(p, q) if glassy(p.pal[q][k])]
        if L: cands.append((q, L))
    meta = bytearray(open(p.S['meta'], 'rb').read())
    # room
    anim = set()
    for f in [ROOT + 'src/tileset_anims.c'] + glob.glob(ROOT + 'src/data/tilesets/*/tileset_anims.h'):
        for n in re.findall(r'TILE_OFFSET_4BPP\(NUM_TILES_IN_PRIMARY(?:_FRLG)? \+ (\d+)\)', open(f).read()):
            anim.update(range(int(n), int(n) + 32))
    ref = set()
    for mm in range(p.np, p.np + p.nsec):
        for vv in p.entries(mm):
            if vv and (vv & 0x3ff) >= p.np: ref.add((vv & 0x3ff) - p.np)
    maxsec = 1024 - p.np
    slots = list(range(len(p.st), maxsec)) + [t for t in range(1, len(p.st)) if t not in ref and t not in anim]
    made = {}; new = []; n_ent = 0; skip = collections.Counter()
    for m, pxs in sorted(win.items()):
        i = m - p.np
        for k in range(12):
            v = struct.unpack_from('<H', meta, (i * 12 + k) * 2)[0]
            if not v or (v >> 12) != pi: continue
            n = v & 0x3ff; key = (None, n) if n < p.np else (sec, n - p.np)
            wp = {(tx, ty) for kk, tx, ty in pxs if kk == key}
            if not wp: continue
            t = p.tile(n); cols = {c for row in t for c in row if c}
            other = {c for (yy, row) in enumerate(t) for (xx, c) in enumerate(row) if c and (xx, yy) not in wp}
            best = None; TOL = int(os.environ.get("TOL", 30))
            near = lambda q, c: min(range(1, 16), key=lambda j: sum(abs(a - b) for a, b in zip(p.pal[q][j], p.pal[pi][c])))
            dist = lambda q, c: sum(abs(a - b) for a, b in zip(p.pal[q][near(q, c)], p.pal[pi][c]))
            scored = []
            for q, L in cands:
                worst = max([dist(q, c) for c in other] or [0])
                if worst <= TOL: scored.append((worst, q, L))
            if scored:
                _, q, L = min(scored); best = (q, L)
            if not best: skip['no palette'] += 1; continue
            q, L = best
            ck = (n, q, tuple(sorted(wp)))
            if ck not in made:
                if len(new) >= len(slots): skip['no room'] += 1; continue
                nt = []
                for yy, row in enumerate(t):
                    r2 = []
                    for xx, c in enumerate(row):
                        if (xx, yy) in wp:
                            c = min(L, key=lambda li: sum(abs(a - b) for a, b in zip(p.pal[q][li], p.pal[pi][c])))
                        elif c:
                            c = near(q, c)
                        r2.append(c)
                    nt.append(r2)
                made[ck] = slots[len(new)]; new.append(nt)
            struct.pack_into('<H', meta, (i * 12 + k) * 2, (v & 0x0c00) | (q << 12) | (p.np + made[ck]))
            n_ent += 1
    print(sec.replace('gTileset_', ''), 'pal', pi, 'window metatiles', len(win), 'entries', n_ent, 'new tiles', len(new), dict(skip), 'palettes', [c[0] for c in cands])
    if dry or not new: return
    im = Image.open(p.S['tiles']); w = im.size[0] // 8
    top = max(list(made.values()) + [len(p.st) - 1]) + 1
    rows = (top + w - 1) // w
    if rows * 8 > im.size[1]:
        big = Image.new('P', (im.size[0], rows * 8), 0); big.putpalette(im.getpalette()); big.paste(im, (0, 0)); im = big
    px = im.load()
    for ck, slot in made.items():
        t = new[list(made).index(ck)]
        for y in range(8):
            for x in range(8): px[(slot % w) * 8 + x, (slot // w) * 8 + y] = t[y][x]
    im.save(p.S['tiles']); open(p.S['meta'], 'wb').write(bytes(meta))
if __name__ == '__main__':
    run(sys.argv[1], int(sys.argv[2]), '--dry' in sys.argv)
