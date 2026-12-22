# fold_twin.py PRIMARY SECONDARY PAL OLD NEW "R G B" : frees colour OLD of a secondary palette by
# repainting it to its near twin NEW in the secondary tiles drawn with that palette, then puts the
# colour R G B (an unlit copy of a lit colour) in the freed slot. Refuses when a tile holding OLD is a
# primary tile or is also drawn with another palette.
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tslib import Pair
from PIL import Image
prim, sec, pi, old, new, rgb = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4]), int(sys.argv[5]), sys.argv[6]
p = Pair(prim, sec, 'Frlg' in prim)
uses = {}
for m in list(range(len(p.pm) // 24)) + list(range(p.np, p.np + p.nsec)):
    for v in p.entries(m):
        n = v & 0x3ff
        if v and any(old in r for r in p.tile(n)): uses.setdefault(n, set()).add(v >> 12)
mine = {n for n, u in uses.items() if pi in u}
bad = {n: u for n, u in uses.items() if n in mine and (n < p.np or u != {pi})}
if bad: sys.exit('conflicts %r' % bad)
im = Image.open(p.S['tiles']); px = im.load(); w = im.size[0] // 8; c = 0
for n in mine:
    n -= p.np
    for y in range(8):
        for x in range(8):
            X, Y = (n % w) * 8 + x, (n // w) * 8 + y
            if px[X, Y] & 15 == old: px[X, Y] = (px[X, Y] & ~15) | new; c += 1
im.save(p.S['tiles'])
f = p.S['pals'][pi]; s = open(f).read(); nl = '\r\n' if '\r\n' in s else '\n'
L = s.split(nl); L[3 + old] = rgb; open(f, 'w').write(nl.join(L))
print(sec, 'pal', pi, old, '->', new, len(mine), 'tiles', c, 'px; slot', old, '=', rgb)
