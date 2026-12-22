# Super Emerald: Sinnoh windows drawn with General_Sinnoh palette 0 (glass blues 9, 11, 12 also
# paint walls, roofs and water). Window glass found on the maps is repainted to the lit blue 10.
# Lit blue 10 that the maps only show on walls and roofs goes to its unlit twin 12.
# Usage: python3 tools/sfr/window_lights/fix_sinnoh_glass.py [--dry]
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from auto_glass import analyse, apply
v, p = analyse('gTileset_General_Sinnoh', 0, {9, 10, 11, 12})
# lit 10 left on wall edges goes back to 12, the same blue unlit
apply(v, p, 10, {9, 11, 12}, '--dry' in sys.argv, twin=12)
