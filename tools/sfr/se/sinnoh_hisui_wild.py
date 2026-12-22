#!/usr/bin/env python3
"""Super Emerald: Hisuian forms live in Sinnoh, where Legends: Arceus has them.

Run from the repo root:  python3 tools/sfr/se/sinnoh_hisui_wild.py

Legends: Arceus areas -> Sinnoh maps:
  Obsidian Fieldlands = Routes 201-205, Lake Verity     Crimson Mirelands = Routes 212-214
  Cobalt Coastlands   = Veilstone Cape (214), 213, 222   Coronet Highlands = Mt. Coronet, 210-211
  Alabaster Icelands  = Routes 216-217, Lake Acuity

Each species takes one slot of the map's normal table (from arrival in Sinnoh) and the same
slot of its *_PostLeague_Sinnoh copy. The slot is one whose species also has another slot in
that table, so every species of the map keeps at least one slot; the level range is the
slot's, so the map's level curve does not change. In Sinnoh, Qwilfish is the Hisuian one.
Re-running is safe: a species already in a table is left where it is.
"""
import json, os, collections

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')
os.chdir(ROOT)
PATH = 'src/data/wild_encounters.json'

ADDITIONS = [
    ('SPECIES_STANTLER', 'MAP_ROUTE202_SINNOH', 'land_mons', 'Fieldlands; evolves into Wyrdeer'),
    ('SPECIES_BASCULIN_WHITE_STRIPED', 'MAP_LAKE_VERITY_SINNOH', 'fishing_mons', 'Fieldlands lakes; Basculegion'),
    ('SPECIES_BASCULIN_WHITE_STRIPED', 'MAP_ROUTE222_SINNOH', 'fishing_mons', 'Cobalt Coastlands'),
    ('SPECIES_QWILFISH_HISUI', 'MAP_ROUTE213_SINNOH', 'fishing_mons', 'Coastlands, Tranquility Cove'),
    ('SPECIES_QWILFISH_HISUI', 'MAP_ROUTE205_SOUTH_SINNOH', 'fishing_mons', 'Fieldlands, Ramanas Island'),
    ('SPECIES_GROWLITHE_HISUI', 'MAP_ROUTE214_SINNOH', 'land_mons', 'Veilstone Cape'),
    ('SPECIES_VOLTORB_HISUI', 'MAP_ROUTE210_NORTH_SINNOH', 'land_mons', 'Sacred Plaza, by Celestic'),
    ('SPECIES_SNEASEL_HISUI', 'MAP_ROUTE211_EAST_SINNOH', 'land_mons', 'Celestica Trail'),
    ('SPECIES_TEDDIURSA', 'MAP_ROUTE211_WEST_SINNOH', 'land_mons', 'Sonorous Path; Ursaluna'),
    ('SPECIES_RUFFLET', 'MAP_MT_CORONET_OUTSIDE_SOUTH_SINNOH', 'land_mons', 'Coronet Highlands; Braviary'),
    ('SPECIES_GOOMY', 'MAP_ROUTE212_NORTH_SINNOH', 'land_mons', 'Sliggoo and Goodra; it rains here'),
    ('SPECIES_PETILIL', 'MAP_ROUTE212_SOUTH_SINNOH', 'land_mons', 'Cottonsedge Prairie; Lilligant'),
    ('SPECIES_ZORUA_HISUI', 'MAP_ROUTE217_SINNOH', 'land_mons', 'Bonechill Wastes'),
    ('SPECIES_AVALUGG_HISUI', 'MAP_ROUTE217_SINNOH', 'land_mons', "Avalugg's Legacy"),
    ('SPECIES_BERGMITE', 'MAP_ROUTE216_SINNOH', 'land_mons', 'Alabaster Icelands'),
    ('SPECIES_BRAVIARY_HISUI', 'MAP_ACUITY_LAKEFRONT_SINNOH', 'land_mons', 'Lake Acuity'),
]
PREFERRED = {'land_mons': [6, 7, 8, 9, 4, 5], 'fishing_mons': [7, 4, 3, 6], 'water_mons': [2, 3, 1]}

def main():
    data = json.load(open(PATH))
    enc = data['wild_encounter_groups'][0]['encounters']
    for e in enc:  # the Hisuian Qwilfish lives in Sinnoh
        if e['map'].endswith('_SINNOH') and not e['map'].startswith('MAP_PAL_PARK'):
            for k in ('land_mons', 'water_mons', 'fishing_mons', 'rock_smash_mons'):
                for x in e.get(k, {}).get('mons', []):
                    if x['species'] == 'SPECIES_QWILFISH':
                        x['species'] = 'SPECIES_QWILFISH_HISUI'
    placed = 0
    for sp, m, method, why in ADDITIONS:
        tables = [e for e in enc if e['map'] == m and method in e]
        normal = [e for e in tables if '_PostLeague_' not in e['base_label']]
        post = [e for e in tables if '_PostLeague_' in e['base_label']]
        assert normal, (m, method)
        for group in (normal, post):
            if not group:
                continue
            mons = group[0][method]['mons']
            if any(x['species'] == sp for x in mons):
                continue
            count = collections.Counter(x['species'] for x in mons)
            idx = next((i for i in PREFERRED[method] if i < len(mons) and count[mons[i]['species']] >= 2), None)
            assert idx is not None, ('no duplicate slot', sp, m, method)
            for t in group:
                t[method]['mons'][idx]['species'] = sp
            placed += 1
            print('%-32s %-38s %-12s slot %d  Lv %d-%d  (%s)' % (sp, group[0]['base_label'], method, idx,
                  mons[idx]['min_level'], mons[idx]['max_level'], why))
    with open(PATH, 'w') as f:
        json.dump(data, f, indent=2)
        f.write('\n')
    print('%d tables changed' % placed)

if __name__ == '__main__':
    main()
