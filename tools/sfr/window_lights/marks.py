# marks.py PRIMARY SECONDARY frlg|emerald PAL IDX[,IDX] [out] : sheet of every metatile that uses the colour(s), marked magenta
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tslib import Pair
from PIL import Image, ImageDraw
def marks(prim, sec, frlg, pi, idxs, out, only_sec=False):
    p = Pair(prim, sec, frlg)
    mark = {(pi, c) for c in idxs}
    hits = []
    rng = list(range(0 if not only_sec else p.np, p.np)) if not only_sec else []
    for m in list(range(0, len(p.pm) // 24)) * (not only_sec) + list(range(p.np, p.np + p.nsec)):
        for v in p.entries(m):
            if v == 0 or (v >> 12) != pi: continue
            if any(c in idxs for row in p.tile(v & 0x3ff) for c in row): hits.append(m); break
    cols = 16; S = 3
    img = Image.new('RGB', (cols * (16 * S * 2 + 6) + 40, ((len(hits) + cols - 1) // cols) * (16 * S + 14)), 'white'); d = ImageDraw.Draw(img)
    for i, m in enumerate(hits):
        x = 40 + (i % cols) * (16 * S * 2 + 6); y = (i // cols) * (16 * S + 14)
        img.paste(p.metatile(m).resize((16 * S, 16 * S), Image.NEAREST), (x, y))
        img.paste(p.metatile(m, mark).resize((16 * S, 16 * S), Image.NEAREST), (x + 16 * S, y))
        d.text((x, y + 16 * S), '%03x' % m, fill=(0, 0, 0))
    img.save(out); return hits
if __name__ == '__main__':
    a = sys.argv
    h = marks(a[1], a[2], a[3] == 'frlg', int(a[4]), [int(x) for x in a[5].split(',')], a[6] if len(a) > 6 else '/tmp/night/marks.png', len(a) > 7)
    print(len(h), ' '.join('%x' % m for m in h))
