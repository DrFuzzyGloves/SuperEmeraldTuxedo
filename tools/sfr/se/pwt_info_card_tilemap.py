#!/usr/bin/env python3
# Super Emerald: the PWT's trainer info card shows 6 Pokemon on a plain panel. The Battle Dome's card
# (graphics/battle_frontier/tourney_info_card_tilemap.bin) has the arrows of its 3 Pokemon there: this
# copies it with the panel cleared (tile 0x51, palette 4: a sky blue that is almost white) to tourney_info_card_tilemap_pwt.bin.
# Run from the repo root: python3 tools/sfr/se/pwt_info_card_tilemap.py
import struct
SRC = 'graphics/battle_frontier/tourney_info_card_tilemap.bin'
DST = 'graphics/battle_frontier/tourney_info_card_tilemap_pwt.bin'
t = list(struct.unpack('<4096H', open(SRC, 'rb').read()))
W = 32  # 64x64-tile background: four 32x32 screens; the trainer card is in the bottom-left one

PLAIN, RIGHT_BORDER, PANEL_TOP = 0x4051, 0x2082, 0x079  # plain tile in BG palette 4 (sky blue, set by battle_dome.c)
# Each copy of the trainer card (one per screen it can slide in from) starts its 6-Pokemon panel under the
# tile 0x79 (column 10); the panel is 7 rows of columns 11-27, with its right border at column 28.
tops = [i // W for i, v in enumerate(t) if (v & 0x3FF) == PANEL_TOP and i % W == 10]
assert len(tops) == 3, tops
for top in tops:
    for y in range(top + 1, top + 8):
        for x in range(11, 28):
            t[y * W + x] = PLAIN
    t[(top + 4) * W + 28] = RIGHT_BORDER  # the tip of the last arrow broke the right border
open(DST, 'wb').write(struct.pack('<4096H', *t))
