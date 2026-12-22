# Amity Square's lamp posts (metatiles 0x2F6 head, 0x367 post) were empty metatiles, so the game drew
# black boxes under the lamp halos. Rebuild them as Jubilife's lamp (0x237/0x23F, same tileset)
# standing on Amity's grass (primary metatile 0x001).
import struct, os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'window_lights'))
from tslib import Pair
p = Pair('gTileset_General_Sinnoh', 'gTileset_Rustboro_Sinnoh', False)
grass = p.entries(0x001)[4:8]
head = p.entries(0x237); post = p.entries(0x23F)
new = {0x2F6: list(grass) + [0] * 4 + list(head[8:12]),
       0x367: list(grass) + list(post[4:8]) + [0] * 4}
b = bytearray(open(p.S['meta'], 'rb').read())
for m, e in new.items():
    struct.pack_into('<12H', b, (m - p.np) * 24, *e)
open(p.S['meta'], 'wb').write(bytes(b))
print('ok')
