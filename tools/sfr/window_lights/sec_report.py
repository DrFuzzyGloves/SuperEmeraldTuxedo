# sec_report.py: for each outdoor secondary tileset, which glass-like colours of its own palettes
# the maps only ever show inside windows (safe to light with a .pla) and which are mixed.
import sys, os, json, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from auto_glass import analyse, layouts_for
from tslib import Pair, ROOT
def glassy(c):
    r, g, b = c
    return b >= 140 and b >= r + 25 and b >= g - 15
def report(sec, mapping_only=False):
    ls = layouts_for(sec)
    if not ls: return {}
    l = ls[0]; p = Pair(l['primary_tileset'], sec, l.get('layout_version') == 'frlg')
    lit = {}
    for pi in range(p.npal, 13):
        f = p.S['pals'][pi][:-4] + '.pla' if pi < len(p.S['pals']) else None
        lit[pi] = {int(x) for x in open(f) if x.strip() and not x.startswith('#')} if f and os.path.exists(f) else set()
    out = {}
    for pi in range(p.npal, 13):
        G = {c for c in range(1, 16) if glassy(p.pal[pi][c])}
        if not G: continue
        v, _ = analyse(sec, pi, G)
        agg = collections.defaultdict(lambda: [0, 0])
        for (key, tx, ty), vv in v.items():
            # which colour index is this pixel?
            n = key[1]; t = p.tile(n + (p.np if key[0] else 0))
            c = t[ty][tx]
            if c in G: agg[c][0] += vv[0]; agg[c][1] += vv[4]
        out[pi] = {c: (agg[c][0], agg[c][1], c in lit[pi]) for c in sorted(G)}
    return out
if __name__ == '__main__':
    for s in sys.argv[1:]:
        r = report(s)
        for pi, d in r.items():
            print(s.replace('gTileset_', ''), pi, ' '.join('%d:%d/%d%s' % (c, y, n, '*' if L else '') for c, (y, n, L) in d.items() if y or L))
