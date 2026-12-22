#!/usr/bin/env python3
"""Find (and with --fix, block) passable cells that draw nothing.

A cell the player can walk onto but whose metatile is completely black lets
the player leave the room into the void. Reachability is a walk from every
warp of the map, respecting collision and elevation. --fix sets the collision
bit of every black cell in the affected layouts.
"""
import sys, json, struct, os
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')
sys.path.insert(0, os.path.join(ROOT, 'tools/sfr/window_lights'))
os.chdir(ROOT)
from tslib import Pair

# Intended invisible walkways.
ALLOW = {'EcruteakCity_Gym_hns'}

def main(fix):
    L = {l['id']: l for l in json.load(open('data/layouts/layouts.json'))['layouts'] if 'id' in l}
    pairs, black, found = {}, {}, {}
    for m in sorted(os.listdir('data/maps')):
        try:
            j = json.load(open('data/maps/%s/map.json' % m))
        except Exception:
            continue
        l = L.get(j.get('layout'))
        if not l or m in ALLOW:
            continue
        key = (l['primary_tileset'], l['secondary_tileset'], l.get('layout_version'))
        if key not in pairs:
            try:
                pairs[key] = Pair(key[0], key[1], key[2] == 'frlg')
            except Exception:
                pairs[key] = None
        p = pairs[key]
        if not p:
            continue
        def isblack(mt, key=key, p=p):
            if (key, mt) not in black:
                im = p.metatile(mt)
                black[(key, mt)] = max(sum(im.getpixel((x, y))) for x in range(16) for y in range(16)) < 40
            return black[(key, mt)]
        d = open(l['blockdata_filepath'], 'rb').read(); W = l['width']; H = len(d) // 2 // W
        B = [struct.unpack_from('<H', d, k * 2)[0] for k in range(W * H)]
        warps = {(w['x'], w['y']) for w in j.get('warp_events', [])}
        st = [c for c in warps if 0 <= c[0] < W and 0 <= c[1] < H]; seen = set(st)
        while st:
            x, y = st.pop(); e0 = B[y * W + x] >> 12
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                nx, ny = x + dx, y + dy
                if not (0 <= nx < W and 0 <= ny < H) or (nx, ny) in seen:
                    continue
                v = B[ny * W + nx]
                if (v >> 10) & 3:
                    continue
                e1 = v >> 12
                if e0 and e1 and e0 != 15 and e1 != 15 and e0 != e1:
                    continue
                seen.add((nx, ny)); st.append((nx, ny))
        bad = sorted(c for c in seen if c not in warps and isblack(B[c[1] * W + c[0]] & 0x3ff))
        if bad:
            print('%s: %d walkable black cells, e.g. %s' % (m, len(bad), bad[:4]))
            found[l['blockdata_filepath']] = (W, H, isblack)
    if fix:
        for path, (W, H, isblack) in found.items():
            d = bytearray(open(path, 'rb').read())
            for k in range(W * H):
                v = struct.unpack_from('<H', d, k * 2)[0]
                if isblack(v & 0x3ff):
                    struct.pack_into('<H', d, k * 2, v | 0x0400)
            open(path, 'wb').write(d)
            print('blocked black cells in', path)
    return len(found)

if __name__ == '__main__':
    sys.exit(1 if main('--fix' in sys.argv) and '--fix' not in sys.argv else 0)
