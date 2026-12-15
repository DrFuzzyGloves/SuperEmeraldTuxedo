#ifndef GUARD_CONSTANTS_FLAGS_SE_SINNOH_H
#define GUARD_CONSTANTS_FLAGS_SE_SINNOH_H

// Super Emerald: hand-made Sinnoh flags (0x3200-0x327F, after the imported Sinnoh flags).
// Plain numbers on purpose (scripts pass flags to macros).
#define FLAG_SE_SINNOH_LEAGUE_CLEARED        0x3200
#define FLAG_SE_RECEIVED_SINNOH_STARTER      0x3201
#define FLAG_SE_HIDE_CANALAVE_DAWN           0x3202
#define FLAG_SE_HIDE_LUCAS_SANDGEM           0x3203
#define FLAG_SE_HIDE_LUCAS_HEARTHOME         0x3204
#define FLAG_SE_HIDE_LUCAS_VICTORY_ROAD      0x3205
#define FLAG_SE_RECEIVED_SINNOH_TM1          0x3210
#define FLAG_SE_RECEIVED_SINNOH_TM2          0x3211
#define FLAG_SE_RECEIVED_SINNOH_TM3          0x3212
#define FLAG_SE_RECEIVED_SINNOH_TM4          0x3213
#define FLAG_SE_RECEIVED_SINNOH_TM5          0x3214
#define FLAG_SE_RECEIVED_SINNOH_TM6          0x3215
#define FLAG_SE_RECEIVED_SINNOH_TM7          0x3216
#define FLAG_SE_RECEIVED_SINNOH_TM8          0x3217
#define FLAG_SE_DONE_MESPRIT                 0x3206
#define FLAG_SE_DONE_CRESSELIA               0x3207
#define FLAG_SE_CRESSELIA_LEFT_LUNAR_WING    0x3218
#define FLAG_SE_HIDE_LUNAR_WING              0x3219
#define FLAG_SE_HEARD_NORMAN_EPILOGUE        0x321A
#define FLAG_SE_LOOKER_OVAL_CHARM_PENDING    0x321B
// Cynthia's investigation after Looker's last case.
#define FLAG_SE_CORONET_STARTED              0x321C
#define FLAG_SE_CORONET_PILLAR_NOTE          0x321D
#define FLAG_SE_CORONET_CAVE_NOTE            0x321E
#define FLAG_SE_CORONET_COMPLETED            0x321F
#define FLAG_SE_HIDE_CORONET_CYNTHIA         0x3233
#define FLAG_SE_PLATES_STARTED               0x3234 // Cynthia asked for the 17 Plates (gave the Pixie Plate)
#define FLAG_SE_PLATES_REWARD                0x3235 // the Plates resonated in the Hall of Origin
#define FLAG_SE_MESPRIT_ROAMING              0x3236
#define FLAG_SE_CRESSELIA_ROAMING            0x3237
// Navel Rock (Mystic Ticket): Solgaleo at the summit, Lunala in the lower chamber. New flags, so saves that
// already finished the old Ho-Oh/Lugia encounters there still meet both.
#define FLAG_SE_CAUGHT_SOLGALEO              0x3208
#define FLAG_SE_DEFEATED_SOLGALEO            0x3209 // cleared again by the Hall of Fame
#define FLAG_SE_CAUGHT_LUNALA                0x320A
#define FLAG_SE_DEFEATED_LUNALA              0x320B // cleared again by the Hall of Fame
#define FLAG_SE_LEG_NAGANADEL                0x320C // Sevault Canyon entrance, where Melmetal stood (outside the 0x3280 block, gated by hand)
// Olivine Lighthouse: JASMINE at the top next to AMPHY once the MINERALBADGE is won (never set: shown by
// IsObjectTemplateHidden), and what the player has already heard from her there
#define FLAG_SE_QUEST_JASMINE_LIGHTHOUSE     0x320D
#define FLAG_SE_HEARD_LIGHTHOUSE_JASMINE     0x320E
#define FLAG_SE_HEARD_LIGHTHOUSE_EPILOGUE    0x320F // after the SINNOH LEAGUE

// Sinnoh Fly destinations
#define FLAG_SE_VISITED_TWINLEAF_TOWN_SINNOH     0x3220
#define FLAG_SE_VISITED_SANDGEM_TOWN_SINNOH      0x3221
#define FLAG_SE_VISITED_JUBILIFE_CITY_SINNOH     0x3222
#define FLAG_SE_VISITED_OREBURGH_CITY_SINNOH     0x3223
#define FLAG_SE_VISITED_FLOAROMA_TOWN_SINNOH     0x3224
#define FLAG_SE_VISITED_ETERNA_CITY_SINNOH       0x3225
#define FLAG_SE_VISITED_HEARTHOME_CITY_SINNOH    0x3226
#define FLAG_SE_VISITED_SOLACEON_TOWN_SINNOH     0x3227
#define FLAG_SE_VISITED_VEILSTONE_CITY_SINNOH    0x3228
#define FLAG_SE_VISITED_PASTORIA_CITY_SINNOH     0x3229
#define FLAG_SE_VISITED_CELESTIC_TOWN_SINNOH     0x322A
#define FLAG_SE_VISITED_CANALAVE_CITY_SINNOH     0x322B
#define FLAG_SE_VISITED_SNOWPOINT_CITY_SINNOH    0x322C
#define FLAG_SE_VISITED_SUNYSHORE_CITY_SINNOH    0x322D
#define FLAG_SE_VISITED_POKEMON_LEAGUE_SINNOH    0x322E
#define FLAG_SE_VISITED_FIGHT_AREA_SINNOH        0x322F
#define FLAG_SE_VISITED_SURVIVAL_AREA_SINNOH     0x3230
#define FLAG_SE_VISITED_RESORT_AREA_SINNOH       0x3231
#define FLAG_SN_BG_WELCOMED                      0x3232 // the Battleground expert has welcomed the player

// Daily rematches: Gym Leaders of Kanto and Johto at the Saffron Dojo, and the two Leagues.
// Cleared every day in DoDailyEvents (src/clock.c).
#define FLAG_DAILY_SE_DOJO_BROCK                 0x3240
#define FLAG_DAILY_SE_DOJO_MISTY                 0x3241
#define FLAG_DAILY_SE_DOJO_LT_SURGE              0x3242
#define FLAG_DAILY_SE_DOJO_ERIKA                 0x3243
#define FLAG_DAILY_SE_DOJO_KOGA                  0x3244
#define FLAG_DAILY_SE_DOJO_SABRINA               0x3245
#define FLAG_DAILY_SE_DOJO_BLAINE                0x3246
#define FLAG_DAILY_SE_DOJO_BLUE                  0x3247
#define FLAG_DAILY_SE_DOJO_FALKNER               0x3248
#define FLAG_DAILY_SE_DOJO_BUGSY                 0x3249
#define FLAG_DAILY_SE_DOJO_WHITNEY               0x324A
#define FLAG_DAILY_SE_DOJO_MORTY                 0x324B
#define FLAG_DAILY_SE_DOJO_CHUCK                 0x324C
#define FLAG_DAILY_SE_DOJO_JASMINE               0x324D
#define FLAG_DAILY_SE_DOJO_PRYCE                 0x324E
#define FLAG_DAILY_SE_DOJO_CLAIR                 0x324F
#define FLAG_DAILY_SE_KANTO_LEAGUE               0x3250
#define FLAG_DAILY_SE_SINNOH_LEAGUE              0x3251
#define FLAG_DAILY_SE_RIVAL_ORO                  0x3252
#define FLAG_DAILY_SE_RIVAL_LUCAS                0x3253
#define FLAG_DAILY_SE_HOTEL_GUEST_0              0x3254 // Pokémon Mansion Hotel terrace slot 0
#define FLAG_DAILY_SE_HOTEL_GUEST_1              0x3255 // Pokémon Mansion Hotel terrace slot 1
#define FLAG_DAILY_SE_HOTEL_GUEST_2              0x3256 // Pokémon Mansion Hotel terrace slot 2
#define FLAG_DAILY_SE_HOTEL_GUEST_3              0x3257 // Pokémon Mansion Hotel terrace slot 3
#define FLAG_DAILY_SE_HOTEL_GUEST_4              0x3258 // Pokémon Mansion Hotel terrace slot 4

// Celebi event at the Ilex Forest shrine (GS Ball from the Ruins of Alph)
#define FLAG_SE_GS_BALL_PLACED                   0x3260
#define FLAG_SE_DONE_CELEBI                      0x3261

// National Dex completion (tools/sfr/se/dexfill_events.py)
#define FLAG_SE_GIFT_STARTERS_UNOVA      0x3262
#define FLAG_SE_GIFT_STARTERS_KALOS      0x3263
#define FLAG_SE_GIFT_STARTERS_PALDEA     0x3264
#define FLAG_SE_GIFT_STARTERS_GALAR      0x3265
#define FLAG_SE_GIFT_STARTERS_ALOLA      0x3266
// Pal Park (end of Route 221): regional forms, after the Sinnoh League
#define FLAG_SE_GIFT_STARTERS_HISUI      0x3267 // lobby researcher's Hisuian starters
#define FLAG_SE_LEG_ARTICUNO_GALAR       0x3268
#define FLAG_SE_LEG_ZAPDOS_GALAR         0x3269
#define FLAG_SE_LEG_MOLTRES_GALAR        0x326A
#define FLAG_SE_ITEM_PAL_PARK_GALARICA_CUFF   0x326B
#define FLAG_SE_ITEM_PAL_PARK_GALARICA_WREATH 0x326C
#define FLAG_SE_ITEM_PAL_PARK_ICE_STONE       0x326D
#define FLAG_SE_ITEM_PAL_PARK_RAZOR_CLAW      0x326E
// Static legendary encounter flags. The unlock depends on the encounter map (see SE_ShouldHideLegend).
#define FLAG_SE_LEGENDS_START                    0x3280
#define FLAG_SE_LEG_VICTINI              0x3280
#define FLAG_SE_LEG_KELDEO               0x3281
#define FLAG_SE_LEG_MELOETTA             0x3282
#define FLAG_SE_LEG_COBALION             0x3283
#define FLAG_SE_LEG_TERRAKION            0x3284
#define FLAG_SE_LEG_VIRIZION             0x3285
#define FLAG_SE_LEG_TORNADUS             0x3286
#define FLAG_SE_LEG_THUNDURUS            0x3287
#define FLAG_SE_LEG_LANDORUS             0x3288
#define FLAG_SE_LEG_RESHIRAM             0x3289
#define FLAG_SE_LEG_ZEKROM               0x328A
#define FLAG_SE_LEG_KYUREM               0x328B
#define FLAG_SE_LEG_JIRACHI              0x328C
#define FLAG_SE_LEG_XERNEAS              0x328D
#define FLAG_SE_LEG_YVELTAL              0x328E
#define FLAG_SE_LEG_ZYGARDE              0x328F
#define FLAG_SE_LEG_DIANCIE              0x3290
#define FLAG_SE_LEG_HOOPA                0x3291
#define FLAG_SE_LEG_VOLCANION            0x3292
#define FLAG_SE_LEG_KORAIDON             0x3293
#define FLAG_SE_LEG_MIRAIDON             0x3294
#define FLAG_SE_LEG_TERAPAGOS            0x3295
#define FLAG_SE_LEG_PECHARUNT            0x3296
#define FLAG_SE_LEG_TING_LU              0x3297
#define FLAG_SE_LEG_CHIEN_PAO            0x3298
#define FLAG_SE_LEG_WO_CHIEN             0x3299
#define FLAG_SE_LEG_CHI_YU               0x329A
#define FLAG_SE_LEG_OKIDOGI              0x329B
#define FLAG_SE_LEG_MUNKIDORI            0x329C
#define FLAG_SE_LEG_FEZANDIPITI          0x329D
#define FLAG_SE_LEG_WALKING_WAKE         0x329E
#define FLAG_SE_LEG_IRON_LEAVES          0x329F
#define FLAG_SE_LEG_IRON_BOULDER         0x32A0
#define FLAG_SE_LEG_IRON_CROWN           0x32A1
#define FLAG_SE_LEG_RAGING_BOLT          0x32A2
#define FLAG_SE_LEG_GOUGING_FIRE         0x32A3
#define FLAG_SE_LEG_ZACIAN               0x32A4
#define FLAG_SE_LEG_ZAMAZENTA            0x32A5
#define FLAG_SE_LEG_ETERNATUS            0x32A6
#define FLAG_SE_LEG_KUBFU                0x32A7
#define FLAG_SE_LEG_ZARUDE               0x32A8
#define FLAG_SE_LEG_GLASTRIER            0x32A9
#define FLAG_SE_LEG_SPECTRIER            0x32AA
#define FLAG_SE_LEG_CALYREX              0x32AB
#define FLAG_SE_LEG_ENAMORUS             0x32AC
#define FLAG_SE_LEG_MANAPHY              0x32AD
#define FLAG_SE_LEG_BLACEPHALON          0x32AE
#define FLAG_SE_LEG_MARSHADOW            0x32AF
#define FLAG_SE_LEG_TAPU_FINI            0x32B0
#define FLAG_SE_LEG_NIHILEGO             0x32B1
#define FLAG_SE_LEG_POIPOLE              0x32B2
#define FLAG_SE_LEG_TAPU_LELE            0x32B3
#define FLAG_SE_LEG_TAPU_KOKO            0x32B4
#define FLAG_SE_LEG_TAPU_BULU            0x32B5
#define FLAG_SE_LEG_KARTANA              0x32B6
#define FLAG_SE_LEG_BUZZWOLE             0x32B7
#define FLAG_SE_LEG_PHEROMOSA            0x32B8
#define FLAG_SE_LEG_ZERAORA              0x32B9
#define FLAG_SE_LEG_MAGEARNA             0x32BA
#define FLAG_SE_LEG_CELESTEELA           0x32BB
#define FLAG_SE_LEG_XURKITREE            0x32BC
#define FLAG_SE_LEG_COSMOG               0x32BD
#define FLAG_SE_LEG_NECROZMA             0x32BE
#define FLAG_SE_LEG_STAKATAKA            0x32BF
#define FLAG_SE_LEG_GUZZLORD             0x32C0
#define FLAG_SE_LEG_MELTAN               0x32C1
#define FLAG_SE_LEG_TYPE_NULL            0x32C2
#define FLAG_SE_LEG_MELMETAL             0x32C3
#define FLAG_SE_LEGENDS_END                      0x32C3

// Super Emerald: side-quest objects. Never set; each one is shown only at its quest stage (see IsObjectTemplateHidden)
#define FLAG_SE_QUEST_OBJ_START          0x32C4
#define FLAG_SE_QUEST_WALLY_JOHTO        0x32C4
#define FLAG_SE_QUEST_WALLY_KANTO        0x32C5
#define FLAG_SE_QUEST_WALLY_SINNOH       0x32C6
#define FLAG_SE_QUEST_STEVEN_JOHTO       0x32C7
#define FLAG_SE_QUEST_STEVEN_KANTO       0x32C8
#define FLAG_SE_QUEST_STEVEN_SINNOH      0x32C9
#define FLAG_SE_QUEST_ROCKET_OFFICER     0x32CA
#define FLAG_SE_QUEST_PROTON             0x32CB
#define FLAG_SE_QUEST_PETREL             0x32CC
#define FLAG_SE_QUEST_ARIANA             0x32CD
#define FLAG_SE_QUEST_ARCHER             0x32CE
#define FLAG_SE_QUEST_THIEF_MTMOON       0x32CF
#define FLAG_SE_QUEST_THIEF_ROUTE24      0x32D0
#define FLAG_SE_QUEST_SPIRIT_1           0x32D1
#define FLAG_SE_QUEST_SPIRIT_2           0x32D2
#define FLAG_SE_QUEST_SPIRIT_3           0x32D3
#define FLAG_SE_QUEST_LOOKER             0x32D4
#define FLAG_SE_QUEST_MARS               0x32D5
#define FLAG_SE_QUEST_JUPITER            0x32D6
#define FLAG_SE_QUEST_SATURN             0x32D7
#define FLAG_SE_QUEST_CHARON             0x32D8
#define FLAG_SE_QUEST_OBJ_END            0x32D8

#define FLAG_SE_RECEIVED_ROTOM_CATALOG   0x32D9
#define FLAG_SE_SINNOH_TOWER             0x32DA // set while in Sinnoh's Battle Tower: Palmer is the Frontier Brain and warps lead to the Sinnoh maps
#define FLAG_SE_TOWER_DATA_SINNOH        0x32DC // the Battle Tower records loaded in the save are Sinnoh's (Hoenn's are in VAR_SE_TOWER_DATA)
#define FLAG_SE_HEARTHOME_CONTEST        0x32DB // set in Hearthome's contest lobby: Sinnoh opponents, return there after the contest
#define FLAG_SE_LISIA_TOUR_LILYCOVE      0x2665
#define FLAG_SE_LISIA_TOUR_DONE          0x2666

#define FLAG_SE_EEVEE_FAN_VAPOREON   0x32DD // Celadon Condominiums Eevee fan (Kanto): shown
#define FLAG_SE_EEVEE_FAN_JOLTEON    0x32DE // Celadon Condominiums Eevee fan (Kanto): shown
#define FLAG_SE_EEVEE_FAN_FLAREON    0x32DF // Celadon Condominiums Eevee fan (Kanto): shown
#define FLAG_SE_EEVEE_FAN_ESPEON     0x32E0 // Celadon Condominiums Eevee fan (Kanto): shown
#define FLAG_SE_EEVEE_FAN_UMBREON    0x32E1 // Celadon Condominiums Eevee fan (Kanto): shown
#define FLAG_SE_EEVEE_FAN_LEAFEON    0x32E2 // Celadon Condominiums Eevee fan (Kanto): shown
#define FLAG_SE_EEVEE_FAN_GLACEON    0x32E3 // Celadon Condominiums Eevee fan (Kanto): shown
#define FLAG_SE_EEVEE_FAN_SYLVEON    0x32E4 // Celadon Condominiums Eevee fan (Kanto): shown
#define FLAG_SE_EEVEE_FAN_DONE       0x32E5 // Eevee fan: all eight shown, Ability Patch given
#define FLAG_SE_SUNYSHORE_GYM_BARRIERS 0x32E6 // Sunyshore Gym barriers state (was shared with Mauville's FLAG_MAUVILLE_GYM_BARRIERS_STATE)
#define FLAG_SE_DOME_DATA_PWT        0x32E7 // the Battle Dome records loaded in the save are the PWT's (Hoenn's are in VAR_SE_DOME_DATA)
#define FLAG_SE_PWT_PRIZE_KANTO      0x32E8 // 0x32E8 and 0x32EB-0x32EE: first-win prize of the Kanto, Sinnoh, Kalos,
                                            // Champions and World cups received (SE_PWT_CUP_* order). 0x32E9 and 0x32EA
                                            // were shared with FLAG_SE_AUTO_RUN/INFINITE_REPEL: Johto and Hoenn moved below.
#define FLAG_SE_PWT_PRIZE_JOHTO      0x2660 // (Johto extended block, see flags_se_sevii.h)
#define FLAG_SE_PWT_PRIZE_HOENN      0x2661
#define FLAG_SE_PWT_PRIZE_GALAR      0x2662
#define FLAG_SE_PWT_PRIZE_PALDEA     0x2663
#define FLAG_SE_PWT_PRIZE_ALOLA      0x2664

// Super Emerald: villain bases after the story (second block of side-quest objects, never set;
// shown at their quest stage, see sSEQuestObjects in event_object_movement.c)
#define FLAG_SE_QUEST2_OBJ_START     0x32EF
#define FLAG_SE_QUEST_MAHOGANY       0x32EF // Rocket's return, stage 4: Mahogany hideout grunts, Archer and Ariana
#define FLAG_SE_QUEST_WAREHOUSE      0x32F0 // stage 5: Five Island Rocket Warehouse grunts and Proton
#define FLAG_SE_QUEST_CELADON        0x32F1 // stage 6: Celadon Rocket Hideout grunts and Giovanni
#define FLAG_SE_QUEST_ETERNA         0x32F2 // Looker's last case, stage 6: Eterna Galactic Building
#define FLAG_SE_QUEST_CYRUS          0x32F3 // stage 7: Cyrus in the Galactic HQ
#define FLAG_SE_QUEST2_OBJ_END       0x32F3
#define FLAG_SE_SILPH_GIFT           0x32F4 // Silph Co. president's Porygon2, after Giovanni
#define FLAG_SE_GOLDENROD_TM_LADY    0x32F5 // Goldenrod Dept. Store 5F: TM for the lead POKEMON's friendship
#define FLAG_SE_GOT_HIDDEN_POWER_TM  0x32F6 // Lake of Rage: the HIDDEN POWER guru's TM
#define FLAG_SE_GOT_ROUTE32_ROAR     0x32F7 // Route 32: the ROAR man's TM
#define FLAG_SE_GOT_BYRON_APOLOGY    0x32F8 // Iron Island house: BYRON's apology gift
#define FLAG_SE_GOT_ROUTE217_SPELL_TAG 0x32F9 // Route 217 house: SPELL TAG
#define FLAG_SE_GOT_ROUTE221_BELT    0x32FA // Route 221 house: EXPERT BELT
#define FLAG_SE_HIDE_IRON_ISLAND_BYRON 0x32FB // Iron Island house: BYRON is back at the CANALAVE GYM
#define FLAG_SE_HIDE_SNOWPOINT_MAYLENE 0x32FC // Snowpoint Center: MAYLENE is back at the VEILSTONE GYM
#define FLAG_SE_AUTO_RUN             0x32E9 // L menu: run without holding B (B then walks)
#define FLAG_SE_INFINITE_REPEL       0x32EA // L menu: weaker wild Pokemon never appear (like a Repel that never runs out)
#define FLAG_SE_PILLAR_COVE_ITEM     0x32FD // Five Island: item on the sand spit west of the MEMORIAL PILLAR (fisher hint)
#define FLAG_SE_GIOVANNI_REWARD_PENDING 0x32FE
#define FLAG_SE_CYRUS_REWARD_PENDING    0x32FF

#endif // GUARD_CONSTANTS_FLAGS_SE_SINNOH_H
