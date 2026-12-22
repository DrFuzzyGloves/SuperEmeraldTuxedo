# Builds the 16x16 open/close frames of the Eterna house door (metatile 0x2CF of jubilife_sinnoh,
# palette 12) from the closed door, swinging inward on its right hinge like the Jubilife doors.
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import jubilife_doors as jd
from tslib import Pair, ROOT

jd.p = Pair('gTileset_General_Sinnoh', 'gTileset_Jubilife_Sinnoh')
px, pal = jd.closed(0x2CF)
assert pal == 12
jd.save(jd.frames(px, 1, 12, 7, 14, 5), pal, 'eterna_house.png')
