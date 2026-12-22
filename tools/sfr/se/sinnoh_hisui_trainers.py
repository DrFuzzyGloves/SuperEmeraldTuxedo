#!/usr/bin/env python3
"""Super Emerald: Sinnoh trainers use the Hisuian forms that suit them.

Run from the repo root:  python3 tools/sfr/se/sinnoh_hisui_trainers.py

- Gym Leaders and Elite Four (5 Pokémon): the Hisuian Pokémon is added as the 5th, before the ace,
  at the level of the second-strongest Pokémon. Rematches (6 Pokémon): it replaces the weakest
  Pokémon that is not the ace, at that Pokémon's level.
- Route trainers of a fitting class: added (team of 1-2, at the team's highest level) or replacing
  the weakest non-last Pokémon (team of 3+), keeping its level.
- In Sinnoh, Arcanine and Electrode on trainer teams are the Hisuian ones.
Moves are written only where the team already lists moves. Re-running is safe.
"""
import os, re

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')
os.chdir(ROOT)

MOVES = {
    'ARCANINE_HISUI': ['FLARE_BLITZ', 'STONE_EDGE', 'EXTREME_SPEED', 'CRUNCH'],
    'LILLIGANT_HISUI': ['VICTORY_DANCE', 'AXE_KICK', 'LEAF_BLADE', 'DRAIN_PUNCH'],
    'SNEASLER': ['DIRE_CLAW', 'CLOSE_COMBAT', 'SHADOW_CLAW', 'SWORDS_DANCE'],
    'BASCULEGION_M': ['WAVE_CRASH', 'SHADOW_BALL', 'AQUA_JET', 'CRUNCH'],
    'BASCULEGION_F': ['WAVE_CRASH', 'SHADOW_BALL', 'AQUA_JET', 'CRUNCH'],
    'ZOROARK_HISUI': ['BITTER_MALICE', 'SHADOW_BALL', 'FOCUS_BLAST', 'NASTY_PLOT'],
    'GOODRA_HISUI': ['DRAGON_PULSE', 'FLASH_CANNON', 'THUNDERBOLT', 'FIRE_BLAST'],
    'AVALUGG_HISUI': ['MOUNTAIN_GALE', 'STONE_EDGE', 'EARTHQUAKE', 'CRUNCH'],
    'ELECTRODE_HISUI': ['CHLOROBLAST', 'THUNDERBOLT', 'ENERGY_BALL', 'TAUNT'],
    'KLEAVOR': ['STONE_AXE', 'X_SCISSOR', 'AERIAL_ACE', 'SWORDS_DANCE'],
    'URSALUNA': ['HEADLONG_RUSH', 'FACADE', 'FIRE_PUNCH', 'ROCK_SLIDE'],
    'TYPHLOSION_HISUI': ['INFERNAL_PARADE', 'FLAMETHROWER', 'SHADOW_BALL', 'FOCUS_BLAST'],
    'BRAVIARY_HISUI': ['ESPER_WING', 'HURRICANE', 'PSYCHIC', 'HEAT_WAVE'],
    'OVERQWIL': ['CRUNCH', 'GUNK_SHOT', 'AQUA_TAIL', 'SWORDS_DANCE'],
    'WYRDEER': ['PSYSHIELD_BASH', 'DOUBLE_EDGE', 'ZEN_HEADBUTT', 'EARTHQUAKE'],
    'SAMUROTT_HISUI': ['CEASELESS_EDGE', 'RAZOR_SHELL', 'SUCKER_PUNCH', 'SWORDS_DANCE'],
    'DECIDUEYE_HISUI': ['TRIPLE_ARROWS', 'LEAF_BLADE', 'BRAVE_BIRD', 'SWORDS_DANCE'],
}

LEAGUE = {  # file trainers_se_sinnoh.party
    'ROARK': 'ARCANINE_HISUI', 'GARDENIA': 'LILLIGANT_HISUI', 'MAYLENE': 'SNEASLER', 'WAKE': 'BASCULEGION_M',
    'FANTINA': 'ZOROARK_HISUI', 'BYRON': 'GOODRA_HISUI', 'CANDICE': 'AVALUGG_HISUI', 'VOLKNER': 'ELECTRODE_HISUI',
    'AARON': 'KLEAVOR', 'BERTHA': 'URSALUNA', 'FLINT': 'TYPHLOSION_HISUI', 'LUCIAN': 'BRAVIARY_HISUI',
}

ROUTE = {  # file trainers_sinnoh.party: trainer -> species (class in comment)
    'TAMMY': 'SNEASLER', 'TALIA': 'SNEASLER', 'NOB_4': 'SNEASLER', 'HERMAN': 'SNEASLER',      # Black Belt, Ninja Boy
    'AUSTINA': 'LILLIGANT_HISUI',                                                           # Battle Girl
    'FELIX': 'LILLIGANT_HISUI', 'WARREN': 'LILLIGANT_HISUI', 'ALBERTO': 'LILLIGANT_HISUI',  # Aroma Lady, Lass
    'PATRICIA': 'OVERQWIL', 'BRENT': 'OVERQWIL', 'SHARON': 'OVERQWIL',                      # Fisherman
    'DONALD': 'BASCULEGION_M', 'KARA': 'BASCULEGION_F',                                     # Fisherman
    'PRESLEY': 'AVALUGG_HISUI', 'HUGH': 'AVALUGG_HISUI', 'ALEX': 'ZOROARK_HISUI',           # Skier
    'FOSTER': 'ARCANINE_HISUI', 'EDGAR': 'KLEAVOR', 'KINDRA': 'URSALUNA',                   # Hiker
    'DAVID': 'ZOROARK_HISUI', 'BECK': 'ZOROARK_HISUI',                                      # Ninja Boy
    'DUDLEY': 'BRAVIARY_HISUI', 'NOB_2': 'BRAVIARY_HISUI',                                  # Bird Keeper
    'NED': 'ELECTRODE_HISUI', 'HUDSON': 'KLEAVOR',                                          # Ruin Maniac
    'MARLEY': 'WYRDEER', 'BERNIE_1': 'BRAVIARY_HISUI',                                      # Psychic
    'DEREK': 'URSALUNA', 'WILLIAM': 'WYRDEER', 'EDWARD': 'DECIDUEYE_HISUI',                 # Pokémon Ranger
    'SPENCER': 'GOODRA_HISUI', 'FERNANDO_1': 'GOODRA_HISUI',                                # Dragon Tamer
    'KAREN_2': 'KLEAVOR', 'DONNY': 'DECIDUEYE_HISUI', 'REYNA': 'GOODRA_HISUI',              # Ace Trainer
    'STAN': 'TYPHLOSION_HISUI', 'KELVIN': 'SAMUROTT_HISUI',                                 # Veteran
}
SWAP = {'SPECIES_ARCANINE': 'ARCANINE_HISUI', 'SPECIES_ELECTRODE': 'ELECTRODE_HISUI'}

def parse(text):
    parts = re.split(r'(?m)^(?==== )', text)
    return parts

def mons_of(block):
    head, _, body = block.partition('\n\n')
    chunks = [c for c in body.strip('\n').split('\n\n') if c.strip()]
    return head, chunks

def build(head, chunks):
    return head + '\n\n' + '\n\n'.join(chunks) + '\n\n'

def species(c): return c.split('\n')[0].split(' @')[0].strip()
def level(c): return int(re.search(r'(?m)^Level: (\d+)', c).group(1))
def has_moves(c): return bool(re.search(r'(?m)^- MOVE_', c))

def make(sp, lv, template, with_moves, keep_item=False):
    ivs = re.search(r'(?m)^IVs: .*', template)
    item = re.match(r'SPECIES_\w+( @ \w+)', template) if keep_item else None
    lines = ['SPECIES_' + sp + (item.group(1) if item else ''), 'Level: %d' % lv]
    if ivs: lines.append(ivs.group(0))
    if with_moves: lines += ['- MOVE_' + m for m in MOVES[sp]]
    return '\n'.join(lines)

def weakest(chunks):
    cand = range(len(chunks) - 1)  # never the ace (last)
    return min(cand, key=lambda i: (level(chunks[i]), i))

def edit(path, plan, league):
    text = open(path).read()
    parts = parse(text)
    out, log = [], []
    for p in parts:
        m = re.match(r'=== TRAINER_(\w+) ===', p)
        if not m:
            out.append(p); continue
        tid = m.group(1)
        head, chunks = mons_of(p)
        sp = None
        if league:
            base = re.sub(r'^SE_(LEADER|ELITE_FOUR)_', '', tid).replace('_REMATCH', '')
            if re.match(r'SE_(LEADER|ELITE_FOUR)_', tid): sp = plan.get(base)
        else:
            if tid.endswith('_SINNOH'): sp = plan.get(tid[:-len('_SINNOH')])
            for i, c in enumerate(chunks):  # Hisuian Arcanine/Electrode in Sinnoh
                if species(c) in SWAP:
                    new = SWAP[species(c)]
                    chunks[i] = make(new, level(c), c, has_moves(c), True)
                    log.append('%s: %s -> %s' % (tid, species(c), new))
        if sp and not any(species(c) == 'SPECIES_' + sp for c in chunks):
            moves = any(has_moves(c) for c in chunks)
            if len(chunks) < (6 if league else 3):
                lv = sorted((level(c) for c in chunks), reverse=True)[1 if league and len(chunks) > 1 else 0]
                new = make(sp, lv, chunks[0], moves)
                if league: chunks.insert(len(chunks) - 1, new)
                else: chunks.append(new)
                log.append('%s: + %s Lv %d' % (tid, sp, lv))
            else:
                i = weakest(chunks)
                log.append('%s: %s -> %s Lv %d' % (tid, species(chunks[i]), sp, level(chunks[i])))
                chunks[i] = make(sp, level(chunks[i]), chunks[i], moves, True)
        out.append(build(head, chunks))
    new_text = ''.join(out).rstrip('\n') + '\n'
    open(path, 'w').write(new_text)
    return log

if __name__ == '__main__':
    for line in edit('src/data/trainers_se_sinnoh.party', LEAGUE, True) + edit('src/data/trainers_sinnoh.party', ROUTE, False):
        print(line)
