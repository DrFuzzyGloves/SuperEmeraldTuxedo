#!/usr/bin/env python3
"""Super Emerald: add the species of the old Sinnoh "PostGame" tables, one zone each.

Run from the repo root:  python3 tools/sfr/se/sinnoh_wild_additions.py [--report FILE]

The Sinnoh import brought a second wild table for 124 maps (*_PostGame_Sinnoh,
every slot at level 67). The game only reads the first table of a map, so
those species were unobtainable. This script:

  1. removes the *_PostGame_Sinnoh tables (dead data);
  2. for each family that has no other way to be caught, puts one species of
     the family into ONE chosen map and method (ADDITIONS below), replacing a
     slot whose species also appears in another slot of the same table, so
     every species of the map keeps at least one slot. The new species takes
     that slot's level range, so the map's level curve does not change;
  3. Sinnoh natives (PRE) go into the map's normal table. The rest are added
     to a copy of the table, *_PostLeague_Sinnoh, placed right after it; the
     game reads that copy once FLAG_SE_SINNOH_LEAGUE_CLEARED is set
     (GetCurrentMapWildMonHeaderId).

Re-running is safe: the additions are rebuilt from the normal tables each time
(the normal tables are only changed by PRE, which is idempotent).
"""
import json, os, sys, collections

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')
os.chdir(ROOT)
PATH = 'src/data/wild_encounters.json'

# species, map, method, when ('pre' = from arrival in Sinnoh, 'post' = after the Sinnoh League), reason
ADDITIONS = [
    ('SPECIES_VESPIQUEN', 'MAP_ETERNA_FOREST_SINNOH', 'land_mons', 'pre', 'forest, honey'),
    ('SPECIES_MUNCHLAX', 'MAP_ROUTE205_NORTH_SINNOH', 'land_mons', 'pre', 'honey trees by Floaroma'),
    ('SPECIES_PURUGLY', 'MAP_ROUTE222_SINNOH', 'land_mons', 'pre', 'Glameow line, Route 222 in Platinum'),
    ('SPECIES_SKUNTANK', 'MAP_ROUTE214_SINNOH', 'land_mons', 'pre', 'Stunky line, Route 214 in Platinum'),
    ('SPECIES_SIMISAGE', 'MAP_ROUTE205_NORTH_SINNOH', 'land_mons', 'post', 'forest edge'),
    ('SPECIES_SIMIPOUR', 'MAP_LAKE_VALOR_SINNOH', 'land_mons', 'post', 'lakeshore'),
    ('SPECIES_MUSHARNA', 'MAP_ROUTE211_EAST_SINNOH', 'land_mons', 'post', 'misty mountain path'),
    ('SPECIES_EXCADRILL', 'MAP_MANIAC_TUNNEL_SINNOH', 'land_mons', 'post', 'dug tunnel'),
    ('SPECIES_THROH', 'MAP_MT_CORONET_1F_TUNNEL_ROOM_SINNOH', 'land_mons', 'post', 'training in the mountain'),
    ('SPECIES_SAWK', 'MAP_ROUTE226_SINNOH', 'land_mons', 'post', 'mountain coast'),
    ('SPECIES_SCOLIPEDE', 'MAP_ROUTE221_SINNOH', 'land_mons', 'post', 'woods'),
    ('SPECIES_BASCULIN_RED_STRIPED', 'MAP_ROUTE210_NORTH_SINNOH', 'water_mons', 'post', 'river'),
    ('SPECIES_MARACTUS', 'MAP_TROPHY_GARDEN_SINNOH', 'land_mons', 'post', 'garden plants'),
    ('SPECIES_TIRTOUGA', 'MAP_IRON_ISLAND_B1F_RIGHT_SINNOH', 'land_mons', 'post', 'fossil-rich island'),
    ('SPECIES_ARCHEN', 'MAP_MT_CORONET_5F_SINNOH', 'land_mons', 'post', 'ancient mountain'),
    ('SPECIES_GARBODOR', 'MAP_STARK_MOUNTAIN_ROOM2_EAST_SINNOH', 'land_mons', 'post', 'with Koffing and Weezing'),
    ('SPECIES_DUOSION', 'MAP_ROUTE211_WEST_SINNOH', 'land_mons', 'post', 'mountain path, psychic'),
    ('SPECIES_SWANNA', 'MAP_LAKE_VALOR_SINNOH', 'water_mons', 'post', 'lake'),
    ('SPECIES_EMOLGA', 'MAP_ROUTE209_SINNOH', 'land_mons', 'post', 'wooded route'),
    ('SPECIES_AMOONGUSS', 'MAP_ROUTE212_NORTH_SINNOH', 'land_mons', 'post', 'rainy forest'),
    ('SPECIES_FERROTHORN', 'MAP_ROUTE229_SINNOH', 'land_mons', 'post', 'jungle'),
    ('SPECIES_STUNFISK', 'MAP_ROUTE212_SOUTH_SINNOH', 'land_mons', 'post', 'marsh'),
    ('SPECIES_MIENFOO', 'MAP_ROUTE210_NORTH_SINNOH', 'land_mons', 'post', 'fighters of the mountain route'),
    ('SPECIES_GOLURK', 'MAP_TURNBACK_CAVE_ROOM2_SINNOH', 'land_mons', 'post', 'ancient ruins'),
    ('SPECIES_VULLABY', 'MAP_ROUTE227_SINNOH', 'land_mons', 'post', 'volcanic badlands'),
    ('SPECIES_LARVESTA', 'MAP_STARK_MOUNTAIN_SINNOH', 'land_mons', 'post', 'volcano'),
    ('SPECIES_DIGGERSBY', 'MAP_SENDOFF_SPRING_SINNOH', 'land_mons', 'post', 'burrows in the hills'),
    ('SPECIES_FLETCHINDER', 'MAP_ROUTE210_SOUTH_SINNOH', 'land_mons', 'post', 'birds over the fields'),
    ('SPECIES_PYROAR', 'MAP_ROUTE225_SINNOH', 'land_mons', 'post', 'rocky plains'),
    ('SPECIES_PANGORO', 'MAP_ROUTE215_SINNOH', 'land_mons', 'post', 'rainy woods'),
    ('SPECIES_ESPURR', 'MAP_ROUTE202_SINNOH', 'land_mons', 'post', 'near town'),
    ('SPECIES_SPRITZEE', 'MAP_ROUTE224_SINNOH', 'land_mons', 'post', 'flower route'),
    ('SPECIES_MALAMAR', 'MAP_MT_CORONET_OUTSIDE_NORTH_SINNOH', 'land_mons', 'post', 'high mountain'),
    ('SPECIES_BARBARACLE', 'MAP_ROUTE213_SINNOH', 'land_mons', 'post', 'rocky beach'),
    ('SPECIES_DRAGALGE', 'MAP_ROUTE220_SINNOH', 'fishing_mons', 'post', 'kelp sea'),
    ('SPECIES_CLAUNCHER', 'MAP_PASTORIA_CITY_SINNOH', 'fishing_mons', 'post', 'coast'),
    ('SPECIES_HELIOLISK', 'MAP_ROUTE222_SINNOH', 'land_mons', 'post', 'sunny beach'),
    ('SPECIES_TYRUNT', 'MAP_IRON_ISLAND_B3F_SINNOH', 'land_mons', 'post', 'fossil-rich island'),
    ('SPECIES_AMAURA', 'MAP_IRON_ISLAND_B1F_LEFT_SINNOH', 'land_mons', 'post', 'fossil-rich island'),
    ('SPECIES_HAWLUCHA', 'MAP_MT_CORONET_OUTSIDE_SOUTH_SINNOH', 'land_mons', 'post', 'cliffs'),
    ('SPECIES_DEDENNE', 'MAP_FUEGO_IRONWORKS_SINNOH', 'land_mons', 'post', 'power lines'),
    ('SPECIES_CARBINK', 'MAP_WAYWARD_CAVE_1F_SINNOH', 'land_mons', 'post', 'crystal cave'),
    ('SPECIES_PUMPKABOO_AVERAGE', 'MAP_LOST_TOWER_4F_SINNOH', 'land_mons', 'post', 'graveyard tower'),
    ('SPECIES_NOIVERN', 'MAP_OREBURGH_GATE_B1F_SINNOH', 'land_mons', 'post', 'bats in the gate cave'),
    ('SPECIES_ORICORIO_BAILE', 'MAP_VALLEY_WINDWORKS_SINNOH', 'land_mons', 'post', 'flowers by the windmills'),
    ('SPECIES_KOMALA', 'MAP_ROUTE208_SINNOH', 'land_mons', 'post', 'trees'),
    ('SPECIES_GREEDENT', 'MAP_ROUTE205_SOUTH_SINNOH', 'land_mons', 'post', 'berry fields'),
    ('SPECIES_CORVIKNIGHT', 'MAP_IRON_ISLAND_1F_SINNOH', 'land_mons', 'post', 'steel island'),
    ('SPECIES_DOTTLER', 'MAP_ROUTE204_SINNOH', 'land_mons', 'post', 'meadow bugs'),
    ('SPECIES_DUBWOOL', 'MAP_VERITY_LAKEFRONT_SINNOH', 'land_mons', 'post', 'pasture'),
    ('SPECIES_DREDNAW', 'MAP_ROUTE203_SINNOH', 'water_mons', 'post', 'river'),
    ('SPECIES_CARKOL', 'MAP_ROUTE207_SINNOH', 'land_mons', 'post', 'rocky slope'),
    ('SPECIES_SANDACONDA', 'MAP_ROUTE228_SINNOH', 'land_mons', 'post', 'desert'),
    ('SPECIES_CRAMORANT', 'MAP_ROUTE222_SINNOH', 'water_mons', 'post', 'beach'),
    ('SPECIES_BARRASKEWDA', 'MAP_LAKE_ACUITY_SINNOH', 'water_mons', 'post', 'cold lake'),
    ('SPECIES_TOXTRICITY_AMPED', 'MAP_FUEGO_IRONWORKS_SINNOH', 'land_mons', 'post', 'ironworks'),
    ('SPECIES_CENTISKORCH', 'MAP_STARK_MOUNTAIN_ROOM1_SINNOH', 'land_mons', 'post', 'volcano'),
    ('SPECIES_POLTEAGEIST_PHONY', 'MAP_OLD_CHATEAU_DINING_ROOM_SINNOH', 'land_mons', 'post', 'haunted dining room'),
    ('SPECIES_HATTERENE', 'MAP_ROUTE218_SINNOH', 'land_mons', 'post', 'quiet coast'),
    ('SPECIES_GRIMMSNARL', 'MAP_ROUTE214_SINNOH', 'land_mons', 'post', 'dark rocky route'),
    ('SPECIES_FALINKS', 'MAP_ROUTE206_SINNOH', 'land_mons', 'post', 'marching under the bridge'),
    ('SPECIES_EISCUE_ICE', 'MAP_ROUTE216_SINNOH', 'land_mons', 'post', 'snow'),
    ('SPECIES_INDEEDEE_M', 'MAP_VALOR_LAKEFRONT_SINNOH', 'land_mons', 'post', 'resort lakefront'),
    ('SPECIES_DRACOVISH', 'MAP_ROUTE212_NORTH_SINNOH', 'water_mons', 'post', 'pond'),
    ('SPECIES_ARCTOVISH', 'MAP_LAKE_ACUITY_SINNOH', 'fishing_mons', 'post', 'frozen lake'),
    ('SPECIES_DURALUDON', 'MAP_SINNOH_VICTORY_ROAD_1F_ROOM1_SINNOH', 'land_mons', 'post', 'steel cave'),
    ('SPECIES_DRAKLOAK', 'MAP_TURNBACK_CAVE_ROOM3_SINNOH', 'land_mons', 'post', 'deep cave'),
    ('SPECIES_MAUSHOLD_THREE', 'MAP_ROUTE201_SINNOH', 'land_mons', 'post', 'first route'),
    ('SPECIES_DOLLIV', 'MAP_ROUTE204_SINNOH', 'land_mons', 'post', 'olive groves'),
    ('SPECIES_NACLSTACK', 'MAP_OREBURGH_MINE_B1F_SINNOH', 'land_mons', 'post', 'salt in the mine'),
    ('SPECIES_KILOWATTREL', 'MAP_ROUTE230_SINNOH', 'land_mons', 'post', 'sea route'),
    ('SPECIES_MABOSSTIFF', 'MAP_ROUTE217_SINNOH', 'land_mons', 'post', 'snowfield'),
    ('SPECIES_GRAFAIAI', 'MAP_ROUTE229_SINNOH', 'land_mons', 'post', 'jungle'),
    ('SPECIES_BRAMBLEGHAST', 'MAP_ETERNA_FOREST_SINNOH', 'land_mons', 'post', 'forest'),
    ('SPECIES_TOEDSCOOL', 'MAP_ROUTE227_SINNOH', 'land_mons', 'post', 'volcanic soil'),
    ('SPECIES_KLAWF', 'MAP_IRON_ISLAND_B2F_RIGHT_SINNOH', 'land_mons', 'post', 'cave walls'),
    ('SPECIES_ESPATHRA', 'MAP_MT_CORONET_3F_SINNOH', 'land_mons', 'post', 'psychic mountain'),
    ('SPECIES_TINKATON', 'MAP_MT_CORONET_5F_SINNOH', 'land_mons', 'post', 'ore in the mountain'),
    ('SPECIES_REVAVROOM', 'MAP_IRON_ISLAND_B2F_LEFT_SINNOH', 'land_mons', 'post', 'steel island'),
    ('SPECIES_ORTHWORM', 'MAP_MT_CORONET_6F_SINNOH', 'land_mons', 'post', 'deep in the mountain'),
    ('SPECIES_GLIMMET', 'MAP_STARK_MOUNTAIN_ROOM2_WEST_SINNOH', 'land_mons', 'post', 'crystals in the volcano'),
    ('SPECIES_HOUNDSTONE', 'MAP_LOST_TOWER_5F_SINNOH', 'land_mons', 'post', 'graveyard tower'),
    ('SPECIES_FLAMIGO', 'MAP_LAKE_VALOR_SINNOH', 'land_mons', 'post', 'lakeshore'),
    ('SPECIES_DIPPLIN', 'MAP_SINNOH_VICTORY_ROAD_2F_SINNOH', 'land_mons', 'post', 'deep cave'),
]

# Slot preference per method: cheaper slots first, so new species are findable
# but the zone's own species keep the common slots. (Index into the table.)
PREFERRED = {
    'land_mons': [6, 7, 8, 9, 4, 5],         # 5%, 5%, 4%, 4%, 10%, 10%
    'water_mons': [2, 3, 1],                 # 5%, 4%, 30%
    'fishing_mons': [7, 4, 3, 6],            # super rod 15%, good rod 20%/20%, super rod 40%
}
TIMES = ('_Morning', '_Day', '_Evening', '_Night')

def shared(label):
    for t in TIMES:
        if label.endswith(t):
            return label[:-len(t)], t
    return label, ''

def apply(tables, sp, method, used):
    """Put sp into each time variant of one table; return (slot, levels)."""
    first = tables[0]
    mons = first[method]['mons']
    count = collections.Counter(m['species'] for m in mons)
    for idx in PREFERRED[method]:
        if idx >= len(mons) or idx in used:
            continue
        if count[mons[idx]['species']] < 2 or mons[idx]['species'] == sp:
            continue
        for t in tables:
            m = t[method]['mons']
            if count_ok(m, idx):
                m[idx]['species'] = sp
        used.add(idx)
        return idx, (mons[idx]['min_level'], mons[idx]['max_level'])
    raise SystemExit('no free duplicate slot for %s in %s %s' % (sp, first['map'], method))

def count_ok(mons, idx):
    c = collections.Counter(m['species'] for m in mons)
    return c[mons[idx]['species']] >= 2

def main():
    data = json.load(open(PATH))
    group = data['wild_encounter_groups'][0]
    enc = [e for e in group['encounters']
           if '_PostGame_Sinnoh' not in e['base_label'] and '_PostLeague_Sinnoh' not in e['base_label']]
    rates = {f['type']: f['encounter_rates'] for f in group['fields']}
    by_map = collections.defaultdict(list)
    for e in enc:
        by_map[e['map']].append(e)

    report = []
    post_tables = {}
    used = collections.defaultdict(set)
    # PRE additions first, on the normal tables (idempotent: skipped if already there)
    for sp, m, method, when, why in ADDITIONS:
        if when != 'pre':
            continue
        tables = [e for e in by_map[m] if method in e]
        if not tables:
            raise SystemExit('%s has no %s table' % (m, method))
        idx = next((i for i, x in enumerate(tables[0][method]['mons']) if x['species'] == sp), None)
        if idx is None:
            idx, lv = apply(tables, sp, method, used[(m, method)])
        else:
            used[(m, method)].add(idx)
            lv = (tables[0][method]['mons'][idx]['min_level'], tables[0][method]['mons'][idx]['max_level'])
        report.append((sp, m, method, lv, rates[method][idx], when, why, idx))
    # POST additions on copies
    for sp, m, method, when, why in ADDITIONS:
        if when != 'post':
            continue
        if m not in post_tables:
            copies = []
            for e in by_map[m]:
                c = json.loads(json.dumps(e))
                base, t = shared(c['base_label'])
                c['base_label'] = base.replace('_Sinnoh', '') + '_PostLeague_Sinnoh' + t
                copies.append(c)
            post_tables[m] = copies
        tables = [e for e in post_tables[m] if method in e]
        if not tables:
            raise SystemExit('%s has no %s table' % (m, method))
        idx, lv = apply(tables, sp, method, used[(m, method)])
        report.append((sp, m, method, lv, rates[method][idx], when, why, idx))

    # Rebuild the list: each post-league copy right after its map's normal tables.
    out = []
    for i, e in enumerate(enc):
        out.append(e)
        nxt = enc[i + 1] if i + 1 < len(enc) else None
        if e['map'] in post_tables and (nxt is None or nxt['map'] != e['map']):
            out.extend(post_tables.pop(e['map']))
    assert not post_tables, post_tables.keys()
    group['encounters'] = out
    with open(PATH, 'w') as f:
        json.dump(data, f, indent=2)
        f.write('\n')
    if '--report' in sys.argv:
        with open(sys.argv[sys.argv.index('--report') + 1], 'w') as f:
            json.dump(report, f, indent=1)
    print('%d species placed (%d before the League, %d after), %d post-League tables'
          % (len(report), sum(1 for r in report if r[5] == 'pre'), sum(1 for r in report if r[5] == 'post'),
             len({r[1] for r in report if r[5] == 'post'})))

if __name__ == '__main__':
    main()
