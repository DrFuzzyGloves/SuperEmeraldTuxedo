#!/usr/bin/env python3
"""Move walk-on surfaces out of the top metatile layer.

The top layer of a triple-layer metatile is drawn above the player, so a pier,
floor or ledge drawn there hides the player while walking on it. For each listed
metatile this shifts the layers down (bottom <- middle, middle <- top, top <- empty).
It only runs when the bottom layer is empty, so the picture does not change.
Found by tools/sfr/se/audit_cover.py; each entry was checked on the map.
"""
import os, re, struct, sys
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')
FIXES = {
    # tileset: metatiles (absolute ids)
    'gTileset_Valor_Sinnoh': [0x2ad, 0x2b5,   # Fight Area pier
                              0x25e, 0x25f],  # Sendoff Spring / Route 225 log steps
    'gTileset_Facility_Sinnoh': [0x29d],      # Galactic HQ floor
    'gTileset_Snowpoint_Sinnoh': [0x213, 0x265],  # Mt. Coronet snow path
}
H = open(os.path.join(ROOT, 'src/data/tilesets/headers.h')).read()
M = open(os.path.join(ROOT, 'src/data/tilesets/metatiles.h')).read()

def metatile_file(ts):
    b = re.search(r'const struct Tileset %s =\s*\{(.*?)\};' % ts, H, re.S).group(1)
    sym = re.search(r'\.metatiles = (\w+)', b).group(1)
    return os.path.join(ROOT, re.search(r'%s\[\] = INCBIN_U16\("([^"]+)"' % sym, M).group(1).replace('.bin', '.bin'))

def main():
    changed = 0
    for ts, ids in FIXES.items():
        path = metatile_file(ts)
        data = bytearray(open(path, 'rb').read())
        for mt in ids:
            i = mt - 0x200 if mt >= 0x200 else mt
            e = list(struct.unpack_from('<12H', data, i * 24))
            if any(v & 0x3ff for v in e[0:4]):
                if any(v & 0x3ff for v in e[8:12]):
                    print('skip %s %03x: bottom layer in use' % (ts, mt))
                continue
            if not any(v & 0x3ff for v in e[8:12]):
                continue  # already fixed
            e = e[4:8] + e[8:12] + [0, 0, 0, 0]
            struct.pack_into('<12H', data, i * 24, *e)
            changed += 1
        open(path, 'wb').write(data)
    print('metatiles changed:', changed)

if __name__ == '__main__':
    main()
