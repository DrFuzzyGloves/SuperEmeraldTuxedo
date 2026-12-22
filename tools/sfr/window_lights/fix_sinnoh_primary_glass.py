# Super Emerald: Sinnoh windows drawn with General_Sinnoh palette 0. Its glass blues 9, 11 and 12
# are also water, roofs and walls, so the glass of the window metatiles is repainted to the lit
# blue 10. One-shot. Usage: python3 tools/sfr/window_lights/fix_sinnoh_primary_glass.py [--dry]
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from glass_remap import run
WINDOWS = {
    None: [0x0b4, 0x0b5, 0x0b6],
    'Petalburg_Sinnoh': [0x20c, 0x20d, 0x20e, 0x20f, 0x213, 0x216],
    'Jubilife_Sinnoh': [0x240, 0x241, 0x242, 0x2cd, 0x2ce, 0x2d5, 0x2d6, 0x2e5, 0x2fb, 0x2fc, 0x2fd, 0x303, 0x305, 0x367, 0x37a, 0x37c, 0x37e, 0x384],
    'Mauville_Sinnoh': [0x277, 0x3fd],
    'Hearthome_Sinnoh': [0x2c2, 0x2c3],
    'Celestic_Sinnoh': [0x21b, 0x21c, 0x241, 0x28b],
    'Veilstone_Sinnoh': [0x23a, 0x2ba],
    'Lilycove_Sinnoh': [0x247, 0x255, 0x2ae],
    'Canalave_Sinnoh': [0x22c],
    'Sunnyshore_Sinnoh': [0x26a],
}
# unreferenced General_Sinnoh tiles outside the flower animation (508-511)
FREE = []
if __name__ == '__main__':
    import json, struct
    from used import PLACED
    from tslib import Pair, ROOT
    P = 'gTileset_General_Sinnoh'
    L = json.load(open(ROOT + 'data/layouts/layouts.json'))['layouts']
    ref = set()
    for s in {l['secondary_tileset'] for l in L if l.get('primary_tileset') == P}:
        p = Pair(P, s, False)
        for m in list(range(len(p.pm) // 24)) + list(range(p.np, p.np + p.nsec)):
            ref.update(v & 0x3ff for v in p.entries(m) if (v & 0x3ff) < 512)
    FREE = [t for t in range(1, 508) if t not in ref]
    run(P, False, 0, {9: 10, 11: 10, 12: 10}, WINDOWS, FREE, '--dry' in sys.argv)
