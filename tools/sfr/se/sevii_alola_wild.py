#!/usr/bin/env python3
"""Super Emerald: Alolan wild Pokémon of the Sevii Islands, island by island.

Only the species change: every slot keeps the levels it had, so the level curve
of each area stays. Only the FireRed labels are compiled into Super Emerald
(wild_encounters_to_header.py), and only Sevii maps are touched. The Tanoby
chambers (Minior) and Altering Cave keep their single-species tables.
Slots: land 12 (20,20,10,10,10,10,5,5,4,4,1,1 %), water/rock 5 (60,30,5,4,1),
fishing 10 (old rod 0-1, good rod 2-4, super rod 5-9).
"""
import json, sys

# --- sea and fishing, by island group -------------------------------------------------
SEA_123 = ['TENTACOOL', 'WINGULL', 'MAREANIE', 'PYUKUMUKU', 'WIMPOD']
SEA_45  = ['TENTACOOL', 'WINGULL', 'PYUKUMUKU', 'PELIPPER', 'GOLISOPOD']
SEA_67  = ['TENTACRUEL', 'PELIPPER', 'WAILMER', 'TOXAPEX', 'GOLISOPOD']
FISH_123 = ['MAGIKARP', 'WISHIWASHI', 'WISHIWASHI', 'CHINCHOU', 'MAREANIE', 'WISHIWASHI', 'BRUXISH', 'CHINCHOU', 'LUVDISC', 'DHELMISE']
FISH_45  = ['MAGIKARP', 'WISHIWASHI', 'WISHIWASHI', 'CHINCHOU', 'CORSOLA', 'BRUXISH', 'LANTURN', 'CORSOLA', 'WAILMER', 'RELICANTH']
FISH_67  = ['MAGIKARP', 'WISHIWASHI', 'BRUXISH', 'CARVANHA', 'CHINCHOU', 'BRUXISH', 'SHARPEDO', 'LANTURN', 'GYARADOS', 'DHELMISE']
POND     = ['MAGIKARP', 'GOLDEEN', 'BARBOACH', 'DEWPIDER', 'GOLDEEN', 'BARBOACH', 'DEWPIDER', 'SEAKING', 'WHISCASH', 'ARAQUANID']
POND_SURF = ['DEWPIDER', 'SURSKIT', 'DEWPIDER', 'MASQUERAIN', 'ARAQUANID']
CAVE_SURF = ['ZUBAT', 'WIMPOD', 'DEWPIDER', 'GOLBAT', 'GOLISOPOD']

# --- land, island by island (most common first, rarest last) ---------------------------
T = {
 # One Island: Kindle Road (volcanic coast path), Treasure Beach (sand), Mt. Ember (volcano)
 'sOneIslandKindleRoad_FireRed': dict(
    land=['YUNGOOS', 'SALANDIT', 'PIKIPEK', 'GEODUDE_ALOLA', 'MUDBRAY', 'ORICORIO_BAILE', 'MEOWTH_ALOLA', 'TRUMBEAK', 'GUMSHOOS', 'GRAVELER_ALOLA', 'TURTONATOR', 'SALAZZLE'],
    water=SEA_123, rock=['GEODUDE_ALOLA', 'GEODUDE_ALOLA', 'GEODUDE_ALOLA', 'GRAVELER_ALOLA', 'GRAVELER_ALOLA'], fish=FISH_123),
 'sOneIslandTreasureBeach_FireRed': dict(
    land=['WINGULL', 'SANDYGAST', 'CRABRAWLER', 'EXEGGCUTE', 'WIMPOD', 'PYUKUMUKU', 'PIKIPEK', 'SANDYGAST', 'PELIPPER', 'EXEGGUTOR_ALOLA', 'PALOSSAND', 'DRAMPA'],
    water=SEA_123, fish=FISH_123),
 'sMtEmberExterior_FireRed': dict(
    land=['SALANDIT', 'GEODUDE_ALOLA', 'MUDBRAY', 'CRABRAWLER', 'TRUMBEAK', 'ORICORIO_BAILE', 'SALANDIT', 'GRAVELER_ALOLA', 'TOUCANNON', 'MUDSDALE', 'TURTONATOR', 'SALAZZLE'],
    rock=['GEODUDE_ALOLA', 'GEODUDE_ALOLA', 'GEODUDE_ALOLA', 'GRAVELER_ALOLA', 'GRAVELER_ALOLA']),
 'sMtEmberSummitPath1F_FireRed': dict(land=['GEODUDE_ALOLA', 'CRABRAWLER', 'SALANDIT', 'GEODUDE_ALOLA', 'ZUBAT', 'CRABRAWLER', 'GOLBAT', 'SALANDIT', 'GRAVELER_ALOLA', 'GRAVELER_ALOLA', 'CRABOMINABLE', 'TURTONATOR']),
 'sMtEmberSummitPath2F_FireRed': dict(land=['GEODUDE_ALOLA', 'CRABRAWLER', 'SALANDIT', 'GEODUDE_ALOLA', 'ZUBAT', 'CRABRAWLER', 'GOLBAT', 'SALANDIT', 'GRAVELER_ALOLA', 'GRAVELER_ALOLA', 'CRABOMINABLE', 'TURTONATOR'],
    rock=['GEODUDE_ALOLA', 'GEODUDE_ALOLA', 'GEODUDE_ALOLA', 'GRAVELER_ALOLA', 'GRAVELER_ALOLA']),
 'sMtEmberSummitPath3F_FireRed': dict(land=['GEODUDE_ALOLA', 'CRABRAWLER', 'SALANDIT', 'GEODUDE_ALOLA', 'ZUBAT', 'CRABRAWLER', 'GOLBAT', 'SALANDIT', 'GRAVELER_ALOLA', 'GRAVELER_ALOLA', 'CRABOMINABLE', 'TURTONATOR']),
 'sMtEmberRubyPath1F_FireRed': dict(land=['SALANDIT', 'GEODUDE_ALOLA', 'ZUBAT', 'SALANDIT', 'GEODUDE_ALOLA', 'CRABRAWLER', 'GOLBAT', 'GRAVELER_ALOLA', 'SALAZZLE', 'GRAVELER_ALOLA', 'TURTONATOR', 'TURTONATOR'],
    rock=['GEODUDE_ALOLA', 'GEODUDE_ALOLA', 'GRAVELER_ALOLA', 'GRAVELER_ALOLA', 'GOLEM_ALOLA']),
}
for lab in ('sMtEmberRubyPathB1F_FireRed', 'sMtEmberRubyPathB2F_FireRed', 'sMtEmberRubyPathB1FStairs_FireRed', 'sMtEmberRubyPathB2FStairs_FireRed'):
    T[lab] = dict(land=['SALANDIT', 'GEODUDE_ALOLA', 'SALANDIT', 'ZUBAT', 'GEODUDE_ALOLA', 'GOLBAT', 'SALANDIT', 'GRAVELER_ALOLA', 'SALAZZLE', 'GRAVELER_ALOLA', 'TURTONATOR', 'SALAZZLE'],
                  rock=['GEODUDE_ALOLA', 'GEODUDE_ALOLA', 'GRAVELER_ALOLA', 'GRAVELER_ALOLA', 'GOLEM_ALOLA'])
T['sMtEmberRubyPathB3F_FireRed'] = dict(land=['SALANDIT'] * 8 + ['SALAZZLE', 'SALANDIT', 'SALAZZLE', 'SALAZZLE'],
                                         rock=['SALANDIT', 'SALANDIT', 'TURTONATOR', 'TURTONATOR', 'TURTONATOR'])
T.update({
 # Two Island: Cape Brink (flower fields, a pond)
 'sTwoIslandCapeBrink_FireRed': dict(
    land=['CUTIEFLY', 'ORICORIO_POM_POM', 'BOUNSWEET', 'FOMANTIS', 'PETILIL', 'COMFEY', 'CUTIEFLY', 'STEENEE', 'RIBOMBEE', 'LURANTIS', 'LILLIGANT', 'TSAREENA'],
    water=POND_SURF, fish=POND),
 # Three Island: the port, Bond Bridge (sea bridge), Berry Forest (jungle)
 'sThreeIslandPort_FireRed': dict(land=['RATTATA_ALOLA', 'YUNGOOS', 'PIKIPEK', 'RATTATA_ALOLA', 'YUNGOOS', 'MEOWTH_ALOLA', 'PIKIPEK', 'MEOWTH_ALOLA', 'RATICATE_ALOLA', 'GUMSHOOS', 'PIKACHU', 'PIKACHU']),
 'sThreeIslandBondBridge_FireRed': dict(
    land=['PIKIPEK', 'RATTATA_ALOLA', 'GRUBBIN', 'TOGEDEMARU', 'WINGULL', 'YUNGOOS', 'PIKACHU', 'TRUMBEAK', 'RATICATE_ALOLA', 'CHARJABUG', 'PASSIMIAN', 'PIKACHU'],
    water=SEA_123, fish=FISH_123),
 'sThreeIslandBerryForest_FireRed': dict(
    land=['BOUNSWEET', 'FOMANTIS', 'MORELULL', 'EXEGGCUTE', 'PASSIMIAN', 'ORANGURU', 'STEENEE', 'COMFEY', 'SHIINOTIC', 'LURANTIS', 'EXEGGUTOR_ALOLA', 'TSAREENA'],
    water=POND_SURF, fish=POND),
 # Four Island: Icefall Cave (ice), the town's sea
 'sFourIsland_FireRed': dict(water=SEA_45, fish=FISH_45),
 'sFourIslandIcefallCaveEntrance_FireRed': dict(
    land=['VULPIX_ALOLA', 'SANDSHREW_ALOLA', 'SNORUNT', 'ZUBAT', 'SNEASEL', 'VANILLITE', 'CRABRAWLER', 'GOLBAT', 'NINETALES_ALOLA', 'SANDSLASH_ALOLA', 'ABSOL', 'CRABOMINABLE'],
    water=CAVE_SURF, fish=FISH_45),
 'sFourIslandIcefallCave1F_FireRed': dict(land=['SANDSHREW_ALOLA', 'VULPIX_ALOLA', 'SNORUNT', 'SNEASEL', 'VANILLITE', 'ZUBAT', 'CRABRAWLER', 'GOLBAT', 'SANDSLASH_ALOLA', 'VANILLISH', 'GLALIE', 'CRABOMINABLE']),
 'sFourIslandIcefallCaveB1F_FireRed': dict(land=['SANDSHREW_ALOLA', 'VULPIX_ALOLA', 'SNORUNT', 'SNEASEL', 'VANILLITE', 'ZUBAT', 'CRABRAWLER', 'GOLBAT', 'SANDSLASH_ALOLA', 'VANILLISH', 'FROSLASS', 'CRABOMINABLE']),
 'sFourIslandIcefallCaveBack_FireRed': dict(
    land=['VULPIX_ALOLA', 'SANDSHREW_ALOLA', 'SNEASEL', 'SNORUNT', 'CRABRAWLER', 'VANILLITE', 'ZUBAT', 'GOLBAT', 'NINETALES_ALOLA', 'SANDSLASH_ALOLA', 'ABSOL', 'CRABOMINABLE'],
    water=CAVE_SURF, fish=FISH_45),
 # Five Island: the meadow, Memorial Pillar, Lost Cave (ghosts), the resort and labyrinth seas
 'sFiveIsland_FireRed': dict(water=SEA_45, fish=FISH_45),
 'sFiveIslandWaterLabyrinth_FireRed': dict(water=SEA_45, fish=FISH_45),
 'sFiveIslandResortGorgeous_FireRed': dict(water=SEA_45, fish=FISH_45),
 'sFiveIslandMeadow_FireRed': dict(
    land=['ROCKRUFF', 'STUFFUL', 'LILLIPUP', 'ORICORIO_PAU', 'CUTIEFLY', 'BOUNSWEET', 'HERDIER', 'COMFEY', 'STEENEE', 'GUMSHOOS', 'BEWEAR', 'LYCANROC_MIDDAY'],
    water=SEA_45, fish=FISH_45),
 'sFiveIslandMemorialPillar_FireRed': dict(
    land=['COMFEY', 'CUTIEFLY', 'COMFEY', 'COTTONEE', 'CUTIEFLY', 'COMFEY', 'COTTONEE', 'RIBOMBEE', 'COMFEY', 'RIBOMBEE', 'WHIMSICOTT', 'WHIMSICOTT'],
    water=SEA_45, fish=FISH_45),
})
for i in range(1, 15):
    T['sFiveIslandLostCaveRoom%d_FireRed' % i] = dict(
        land=['ZUBAT', 'SANDYGAST', 'GASTLY', 'MORELULL', 'DRIFLOON', 'GOLBAT', 'HAUNTER', 'SHIINOTIC', 'DRIFBLIM', 'PALOSSAND', 'MIMIKYU', 'MIMIKYU'])
T.update({
 # Six Island: Water Path (marsh), Ruin Valley (ruins), Pattern Bush (bugs), Green Path and Outcast Island (open sea)
 'sSixIslandWaterPath_FireRed': dict(
    land=['GRIMER_ALOLA', 'FOMANTIS', 'MUDBRAY', 'SALANDIT', 'YUNGOOS', 'MEOWTH_ALOLA', 'GOOMY', 'GUMSHOOS', 'MUK_ALOLA', 'LURANTIS', 'SALAZZLE', 'SLIGGOO'],
    water=SEA_67, fish=FISH_67),
 'sSixIslandRuinValley_FireRed': dict(
    land=['CUBONE', 'DIGLETT_ALOLA', 'ORICORIO_SENSU', 'MEOWTH_ALOLA', 'PASSIMIAN', 'CUTIEFLY', 'MAROWAK_ALOLA', 'PERSIAN_ALOLA', 'DUGTRIO_ALOLA', 'DRAMPA', 'MIMIKYU', 'DRAMPA'],
    water=SEA_67, fish=FISH_67),
 'sSixIslandPatternBush_FireRed': dict(
    land=['GRUBBIN', 'CUTIEFLY', 'DEWPIDER', 'FOMANTIS', 'CHARJABUG', 'MORELULL', 'STUFFUL', 'PINSIR', 'RIBOMBEE', 'VIKAVOLT', 'PINSIR', 'BEWEAR']),
 'sSixIslandGreenPath_FireRed': dict(water=SEA_67, fish=FISH_67),
 'sSixIslandOutcastIsland_FireRed': dict(water=SEA_67, fish=FISH_67),
 # Seven Island: Sevault Canyon (dragons and stone), Tanoby Ruins and Trainer Tower seas
 'sSevenIslandSevaultCanyonEntrance_FireRed': dict(
    land=['ROCKRUFF', 'MUDBRAY', 'CUBONE', 'PIKIPEK', 'CRABRAWLER', 'JANGMO_O', 'TOUCANNON', 'MAROWAK_ALOLA', 'MUDSDALE', 'LYCANROC_MIDNIGHT', 'HAKAMO_O', 'LYCANROC_DUSK'],
    ),
 'sSevenIslandSevaultCanyon_FireRed': dict(
    land=['GEODUDE_ALOLA', 'ROCKRUFF', 'JANGMO_O', 'CUBONE', 'MUDBRAY', 'GRAVELER_ALOLA', 'MAROWAK_ALOLA', 'MUDSDALE', 'HAKAMO_O', 'LYCANROC_MIDNIGHT', 'GOLEM_ALOLA', 'KOMMO_O'],
    rock=['GEODUDE_ALOLA', 'GEODUDE_ALOLA', 'GRAVELER_ALOLA', 'GRAVELER_ALOLA', 'GOLEM_ALOLA']),
 'sSevenIslandTanobyRuins_FireRed': dict(water=SEA_67, fish=FISH_67),
 'sSevenIslandTrainerTower_FireRed': dict(water=SEA_67, fish=FISH_67),
 'sOneIsland_FireRed': dict(water=SEA_123, fish=FISH_123),
})

KEYS = {'land': ('land_mons', 12), 'water': ('water_mons', 5), 'rock': ('rock_smash_mons', 5), 'fish': ('fishing_mons', 10)}

def main():
    path = 'src/data/wild_encounters.json'
    data = json.load(open(path))
    species = set(l.split('=')[0].strip() for l in open('include/constants/species.h') if l.strip().startswith('SPECIES_'))
    done = set()
    for g in data['wild_encounter_groups']:
        for e in g['encounters']:
            spec = T.get(e.get('base_label'))
            if not spec:
                continue
            done.add(e['base_label'])
            for k, lst in spec.items():
                key, n = KEYS[k]
                assert key in e, (e['base_label'], key)
                mons = e[key]['mons']
                assert len(mons) == n == len(lst), (e['base_label'], key, len(mons), len(lst))
                for m, s in zip(mons, lst):
                    assert 'SPECIES_' + s in species, s
                    m['species'] = 'SPECIES_' + s
    missing = set(T) - done
    assert not missing, missing
    with open(path, 'w') as f:
        json.dump(data, f, indent=2, ensure_ascii=False)
        f.write('\n')
    print('tables', len(done))

if __name__ == '__main__':
    main()
