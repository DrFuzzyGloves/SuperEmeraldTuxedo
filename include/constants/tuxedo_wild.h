#ifndef GUARD_CONSTANTS_TUXEDO_WILD_H
#define GUARD_CONSTANTS_TUXEDO_WILD_H

// - OOOO1 - Wild table modes
#define WILD_ENCOUNTER_CLASSIC         0
#define WILD_ENCOUNTER_EXPANDED        1
#define WILD_ENCOUNTER_HABITAT         2
#define WILD_ENCOUNTER_RANDOM          3
#define WILD_ENCOUNTER_HABITAT_LEGEND  4
#define WILD_ENCOUNTER_HABITAT_ALL     5
#define WILD_ENCOUNTER_RANDOM_LEGEND   6
#define WILD_ENCOUNTER_RANDOM_ALL      7
#define WILD_ENCOUNTER_COUNT           8

// - OOOO2 - Tier roll cutoffs (0-1023)
#define WILD_TIER_1_END         475
#define WILD_TIER_2_END         825
#define WILD_TIER_3_END         975

// - OOOO2 - Rod and legend tier cutoffs
// Habitat and Random rod tiers while wild weighting is on. Rolls are 0-1023.
#define WILD_OLD_ROD_T1_END     750
#define WILD_OLD_ROD_T2_END     975
#define WILD_OLD_ROD_T3_END     1020
#define WILD_GOOD_ROD_T1_END    600
#define WILD_GOOD_ROD_T2_END    875
#define WILD_GOOD_ROD_T3_END    1000
#define WILD_SUPER_ROD_T1_END   400
#define WILD_SUPER_ROD_T2_END   700
#define WILD_SUPER_ROD_T3_END   900
#define WILD_LEGEND_T4_END      750
#define WILD_LEGEND_T5_END      950
#define WILD_ALL_T4_END         700
#define WILD_ALL_T5_END         900
#define WILD_ALL_T6_END         985

#define WILD_ZONE_NONE   0
#define WILD_ZONE_ROLLED 1
#define WILD_ZONE_EMPTY  2

#endif // GUARD_CONSTANTS_TUXEDO_WILD_H
