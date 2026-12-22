# fix_door_folds.py: auto_secondary.py folds a few palette colours into a near twin to free a slot
# for a window light. Door animation frames draw from the same palettes, so the same folds are
# applied to their pixels (otherwise the opening door would show the new window colour).
import re, sys, os
from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tslib import ROOT
FOLDS = {  # tileset: {palette: {old: new}}  (both auto_secondary.py runs, in order)
    'gTileset_CeladonCity': {10: {1: 5, 2: 5}},
    'gTileset_CinnabarIsland': {8: {3: 8}},
    'gTileset_Fallarbor': {12: {12: 13}},
    'gTileset_Lavaridge': {7: {11: 12}},
    'gTileset_Mauville': {11: {2: 11, 5: 6}, 12: {12: 13}},
    'gTileset_Rustboro_Sinnoh': {6: {1: 6, 2: 6, 5: 6}},
    'gTileset_SaffronCity_Hns': {12: {3: 12}},
    'gTileset_SeviiIslands67': {9: {9: 10, 5: 6}},
    'gTileset_Slateport': {6: {2: 11}, 11: {5: 13}, 12: {12: 13}},
    'gTileset_Veilstone_Sinnoh': {11: {6: 7}},
}
src = open(ROOT + 'src/data/field_door_regions_table.h').read() + open(ROOT + 'src/field_door.c').read()
gfx = open(ROOT + 'src/data/field_door_regions_gfx.h').read() + open(ROOT + 'src/field_door.c').read()
done = set()
for m in re.finditer(r'\.metatileNum = (\w+),\s*\.tileset = &(\w+),.*?\.size = (\w+),\s*\.tiles = (\w+),\s*\.palettes = (\w+)', src, re.S):
    mt, ts, size, tiles, pals = m.groups()
    if ts not in FOLDS: continue
    pl = [int(x) for x in re.search(r'%s\[\] = \{([^}]*)\}' % pals, gfx).group(1).split(',') if x.strip()]
    path = ROOT + re.search(r'%s\[\] = INC\w+\("([^"]+)"' % tiles, gfx).group(1)
    if path in done: continue
    per = 8 if size == 'DOOR_SIZE_1x2' else 4
    im = Image.open(path); px = im.load(); w, h = im.size; n = 0
    for y in range(h):
        for x in range(w):
            t = (y // 8) * (w // 8) + x // 8
            pal = pl[t % per] if t % per < len(pl) else pl[-1]
            f = FOLDS[ts].get(pal, {})
            if px[x, y] & 15 in f: px[x, y] = (px[x, y] & ~15) | f[px[x, y] & 15]; n += 1
    if n: im.save(path); print(mt, ts, os.path.basename(path), n, 'px')
    done.add(path)
