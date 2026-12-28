#ifndef GUARD_CONSTANTS_NUZLOCKE_H
#define GUARD_CONSTANTS_NUZLOCKE_H

// - YYYY - Nuzlocke settings
// Defaults are 0: the game plays as it does with these options untouched.
#define NUZ_ITEMS_CLASSIC   0
#define NUZ_ITEMS_ONE       1
#define NUZ_ITEMS_HELD      2
#define NUZ_ITEMS_OFF       3

// - YYYY4 - Faint and wipe
#define NUZ_FAINT_NORMAL    0
#define NUZ_FAINT_GRAVEYARD 1
#define NUZ_FAINT_LOCK      2
#define NUZ_FAINT_RELEASE   3

#define NUZ_WIPE_NORMAL     0
#define NUZ_WIPE_CONTINUE   1
#define NUZ_WIPE_RUN_OVER   2

// - YYYY2 - Catch key
#define NUZ_CATCH_OFF       0
#define NUZ_CATCH_MAP       1
#define NUZ_CATCH_ZONE      2
#define NUZ_CATCH_BADGE     3

// - YYYY4 - Dupe, static, shiny, grace, nickname, reset
#define NUZ_DUPE_OFF        0
#define NUZ_DUPE_EXACT      1
#define NUZ_DUPE_FAMILY     2
#define NUZ_DUPE_FAM_SKIP   3

#define NUZ_STATIC_BONUS    0
#define NUZ_STATIC_ZONE     1
#define NUZ_STATIC_GIFT     2
#define NUZ_STATIC_BANNED   3

#define NUZ_SHINY_OFF       0
#define NUZ_SHINY_CATCH     1
#define NUZ_SHINY_USE       2
#define NUZ_SHINY_IMMORTAL  3

#define NUZ_GRACE_NONE      0
#define NUZ_GRACE_BALL      1
#define NUZ_GRACE_RIVAL     2
#define NUZ_GRACE_GYM       3

#define NUZ_NICK_CLASSIC    0
#define NUZ_NICK_FORCED     1
#define NUZ_NICK_RANDOM     2

#define NUZ_RESET_OFF       0
#define NUZ_RESET_PROMPT    1
#define NUZ_RESET_AUTO      2

// - YYYY5 - Whiteout actions
#define NUZ_WO_NORMAL       0
#define NUZ_WO_CONTINUE     1
#define NUZ_WO_TITLE        2
#define NUZ_WO_DESK         3
#define NUZ_WO_PROMPT       4

#define NUZ_CAUGHT_MAP_CAP  64

#endif // GUARD_CONSTANTS_NUZLOCKE_H
