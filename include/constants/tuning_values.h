#ifndef GUARD_CONSTANTS_TUNING_VALUES_H
#define GUARD_CONSTANTS_TUNING_VALUES_H

//================================================================//
// Shared tuning values
//================================================================//
// Edit the numbers here. The functions that use them keep the same work
// and read these names.
//
// Per-species evolution levels stay in src/data/pokemon/species_info/.
// Encounter rates, species lists, zone sheets, family sheets, learnsets,
// trainer parties, and map data stay in their own tables.

//================================================================//
// - HHHH / KKKK - Evolution
//================================================================//

// - HHHH6 / HHHH8 / HHHH9 / KKKK22 - Stand-in levels when evolution data lists 0
#define EVO_ZERO_LEVEL_BOSS            25 // Boss stand-in when the table lists 0
#define EVO_ZERO_LEVEL_TRAINER         30 // Trainer stand-in when the table lists 0
#define EVO_ZERO_LEVEL_WILD            35 // Wild stand-in when the table lists 0

// - HHHH11 - Floor for stone, item, and other alternative evolution methods
#define EVO_ALT_METHOD_LEVEL           40 // Level required before a stone or item evolution can roll

// - HHHH6 / HHHH8 / HHHH9 / KKKK22 - Evolution chance curves
// Chance is base + (levels past the requirement * gain), then clamped.
// The roll is 0-1023 and succeeds when it is below the chance.
// A real level evolution uses the boss curve for wilds, trainers, and bosses.
// A trainer or boss alternative path uses the trainer curve.
// A wild alternative path, and any stone or item evolution, uses the wild curve.
#define EVO_CHANCE_BOSS_BASE          710 // Level-method chance at the required level
#define EVO_CHANCE_BOSS_GAIN          100 // Level-method chance added per level past the requirement
#define EVO_CHANCE_TRAINER_BASE       400 // Trainer/boss alternative-path chance at the stand-in level
#define EVO_CHANCE_TRAINER_GAIN        40 // Trainer/boss alternative-path chance added per extra level
#define EVO_CHANCE_WILD_BASE          200 // Wild alternative-path and stone/item chance at the requirement
#define EVO_CHANCE_WILD_GAIN           20 // Wild alternative-path and stone/item chance added per extra level
#define EVO_CHANCE_MIN                  0 // Chance never falls below this
#define EVO_CHANCE_ITEM_CAP           500 // Stone and item evolutions stop climbing here
#define EVO_CHANCE_CAP               1010 // Other evolutions stop climbing here
#define EVO_CHANCE_ROLL_MASK         1023 // Evolution roll is Random() & this mask
#define EVO_EVERSTONE_CHANCE         1000 // Failed level evolution at this chance can give an Everstone

// - UUUU9 - Player EVOLVE skill reduction
// EVOLVE is 0 before the start level, then 1 at that level, and rises by 1 each later level.
#define PLAYER_EVOLVE_START_LEVEL       6 // Player level where EVOLVE starts lowering the threshold
#define PLAYER_EVOLVE_LEVEL_BIAS        5 // Reduction is player level minus this once EVOLVE is active
#define PLAYER_EVOLVE_MIN_LEVEL         1 // A player level evolution never asks for less than this

//================================================================//
// - HHHH / KKKK - Level bands
//================================================================//
// Index 0 Casual .. 7 Legendary. Lower and upper are percent from the scale point.
// Flat is added after the scale point is clamped. Percent is applied after the flat.
// Elite uses the boss band. Static lower and upper are signed so a negative bound
// can sit past the scale point.

// - HHHH5 / HHHH13 - Wild level band
// Normal wilds, including T5-7 zone rolls, share this band. Level is chosen
// before the species, and the code has no separate T5-7 or legendary bonus.
// Legendary stays on the scale point. The old +7 pushed a weighted point of
// 33 up to the 20% ceiling.
#define LEVEL_BAND_WILD_LOWER          {20, 16, 12, 10, 9, 8, 7, 6}
#define LEVEL_BAND_WILD_UPPER          {0, 1, 2, 3, 4, 5, 7, 9}
#define LEVEL_BAND_WILD_FLAT           {-10, -8, -6, -4, -2, -1, 0, 1}
#define LEVEL_BAND_WILD_PERCENT        {0, 0, 0, 0, 0, 0, 0, 0}

// - HHHH2 / HHHH13 - Trainer level band
#define LEVEL_BAND_TRAINER_LOWER       {12, 11, 10, 9, 8, 7, 6, 5}
#define LEVEL_BAND_TRAINER_UPPER       {2, 4, 6, 8, 9, 10, 11, 12}
#define LEVEL_BAND_TRAINER_FLAT        {-4, -3, -2, -1, 0, 0, 1, 2}
#define LEVEL_BAND_TRAINER_PERCENT     {-8, -6, -4, -2, -1, 0, 1, 2}

// - HHHH7 / KKKK21 / HHHH13 - Boss and elite level band
#define LEVEL_BAND_BOSS_LOWER          {10, 9, 8, 7, 6, 5, 4, 3}
#define LEVEL_BAND_BOSS_UPPER          {6, 7, 8, 9, 10, 11, 12, 13}
#define LEVEL_BAND_BOSS_FLAT           {-4, -3, -2, -1, 0, 1, 2, 3}
#define LEVEL_BAND_BOSS_PERCENT        {-5, -3, -2, -1, 0, 1, 2, 3}
#define LEVEL_BAND_ELITE_LOWER         LEVEL_BAND_BOSS_LOWER
#define LEVEL_BAND_ELITE_UPPER         LEVEL_BAND_BOSS_UPPER
#define LEVEL_BAND_ELITE_FLAT          LEVEL_BAND_BOSS_FLAT
#define LEVEL_BAND_ELITE_PERCENT       LEVEL_BAND_BOSS_PERCENT

// - HHHH14 - Static legendary level band
// Placeholders for the static legendary band. These match the committed
// normal wild band until the player fills in the static values.
// Lower and upper are signed so a negative bound can sit past the scale point.
// Random wilds, including T5-7, and Legend Hunt stay on the wild band.
#define LEVEL_BAND_STATIC_LOWER        {4, 0, -2, -4, -6, -8, -10, -12}
#define LEVEL_BAND_STATIC_UPPER        {8, 10, 12, 14, 16, 18, 20, 25}
#define LEVEL_BAND_STATIC_FLAT         {-1, 0, 1, 2, 3, 4, 5, 6}
#define LEVEL_BAND_STATIC_PERCENT      {0, 1, 2, 3, 4, 5, 6, 7}

// - HHHH1 - Badge scale base: BADGE_LEVEL_BASE + BADGE_LEVEL_PER_BADGE per badge
#define BADGE_LEVEL_BASE                5
#define BADGE_LEVEL_PER_BADGE           6

// - HHHH2 - Level variance of -1 / 0 / +1
#define LEVEL_VARIANCE_ROLL_MASK     1023
#define LEVEL_VARIANCE_MINUS_MAX      255 // roll <= this lowers the level by 1
#define LEVEL_VARIANCE_PLUS_MIN       767 // roll >= this raises the level by 1

// - PPPP3 - Obedience
// Starts at the floor. Every badge from any region adds the badge step.
// Each trainer level above 1 adds the player-level step. The total caps at 100.
#define OBEDIENCE_LEVEL_FLOOR          15
#define OBEDIENCE_PER_BADGE             3
#define OBEDIENCE_PER_PLAYER_LEVEL      3

//================================================================//
// - OOOO - Wild tables
//================================================================//

// - OOOO2 - Tier roll cutoffs (0-1023)
#define WILD_TIER_1_END               475
#define WILD_TIER_2_END               850
#define WILD_TIER_3_END               985

// - OOOO2 - Rod and legend tier cutoffs
// Habitat and Random rod tiers while wild weighting is on. Rolls are 0-1023.
#define WILD_OLD_ROD_T1_END           750
#define WILD_OLD_ROD_T2_END           975
#define WILD_OLD_ROD_T3_END          1020
#define WILD_GOOD_ROD_T1_END          600
#define WILD_GOOD_ROD_T2_END          875
#define WILD_GOOD_ROD_T3_END         1000
#define WILD_SUPER_ROD_T1_END         400
#define WILD_SUPER_ROD_T2_END         700
#define WILD_SUPER_ROD_T3_END         950
#define WILD_LEGEND_T4_END            900
#define WILD_LEGEND_T5_END            990
#define WILD_ALL_T4_END               850
#define WILD_ALL_T5_END               925
#define WILD_ALL_T6_END               985

// - OOOO3 / OOOO7 / OOOO13 - Wild tickets (Habitat modes with Wild Weights on)
// 1. A family that fits starts with WILD_BASE_TICKETS.
// 2. A preferred family starts with WILD_PREFERRED_BONUS_TICKETS, plus
//    WILD_BASE_TICKETS if it also fits.
// 3. tickets = (tickets + WILD_CLIMATE_MATCH_TICKETS * matches) * full matches.
// 4. Preferred type: tickets = (tickets + WILD_PREFERRED_TYPE_TICKETS) * WILD_PREFERRED_TYPE_MULT.
// 5. Home region: (tickets + WILD_HOME_BONUS_TICKETS) * WILD_HOME_TICKET_MULT.
// Wild Weights Off stays one flat ticket. Random mode returns 1.
#define WILD_BASE_TICKETS               1
#define WILD_PREFERRED_BONUS_TICKETS   20
#define WILD_CLIMATE_MATCH_TICKETS      4
#define WILD_PREFERRED_TYPE_TICKETS     4
#define WILD_PREFERRED_TYPE_MULT        2
#define WILD_HOME_BONUS_TICKETS         5
#define WILD_HOME_TICKET_MULT           2
#define WILD_PREFERRED_MAX              8 // Preferred families used per pool

// - OOOO7 / VVVV5 - Enemy roster home-region lots
#define REGION_HOME_TICKET_MULT         3

// - OOOO9 / SSSS2 - Form rolls are 0 through this last roll
#define WILD_FORM_LAST               1023

// - OOOO14 - Stage-zone misses banned for one pull
#define WILD_STAGE_BAN_MAX              8

//================================================================//
// - UUUU - Player Level
//================================================================//

// - UUUU2 - Player level range
#define PLAYER_LEVEL_MIN                1
#define PLAYER_LEVEL_MAX               15

// - UUUU2 - XP curve
// Total XP required to reach each level. Index 0 unused; level 1 starts at 0.
// Level 2 costs 20, and each later level costs 8 more than the one before.
#define PLAYER_LEVEL_TOTAL_XP \
{ \
    [1]  = 0, \
    [2]  = 20, \
    [3]  = 48, \
    [4]  = 84, \
    [5]  = 128, \
    [6]  = 180, \
    [7]  = 240, \
    [8]  = 308, \
    [9]  = 384, \
    [10] = 468, \
    [11] = 560, \
    [12] = 660, \
    [13] = 768, \
    [14] = 884, \
    [15] = 1008, \
}
#define PLAYER_XP_CAP                1008

// - UUUU3 - XP award amounts
#define PLAYER_XP_CATCH                 1
#define PLAYER_XP_CATCH_T5              3 // sub-legend
#define PLAYER_XP_CATCH_T6              4 // legend
#define PLAYER_XP_CATCH_T7              5 // mythical
#define PLAYER_XP_CATCH_LEGEND          PLAYER_XP_CATCH_T5 // legacy alias
#define PLAYER_XP_NEW_DEX               1 // new Pokédex caught entry (stacks with catch XP)
#define PLAYER_XP_WIN_WILD              1
#define PLAYER_XP_WIN_TRAINER           2
#define PLAYER_XP_WIN_RIVAL             4
#define PLAYER_XP_WIN_TEAM              4
#define PLAYER_XP_WIN_GYM               4
#define PLAYER_XP_WIN_ELITE             5
#define PLAYER_XP_WIN_CHAMP            10
#define PLAYER_XP_FAST_MULT             2 // Fast doubles each award

// - UUUU5 - Catch boost table
// Catch overwrite rank: 1%..10% at levels 6..15 (TryPlayerCatchBoostOverwrite).
#define PLAYER_CATCH_BOOST_BY_LEVEL \
{ \
    [1] = 0, [2] = 0, [3] = 0, [4] = 0, [5] = 0, \
    [6] = 1, [7] = 2, [8] = 3, [9] = 4, [10] = 5, \
    [11] = 6, [12] = 7, [13] = 8, [14] = 9, [15] = 10, \
}
#define PLAYER_CATCH_OVERWRITE_ROLL  1023 // overwrite roll is Random() % this
#define PLAYER_CATCH_OVERWRITE_STEP    10 // chance points per catch-boost rank

// - UUUU6 - Friend boost table
// Friend boost: off until Player Level 15, then +10 flat on each positive gain.
#define PLAYER_FRIEND_BOOST_BY_LEVEL \
{ \
    [1] = 0, [2] = 0, [3] = 0, [4] = 0, [5] = 0, \
    [6] = 0, [7] = 0, [8] = 0, [9] = 0, [10] = 0, \
    [11] = 0, [12] = 0, [13] = 0, [14] = 0, [15] = 10, \
}

// - UUUU8 - Income perk (prize money and Pay Day on the skills screen)
// Off before start level; then (level - bias) * step percent bonus.
#define PLAYER_INCOME_START_LEVEL       6
#define PLAYER_INCOME_LEVEL_BIAS        5 // Subtracted from level before the step is applied
#define PLAYER_INCOME_STEP              5

// - OOOO - Luck perk (lowers wild tier roll cutoffs on the skills screen)
// Off before start level; then (level - bias) * step is subtracted from each cutoff.
#define PLAYER_LUCK_START_LEVEL         6
#define PLAYER_LUCK_LEVEL_BIAS          5 // Subtracted from level before the step is applied
#define PLAYER_LUCK_STEP                5

// - UUUU7 - Player TM tier (skills screen; shop uses per-TM unlock levels)
#define PLAYER_TM_TIER_START_LEVEL      6 // TM tier is 0 before this, then level minus the bias
#define PLAYER_TM_TIER_LEVEL_BIAS       5

// - UUUU7 - Gym leader TM reward
// First two badges are tier 1, then two badges per later tier.
#define GYM_TM_TIER1_BADGES             2
#define GYM_TM_TIER2_BADGES             4
#define GYM_TM_TIER3_BADGES             6
#define GYM_TM_PRICES                  {3000, 7500, 12000, 20000}

//================================================================//
// - GGGG / IIII - Experience modifier
//================================================================//

// - GGGG6 - Classic = stock scaled; Flat = stock raw before level scale
#define XP_CLASSIC_FLAT_BONUS_NUM     150 // Traded, Lucky Egg, and Exp. Charm
#define XP_CLASSIC_FLAT_BONUS_DEN     100
#define XP_CLASSIC_FLAT_GEN6_NUM     4915 // Unevolved and affection
#define XP_CLASSIC_FLAT_GEN6_DEN     4096
#define XP_CLASSIC_FLAT_FLOOR           1

// - GGGG1 - Additive bonus pool (Smooth / Steep)
#define XP_POOL_BASE                  100
#define XP_POOL_TRADED                 30
#define XP_POOL_LUCKY_EGG              30
#define XP_POOL_UNEVOLVED              20
#define XP_POOL_AFFECTION              20
#define XP_POOL_EXP_CHARM              30
#define XP_POOL_DEN                   100

// - IIII1 - Old experience factor. Smooth/Steep divide here; Classic/Flat divide at the yield.
#define XP_YIELD_DIVISOR                7

// - GGGG3 - Blunting factor
#define XP_SMOOTH_K                    38
#define XP_SMOOTH_BLUNT_PCT           115
#define XP_STEEP_K                     15
#define XP_STEEP_BLUNT_PCT            145
#define XP_BLUNT_PCT_DEN              100
#define XP_BLUNT_PLAYER_FLOOR           1

// - GGGG4 - Floor of 1 and 3x ceiling
#define XP_SMOOTH_STEEP_FLOOR           1
#define XP_SMOOTH_STEEP_CEILING_MULT    3

// - GGGG2 - Soft level cap after the scaled formula
#define XP_SOFTCAP_BASE                60
#define XP_SMOOTH_SOFTCAP_STEP         15
#define XP_STEEP_SOFTCAP_STEP          30
#define XP_SOFTCAP_VARIANCE_BASE     9500
#define XP_SOFTCAP_VARIANCE_MASK     1023
#define XP_SOFTCAP_PCT_DEN            100
#define XP_SOFTCAP_VARIANCE_DEN     10000
#define XP_SOFTCAP_FLOOR                1

// - GGGG7 - Badge-based XP Cap base: XP_CAP_BADGE_BASE + XP_CAP_PER_BADGE per badge
#define XP_CAP_BADGE_BASE              15
#define XP_CAP_PER_BADGE                6
#define XP_CAP_FLOOR                    1

// - GGGG7 - XP Cap offset per setting
// Classic unused; Rookie…Expert = +4…-1 vs the badge base.
#define XP_CAP_OFFSET_CLASSIC           0
#define XP_CAP_OFFSET_ROOKIE            4
#define XP_CAP_OFFSET_NOVICE            3
#define XP_CAP_OFFSET_AVERAGE           2
#define XP_CAP_OFFSET_EXPERIENCED       1
#define XP_CAP_OFFSET_VETERAN           0
#define XP_CAP_OFFSET_EXPERT           -1

// - GGGG7 - Next uncleared gym/champion ace level
#define XP_CAP_ACE_ROXANNE             15
#define XP_CAP_ACE_BRAWLY              19
#define XP_CAP_ACE_WATTSON             24
#define XP_CAP_ACE_FLANNERY            29
#define XP_CAP_ACE_NORMAN              31
#define XP_CAP_ACE_WINONA              33
#define XP_CAP_ACE_TATE_LIZA           42
#define XP_CAP_ACE_JUAN                46
#define XP_CAP_ACE_WALLACE             58

//================================================================//
// - TTTT - Legend hunt
//================================================================//
#define LEGEND_HUNT_PRESSURE_START     50
#define LEGEND_HUNT_PRESSURE_STEP       1
#define LEGEND_HUNT_PRESSURE_ENCOUNTER 50
#define LEGEND_HUNT_PRESSURE_CAP      500
#define LEGEND_HUNT_ROLL_RANGE       1024
#define LEGEND_HUNT_SUB_CUTOFF        600
#define LEGEND_HUNT_LEGEND_CUTOFF     900
#define LEGEND_HUNT_RATING_CAP         10
#define LEGEND_HUNT_RATING_LEGEND       5
#define LEGEND_HUNT_RATING_MYTHICAL    10
#define LEGEND_HUNT_POINTS_SUB          1
#define LEGEND_HUNT_POINTS_LEGEND       2
#define LEGEND_HUNT_HOME_WEIGHT         5 // Home-region hunt weight
#define LEGEND_HUNT_AWAY_WEIGHT         1

//================================================================//
// - JJJJ13 / NNNN2 - Start and audio
//================================================================//
#define NEW_GAME_START_MONEY         3000
#define OPTIONS_VOLUME_INTERNAL_100    12 // label 100%
#define OPTIONS_VOLUME_INTERNAL_75      7 // label 75% -> 60%
#define OPTIONS_VOLUME_INTERNAL_50      4 // label 50% -> 30%
#define OPTIONS_VOLUME_INTERNAL_25      2 // label 25% -> 15%

#endif // GUARD_CONSTANTS_TUNING_VALUES_H
