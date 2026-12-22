#!/usr/bin/env python3
"""Super Emerald: Hearthome City Gym (Fantina) - three symbol-door rooms and Fantina's hall.

Run from the repo root: python3 tools/sfr/gyms/hearthome.py
Rebuilds the gym's new metatiles (palettes 10-11 of its tileset), map.bin and map.json
warps/objects/bg events. Scripts live in data/maps/HearthomeCity_Gym_sinnoh/scripts.inc.
"""
import json, os, struct, sys
sys.path.insert(0, os.path.dirname(__file__))
from gymkit import Canvas, Tileset, build_map

TS = 'data/tilesets/secondary/hearthome_city_gym_sinnoh'
MAP = 'data/maps/HearthomeCity_Gym_sinnoh/map.json'
LAYOUT = 'LAYOUT_HEARTHOME_CITY_GYM_SINNOH'

# ------------------------------------------------------------------ palettes
GHOST = [(0, 0, 0), (20, 14, 32), (46, 34, 70), (70, 54, 104), (98, 80, 140), (122, 102, 166),
         (176, 160, 214), (236, 228, 250), (58, 22, 42), (104, 36, 66), (156, 62, 96),
         (160, 116, 48), (228, 188, 92), (248, 136, 40), (252, 234, 140), (112, 220, 200)]
SYMB = GHOST[:8] + [(206, 50, 66), (248, 118, 124), (60, 96, 220), (132, 172, 255),
                    (228, 188, 92), (58, 164, 90), (140, 226, 146), (204, 204, 222)]
PG, PS = 10, 11
K1, K2, K3, K4, K5, K6, K7 = 1, 2, 3, 4, 5, 6, 7
MD, MM, ML, GD, GL, FO, FY, TEAL = 8, 9, 10, 11, 12, 13, 14, 15
# symbol palette
RED, REDL, BLU, BLUL, GOLD, GRN, GRNL, SIL = 8, 9, 10, 11, 12, 13, 14, 15


def floor(shadow=0):
    c = Canvas(K2)
    for y in range(16):
        for x in range(16):
            if x % 8 == 0 or y % 8 == 0:
                c.px(x, y, K1)
            elif x % 8 == 1 or y % 8 == 1:
                c.px(x, y, K3)
    # little cracks
    c.px(5, 4, K1); c.px(12, 12, K1); c.px(13, 13, K1); c.px(4, 11, K3)
    for y in range(shadow):
        for x in range(16):
            if c.p[y][x] != K1:
                c.p[y][x] = K1 if y < shadow - 2 else K2
    return c


def lit_floor(level, shadow=0):
    """Floor in a pool of candle light (Platinum's lit spots in the dark): level 2 bright, 1 dim."""
    c = floor(shadow)
    up = {K1: K2 if level == 1 else K3, K2: K3 if level == 1 else K5, K3: K4 if level == 1 else K6}
    for y in range(16):
        for x in range(16):
            v = c.p[y][x]
            if v in up:
                c.p[y][x] = up[v]
    return c


def carpet(edge=None):
    c = Canvas(MM)
    for y in range(16):
        for x in range(16):
            if (x + y) % 8 == 0:
                c.px(x, y, ML)
            if (x - y) % 8 == 4:
                c.px(x, y, MD)
    if edge in ('l', 'lr'):
        c.vline(0, 0, 15, GD); c.vline(1, 0, 15, GL)
    if edge in ('r', 'lr'):
        c.vline(15, 0, 15, GD); c.vline(14, 0, 15, GL)
    return c


def wall_top():
    c = Canvas(K1)
    c.hline(0, 15, 13, K2); c.hline(0, 15, 14, K4); c.hline(0, 15, 15, K2)
    return c


def wallpaper():
    c = Canvas(K3)
    for x in range(0, 16, 4):
        c.vline(x, 0, 15, K2)
        c.vline(x + 2, 0, 15, K4)
    for y in (3, 11):
        for x in range(1, 16, 4):
            c.px(x, y, K5); c.px(x, y + 1, K4)
    c.hline(0, 15, 0, K1); c.hline(0, 15, 1, K2)
    return c


def wainscot():
    c = Canvas(MM)
    c.hline(0, 15, 0, GD); c.hline(0, 15, 1, GL); c.hline(0, 15, 2, GD)
    c.rect(2, 5, 13, 11, MD); c.rect(3, 6, 12, 10, MM); c.hline(3, 12, 6, ML)
    c.vline(0, 3, 13, MD); c.vline(15, 3, 13, MD)
    c.hline(0, 15, 13, K1); c.hline(0, 15, 14, K1); c.hline(0, 15, 15, K2)
    return c


def side_wall(right=False):
    c = Canvas(K1)
    c.vline(14, 0, 15, K2); c.vline(15, 0, 15, K4)
    return c.flip_h() if not right else c


def corner(kind):
    c = Canvas(K1)
    return c


def bottom_wall():
    c = Canvas(K1)
    c.hline(0, 15, 0, K4); c.hline(0, 15, 1, K2)
    return c


def door_north():
    """Arched opening in the wainscot row; walking up into it warps."""
    c = wainscot()
    c.rect(2, 0, 13, 15, GD)
    c.rect(3, 1, 12, 15, GL)
    c.rect(4, 2, 11, 15, K1)
    c.rect(5, 3, 10, 15, 0 if False else K1)
    for x in range(4, 12):
        c.px(x, 2, K2)
    c.hline(4, 11, 14, K2); c.hline(4, 11, 15, K3)
    return c


def door_north_top():
    """Wallpaper with the top of the arch, under the symbol plaque."""
    c = wallpaper()
    c.rect(3, 12, 12, 15, GD)
    c.rect(4, 13, 11, 15, GL)
    c.rect(5, 14, 10, 15, K1)
    return c


def door_south():
    """Gap in the south wall: floor fading into darkness, walking down warps."""
    c = floor()
    for y in range(16):
        for x in range(16):
            if y > 8:
                c.p[y][x] = K1 if y > 12 else (K2 if c.p[y][x] != K1 else K1)
    c.vline(0, 0, 15, K4); c.vline(15, 0, 15, K4)
    return c


def plaque(sym):
    """Big symbol plaque above a door: gold frame with silver studs and a halo of light on the
    wallpaper around it, so the symbol stands out of the dark (symbol palette)."""
    c = wallpaper()
    c.rect(0, 0, 15, 15, K5); c.rect(1, 1, 14, 14, K6)
    c.rect(1, 1, 14, 14, GOLD)
    c.rect(2, 2, 13, 13, K1)
    for x, y in ((1, 1), (14, 1), (1, 14), (14, 14)):
        c.px(x, y, SIL)
    draw_symbol(c, sym, 3, 3)
    return c


def door_jamb(right):
    """Wainscot beside a door: a gold pilaster framing the opening and a lit wall sconce."""
    c = wainscot()
    x0 = 0 if right else 12
    c.rect(x0, 0, x0 + 3, 15, GD); c.rect(x0 + 1, 0, x0 + 2, 15, GL)
    c.vline(x0 + (3 if right else 0), 0, 15, K1)
    sx = 8 if right else 4
    c.rect(sx, 6, sx + 2, 8, GD); c.px(sx + 1, 5, FY); c.px(sx + 1, 4, FO); c.px(sx + 1, 3, FY)
    c.px(sx, 4, K6); c.px(sx + 2, 4, K6)
    return c


def painting(sym):
    c = wallpaper()
    c.rect(1, 2, 14, 14, GOLD)
    c.rect(2, 3, 13, 13, K2)
    c.hline(2, 13, 13, K1)
    if sym == 'ghost':
        c.art(4, 4, ['..WWWW..', '.WWWWWW.', '.WKWWKW.', '.WWWWWW.', '.WWWWWW.', '.WWWWWW.', '.W.WW.W.', '........'],
              {'W': SIL, 'K': K1})
    else:
        draw_symbol(c, sym, 4, 4)
    return c


SYMBOLS = {
    'star': (['....GG....', '....GG....', '...GGGG...', 'GGGGGGGGGG', '.GGGGGGGG.', '..GGGGGG..',
              '..GGGGGG..', '.GGG..GGG.', '.GG....GG.', '..........'], {'G': GOLD}),
    'moon': (['...BBBB...', '..BBB.....', '.BBB......', '.BBB......', '.BBB......', '.BBB......',
              '..BBB.....', '...BBBB...', '..........', '..........'], {'B': BLUL}),
    'flame': (['....R.....', '....RR....', '...RRR.R..', '..RRYRRR..', '..RRYYRR..', '.RRYYYYRR.',
               '.RRYYYYRR.', '..RRYYRR..', '...RRRR...', '..........'], {'R': RED, 'Y': REDL}),
    'eye': (['..........', '...GGGG...', '.GG....GG.', 'G...GG...G', 'G..GKKG..G', 'G...GG...G',
             '.GG....GG.', '...GGGG...', '..........', '..........'], {'G': GRNL, 'K': K1}),
}


def draw_symbol(c, sym, x0, y0):
    rows, leg = SYMBOLS[sym]
    c.art(x0, y0, rows, leg)


def pedestal_base(sym=None):
    """Floor with a stone pedestal; its front shows a symbol (symbol palette)."""
    c = floor()
    c.rect(3, 0, 12, 13, K4)
    c.rect(4, 0, 11, 12, K5)
    c.hline(2, 13, 13, K4); c.hline(2, 13, 14, K2)
    if sym:
        c.rect(5, 3, 10, 10, K1)
        rows, leg = SYMBOLS[sym]
        small = {'star': ['..G...', '.GGG..', 'GGGGG.', '.G.G..'], 'flame': ['..R...', '.RRR..', '.RYR..', '..R...'],
                 'moon': ['.BB...', 'B.....', 'B.....', '.BB...'], 'eye': ['.GGG..', 'G.K.G.', '.GGG..', '......']}[sym]
        c.art(5, 5, small, {'G': GOLD if sym == 'star' else GRNL, 'R': RED, 'Y': REDL, 'B': BLUL, 'K': K1})
    return c


def candle_top():
    """Candelabra on top of the pedestal (top layer, drawn over the player)."""
    c = Canvas(0)
    c.art(0, 0, ['................',
                 '..F.....F.....F.',
                 '.FYF...FYF...FYF',
                 '..Y.....Y.....Y.',
                 '..W.....W.....W.',
                 '..W.....W.....W.',
                 '..W.....W.....W.',
                 '.GGG...GGG...GGG',
                 '..G.....G.....G.',
                 '..GGGGGGGGGGGGG.',
                 '........G.......',
                 '........G.......',
                 '.......GGG......',
                 '...LLLLLLLLLL...',
                 '...LLLLLLLLLL...',
                 '................'],
          {'F': FO, 'Y': FY, 'W': K7, 'G': GL, 'L': K5})
    return c


def lectern():
    c = Canvas(0)
    c.art(0, 0, ['................',
                 '................',
                 '...WWWWWWWWWW...',
                 '..WPPPPWWPPPPW..',
                 '..WPKKPWWPKKPW..',
                 '..WPPPPWWPPPPW..',
                 '...MMMMMMMMMM...',
                 '......MMMM......',
                 '......MDDM......',
                 '......MDDM......',
                 '......MDDM......',
                 '......MDDM......',
                 '.....MMMMMM.....',
                 '....DDDDDDDD....',
                 '................',
                 '................'],
          {'W': K7, 'P': K6, 'K': K3, 'M': MM, 'D': MD})
    return c


def shadow_ghost():
    c = floor()
    c.art(3, 3, ['..TTTT....', '.TTTTTT...', '.T1TT1T...', '.TTTTTT...', '.TTTTTT...', '.T.TT.T...'],
          {'T': K3, '1': K1})
    return c


def curtain(right=False):
    c = Canvas(0)
    for x in range(16):
        for y in range(16):
            band = (x // 3) % 2
            c.px(x, y, MM if band else MD)
    c.vline(0, 0, 15, K1)
    c.hline(0, 15, 0, GL); c.hline(0, 15, 1, GD)
    return c.flip_h() if right else c


# ------------------------------------------------------------------ tileset
def build_tileset():
    ts = Tileset(TS)
    N = 0x00; DOOR = 0x60; S_ARROW = 0x60
    g = lambda c: (c, PG)
    s = lambda c: (c, PS)
    ts.add('floor', [g(floor()), None, None])
    ts.add('floor_sh', [g(floor(6)), None, None])
    ts.add('floor_lit1', [g(lit_floor(1)), None, None])
    ts.add('floor_lit2', [g(lit_floor(2)), None, None])
    ts.add('floor_lit1_sh', [g(lit_floor(1, 6)), None, None])
    ts.add('floor_lit2_sh', [g(lit_floor(2, 6)), None, None])
    ts.add('floor_ghost', [g(shadow_ghost()), None, None])
    ts.add('carpet', [g(carpet('lr')), None, None])
    ts.add('carpet_sh', [g(carpet('lr')), None, None])
    ts.add('wall_top', [g(wall_top()), None, None])
    ts.add('wallpaper', [g(wallpaper()), None, None])
    ts.add('wainscot', [g(wainscot()), None, None])
    ts.add('side_l', [g(side_wall(False)), None, None])
    ts.add('side_r', [g(side_wall(True)), None, None])
    ts.add('void', [g(Canvas(K1)), None, None])
    ts.add('bottom', [g(bottom_wall()), None, None])
    ts.add('door_n', [g(door_north()), None, None], DOOR)
    ts.add('door_n_top', [g(door_north_top()), None, None])
    ts.add('jamb_l', [g(door_jamb(False)), None, None])
    ts.add('jamb_r', [g(door_jamb(True)), None, None])
    ts.add('door_s', [g(door_south()), None, None], 0x65)
    for sym in ('star', 'moon', 'flame', 'eye'):
        ts.add('plaque_' + sym, [s(plaque(sym)), None, None])
        ts.add('painting_' + sym, [s(painting(sym)), None, None])
        ts.add('ped_' + sym, [s(pedestal_base(sym)), None, None])
    ts.add('painting_ghost', [s(painting('ghost')), None, None])
    ts.add('ped', [g(pedestal_base()), None, None])
    ts.add('candle', [g(floor()), None, g(candle_top())])
    ts.add('lectern', [g(floor()), g(lectern()), None])
    ts.add('curtain_l', [g(curtain(False)), None, None])
    ts.add('curtain_r', [g(curtain(True)), None, None])
    ts.save({PG: GHOST, PS: SYMB})
    return ts.names


# ------------------------------------------------------------------ plan
# Main column x 12..24, side rooms x 1..9 (left) and 27..35 (right).
#   F  y 0..11   Fantina's hall (rooms are 2 void rows apart)
#   R3 y 14..23  choice: STAR (left, correct) / FLAME (right) - candles show FLAME
#   R2 y 26..35  choice: FLAME (left) / EYE (right, correct) - painting shows EYE
#   R1 y 38..47  choice: STAR (left, correct) / MOON (right) - MOON appears twice
#   E  y 50..59  entrance hall
W, H = 37, 60
X0 = 12
YF, Y3, Y2, Y1, YE = 0, 14, 26, 38, 50


def blank():
    return [['#'] * W for _ in range(H)]


def room(g, x0, y0, w, h, wall_rows=3):
    """Outline of a room: north wall (top, wallpaper, wainscot), sides, south wall."""
    for y in range(y0, y0 + h):
        for x in range(x0, x0 + w):
            if y == y0:
                g[y][x] = 't'
            elif y == y0 + 1:
                g[y][x] = 'p'
            elif y == y0 + 2:
                g[y][x] = 'w'
            elif y == y0 + h - 1:
                g[y][x] = 'b'
            elif y == y0 + 3:
                g[y][x] = 'h'      # floor in the wall's shadow
            else:
                g[y][x] = '.'
        if y > y0:
            g[y][x0] = 'L'; g[y][x0 + w - 1] = 'R'
        else:
            g[y][x0] = 't'; g[y][x0 + w - 1] = 't'


def plan():
    g = blank()
    # rooms
    room(g, X0, YF, 13, 12)                      # F
    for y0 in (Y3, Y2, Y1):
        room(g, X0, y0, 13, 10)
    room(g, X0, YE, 13, 10)                      # E
    room(g, 27, Y1, 9, 10)                       # S1 (right of R1)
    room(g, 1, Y2, 9, 10)                        # S2 (left of R2)
    room(g, 27, Y3, 9, 10)                       # S3 (right of R3)
    cx = X0 + 6                                  # 18
    # carpet runner up the middle of every main room
    for y in range(3, YE + 9):
        if g[y][cx] in '.h':
            g[y][cx] = 'c'
    # doors
    for y0 in (Y3, Y2, Y1):
        g[y0 + 2][X0 + 3] = 'D'; g[y0 + 2][X0 + 9] = 'D'       # north doors
        g[y0 + 1][X0 + 3] = 'A'; g[y0 + 1][X0 + 9] = 'B'       # plaques (set per room below)
        g[y0 + 9][cx] = 'S'                                     # south door
    g[YE + 2][cx] = 'D'; g[YE + 1][cx] = 'n'                     # entrance hall -> R1 (no symbol)
    g[YF + 11][cx] = 'S'                                         # F -> R3
    for x0, y0 in ((27, Y1), (1, Y2), (27, Y3)):
        g[y0 + 9][x0 + 4] = 'S'
    # entrance exit mat (existing metatiles)
    g[YE + 8][cx - 1:cx + 2] = ['1', '2', '3']
    g[YE + 9][cx - 1:cx + 2] = ['4', '5', '6']
    return g


def main():
    names = build_tileset()
    n = lambda k: int(names[k]) if isinstance(names[k], int) else names[k]
    g = plan()
    cx = 18
    # per-room symbols, paintings, pedestals, lecterns, shadows
    sym = {Y1: ('star', 'moon'), Y2: ('flame', 'eye'), Y3: ('star', 'flame')}
    extra = {}
    for y0, (a, b) in sym.items():
        g[y0 + 1][X0 + 3] = 'A' + str(y0)
        g[y0 + 1][X0 + 9] = 'B' + str(y0)
        extra['A' + str(y0)] = (n('plaque_' + a), 1, 0)
        extra['B' + str(y0)] = (n('plaque_' + b), 1, 0)
        g[y0 + 8][cx - 2] = 'Q'                                   # lectern by the entrance
    # R1: a MOON painting in the middle of the wall (MOON twice, STAR once)
    g[Y1 + 1][cx] = 'P1'; extra['P1'] = (n('painting_moon'), 1, 0)
    # R2: the EYE painting shows the way
    g[Y2 + 1][cx] = 'P2'; extra['P2'] = (n('painting_eye'), 1, 0)
    # R3: candles on two FLAME pedestals (the false door)
    for x in (X0 + 1, X0 + 11):
        g[Y3 + 3][x] = 'C'; g[Y3 + 4][x] = 'F3'
    g[Y3 + 1][cx] = 'P3'; extra['P3'] = (n('painting_ghost'), 1, 0)
    extra['F3'] = (n('ped_flame'), 1, 3)
    # Fantina's hall: curtains, ghost paintings, candles, ghostly floor
    for x in (X0 + 2, X0 + 10):
        g[1][x] = 'G'
    g[1][X0 + 1] = 'K'; g[1][X0 + 11] = 'J'
    for x in (X0 + 2, X0 + 10):
        g[4][x] = 'C'; g[5][x] = 'E'
        g[8][x] = 'C'; g[9][x] = 'E'
    g[6][X0 + 4] = 'g'; g[7][X0 + 8] = 'g'
    # side rooms: ghost paintings and shadows
    for x0, y0 in ((27, Y1), (1, Y2), (27, Y3)):
        g[y0 + 1][x0 + 2] = 'G'; g[y0 + 1][x0 + 6] = 'G'
        g[y0 + 5][x0 + 2] = 'g'
    # entrance hall: statues + ghost paintings
    g[YE + 1][X0 + 2] = 'G'; g[YE + 1][X0 + 10] = 'G'
    g[YE + 6][cx - 3] = 'Z'; g[YE + 6][cx + 3] = 'Z'
    # R1 decoration: a ghost shadow on the floor
    g[Y1 + 5][X0 + 2] = 'g'
    g[Y2 + 5][X0 + 10] = 'g'
    for y in range(H):                                    # gold pilasters and sconces beside every door
        for x in range(W):
            if g[y][x] == 'D':
                if g[y][x - 1] == 'w': g[y][x - 1] = 'JL'
                if g[y][x + 1] == 'w': g[y][x + 1] = 'JR'
    # pools of light: in front of every door and around every hint lectern
    lights = []
    for y in range(H):
        for x in range(W):
            if g[y][x] == 'D':
                lights.append((x, y + 1))
            elif g[y][x] == 'Q':
                lights.append((x, y))
    for y in range(H):
        for x in range(W):
            if g[y][x] not in ('.', 'h'):
                continue
            d = min(abs(x - lx) + abs(y - ly) for lx, ly in lights)
            if d <= 2:
                g[y][x] = ('l2' if d <= 1 else 'l1') + ('s' if g[y][x] == 'h' else '')
    legend = {
        'l1': (n('floor_lit1'), 0, 3), 'l2': (n('floor_lit2'), 0, 3),
        'l1s': (n('floor_lit1_sh'), 0, 3), 'l2s': (n('floor_lit2_sh'), 0, 3),
        '#': (n('void'), 1, 0), 't': (n('wall_top'), 1, 0), 'p': (n('wallpaper'), 1, 0),
        'w': (n('wainscot'), 1, 0), 'L': (n('side_l'), 1, 0), 'R': (n('side_r'), 1, 0),
        'b': (n('bottom'), 1, 0), '.': (n('floor'), 0, 3), 'h': (n('floor_sh'), 0, 3),
        'c': (n('carpet'), 0, 3), 'g': (n('floor_ghost'), 0, 3),
        'D': (n('door_n'), 0, 3), 'n': (n('door_n_top'), 1, 0), 'S': (n('door_s'), 0, 3),
        'Q': (n('lectern'), 1, 3), 'C': (n('candle'), 1, 3), 'E': (n('ped'), 1, 3),
        'G': (n('painting_ghost'), 1, 0), 'K': (n('curtain_l'), 1, 0), 'J': (n('curtain_r'), 1, 0),
        'Z': (0x21b, 1, 3), 'JL': (n('jamb_l'), 1, 0), 'JR': (n('jamb_r'), 1, 0),
        '1': (0x205, 0, 3), '2': (0x206, 0, 3), '3': (0x207, 0, 3),
        '4': (0x20d, 1, 0), '5': (0x20e, 1, 0), '6': (0x20f, 1, 0),
    }
    legend.update(extra)
    # the door_n_top under each plaque: plaques sit right above the arch -> keep plaque
    rows = []
    keymap = {}
    for y in range(H):
        row = []
        for x in range(W):
            k = g[y][x]
            if k not in keymap:
                keymap[k] = chr(0x100 + len(keymap))
            row.append(keymap[k])
        rows.append(''.join(row))
    leg2 = {keymap[k]: v for k, v in legend.items() if k in keymap}
    missing = [k for k in keymap if k not in legend]
    assert not missing, missing
    build_map(LAYOUT, rows, leg2, border=n('void'))
    write_events(g)


def write_events(g, exit_y=YE + 8):
    d = json.load(open(MAP))
    cx = 18
    warps = []      # (name, x, y, dest_name)

    def W_(name, x, y, dest):
        warps.append((name, x, y, dest))
    # 0-2: exit to Hearthome City (warp 12 of the city points to warp 0)
    for i, x in enumerate((cx - 1, cx, cx + 1)):
        warps.append(('exit%d' % i, x, exit_y, None))
    # entrance hall <-> R1
    W_('E_n', cx, YE + 2, 'R1_s')
    W_('R1_s', cx, Y1 + 9, 'E_n')
    # R1: left (STAR) correct -> R2, right (MOON) -> S1 (trainer room, right)
    W_('R1_l', X0 + 3, Y1 + 2, 'R2_s'); W_('R2_s', cx, Y2 + 9, 'R1_l')
    W_('R1_r', X0 + 9, Y1 + 2, 'S1_s'); W_('S1_s', 31, Y1 + 9, 'R1_r')
    # R2: right (EYE) correct -> R3, left (FLAME) -> S2 (left)
    W_('R2_r', X0 + 9, Y2 + 2, 'R3_s'); W_('R3_s', cx, Y3 + 9, 'R2_r')
    W_('R2_l', X0 + 3, Y2 + 2, 'S2_s'); W_('S2_s', 5, Y2 + 9, 'R2_l')
    # R3: left (STAR) correct -> Fantina, right (FLAME) -> S3 (right)
    W_('R3_l', X0 + 3, Y3 + 2, 'F_s'); W_('F_s', cx, YF + 11, 'R3_l')
    W_('R3_r', X0 + 9, Y3 + 2, 'S3_s'); W_('S3_s', 31, Y3 + 9, 'R3_r')
    idx = {w[0]: i for i, w in enumerate(warps)}
    out = []
    for name, x, y, dest in warps:
        if dest is None:
            out.append({'x': x, 'y': y, 'elevation': 0, 'dest_map': 'MAP_HEARTHOME_CITY_SINNOH', 'dest_warp_id': '12'})
        else:
            out.append({'x': x, 'y': y, 'elevation': 0, 'dest_map': 'MAP_HEARTHOME_CITY_GYM_SINNOH',
                        'dest_warp_id': str(idx[dest])})
    d['warp_events'] = out
    # objects: keep order (local IDs), move them
    objs = d['object_events']
    pos = {
        'HearthomeCity_Gym_EventScript_Chance': (X0 + 10, Y1 + 5, 'MOVEMENT_TYPE_FACE_LEFT', '3'),     # R1
        'HearthomeCity_Gym_EventScript_Donny': (31, Y1 + 4, 'MOVEMENT_TYPE_FACE_DOWN', '4'),          # S1
        'HearthomeCity_Gym_EventScript_Catherine': (X0 + 2, Y2 + 4, 'MOVEMENT_TYPE_FACE_RIGHT', '3'), # R2
        'HearthomeCity_Gym_EventScript_Molly': (5, Y2 + 4, 'MOVEMENT_TYPE_FACE_DOWN', '4'),           # S2
        'HearthomeCity_Gym_EventScript_Allen': (X0 + 4, Y3 + 5, 'MOVEMENT_TYPE_FACE_DOWN', '2'),     # R3
        'HearthomeCity_Gym_EventScript_Mackenzie': (31, Y3 + 4, 'MOVEMENT_TYPE_FACE_DOWN', '4'),      # S3
        'SE_EventScript_SinnohLeader_Fantina': (cx, 4, 'MOVEMENT_TYPE_FACE_DOWN', '0'),
        'HearthomeCity_Gym_EventScript_PtGymGuide': (cx + 2, YE + 7, 'MOVEMENT_TYPE_FACE_DOWN', '0'),
    }
    for o in objs:
        x, y, mv, sight = pos[o['script']]
        o['x'], o['y'], o['movement_type'] = x, y, mv
        o['elevation'] = 3
        if o['trainer_type'] != 'TRAINER_TYPE_NONE':
            o['trainer_sight_or_berry_tree_id'] = sight
    # bg events: statues + hint lecterns
    bg = [
        {'type': 'sign', 'x': cx - 3, 'y': YE + 6, 'elevation': 0, 'player_facing_dir': 'BG_EVENT_PLAYER_FACING_ANY', 'script': 'HearthomeCity_Gym_EventScript_PtGymStatue'},
        {'type': 'sign', 'x': cx + 3, 'y': YE + 6, 'elevation': 0, 'player_facing_dir': 'BG_EVENT_PLAYER_FACING_ANY', 'script': 'HearthomeCity_Gym_EventScript_PtGymStatue'},
        {'type': 'sign', 'x': cx - 2, 'y': Y1 + 8, 'elevation': 0, 'player_facing_dir': 'BG_EVENT_PLAYER_FACING_ANY', 'script': 'HearthomeCity_Gym_EventScript_HintRoom1'},
        {'type': 'sign', 'x': cx - 2, 'y': Y2 + 8, 'elevation': 0, 'player_facing_dir': 'BG_EVENT_PLAYER_FACING_ANY', 'script': 'HearthomeCity_Gym_EventScript_HintRoom2'},
        {'type': 'sign', 'x': cx - 2, 'y': Y3 + 8, 'elevation': 0, 'player_facing_dir': 'BG_EVENT_PLAYER_FACING_ANY', 'script': 'HearthomeCity_Gym_EventScript_HintRoom3'},
    ]
    d['bg_events'] = bg
    d['coord_events'] = []
    open(MAP, 'w').write(json.dumps(d, indent=2, ensure_ascii=False) + '\n')
    print('warps:')
    for i, (name, x, y, dest) in enumerate(warps):
        print(' ', i, name, (x, y), '->', dest)


# ------------------------------------------------------------------ Emerald dressing (Petalburg Gym)
# Base: Emerald's Petalburg Gym, the GBA gym built of rooms joined by doors with a nameplate
# over each door. Its plank floor, lattice wall, door, door lintel, nameplate, the shadow the
# wall casts on the floor and the black between rooms are copied and toned to Platinum's dark
# violet (tint below). The nameplates carry Fantina's symbols; paintings, candles, lecterns,
# curtains and the carpet runner keep their drawn art, now laid over Petalburg's floor/wall.
PET = 'PetalburgCity_Gym'
PET_AVOID = {0x207, 0x21D, 0x21E, 0x21F, 0x218, 0x220} | set(range(0x228, 0x240)) | set(range(0x241, 0x260))


def violet(c):
    r, g, b = c
    L = 0.30 * r + 0.55 * g + 0.15 * b
    q = lambda v: max(0, min(248, int(v) // 8 * 8))
    return (q(L * 0.62 + 10), q(L * 0.50 + 6), q(L * 0.86 + 22))


def main_frlg():
    import gbaref as G
    from gymkit import build_cells, write_metatile_defs
    global floor, wallpaper, wainscot
    bg = lambda *a, **k: Canvas(0)
    floor_full = floor
    floor, wallpaper, wainscot = bg, bg, bg          # the drawn props become overlays
    g = plan()
    cx = 18
    sym = {Y1: ('star', 'moon'), Y2: ('flame', 'eye'), Y3: ('star', 'flame')}
    ts = Tileset(TS)
    ts.free_unused(set())
    src = G.source_for(PET)
    imp = G.Importer(ts, G.free_slots({PG, PS}), tint=violet)
    table = G.learn(src, [PET], lambda m, c, b: 'W' if c else 'F', ext=True, edge='W')
    cls = [['W' if ch in '#tpwLRbnDS123456' else 'F' for ch in r] for r in g]
    flb = G.base(imp.layers(src, 0x201))
    pnl = G.base(imp.layers(src, 0x20B))
    special = {}
    A = lambda name, mid, col=1, el=0, mb=0: (imp.add(name, src, mid, mb), col, el)

    def over(name, ground, canvas, pal, col, el, mb=0, top=False):
        if name not in ts.names:
            ts.add(name, [ground, None, (canvas, pal)] if top else [ground, (canvas, pal), None], mb)
        return (ts.names[name], col, el)
    # doors: Petalburg's lintel + door in the two wall rows, nameplate in the top row
    for y in range(H):
        for x in range(W):
            if g[y][x] != 'D':
                continue
            special[(x, y)] = A('door', 0x220, 0, 3, 0x60)
            special[(x, y - 1)] = A('door_top', 0x218)
            y0 = y - 2
            symbol = None
            for yy, (a, b) in sym.items():
                if y0 == yy:
                    symbol = a if x == X0 + 3 else b
            special[(x - 1, y0)] = A('plate_l', 0x21D)
            special[(x + 1, y0)] = A('plate_r', 0x21F)
            if symbol:
                c = Canvas(0); c.rect(1, 2, 14, 13, K1); c.rect(1, 2, 14, 2, GOLD); c.rect(1, 13, 14, 13, GOLD)
                draw_symbol(c, symbol, 3, 3)
                special[(x, y0)] = over('plate_' + symbol, G.base(imp.layers(src, 0x21E)), c, PS, 1, 0)
            else:
                special[(x, y0)] = A('plate', 0x21E)
    # props on the wall row and on the floor
    for (x, y), nm in (((cx, Y1 + 1), 'moon'), ((cx, Y2 + 1), 'eye'), ((cx, Y3 + 1), 'ghost')):
        special[(x, y)] = over('painting_' + nm, pnl, painting(nm), PS, 1, 0)
    for x0, y0 in ((27, Y1), (1, Y2), (27, Y3)):
        for x in (x0 + 2, x0 + 6):
            special[(x, y0 + 1)] = over('painting_ghost', pnl, painting('ghost'), PS, 1, 0)
        special[(x0 + 2, y0 + 5)] = over('floor_ghost', flb, shadow_ghost(), PG, 0, 3)
    for x in (X0 + 2, X0 + 10):
        special[(x, 1)] = over('painting_ghost', pnl, painting('ghost'), PS, 1, 0)
        special[(x, YE + 1)] = over('painting_ghost', pnl, painting('ghost'), PS, 1, 0)
        for y in (4, 8):
            special[(x, y)] = over('candle', flb, candle_top(), PG, 1, 3, top=True)
            special[(x, y + 1)] = over('ped', flb, pedestal_base(), PG, 1, 3)
    special[(X0 + 1, 1)] = (ts.add('curtain_l', [(curtain(False), PG), None, None]) if 'curtain_l' not in ts.names else ts.names['curtain_l'], 1, 0)
    special[(X0 + 11, 1)] = (ts.add('curtain_r', [(curtain(True), PG), None, None]) if 'curtain_r' not in ts.names else ts.names['curtain_r'], 1, 0)
    special[(X0 + 4, 6)] = over('floor_ghost', flb, shadow_ghost(), PG, 0, 3)
    special[(X0 + 8, 7)] = over('floor_ghost', flb, shadow_ghost(), PG, 0, 3)
    special[(X0 + 2, Y1 + 5)] = over('floor_ghost', flb, shadow_ghost(), PG, 0, 3)
    special[(X0 + 10, Y2 + 5)] = over('floor_ghost', flb, shadow_ghost(), PG, 0, 3)
    for x in (X0 + 1, X0 + 11):              # R3: candles on FLAME pedestals (the false door)
        special[(x, Y3 + 3)] = over('candle', flb, candle_top(), PG, 1, 3, top=True)
        special[(x, Y3 + 4)] = over('ped_flame', flb, pedestal_base('flame'), PS, 1, 3)
    for y0 in (Y3, Y2, Y1):                  # hint lecterns
        special[(cx - 2, y0 + 8)] = over('lectern', flb, lectern(), PG, 1, 3)
    # carpet runner (drawn) up the main rooms
    if 'carpet' not in ts.names:
        ts.add('carpet', [(carpet('lr'), PG), None, None])
    for y in range(H):
        if g[y][cx] in 'c':
            special.setdefault((cx, y), (ts.names['carpet'], 0, 3))
    # south doors: a dark threshold in the bottom wall
    for y in range(H):
        for x in range(W):
            if g[y][x] == 'S':
                c = floor_full()
                for yy in range(16):
                    for xx in range(16):
                        c.p[yy][xx] = K1 if yy > 9 else (K2 if yy > 4 else K3)
                c.vline(0, 0, 15, GD); c.vline(15, 0, 15, GD)
                special[(x, y)] = over('door_s', None, c, PG, 0, 3, 0x65)
    # statues and exit mat (FRLG three-wide mat, untinted)
    for x in (cx - 3, cx + 3):
        special[(x, YE + 5)] = over('statue_top', flb, None, 0, 0, 3) if False else None
    ts.add('statue_top', [flb, None, ('raw', [0x0001, 0x0002, 0x0011, 0x0012])], 0)
    ts.add('statue_base', [flb, ('raw', [0x0021, 0x0022, 0x0031, 0x0032]), None], 0)
    for x in (cx - 3, cx + 3):
        special[(x, YE + 5)] = (ts.names['statue_top'], 0, 3)
        special[(x, YE + 6)] = (ts.names['statue_base'], 1, 3)
    imp.tint = None
    cel = G.source_for('CeladonCity_Gym_Frlg')
    for i, x in enumerate((cx - 1, cx, cx + 1)):
        special[(x, YE + 8)] = (flb and ts.names.get('_'), 0, 3) if False else special.get((x, YE + 8), None)
        special[(x, YE + 9)] = (imp.add('mat%d' % i, cel, 0x174 + i, 0x65), 0, 3)
        special.pop((x, YE + 8), None)
    imp.tint = violet
    special = {k: v for k, v in special.items() if v is not None}
    # walls by hand from Petalburg's pieces: top edge, two rows of lattice panel, the shadow
    # the wall casts on the floor, the shaded west column, black between rooms
    rows = []
    for y in range(H):
        row = []
        for x in range(W):
            if (x, y) in special:
                row.append(special[(x, y)]); continue
            ch = g[y][x]
            west, east = g[y][x - 1] if x else '#', g[y][x + 1] if x + 1 < W else '#'
            if ch == 't':
                mid = 0x202 if west == '#' else 0x204 if east == '#' else 0x203
                row.append(A('w_%x' % mid, mid))
            elif ch in 'pwnL R'.replace(' ', '') and g[y - 1][x] in 'tpwn' + 'AB' and ch not in 'LR':
                mid = 0x20A if west in '#' else 0x20C if east in '#' else 0x20B
                row.append(A('w_%x' % mid, mid))
            elif ch in 'LRb#':
                row.append((0x000, 1, 0))
            elif ch in 'pw':
                row.append(A('w_20b', 0x20B))
            else:            # floor
                if ch == 'h' or g[y - 1][x] in 'w':
                    mid = 0x212 if west in 'LR' else 0x214 if east in 'LR' else 0x213
                elif west in 'LR':
                    mid = 0x209
                else:
                    mid = 0x201
                row.append(A('f_%x' % mid, mid, 0, 3))
        rows.append(row)
    for y in range(H):        # exit row: plain floor where the old mat was
        for x in (cx - 1, cx, cx + 1):
            if g[y][x] in '123':
                rows[y][x] = (imp.add('f_201', src, 0x201, 0), 0, 3)
    print('palette slots:', sorted(imp.colors), '+', PG, PS)
    pals = imp.palettes(); pals[PG] = GHOST; pals[PS] = SYMB
    ts.save(pals)
    write_metatile_defs('data/maps/HearthomeCity_Gym_sinnoh', 'HearthomeGym', ts.names)
    build_cells(LAYOUT, rows, border=0x000)
    write_events(g, exit_y=YE + 9)


# ------------------------------------------------------------------ v3: the violet hall, detailed
# Back to the drawn violet hall (violet panelled walls, maroon wainscot, dark stone slabs), with
# more relief per tile after the FRLG/Emerald interiors: each wall panel has a lit top/left edge
# and a dark lower/right edge, the wainscot a gilded cap and a short shadow on the floor below,
# the slabs bevelled joints (light above, dark below) instead of black lines, and four slab
# variants (plain, worn, a reflection, a hairline crack). Doors, door lintels and nameplates are
# still Petalburg's (violet), with gold pilasters where they meet the wainscot.
def slab(v=0, shadow=0, lit=0):
    c = Canvas(K2)
    for y in range(16):
        for x in range(16):
            if y % 8 == 7 or x % 8 == 7:
                c.px(x, y, K1 if (x + y) % 2 == 0 else K2)      # joint: soft, dithered
            elif y % 8 == 0 or x % 8 == 0:
                c.px(x, y, K3)                                  # bevel catches the light
    if v == 1:                                                  # worn
        for x, y in ((3, 3), (4, 3), (3, 4), (11, 10), (12, 11), (10, 12), (5, 12)):
            c.px(x, y, K3)
    elif v == 2:                                                # reflection
        for i in range(4):
            c.px(2 + i, 5 - i, K4); c.px(3 + i, 5 - i, K3)
        c.px(12, 11, K4)
    elif v == 3:                                                # hairline crack
        for x, y in ((9, 2), (10, 3), (10, 4), (11, 5), (4, 10), (5, 11)):
            c.px(x, y, K1)
    if lit:
        up = {K1: K2 if lit == 1 else K3, K2: K3 if lit == 1 else K4, K3: K4 if lit == 1 else K5, K4: K5 if lit == 1 else K6}
        for y in range(16):
            for x in range(16):
                c.p[y][x] = up.get(c.p[y][x], c.p[y][x])
    for y in range(shadow):                                     # short shadow under the wainscot
        for x in range(16):
            if y == 0 or (y == 1 and (x + y) % 2 == 0):
                c.p[y][x] = K1
            elif y < shadow:
                c.p[y][x] = {K3: K2, K4: K3}.get(c.p[y][x], c.p[y][x])
    return c


def wallpaper3():
    c = Canvas(K3)
    c.hline(0, 15, 0, K2)
    for x0 in (0, 8):                                           # two raised panels per tile
        c.rect(x0 + 1, 2, x0 + 6, 13, K4)
        c.hline(x0 + 1, x0 + 6, 2, K6); c.vline(x0 + 1, 2, 13, K5)       # lit edge
        c.hline(x0 + 1, x0 + 6, 13, K2); c.vline(x0 + 6, 3, 13, K2)      # shaded edge
        c.px(x0 + 3, 5, K5); c.px(x0 + 4, 9, K3)
    c.hline(0, 15, 15, K2)
    return c


def wainscot3():
    c = Canvas(MM)
    c.hline(0, 15, 0, GD); c.hline(0, 15, 1, GL); c.hline(0, 15, 2, GD)
    for x0 in (0, 8):
        c.rect(x0 + 1, 4, x0 + 6, 11, MM)
        c.hline(x0 + 1, x0 + 6, 4, ML); c.vline(x0 + 1, 4, 11, ML)
        c.hline(x0 + 1, x0 + 6, 11, MD); c.vline(x0 + 6, 5, 11, MD)
    c.hline(0, 15, 13, MD); c.hline(0, 15, 14, K1); c.hline(0, 15, 15, K1)
    return c


def jamb3(right):
    c = wainscot3()
    x0 = 0 if right else 12
    c.rect(x0, 0, x0 + 3, 15, GD); c.rect(x0 + 1, 0, x0 + 2, 15, GL)
    c.vline(x0 + (3 if right else 0), 0, 15, K1)
    return c


def pjamb3(right):
    c = wallpaper3()
    x0 = 0 if right else 12
    c.rect(x0, 0, x0 + 3, 15, GD); c.rect(x0 + 1, 0, x0 + 2, 15, GL)
    c.vline(x0 + (3 if right else 0), 0, 15, K1)
    c.rect(x0, 4, x0 + 3, 6, FO); c.px(x0 + 1, 3, FY); c.px(x0 + 2, 3, FY)       # sconce
    return c


def wall_top3():
    c = Canvas(K3)
    c.hline(0, 15, 0, K1); c.hline(0, 15, 1, K5); c.hline(0, 15, 2, K4)      # cornice, lit from above
    for x in range(0, 16, 4):
        c.vline(x, 4, 12, K2); c.vline(x + 1, 4, 12, K4)
    c.hline(0, 15, 13, K2); c.hline(0, 15, 14, K1); c.hline(0, 15, 15, K2)
    return c


def scaled_symbol(c, sym, x0, y0, size=14):
    rows, leg = SYMBOLS[sym]
    for y in range(size):
        for x in range(size):
            ch = rows[y * 10 // size][x * 10 // size]
            if ch in leg:
                c.px(x0 + x, y0 + y, leg[ch])


def big_plate(sym, part):
    """Wide gold plate over a door, 3 tiles (part 0/1/2 = west/middle/east), big symbol."""
    cv = Canvas(K1)
    x0 = -16 * part
    cv.rect(x0 + 1, 0, x0 + 46, 15, GOLD); cv.rect(x0 + 2, 1, x0 + 45, 14, K1)
    cv.hline(x0 + 2, x0 + 45, 1, K2)
    for x, y in ((x0 + 1, 0), (x0 + 46, 0), (x0 + 1, 15), (x0 + 46, 15)):
        cv.px(x, y, SIL)
    if part == 1:
        scaled_symbol(cv, sym, 1, 1)
    else:
        cv.px(8, 7, SIL); cv.px(8, 8, K4)
    return cv


def main_v3():
    import gbaref as G
    from gymkit import build_cells, write_metatile_defs
    g = plan()
    cx = 18
    sym = {Y1: ('star', 'moon'), Y2: ('flame', 'eye'), Y3: ('star', 'flame')}
    ts = Tileset(TS)
    ts.free_unused(set())
    src = G.source_for(PET)
    imp = G.Importer(ts, G.free_slots({PG, PS}), tint=violet)
    A = lambda name, mid, col=1, el=0, mb=0: (imp.add(name, src, mid, mb), col, el)
    q = lambda c: (c, PG)
    names = {}

    def T(name, layers, mb=0):
        if name not in ts.names:
            ts.add(name, layers, mb)
        return ts.names[name]
    for v in range(4):
        for sh in (0, 3):
            for lit in (0, 1, 2):
                T('slab%d_%d_%d' % (v, sh, lit), [q(slab(v, sh, lit)), None, None])
    T('wall_top', [q(wall_top3()), None, None]); T('wallpaper', [q(wallpaper3()), None, None])
    T('wainscot', [q(wainscot3()), None, None])
    T('side_l', [q(side_wall(False)), None, None]); T('side_r', [q(side_wall(True)), None, None])
    T('bottom', [q(bottom_wall()), None, None]); T('void', [q(Canvas(K1)), None, None])
    T('jamb_l', [q(jamb3(False)), None, None]); T('jamb_r', [q(jamb3(True)), None, None])
    T('pjamb_l', [q(pjamb3(False)), None, None]); T('pjamb_r', [q(pjamb3(True)), None, None])
    T('carpet', [q(carpet('lr')), None, None])
    T('curtain_l', [q(curtain(False)), None, None]); T('curtain_r', [q(curtain(True)), None, None])
    sl = lambda x, y, sh=0, lit=0: ts.names['slab%d_%d_%d' % ((x * 7 + y * 3 + (x * y) % 5) % 4 if (x * 5 + y) % 3 else 0, sh, lit)]
    flat = ('raw', [e for e in struct.unpack_from('<4H', bytes(ts.mt), (ts.names['slab0_0_0'] - 0x200) * 24)])

    def over(name, canvas, pal, top=False, base_name='slab0_0_0'):
        base = ('mt', ts.names[base_name], 0)
        return T(name, [base, None, (canvas, pal)] if top else [base, (canvas, pal), None])
    lights = []
    for y in range(H):
        for x in range(W):
            if g[y][x] == 'D':
                lights.append((x, y + 1))
    for y0 in (Y3, Y2, Y1):
        lights.append((cx - 2, y0 + 8))
    rows = []
    for y in range(H):
        row = []
        for x in range(W):
            ch = g[y][x]
            west, east = g[y][x - 1] if x else '#', g[y][x + 1] if x + 1 < W else '#'
            if ch == 't': row.append((ts.names['wall_top'], 1, 0))
            elif ch in 'pABn': row.append((ts.names['wallpaper'], 1, 0))
            elif ch == 'w': row.append((ts.names['wainscot'], 1, 0))
            elif ch == 'L': row.append((ts.names['side_l'], 1, 0))
            elif ch == 'R': row.append((ts.names['side_r'], 1, 0))
            elif ch == 'b' or ch in '456': row.append((ts.names['bottom'], 1, 0))
            elif ch == '#': row.append((ts.names['void'], 1, 0))
            elif ch == 'c': row.append((ts.names['carpet'], 0, 3))
            elif ch in '.h123':
                d = min(abs(x - lx) + abs(y - ly) for lx, ly in lights)
                lit = 2 if d == 0 else 1 if d == 1 else 0
                row.append((sl(x, y, 3 if ch == 'h' else 0, lit), 0, 3))
            elif ch in 'DS':
                row.append(None)
            else:
                raise SystemExit((x, y, ch))
        rows.append(row)
    # doors (Petalburg), their lintel in the wallpaper row, nameplate in the top row, pilasters
    for y in range(H):
        for x in range(W):
            if g[y][x] != 'D':
                continue
            lat = {violet(c) for c in ((139, 74, 41), (172, 106, 65), (205, 139, 98), (255, 213, 156))}   # the lattice's wood
            rows[y][x] = (T('door', [q(wainscot3()), imp.flat(src, 0x220, drop=lat), None], 0x60), 0, 3)
            rows[y - 1][x] = (T('door_top', [q(wallpaper3()), imp.flat(src, 0x218, drop=lat), None]), 1, 0)
            rows[y][x - 1] = (ts.names['jamb_l'], 1, 0); rows[y][x + 1] = (ts.names['jamb_r'], 1, 0)
            rows[y - 1][x - 1] = (ts.names['pjamb_l'], 1, 0); rows[y - 1][x + 1] = (ts.names['pjamb_r'], 1, 0)
            y0 = y - 2
            symbol = None
            for yy, (a, b) in sym.items():
                if y0 == yy:
                    symbol = a if x == X0 + 3 else b
            if symbol:          # a wide gold plate with a big symbol (no Petalburg nameplate)
                for k in range(3):
                    rows[y0][x - 1 + k] = (T('plate_%s_%d' % (symbol, k), [(big_plate(symbol, k), PS), None, None]), 1, 0)
    for y in range(H):                     # south doors: a dark threshold in the bottom wall
        for x in range(W):
            if g[y][x] == 'S':
                c = slab()
                for yy in range(16):
                    for xx in range(16):
                        c.p[yy][xx] = K1 if yy > 9 else (K2 if yy > 4 else K3)
                c.vline(0, 0, 15, GD); c.vline(15, 0, 15, GD)
                rows[y][x] = (T('door_s', [q(c), None, None], 0x65), 0, 3)
    # props
    P_ = lambda name, canvas, pal, top=False: over(name, canvas, pal, top)
    wp = lambda name, canvas: T(name, [('mt', ts.names['wallpaper'], 0), (canvas, PS), None])
    global wallpaper, floor
    wallpaper_bg, floor_bg = (lambda *a, **k: Canvas(0)), (lambda *a, **k: Canvas(0))
    wallpaper, floor = wallpaper_bg, floor_bg
    for (x, y), nm in (((cx, Y1 + 1), 'moon'), ((cx, Y2 + 1), 'eye'), ((cx, Y3 + 1), 'ghost')):
        rows[y][x] = (wp('painting_' + nm, painting(nm)), 1, 0)
    for x0, y0 in ((27, Y1), (1, Y2), (27, Y3)):
        for x in (x0 + 2, x0 + 6):
            rows[y0 + 1][x] = (wp('painting_ghost', painting('ghost')), 1, 0)
        rows[y0 + 5][x0 + 2] = (P_('floor_ghost', shadow_ghost(), PG), 0, 3)
    for x in (X0 + 2, X0 + 10):
        rows[1][x] = (wp('painting_ghost', painting('ghost')), 1, 0)
        rows[YE + 1][x] = (wp('painting_ghost', painting('ghost')), 1, 0)
        for y in (4, 8):
            rows[y][x] = (P_('candle', candle_top(), PG, top=True), 1, 3)
            rows[y + 1][x] = (P_('ped', pedestal_base(), PG), 1, 3)
    rows[1][X0 + 1] = (ts.names['curtain_l'], 1, 0); rows[1][X0 + 11] = (ts.names['curtain_r'], 1, 0)
    for (x, y) in ((X0 + 4, 6), (X0 + 8, 7), (X0 + 2, Y1 + 5), (X0 + 10, Y2 + 5)):
        rows[y][x] = (P_('floor_ghost', shadow_ghost(), PG), 0, 3)
    for x in (X0 + 1, X0 + 11):
        rows[Y3 + 3][x] = (P_('candle', candle_top(), PG, top=True), 1, 3)
        rows[Y3 + 4][x] = (P_('ped_flame', pedestal_base('flame'), PS), 1, 3)
    for y0 in (Y3, Y2, Y1):
        rows[y0 + 8][cx - 2] = (P_('lectern', lectern(), PG), 1, 3)
    T('statue_top', [('mt', ts.names['slab0_0_0'], 0), None, ('raw', [0x0001, 0x0002, 0x0011, 0x0012])])
    T('statue_base', [('mt', ts.names['slab0_0_0'], 0), ('raw', [0x0021, 0x0022, 0x0031, 0x0032]), None])
    for x in (cx - 3, cx + 3):
        rows[YE + 5][x] = (ts.names['statue_top'], 0, 3); rows[YE + 6][x] = (ts.names['statue_base'], 1, 3)
    imp.tint = None
    cel = G.source_for('CeladonCity_Gym_Frlg')
    for i, x in enumerate((cx - 1, cx, cx + 1)):
        rows[YE + 9][x] = (imp.add('mat%d' % i, cel, 0x174 + i, 0x65), 0, 3)
    print('palette slots:', sorted(imp.colors), '+', PG, PS)
    pals = imp.palettes(); pals[PG] = GHOST; pals[PS] = SYMB
    ts.save(pals)
    write_metatile_defs('data/maps/HearthomeCity_Gym_sinnoh', 'HearthomeGym', ts.names)
    build_cells(LAYOUT, rows, border=ts.names['void'])
    write_events(g, exit_y=YE + 9)


if __name__ == '__main__':
    main_v3()
