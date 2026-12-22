# add_lamp_lights.py: puts a night light (OBJ_EVENT_GFX_LIGHT_SPRITE, LIGHT_TYPE_BALL) on every
# placed street lamp / stone lantern head of the outdoor maps. Lamp heads are listed per tileset
# (found with find_lamps.py and checked by eye). Existing lights are kept; new ones are appended
# after the other objects so no local id changes. Idempotent.
import sys, os, json, glob, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tslib import ROOT
LAMPS = {
    'gTileset_Rustboro': [0x212, 0x213],
    'gTileset_Rustboro_Sinnoh': [0x237, 0x2F6],
    'gTileset_SaffronCity_Hns': [0x398, 0x399, 0x39A],
    'gTileset_Goldenrod_Hns': [0x3B2, 0x3B4],
    'gTileset_OlivineCity_Hns': [0x348, 0x34B, 0x3C0],
    'gTileset_NationalPark_Hns': [0x2DA, 0x2DB, 0x2DD, 0x2DE, 0x2DF],
    'gTileset_Celestic_Sinnoh': [0x2BA],
    'gTileset_Lilycove': [0x240],
    # stone lanterns
    'gTileset_BellchimeTrail_Hns': [0x2D2, 0x2F5, 0x386, 0x38E, 0x391, 0x392, 0x38B],
    'gTileset_Blackthorn_Hns': [0x299, 0x298, 0x2EA],
    'gTileset_Ecruteak_City_Hns': [0x2B7, 0x2C7, 0x2AF, 0x2BF, 0x2D2, 0x297, 0x3BD, 0x3BE],
    'gTileset_RuinsOfAlph_Outside_Hns': [0x334, 0x336, 0x330],
    'gTileset_SafariZoneJohto_Hns': [0x2AB, 0x2B3],
    'gTileset_VioletCity_Hns': [0x37E, 0x37F, 0x2EF, 0x30F, 0x2FF, 0x2DF, 0x377, 0x357, 0x31F, 0x32F],
}
# stone lanterns: the light sits in the body, one tile below the roof that is matched
LANTERNS = {'gTileset_BellchimeTrail_Hns', 'gTileset_Blackthorn_Hns', 'gTileset_Ecruteak_City_Hns',
            'gTileset_RuinsOfAlph_Outside_Hns', 'gTileset_SafariZoneJohto_Hns', 'gTileset_VioletCity_Hns'}
LANTERNS = {'gTileset_BellchimeTrail_Hns', 'gTileset_Blackthorn_Hns', 'gTileset_Ecruteak_City_Hns',
            'gTileset_RuinsOfAlph_Outside_Hns', 'gTileset_SafariZoneJohto_Hns', 'gTileset_VioletCity_Hns'}
# lamps whose bulb sits low in the head tile: the light is drawn 11px lower
LAMPS_LOW = {'gTileset_NationalPark_Hns', 'gTileset_SaffronCity_Hns'}  # Saffron: the globe sits low in the head tile
OUT = ('MAP_TYPE_TOWN', 'MAP_TYPE_CITY', 'MAP_TYPE_ROUTE', 'MAP_TYPE_OCEAN_ROUTE')
def main(dry):
    L = {l['id']: l for l in json.load(open(ROOT + 'data/layouts/layouts.json'))['layouts'] if 'id' in l}
    report = {}
    for mj in sorted(glob.glob(ROOT + 'data/maps/*/map.json')):
        j = json.load(open(mj))
        if j.get('map_type') not in OUT: continue
        l = L.get(j.get('layout'))
        if not l: continue
        np_ = 640 if l.get('layout_version') == 'frlg' else 512
        heads = set(LAMPS.get(l['secondary_tileset'], []))
        if not heads: continue
        d = open(ROOT + l['blockdata_filepath'], 'rb').read(); W, H = l['width'], l['height']
        objs = j.get('object_events', [])
        dy = 1 if l['secondary_tileset'] in LANTERNS else 0
        moved = 0
        if dy:
            # lights added on the lantern roof by the first version of this script move down to the body
            for o in objs:
                if o.get('graphics_id') == 'OBJ_EVENT_GFX_LIGHT_SPRITE' and o['y'] + 1 < H:
                    m = struct.unpack_from('<H', d, (o['y'] * W + o['x']) * 2)[0] & 0x3ff
                    if m >= np_ and m in heads: o['y'] += 1; moved += 1
        have = {(o['x'], o['y']) for o in objs if o.get('graphics_id') == 'OBJ_EVENT_GFX_LIGHT_SPRITE'}
        kind = 'LIGHT_TYPE_LANTERN' if l['secondary_tileset'] in LANTERNS else \
               'LIGHT_TYPE_LAMP_LOW' if l['secondary_tileset'] in LAMPS_LOW else 'LIGHT_TYPE_BALL'
        changed = False
        for o in objs:   # stone lanterns glow lower than a lamp head
            if o.get('graphics_id') == 'OBJ_EVENT_GFX_LIGHT_SPRITE' and o.get('trainer_sight_or_berry_tree_id') != kind \
               and (struct.unpack_from('<H', d, (o['y'] * W + o['x']) * 2)[0] & 0x3ff) in heads:
                o['trainer_sight_or_berry_tree_id'] = kind; changed = True
        new = []
        for y in range(H):
            for x in range(W):
                m = struct.unpack_from('<H', d, (y * W + x) * 2)[0] & 0x3ff
                if m >= np_ and m in heads and (x, y + dy) not in have:
                    new.append({"type": "object", "graphics_id": "OBJ_EVENT_GFX_LIGHT_SPRITE", "x": x, "y": y + dy,
                                "elevation": 3, "movement_type": "MOVEMENT_TYPE_NONE", "movement_range_x": 0,
                                "movement_range_y": 0, "trainer_type": "TRAINER_TYPE_NONE",
                                "trainer_sight_or_berry_tree_id": kind, "script": "0x0", "flag": "0"})
        total = len(objs) + len(new)
        report[j['name']] = (len(have), len(new), total)
        if moved: print(j['name'], 'moved', moved)
        if total > 64: print('TOO MANY OBJECTS', j['name'], total); continue
        if (new or moved) and not dry:
            j['object_events'] = objs + new
            txt = json.dumps(j, indent=2, ensure_ascii=False) + '\n'
            open(mj, 'w').write(txt)
    for n, r in sorted(report.items()): print('%-32s existing %2d  added %2d  objects %2d' % (n, *r))
if __name__ == '__main__':
    main('--dry' in sys.argv)
