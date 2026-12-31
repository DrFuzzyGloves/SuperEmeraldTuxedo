#ifndef GUARD_CONSTANTS_TUNING_VALUES_H
#define GUARD_CONSTANTS_TUNING_VALUES_H

//================================================================//
// Shared tuning values
//================================================================//
// Edit the numbers here. The functions that use them keep the same work
// and read these names.
//
// Per-species evolution levels stay in src/data/pokemon/species_info/.
// Level bands for wilds, trainers, bosses, and static legendaries stay
// in src/level_scale.c.

// - HHHH6 / HHHH8 / HHHH9 / KKKK22 - Stand-in levels when evolution data lists 0
#define EVO_ZERO_LEVEL_BOSS            25 // Boss stand-in when the table lists 0
#define EVO_ZERO_LEVEL_TRAINER         30 // Trainer stand-in when the table lists 0
#define EVO_ZERO_LEVEL_WILD            35 // Wild stand-in when the table lists 0

// - HHHH11 - Floor for stone, item, and other alternative evolution methods
#define EVO_ALT_METHOD_LEVEL           50 // Level required before a stone or item evolution can roll

// - HHHH6 / HHHH8 / HHHH9 / KKKK22 - Evolution chance curves
// Chance is base + (levels past the requirement * gain), then clamped.
// The roll is 0-1023 and succeeds when it is below the chance.
// A real level evolution uses the boss curve for wilds, trainers, and bosses.
// A trainer or boss alternative path uses the trainer curve.
// A wild alternative path, and any stone or item evolution, uses the wild curve.
#define EVO_CHANCE_BOSS_BASE          700 // Level-method chance at the required level
#define EVO_CHANCE_BOSS_GAIN           70 // Level-method chance added per level past the requirement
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

#endif // GUARD_CONSTANTS_TUNING_VALUES_H
