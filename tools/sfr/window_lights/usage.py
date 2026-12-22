# usage.py PRIMARY PAL : which colour indices of a primary palette are used, and by which tilesets
import sys, os, json, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tslib import Pair, ROOT
def usage(prim, pi, secs=None, frlg=None):
    L = json.load(open(ROOT + 'data/layouts/layouts.json'))['layouts']
    if secs is None:
        secs = sorted({l['secondary_tileset'] for l in L if l.get('primary_tileset') == prim and l.get('secondary_tileset') not in (None, '0', 0)})
    res = collections.defaultdict(set)
    for s in secs:
        try: p = Pair(prim, s, frlg)
        except Exception as e: continue
        for base, n in ((0, len(p.pm) // 24), (p.np, len(p.sm) // 24)):
            for m in range(base, base + n):
                for v in p.entries(m):
                    if (v >> 12) != pi or v == 0: continue
                    t = p.tile(v & 0x3ff)
                    for row in t:
                        for c in row: res[c].add('P' if m < p.np else s.replace('gTileset_', ''))
    return res
if __name__ == '__main__':
    r = usage(sys.argv[1], int(sys.argv[2]), frlg=(sys.argv[3] == 'frlg') if len(sys.argv) > 3 else None)
    for c in range(16): print(c, sorted(r.get(c, [])))
