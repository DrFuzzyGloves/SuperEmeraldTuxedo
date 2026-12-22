#!/usr/bin/env python3
"""Check that docs/se/pokedex.html shows the wild encounters the ROM loads.

Run from the repo root after `make` and gen_docs.py:
    python3 tools/sfr/se/verify_docs_wild.py [pokeemerald.elf pokeemerald.gba]

Reads gWildMonHeaders from the built ROM (map, time of day, method, species,
levels), applies the same choice the game makes (first table of a map; for a
Sinnoh map with a second table, that one after the League) and compares every
(species, map, method, level range) with the guide's tables.
"""
import json, os, re, struct, subprocess, sys
from collections import defaultdict

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')
os.chdir(ROOT)
elf = sys.argv[1] if len(sys.argv) > 2 else 'pokeemerald.elf'
gba = sys.argv[2] if len(sys.argv) > 2 else 'pokeemerald.gba'
rom = open(gba, 'rb').read()
syms = {}
for line in subprocess.run(['arm-none-eabi-nm', '-S', elf], capture_output=True, text=True).stdout.splitlines():
    p = line.split()
    if len(p) == 4:
        syms[p[3]] = (int(p[0], 16), int(p[1], 16))
def rd(addr, n):
    o = addr - 0x08000000
    return rom[o:o + n]

# species numbers -> canonical names
num2name = {}
for m in re.finditer(r'\b(SPECIES_\w+)\s*=\s*(\d+)\s*,', open('include/constants/species.h').read()):
    num2name.setdefault(int(m.group(2)), m.group(1))
# map group/num -> MAP_ constant
mapid = {}
for m in re.finditer(r'\b(MAP_\w+)\s*=\s*\((\d+)\s*\|\s*\((\d+)\s*<<\s*8\)\)', open('include/constants/map_groups.h').read()):
    mapid[(int(m.group(3)), int(m.group(2)))] = m.group(1)

METHODS = ['land_mons', 'water_mons', 'rock_smash_mons', 'fishing_mons', 'hidden_mons']
COUNTS = {'land_mons': 12, 'water_mons': 5, 'rock_smash_mons': 5, 'fishing_mons': 10, 'hidden_mons': 3}
base, size = syms['gWildMonHeaders']
HS = 4 + 4 * 5 * 4
headers = []
for i in range(size // HS):
    h = rd(base + i * HS, HS)
    g, n = h[0], h[1]
    if g == 0xFF:
        break
    times = []
    for t in range(4):
        ptrs = struct.unpack_from('<5I', h, 4 + t * 20)
        tm = {}
        for k, ptr in zip(METHODS, ptrs):
            if not ptr:
                continue
            rate, mons = struct.unpack('<B3xI', rd(ptr, 8))
            tm[k] = [struct.unpack_from('<BBH', rd(mons + j * 4, 4)) for j in range(COUNTS[k])]
        times.append(tm)
    headers.append((g, n, times))

# What the game reads: first header per map, plus the next one for a Sinnoh map (after the League).
rom_rows = set()
rom_lv = {}
seen = set()
for i, (g, n, times) in enumerate(headers):
    m = mapid.get((g, n))
    if m is None:
        continue
    if (g, n) in seen and 'ALTERING' not in m and 'PAL_PARK' not in m:
        prev = headers[i - 1]
        if not ((prev[0], prev[1]) == (g, n) and m.endswith('_SINNOH')):
            continue
    seen.add((g, n))
    for tm in times:
        for k, mons in tm.items():
            for lo, hi, sp in mons:
                if sp == 0:
                    continue
                key = (num2name.get(sp, sp), m, k)
                rom_rows.add(key)
                a = rom_lv.setdefault(key, [lo, hi]); a[0] = min(a[0], lo); a[1] = max(a[1], hi)

page = open('docs/se/pokedex.html').read()
data = json.loads(re.search(r'const DATA = (\{.*?\});\n', page, re.S).group(1))
METH = {'Grass/Cave': 'land_mons', 'Surfing': 'water_mons', 'Rock Smash': 'rock_smash_mons', 'Hidden': 'hidden_mons',
        'Old Rod': 'fishing_mons', 'Good Rod': 'fishing_mons', 'Super Rod': 'fishing_mons'}
# place names in the guide are display names; compare on the map directory part
dir2map = {}
for d in os.listdir('data/maps'):
    p = 'data/maps/%s/map.json' % d
    if os.path.exists(p):
        j = json.load(open(p))
        sub = re.sub(r'_(sinnoh|hns|Frlg)$', '', d)
        dir2map[re.sub(r'([a-z])([A-Z0-9])', r'\1 \2', sub).replace('_', ' ')] = j['id']
doc_rows = set()
doc_lv = {}
for s in data['species']:
    for r in s['loc']:
        m = r[7]
        if m:
            key = (s['k'], m, METH.get(r[3], r[3]))
            doc_rows.add(key)
            a = doc_lv.setdefault(key, [r[4], r[5]]); a[0] = min(a[0], r[4]); a[1] = max(a[1], r[5])
only_rom = rom_rows - doc_rows
only_doc = doc_rows - rom_rows
print('ROM rows %d, guide rows %d' % (len(rom_rows), len(doc_rows)))
print('in the ROM but not in the guide: %d' % len(only_rom))
for x in sorted(only_rom)[:20]:
    print('  ', x)
print('in the guide but not in the ROM: %d' % len(only_doc))
for x in sorted(only_doc)[:20]:
    print('  ', x)
lv_diff = [k for k in rom_rows & doc_rows if rom_lv[k] != doc_lv[k]]
print('level ranges that differ: %d' % len(lv_diff))
for k in sorted(lv_diff)[:20]:
    print('  ', k, 'ROM', rom_lv[k], 'guide', doc_lv[k])
sys.exit(1 if only_rom or only_doc or lv_diff else 0)
