# tile_room.py SECONDARY: unreferenced or duplicate tiles of a secondary sheet (room for copies)
import sys, os, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tslib import Pair, ROOT
def room(sec):
    L = [l for l in json.load(open(ROOT + 'data/layouts/layouts.json'))['layouts'] if l.get('secondary_tileset') == sec]
    l = L[0]; p = Pair(l['primary_tileset'], sec, l.get('layout_version') == 'frlg')
    ref = set()
    for m in range(p.np, p.np + p.nsec):
        for v in p.entries(m):
            if v and (v & 0x3ff) >= p.np: ref.add((v & 0x3ff) - p.np)
    unref = [t for t in range(len(p.st)) if t not in ref and t > 0]
    seen = {}; dup = {}
    for t in range(len(p.st)):
        k = tuple(c for row in p.st[t] for c in row)
        if k in seen: dup[t] = seen[k]
        else: seen[k] = t
    return p, unref, dup
if __name__ == '__main__':
    p, u, d = room(sys.argv[1])
    print(len(p.st), 'tiles; unreferenced', len(u), u[:20], '; exact duplicates', len(d))
