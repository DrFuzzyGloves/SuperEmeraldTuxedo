// - KKKK2 - Saved static rosters
// - KKKK6 / KKKK10 - Ace moves are written per level band below
/* Editable boss roster. The build packs this file into the ROM. */
/* Ace lists contain only filled aces. Filler lists still end with SPECIES_NONE. */
/* Slim boss roster pools — included from boss_roster.c */
/* Per-band: moves, item, abilityNum, forcedSpecies (NONE = family + evo). */
/* Bands: 1-15 / 16-24 / 25-35 / 36-100. */
/* Includes below help VS Code IntelliSense when editing this file alone. */

#include "boss_roster.h"
#include "constants/species.h"
#include "constants/moves.h"
#include "constants/items.h"

// - KKKK44 - Boss Roster - GYM LEADER: BROCK

// - Normal Pool
static const enum Species sBrockViableFamilies[] =
{
    SPECIES_GEODUDE, // 1
    SPECIES_ONIX, // 2
    SPECIES_RHYHORN, // 3
    SPECIES_OMANYTE, // 4
    SPECIES_KABUTO, // 5
    SPECIES_SHUCKLE, // 6
    SPECIES_SUDOWOODO, // 7
    SPECIES_ARON, // 8
    SPECIES_NOSEPASS, // 9
    SPECIES_LILEEP, // 10
    SPECIES_ROGGENROLA, // 11
    SPECIES_DWEBBLE, // 12
    SPECIES_TIRTOUGA, // 13
    SPECIES_CARBINK, // 14
    SPECIES_STONJOURNER, // 15
    SPECIES_KLAWF, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sBrockAces[] =
{
        {
            .family = SPECIES_ONIX,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_BIND, MOVE_HARDEN, MOVE_ROCK_TOMB},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_TOMB, MOVE_BULLDOZE, MOVE_SCREECH, MOVE_HARDEN},
                .heldItem = ITEM_HARD_STONE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_DIG, MOVE_GYRO_BALL, MOVE_CURSE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_STEELIX,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_HEAVY_SLAM, MOVE_BODY_PRESS, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_STEELIX,
            },
            },
        },
        {
            .family = SPECIES_SHIELDON,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_PROTECT, MOVE_ROCK_TOMB, MOVE_METAL_SOUND},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_TOMB, MOVE_TAKE_DOWN, MOVE_IRON_DEFENSE, MOVE_PROTECT},
                .heldItem = ITEM_RINDO_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_IRON_HEAD, MOVE_IRON_DEFENSE, MOVE_METAL_BURST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BASTIODON,
            },
            {
                .moves = {MOVE_BODY_PRESS, MOVE_IRON_DEFENSE, MOVE_HEAVY_SLAM, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BASTIODON,
            },
            },
        },
        {
            .family = SPECIES_NACLI,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HARDEN, MOVE_ROCK_THROW, MOVE_MUD_SHOT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SMACK_DOWN, MOVE_HEADBUTT, MOVE_HARDEN, MOVE_MUD_SHOT},
                .heldItem = ITEM_PASSHO_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SALT_CURE, MOVE_IRON_DEFENSE, MOVE_RECOVER, MOVE_ROCK_SLIDE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NACLSTACK,
            },
            {
                .moves = {MOVE_SALT_CURE, MOVE_RECOVER, MOVE_IRON_DEFENSE, MOVE_BODY_PRESS},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GARGANACL,
            },
            },
        },
        {
            .family = SPECIES_ROLYCOLY,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_SMOKESCREEN, MOVE_RAPID_SPIN, MOVE_SMACK_DOWN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_TOMB, MOVE_FLAME_CHARGE, MOVE_INCINERATE, MOVE_RAPID_SPIN},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_CARKOL,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_HEAT_CRASH, MOVE_WILL_O_WISP, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_COALOSSAL,
            },
            {
                .moves = {MOVE_HEAT_CRASH, MOVE_ROCK_SLIDE, MOVE_WILL_O_WISP, MOVE_BODY_PRESS},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_COALOSSAL,
            },
            },
        },
};

const struct BossRosterPool gBrockBossPool =
{
    .viableFamilies = sBrockViableFamilies,
    .aces = sBrockAces,
};

// - KKKK45 - Boss Roster - GYM LEADER: MISTY

// - Normal Pool
static const enum Species sMistyViableFamilies[] =
{
    SPECIES_STARYU, // 1
    SPECIES_STARYU, // 2
    SPECIES_PSYDUCK, // 3
    SPECIES_GOLDEEN, // 4
    SPECIES_HORSEA, // 5
    SPECIES_MAGIKARP, // 6
    SPECIES_REMORAID, // 7
    SPECIES_CARVANHA, // 8
    SPECIES_CORPHISH, // 9
    SPECIES_BUIZEL, // 10
    SPECIES_PANPOUR, // 11
    SPECIES_BINACLE, // 12
    SPECIES_CLAUNCHER, // 13
    SPECIES_CHEWTLE, // 14
    SPECIES_ARROKUDA, // 15
    SPECIES_WIGLETT, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sMistyAces[] =
{
        {
            .family = SPECIES_STARYU,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_TACKLE, MOVE_RAPID_SPIN, MOVE_SWIFT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_PSYBEAM, MOVE_SWIFT, MOVE_RECOVER},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_PSYCHIC, MOVE_DAZZLING_GLEAM, MOVE_RECOVER},
                .heldItem = ITEM_WISE_GLASSES,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HYDRO_PUMP, MOVE_PSYCHIC, MOVE_ICE_BEAM, MOVE_THUNDERBOLT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_STARMIE,
            },
            },
        },
        {
            .family = SPECIES_CARVANHA,
            .bands = {
            {
                .moves = {MOVE_AQUA_JET, MOVE_BITE, MOVE_LEER, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AQUA_JET, MOVE_BITE, MOVE_ICE_FANG, MOVE_SCREECH},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_PROTECT},
                .heldItem = ITEM_MUSCLE_BAND,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SHARPEDO,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_CLOSE_COMBAT, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SHARPEDO,
            },
            },
        },
        {
            .family = SPECIES_CLAUNCHER,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_VICE_GRIP, MOVE_SMACK_DOWN, MOVE_FLAIL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_MUD_SHOT, MOVE_AQUA_JET, MOVE_U_TURN},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_DARK_PULSE, MOVE_DRAGON_PULSE, MOVE_AURA_SPHERE},
                .heldItem = ITEM_WISE_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_DARK_PULSE, MOVE_DRAGON_PULSE, MOVE_AURA_SPHERE},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CLAWITZER,
            },
            },
        },
        {
            .family = SPECIES_ARROKUDA,
            .bands = {
            {
                .moves = {MOVE_AQUA_JET, MOVE_PECK, MOVE_FURY_ATTACK, MOVE_AGILITY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AQUA_JET, MOVE_BITE, MOVE_BRICK_BREAK, MOVE_FLIP_TURN},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_FLIP_TURN},
                .heldItem = ITEM_MUSCLE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BARRASKEWDA,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_CLOSE_COMBAT, MOVE_PSYCHIC_FANGS, MOVE_FLIP_TURN},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BARRASKEWDA,
            },
            },
        },
};

const struct BossRosterPool gMistyBossPool =
{
    .viableFamilies = sMistyViableFamilies,
    .aces = sMistyAces,
};

// - KKKK46 - Boss Roster - GYM LEADER: LT. SURGE

// - Normal Pool
static const enum Species sLtSurgeViableFamilies[] =
{
    SPECIES_VOLTORB, // 1
    SPECIES_MAGNEMITE, // 2
    SPECIES_ELECTABUZZ, // 3
    SPECIES_MAREEP, // 4
    SPECIES_CHINCHOU, // 5
    SPECIES_ELECTRIKE, // 6
    SPECIES_PLUSLE, // 7
    SPECIES_MINUN, // 8
    SPECIES_SHINX, // 9
    SPECIES_PACHIRISU, // 10
    SPECIES_JOLTIK, // 11
    SPECIES_TYNAMO, // 12
    SPECIES_HELIOPTILE, // 13
    SPECIES_TOGEDEMARU, // 14
    SPECIES_WATTREL, // 15
    SPECIES_PAWMI, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sLtSurgeAces[] =
{
        {
            .family = SPECIES_PIKACHU,
            .bands = {
            {
                .moves = {MOVE_THUNDER_SHOCK, MOVE_QUICK_ATTACK, MOVE_TAIL_WHIP, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHOCK_WAVE, MOVE_QUICK_ATTACK, MOVE_FEINT, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_RAICHU,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_BRICK_BREAK, MOVE_GRASS_KNOT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_RAICHU,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_FOCUS_BLAST, MOVE_GRASS_KNOT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_RAICHU,
            },
            },
        },
        {
            .family = SPECIES_EEVEE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_QUICK_ATTACK, MOVE_SAND_ATTACK, MOVE_BABY_DOLL_EYES},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_THUNDER_FANG, MOVE_QUICK_ATTACK, MOVE_DOUBLE_KICK, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_JOLTEON,
            },
            {
                .moves = {MOVE_DISCHARGE, MOVE_VOLT_SWITCH, MOVE_SHADOW_BALL, MOVE_QUICK_ATTACK},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_JOLTEON,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_SHADOW_BALL, MOVE_ALLURING_VOICE},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_JOLTEON,
            },
            },
        },
        {
            .family = SPECIES_PAWMI,
            .bands = {
            {
                .moves = {MOVE_THUNDER_SHOCK, MOVE_SCRATCH, MOVE_QUICK_ATTACK, MOVE_CHARGE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SPARK, MOVE_MACH_PUNCH, MOVE_BITE, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_PAWMO,
            },
            {
                .moves = {MOVE_THUNDER_PUNCH, MOVE_ARM_THRUST, MOVE_ICE_PUNCH, MOVE_VOLT_SWITCH},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_PAWMOT,
            },
            {
                .moves = {MOVE_DOUBLE_SHOCK, MOVE_CLOSE_COMBAT, MOVE_ICE_PUNCH, MOVE_MACH_PUNCH},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_PAWMOT,
            },
            },
        },
        {
            .family = SPECIES_WATTREL,
            .bands = {
            {
                .moves = {MOVE_THUNDER_SHOCK, MOVE_PECK, MOVE_QUICK_ATTACK, MOVE_GROWL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PLUCK, MOVE_SPARK, MOVE_VOLT_SWITCH, MOVE_AGILITY},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_AIR_SLASH, MOVE_VOLT_SWITCH, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_KILOWATTREL,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_HURRICANE, MOVE_VOLT_SWITCH, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_KILOWATTREL,
            },
            },
        },
};

const struct BossRosterPool gLtSurgeBossPool =
{
    .viableFamilies = sLtSurgeViableFamilies,
    .aces = sLtSurgeAces,
};

// - KKKK47 - Boss Roster - GYM LEADER: ERIKA

// - Normal Pool
static const enum Species sErikaViableFamilies[] =
{
    SPECIES_BELLSPROUT, // 1
    SPECIES_TANGELA, // 2
    SPECIES_BULBASAUR, // 3
    SPECIES_PARAS, // 4
    SPECIES_CHIKORITA, // 5
    SPECIES_HOPPIP, // 6
    SPECIES_SUNKERN, // 7
    SPECIES_LOTAD, // 8
    SPECIES_SEEDOT, // 9
    SPECIES_SHROOMISH, // 10
    SPECIES_ROSELIA, // 11
    SPECIES_TURTWIG, // 12
    SPECIES_SNIVY, // 13
    SPECIES_FOONGUS, // 14
    SPECIES_BOUNSWEET, // 15
    SPECIES_GROOKEY, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sErikaAces[] =
{
        {
            .family = SPECIES_BELLSPROUT,
            .bands = {
            {
                .moves = {MOVE_VINE_WHIP, MOVE_GROWTH, MOVE_ACID, MOVE_SLEEP_POWDER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RAZOR_LEAF, MOVE_ACID, MOVE_POISON_POWDER, MOVE_GROWTH},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_GROWTH, MOVE_SLEEP_POWDER},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_WEEPINBELL,
            },
            {
                .moves = {MOVE_GROWTH, MOVE_SOLAR_BEAM, MOVE_SLUDGE_BOMB, MOVE_WEATHER_BALL},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_VICTREEBEL,
            },
            },
        },
        {
            .family = SPECIES_TANGELA,
            .bands = {
            {
                .moves = {MOVE_ABSORB, MOVE_BIND, MOVE_GROWTH, MOVE_POISON_POWDER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_MEGA_DRAIN, MOVE_KNOCK_OFF, MOVE_STUN_SPORE, MOVE_ANCIENT_POWER},
                .heldItem = ITEM_BIG_ROOT,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GIGA_DRAIN, MOVE_KNOCK_OFF, MOVE_SLUDGE_BOMB, MOVE_LEECH_SEED},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_TANGROWTH,
            },
            {
                .moves = {MOVE_GIGA_DRAIN, MOVE_KNOCK_OFF, MOVE_EARTHQUAKE, MOVE_SLUDGE_BOMB},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_TANGROWTH,
            },
            },
        },
        {
            .family = SPECIES_FOONGUS,
            .bands = {
            {
                .moves = {MOVE_ABSORB, MOVE_ASTONISH, MOVE_GROWTH, MOVE_STUN_SPORE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_MEGA_DRAIN, MOVE_CLEAR_SMOG, MOVE_SYNTHESIS, MOVE_TOXIC},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_CLEAR_SMOG, MOVE_SPORE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SPORE, MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_FOUL_PLAY},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_AMOONGUSS,
            },
            },
        },
        {
            .family = SPECIES_GROOKEY,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_BRANCH_POKE, MOVE_TAUNT, MOVE_KNOCK_OFF},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RAZOR_LEAF, MOVE_KNOCK_OFF, MOVE_U_TURN, MOVE_DRAIN_PUNCH},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_THWACKEY,
            },
            {
                .moves = {MOVE_GRASSY_GLIDE, MOVE_KNOCK_OFF, MOVE_U_TURN, MOVE_DRAIN_PUNCH},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_RILLABOOM,
            },
            {
                .moves = {MOVE_GRASSY_GLIDE, MOVE_WOOD_HAMMER, MOVE_KNOCK_OFF, MOVE_U_TURN},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_RILLABOOM,
            },
            },
        },
};

const struct BossRosterPool gErikaBossPool =
{
    .viableFamilies = sErikaViableFamilies,
    .aces = sErikaAces,
};

// - KKKK48 - Boss Roster - GYM LEADER: KOGA

// - Normal Pool
static const enum Species sKogaViableFamilies[] =
{
    SPECIES_GRIMER, // 1
    SPECIES_BULBASAUR, // 2
    SPECIES_EKANS, // 3
    SPECIES_NIDORAN_F, // 4
    SPECIES_TENTACOOL, // 5
    SPECIES_ZUBAT, // 6
    SPECIES_GULPIN, // 7
    SPECIES_SEVIPER, // 8
    SPECIES_STUNKY, // 9
    SPECIES_SKORUPI, // 10
    SPECIES_CROAGUNK, // 11
    SPECIES_TRUBBISH, // 12
    SPECIES_SKRELP, // 13
    SPECIES_MAREANIE, // 14
    SPECIES_SALANDIT, // 15
    SPECIES_SHROODLE, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sKogaAces[] =
{
        {
            .family = SPECIES_KOFFING,
            .bands = {
            {
                .moves = {MOVE_POISON_GAS, MOVE_TACKLE, MOVE_SMOG, MOVE_SMOKESCREEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CLEAR_SMOG, MOVE_ASSURANCE, MOVE_TOXIC, MOVE_SMOKESCREEN},
                .heldItem = ITEM_PECHA_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SLUDGE_BOMB, MOVE_WILL_O_WISP, MOVE_TOXIC_SPIKES, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_WEEZING,
            },
            {
                .moves = {MOVE_SLUDGE_BOMB, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT, MOVE_TOXIC_SPIKES},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_WEEZING,
            },
            },
        },
        {
            .family = SPECIES_GRIMER,
            .bands = {
            {
                .moves = {MOVE_POISON_GAS, MOVE_POUND, MOVE_HARDEN, MOVE_MUD_SLAP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POISON_FANG, MOVE_SHADOW_SNEAK, MOVE_MINIMIZE, MOVE_DISABLE},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POISON_JAB, MOVE_KNOCK_OFF, MOVE_ACID_ARMOR, MOVE_CURSE},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POISON_JAB, MOVE_KNOCK_OFF, MOVE_DRAIN_PUNCH, MOVE_CURSE},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MUK,
            },
            },
        },
        {
            .family = SPECIES_MAREANIE,
            .bands = {
            {
                .moves = {MOVE_POISON_STING, MOVE_PECK, MOVE_BITE, MOVE_TOXIC_SPIKES},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_VENOSHOCK, MOVE_BITE, MOVE_WIDE_GUARD, MOVE_TOXIC},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_TOXIC, MOVE_LIQUIDATION, MOVE_RECOVER, MOVE_HAZE},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RECOVER, MOVE_HAZE, MOVE_TOXIC, MOVE_LIQUIDATION},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_TOXAPEX,
            },
            },
        },
        {
            .family = SPECIES_WOOPER,
            .bands = {
            {
                .moves = {MOVE_POISON_TAIL, MOVE_MUD_SHOT, MOVE_TAIL_WHIP, MOVE_TACKLE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POISON_JAB, MOVE_BULLDOZE, MOVE_YAWN, MOVE_RECOVER},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_QUAGSIRE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_POISON_JAB, MOVE_TOXIC, MOVE_RECOVER},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_QUAGSIRE,
            },
            {
                .moves = {MOVE_RECOVER, MOVE_EARTHQUAKE, MOVE_TOXIC, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_QUAGSIRE,
            },
            },
        },
};

const struct BossRosterPool gKogaBossPool =
{
    .viableFamilies = sKogaViableFamilies,
    .aces = sKogaAces,
};

// - KKKK49 - Boss Roster - GYM LEADER: SABRINA

// - Normal Pool
static const enum Species sSabrinaViableFamilies[] =
{
    SPECIES_ABRA, // 1
    SPECIES_ABRA, // 2
    SPECIES_MR_MIME, // 3
    SPECIES_VENONAT, // 4
    SPECIES_DROWZEE, // 5
    SPECIES_JYNX, // 6
    SPECIES_NATU, // 7
    SPECIES_GIRAFARIG, // 8
    SPECIES_SPOINK, // 9
    SPECIES_CHIMECHO, // 10
    SPECIES_MUNNA, // 11
    SPECIES_GOTHITA, // 12
    SPECIES_SOLOSIS, // 13
    SPECIES_ESPURR, // 14
    SPECIES_HATENNA, // 15
    SPECIES_FLITTLE, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sSabrinaAces[] =
{
        {
            .family = SPECIES_ABRA,
            .bands = {
            {
                .moves = {MOVE_CONFUSION, MOVE_TELEPORT, MOVE_THUNDER_WAVE, MOVE_ENCORE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYBEAM, MOVE_SHOCK_WAVE, MOVE_RECOVER, MOVE_REFLECT},
                .heldItem = ITEM_TWISTED_SPOON,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_KADABRA,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_ENERGY_BALL, MOVE_RECOVER},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_ALAKAZAM,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_FOCUS_BLAST, MOVE_NASTY_PLOT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_ALAKAZAM,
            },
            },
        },
        {
            .family = SPECIES_MR_MIME,
            .bands = {
            {
                .moves = {MOVE_CONFUSION, MOVE_COPYCAT, MOVE_ENCORE, MOVE_LIGHT_SCREEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYBEAM, MOVE_MAGICAL_LEAF, MOVE_REFLECT, MOVE_ENCORE},
                .heldItem = ITEM_TWISTED_SPOON,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_DAZZLING_GLEAM, MOVE_MYSTICAL_FIRE, MOVE_CALM_MIND},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_DAZZLING_GLEAM, MOVE_FOCUS_BLAST, MOVE_NASTY_PLOT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_HATENNA,
            .bands = {
            {
                .moves = {MOVE_CONFUSION, MOVE_DISARMING_VOICE, MOVE_LIFE_DEW, MOVE_PLAY_NICE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYBEAM, MOVE_DRAINING_KISS, MOVE_AROMATHERAPY, MOVE_CALM_MIND},
                .heldItem = ITEM_TWISTED_SPOON,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYSHOCK, MOVE_DRAINING_KISS, MOVE_MYSTICAL_FIRE, MOVE_CALM_MIND},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_HATTREM,
            },
            {
                .moves = {MOVE_CALM_MIND, MOVE_DRAINING_KISS, MOVE_PSYSHOCK, MOVE_MYSTICAL_FIRE},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_HATTERENE,
            },
            },
        },
        {
            .family = SPECIES_FLITTLE,
            .bands = {
            {
                .moves = {MOVE_CONFUSION, MOVE_PECK, MOVE_BABY_DOLL_EYES, MOVE_QUICK_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYBEAM, MOVE_PLUCK, MOVE_AGILITY, MOVE_PROTECT},
                .heldItem = ITEM_TWISTED_SPOON,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_DAZZLING_GLEAM, MOVE_CALM_MIND, MOVE_PROTECT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_ESPATHRA,
            },
            {
                .moves = {MOVE_LUMINA_CRASH, MOVE_DAZZLING_GLEAM, MOVE_CALM_MIND, MOVE_PROTECT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_ESPATHRA,
            },
            },
        },
};

const struct BossRosterPool gSabrinaBossPool =
{
    .viableFamilies = sSabrinaViableFamilies,
    .aces = sSabrinaAces,
};

// - KKKK50 - Boss Roster - GYM LEADER: BLAINE

// - Normal Pool
static const enum Species sBlaineViableFamilies[] =
{
    SPECIES_GROWLITHE, // 1
    SPECIES_GROWLITHE, // 2
    SPECIES_PONYTA, // 3
    SPECIES_PONYTA, // 4
    SPECIES_CHARMANDER, // 5
    SPECIES_VULPIX, // 6
    SPECIES_MAGMAR, // 7
    SPECIES_HOUNDOUR, // 8
    SPECIES_NUMEL, // 9
    SPECIES_CHIMCHAR, // 10
    SPECIES_DARUMAKA, // 11
    SPECIES_LITWICK, // 12
    SPECIES_LARVESTA, // 13
    SPECIES_FLETCHLING, // 14
    SPECIES_LITTEN, // 15
    SPECIES_SCORBUNNY, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sBlaineAces[] =
{
        {
            .family = SPECIES_GROWLITHE,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_BITE, MOVE_LEER, MOVE_FLAME_WHEEL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_WHEEL, MOVE_BITE, MOVE_REVERSAL, MOVE_AGILITY},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_CRUNCH, MOVE_MORNING_SUN},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_CLOSE_COMBAT, MOVE_WILD_CHARGE},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ARCANINE,
            },
            },
        },
        {
            .family = SPECIES_PONYTA,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_TACKLE, MOVE_TAIL_WHIP, MOVE_FLAME_CHARGE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_CHARGE, MOVE_STOMP, MOVE_DOUBLE_KICK, MOVE_WILL_O_WISP},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_HIGH_HORSEPOWER, MOVE_SMART_STRIKE, MOVE_MORNING_SUN},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_HIGH_HORSEPOWER, MOVE_WILD_CHARGE, MOVE_MORNING_SUN},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_RAPIDASH,
            },
            },
        },
        {
            .family = SPECIES_LARVESTA,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_STRUGGLE_BUG, MOVE_STRING_SHOT, MOVE_TAKE_DOWN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_CHARGE, MOVE_STRUGGLE_BUG, MOVE_WILL_O_WISP, MOVE_MORNING_SUN},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_BUG_BUZZ, MOVE_GIGA_DRAIN, MOVE_MORNING_SUN},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_QUIVER_DANCE, MOVE_FIERY_DANCE, MOVE_BUG_BUZZ, MOVE_GIGA_DRAIN},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_VOLCARONA,
            },
            },
        },
        {
            .family = SPECIES_SCORBUNNY,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_QUICK_ATTACK, MOVE_DOUBLE_KICK, MOVE_TACKLE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_CHARGE, MOVE_DOUBLE_KICK, MOVE_U_TURN, MOVE_QUICK_ATTACK},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_RABOOT,
            },
            {
                .moves = {MOVE_PYRO_BALL, MOVE_LOW_KICK, MOVE_U_TURN, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CINDERACE,
            },
            {
                .moves = {MOVE_PYRO_BALL, MOVE_U_TURN, MOVE_HIGH_JUMP_KICK, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CINDERACE,
            },
            },
        },
};

const struct BossRosterPool gBlaineBossPool =
{
    .viableFamilies = sBlaineViableFamilies,
    .aces = sBlaineAces,
};

// - KKKK51 - Boss Roster - GIOVANNI

// - Normal Pool
static const enum Species sGiovanniViableFamilies[] =
{
    SPECIES_RHYHORN, // 1
    SPECIES_RHYHORN, // 2
    SPECIES_DIGLETT, // 3
    SPECIES_NIDORAN_F, // 4
    SPECIES_NIDORAN_M, // 5
    SPECIES_SANDSHREW, // 6
    SPECIES_SWINUB, // 7
    SPECIES_PHANPY, // 8
    SPECIES_GLIGAR, // 9
    SPECIES_TRAPINCH, // 10
    SPECIES_HIPPOPOTAS, // 11
    SPECIES_DRILBUR, // 12
    SPECIES_SANDILE, // 13
    SPECIES_GOLETT, // 14
    SPECIES_MUDBRAY, // 15
    SPECIES_SILICOBRA, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sGiovanniAces[] =
{
        {
            .family = SPECIES_RHYHORN,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_TAIL_WHIP, MOVE_HORN_ATTACK, MOVE_SMACK_DOWN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BULLDOZE, MOVE_ROCK_BLAST, MOVE_HORN_ATTACK, MOVE_SCARY_FACE},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_RHYDON,
            },
            {
                .moves = {MOVE_DRILL_RUN, MOVE_ROCK_SLIDE, MOVE_HAMMER_ARM, MOVE_MEGAHORN},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_RHYPERIOR,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_MEGAHORN, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_WEAKNESS_POLICY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_RHYPERIOR,
            },
            },
        },
        {
            .family = SPECIES_NIDORAN_M,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_POISON_STING, MOVE_LEER, MOVE_DOUBLE_KICK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POISON_JAB, MOVE_BULLDOZE, MOVE_DOUBLE_KICK, MOVE_ICE_FANG},
                .heldItem = ITEM_POISON_BARB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTH_POWER, MOVE_SLUDGE_BOMB, MOVE_ICE_BEAM, MOVE_THUNDERBOLT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NIDORINO,
            },
            {
                .moves = {MOVE_EARTH_POWER, MOVE_SLUDGE_WAVE, MOVE_ICE_BEAM, MOVE_THUNDERBOLT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NIDOKING,
            },
            },
        },
        {
            .family = SPECIES_DRILBUR,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_MUD_SLAP, MOVE_RAPID_SPIN, MOVE_HONE_CLAWS},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BULLDOZE, MOVE_METAL_CLAW, MOVE_RAPID_SPIN, MOVE_ROCK_TOMB},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_IRON_HEAD, MOVE_ROCK_SLIDE, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_EXCADRILL,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_IRON_HEAD, MOVE_SWORDS_DANCE, MOVE_RAPID_SPIN},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_EXCADRILL,
            },
            },
        },
        {
            .family = SPECIES_SANDILE,
            .bands = {
            {
                .moves = {MOVE_BITE, MOVE_MUD_SLAP, MOVE_LEER, MOVE_SAND_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BULLDOZE, MOVE_CRUNCH, MOVE_SAND_TOMB, MOVE_TAUNT},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_KNOCK_OFF, MOVE_ROCK_SLIDE, MOVE_BULK_UP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KROKOROK,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_KNOCK_OFF, MOVE_CLOSE_COMBAT, MOVE_GUNK_SHOT},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KROOKODILE,
            },
            },
        },
};

const struct BossRosterPool gGiovanniBossPool =
{
    .viableFamilies = sGiovanniViableFamilies,
    .aces = sGiovanniAces,
};

// - KKKK52 - Boss Roster - ELITE FOUR: LORELEI

// - Normal Pool
static const enum Species sLoreleiViableFamilies[] =
{
    SPECIES_SEEL, // 1
    SPECIES_SHELLDER, // 2
    SPECIES_JYNX, // 3
    SPECIES_LAPRAS, // 4
    SPECIES_SWINUB, // 5
    SPECIES_DELIBIRD, // 6
    SPECIES_SPHEAL, // 7
    SPECIES_SNOVER, // 8
    SPECIES_VANILLITE, // 9
    SPECIES_CUBCHOO, // 10
    SPECIES_CRYOGONAL, // 11
    SPECIES_AMAURA, // 12
    SPECIES_VULPIX_ALOLA, // 13
    SPECIES_SNOM, // 14
    SPECIES_EISCUE, // 15
    SPECIES_CETODDLE, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sLoreleiAces[] =
{
        {
            .family = SPECIES_LAPRAS,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_SING, MOVE_GROWL, MOVE_MIST},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_ICE_SHARD, MOVE_CONFUSE_RAY, MOVE_BODY_SLAM},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_ICE_BEAM, MOVE_BODY_SLAM, MOVE_THUNDERBOLT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FREEZE_DRY, MOVE_HYDRO_PUMP, MOVE_THUNDERBOLT, MOVE_SUBSTITUTE},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_SHELLDER,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_TACKLE, MOVE_WITHDRAW, MOVE_ICICLE_SPEAR},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICICLE_SPEAR, MOVE_RAZOR_SHELL, MOVE_ICE_SHARD, MOVE_SUPERSONIC},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_LIQUIDATION, MOVE_ICE_SHARD},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_LIQUIDATION},
                .heldItem = ITEM_WHITE_HERB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_CLOYSTER,
            },
            },
        },
        {
            .family = SPECIES_VULPIX,
            .bands = {
            {
                .moves = {MOVE_POWDER_SNOW, MOVE_TAIL_WHIP, MOVE_ICY_WIND, MOVE_DISARMING_VOICE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AURORA_BEAM, MOVE_DAZZLING_GLEAM, MOVE_ICY_WIND, MOVE_ENCORE},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FREEZE_DRY, MOVE_DAZZLING_GLEAM, MOVE_AURORA_VEIL, MOVE_ENCORE},
                .heldItem = ITEM_ICY_ROCK,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AURORA_VEIL, MOVE_BLIZZARD, MOVE_MOONBLAST, MOVE_FREEZE_DRY},
                .heldItem = ITEM_LIGHT_CLAY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NINETALES,
            },
            },
        },
        {
            .family = SPECIES_CETODDLE,
            .bands = {
            {
                .moves = {MOVE_POWDER_SNOW, MOVE_TACKLE, MOVE_ICE_SHARD, MOVE_ECHOED_VOICE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_SHARD, MOVE_TAKE_DOWN, MOVE_BULLDOZE, MOVE_REST},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICICLE_CRASH, MOVE_ICE_SHARD, MOVE_EARTHQUAKE, MOVE_HEAVY_SLAM},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BELLY_DRUM, MOVE_ICE_SHARD, MOVE_ICICLE_CRASH, MOVE_EARTHQUAKE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_CETITAN,
            },
            },
        },
};

const struct BossRosterPool gLoreleiBossPool =
{
    .viableFamilies = sLoreleiViableFamilies,
    .aces = sLoreleiAces,
};

// - KKKK53 - Boss Roster - ELITE FOUR: BRUNO

// - Normal Pool
static const enum Species sBrunoKantoViableFamilies[] =
{
    SPECIES_MACHOP, // 1
    SPECIES_ONIX, // 2
    SPECIES_ONIX, // 3
    SPECIES_MANKEY, // 4
    SPECIES_HERACROSS, // 5
    SPECIES_MAKUHITA, // 6
    SPECIES_MEDITITE, // 7
    SPECIES_CROAGUNK, // 8
    SPECIES_LUCARIO, // 9
    SPECIES_TIMBURR, // 10
    SPECIES_SCRAGGY, // 11
    SPECIES_MIENFOO, // 12
    SPECIES_PANCHAM, // 13
    SPECIES_HAWLUCHA, // 14
    SPECIES_PASSIMIAN, // 15
    SPECIES_FLAMIGO, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sBrunoKantoAces[] =
{
        {
            .family = SPECIES_MACHOP,
            .bands = {
            {
                .moves = {MOVE_LOW_KICK, MOVE_KARATE_CHOP, MOVE_FOCUS_ENERGY, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LOW_SWEEP, MOVE_KNOCK_OFF, MOVE_ROCK_TOMB, MOVE_BULLET_PUNCH},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_MACHOKE,
            },
            {
                .moves = {MOVE_DYNAMIC_PUNCH, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_ROCK_SLIDE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_MACHAMP,
            },
            {
                .moves = {MOVE_DYNAMIC_PUNCH, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_STONE_EDGE},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_MACHAMP,
            },
            },
        },
        {
            .family = SPECIES_MANKEY,
            .bands = {
            {
                .moves = {MOVE_LOW_KICK, MOVE_FURY_SWIPES, MOVE_LEER, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LOW_SWEEP, MOVE_ASSURANCE, MOVE_BULK_UP, MOVE_STOMPING_TANTRUM},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_PRIMEAPE,
            },
            {
                .moves = {MOVE_RAGE_FIST, MOVE_DRAIN_PUNCH, MOVE_BULK_UP, MOVE_ROCK_SLIDE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_ANNIHILAPE,
            },
            {
                .moves = {MOVE_RAGE_FIST, MOVE_DRAIN_PUNCH, MOVE_BULK_UP, MOVE_TAUNT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_ANNIHILAPE,
            },
            },
        },
        {
            .family = SPECIES_TIMBURR,
            .bands = {
            {
                .moves = {MOVE_LOW_KICK, MOVE_POUND, MOVE_LEER, MOVE_ROCK_THROW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WAKE_UP_SLAP, MOVE_MACH_PUNCH, MOVE_ROCK_TOMB, MOVE_KNOCK_OFF},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GURDURR,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_MACH_PUNCH, MOVE_KNOCK_OFF, MOVE_ROCK_SLIDE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CONKELDURR,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_MACH_PUNCH, MOVE_FACADE, MOVE_KNOCK_OFF},
                .heldItem = ITEM_FLAME_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CONKELDURR,
            },
            },
        },
        {
            .family = SPECIES_HAWLUCHA,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_WING_ATTACK, MOVE_KARATE_CHOP, MOVE_HONE_CLAWS},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRICK_BREAK, MOVE_AERIAL_ACE, MOVE_HONE_CLAWS, MOVE_ROOST},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_ACROBATICS, MOVE_SWORDS_DANCE, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_ACROBATICS, MOVE_CLOSE_COMBAT, MOVE_TAUNT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
};

const struct BossRosterPool gBrunoKantoBossPool =
{
    .viableFamilies = sBrunoKantoViableFamilies,
    .aces = sBrunoKantoAces,
};

// - KKKK54 - Boss Roster - ELITE FOUR: AGATHA

// - Normal Pool
static const enum Species sAgathaViableFamilies[] =
{
    SPECIES_GASTLY, // 1
    SPECIES_GASTLY, // 2
    SPECIES_GASTLY, // 3
    SPECIES_ZUBAT, // 4
    SPECIES_EKANS, // 5
    SPECIES_MISDREAVUS, // 6
    SPECIES_SHUPPET, // 7
    SPECIES_DUSKULL, // 8
    SPECIES_DRIFLOON, // 9
    SPECIES_YAMASK, // 10
    SPECIES_LITWICK, // 11
    SPECIES_PHANTUMP, // 12
    SPECIES_PUMPKABOO, // 13
    SPECIES_MIMIKYU, // 14
    SPECIES_DREEPY, // 15
    SPECIES_GREAVARD, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sAgathaAces[] =
{
        {
            .family = SPECIES_GASTLY,
            .bands = {
            {
                .moves = {MOVE_LICK, MOVE_HYPNOSIS, MOVE_CONFUSE_RAY, MOVE_CLEAR_SMOG},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEX, MOVE_VENOSHOCK, MOVE_HYPNOSIS, MOVE_CONFUSE_RAY},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HAUNTER,
            },
            {
                .moves = {MOVE_SHADOW_BALL, MOVE_SLUDGE_BOMB, MOVE_THUNDERBOLT, MOVE_NASTY_PLOT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GENGAR,
            },
            {
                .moves = {MOVE_SHADOW_BALL, MOVE_SLUDGE_WAVE, MOVE_FOCUS_BLAST, MOVE_NASTY_PLOT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GENGAR,
            },
            },
        },
        {
            .family = SPECIES_MISDREAVUS,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_CONFUSE_RAY, MOVE_PSYWAVE, MOVE_SPITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEX, MOVE_DRAINING_KISS, MOVE_WILL_O_WISP, MOVE_CONFUSE_RAY},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHADOW_BALL, MOVE_DAZZLING_GLEAM, MOVE_MYSTICAL_FIRE, MOVE_NASTY_PLOT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHADOW_BALL, MOVE_MYSTICAL_FIRE, MOVE_DAZZLING_GLEAM, MOVE_NASTY_PLOT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MISMAGIUS,
            },
            },
        },
        {
            .family = SPECIES_MIMIKYU,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_SHADOW_SNEAK, MOVE_BABY_DOLL_EYES, MOVE_SCRATCH},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHADOW_SNEAK, MOVE_SHADOW_CLAW, MOVE_HONE_CLAWS, MOVE_CHARM},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PLAY_ROUGH, MOVE_SHADOW_CLAW, MOVE_SHADOW_SNEAK, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_PLAY_ROUGH, MOVE_SHADOW_SNEAK, MOVE_SHADOW_CLAW},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_DREEPY,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_QUICK_ATTACK, MOVE_BITE, MOVE_INFESTATION},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_BREATH, MOVE_HEX, MOVE_QUICK_ATTACK, MOVE_U_TURN},
                .heldItem = ITEM_DRAGON_FANG,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHADOW_BALL, MOVE_DRAGON_PULSE, MOVE_FLAMETHROWER, MOVE_U_TURN},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_DRAKLOAK,
            },
            {
                .moves = {MOVE_SHADOW_BALL, MOVE_DRACO_METEOR, MOVE_FLAMETHROWER, MOVE_U_TURN},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_DRAGAPULT,
            },
            },
        },
};

const struct BossRosterPool gAgathaBossPool =
{
    .viableFamilies = sAgathaViableFamilies,
    .aces = sAgathaAces,
};

// - KKKK55 - Boss Roster - ELITE FOUR: LANCE

// - Normal Pool
static const enum Species sLanceKantoViableFamilies[] =
{
    SPECIES_DRATINI, // 1
    SPECIES_DRATINI, // 2
    SPECIES_DRATINI, // 3
    SPECIES_MAGIKARP, // 4
    SPECIES_AERODACTYL, // 5
    SPECIES_HORSEA, // 6
    SPECIES_TRAPINCH, // 7
    SPECIES_SWABLU, // 8
    SPECIES_BAGON, // 9
    SPECIES_GIBLE, // 10
    SPECIES_AXEW, // 11
    SPECIES_DEINO, // 12
    SPECIES_DRUDDIGON, // 13
    SPECIES_NOIBAT, // 14
    SPECIES_JANGMO_O, // 15
    SPECIES_FRIGIBAX, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sLanceKantoAces[] =
{
        {
            .family = SPECIES_DRATINI,
            .bands = {
            {
                .moves = {MOVE_WRAP, MOVE_LEER, MOVE_TWISTER, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_BREATH, MOVE_AQUA_TAIL, MOVE_AGILITY, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_DRAGON_FANG,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_CLAW, MOVE_EXTREME_SPEED, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_DRAGONAIR,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_EXTREME_SPEED, MOVE_EARTHQUAKE, MOVE_OUTRAGE},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_DRAGONITE,
            },
            },
        },
        {
            .family = SPECIES_AERODACTYL,
            .bands = {
            {
                .moves = {MOVE_BITE, MOVE_WING_ATTACK, MOVE_ROCK_THROW, MOVE_SUPERSONIC},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_TOMB, MOVE_AERIAL_ACE, MOVE_CRUNCH, MOVE_AGILITY},
                .heldItem = ITEM_HARD_STONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_DUAL_WINGBEAT, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_AXEW,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_LEER, MOVE_BITE, MOVE_ASSURANCE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DUAL_CHOP, MOVE_ASSURANCE, MOVE_SCARY_FACE, MOVE_DRAGON_DANCE},
                .heldItem = ITEM_DRAGON_FANG,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_CLAW, MOVE_EARTHQUAKE, MOVE_POISON_JAB, MOVE_DRAGON_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_FRAXURE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_OUTRAGE, MOVE_EARTHQUAKE, MOVE_IRON_HEAD},
                .heldItem = ITEM_LUM_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_HAXORUS,
            },
            },
        },
        {
            .family = SPECIES_FRIGIBAX,
            .bands = {
            {
                .moves = {MOVE_DRAGON_TAIL, MOVE_TACKLE, MOVE_LEER, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_FANG, MOVE_DRAGON_BREATH, MOVE_BITE, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICICLE_CRASH, MOVE_DRAGON_CLAW, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ARCTIBAX,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_ICICLE_SPEAR, MOVE_GLAIVE_RUSH, MOVE_EARTHQUAKE},
                .heldItem = ITEM_LOADED_DICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BAXCALIBUR,
            },
            },
        },
};

const struct BossRosterPool gLanceKantoBossPool =
{
    .viableFamilies = sLanceKantoViableFamilies,
    .aces = sLanceKantoAces,
};

// - KKKK56 - Boss Roster - RIVAL: BLUE (3 starters)
// - KKKK57 - Boss Roster - CHAMPION (KANTO) shares this roster

// - Normal Pool
static const enum Species sRivalKantoViableFamilies[] =
{
    SPECIES_PIDGEY, // 1
    SPECIES_ABRA, // 2
    SPECIES_RHYHORN, // 3
    SPECIES_MAGIKARP, // 4
    SPECIES_GROWLITHE, // 5
    SPECIES_SNORLAX, // 6
    SPECIES_HERACROSS, // 7
    SPECIES_LARVITAR, // 8
    SPECIES_BELDUM, // 9
    SPECIES_GIBLE, // 10
    SPECIES_DRILBUR, // 11
    SPECIES_LARVESTA, // 12
    SPECIES_HONEDGE, // 13
    SPECIES_ROOKIDEE, // 14
    SPECIES_DREEPY, // 15
    SPECIES_PAWNIARD, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sRivalKantoAces[] =
{
        {
            .family = SPECIES_BULBASAUR,
            .bands = {
            {
                .moves = {MOVE_VINE_WHIP, MOVE_TACKLE, MOVE_LEECH_SEED, MOVE_SLEEP_POWDER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RAZOR_LEAF, MOVE_POISON_POWDER, MOVE_LEECH_SEED, MOVE_SYNTHESIS},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_IVYSAUR,
            },
            {
                .moves = {MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_LEECH_SEED, MOVE_SLEEP_POWDER},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_VENUSAUR,
            },
            {
                .moves = {MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_EARTH_POWER, MOVE_SLEEP_POWDER},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_VENUSAUR,
            },
            },
        },
        {
            .family = SPECIES_CHARMANDER,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_SCRATCH, MOVE_SMOKESCREEN, MOVE_METAL_CLAW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_BURST, MOVE_DRAGON_BREATH, MOVE_WING_ATTACK, MOVE_SMOKESCREEN},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_AIR_SLASH, MOVE_DRAGON_PULSE, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CHARMELEON,
            },
            {
                .moves = {MOVE_FIRE_BLAST, MOVE_AIR_SLASH, MOVE_FOCUS_BLAST, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CHARIZARD,
            },
            },
        },
        {
            .family = SPECIES_SQUIRTLE,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_TACKLE, MOVE_RAPID_SPIN, MOVE_WITHDRAW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_BITE, MOVE_RAPID_SPIN, MOVE_PROTECT},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_ICE_BEAM, MOVE_FLASH_CANNON, MOVE_RAPID_SPIN},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_WARTORTLE,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_SURF, MOVE_ICE_BEAM, MOVE_AURA_SPHERE},
                .heldItem = ITEM_WHITE_HERB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BLASTOISE,
            },
            },
        },
};

const struct BossRosterPool gRivalKantoBossPool =
{
    .viableFamilies = sRivalKantoViableFamilies,
    .aces = sRivalKantoAces,
};

// - KKKK58 - Boss Roster - GYM LEADER: FALKNER

// - Normal Pool
static const enum Species sFalknerViableFamilies[] =
{
    SPECIES_PIDGEY, // 1
    SPECIES_PIDGEY, // 2
    SPECIES_SPEAROW, // 3
    SPECIES_ZUBAT, // 4
    SPECIES_DODUO, // 5
    SPECIES_HOOTHOOT, // 6
    SPECIES_NATU, // 7
    SPECIES_GLIGAR, // 8
    SPECIES_TAILLOW, // 9
    SPECIES_WINGULL, // 10
    SPECIES_STARLY, // 11
    SPECIES_PIDOVE, // 12
    SPECIES_FLETCHLING, // 13
    SPECIES_NOIBAT, // 14
    SPECIES_PIKIPEK, // 15
    SPECIES_ROOKIDEE, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sFalknerAces[] =
{
        {
            .family = SPECIES_PIDGEY,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_SAND_ATTACK, MOVE_GUST, MOVE_ROOST},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GUST, MOVE_QUICK_ATTACK, MOVE_FEATHER_DANCE, MOVE_ROOST},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AIR_SLASH, MOVE_HEAT_WAVE, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_PIDGEOTTO,
            },
            {
                .moves = {MOVE_HURRICANE, MOVE_HEAT_WAVE, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_PIDGEOT,
            },
            },
        },
        {
            .family = SPECIES_STARLY,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_GROWL, MOVE_QUICK_ATTACK, MOVE_WING_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_QUICK_ATTACK, MOVE_ENDEAVOR, MOVE_AERIAL_ACE},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_STARAVIA,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_TAKE_DOWN, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_STARAPTOR,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_CLOSE_COMBAT, MOVE_U_TURN, MOVE_QUICK_ATTACK},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_STARAPTOR,
            },
            },
        },
        {
            .family = SPECIES_FLETCHLING,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_GROWL, MOVE_QUICK_ATTACK, MOVE_EMBER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AERIAL_ACE, MOVE_FLAME_CHARGE, MOVE_QUICK_ATTACK, MOVE_ROOST},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_FLETCHINDER,
            },
            {
                .moves = {MOVE_ACROBATICS, MOVE_FLARE_BLITZ, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_TALONFLAME,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_FLARE_BLITZ, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_TALONFLAME,
            },
            },
        },
        {
            .family = SPECIES_ROOKIDEE,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_LEER, MOVE_POWER_TRIP, MOVE_HONE_CLAWS},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PLUCK, MOVE_HONE_CLAWS, MOVE_TAUNT, MOVE_ROOST},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRILL_PECK, MOVE_IRON_HEAD, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CORVISQUIRE,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_BODY_PRESS, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CORVIKNIGHT,
            },
            },
        },
};

const struct BossRosterPool gFalknerBossPool =
{
    .viableFamilies = sFalknerViableFamilies,
    .aces = sFalknerAces,
};

// - KKKK59 - Boss Roster - GYM LEADER: BUGSY

// - Normal Pool
static const enum Species sBugsyViableFamilies[] =
{
    SPECIES_CATERPIE, // 1
    SPECIES_WEEDLE, // 2
    SPECIES_PINSIR, // 3
    SPECIES_SPINARAK, // 4
    SPECIES_YANMA, // 5
    SPECIES_HERACROSS, // 6
    SPECIES_SURSKIT, // 7
    SPECIES_KRICKETOT, // 8
    SPECIES_COMBEE, // 9
    SPECIES_VENIPEDE, // 10
    SPECIES_DWEBBLE, // 11
    SPECIES_JOLTIK, // 12
    SPECIES_WIMPOD, // 13
    SPECIES_DEWPIDER, // 14
    SPECIES_BLIPBUG, // 15
    SPECIES_NYMBLE, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sBugsyAces[] =
{
        {
            .family = SPECIES_SCYTHER,
            .bands = {
            {
                .moves = {MOVE_QUICK_ATTACK, MOVE_LEER, MOVE_FURY_CUTTER, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_QUICK_ATTACK, MOVE_U_TURN, MOVE_WING_ATTACK, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BULLET_PUNCH, MOVE_U_TURN, MOVE_AERIAL_ACE, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_METAL_COAT,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_SCIZOR,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_BULLET_PUNCH, MOVE_U_TURN, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_SCIZOR,
            },
            },
        },
        {
            .family = SPECIES_HERACROSS,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_LEER, MOVE_FURY_ATTACK, MOVE_AERIAL_ACE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRICK_BREAK, MOVE_PIN_MISSILE, MOVE_AERIAL_ACE, MOVE_BULK_UP},
                .heldItem = ITEM_SILVER_POWDER,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_MEGAHORN, MOVE_KNOCK_OFF, MOVE_FACADE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_MEGAHORN, MOVE_FACADE, MOVE_KNOCK_OFF},
                .heldItem = ITEM_FLAME_ORB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_VENIPEDE,
            .bands = {
            {
                .moves = {MOVE_POISON_STING, MOVE_ROLLOUT, MOVE_STRUGGLE_BUG, MOVE_PROTECT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POISON_TAIL, MOVE_BUG_BITE, MOVE_PROTECT, MOVE_BULLDOZE},
                .heldItem = ITEM_SILVER_POWDER,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_WHIRLIPEDE,
            },
            {
                .moves = {MOVE_MEGAHORN, MOVE_POISON_JAB, MOVE_EARTHQUAKE, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SCOLIPEDE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_MEGAHORN, MOVE_EARTHQUAKE, MOVE_POISON_JAB},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SCOLIPEDE,
            },
            },
        },
        {
            .family = SPECIES_NYMBLE,
            .bands = {
            {
                .moves = {MOVE_STRUGGLE_BUG, MOVE_TACKLE, MOVE_LEER, MOVE_ASSURANCE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BUG_BITE, MOVE_ASSURANCE, MOVE_SUCKER_PUNCH, MOVE_U_TURN},
                .heldItem = ITEM_SILVER_POWDER,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_LOKIX,
            },
            {
                .moves = {MOVE_FIRST_IMPRESSION, MOVE_KNOCK_OFF, MOVE_U_TURN, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_LOKIX,
            },
            {
                .moves = {MOVE_FIRST_IMPRESSION, MOVE_U_TURN, MOVE_KNOCK_OFF, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_LOKIX,
            },
            },
        },
};

const struct BossRosterPool gBugsyBossPool =
{
    .viableFamilies = sBugsyViableFamilies,
    .aces = sBugsyAces,
};

// - KKKK60 - Boss Roster - GYM LEADER: WHITNEY

// - Normal Pool
static const enum Species sWhitneyViableFamilies[] =
{
    SPECIES_MILTANK, // 1
    SPECIES_CLEFAIRY, // 2
    SPECIES_JIGGLYPUFF, // 3
    SPECIES_CHANSEY, // 4
    SPECIES_SNORLAX, // 5
    SPECIES_KANGASKHAN, // 6
    SPECIES_AIPOM, // 7
    SPECIES_TEDDIURSA, // 8
    SPECIES_SKITTY, // 9
    SPECIES_BUNEARY, // 10
    SPECIES_LILLIPUP, // 11
    SPECIES_MINCCINO, // 12
    SPECIES_AUDINO, // 13
    SPECIES_STUFFUL, // 14
    SPECIES_WOOLOO, // 15
    SPECIES_TANDEMAUS, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sWhitneyAces[] =
{
        {
            .family = SPECIES_MILTANK,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_GROWL, MOVE_ROLLOUT, MOVE_DEFENSE_CURL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STOMP, MOVE_ROLLOUT, MOVE_ATTRACT, MOVE_MILK_DRINK},
                .heldItem = ITEM_LUM_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BODY_SLAM, MOVE_EARTHQUAKE, MOVE_STEALTH_ROCK, MOVE_MILK_DRINK},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BODY_SLAM, MOVE_MILK_DRINK, MOVE_STEALTH_ROCK, MOVE_EARTHQUAKE},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_CLEFAIRY,
            .bands = {
            {
                .moves = {MOVE_POUND, MOVE_DISARMING_VOICE, MOVE_ENCORE, MOVE_SING},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAINING_KISS, MOVE_METRONOME, MOVE_ENCORE, MOVE_MINIMIZE},
                .heldItem = ITEM_FAIRY_FEATHER,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_MOONBLAST, MOVE_FLAMETHROWER, MOVE_CALM_MIND, MOVE_MOONLIGHT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CALM_MIND, MOVE_MOONBLAST, MOVE_FLAMETHROWER, MOVE_MOONLIGHT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_CLEFABLE,
            },
            },
        },
        {
            .family = SPECIES_STUFFUL,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_LEER, MOVE_BABY_DOLL_EYES, MOVE_PAYBACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_TAKE_DOWN, MOVE_PAYBACK, MOVE_FORCE_PALM, MOVE_WORK_UP},
                .heldItem = ITEM_SILK_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_DOUBLE_EDGE, MOVE_DARKEST_LARIAT, MOVE_BULK_UP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BEWEAR,
            },
            {
                .moves = {MOVE_DOUBLE_EDGE, MOVE_DRAIN_PUNCH, MOVE_DARKEST_LARIAT, MOVE_BULK_UP},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BEWEAR,
            },
            },
        },
        {
            .family = SPECIES_TANDEMAUS,
            .bands = {
            {
                .moves = {MOVE_POUND, MOVE_BABY_DOLL_EYES, MOVE_ECHOED_VOICE, MOVE_DOUBLE_HIT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BULLET_SEED, MOVE_DOUBLE_HIT, MOVE_BITE, MOVE_ENCORE},
                .heldItem = ITEM_SILK_SCARF,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POPULATION_BOMB, MOVE_BITE, MOVE_BULLET_SEED, MOVE_ENCORE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MAUSHOLD,
            },
            {
                .moves = {MOVE_POPULATION_BOMB, MOVE_BITE, MOVE_TIDY_UP, MOVE_ENCORE},
                .heldItem = ITEM_WIDE_LENS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MAUSHOLD,
            },
            },
        },
};

const struct BossRosterPool gWhitneyBossPool =
{
    .viableFamilies = sWhitneyViableFamilies,
    .aces = sWhitneyAces,
};

// - KKKK61 - Boss Roster - GYM LEADER: MORTY

// - Normal Pool
static const enum Species sMortyViableFamilies[] =
{
    SPECIES_GASTLY, // 1
    SPECIES_GASTLY, // 2
    SPECIES_GASTLY, // 3
    SPECIES_GASTLY, // 4
    SPECIES_MISDREAVUS, // 5
    SPECIES_SABLEYE, // 6
    SPECIES_SHUPPET, // 7
    SPECIES_DUSKULL, // 8
    SPECIES_DRIFLOON, // 9
    SPECIES_SPIRITOMB, // 10
    SPECIES_LITWICK, // 11
    SPECIES_FRILLISH, // 12
    SPECIES_SANDYGAST, // 13
    SPECIES_SINISTEA, // 14
    SPECIES_BRAMBLIN, // 15
    SPECIES_FUECOCO, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sMortyAces[] =
{
        {
            .family = SPECIES_GASTLY,
            .bands = {
            {
                .moves = {MOVE_LICK, MOVE_SPITE, MOVE_HYPNOSIS, MOVE_CURSE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEX, MOVE_VENOSHOCK, MOVE_MEAN_LOOK, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HAUNTER,
            },
            {
                .moves = {MOVE_SHADOW_BALL, MOVE_SLUDGE_BOMB, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GENGAR,
            },
            {
                .moves = {MOVE_HEX, MOVE_SLUDGE_BOMB, MOVE_WILL_O_WISP, MOVE_SUBSTITUTE},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GENGAR,
            },
            },
        },
        {
            .family = SPECIES_DUSKULL,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_DISABLE, MOVE_SHADOW_SNEAK, MOVE_CONFUSE_RAY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHADOW_PUNCH, MOVE_SHADOW_SNEAK, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_DUSCLOPS,
            },
            {
                .moves = {MOVE_SHADOW_PUNCH, MOVE_EARTHQUAKE, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_DUSKNOIR,
            },
            {
                .moves = {MOVE_POLTERGEIST, MOVE_SHADOW_SNEAK, MOVE_EARTHQUAKE, MOVE_WILL_O_WISP},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_DUSKNOIR,
            },
            },
        },
        {
            .family = SPECIES_LITWICK,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_EMBER, MOVE_SMOG, MOVE_MINIMIZE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEX, MOVE_FLAME_BURST, MOVE_WILL_O_WISP, MOVE_CONFUSE_RAY},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHADOW_BALL, MOVE_FLAMETHROWER, MOVE_ENERGY_BALL, MOVE_WILL_O_WISP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_LAMPENT,
            },
            {
                .moves = {MOVE_SHADOW_BALL, MOVE_FLAMETHROWER, MOVE_ENERGY_BALL, MOVE_CALM_MIND},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CHANDELURE,
            },
            },
        },
        {
            .family = SPECIES_FUECOCO,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_TACKLE, MOVE_YAWN, MOVE_ROUND},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_CHARGE, MOVE_HEX, MOVE_YAWN, MOVE_SLACK_OFF},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_TORCH_SONG, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_SLACK_OFF},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROCALOR,
            },
            {
                .moves = {MOVE_TORCH_SONG, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_SLACK_OFF},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SKELEDIRGE,
            },
            },
        },
};

const struct BossRosterPool gMortyBossPool =
{
    .viableFamilies = sMortyViableFamilies,
    .aces = sMortyAces,
};

// - KKKK62 - Boss Roster - GYM LEADER: CHUCK

// - Normal Pool
static const enum Species sChuckViableFamilies[] =
{
    SPECIES_MANKEY, // 1
    SPECIES_MACHOP, // 2
    SPECIES_HERACROSS, // 3
    SPECIES_SHROOMISH, // 4
    SPECIES_MAKUHITA, // 5
    SPECIES_MEDITITE, // 6
    SPECIES_CROAGUNK, // 7
    SPECIES_LUCARIO, // 8
    SPECIES_THROH, // 9
    SPECIES_SAWK, // 10
    SPECIES_SCRAGGY, // 11
    SPECIES_PANCHAM, // 12
    SPECIES_CRABRAWLER, // 13
    SPECIES_STUFFUL, // 14
    SPECIES_FALINKS, // 15
    SPECIES_CLOBBOPUS, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sChuckAces[] =
{
        {
            .family = SPECIES_POLIWAG,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_POUND, MOVE_HYPNOSIS, MOVE_BUBBLE_BEAM},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_LOW_SWEEP, MOVE_HYPNOSIS, MOVE_BODY_SLAM},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATERFALL, MOVE_DRAIN_PUNCH, MOVE_BULK_UP, MOVE_HYPNOSIS},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_POLIWRATH,
            },
            {
                .moves = {MOVE_BULK_UP, MOVE_DRAIN_PUNCH, MOVE_LIQUIDATION, MOVE_ICE_PUNCH},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_POLIWRATH,
            },
            },
        },
        {
            .family = SPECIES_MANKEY,
            .bands = {
            {
                .moves = {MOVE_LOW_KICK, MOVE_SCRATCH, MOVE_LEER, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LOW_SWEEP, MOVE_ASSURANCE, MOVE_ROCK_TOMB, MOVE_BULK_UP},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_PRIMEAPE,
            },
            {
                .moves = {MOVE_RAGE_FIST, MOVE_DRAIN_PUNCH, MOVE_BULK_UP, MOVE_ROCK_SLIDE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ANNIHILAPE,
            },
            {
                .moves = {MOVE_RAGE_FIST, MOVE_DRAIN_PUNCH, MOVE_BULK_UP, MOVE_TAUNT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ANNIHILAPE,
            },
            },
        },
        {
            .family = SPECIES_MAKUHITA,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_ARM_THRUST, MOVE_SAND_ATTACK, MOVE_FAKE_OUT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FORCE_PALM, MOVE_FAKE_OUT, MOVE_KNOCK_OFF, MOVE_ROCK_TOMB},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HARIYAMA,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_HEAVY_SLAM},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HARIYAMA,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_HEAVY_SLAM},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HARIYAMA,
            },
            },
        },
        {
            .family = SPECIES_SCRAGGY,
            .bands = {
            {
                .moves = {MOVE_LOW_KICK, MOVE_FEINT_ATTACK, MOVE_LEER, MOVE_SAND_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LOW_SWEEP, MOVE_PAYBACK, MOVE_FAKE_OUT, MOVE_BULK_UP},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_KNOCK_OFF, MOVE_ICE_PUNCH, MOVE_BULK_UP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BULK_UP, MOVE_DRAIN_PUNCH, MOVE_KNOCK_OFF, MOVE_ICE_PUNCH},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SCRAFTY,
            },
            },
        },
};

const struct BossRosterPool gChuckBossPool =
{
    .viableFamilies = sChuckViableFamilies,
    .aces = sChuckAces,
};

// - KKKK63 - Boss Roster - GYM LEADER: JASMINE

// - Normal Pool
static const enum Species sJasmineViableFamilies[] =
{
    SPECIES_ONIX, // 1
    SPECIES_MAGNEMITE, // 2
    SPECIES_MAGNEMITE, // 3
    SPECIES_PINECO, // 4
    SPECIES_SKARMORY, // 5
    SPECIES_MAWILE, // 6
    SPECIES_ARON, // 7
    SPECIES_BELDUM, // 8
    SPECIES_SHIELDON, // 9
    SPECIES_BRONZOR, // 10
    SPECIES_FERROSEED, // 11
    SPECIES_KLINK, // 12
    SPECIES_HONEDGE, // 13
    SPECIES_KLEFKI, // 14
    SPECIES_DURALUDON, // 15
    SPECIES_TINKATINK, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sJasmineAces[] =
{
        {
            .family = SPECIES_ONIX,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_BIND, MOVE_HARDEN, MOVE_ROCK_THROW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_TOMB, MOVE_BULLDOZE, MOVE_SCREECH, MOVE_GYRO_BALL},
                .heldItem = ITEM_METAL_COAT,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_IRON_TAIL, MOVE_EARTHQUAKE, MOVE_SANDSTORM, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_STEELIX,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_EARTHQUAKE, MOVE_HEAVY_SLAM, MOVE_BODY_PRESS},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_STEELIX,
            },
            },
        },
        {
            .family = SPECIES_SKARMORY,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_LEER, MOVE_SAND_ATTACK, MOVE_METAL_CLAW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AERIAL_ACE, MOVE_STEEL_WING, MOVE_SPIKES, MOVE_ROOST},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_IRON_DEFENSE, MOVE_SPIKES, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BODY_PRESS, MOVE_IRON_DEFENSE, MOVE_SPIKES, MOVE_ROOST},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_FERROSEED,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HARDEN, MOVE_ROLLOUT, MOVE_METAL_CLAW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GYRO_BALL, MOVE_BULLET_SEED, MOVE_LEECH_SEED, MOVE_IRON_DEFENSE},
                .heldItem = ITEM_BIG_ROOT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POWER_WHIP, MOVE_GYRO_BALL, MOVE_LEECH_SEED, MOVE_SPIKES},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LEECH_SEED, MOVE_POWER_WHIP, MOVE_GYRO_BALL, MOVE_SPIKES},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_FERROTHORN,
            },
            },
        },
        {
            .family = SPECIES_TINKATINK,
            .bands = {
            {
                .moves = {MOVE_FAIRY_WIND, MOVE_ASTONISH, MOVE_METAL_CLAW, MOVE_BABY_DOLL_EYES},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_METAL_CLAW, MOVE_DRAINING_KISS, MOVE_KNOCK_OFF, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_METAL_COAT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GIGATON_HAMMER, MOVE_PLAY_ROUGH, MOVE_KNOCK_OFF, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_TINKATUFF,
            },
            {
                .moves = {MOVE_GIGATON_HAMMER, MOVE_KNOCK_OFF, MOVE_STEALTH_ROCK, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_TINKATON,
            },
            },
        },
};

const struct BossRosterPool gJasmineBossPool =
{
    .viableFamilies = sJasmineViableFamilies,
    .aces = sJasmineAces,
};

// - KKKK64 - Boss Roster - GYM LEADER: PRYCE

// - Normal Pool
static const enum Species sPryceViableFamilies[] =
{
    SPECIES_SWINUB, // 1
    SPECIES_SEEL, // 2
    SPECIES_SEEL, // 3
    SPECIES_SHELLDER, // 4
    SPECIES_JYNX, // 5
    SPECIES_LAPRAS, // 6
    SPECIES_DELIBIRD, // 7
    SPECIES_SNEASEL, // 8
    SPECIES_SPHEAL, // 9
    SPECIES_SNOVER, // 10
    SPECIES_VANILLITE, // 11
    SPECIES_CUBCHOO, // 12
    SPECIES_CRYOGONAL, // 13
    SPECIES_AMAURA, // 14
    SPECIES_DARUMAKA_GALAR, // 15
    SPECIES_FRIGIBAX, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sPryceAces[] =
{
        {
            .family = SPECIES_SWINUB,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_POWDER_SNOW, MOVE_MUD_SLAP, MOVE_ICE_SHARD},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_FANG, MOVE_BULLDOZE, MOVE_ICE_SHARD, MOVE_ANCIENT_POWER},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_PILOSWINE,
            },
            {
                .moves = {MOVE_ICICLE_CRASH, MOVE_EARTHQUAKE, MOVE_ICE_SHARD, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MAMOSWINE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_ICICLE_CRASH, MOVE_ICE_SHARD, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MAMOSWINE,
            },
            },
        },
        {
            .family = SPECIES_SNEASEL,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_LEER, MOVE_ICE_SHARD, MOVE_FEINT_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_SHARD, MOVE_BEAT_UP, MOVE_AERIAL_ACE, MOVE_HONE_CLAWS},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICICLE_CRASH, MOVE_KNOCK_OFF, MOVE_ICE_SHARD, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_WEAVILE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_KNOCK_OFF, MOVE_TRIPLE_AXEL, MOVE_ICE_SHARD},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_WEAVILE,
            },
            },
        },
        {
            .family = SPECIES_DARUMAKA,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_POWDER_SNOW, MOVE_BITE, MOVE_HEADBUTT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_FANG, MOVE_FIRE_FANG, MOVE_HEADBUTT, MOVE_U_TURN},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICICLE_CRASH, MOVE_FLARE_BLITZ, MOVE_U_TURN, MOVE_EARTHQUAKE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_DARMANITAN,
            },
            {
                .moves = {MOVE_ICICLE_CRASH, MOVE_FLARE_BLITZ, MOVE_U_TURN, MOVE_EARTHQUAKE},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_DARMANITAN,
            },
            },
        },
        {
            .family = SPECIES_FRIGIBAX,
            .bands = {
            {
                .moves = {MOVE_DRAGON_TAIL, MOVE_TACKLE, MOVE_LEER, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_FANG, MOVE_DRAGON_BREATH, MOVE_BITE, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICICLE_CRASH, MOVE_DRAGON_CLAW, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ARCTIBAX,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_ICICLE_SPEAR, MOVE_GLAIVE_RUSH, MOVE_EARTHQUAKE},
                .heldItem = ITEM_LOADED_DICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BAXCALIBUR,
            },
            },
        },
};

const struct BossRosterPool gPryceBossPool =
{
    .viableFamilies = sPryceViableFamilies,
    .aces = sPryceAces,
};

// - KKKK65 - Boss Roster - GYM LEADER: CLAIR

// - Normal Pool
static const enum Species sClairViableFamilies[] =
{
    SPECIES_HORSEA, // 1
    SPECIES_MAGIKARP, // 2
    SPECIES_DRATINI, // 3
    SPECIES_DRATINI, // 4
    SPECIES_TRAPINCH, // 5
    SPECIES_SWABLU, // 6
    SPECIES_BAGON, // 7
    SPECIES_GIBLE, // 8
    SPECIES_DRUDDIGON, // 9
    SPECIES_DEINO, // 10
    SPECIES_SKRELP, // 11
    SPECIES_TYRUNT, // 12
    SPECIES_NOIBAT, // 13
    SPECIES_TURTONATOR, // 14
    SPECIES_JANGMO_O, // 15
    SPECIES_DURALUDON, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sClairAces[] =
{
        {
            .family = SPECIES_HORSEA,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_SMOKESCREEN, MOVE_LEER, MOVE_TWISTER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_DRAGON_BREATH, MOVE_SMOKESCREEN, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_SEADRA,
            },
            {
                .moves = {MOVE_SURF, MOVE_DRAGON_PULSE, MOVE_ICE_BEAM, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KINGDRA,
            },
            {
                .moves = {MOVE_FOCUS_ENERGY, MOVE_DRACO_METEOR, MOVE_HYDRO_PUMP, MOVE_AGILITY},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KINGDRA,
            },
            },
        },
        {
            .family = SPECIES_MAGIKARP,
            .bands = {
            {
                .moves = {MOVE_SPLASH, MOVE_TACKLE, MOVE_FLAIL, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_AQUA_TAIL, MOVE_ICE_FANG, MOVE_TWISTER},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GYARADOS,
            },
            {
                .moves = {MOVE_WATERFALL, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GYARADOS,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_TAUNT},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GYARADOS,
            },
            },
        },
        {
            .family = SPECIES_JANGMO_O,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_LEER, MOVE_WORK_UP, MOVE_DRAGON_TAIL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_BREATH, MOVE_LOW_SWEEP, MOVE_WORK_UP, MOVE_PROTECT},
                .heldItem = ITEM_DRAGON_FANG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CLANGING_SCALES, MOVE_DRAIN_PUNCH, MOVE_FLAMETHROWER, MOVE_PROTECT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HAKAMO_O,
            },
            {
                .moves = {MOVE_CLANGOROUS_SOUL, MOVE_CLANGING_SCALES, MOVE_DRAIN_PUNCH, MOVE_FLAMETHROWER},
                .heldItem = ITEM_THROAT_SPRAY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_KOMMO_O,
            },
            },
        },
        {
            .family = SPECIES_DURALUDON,
            .bands = {
            {
                .moves = {MOVE_METAL_CLAW, MOVE_LEER, MOVE_ROCK_SMASH, MOVE_DRAGON_TAIL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BREAKING_SWIPE, MOVE_FLASH_CANNON, MOVE_ROCK_TOMB, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_METAL_COAT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_PULSE, MOVE_FLASH_CANNON, MOVE_BODY_PRESS, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRACO_METEOR, MOVE_FLASH_CANNON, MOVE_BODY_PRESS, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ARCHALUDON,
            },
            },
        },
};

const struct BossRosterPool gClairBossPool =
{
    .viableFamilies = sClairViableFamilies,
    .aces = sClairAces,
};

// - KKKK82 - Boss Roster - ELITE FOUR: WILL

// - Normal Pool
static const enum Species sWillViableFamilies[] =
{
    SPECIES_NATU, // 1
    SPECIES_NATU, // 2
    SPECIES_JYNX, // 3
    SPECIES_ABRA, // 4
    SPECIES_DROWZEE, // 5
    SPECIES_MR_MIME, // 6
    SPECIES_GIRAFARIG, // 7
    SPECIES_SPOINK, // 8
    SPECIES_LUNATONE, // 9
    SPECIES_SOLROCK, // 10
    SPECIES_BRONZOR, // 11
    SPECIES_SIGILYPH, // 12
    SPECIES_SOLOSIS, // 13
    SPECIES_ELGYEM, // 14
    SPECIES_ORANGURU, // 15
    SPECIES_RELLOR, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sWillAces[] =
{
        {
            .family = SPECIES_NATU,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_LEER, MOVE_CONFUSION, MOVE_NIGHT_SHADE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AIR_CUTTER, MOVE_STORED_POWER, MOVE_CONFUSE_RAY, MOVE_WISH},
                .heldItem = ITEM_TWISTED_SPOON,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_AIR_SLASH, MOVE_ROOST, MOVE_U_TURN},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_XATU,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_HEAT_WAVE, MOVE_ROOST, MOVE_U_TURN},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_XATU,
            },
            },
        },
        {
            .family = SPECIES_BRONZOR,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_CONFUSION, MOVE_HYPNOSIS, MOVE_GYRO_BALL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EXTRASENSORY, MOVE_GYRO_BALL, MOVE_CONFUSE_RAY, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_METAL_COAT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GYRO_BALL, MOVE_EARTHQUAKE, MOVE_STEALTH_ROCK, MOVE_TOXIC},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BRONZONG,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_GYRO_BALL, MOVE_EARTHQUAKE, MOVE_TOXIC},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BRONZONG,
            },
            },
        },
        {
            .family = SPECIES_SOLOSIS,
            .bands = {
            {
                .moves = {MOVE_CONFUSION, MOVE_PROTECT, MOVE_ENDEAVOR, MOVE_REFLECT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYBEAM, MOVE_CHARM, MOVE_RECOVER, MOVE_CALM_MIND},
                .heldItem = ITEM_TWISTED_SPOON,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYSHOCK, MOVE_ENERGY_BALL, MOVE_RECOVER, MOVE_CALM_MIND},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_DUOSION,
            },
            {
                .moves = {MOVE_CALM_MIND, MOVE_PSYSHOCK, MOVE_FOCUS_BLAST, MOVE_RECOVER},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_REUNICLUS,
            },
            },
        },
        {
            .family = SPECIES_JYNX,
            .bands = {
            {
                .moves = {MOVE_POUND, MOVE_POWDER_SNOW, MOVE_CONFUSION, MOVE_LOVELY_KISS},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYBEAM, MOVE_ICY_WIND, MOVE_DRAINING_KISS, MOVE_LOVELY_KISS},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_BEAM, MOVE_PSYSHOCK, MOVE_LOVELY_KISS, MOVE_NASTY_PLOT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LOVELY_KISS, MOVE_ICE_BEAM, MOVE_PSYSHOCK, MOVE_NASTY_PLOT},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
};

const struct BossRosterPool gWillBossPool =
{
    .viableFamilies = sWillViableFamilies,
    .aces = sWillAces,
};

// - KKKK83 - Boss Roster - ELITE FOUR: KOGA JOHTO

// - Normal Pool
static const enum Species sKogaJohtoViableFamilies[] =
{
    SPECIES_ZUBAT, // 1
    SPECIES_SPINARAK, // 2
    SPECIES_PINECO, // 3
    SPECIES_GRIMER, // 4
    SPECIES_VENONAT, // 5
    SPECIES_WEEDLE, // 6
    SPECIES_NIDORAN_M, // 7
    SPECIES_TENTACOOL, // 8
    SPECIES_SKORUPI, // 9
    SPECIES_CROAGUNK, // 10
    SPECIES_STUNKY, // 11
    SPECIES_VENIPEDE, // 12
    SPECIES_SKRELP, // 13
    SPECIES_SALANDIT, // 14
    SPECIES_TOXEL, // 15
    SPECIES_GLIMMET, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sKogaJohtoAces[] =
{
        {
            .family = SPECIES_ZUBAT,
            .bands = {
            {
                .moves = {MOVE_POISON_FANG, MOVE_WING_ATTACK, MOVE_ASTONISH, MOVE_SUPERSONIC},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_BITE, MOVE_CROSS_POISON, MOVE_CONFUSE_RAY},
                .heldItem = ITEM_POISON_BARB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_GOLBAT,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_CROSS_POISON, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROBAT,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_U_TURN, MOVE_TAUNT, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROBAT,
            },
            },
        },
        {
            .family = SPECIES_VENONAT,
            .bands = {
            {
                .moves = {MOVE_STRUGGLE_BUG, MOVE_CONFUSION, MOVE_POISON_POWDER, MOVE_SUPERSONIC},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SIGNAL_BEAM, MOVE_PSYBEAM, MOVE_POISON_FANG, MOVE_SLEEP_POWDER},
                .heldItem = ITEM_SILVER_POWDER,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BUG_BUZZ, MOVE_SLUDGE_BOMB, MOVE_SLEEP_POWDER, MOVE_QUIVER_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_VENOMOTH,
            },
            {
                .moves = {MOVE_QUIVER_DANCE, MOVE_BUG_BUZZ, MOVE_SLUDGE_BOMB, MOVE_SLEEP_POWDER},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_VENOMOTH,
            },
            },
        },
        {
            .family = SPECIES_SALANDIT,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_POISON_GAS, MOVE_SMOG, MOVE_SCRATCH},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_BURST, MOVE_VENOSHOCK, MOVE_TOXIC, MOVE_FAKE_OUT},
                .heldItem = ITEM_POISON_BARB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_SLUDGE_WAVE, MOVE_TOXIC, MOVE_NASTY_PLOT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_SALAZZLE,
            },
            {
                .moves = {MOVE_NASTY_PLOT, MOVE_SLUDGE_WAVE, MOVE_FLAMETHROWER, MOVE_TOXIC},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_SALAZZLE,
            },
            },
        },
        {
            .family = SPECIES_GLIMMET,
            .bands = {
            {
                .moves = {MOVE_ACID, MOVE_ROCK_THROW, MOVE_HARDEN, MOVE_MUD_SLAP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_VENOSHOCK, MOVE_ANCIENT_POWER, MOVE_MORTAL_SPIN, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_POISON_BARB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SLUDGE_WAVE, MOVE_POWER_GEM, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GLIMMORA,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_MORTAL_SPIN, MOVE_SLUDGE_WAVE, MOVE_EARTH_POWER},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GLIMMORA,
            },
            },
        },
};

const struct BossRosterPool gKogaJohtoBossPool =
{
    .viableFamilies = sKogaJohtoViableFamilies,
    .aces = sKogaJohtoAces,
};

// - KKKK84 - Boss Roster - ELITE FOUR: BRUNO JOHTO

// - Normal Pool
static const enum Species sBrunoJohtoViableFamilies[] =
{
    SPECIES_MACHOP, // 1
    SPECIES_HITMONTOP, // 2
    SPECIES_HITMONLEE, // 3
    SPECIES_HITMONCHAN, // 4
    SPECIES_ONIX, // 5
    SPECIES_HERACROSS, // 6
    SPECIES_MAKUHITA, // 7
    SPECIES_CROAGUNK, // 8
    SPECIES_THROH, // 9
    SPECIES_SCRAGGY, // 10
    SPECIES_TIMBURR, // 11
    SPECIES_CHESPIN, // 12
    SPECIES_PANCHAM, // 13
    SPECIES_STUFFUL, // 14
    SPECIES_CLOBBOPUS, // 15
    SPECIES_FALINKS, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sBrunoJohtoAces[] =
{
        {
            .family = SPECIES_MACHOP,
            .bands = {
            {
                .moves = {MOVE_LOW_KICK, MOVE_FOCUS_ENERGY, MOVE_LEER, MOVE_FORESIGHT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LOW_SWEEP, MOVE_KNOCK_OFF, MOVE_BULK_UP, MOVE_BULLET_PUNCH},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MACHOKE,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_KNOCK_OFF, MOVE_BULK_UP, MOVE_BULLET_PUNCH},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MACHAMP,
            },
            {
                .moves = {MOVE_BULK_UP, MOVE_DRAIN_PUNCH, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MACHAMP,
            },
            },
        },
        {
            .family = SPECIES_HITMONTOP,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_FAKE_OUT, MOVE_RAPID_SPIN, MOVE_ROLLING_KICK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_TRIPLE_KICK, MOVE_FAKE_OUT, MOVE_RAPID_SPIN, MOVE_PURSUIT},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_RAPID_SPIN, MOVE_FAKE_OUT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RAPID_SPIN, MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_FAKE_OUT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_THROH,
            .bands = {
            {
                .moves = {MOVE_BIND, MOVE_LEER, MOVE_VITAL_THROW, MOVE_SEISMIC_TOSS},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CIRCLE_THROW, MOVE_VITAL_THROW, MOVE_BULK_UP, MOVE_KNOCK_OFF},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CIRCLE_THROW, MOVE_BULK_UP, MOVE_REST, MOVE_SLEEP_TALK},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CIRCLE_THROW, MOVE_BULK_UP, MOVE_REST, MOVE_SLEEP_TALK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_CHESPIN,
            .bands = {
            {
                .moves = {MOVE_VINE_WHIP, MOVE_TACKLE, MOVE_ROLLOUT, MOVE_LEECH_SEED},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NEEDLE_ARM, MOVE_LOW_SWEEP, MOVE_LEECH_SEED, MOVE_SPIKY_SHIELD},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_LEECH_SEED, MOVE_SPIKY_SHIELD, MOVE_SPIKES},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_QUILLADIN,
            },
            {
                .moves = {MOVE_BODY_PRESS, MOVE_SPIKY_SHIELD, MOVE_LEECH_SEED, MOVE_SPIKES},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CHESNAUGHT,
            },
            },
        },
};

const struct BossRosterPool gBrunoJohtoBossPool =
{
    .viableFamilies = sBrunoJohtoViableFamilies,
    .aces = sBrunoJohtoAces,
};

// - KKKK85 - Boss Roster - ELITE FOUR: KAREN

// - Normal Pool
static const enum Species sKarenViableFamilies[] =
{
    SPECIES_HOUNDOUR, // 1
    SPECIES_MURKROW, // 2
    SPECIES_GASTLY, // 3
    SPECIES_SNEASEL, // 4
    SPECIES_POOCHYENA, // 5
    SPECIES_CARVANHA, // 6
    SPECIES_SABLEYE, // 7
    SPECIES_ABSOL, // 8
    SPECIES_SPIRITOMB, // 9
    SPECIES_STUNKY, // 10
    SPECIES_PURRLOIN, // 11
    SPECIES_SANDILE, // 12
    SPECIES_VULLABY, // 13
    SPECIES_PAWNIARD, // 14
    SPECIES_INKAY, // 15
    SPECIES_IMPIDIMP, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sKarenAces[] =
{
        {
            .family = SPECIES_HOUNDOUR,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_BITE, MOVE_LEER, MOVE_HOWL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_CHARGE, MOVE_BITE, MOVE_WILL_O_WISP, MOVE_ROAR},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_HOUNDOOM,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_DARK_PULSE, MOVE_NASTY_PLOT, MOVE_SLUDGE_BOMB},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_HOUNDOOM,
            },
            {
                .moves = {MOVE_NASTY_PLOT, MOVE_DARK_PULSE, MOVE_FIRE_BLAST, MOVE_SLUDGE_BOMB},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_HOUNDOOM,
            },
            },
        },
        {
            .family = SPECIES_EEVEE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_SAND_ATTACK, MOVE_TAIL_WHIP, MOVE_QUICK_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_CONFUSE_RAY, MOVE_MOONLIGHT, MOVE_SAND_ATTACK},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_UMBREON,
            },
            {
                .moves = {MOVE_FOUL_PLAY, MOVE_WISH, MOVE_PROTECT, MOVE_TOXIC},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_UMBREON,
            },
            {
                .moves = {MOVE_FOUL_PLAY, MOVE_WISH, MOVE_PROTECT, MOVE_TOXIC},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_UMBREON,
            },
            },
        },
        {
            .family = SPECIES_VULLABY,
            .bands = {
            {
                .moves = {MOVE_GUST, MOVE_LEER, MOVE_FURY_ATTACK, MOVE_PLUCK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PLUCK, MOVE_KNOCK_OFF, MOVE_TAILWIND, MOVE_ROOST},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FOUL_PLAY, MOVE_ROOST, MOVE_U_TURN, MOVE_TOXIC},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FOUL_PLAY, MOVE_ROOST, MOVE_U_TURN, MOVE_DEFOG},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_MANDIBUZZ,
            },
            },
        },
        {
            .family = SPECIES_PAWNIARD,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_LEER, MOVE_FURY_CUTTER, MOVE_METAL_CLAW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ASSURANCE, MOVE_METAL_CLAW, MOVE_LOW_SWEEP, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_BISHARP,
            },
            {
                .moves = {MOVE_IRON_HEAD, MOVE_KNOCK_OFF, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KINGAMBIT,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_KOWTOW_CLEAVE, MOVE_SUCKER_PUNCH, MOVE_IRON_HEAD},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KINGAMBIT,
            },
            },
        },
};

const struct BossRosterPool gKarenBossPool =
{
    .viableFamilies = sKarenViableFamilies,
    .aces = sKarenAces,
};

// - KKKK86 - Boss Roster - CHAMPION: LANCE JOHTO

// - Normal Pool
static const enum Species sLanceJohtoViableFamilies[] =
{
    SPECIES_DRATINI, // 1
    SPECIES_DRATINI, // 2
    SPECIES_DRATINI, // 3
    SPECIES_MAGIKARP, // 4
    SPECIES_AERODACTYL, // 5
    SPECIES_CHARMANDER, // 6
    SPECIES_GLIGAR, // 7
    SPECIES_SWABLU, // 8
    SPECIES_BAGON, // 9
    SPECIES_TRAPINCH, // 10
    SPECIES_GIBLE, // 11
    SPECIES_DEINO, // 12
    SPECIES_NOIBAT, // 13
    SPECIES_DURALUDON, // 14
    SPECIES_SWABLU, // 15
    SPECIES_ROARING_MOON, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sLanceJohtoAces[] =
{
        {
            .family = SPECIES_DRATINI,
            .bands = {
            {
                .moves = {MOVE_WRAP, MOVE_LEER, MOVE_TWISTER, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_TAIL, MOVE_AQUA_TAIL, MOVE_AGILITY, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_CLAW, MOVE_AQUA_TAIL, MOVE_EXTREME_SPEED, MOVE_DRAGON_DANCE},
                .heldItem = ITEM_LUM_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_DRAGONAIR,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_OUTRAGE, MOVE_EXTREME_SPEED, MOVE_FIRE_PUNCH},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_DRAGONITE,
            },
            },
        },
        {
            .family = SPECIES_CHARMANDER,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_GROWL, MOVE_EMBER, MOVE_SMOKESCREEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_BREATH, MOVE_FIRE_FANG, MOVE_WING_ATTACK, MOVE_SCARY_FACE},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_AIR_SLASH, MOVE_DRAGON_CLAW, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CHARMELEON,
            },
            {
                .moves = {MOVE_FIRE_BLAST, MOVE_HURRICANE, MOVE_FOCUS_BLAST, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CHARIZARD,
            },
            },
        },
        {
            .family = SPECIES_BAGON,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_LEER, MOVE_BITE, MOVE_DRAGON_BREATH},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEADBUTT, MOVE_DRAGON_BREATH, MOVE_CRUNCH, MOVE_SCARY_FACE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_CLAW, MOVE_FLY, MOVE_CRUNCH, MOVE_DRAGON_DANCE},
                .heldItem = ITEM_DRAGON_FANG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_SHELGON,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_OUTRAGE, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE},
                .heldItem = ITEM_LUM_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_SALAMENCE,
            },
            },
        },
        {
            .family = SPECIES_NOIBAT,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_ABSORB, MOVE_GUST, MOVE_SUPERSONIC},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_BITE, MOVE_AIR_CUTTER, MOVE_ROOST},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_PULSE, MOVE_AIR_SLASH, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRACO_METEOR, MOVE_HURRICANE, MOVE_FLAMETHROWER, MOVE_U_TURN},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NOIVERN,
            },
            },
        },
};

const struct BossRosterPool gLanceJohtoBossPool =
{
    .viableFamilies = sLanceJohtoViableFamilies,
    .aces = sLanceJohtoAces,
};

// - KKKK87 - Boss Roster - RIVAL: SILVER (3 starters)

// - Normal Pool
static const enum Species sSilverViableFamilies[] =
{
    SPECIES_MAGNEMITE, // 1
    SPECIES_GASTLY, // 2
    SPECIES_ZUBAT, // 3
    SPECIES_ABRA, // 4
    SPECIES_HOUNDOUR, // 5
    SPECIES_LARVITAR, // 6
    SPECIES_SKARMORY, // 7
    SPECIES_MURKROW, // 8
    SPECIES_ABSOL, // 9
    SPECIES_SHINX, // 10
    SPECIES_CROAGUNK, // 11
    SPECIES_PAWNIARD, // 12
    SPECIES_SANDILE, // 13
    SPECIES_HONEDGE, // 14
    SPECIES_IMPIDIMP, // 15
    SPECIES_MASCHIFF, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sSilverAces[] =
{
        {
            .family = SPECIES_CHIKORITA,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_GROWL, MOVE_RAZOR_LEAF, MOVE_POISON_POWDER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RAZOR_LEAF, MOVE_MAGICAL_LEAF, MOVE_REFLECT, MOVE_SYNTHESIS},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BAYLEEF,
            },
            {
                .moves = {MOVE_GIGA_DRAIN, MOVE_BODY_SLAM, MOVE_LIGHT_SCREEN, MOVE_SYNTHESIS},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MEGANIUM,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_PETAL_BLIZZARD, MOVE_EARTHQUAKE, MOVE_SYNTHESIS},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MEGANIUM,
            },
            },
        },
        {
            .family = SPECIES_CYNDAQUIL,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_LEER, MOVE_SMOKESCREEN, MOVE_EMBER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_WHEEL, MOVE_QUICK_ATTACK, MOVE_SMOKESCREEN, MOVE_SWIFT},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LAVA_PLUME, MOVE_FLAME_CHARGE, MOVE_EXTRASENSORY, MOVE_WILL_O_WISP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_QUILAVA,
            },
            {
                .moves = {MOVE_ERUPTION, MOVE_FIRE_BLAST, MOVE_FOCUS_BLAST, MOVE_EXTRASENSORY},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_TYPHLOSION,
            },
            },
        },
        {
            .family = SPECIES_TOTODILE,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_LEER, MOVE_WATER_GUN, MOVE_RAGE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_GUN, MOVE_BITE, MOVE_ICE_FANG, MOVE_SCARY_FACE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROCONAW,
            },
            {
                .moves = {MOVE_AQUA_TAIL, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_SCREECH},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_FERALIGATR,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_LIQUIDATION, MOVE_ICE_PUNCH, MOVE_CRUNCH},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_FERALIGATR,
            },
            },
        },
};

const struct BossRosterPool gSilverBossPool =
{
    .viableFamilies = sSilverViableFamilies,
    .aces = sSilverAces,
};

// - KKKK88 - Boss Roster - TEAM ROCKET: ARCHER

// - Normal Pool
static const enum Species sArcherViableFamilies[] =
{
    SPECIES_HOUNDOUR, // 1
    SPECIES_HOUNDOUR, // 2
    SPECIES_EKANS, // 3
    SPECIES_ZUBAT, // 4
    SPECIES_MURKROW, // 5
    SPECIES_SLUGMA, // 6
    SPECIES_CARVANHA, // 7
    SPECIES_NUMEL, // 8
    SPECIES_POOCHYENA, // 9
    SPECIES_STUNKY, // 10
    SPECIES_SCRAGGY, // 11
    SPECIES_SANDILE, // 12
    SPECIES_LITWICK, // 13
    SPECIES_LITLEO, // 14
    SPECIES_IMPIDIMP, // 15
    SPECIES_FUECOCO, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sArcherAces[] =
{
        {
            .family = SPECIES_HOUNDOUR,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_LEER, MOVE_HOWL, MOVE_SMOG},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRE_FANG, MOVE_BITE, MOVE_ROAR, MOVE_TAUNT},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_HOUNDOOM,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_CRUNCH, MOVE_WILL_O_WISP, MOVE_NASTY_PLOT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_HOUNDOOM,
            },
            {
                .moves = {MOVE_NASTY_PLOT, MOVE_FIRE_BLAST, MOVE_DARK_PULSE, MOVE_SLUDGE_BOMB},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_HOUNDOOM,
            },
            },
        },
        {
            .family = SPECIES_KOFFING,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_POISON_GAS, MOVE_SMOG, MOVE_SMOKESCREEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SLUDGE, MOVE_ASSURANCE, MOVE_CLEAR_SMOG, MOVE_HAZE},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SLUDGE_BOMB, MOVE_FLAMETHROWER, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_WEEZING,
            },
            {
                .moves = {MOVE_SLUDGE_BOMB, MOVE_FLAMETHROWER, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_WEEZING,
            },
            },
        },
        {
            .family = SPECIES_MURKROW,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_ASTONISH, MOVE_PURSUIT, MOVE_HAZE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_ASSURANCE, MOVE_TAUNT, MOVE_ROOST},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FOUL_PLAY, MOVE_DRILL_PECK, MOVE_SUCKER_PUNCH, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_SUCKER_PUNCH, MOVE_SUPERPOWER, MOVE_HEAT_WAVE},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_HONCHKROW,
            },
            },
        },
        {
            .family = SPECIES_SANDILE,
            .bands = {
            {
                .moves = {MOVE_POWER_TRIP, MOVE_LEER, MOVE_SAND_ATTACK, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_DIG, MOVE_HONE_CLAWS, MOVE_ASSURANCE},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_TAUNT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KROKOROK,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_KNOCK_OFF, MOVE_STONE_EDGE, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KROOKODILE,
            },
            },
        },
};

const struct BossRosterPool gArcherBossPool =
{
    .viableFamilies = sArcherViableFamilies,
    .aces = sArcherAces,
};

// - KKKK89 - Boss Roster - TEAM ROCKET: ARIANA

// - Normal Pool
static const enum Species sArianaViableFamilies[] =
{
    SPECIES_EKANS, // 1
    SPECIES_MURKROW, // 2
    SPECIES_ZUBAT, // 3
    SPECIES_HOUNDOUR, // 4
    SPECIES_SPINARAK, // 5
    SPECIES_GULPIN, // 6
    SPECIES_SEVIPER, // 7
    SPECIES_CARVANHA, // 8
    SPECIES_SKORUPI, // 9
    SPECIES_STUNKY, // 10
    SPECIES_PURRLOIN, // 11
    SPECIES_VENIPEDE, // 12
    SPECIES_SKRELP, // 13
    SPECIES_MAREANIE, // 14
    SPECIES_IMPIDIMP, // 15
    SPECIES_SHROODLE, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sArianaAces[] =
{
        {
            .family = SPECIES_MURKROW,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_ASTONISH, MOVE_PURSUIT, MOVE_HAZE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_ASSURANCE, MOVE_TAUNT, MOVE_ROOST},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FOUL_PLAY, MOVE_DRILL_PECK, MOVE_SUCKER_PUNCH, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_SUCKER_PUNCH, MOVE_SUPERPOWER, MOVE_PURSUIT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_HONCHKROW,
            },
            },
        },
        {
            .family = SPECIES_ODDISH,
            .bands = {
            {
                .moves = {MOVE_ABSORB, MOVE_GROWTH, MOVE_ACID, MOVE_SLEEP_POWDER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_MEGA_DRAIN, MOVE_ACID, MOVE_STUN_SPORE, MOVE_SLEEP_POWDER},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_STRENGTH_SAP, MOVE_SLEEP_POWDER},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_VILEPLUME,
            },
            {
                .moves = {MOVE_STRENGTH_SAP, MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_SLEEP_POWDER},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_VILEPLUME,
            },
            },
        },
        {
            .family = SPECIES_EKANS,
            .bands = {
            {
                .moves = {MOVE_WRAP, MOVE_LEER, MOVE_POISON_STING, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POISON_FANG, MOVE_BITE, MOVE_GLARE, MOVE_SCREECH},
                .heldItem = ITEM_POISON_BARB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ARBOK,
            },
            {
                .moves = {MOVE_COIL, MOVE_GUNK_SHOT, MOVE_CRUNCH, MOVE_GLARE},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ARBOK,
            },
            {
                .moves = {MOVE_COIL, MOVE_GUNK_SHOT, MOVE_EARTHQUAKE, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ARBOK,
            },
            },
        },
        {
            .family = SPECIES_SKORUPI,
            .bands = {
            {
                .moves = {MOVE_POISON_STING, MOVE_BITE, MOVE_PIN_MISSILE, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POISON_FANG, MOVE_BUG_BITE, MOVE_KNOCK_OFF, MOVE_HONE_CLAWS},
                .heldItem = ITEM_POISON_BARB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CROSS_POISON, MOVE_CRUNCH, MOVE_X_SCISSOR, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_KNOCK_OFF, MOVE_POISON_JAB, MOVE_EARTHQUAKE},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_DRAPION,
            },
            },
        },
};

const struct BossRosterPool gArianaBossPool =
{
    .viableFamilies = sArianaViableFamilies,
    .aces = sArianaAces,
};

// - KKKK90 - Boss Roster - TEAM ROCKET: PROTON

// - Normal Pool
static const enum Species sProtonViableFamilies[] =
{
    SPECIES_ZUBAT, // 1
    SPECIES_EKANS, // 2
    SPECIES_NIDORAN_M, // 3
    SPECIES_VENONAT, // 4
    SPECIES_SPINARAK, // 5
    SPECIES_GLIGAR, // 6
    SPECIES_MURKROW, // 7
    SPECIES_SEVIPER, // 8
    SPECIES_SKORUPI, // 9
    SPECIES_STARLY, // 10
    SPECIES_VENIPEDE, // 11
    SPECIES_TRUBBISH, // 12
    SPECIES_NOIBAT, // 13
    SPECIES_MAREANIE, // 14
    SPECIES_ROOKIDEE, // 15
    SPECIES_WATTREL, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sProtonAces[] =
{
        {
            .family = SPECIES_KOFFING,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_POISON_GAS, MOVE_SMOG, MOVE_SMOKESCREEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SLUDGE, MOVE_CLEAR_SMOG, MOVE_ASSURANCE, MOVE_HAZE},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SLUDGE_BOMB, MOVE_FLAMETHROWER, MOVE_TOXIC_SPIKES, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_WEEZING,
            },
            {
                .moves = {MOVE_SLUDGE_BOMB, MOVE_FLAMETHROWER, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_WEEZING,
            },
            },
        },
        {
            .family = SPECIES_ZUBAT,
            .bands = {
            {
                .moves = {MOVE_ABSORB, MOVE_SUPERSONIC, MOVE_ASTONISH, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_POISON_FANG, MOVE_CONFUSE_RAY, MOVE_BITE},
                .heldItem = ITEM_POISON_BARB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_GOLBAT,
            },
            {
                .moves = {MOVE_CROSS_POISON, MOVE_ACROBATICS, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROBAT,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_U_TURN, MOVE_TAUNT, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROBAT,
            },
            },
        },
        {
            .family = SPECIES_SKORUPI,
            .bands = {
            {
                .moves = {MOVE_POISON_STING, MOVE_BITE, MOVE_HONE_CLAWS, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POISON_FANG, MOVE_KNOCK_OFF, MOVE_BUG_BITE, MOVE_TAUNT},
                .heldItem = ITEM_POISON_BARB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POISON_JAB, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_KNOCK_OFF, MOVE_POISON_JAB, MOVE_TOXIC_SPIKES, MOVE_WHIRLWIND},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_DRAPION,
            },
            },
        },
        {
            .family = SPECIES_NOIBAT,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_ABSORB, MOVE_GUST, MOVE_SUPERSONIC},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_AIR_CUTTER, MOVE_BITE, MOVE_ROOST},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_PULSE, MOVE_AIR_SLASH, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRACO_METEOR, MOVE_HURRICANE, MOVE_FLAMETHROWER, MOVE_U_TURN},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NOIVERN,
            },
            },
        },
};

const struct BossRosterPool gProtonBossPool =
{
    .viableFamilies = sProtonViableFamilies,
    .aces = sProtonAces,
};

// - KKKK91 - Boss Roster - TEAM ROCKET: PETREL

// - Normal Pool
static const enum Species sPetrelViableFamilies[] =
{
    SPECIES_EKANS, // 1
    SPECIES_ZUBAT, // 2
    SPECIES_NIDORAN_F, // 3
    SPECIES_NIDORAN_M, // 4
    SPECIES_VENONAT, // 5
    SPECIES_SPINARAK, // 6
    SPECIES_GULPIN, // 7
    SPECIES_SEVIPER, // 8
    SPECIES_SKORUPI, // 9
    SPECIES_STUNKY, // 10
    SPECIES_CROAGUNK, // 11
    SPECIES_TRUBBISH, // 12
    SPECIES_VENIPEDE, // 13
    SPECIES_SKRELP, // 14
    SPECIES_MAREANIE, // 15
    SPECIES_SHROODLE, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sPetrelAces[] =
{
        {
            .family = SPECIES_KOFFING,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_POISON_GAS, MOVE_SMOG, MOVE_SMOKESCREEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SLUDGE, MOVE_CLEAR_SMOG, MOVE_HAZE, MOVE_WILL_O_WISP},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SLUDGE_BOMB, MOVE_FLAMETHROWER, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_WEEZING,
            },
            {
                .moves = {MOVE_SLUDGE_BOMB, MOVE_TOXIC_SPIKES, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_WEEZING,
            },
            },
        },
        {
            .family = SPECIES_STUNKY,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_POISON_GAS, MOVE_ACID_SPRAY, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POISON_FANG, MOVE_BITE, MOVE_VENOSHOCK, MOVE_SCREECH},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SUCKER_PUNCH, MOVE_POISON_JAB, MOVE_FLAMETHROWER, MOVE_TOXIC},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_SKUNTANK,
            },
            {
                .moves = {MOVE_KNOCK_OFF, MOVE_SUCKER_PUNCH, MOVE_POISON_JAB, MOVE_FIRE_BLAST},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_SKUNTANK,
            },
            },
        },
        {
            .family = SPECIES_TRUBBISH,
            .bands = {
            {
                .moves = {MOVE_POUND, MOVE_POISON_GAS, MOVE_ACID_SPRAY, MOVE_RECYCLE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CLEAR_SMOG, MOVE_STOCKPILE, MOVE_TOXIC_SPIKES, MOVE_TAKE_DOWN},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GUNK_SHOT, MOVE_SPIKES, MOVE_SEED_BOMB, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SPIKES, MOVE_GUNK_SHOT, MOVE_STOMPING_TANTRUM, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_GARBODOR,
            },
            },
        },
        {
            .family = SPECIES_SKORUPI,
            .bands = {
            {
                .moves = {MOVE_POISON_STING, MOVE_BITE, MOVE_HONE_CLAWS, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POISON_FANG, MOVE_KNOCK_OFF, MOVE_BUG_BITE, MOVE_TAUNT},
                .heldItem = ITEM_POISON_BARB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POISON_JAB, MOVE_KNOCK_OFF, MOVE_AQUA_TAIL, MOVE_TOXIC_SPIKES},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_KNOCK_OFF, MOVE_POISON_JAB, MOVE_EARTHQUAKE, MOVE_TAUNT},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_DRAPION,
            },
            },
        },
};

const struct BossRosterPool gPetrelBossPool =
{
    .viableFamilies = sPetrelViableFamilies,
    .aces = sPetrelAces,
};

// - KKKK23 - Boss Roster - GYM LEADER: ROXANNE

// - Normal Pool
static const enum Species sRoxanneViableFamilies[] =
{
    SPECIES_GEODUDE, // 1
    SPECIES_GEODUDE, // 2
    SPECIES_NOSEPASS, // 3
    SPECIES_ARON, // 4
    SPECIES_ONIX, // 5
    SPECIES_RHYHORN, // 6
    SPECIES_LILEEP, // 7
    SPECIES_ANORITH, // 8
    SPECIES_SHIELDON, // 9
    SPECIES_CRANIDOS, // 10
    SPECIES_ROGGENROLA, // 11
    SPECIES_DWEBBLE, // 12
    SPECIES_BINACLE, // 13
    SPECIES_TYRUNT, // 14
    SPECIES_ROLYCOLY, // 15
    SPECIES_NACLI, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sRoxanneAces[] =
{
        {
            .family = SPECIES_NOSEPASS,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HARDEN, MOVE_BLOCK, MOVE_ROCK_TOMB},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_THROW, MOVE_SPARK, MOVE_THUNDER_WAVE, MOVE_ROCK_TOMB},
                .heldItem = ITEM_HARD_STONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POWER_GEM, MOVE_FLASH_CANNON, MOVE_STEALTH_ROCK, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_PROBOPASS,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_BODY_PRESS, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_PROBOPASS,
            },
            },
        },
        {
            .family = SPECIES_ARON,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HARDEN, MOVE_METAL_CLAW, MOVE_ROCK_TOMB},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEADBUTT, MOVE_METAL_CLAW, MOVE_ROCK_TOMB, MOVE_PROTECT},
                .heldItem = ITEM_HARD_STONE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_IRON_HEAD, MOVE_EARTHQUAKE, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_LAIRON,
            },
            {
                .moves = {MOVE_HEAD_SMASH, MOVE_HEAVY_SLAM, MOVE_EARTHQUAKE, MOVE_ICE_PUNCH},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_AGGRON,
            },
            },
        },
        {
            .family = SPECIES_GEODUDE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_DEFENSE_CURL, MOVE_MUD_SPORT, MOVE_ROCK_TOMB},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_THROW, MOVE_MAGNITUDE, MOVE_ROLLOUT, MOVE_ROCK_TOMB},
                .heldItem = ITEM_HARD_STONE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_GRAVELER,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_ROCK_SLIDE, MOVE_STEALTH_ROCK, MOVE_EXPLOSION},
                .heldItem = ITEM_CUSTAP_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_GOLEM,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_EXPLOSION},
                .heldItem = ITEM_CUSTAP_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_GOLEM,
            },
            },
        },
        {
            .family = SPECIES_NACLI,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HARDEN, MOVE_ROCK_THROW, MOVE_MUD_SHOT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SALT_CURE, MOVE_HEADBUTT, MOVE_ROCK_POLISH, MOVE_RECOVER},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SALT_CURE, MOVE_RECOVER, MOVE_IRON_DEFENSE, MOVE_BODY_PRESS},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NACLSTACK,
            },
            {
                .moves = {MOVE_SALT_CURE, MOVE_RECOVER, MOVE_IRON_DEFENSE, MOVE_BODY_PRESS},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GARGANACL,
            },
            },
        },
};

const struct BossRosterPool gRoxanneBossPool =
{
    .viableFamilies = sRoxanneViableFamilies,
    .aces = sRoxanneAces,
};

// - KKKK24 - Boss Roster - GYM LEADER: BRAWLY

// - Normal Pool
static const enum Species sBrawlyViableFamilies[] =
{
    SPECIES_MACHOP, // 1
    SPECIES_MEDITITE, // 2
    SPECIES_MAKUHITA, // 3
    SPECIES_MANKEY, // 4
    SPECIES_HERACROSS, // 5
    SPECIES_SHROOMISH, // 6
    SPECIES_CROAGUNK, // 7
    SPECIES_LUCARIO, // 8
    SPECIES_TIMBURR, // 9
    SPECIES_SCRAGGY, // 10
    SPECIES_MIENFOO, // 11
    SPECIES_PANCHAM, // 12
    SPECIES_CRABRAWLER, // 13
    SPECIES_STUFFUL, // 14
    SPECIES_CLOBBOPUS, // 15
    SPECIES_QUAXLY, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sBrawlyAces[] =
{
        {
            .family = SPECIES_MAKUHITA,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_FOCUS_ENERGY, MOVE_ARM_THRUST, MOVE_BULK_UP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FORCE_PALM, MOVE_VITAL_THROW, MOVE_KNOCK_OFF, MOVE_BULK_UP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_HARIYAMA,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_FAKE_OUT},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_HARIYAMA,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_FACADE, MOVE_BULLET_PUNCH},
                .heldItem = ITEM_FLAME_ORB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_HARIYAMA,
            },
            },
        },
        {
            .family = SPECIES_MEDITITE,
            .bands = {
            {
                .moves = {MOVE_BIDE, MOVE_MEDITATE, MOVE_CONFUSION, MOVE_DETECT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FORCE_PALM, MOVE_CONFUSION, MOVE_FEINT, MOVE_BULK_UP},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HIGH_JUMP_KICK, MOVE_ZEN_HEADBUTT, MOVE_ICE_PUNCH, MOVE_FAKE_OUT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_ZEN_HEADBUTT, MOVE_ICE_PUNCH, MOVE_BULLET_PUNCH},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MEDICHAM,
            },
            },
        },
        {
            .family = SPECIES_TIMBURR,
            .bands = {
            {
                .moves = {MOVE_POUND, MOVE_LEER, MOVE_LOW_KICK, MOVE_ROCK_THROW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WAKE_UP_SLAP, MOVE_ROCK_SLIDE, MOVE_MACH_PUNCH, MOVE_BULK_UP},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GURDURR,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_KNOCK_OFF, MOVE_MACH_PUNCH, MOVE_BULK_UP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CONKELDURR,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_MACH_PUNCH, MOVE_KNOCK_OFF, MOVE_ICE_PUNCH},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CONKELDURR,
            },
            },
        },
        {
            .family = SPECIES_SCRAGGY,
            .bands = {
            {
                .moves = {MOVE_LEER, MOVE_LOW_KICK, MOVE_PAYBACK, MOVE_SAND_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRICK_BREAK, MOVE_BEAT_UP, MOVE_SWAGGER, MOVE_HEADBUTT},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_DRAIN_PUNCH, MOVE_CRUNCH, MOVE_ICE_PUNCH},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_HIGH_JUMP_KICK, MOVE_KNOCK_OFF, MOVE_ICE_PUNCH},
                .heldItem = ITEM_LUM_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_SCRAFTY,
            },
            },
        },
};

const struct BossRosterPool gBrawlyBossPool =
{
    .viableFamilies = sBrawlyViableFamilies,
    .aces = sBrawlyAces,
};

// - KKKK25 - Boss Roster - GYM LEADER: WATTSON

// - Normal Pool
static const enum Species sWattsonViableFamilies[] =
{
    SPECIES_VOLTORB, // 1
    SPECIES_MAGNEMITE, // 2
    SPECIES_ELECTRIKE, // 3
    SPECIES_ELECTRIKE, // 4
    SPECIES_CHINCHOU, // 5
    SPECIES_MAREEP, // 6
    SPECIES_PLUSLE, // 7
    SPECIES_MINUN, // 8
    SPECIES_SHINX, // 9
    SPECIES_PACHIRISU, // 10
    SPECIES_BLITZLE, // 11
    SPECIES_JOLTIK, // 12
    SPECIES_HELIOPTILE, // 13
    SPECIES_TOGEDEMARU, // 14
    SPECIES_YAMPER, // 15
    SPECIES_PAWMI, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sWattsonAces[] =
{
        {
            .family = SPECIES_ELECTRIKE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_THUNDER_WAVE, MOVE_LEER, MOVE_HOWL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SPARK, MOVE_BITE, MOVE_QUICK_ATTACK, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_FLAMETHROWER, MOVE_VOLT_SWITCH, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_MANECTRIC,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_FLAMETHROWER, MOVE_OVERHEAT},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_MANECTRIC,
            },
            },
        },
        {
            .family = SPECIES_MAGNEMITE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_SUPERSONIC, MOVE_THUNDER_SHOCK, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SPARK, MOVE_MAGNET_BOMB, MOVE_SONIC_BOOM, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MAGNETON,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_MIRROR_COAT},
                .heldItem = ITEM_AIR_BALLOON,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MAGNEZONE,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_BODY_PRESS},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MAGNEZONE,
            },
            },
        },
        {
            .family = SPECIES_VOLTORB,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_CHARGE, MOVE_SONIC_BOOM, MOVE_ROLLOUT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SPARK, MOVE_SWIFT, MOVE_CHARGE_BEAM, MOVE_LIGHT_SCREEN},
                .heldItem = ITEM_LIGHT_CLAY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_FOUL_PLAY, MOVE_EXPLOSION},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_ELECTRODE,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_TAUNT, MOVE_FOUL_PLAY},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_ELECTRODE,
            },
            },
        },
        {
            .family = SPECIES_JOLTIK,
            .bands = {
            {
                .moves = {MOVE_ABSORB, MOVE_FURY_CUTTER, MOVE_ELECTROWEB, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BUG_BITE, MOVE_ELECTROWEB, MOVE_ELECTRO_BALL, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_THUNDER, MOVE_BUG_BUZZ, MOVE_ENERGY_BALL, MOVE_STICKY_WEB},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STICKY_WEB, MOVE_THUNDER, MOVE_BUG_BUZZ, MOVE_ENERGY_BALL},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GALVANTULA,
            },
            },
        },
};

const struct BossRosterPool gWattsonBossPool =
{
    .viableFamilies = sWattsonViableFamilies,
    .aces = sWattsonAces,
};

// - KKKK26 - Boss Roster - GYM LEADER: FLANNERY

// - Normal Pool
static const enum Species sFlanneryViableFamilies[] =
{
    SPECIES_NUMEL, // 1
    SPECIES_NUMEL, // 2
    SPECIES_SLUGMA, // 3
    SPECIES_TORKOAL, // 4
    SPECIES_GROWLITHE, // 5
    SPECIES_PONYTA, // 6
    SPECIES_MAGMAR, // 7
    SPECIES_HOUNDOUR, // 8
    SPECIES_TORCHIC, // 9
    SPECIES_CHIMCHAR, // 10
    SPECIES_TEPIG, // 11
    SPECIES_LITWICK, // 12
    SPECIES_LARVESTA, // 13
    SPECIES_LITLEO, // 14
    SPECIES_SALANDIT, // 15
    SPECIES_FUECOCO, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sFlanneryAces[] =
{
        {
            .family = SPECIES_TORKOAL,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_SMOG, MOVE_WITHDRAW, MOVE_RAPID_SPIN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_WHEEL, MOVE_CLEAR_SMOG, MOVE_CURSE, MOVE_RAPID_SPIN},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LAVA_PLUME, MOVE_YAWN, MOVE_STEALTH_ROCK, MOVE_RAPID_SPIN},
                .heldItem = ITEM_HEAT_ROCK,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LAVA_PLUME, MOVE_STEALTH_ROCK, MOVE_RAPID_SPIN, MOVE_YAWN},
                .heldItem = ITEM_HEAT_ROCK,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_NUMEL,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_GROWL, MOVE_EMBER, MOVE_BULLDOZE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LAVA_PLUME, MOVE_BULLDOZE, MOVE_AMNESIA, MOVE_YAWN},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTH_POWER, MOVE_FLAMETHROWER, MOVE_STEALTH_ROCK, MOVE_YAWN},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_CAMERUPT,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_FIRE_BLAST, MOVE_EARTH_POWER, MOVE_WILL_O_WISP},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_CAMERUPT,
            },
            },
        },
        {
            .family = SPECIES_SLUGMA,
            .bands = {
            {
                .moves = {MOVE_SMOG, MOVE_EMBER, MOVE_ROCK_THROW, MOVE_HARDEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LAVA_PLUME, MOVE_ANCIENT_POWER, MOVE_YAWN, MOVE_RECOVER},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_POWER_GEM, MOVE_RECOVER, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RECOVER, MOVE_LAVA_PLUME, MOVE_POWER_GEM, MOVE_WILL_O_WISP},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_MAGCARGO,
            },
            },
        },
        {
            .family = SPECIES_FUECOCO,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_LEER, MOVE_EMBER, MOVE_YAWN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_INCINERATE, MOVE_SNARL, MOVE_DISARMING_VOICE, MOVE_SLACK_OFF},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_TORCH_SONG, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_SLACK_OFF},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROCALOR,
            },
            {
                .moves = {MOVE_TORCH_SONG, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_SLACK_OFF},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SKELEDIRGE,
            },
            },
        },
};

const struct BossRosterPool gFlanneryBossPool =
{
    .viableFamilies = sFlanneryViableFamilies,
    .aces = sFlanneryAces,
};

// - KKKK27 - Boss Roster - GYM LEADER: NORMAN

// - Normal Pool
static const enum Species sNormanViableFamilies[] =
{
    SPECIES_SPINDA, // 1
    SPECIES_SLAKOTH, // 2
    SPECIES_ZIGZAGOON, // 3
    SPECIES_SLAKOTH, // 4
    SPECIES_TAUROS, // 5
    SPECIES_KANGASKHAN, // 6
    SPECIES_SNORLAX, // 7
    SPECIES_TEDDIURSA, // 8
    SPECIES_TAILLOW, // 9
    SPECIES_STARLY, // 10
    SPECIES_LILLIPUP, // 11
    SPECIES_BOUFFALANT, // 12
    SPECIES_BUNNELBY, // 13
    SPECIES_STUFFUL, // 14
    SPECIES_WOOLOO, // 15
    SPECIES_TANDEMAUS, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sNormanAces[] =
{
        {
            .family = SPECIES_SLAKOTH,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_YAWN, MOVE_ENCORE, MOVE_SLACK_OFF},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SLASH, MOVE_FACADE, MOVE_PURSUIT, MOVE_SLACK_OFF},
                .heldItem = ITEM_SILK_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BODY_SLAM, MOVE_EARTHQUAKE, MOVE_SHADOW_CLAW, MOVE_SLACK_OFF},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_VIGOROTH,
            },
            {
                .moves = {MOVE_GIGA_IMPACT, MOVE_EARTHQUAKE, MOVE_NIGHT_SLASH, MOVE_ICE_PUNCH},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_SLAKING,
            },
            },
        },
        {
            .family = SPECIES_ZIGZAGOON,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_TAIL_WHIP, MOVE_SAND_ATTACK, MOVE_HEADBUTT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEADBUTT, MOVE_PIN_MISSILE, MOVE_BABY_DOLL_EYES, MOVE_REST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_LINOONE,
            },
            {
                .moves = {MOVE_BELLY_DRUM, MOVE_EXTREME_SPEED, MOVE_SHADOW_CLAW, MOVE_STOMPING_TANTRUM},
                .heldItem = ITEM_FIGY_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_LINOONE,
            },
            {
                .moves = {MOVE_BELLY_DRUM, MOVE_EXTREME_SPEED, MOVE_SHADOW_CLAW, MOVE_STOMPING_TANTRUM},
                .heldItem = ITEM_FIGY_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_LINOONE,
            },
            },
        },
        {
            .family = SPECIES_TEDDIURSA,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_LICK, MOVE_FURY_SWIPES, MOVE_FAKE_TEARS},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SLASH, MOVE_PLAY_NICE, MOVE_DIG, MOVE_BULK_UP},
                .heldItem = ITEM_SILK_SCARF,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FACADE, MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_URSARING,
            },
            {
                .moves = {MOVE_FACADE, MOVE_EARTHQUAKE, MOVE_HEADLONG_RUSH, MOVE_FIRE_PUNCH},
                .heldItem = ITEM_FLAME_ORB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_URSALUNA,
            },
            },
        },
        {
            .family = SPECIES_TANDEMAUS,
            .bands = {
            {
                .moves = {MOVE_POUND, MOVE_BABY_DOLL_EYES, MOVE_ECHOED_VOICE, MOVE_DOUBLE_HIT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DOUBLE_HIT, MOVE_BITE, MOVE_ENCORE, MOVE_TIDY_UP},
                .heldItem = ITEM_SILK_SCARF,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POPULATION_BOMB, MOVE_BITE, MOVE_LOW_KICK, MOVE_TIDY_UP},
                .heldItem = ITEM_WIDE_LENS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MAUSHOLD,
            },
            {
                .moves = {MOVE_TIDY_UP, MOVE_POPULATION_BOMB, MOVE_BITE, MOVE_ENCORE},
                .heldItem = ITEM_WIDE_LENS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MAUSHOLD,
            },
            },
        },
};

const struct BossRosterPool gNormanBossPool =
{
    .viableFamilies = sNormanViableFamilies,
    .aces = sNormanAces,
};

// - KKKK28 - Boss Roster - GYM LEADER: WINONA

// - Normal Pool
static const enum Species sWinonaViableFamilies[] =
{
    SPECIES_SWABLU, // 1
    SPECIES_TROPIUS, // 2
    SPECIES_WINGULL, // 3
    SPECIES_SKARMORY, // 4
    SPECIES_SWABLU, // 5
    SPECIES_PIDGEY, // 6
    SPECIES_DODUO, // 7
    SPECIES_AERODACTYL, // 8
    SPECIES_GLIGAR, // 9
    SPECIES_STARLY, // 10
    SPECIES_PIDOVE, // 11
    SPECIES_SIGILYPH, // 12
    SPECIES_FLETCHLING, // 13
    SPECIES_NOIBAT, // 14
    SPECIES_ROOKIDEE, // 15
    SPECIES_WATTREL, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sWinonaAces[] =
{
        {
            .family = SPECIES_SWABLU,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_GROWL, MOVE_ASTONISH, MOVE_SING},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PLUCK, MOVE_DRAGON_BREATH, MOVE_ROOST, MOVE_SAFEGUARD},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_DRAGON_CLAW, MOVE_EARTHQUAKE, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ALTARIA,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_OUTRAGE, MOVE_EARTHQUAKE, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ALTARIA,
            },
            },
        },
        {
            .family = SPECIES_SKARMORY,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_LEER, MOVE_SAND_ATTACK, MOVE_METAL_CLAW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_STEEL_WING, MOVE_SPIKES, MOVE_ROOST},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_IRON_DEFENSE, MOVE_BODY_PRESS, MOVE_SPIKES, MOVE_ROOST},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_IRON_DEFENSE, MOVE_BODY_PRESS, MOVE_SPIKES, MOVE_ROOST},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_WINGULL,
            .bands = {
            {
                .moves = {MOVE_GROWL, MOVE_WATER_GUN, MOVE_SUPERSONIC, MOVE_WING_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_AIR_CUTTER, MOVE_SUPERSONIC, MOVE_ROOST},
                .heldItem = ITEM_DAMP_ROCK,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_HURRICANE, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_DAMP_ROCK,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_PELIPPER,
            },
            {
                .moves = {MOVE_HURRICANE, MOVE_SURF, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_PELIPPER,
            },
            },
        },
        {
            .family = SPECIES_ROOKIDEE,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_LEER, MOVE_POWER_TRIP, MOVE_HONE_CLAWS},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PLUCK, MOVE_HONE_CLAWS, MOVE_TAUNT, MOVE_ROOST},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_IRON_DEFENSE, MOVE_BODY_PRESS, MOVE_ROOST},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CORVISQUIRE,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_U_TURN, MOVE_DEFOG, MOVE_ROOST},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CORVIKNIGHT,
            },
            },
        },
};

const struct BossRosterPool gWinonaBossPool =
{
    .viableFamilies = sWinonaViableFamilies,
    .aces = sWinonaAces,
};

// - KKKK29 - Boss Roster - GYM LEADER: TATE AND LIZA

// - Normal Pool
static const enum Species sTateAndLizaViableFamilies[] =
{
    SPECIES_BALTOY, // 1
    SPECIES_NATU, // 2
    SPECIES_LUNATONE, // 3
    SPECIES_SOLROCK, // 4
    SPECIES_ABRA, // 5
    SPECIES_DROWZEE, // 6
    SPECIES_SPOINK, // 7
    SPECIES_MEDITITE, // 8
    SPECIES_BRONZOR, // 9
    SPECIES_MUNNA, // 10
    SPECIES_SOLOSIS, // 11
    SPECIES_SIGILYPH, // 12
    SPECIES_ESPURR, // 13
    SPECIES_HATENNA, // 14
    SPECIES_FLITTLE, // 15
    SPECIES_TINKATINK, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sTateAndLizaAces[] =
{
        {
            .family = SPECIES_SOLROCK,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HARDEN, MOVE_CONFUSION, MOVE_ROCK_THROW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_ZEN_HEADBUTT, MOVE_FIRE_SPIN, MOVE_LIGHT_SCREEN},
                .heldItem = ITEM_LIGHT_CLAY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_EARTHQUAKE, MOVE_FLARE_BLITZ, MOVE_MORNING_SUN},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_ROCK_SLIDE, MOVE_WILL_O_WISP, MOVE_MORNING_SUN},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_LUNATONE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HARDEN, MOVE_CONFUSION, MOVE_ROCK_THROW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYBEAM, MOVE_ANCIENT_POWER, MOVE_HYPNOSIS, MOVE_REFLECT},
                .heldItem = ITEM_LIGHT_CLAY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_POWER_GEM, MOVE_EARTH_POWER, MOVE_MOONLIGHT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CALM_MIND, MOVE_PSYCHIC, MOVE_POWER_GEM, MOVE_MOONLIGHT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_BALTOY,
            .bands = {
            {
                .moves = {MOVE_HARDEN, MOVE_CONFUSION, MOVE_MUD_SLAP, MOVE_RAPID_SPIN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYBEAM, MOVE_BULLDOZE, MOVE_ANCIENT_POWER, MOVE_RAPID_SPIN},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTH_POWER, MOVE_PSYCHIC, MOVE_STEALTH_ROCK, MOVE_RAPID_SPIN},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_RAPID_SPIN, MOVE_EARTH_POWER, MOVE_TELEPORT},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CLAYDOL,
            },
            },
        },
        {
            .family = SPECIES_NATU,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_LEER, MOVE_STORED_POWER, MOVE_CONFUSE_RAY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NIGHT_SHADE, MOVE_AIR_CUTTER, MOVE_WISH, MOVE_PROTECT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_HEAT_WAVE, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_XATU,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_HEAT_WAVE, MOVE_TELEPORT, MOVE_ROOST},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_XATU,
            },
            },
        },
};

const struct BossRosterPool gTateAndLizaBossPool =
{
    .viableFamilies = sTateAndLizaViableFamilies,
    .aces = sTateAndLizaAces,
};

// - KKKK30 - Boss Roster - GYM LEADER: JUAN

// - Normal Pool
static const enum Species sJuanViableFamilies[] =
{
    SPECIES_LUVDISC, // 1
    SPECIES_BARBOACH, // 2
    SPECIES_SPHEAL, // 3
    SPECIES_CORPHISH, // 4
    SPECIES_HORSEA, // 5
    SPECIES_STARYU, // 6
    SPECIES_CHINCHOU, // 7
    SPECIES_LOTAD, // 8
    SPECIES_FEEBAS, // 9
    SPECIES_SHELLOS, // 10
    SPECIES_FRILLISH, // 11
    SPECIES_ALOMOMOLA, // 12
    SPECIES_CLAUNCHER, // 13
    SPECIES_MAREANIE, // 14
    SPECIES_ARROKUDA, // 15
    SPECIES_DONDOZO, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sJuanAces[] =
{
        {
            .family = SPECIES_HORSEA,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_SMOKESCREEN, MOVE_LEER, MOVE_TWISTER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BUBBLE_BEAM, MOVE_DRAGON_BREATH, MOVE_FOCUS_ENERGY, MOVE_AGILITY},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_SEADRA,
            },
            {
                .moves = {MOVE_HYDRO_PUMP, MOVE_DRAGON_PULSE, MOVE_ICE_BEAM, MOVE_RAIN_DANCE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_KINGDRA,
            },
            {
                .moves = {MOVE_HYDRO_PUMP, MOVE_DRACO_METEOR, MOVE_HURRICANE, MOVE_FLIP_TURN},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_KINGDRA,
            },
            },
        },
        {
            .family = SPECIES_CORPHISH,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_HARDEN, MOVE_LEER, MOVE_KNOCK_OFF},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BUBBLE_BEAM, MOVE_KNOCK_OFF, MOVE_SWORDS_DANCE, MOVE_AQUA_JET},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CRAWDAUNT,
            },
            {
                .moves = {MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CRAWDAUNT,
            },
            },
        },
        {
            .family = SPECIES_SPHEAL,
            .bands = {
            {
                .moves = {MOVE_ROLLOUT, MOVE_WATER_GUN, MOVE_POWDER_SNOW, MOVE_GROWL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRINE, MOVE_AURORA_BEAM, MOVE_BODY_SLAM, MOVE_ENCORE},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_ICE_BEAM, MOVE_EARTHQUAKE, MOVE_PROTECT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_SEALEO,
            },
            {
                .moves = {MOVE_SURF, MOVE_ICE_BEAM, MOVE_SUPER_FANG, MOVE_ENCORE},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_WALREIN,
            },
            },
        },
        {
            .family = SPECIES_MAREANIE,
            .bands = {
            {
                .moves = {MOVE_POISON_STING, MOVE_PECK, MOVE_BITE, MOVE_RECOVER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_VENOSHOCK, MOVE_BITE, MOVE_TOXIC, MOVE_RECOVER},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_HAZE, MOVE_TOXIC, MOVE_RECOVER},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_HAZE, MOVE_TOXIC, MOVE_RECOVER},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_TOXAPEX,
            },
            },
        },
};

const struct BossRosterPool gJuanBossPool =
{
    .viableFamilies = sJuanViableFamilies,
    .aces = sJuanAces,
};

// - KKKK31 - Boss Roster - ELITE FOUR: SIDNEY

// - Normal Pool
static const enum Species sSidneyViableFamilies[] =
{
    SPECIES_POOCHYENA, // 1
    SPECIES_CACNEA, // 2
    SPECIES_SEEDOT, // 3
    SPECIES_CORPHISH, // 4
    SPECIES_ABSOL, // 5
    SPECIES_HOUNDOUR, // 6
    SPECIES_MURKROW, // 7
    SPECIES_CARVANHA, // 8
    SPECIES_SABLEYE, // 9
    SPECIES_STUNKY, // 10
    SPECIES_SANDILE, // 11
    SPECIES_SCRAGGY, // 12
    SPECIES_PAWNIARD, // 13
    SPECIES_INKAY, // 14
    SPECIES_IMPIDIMP, // 15
    SPECIES_MASCHIFF, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sSidneyAces[] =
{
        {
            .family = SPECIES_ABSOL,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_LEER, MOVE_QUICK_ATTACK, MOVE_TAUNT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_RAZOR_WIND, MOVE_PURSUIT, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NIGHT_SLASH, MOVE_PSYCHO_CUT, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_KNOCK_OFF, MOVE_SUCKER_PUNCH, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_SEEDOT,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HARDEN, MOVE_ABSORB, MOVE_ASTONISH},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RAZOR_LEAF, MOVE_FAKE_OUT, MOVE_PAYBACK, MOVE_GROWTH},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LEAF_BLADE, MOVE_SUCKER_PUNCH, MOVE_KNOCK_OFF, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NUZLEAF,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_KNOCK_OFF, MOVE_LEAF_BLADE, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_SHIFTRY,
            },
            },
        },
        {
            .family = SPECIES_CORPHISH,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_HARDEN, MOVE_LEER, MOVE_KNOCK_OFF},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BUBBLE_BEAM, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_CRUNCH},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CRAWDAUNT,
            },
            {
                .moves = {MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CRAWDAUNT,
            },
            },
        },
        {
            .family = SPECIES_SANDILE,
            .bands = {
            {
                .moves = {MOVE_POWER_TRIP, MOVE_LEER, MOVE_SAND_ATTACK, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_DIG, MOVE_HONE_CLAWS, MOVE_ASSURANCE},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_STONE_EDGE, MOVE_TAUNT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KROKOROK,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_KNOCK_OFF, MOVE_STONE_EDGE, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KROOKODILE,
            },
            },
        },
};

const struct BossRosterPool gSidneyBossPool =
{
    .viableFamilies = sSidneyViableFamilies,
    .aces = sSidneyAces,
};

// - KKKK32 - Boss Roster - ELITE FOUR: PHOEBE

// - Normal Pool
static const enum Species sPhoebeViableFamilies[] =
{
    SPECIES_DUSKULL, // 1
    SPECIES_DUSKULL, // 2
    SPECIES_SHUPPET, // 3
    SPECIES_SHUPPET, // 4
    SPECIES_SABLEYE, // 5
    SPECIES_GASTLY, // 6
    SPECIES_MISDREAVUS, // 7
    SPECIES_DRIFLOON, // 8
    SPECIES_SPIRITOMB, // 9
    SPECIES_ROTOM, // 10
    SPECIES_YAMASK, // 11
    SPECIES_FRILLISH, // 12
    SPECIES_HONEDGE, // 13
    SPECIES_SANDYGAST, // 14
    SPECIES_SINISTEA, // 15
    SPECIES_FUECOCO, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sPhoebeAces[] =
{
        {
            .family = SPECIES_DUSKULL,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_LEER, MOVE_DISABLE, MOVE_SHADOW_SNEAK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NIGHT_SHADE, MOVE_CONFUSE_RAY, MOVE_WILL_O_WISP, MOVE_SHADOW_SNEAK},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_DUSCLOPS,
            },
            {
                .moves = {MOVE_NIGHT_SHADE, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT, MOVE_SHADOW_PUNCH},
                .heldItem = ITEM_EVIOLITE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_DUSKNOIR,
            },
            {
                .moves = {MOVE_POLTERGEIST, MOVE_EARTHQUAKE, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_DUSKNOIR,
            },
            },
        },
        {
            .family = SPECIES_SABLEYE,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_LEER, MOVE_ASTONISH, MOVE_SHADOW_SNEAK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NIGHT_SHADE, MOVE_CONFUSE_RAY, MOVE_KNOCK_OFF, MOVE_RECOVER},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WILL_O_WISP, MOVE_KNOCK_OFF, MOVE_RECOVER, MOVE_TAUNT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_KNOCK_OFF, MOVE_WILL_O_WISP, MOVE_RECOVER, MOVE_ENCORE},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_SHUPPET,
            .bands = {
            {
                .moves = {MOVE_KNOCK_OFF, MOVE_SPITE, MOVE_SHADOW_SNEAK, MOVE_SCREECH},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHADOW_CLAW, MOVE_KNOCK_OFF, MOVE_WILL_O_WISP, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POLTERGEIST, MOVE_SUCKER_PUNCH, MOVE_WILL_O_WISP, MOVE_DESTINY_BOND},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POLTERGEIST, MOVE_KNOCK_OFF, MOVE_WILL_O_WISP, MOVE_TAUNT},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_BANETTE,
            },
            },
        },
        {
            .family = SPECIES_FUECOCO,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_LEER, MOVE_EMBER, MOVE_YAWN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_INCINERATE, MOVE_SNARL, MOVE_DISARMING_VOICE, MOVE_SLACK_OFF},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_TORCH_SONG, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_SLACK_OFF},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROCALOR,
            },
            {
                .moves = {MOVE_TORCH_SONG, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_SLACK_OFF},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SKELEDIRGE,
            },
            },
        },
};

const struct BossRosterPool gPhoebeBossPool =
{
    .viableFamilies = sPhoebeViableFamilies,
    .aces = sPhoebeAces,
};

// - KKKK33 - Boss Roster - ELITE FOUR: GLACIA

// - Normal Pool
static const enum Species sGlaciaViableFamilies[] =
{
    SPECIES_SPHEAL, // 1
    SPECIES_SPHEAL, // 2
    SPECIES_SPHEAL, // 3
    SPECIES_SEEL, // 4
    SPECIES_SHELLDER, // 5
    SPECIES_LAPRAS, // 6
    SPECIES_SWINUB, // 7
    SPECIES_DELIBIRD, // 8
    SPECIES_SNOVER, // 9
    SPECIES_JYNX, // 10
    SPECIES_VANILLITE, // 11
    SPECIES_CRYOGONAL, // 12
    SPECIES_AMAURA, // 13
    SPECIES_CRABRAWLER, // 14
    SPECIES_EISCUE, // 15
    SPECIES_CETODDLE, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sGlaciaAces[] =
{
        {
            .family = SPECIES_SPHEAL,
            .bands = {
            {
                .moves = {MOVE_ROLLOUT, MOVE_WATER_GUN, MOVE_POWDER_SNOW, MOVE_GROWL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRINE, MOVE_AURORA_BEAM, MOVE_BODY_SLAM, MOVE_ENCORE},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_ICE_BEAM, MOVE_SUPER_FANG, MOVE_REST},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_SEALEO,
            },
            {
                .moves = {MOVE_SURF, MOVE_ICE_BEAM, MOVE_SUPER_FANG, MOVE_PROTECT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_WALREIN,
            },
            },
        },
        {
            .family = SPECIES_SNORUNT,
            .bands = {
            {
                .moves = {MOVE_POWDER_SNOW, MOVE_ASTONISH, MOVE_BITE, MOVE_PROTECT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICY_WIND, MOVE_BITE, MOVE_HEADBUTT, MOVE_PROTECT},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FREEZE_DRY, MOVE_EARTHQUAKE, MOVE_SPIKES, MOVE_EXPLOSION},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SPIKES, MOVE_FREEZE_DRY, MOVE_EARTHQUAKE, MOVE_TAUNT},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_GLALIE,
            },
            },
        },
        {
            .family = SPECIES_LAPRAS,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_MIST, MOVE_CONFUSE_RAY, MOVE_ICE_SHARD},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_ICE_SHARD, MOVE_BODY_SLAM, MOVE_CONFUSE_RAY},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FREEZE_DRY, MOVE_SURF, MOVE_THUNDERBOLT, MOVE_HEAL_BELL},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FREEZE_DRY, MOVE_SURF, MOVE_THUNDERBOLT, MOVE_ICE_SHARD},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_CETODDLE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_POWDER_SNOW, MOVE_ECHOED_VOICE, MOVE_ICE_SHARD},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_SHARD, MOVE_TAKE_DOWN, MOVE_BODY_SLAM, MOVE_AMNESIA},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BELLY_DRUM, MOVE_ICE_SPINNER, MOVE_EARTHQUAKE, MOVE_ICE_SHARD},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BELLY_DRUM, MOVE_ICE_SPINNER, MOVE_EARTHQUAKE, MOVE_ICE_SHARD},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CETITAN,
            },
            },
        },
};

const struct BossRosterPool gGlaciaBossPool =
{
    .viableFamilies = sGlaciaViableFamilies,
    .aces = sGlaciaAces,
};

// - KKKK34 - Boss Roster - ELITE FOUR: DRAKE

// - Normal Pool
static const enum Species sDrakeViableFamilies[] =
{
    SPECIES_BAGON, // 1
    SPECIES_SWABLU, // 2
    SPECIES_HORSEA, // 3
    SPECIES_TRAPINCH, // 4
    SPECIES_BAGON, // 5
    SPECIES_DRATINI, // 6
    SPECIES_AERODACTYL, // 7
    SPECIES_GIBLE, // 8
    SPECIES_FEEBAS, // 9
    SPECIES_LARVITAR, // 10
    SPECIES_MAGIKARP, // 11
    SPECIES_AXEW, // 12
    SPECIES_DEINO, // 13
    SPECIES_NOIBAT, // 14
    SPECIES_JANGMO_O, // 15
    SPECIES_FRIGIBAX, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sDrakeAces[] =
{
        {
            .family = SPECIES_BAGON,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_LEER, MOVE_BITE, MOVE_DRAGON_BREATH},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEADBUTT, MOVE_DRAGON_BREATH, MOVE_CRUNCH, MOVE_SCARY_FACE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_DRAGON_CLAW, MOVE_FLY, MOVE_EARTHQUAKE},
                .heldItem = ITEM_DRAGON_FANG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_SHELGON,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_OUTRAGE, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_SALAMENCE,
            },
            },
        },
        {
            .family = SPECIES_HORSEA,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_SMOKESCREEN, MOVE_LEER, MOVE_TWISTER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BUBBLE_BEAM, MOVE_DRAGON_BREATH, MOVE_FOCUS_ENERGY, MOVE_AGILITY},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_SEADRA,
            },
            {
                .moves = {MOVE_FOCUS_ENERGY, MOVE_DRACO_METEOR, MOVE_HYDRO_PUMP, MOVE_FLASH_CANNON},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KINGDRA,
            },
            {
                .moves = {MOVE_FOCUS_ENERGY, MOVE_DRACO_METEOR, MOVE_HYDRO_PUMP, MOVE_FLIP_TURN},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KINGDRA,
            },
            },
        },
        {
            .family = SPECIES_SWABLU,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_GROWL, MOVE_ASTONISH, MOVE_SING},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PLUCK, MOVE_DRAGON_BREATH, MOVE_ROOST, MOVE_SAFEGUARD},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_CLAW, MOVE_EARTHQUAKE, MOVE_WILL_O_WISP, MOVE_ROOST},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ALTARIA,
            },
            {
                .moves = {MOVE_DEFOG, MOVE_DRACO_METEOR, MOVE_FIRE_BLAST, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ALTARIA,
            },
            },
        },
        {
            .family = SPECIES_FRIGIBAX,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_LEER, MOVE_DRAGON_TAIL, MOVE_ICE_SHARD},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_BREATH, MOVE_ICE_FANG, MOVE_BITE, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_ICICLE_SPEAR, MOVE_GLAIVE_RUSH, MOVE_ICE_SHARD},
                .heldItem = ITEM_LOADED_DICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ARCTIBAX,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_GLAIVE_RUSH, MOVE_ICICLE_SPEAR, MOVE_EARTHQUAKE},
                .heldItem = ITEM_LOADED_DICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BAXCALIBUR,
            },
            },
        },
};

const struct BossRosterPool gDrakeBossPool =
{
    .viableFamilies = sDrakeViableFamilies,
    .aces = sDrakeAces,
};

// - KKKK35 - Boss Roster - CHAMPION: WALLACE

// - Normal Pool
static const enum Species sWallaceViableFamilies[] =
{
    SPECIES_WAILMER, // 1
    SPECIES_TENTACOOL, // 2
    SPECIES_BARBOACH, // 3
    SPECIES_LOTAD, // 4
    SPECIES_MAGIKARP, // 5
    SPECIES_FEEBAS, // 6
    SPECIES_SQUIRTLE, // 7
    SPECIES_CHINCHOU, // 8
    SPECIES_CORPHISH, // 9
    SPECIES_SPHEAL, // 10
    SPECIES_SHELLOS, // 11
    SPECIES_FRILLISH, // 12
    SPECIES_ALOMOMOLA, // 13
    SPECIES_MAREANIE, // 14
    SPECIES_ARROKUDA, // 15
    SPECIES_DONDOZO, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sWallaceAces[] =
{
        {
            .family = SPECIES_FEEBAS,
            .bands = {
            {
                .moves = {MOVE_SPLASH, MOVE_TACKLE, MOVE_WATER_GUN, MOVE_FLAIL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_DRAGON_BREATH, MOVE_RECOVER, MOVE_CONFUSE_RAY},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_ICE_BEAM, MOVE_HAZE, MOVE_RECOVER},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MILOTIC,
            },
            {
                .moves = {MOVE_SCALD, MOVE_ICE_BEAM, MOVE_HAZE, MOVE_RECOVER},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MILOTIC,
            },
            },
        },
        {
            .family = SPECIES_TENTACOOL,
            .bands = {
            {
                .moves = {MOVE_POISON_STING, MOVE_WATER_GUN, MOVE_ACID, MOVE_WRAP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_ACID_SPRAY, MOVE_RAPID_SPIN, MOVE_TOXIC_SPIKES},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_SLUDGE_BOMB, MOVE_RAPID_SPIN, MOVE_KNOCK_OFF},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_TENTACRUEL,
            },
            {
                .moves = {MOVE_RAPID_SPIN, MOVE_KNOCK_OFF, MOVE_SURF, MOVE_TOXIC_SPIKES},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_TENTACRUEL,
            },
            },
        },
        {
            .family = SPECIES_LOTAD,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_GROWL, MOVE_ABSORB, MOVE_BUBBLE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_MEGA_DRAIN, MOVE_WATER_PULSE, MOVE_FAKE_OUT, MOVE_RAIN_DANCE},
                .heldItem = ITEM_DAMP_ROCK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_GIGA_DRAIN, MOVE_ICE_BEAM, MOVE_RAIN_DANCE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_LOMBRE,
            },
            {
                .moves = {MOVE_HYDRO_PUMP, MOVE_ENERGY_BALL, MOVE_ICE_BEAM, MOVE_KNOCK_OFF},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_LUDICOLO,
            },
            },
        },
        {
            .family = SPECIES_MAREANIE,
            .bands = {
            {
                .moves = {MOVE_POISON_STING, MOVE_PECK, MOVE_BITE, MOVE_RECOVER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_VENOSHOCK, MOVE_BITE, MOVE_TOXIC, MOVE_RECOVER},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_HAZE, MOVE_TOXIC, MOVE_RECOVER},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_HAZE, MOVE_TOXIC, MOVE_RECOVER},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_TOXAPEX,
            },
            },
        },
};

const struct BossRosterPool gWallaceBossPool =
{
    .viableFamilies = sWallaceViableFamilies,
    .aces = sWallaceAces,
};

// - KKKK39 - Boss Roster - TEAM MAGMA: MAXIE

// - Normal Pool
static const enum Species sMaxieViableFamilies[] =
{
    SPECIES_POOCHYENA, // 1
    SPECIES_ZUBAT, // 2
    SPECIES_NUMEL, // 3
    SPECIES_SLUGMA, // 4
    SPECIES_TORKOAL, // 5
    SPECIES_HOUNDOUR, // 6
    SPECIES_GROWLITHE, // 7
    SPECIES_TRAPINCH, // 8
    SPECIES_RHYHORN, // 9
    SPECIES_LARVITAR, // 10
    SPECIES_SANDILE, // 11
    SPECIES_DRILBUR, // 12
    SPECIES_LITWICK, // 13
    SPECIES_SALANDIT, // 14
    SPECIES_CUFANT, // 15
    SPECIES_FUECOCO, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sMaxieAces[] =
{
        {
            .family = SPECIES_NUMEL,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_GROWL, MOVE_EMBER, MOVE_BULLDOZE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LAVA_PLUME, MOVE_BULLDOZE, MOVE_FOCUS_ENERGY, MOVE_FLAME_CHARGE},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTH_POWER, MOVE_FLAMETHROWER, MOVE_ROCK_SLIDE, MOVE_YAWN},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_CAMERUPT,
            },
            {
                .moves = {MOVE_ERUPTION, MOVE_EARTH_POWER, MOVE_FIRE_BLAST, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_CAMERUPT,
            },
            },
        },
        {
            .family = SPECIES_ZUBAT,
            .bands = {
            {
                .moves = {MOVE_ABSORB, MOVE_SUPERSONIC, MOVE_ASTONISH, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_POISON_FANG, MOVE_CONFUSE_RAY, MOVE_BITE},
                .heldItem = ITEM_POISON_BARB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_GOLBAT,
            },
            {
                .moves = {MOVE_CROSS_POISON, MOVE_ACROBATICS, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROBAT,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_U_TURN, MOVE_TAUNT, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROBAT,
            },
            },
        },
        {
            .family = SPECIES_HOUNDOUR,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_LEER, MOVE_HOWL, MOVE_SMOG},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRE_FANG, MOVE_BITE, MOVE_ROAR, MOVE_TAUNT},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_HOUNDOOM,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_DARK_PULSE, MOVE_NASTY_PLOT, MOVE_WILL_O_WISP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_HOUNDOOM,
            },
            {
                .moves = {MOVE_NASTY_PLOT, MOVE_FIRE_BLAST, MOVE_DARK_PULSE, MOVE_SLUDGE_BOMB},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_HOUNDOOM,
            },
            },
        },
        {
            .family = SPECIES_SANDILE,
            .bands = {
            {
                .moves = {MOVE_POWER_TRIP, MOVE_LEER, MOVE_SAND_ATTACK, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_DIG, MOVE_HONE_CLAWS, MOVE_ASSURANCE},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_STONE_EDGE, MOVE_TAUNT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KROKOROK,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_KNOCK_OFF, MOVE_STONE_EDGE, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KROOKODILE,
            },
            },
        },
};

const struct BossRosterPool gMaxieBossPool =
{
    .viableFamilies = sMaxieViableFamilies,
    .aces = sMaxieAces,
};

// - KKKK38 - Boss Roster - TEAM AQUA: ARCHIE

// - Normal Pool
static const enum Species sArchieViableFamilies[] =
{
    SPECIES_POOCHYENA, // 1
    SPECIES_ZUBAT, // 2
    SPECIES_CARVANHA, // 3
    SPECIES_CORPHISH, // 4
    SPECIES_TENTACOOL, // 5
    SPECIES_MAGIKARP, // 6
    SPECIES_QWILFISH, // 7
    SPECIES_WAILMER, // 8
    SPECIES_ABSOL, // 9
    SPECIES_HOUNDOUR, // 10
    SPECIES_SANDILE, // 11
    SPECIES_SCRAGGY, // 12
    SPECIES_FRILLISH, // 13
    SPECIES_CLAUNCHER, // 14
    SPECIES_ARROKUDA, // 15
    SPECIES_DONDOZO, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sArchieAces[] =
{
        {
            .family = SPECIES_CARVANHA,
            .bands = {
            {
                .moves = {MOVE_AQUA_JET, MOVE_LEER, MOVE_BITE, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AQUA_JET, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_SCREECH},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SHARPEDO,
            },
            {
                .moves = {MOVE_PROTECT, MOVE_WATERFALL, MOVE_CRUNCH, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SHARPEDO,
            },
            },
        },
        {
            .family = SPECIES_ZUBAT,
            .bands = {
            {
                .moves = {MOVE_ABSORB, MOVE_SUPERSONIC, MOVE_ASTONISH, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_POISON_FANG, MOVE_CONFUSE_RAY, MOVE_BITE},
                .heldItem = ITEM_POISON_BARB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_GOLBAT,
            },
            {
                .moves = {MOVE_CROSS_POISON, MOVE_ACROBATICS, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROBAT,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_U_TURN, MOVE_TAUNT, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROBAT,
            },
            },
        },
        {
            .family = SPECIES_CORPHISH,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_HARDEN, MOVE_LEER, MOVE_KNOCK_OFF},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BUBBLE_BEAM, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CRAWDAUNT,
            },
            {
                .moves = {MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CRAWDAUNT,
            },
            },
        },
        {
            .family = SPECIES_ARROKUDA,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_AQUA_JET, MOVE_BITE, MOVE_FURY_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AQUA_JET, MOVE_DIVE, MOVE_BITE, MOVE_AGILITY},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_CLOSE_COMBAT, MOVE_FLIP_TURN},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BARRASKEWDA,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_CLOSE_COMBAT, MOVE_PSYCHIC_FANGS, MOVE_FLIP_TURN},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BARRASKEWDA,
            },
            },
        },
};

const struct BossRosterPool gArchieBossPool =
{
    .viableFamilies = sArchieViableFamilies,
    .aces = sArchieAces,
};

// - KKKK36 - Boss Roster - RIVAL: BRENDAN / MAY (3 starters)

// - Normal Pool
static const enum Species sRivalViableFamilies[] =
{
    SPECIES_TAILLOW, // 1
    SPECIES_WAILMER, // 2
    SPECIES_SLUGMA, // 3
    SPECIES_SHROOMISH, // 4
    SPECIES_WINGULL, // 5
    SPECIES_TORKOAL, // 6
    SPECIES_NUMEL, // 7
    SPECIES_LOTAD, // 8
    SPECIES_ARON, // 9
    SPECIES_TRAPINCH, // 10
    SPECIES_STARLY, // 11
    SPECIES_LILLIPUP, // 12
    SPECIES_SANDILE, // 13
    SPECIES_FLETCHLING, // 14
    SPECIES_ROOKIDEE, // 15
    SPECIES_TANDEMAUS, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sRivalAces[] =
{
        {
            .family = SPECIES_TREECKO,
            .bands = {
            {
                .moves = {MOVE_POUND, MOVE_LEER, MOVE_LEAFAGE, MOVE_QUICK_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_MEGA_DRAIN, MOVE_QUICK_ATTACK, MOVE_FURY_CUTTER, MOVE_DETECT},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LEAF_BLADE, MOVE_ACROBATICS, MOVE_DRAIN_PUNCH, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_GROVYLE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_LEAF_BLADE, MOVE_ACROBATICS, MOVE_EARTHQUAKE},
                .heldItem = ITEM_WHITE_HERB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SCEPTILE,
            },
            },
        },
        {
            .family = SPECIES_TORCHIC,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_GROWL, MOVE_EMBER, MOVE_QUICK_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_CHARGE, MOVE_DOUBLE_KICK, MOVE_AERIAL_ACE, MOVE_PROTECT},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_CLOSE_COMBAT, MOVE_PROTECT, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_COMBUSKEN,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_FLARE_BLITZ, MOVE_CLOSE_COMBAT, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_BLAZIKEN,
            },
            },
        },
        {
            .family = SPECIES_MUDKIP,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_GROWL, MOVE_WATER_GUN, MOVE_MUD_SLAP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_MUD_SHOT, MOVE_ROCK_TOMB, MOVE_PROTECT},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_LIQUIDATION, MOVE_ICE_PUNCH, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MARSHTOMP,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_FLIP_TURN, MOVE_ICE_PUNCH, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_SWAMPERT,
            },
            },
        },
};

const struct BossRosterPool gRivalBossPool =
{
    .viableFamilies = sRivalViableFamilies,
    .aces = sRivalAces,
};

// - KKKK37 - Boss Roster - RIVAL: WALLY

// - Normal Pool
static const enum Species sWallyViableFamilies[] =
{
    SPECIES_SWABLU, // 1
    SPECIES_SKITTY, // 2
    SPECIES_ROSELIA, // 3
    SPECIES_MAGNEMITE, // 4
    SPECIES_ABRA, // 5
    SPECIES_CLEFAIRY, // 6
    SPECIES_TOGETIC, // 7
    SPECIES_DROWZEE, // 8
    SPECIES_SPOINK, // 9
    SPECIES_BRONZOR, // 10
    SPECIES_MUNNA, // 11
    SPECIES_SOLOSIS, // 12
    SPECIES_SPRITZEE, // 13
    SPECIES_SWIRLIX, // 14
    SPECIES_HATENNA, // 15
    SPECIES_TINKATINK, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sWallyAces[] =
{
        {
            .family = SPECIES_RALTS,
            .bands = {
            {
                .moves = {MOVE_GROWL, MOVE_CONFUSION, MOVE_DISARMING_VOICE, MOVE_HYPNOSIS},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYBEAM, MOVE_DRAINING_KISS, MOVE_MAGICAL_LEAF, MOVE_CALM_MIND},
                .heldItem = ITEM_TWISTED_SPOON,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KIRLIA,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_MOONBLAST, MOVE_MYSTICAL_FIRE, MOVE_CALM_MIND},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_GARDEVOIR,
            },
            {
                .moves = {MOVE_MOONBLAST, MOVE_PSYSHOCK, MOVE_MYSTICAL_FIRE, MOVE_HEALING_WISH},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_GARDEVOIR,
            },
            },
        },
};

const struct BossRosterPool gWallyBossPool =
{
    .viableFamilies = sWallyViableFamilies,
    .aces = sWallyAces,
};

// - KKKK42 - Boss Roster - TEAM MAGMA: TABITHA

// - Normal Pool
static const enum Species sTabithaViableFamilies[] =
{
    SPECIES_NUMEL, // 1
    SPECIES_NUMEL, // 2
    SPECIES_POOCHYENA, // 3
    SPECIES_ZUBAT, // 4
    SPECIES_HOUNDOUR, // 5
    SPECIES_SLUGMA, // 6
    SPECIES_TORKOAL, // 7
    SPECIES_GROWLITHE, // 8
    SPECIES_MAGMAR, // 9
    SPECIES_STUNKY, // 10
    SPECIES_SANDILE, // 11
    SPECIES_SCRAGGY, // 12
    SPECIES_LITWICK, // 13
    SPECIES_LITLEO, // 14
    SPECIES_SALANDIT, // 15
    SPECIES_FUECOCO, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sTabithaAces[] =
{
        {
            .family = SPECIES_NUMEL,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_GROWL, MOVE_EMBER, MOVE_BULLDOZE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LAVA_PLUME, MOVE_BULLDOZE, MOVE_AMNESIA, MOVE_YAWN},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTH_POWER, MOVE_FLAMETHROWER, MOVE_ROCK_SLIDE, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_CAMERUPT,
            },
            {
                .moves = {MOVE_FIRE_BLAST, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK, MOVE_WILL_O_WISP},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_CAMERUPT,
            },
            },
        },
        {
            .family = SPECIES_POOCHYENA,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HOWL, MOVE_SAND_ATTACK, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_FIRE_FANG, MOVE_SNARL, MOVE_ROAR},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MIGHTYENA,
            },
            {
                .moves = {MOVE_CRUNCH, MOVE_SUCKER_PUNCH, MOVE_PLAY_ROUGH, MOVE_FIRE_FANG},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MIGHTYENA,
            },
            {
                .moves = {MOVE_CRUNCH, MOVE_SUCKER_PUNCH, MOVE_PLAY_ROUGH, MOVE_FIRE_FANG},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MIGHTYENA,
            },
            },
        },
        {
            .family = SPECIES_ZUBAT,
            .bands = {
            {
                .moves = {MOVE_ABSORB, MOVE_SUPERSONIC, MOVE_ASTONISH, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_POISON_FANG, MOVE_CONFUSE_RAY, MOVE_BITE},
                .heldItem = ITEM_POISON_BARB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_GOLBAT,
            },
            {
                .moves = {MOVE_CROSS_POISON, MOVE_ACROBATICS, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROBAT,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_U_TURN, MOVE_TAUNT, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROBAT,
            },
            },
        },
        {
            .family = SPECIES_SANDILE,
            .bands = {
            {
                .moves = {MOVE_POWER_TRIP, MOVE_LEER, MOVE_SAND_ATTACK, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_DIG, MOVE_HONE_CLAWS, MOVE_ASSURANCE},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_STONE_EDGE, MOVE_TAUNT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KROKOROK,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_KNOCK_OFF, MOVE_STONE_EDGE, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KROOKODILE,
            },
            },
        },
};

const struct BossRosterPool gTabithaBossPool =
{
    .viableFamilies = sTabithaViableFamilies,
    .aces = sTabithaAces,
};

// - KKKK92 - Boss Roster - TEAM MAGMA: COURTNEY

// - Normal Pool
static const enum Species sCourtneyViableFamilies[] =
{
    SPECIES_NUMEL, // 1
    SPECIES_POOCHYENA, // 2
    SPECIES_ZUBAT, // 3
    SPECIES_HOUNDOUR, // 4
    SPECIES_TRAPINCH, // 5
    SPECIES_RHYHORN, // 6
    SPECIES_LARVITAR, // 7
    SPECIES_BARBOACH, // 8
    SPECIES_GIBLE, // 9
    SPECIES_HIPPOPOTAS, // 10
    SPECIES_SANDILE, // 11
    SPECIES_DRILBUR, // 12
    SPECIES_PAWNIARD, // 13
    SPECIES_MUDBRAY, // 14
    SPECIES_SILICOBRA, // 15
    SPECIES_MASCHIFF, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sCourtneyAces[] =
{
        {
            .family = SPECIES_NUMEL,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_GROWL, MOVE_EMBER, MOVE_BULLDOZE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LAVA_PLUME, MOVE_BULLDOZE, MOVE_FOCUS_ENERGY, MOVE_ROCK_SLIDE},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTH_POWER, MOVE_FLAMETHROWER, MOVE_ROCK_SLIDE, MOVE_YAWN},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_CAMERUPT,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_EARTH_POWER, MOVE_LAVA_PLUME, MOVE_YAWN},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_CAMERUPT,
            },
            },
        },
        {
            .family = SPECIES_POOCHYENA,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HOWL, MOVE_SAND_ATTACK, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_THUNDER_FANG, MOVE_ICE_FANG, MOVE_SNARL},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MIGHTYENA,
            },
            {
                .moves = {MOVE_CRUNCH, MOVE_SUCKER_PUNCH, MOVE_PLAY_ROUGH, MOVE_ICE_FANG},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MIGHTYENA,
            },
            {
                .moves = {MOVE_CRUNCH, MOVE_SUCKER_PUNCH, MOVE_PLAY_ROUGH, MOVE_FIRE_FANG},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MIGHTYENA,
            },
            },
        },
        {
            .family = SPECIES_HOUNDOUR,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_LEER, MOVE_HOWL, MOVE_SMOG},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRE_FANG, MOVE_BITE, MOVE_ROAR, MOVE_TAUNT},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_HOUNDOOM,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_DARK_PULSE, MOVE_NASTY_PLOT, MOVE_WILL_O_WISP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_HOUNDOOM,
            },
            {
                .moves = {MOVE_NASTY_PLOT, MOVE_FIRE_BLAST, MOVE_DARK_PULSE, MOVE_SLUDGE_BOMB},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_HOUNDOOM,
            },
            },
        },
        {
            .family = SPECIES_SANDILE,
            .bands = {
            {
                .moves = {MOVE_POWER_TRIP, MOVE_LEER, MOVE_SAND_ATTACK, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_DIG, MOVE_HONE_CLAWS, MOVE_ASSURANCE},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_STONE_EDGE, MOVE_TAUNT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KROKOROK,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_KNOCK_OFF, MOVE_STONE_EDGE, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_KROOKODILE,
            },
            },
        },
};

const struct BossRosterPool gCourtneyBossPool =
{
    .viableFamilies = sCourtneyViableFamilies,
    .aces = sCourtneyAces,
};

// - KKKK40 - Boss Roster - TEAM AQUA: MATT

// - Normal Pool
static const enum Species sMattViableFamilies[] =
{
    SPECIES_ZUBAT, // 1
    SPECIES_POOCHYENA, // 2
    SPECIES_CARVANHA, // 3
    SPECIES_CORPHISH, // 4
    SPECIES_TENTACOOL, // 5
    SPECIES_MURKROW, // 6
    SPECIES_WINGULL, // 7
    SPECIES_ABSOL, // 8
    SPECIES_GLIGAR, // 9
    SPECIES_STARLY, // 10
    SPECIES_SANDILE, // 11
    SPECIES_SCRAGGY, // 12
    SPECIES_VULLABY, // 13
    SPECIES_NOIBAT, // 14
    SPECIES_ROOKIDEE, // 15
    SPECIES_WATTREL, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sMattAces[] =
{
        {
            .family = SPECIES_POOCHYENA,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HOWL, MOVE_SAND_ATTACK, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_FIRE_FANG, MOVE_ICE_FANG, MOVE_SNARL},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MIGHTYENA,
            },
            {
                .moves = {MOVE_CRUNCH, MOVE_SUCKER_PUNCH, MOVE_PLAY_ROUGH, MOVE_ICE_FANG},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MIGHTYENA,
            },
            {
                .moves = {MOVE_CRUNCH, MOVE_SUCKER_PUNCH, MOVE_PLAY_ROUGH, MOVE_ICE_FANG},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MIGHTYENA,
            },
            },
        },
        {
            .family = SPECIES_ZUBAT,
            .bands = {
            {
                .moves = {MOVE_ABSORB, MOVE_SUPERSONIC, MOVE_ASTONISH, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_POISON_FANG, MOVE_CONFUSE_RAY, MOVE_BITE},
                .heldItem = ITEM_POISON_BARB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_GOLBAT,
            },
            {
                .moves = {MOVE_CROSS_POISON, MOVE_ACROBATICS, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROBAT,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_U_TURN, MOVE_TAUNT, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROBAT,
            },
            },
        },
        {
            .family = SPECIES_CARVANHA,
            .bands = {
            {
                .moves = {MOVE_AQUA_JET, MOVE_LEER, MOVE_BITE, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AQUA_JET, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_SCREECH},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SHARPEDO,
            },
            {
                .moves = {MOVE_PROTECT, MOVE_WATERFALL, MOVE_CRUNCH, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SHARPEDO,
            },
            },
        },
        {
            .family = SPECIES_VULLABY,
            .bands = {
            {
                .moves = {MOVE_GUST, MOVE_LEER, MOVE_KNOCK_OFF, MOVE_FURY_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PLUCK, MOVE_KNOCK_OFF, MOVE_TAUNT, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FOUL_PLAY, MOVE_KNOCK_OFF, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FOUL_PLAY, MOVE_DEFOG, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_MANDIBUZZ,
            },
            },
        },
};

const struct BossRosterPool gMattBossPool =
{
    .viableFamilies = sMattViableFamilies,
    .aces = sMattAces,
};

// - KKKK41 - Boss Roster - TEAM AQUA: SHELLY

// - Normal Pool
static const enum Species sShellyViableFamilies[] =
{
    SPECIES_CARVANHA, // 1
    SPECIES_POOCHYENA, // 2
    SPECIES_ZUBAT, // 3
    SPECIES_TENTACOOL, // 4
    SPECIES_MAGIKARP, // 5
    SPECIES_QWILFISH, // 6
    SPECIES_CORPHISH, // 7
    SPECIES_WAILMER, // 8
    SPECIES_ABSOL, // 9
    SPECIES_STUNKY, // 10
    SPECIES_FRILLISH, // 11
    SPECIES_SCRAGGY, // 12
    SPECIES_CLAUNCHER, // 13
    SPECIES_MAREANIE, // 14
    SPECIES_ARROKUDA, // 15
    SPECIES_DONDOZO, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sShellyAces[] =
{
        {
            .family = SPECIES_POOCHYENA,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HOWL, MOVE_SAND_ATTACK, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_THUNDER_FANG, MOVE_ICE_FANG, MOVE_SNARL},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MIGHTYENA,
            },
            {
                .moves = {MOVE_CRUNCH, MOVE_SUCKER_PUNCH, MOVE_PLAY_ROUGH, MOVE_TAUNT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MIGHTYENA,
            },
            {
                .moves = {MOVE_CRUNCH, MOVE_SUCKER_PUNCH, MOVE_PLAY_ROUGH, MOVE_SUPER_FANG},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MIGHTYENA,
            },
            },
        },
        {
            .family = SPECIES_CARVANHA,
            .bands = {
            {
                .moves = {MOVE_AQUA_JET, MOVE_LEER, MOVE_BITE, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AQUA_JET, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_SCREECH},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SHARPEDO,
            },
            {
                .moves = {MOVE_PROTECT, MOVE_WATERFALL, MOVE_CRUNCH, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SHARPEDO,
            },
            },
        },
        {
            .family = SPECIES_CORPHISH,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_HARDEN, MOVE_LEER, MOVE_KNOCK_OFF},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BUBBLE_BEAM, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CRAWDAUNT,
            },
            {
                .moves = {MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CRAWDAUNT,
            },
            },
        },
        {
            .family = SPECIES_MAREANIE,
            .bands = {
            {
                .moves = {MOVE_POISON_STING, MOVE_PECK, MOVE_BITE, MOVE_RECOVER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_VENOSHOCK, MOVE_BITE, MOVE_TOXIC, MOVE_RECOVER},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_HAZE, MOVE_TOXIC, MOVE_RECOVER},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_HAZE, MOVE_TOXIC, MOVE_RECOVER},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_TOXAPEX,
            },
            },
        },
};

const struct BossRosterPool gShellyBossPool =
{
    .viableFamilies = sShellyViableFamilies,
    .aces = sShellyAces,
};

// - KKKK43 - Boss Roster - STEVEN

// - Normal Pool
static const enum Species sStevenViableFamilies[] =
{
    SPECIES_SKARMORY, // 1
    SPECIES_BALTOY, // 2
    SPECIES_ARON, // 3
    SPECIES_LILEEP, // 4
    SPECIES_ANORITH, // 5
    SPECIES_BELDUM, // 6
    SPECIES_MAGNEMITE, // 7
    SPECIES_NOSEPASS, // 8
    SPECIES_SHIELDON, // 9
    SPECIES_MAWILE, // 10
    SPECIES_DRILBUR, // 11
    SPECIES_FERROSEED, // 12
    SPECIES_HONEDGE, // 13
    SPECIES_ROOKIDEE, // 14
    SPECIES_TINKATINK, // 15
    SPECIES_NACLI, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sStevenAces[] =
{
        {
            .family = SPECIES_BELDUM,
            .bands = {
            {
                .moves = {MOVE_TAKE_DOWN, MOVE_TACKLE, MOVE_METAL_CLAW, MOVE_CONFUSION},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BULLET_PUNCH, MOVE_ZEN_HEADBUTT, MOVE_METAL_CLAW, MOVE_BULLDOZE},
                .heldItem = ITEM_METAL_COAT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_METEOR_MASH, MOVE_ZEN_HEADBUTT, MOVE_BULLET_PUNCH, MOVE_EARTHQUAKE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_METANG,
            },
            {
                .moves = {MOVE_METEOR_MASH, MOVE_EARTHQUAKE, MOVE_ICE_PUNCH, MOVE_BULLET_PUNCH},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_METAGROSS,
            },
            },
        },
        {
            .family = SPECIES_ARON,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HARDEN, MOVE_METAL_CLAW, MOVE_ROCK_TOMB},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEADBUTT, MOVE_IRON_HEAD, MOVE_ROCK_SLIDE, MOVE_PROTECT},
                .heldItem = ITEM_HARD_STONE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEAVY_SLAM, MOVE_ROCK_SLIDE, MOVE_EARTHQUAKE, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_LAIRON,
            },
            {
                .moves = {MOVE_HEAD_SMASH, MOVE_HEAVY_SLAM, MOVE_EARTHQUAKE, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_AGGRON,
            },
            },
        },
        {
            .family = SPECIES_ROOKIDEE,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_LEER, MOVE_POWER_TRIP, MOVE_HONE_CLAWS},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PLUCK, MOVE_TAUNT, MOVE_SWAGGER, MOVE_ROOST},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRILL_PECK, MOVE_BODY_PRESS, MOVE_IRON_DEFENSE, MOVE_ROOST},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CORVISQUIRE,
            },
            {
                .moves = {MOVE_BODY_PRESS, MOVE_IRON_DEFENSE, MOVE_ROOST, MOVE_DEFOG},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CORVIKNIGHT,
            },
            },
        },
        {
            .family = SPECIES_GIMMIGHOUL,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_TACKLE, MOVE_NIGHT_SHADE, MOVE_CONFUSE_RAY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEX, MOVE_POWER_GEM, MOVE_THUNDER_WAVE, MOVE_RECOVER},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHADOW_BALL, MOVE_MAKE_IT_RAIN, MOVE_RECOVER, MOVE_NASTY_PLOT},
                .heldItem = ITEM_AIR_BALLOON,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GHOLDENGO,
            },
            {
                .moves = {MOVE_MAKE_IT_RAIN, MOVE_SHADOW_BALL, MOVE_TRICK, MOVE_NASTY_PLOT},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GHOLDENGO,
            },
            },
        },
};

const struct BossRosterPool gStevenBossPool =
{
    .viableFamilies = sStevenViableFamilies,
    .aces = sStevenAces,
};

// - KKKK66 - Boss Roster - GYM LEADER: ROARK

// - Normal Pool
static const enum Species sRoarkViableFamilies[] =
{
    SPECIES_GEODUDE, // 1
    SPECIES_ONIX, // 2
    SPECIES_CRANIDOS, // 3
    SPECIES_RHYHORN, // 4
    SPECIES_AERODACTYL, // 5
    SPECIES_LARVITAR, // 6
    SPECIES_NOSEPASS, // 7
    SPECIES_ARON, // 8
    SPECIES_ANORITH, // 9
    SPECIES_SHIELDON, // 10
    SPECIES_ROGGENROLA, // 11
    SPECIES_TIRTOUGA, // 12
    SPECIES_TYRUNT, // 13
    SPECIES_BINACLE, // 14
    SPECIES_ROLYCOLY, // 15
    SPECIES_NACLI, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sRoarkAces[] =
{
        {
            .family = SPECIES_CRANIDOS,
            .bands = {
            {
                .moves = {MOVE_HEADBUTT, MOVE_LEER, MOVE_FOCUS_ENERGY, MOVE_ROCK_SMASH},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_ASSURANCE, MOVE_ZEN_HEADBUTT, MOVE_SCARY_FACE},
                .heldItem = ITEM_HARD_STONE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_RAMPARDOS,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_CRUNCH, MOVE_FIRE_PUNCH, MOVE_ZEN_HEADBUTT},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_RAMPARDOS,
            },
            },
        },
        {
            .family = SPECIES_ONIX,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HARDEN, MOVE_ROCK_THROW, MOVE_SCREECH},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_TOMB, MOVE_DIG, MOVE_IRON_TAIL, MOVE_SCREECH},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_ROCK_SLIDE, MOVE_HEAVY_SLAM, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_STEELIX,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_EARTHQUAKE, MOVE_HEAVY_SLAM, MOVE_HEAD_SMASH},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_STEELIX,
            },
            },
        },
        {
            .family = SPECIES_GEODUDE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_DEFENSE_CURL, MOVE_ROCK_THROW, MOVE_MUD_SPORT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_TOMB, MOVE_MAGNITUDE, MOVE_ROLLOUT, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_HARD_STONE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_GRAVELER,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_STEALTH_ROCK, MOVE_EXPLOSION},
                .heldItem = ITEM_CUSTAP_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_GOLEM,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_EXPLOSION},
                .heldItem = ITEM_CUSTAP_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_GOLEM,
            },
            },
        },
        {
            .family = SPECIES_NACLI,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HARDEN, MOVE_ROCK_THROW, MOVE_MUD_SHOT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SALT_CURE, MOVE_HEADBUTT, MOVE_ROCK_POLISH, MOVE_RECOVER},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SALT_CURE, MOVE_RECOVER, MOVE_IRON_DEFENSE, MOVE_BODY_PRESS},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NACLSTACK,
            },
            {
                .moves = {MOVE_SALT_CURE, MOVE_RECOVER, MOVE_IRON_DEFENSE, MOVE_BODY_PRESS},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GARGANACL,
            },
            },
        },
};

const struct BossRosterPool gRoarkBossPool =
{
    .viableFamilies = sRoarkViableFamilies,
    .aces = sRoarkAces,
};

// - KKKK67 - Boss Roster - GYM LEADER: GARDENIA

// - Normal Pool
static const enum Species sGardeniaViableFamilies[] =
{
    SPECIES_TURTWIG, // 1
    SPECIES_CHERUBI, // 2
    SPECIES_ROSELIA, // 3
    SPECIES_BULBASAUR, // 4
    SPECIES_BELLSPROUT, // 5
    SPECIES_TANGELA, // 6
    SPECIES_CHIKORITA, // 7
    SPECIES_TREECKO, // 8
    SPECIES_SHROOMISH, // 9
    SPECIES_CACNEA, // 10
    SPECIES_SNIVY, // 11
    SPECIES_FOONGUS, // 12
    SPECIES_FERROSEED, // 13
    SPECIES_CHESPIN, // 14
    SPECIES_GROOKEY, // 15
    SPECIES_SPRIGATITO, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sGardeniaAces[] =
{
        {
            .family = SPECIES_ROSELIA,
            .bands = {
            {
                .moves = {MOVE_ABSORB, MOVE_GROWTH, MOVE_POISON_STING, MOVE_MAGICAL_LEAF},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_MEGA_DRAIN, MOVE_VENOSHOCK, MOVE_STUN_SPORE, MOVE_LEECH_SEED},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_SPIKES, MOVE_SLEEP_POWDER},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LEAF_STORM, MOVE_SLUDGE_BOMB, MOVE_SPIKES, MOVE_SLEEP_POWDER},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_ROSERADE,
            },
            },
        },
        {
            .family = SPECIES_TURTWIG,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_WITHDRAW, MOVE_ABSORB, MOVE_RAZOR_LEAF},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RAZOR_LEAF, MOVE_BITE, MOVE_CURSE, MOVE_SYNTHESIS},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GROTLE,
            },
            {
                .moves = {MOVE_WOOD_HAMMER, MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_SHELL_SMASH},
                .heldItem = ITEM_WHITE_HERB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_TORTERRA,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_WOOD_HAMMER, MOVE_HEADLONG_RUSH, MOVE_ROCK_BLAST},
                .heldItem = ITEM_LOADED_DICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_TORTERRA,
            },
            },
        },
        {
            .family = SPECIES_SHROOMISH,
            .bands = {
            {
                .moves = {MOVE_ABSORB, MOVE_TACKLE, MOVE_STUN_SPORE, MOVE_MEGA_DRAIN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BULLET_SEED, MOVE_MACH_PUNCH, MOVE_LEECH_SEED, MOVE_HEADBUTT},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_BRELOOM,
            },
            {
                .moves = {MOVE_SPORE, MOVE_BULLET_SEED, MOVE_MACH_PUNCH, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_LOADED_DICE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_BRELOOM,
            },
            {
                .moves = {MOVE_SPORE, MOVE_BULLET_SEED, MOVE_MACH_PUNCH, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_LOADED_DICE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_BRELOOM,
            },
            },
        },
        {
            .family = SPECIES_GROOKEY,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_GROWL, MOVE_BRANCH_POKE, MOVE_KNOCK_OFF},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RAZOR_LEAF, MOVE_KNOCK_OFF, MOVE_U_TURN, MOVE_TAUNT},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_THWACKEY,
            },
            {
                .moves = {MOVE_GRASSY_GLIDE, MOVE_WOOD_HAMMER, MOVE_KNOCK_OFF, MOVE_U_TURN},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_RILLABOOM,
            },
            {
                .moves = {MOVE_GRASSY_GLIDE, MOVE_WOOD_HAMMER, MOVE_KNOCK_OFF, MOVE_U_TURN},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_RILLABOOM,
            },
            },
        },
};

const struct BossRosterPool gGardeniaBossPool =
{
    .viableFamilies = sGardeniaViableFamilies,
    .aces = sGardeniaAces,
};

// - KKKK70 - Boss Roster - GYM LEADER: FANTINA

// - Normal Pool
static const enum Species sFantinaViableFamilies[] =
{
    SPECIES_DUSKULL, // 1
    SPECIES_GASTLY, // 2
    SPECIES_MISDREAVUS, // 3
    SPECIES_SHUPPET, // 4
    SPECIES_SABLEYE, // 5
    SPECIES_DRIFLOON, // 6
    SPECIES_SPIRITOMB, // 7
    SPECIES_ROTOM, // 8
    SPECIES_YAMASK, // 9
    SPECIES_LITWICK, // 10
    SPECIES_FRILLISH, // 11
    SPECIES_HONEDGE, // 12
    SPECIES_PHANTUMP, // 13
    SPECIES_MIMIKYU, // 14
    SPECIES_DREEPY, // 15
    SPECIES_FUECOCO, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sFantinaAces[] =
{
        {
            .family = SPECIES_MISDREAVUS,
            .bands = {
            {
                .moves = {MOVE_GROWL, MOVE_ASTONISH, MOVE_CONFUSE_RAY, MOVE_PSYBEAM},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEX, MOVE_MAGICAL_LEAF, MOVE_CONFUSE_RAY, MOVE_WILL_O_WISP},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHADOW_BALL, MOVE_MYSTICAL_FIRE, MOVE_NASTY_PLOT, MOVE_DAZZLING_GLEAM},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NASTY_PLOT, MOVE_SHADOW_BALL, MOVE_DAZZLING_GLEAM, MOVE_MYSTICAL_FIRE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MISMAGIUS,
            },
            },
        },
        {
            .family = SPECIES_GASTLY,
            .bands = {
            {
                .moves = {MOVE_LICK, MOVE_HYPNOSIS, MOVE_CONFUSE_RAY, MOVE_NIGHT_SHADE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEX, MOVE_SLUDGE, MOVE_WILL_O_WISP, MOVE_CONFUSE_RAY},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HAUNTER,
            },
            {
                .moves = {MOVE_SHADOW_BALL, MOVE_SLUDGE_WAVE, MOVE_FOCUS_BLAST, MOVE_NASTY_PLOT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GENGAR,
            },
            {
                .moves = {MOVE_NASTY_PLOT, MOVE_SHADOW_BALL, MOVE_SLUDGE_WAVE, MOVE_FOCUS_BLAST},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GENGAR,
            },
            },
        },
        {
            .family = SPECIES_DUSKULL,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_LEER, MOVE_DISABLE, MOVE_SHADOW_SNEAK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NIGHT_SHADE, MOVE_CONFUSE_RAY, MOVE_WILL_O_WISP, MOVE_SHADOW_SNEAK},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_DUSCLOPS,
            },
            {
                .moves = {MOVE_NIGHT_SHADE, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT, MOVE_SHADOW_PUNCH},
                .heldItem = ITEM_EVIOLITE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_DUSKNOIR,
            },
            {
                .moves = {MOVE_POLTERGEIST, MOVE_EARTHQUAKE, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_DUSKNOIR,
            },
            },
        },
        {
            .family = SPECIES_DREEPY,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_QUICK_ATTACK, MOVE_INFESTATION, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_QUICK_ATTACK, MOVE_HEX, MOVE_DRAGON_BREATH, MOVE_U_TURN},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DARTS, MOVE_PHANTOM_FORCE, MOVE_U_TURN, MOVE_WILL_O_WISP},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_DRAKLOAK,
            },
            {
                .moves = {MOVE_SHADOW_BALL, MOVE_DRACO_METEOR, MOVE_FLAMETHROWER, MOVE_U_TURN},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_DRAGAPULT,
            },
            },
        },
};

const struct BossRosterPool gFantinaBossPool =
{
    .viableFamilies = sFantinaViableFamilies,
    .aces = sFantinaAces,
};

// - KKKK68 - Boss Roster - GYM LEADER: MAYLENE

// - Normal Pool
static const enum Species sMayleneViableFamilies[] =
{
    SPECIES_MEDITITE, // 1
    SPECIES_MACHOP, // 2
    SPECIES_LUCARIO, // 3
    SPECIES_MANKEY, // 4
    SPECIES_HERACROSS, // 5
    SPECIES_MAKUHITA, // 6
    SPECIES_SHROOMISH, // 7
    SPECIES_ARON, // 8
    SPECIES_CROAGUNK, // 9
    SPECIES_TIMBURR, // 10
    SPECIES_SCRAGGY, // 11
    SPECIES_PAWNIARD, // 12
    SPECIES_HONEDGE, // 13
    SPECIES_PANCHAM, // 14
    SPECIES_HAWLUCHA, // 15
    SPECIES_TINKATINK, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sMayleneAces[] =
{
        {
            .family = SPECIES_LUCARIO,
            .bands = {
            {
                .moves = {MOVE_QUICK_ATTACK, MOVE_DETECT, MOVE_METAL_CLAW, MOVE_FORCE_PALM},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FORCE_PALM, MOVE_METAL_CLAW, MOVE_BONE_RUSH, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_METEOR_MASH, MOVE_EXTREME_SPEED, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_CLOSE_COMBAT, MOVE_METEOR_MASH, MOVE_EXTREME_SPEED},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_MEDITITE,
            .bands = {
            {
                .moves = {MOVE_BIDE, MOVE_MEDITATE, MOVE_CONFUSION, MOVE_DETECT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FORCE_PALM, MOVE_CONFUSION, MOVE_FEINT, MOVE_BULK_UP},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HIGH_JUMP_KICK, MOVE_ZEN_HEADBUTT, MOVE_ICE_PUNCH, MOVE_FAKE_OUT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_ZEN_HEADBUTT, MOVE_ICE_PUNCH, MOVE_BULLET_PUNCH},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MEDICHAM,
            },
            },
        },
        {
            .family = SPECIES_MACHOP,
            .bands = {
            {
                .moves = {MOVE_LOW_KICK, MOVE_LEER, MOVE_FOCUS_ENERGY, MOVE_KARATE_CHOP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_REVENGE, MOVE_KNOCK_OFF, MOVE_ROCK_TOMB, MOVE_BULK_UP},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MACHOKE,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_FACADE},
                .heldItem = ITEM_FLAME_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MACHAMP,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_FACADE, MOVE_BULLET_PUNCH},
                .heldItem = ITEM_FLAME_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MACHAMP,
            },
            },
        },
        {
            .family = SPECIES_PAWNIARD,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_LEER, MOVE_FURY_CUTTER, MOVE_METAL_CLAW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_METAL_CLAW, MOVE_ASSURANCE, MOVE_NIGHT_SLASH, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BISHARP,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_IRON_HEAD, MOVE_KNOCK_OFF, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_KINGAMBIT,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_KOWTOW_CLEAVE, MOVE_SUCKER_PUNCH, MOVE_IRON_HEAD},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_KINGAMBIT,
            },
            },
        },
};

const struct BossRosterPool gMayleneBossPool =
{
    .viableFamilies = sMayleneViableFamilies,
    .aces = sMayleneAces,
};

// - KKKK69 - Boss Roster - GYM LEADER: CRASHER WAKE

// - Normal Pool
static const enum Species sWakeViableFamilies[] =
{
    SPECIES_MAGIKARP, // 1
    SPECIES_WOOPER, // 2
    SPECIES_BUIZEL, // 3
    SPECIES_STARYU, // 4
    SPECIES_TENTACOOL, // 5
    SPECIES_TOTODILE, // 6
    SPECIES_CARVANHA, // 7
    SPECIES_CORPHISH, // 8
    SPECIES_MUDKIP, // 9
    SPECIES_SHELLOS, // 10
    SPECIES_FRILLISH, // 11
    SPECIES_OSHAWOTT, // 12
    SPECIES_FROAKIE, // 13
    SPECIES_CLAUNCHER, // 14
    SPECIES_ARROKUDA, // 15
    SPECIES_QUAXLY, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sWakeAces[] =
{
        {
            .family = SPECIES_BUIZEL,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_GROWL, MOVE_QUICK_ATTACK, MOVE_AQUA_JET},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AQUA_JET, MOVE_ICE_FANG, MOVE_CRUNCH, MOVE_BULK_UP},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WAVE_CRASH, MOVE_ICE_SPINNER, MOVE_CRUNCH, MOVE_FLIP_TURN},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_FLOATZEL,
            },
            {
                .moves = {MOVE_WAVE_CRASH, MOVE_ICE_SPINNER, MOVE_LIQUIDATION, MOVE_AQUA_JET},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_FLOATZEL,
            },
            },
        },
        {
            .family = SPECIES_MAGIKARP,
            .bands = {
            {
                .moves = {MOVE_SPLASH, MOVE_TACKLE, MOVE_FLAIL, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATERFALL, MOVE_BITE, MOVE_ICE_FANG, MOVE_DRAGON_DANCE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GYARADOS,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_ICE_FANG},
                .heldItem = ITEM_LUM_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GYARADOS,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_ICE_FANG},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GYARADOS,
            },
            },
        },
        {
            .family = SPECIES_WOOPER,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_TAIL_WHIP, MOVE_MUD_SHOT, MOVE_HAZE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_MUD_SHOT, MOVE_WATER_PULSE, MOVE_YAWN, MOVE_RECOVER},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_QUAGSIRE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_LIQUIDATION, MOVE_TOXIC, MOVE_RECOVER},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_QUAGSIRE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_TOXIC, MOVE_RECOVER, MOVE_SPIKES},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_QUAGSIRE,
            },
            },
        },
        {
            .family = SPECIES_ARROKUDA,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_AQUA_JET, MOVE_BITE, MOVE_FURY_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AQUA_JET, MOVE_DIVE, MOVE_BITE, MOVE_AGILITY},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_CLOSE_COMBAT, MOVE_FLIP_TURN},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BARRASKEWDA,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_CLOSE_COMBAT, MOVE_PSYCHIC_FANGS, MOVE_FLIP_TURN},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BARRASKEWDA,
            },
            },
        },
};

const struct BossRosterPool gWakeBossPool =
{
    .viableFamilies = sWakeViableFamilies,
    .aces = sWakeAces,
};

// - KKKK71 - Boss Roster - GYM LEADER: BYRON

// - Normal Pool
static const enum Species sByronViableFamilies[] =
{
    SPECIES_MAGNEMITE, // 1
    SPECIES_ONIX, // 2
    SPECIES_SHIELDON, // 3
    SPECIES_SKARMORY, // 4
    SPECIES_PINECO, // 5
    SPECIES_ARON, // 6
    SPECIES_BELDUM, // 7
    SPECIES_NOSEPASS, // 8
    SPECIES_BRONZOR, // 9
    SPECIES_LUCARIO, // 10
    SPECIES_FERROSEED, // 11
    SPECIES_KLINK, // 12
    SPECIES_HONEDGE, // 13
    SPECIES_CUFANT, // 14
    SPECIES_ROOKIDEE, // 15
    SPECIES_TINKATINK, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sByronAces[] =
{
        {
            .family = SPECIES_SHIELDON,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_PROTECT, MOVE_TAUNT, MOVE_METAL_SOUND},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_TOMB, MOVE_IRON_DEFENSE, MOVE_TAKE_DOWN, MOVE_TAUNT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_BODY_PRESS, MOVE_IRON_DEFENSE, MOVE_METAL_BURST},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BASTIODON,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_BODY_PRESS, MOVE_IRON_DEFENSE, MOVE_FOUL_PLAY},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BASTIODON,
            },
            },
        },
        {
            .family = SPECIES_ONIX,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HARDEN, MOVE_ROCK_THROW, MOVE_SCREECH},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_TOMB, MOVE_DIG, MOVE_IRON_TAIL, MOVE_SCREECH},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_HEAVY_SLAM, MOVE_STEALTH_ROCK, MOVE_CURSE},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_STEELIX,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_EARTHQUAKE, MOVE_HEAVY_SLAM, MOVE_BODY_PRESS},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_STEELIX,
            },
            },
        },
        {
            .family = SPECIES_MAGNEMITE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_SUPERSONIC, MOVE_THUNDER_SHOCK, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SPARK, MOVE_MAGNET_BOMB, MOVE_SONIC_BOOM, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MAGNETON,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_BODY_PRESS},
                .heldItem = ITEM_AIR_BALLOON,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MAGNEZONE,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_BODY_PRESS},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MAGNEZONE,
            },
            },
        },
        {
            .family = SPECIES_FERROSEED,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HARDEN, MOVE_METAL_CLAW, MOVE_PIN_MISSILE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GYRO_BALL, MOVE_SEED_BOMB, MOVE_LEECH_SEED, MOVE_SPIKES},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SPIKES, MOVE_LEECH_SEED, MOVE_POWER_WHIP, MOVE_KNOCK_OFF},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SPIKES, MOVE_LEECH_SEED, MOVE_POWER_WHIP, MOVE_KNOCK_OFF},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_FERROTHORN,
            },
            },
        },
};

const struct BossRosterPool gByronBossPool =
{
    .viableFamilies = sByronViableFamilies,
    .aces = sByronAces,
};

// - KKKK72 - Boss Roster - GYM LEADER: CANDICE

// - Normal Pool
static const enum Species sCandiceViableFamilies[] =
{
    SPECIES_SWINUB, // 1
    SPECIES_SNOVER, // 2
    SPECIES_SEEL, // 3
    SPECIES_SHELLDER, // 4
    SPECIES_LAPRAS, // 5
    SPECIES_JYNX, // 6
    SPECIES_DELIBIRD, // 7
    SPECIES_SPHEAL, // 8
    SPECIES_ROTOM, // 9
    SPECIES_BRONZOR, // 10
    SPECIES_VANILLITE, // 11
    SPECIES_CRYOGONAL, // 12
    SPECIES_AMAURA, // 13
    SPECIES_EISCUE, // 14
    SPECIES_CETODDLE, // 15
    SPECIES_FRIGIBAX, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sCandiceAces[] =
{
        {
            .family = SPECIES_SNORUNT,
            .bands = {
            {
                .moves = {MOVE_POWDER_SNOW, MOVE_ASTONISH, MOVE_BITE, MOVE_PROTECT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICY_WIND, MOVE_HEX, MOVE_CONFUSE_RAY, MOVE_WILL_O_WISP},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SPIKES, MOVE_TAUNT, MOVE_ICE_BEAM, MOVE_DESTINY_BOND},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SPIKES, MOVE_TAUNT, MOVE_TRIPLE_AXEL, MOVE_DESTINY_BOND},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_FROSLASS,
            },
            },
        },
        {
            .family = SPECIES_SNOVER,
            .bands = {
            {
                .moves = {MOVE_POWDER_SNOW, MOVE_LEER, MOVE_LEAFAGE, MOVE_ICE_SHARD},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RAZOR_LEAF, MOVE_ICY_WIND, MOVE_ICE_SHARD, MOVE_MIST},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AURORA_VEIL, MOVE_BLIZZARD, MOVE_GIGA_DRAIN, MOVE_EARTH_POWER},
                .heldItem = ITEM_LIGHT_CLAY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AURORA_VEIL, MOVE_BLIZZARD, MOVE_WOOD_HAMMER, MOVE_ICE_SHARD},
                .heldItem = ITEM_LIGHT_CLAY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ABOMASNOW,
            },
            },
        },
        {
            .family = SPECIES_SWINUB,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_MUD_SLAP, MOVE_POWDER_SNOW, MOVE_ICE_SHARD},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_FANG, MOVE_BULLDOZE, MOVE_ICE_SHARD, MOVE_ANCIENT_POWER},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_PILOSWINE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_ICICLE_CRASH, MOVE_ICE_SHARD, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MAMOSWINE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_ICICLE_CRASH, MOVE_ICE_SHARD, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MAMOSWINE,
            },
            },
        },
        {
            .family = SPECIES_CETODDLE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_POWDER_SNOW, MOVE_ECHOED_VOICE, MOVE_ICE_SHARD},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_SHARD, MOVE_TAKE_DOWN, MOVE_BODY_SLAM, MOVE_AMNESIA},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BELLY_DRUM, MOVE_ICE_SPINNER, MOVE_EARTHQUAKE, MOVE_ICE_SHARD},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BELLY_DRUM, MOVE_ICE_SPINNER, MOVE_EARTHQUAKE, MOVE_ICE_SHARD},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CETITAN,
            },
            },
        },
};

const struct BossRosterPool gCandiceBossPool =
{
    .viableFamilies = sCandiceViableFamilies,
    .aces = sCandiceAces,
};

// - KKKK73 - Boss Roster - GYM LEADER: VOLKNER

// - Normal Pool
static const enum Species sVolknerViableFamilies[] =
{
    SPECIES_SHINX, // 1
    SPECIES_ELECTABUZZ, // 2
    SPECIES_MAGNEMITE, // 3
    SPECIES_VOLTORB, // 4
    SPECIES_CHINCHOU, // 5
    SPECIES_MAREEP, // 6
    SPECIES_ELECTRIKE, // 7
    SPECIES_PLUSLE, // 8
    SPECIES_MINUN, // 9
    SPECIES_PACHIRISU, // 10
    SPECIES_BLITZLE, // 11
    SPECIES_JOLTIK, // 12
    SPECIES_HELIOPTILE, // 13
    SPECIES_TOGEDEMARU, // 14
    SPECIES_PAWMI, // 15
    SPECIES_WATTREL, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sVolknerAces[] =
{
        {
            .family = SPECIES_ELECTABUZZ,
            .bands = {
            {
                .moves = {MOVE_QUICK_ATTACK, MOVE_THUNDER_SHOCK, MOVE_LEER, MOVE_LOW_KICK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_THUNDER_PUNCH, MOVE_LOW_KICK, MOVE_SWIFT, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SUPERCELL_SLAM, MOVE_ICE_PUNCH, MOVE_FIRE_PUNCH, MOVE_EARTHQUAKE},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ELECTIVIRE,
            },
            {
                .moves = {MOVE_SUPERCELL_SLAM, MOVE_ICE_PUNCH, MOVE_EARTHQUAKE, MOVE_KNOCK_OFF},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ELECTIVIRE,
            },
            },
        },
        {
            .family = SPECIES_SHINX,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_LEER, MOVE_THUNDER_SHOCK, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SPARK, MOVE_BITE, MOVE_THUNDER_WAVE, MOVE_SCARY_FACE},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_LUXIO,
            },
            {
                .moves = {MOVE_WILD_CHARGE, MOVE_FACADE, MOVE_CRUNCH, MOVE_ICE_FANG},
                .heldItem = ITEM_FLAME_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_LUXRAY,
            },
            {
                .moves = {MOVE_FACADE, MOVE_WILD_CHARGE, MOVE_SUPERPOWER, MOVE_CRUNCH},
                .heldItem = ITEM_FLAME_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_LUXRAY,
            },
            },
        },
        {
            .family = SPECIES_EEVEE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_TAIL_WHIP, MOVE_QUICK_ATTACK, MOVE_SAND_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_BITE, MOVE_QUICK_ATTACK, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_JOLTEON,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_SHADOW_BALL, MOVE_ALLURING_VOICE},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_JOLTEON,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_SHADOW_BALL, MOVE_CALM_MIND},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_JOLTEON,
            },
            },
        },
        {
            .family = SPECIES_JOLTIK,
            .bands = {
            {
                .moves = {MOVE_ABSORB, MOVE_FURY_CUTTER, MOVE_ELECTROWEB, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BUG_BITE, MOVE_ELECTROWEB, MOVE_ELECTRO_BALL, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STICKY_WEB, MOVE_THUNDER, MOVE_BUG_BUZZ, MOVE_ENERGY_BALL},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STICKY_WEB, MOVE_THUNDER, MOVE_BUG_BUZZ, MOVE_ENERGY_BALL},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GALVANTULA,
            },
            },
        },
};

const struct BossRosterPool gVolknerBossPool =
{
    .viableFamilies = sVolknerViableFamilies,
    .aces = sVolknerAces,
};

// - KKKK74 - Boss Roster - ELITE FOUR: AARON

// - Normal Pool
static const enum Species sAaronViableFamilies[] =
{
    SPECIES_COMBEE, // 1
    SPECIES_HERACROSS, // 2
    SPECIES_YANMA, // 3
    SPECIES_SKORUPI, // 4
    SPECIES_VENONAT, // 5
    SPECIES_PINSIR, // 6
    SPECIES_WEEDLE, // 7
    SPECIES_SPINARAK, // 8
    SPECIES_KRICKETOT, // 9
    SPECIES_VENIPEDE, // 10
    SPECIES_JOLTIK, // 11
    SPECIES_SEWADDLE, // 12
    SPECIES_CUTIEFLY, // 13
    SPECIES_GRUBBIN, // 14
    SPECIES_SIZZLIPEDE, // 15
    SPECIES_NYMBLE, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sAaronAces[] =
{
        {
            .family = SPECIES_SKORUPI,
            .bands = {
            {
                .moves = {MOVE_BITE, MOVE_POISON_STING, MOVE_LEER, MOVE_BUG_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_KNOCK_OFF, MOVE_VENOSHOCK, MOVE_PIN_MISSILE, MOVE_HONE_CLAWS},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NIGHT_SLASH, MOVE_CROSS_POISON, MOVE_BUG_BITE, MOVE_TOXIC_SPIKES},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_CROSS_POISON, MOVE_KNOCK_OFF, MOVE_EARTHQUAKE},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_DRAPION,
            },
            },
        },
        {
            .family = SPECIES_YANMA,
            .bands = {
            {
                .moves = {MOVE_QUICK_ATTACK, MOVE_TACKLE, MOVE_FORESIGHT, MOVE_DOUBLE_TEAM},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SONIC_BOOM, MOVE_BUG_BITE, MOVE_AIR_CUTTER, MOVE_DETECT},
                .heldItem = ITEM_SILVER_POWDER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BUG_BUZZ, MOVE_AIR_SLASH, MOVE_ANCIENT_POWER, MOVE_PROTECT},
                .heldItem = ITEM_WISE_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_YANMEGA,
            },
            {
                .moves = {MOVE_BUG_BUZZ, MOVE_AIR_SLASH, MOVE_GIGA_DRAIN, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_YANMEGA,
            },
            },
        },
        {
            .family = SPECIES_LARVESTA,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_STRING_SHOT, MOVE_STRUGGLE_BUG, MOVE_TAKE_DOWN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_CHARGE, MOVE_BUG_BITE, MOVE_WILL_O_WISP, MOVE_PROTECT},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIERY_DANCE, MOVE_BUG_BUZZ, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_QUIVER_DANCE, MOVE_FIERY_DANCE, MOVE_BUG_BUZZ, MOVE_GIGA_DRAIN},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_VOLCARONA,
            },
            },
        },
        {
            .family = SPECIES_WIMPOD,
            .bands = {
            {
                .moves = {MOVE_STRUGGLE_BUG, MOVE_SAND_ATTACK, MOVE_DEFENSE_CURL, MOVE_AQUA_JET},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRST_IMPRESSION, MOVE_RAZOR_SHELL, MOVE_BUG_BITE, MOVE_SPIKES},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRST_IMPRESSION, MOVE_LIQUIDATION, MOVE_LEECH_LIFE, MOVE_AQUA_JET},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GOLISOPOD,
            },
            {
                .moves = {MOVE_FIRST_IMPRESSION, MOVE_LIQUIDATION, MOVE_LEECH_LIFE, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GOLISOPOD,
            },
            },
        },
};

const struct BossRosterPool gAaronBossPool =
{
    .viableFamilies = sAaronViableFamilies,
    .aces = sAaronAces,
};

// - KKKK75 - Boss Roster - ELITE FOUR: BERTHA

// - Normal Pool
static const enum Species sBerthaViableFamilies[] =
{
    SPECIES_BARBOACH, // 1
    SPECIES_GLIGAR, // 2
    SPECIES_GEODUDE, // 3
    SPECIES_HIPPOPOTAS, // 4
    SPECIES_RHYHORN, // 5
    SPECIES_DIGLETT, // 6
    SPECIES_SANDSHREW, // 7
    SPECIES_PHANPY, // 8
    SPECIES_TRAPINCH, // 9
    SPECIES_BALTOY, // 10
    SPECIES_SANDILE, // 11
    SPECIES_GOLETT, // 12
    SPECIES_TYMPOLE, // 13
    SPECIES_MUDBRAY, // 14
    SPECIES_SILICOBRA, // 15
    SPECIES_TOEDSCOOL, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sBerthaAces[] =
{
        {
            .family = SPECIES_RHYHORN,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_TAIL_WHIP, MOVE_SMACK_DOWN, MOVE_BULLDOZE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STOMP, MOVE_ROCK_BLAST, MOVE_BULLDOZE, MOVE_SCARY_FACE},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_RHYDON,
            },
            {
                .moves = {MOVE_DRILL_RUN, MOVE_ROCK_BLAST, MOVE_HAMMER_ARM, MOVE_FIRE_PUNCH},
                .heldItem = ITEM_PASSHO_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_RHYPERIOR,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_MEGAHORN, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_WEAKNESS_POLICY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_RHYPERIOR,
            },
            },
        },
        {
            .family = SPECIES_HIPPOPOTAS,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_SAND_ATTACK, MOVE_BITE, MOVE_YAWN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DIG, MOVE_CRUNCH, MOVE_TAKE_DOWN, MOVE_YAWN},
                .heldItem = ITEM_SMOOTH_ROCK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_SLACK_OFF, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HIPPOWDON,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_SLACK_OFF, MOVE_WHIRLWIND, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HIPPOWDON,
            },
            },
        },
        {
            .family = SPECIES_DRILBUR,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_MUD_SLAP, MOVE_RAPID_SPIN, MOVE_METAL_CLAW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BULLDOZE, MOVE_ROCK_SLIDE, MOVE_RAPID_SPIN, MOVE_HONE_CLAWS},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRILL_RUN, MOVE_IRON_HEAD, MOVE_ROCK_SLIDE, MOVE_RAPID_SPIN},
                .heldItem = ITEM_AIR_BALLOON,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_EXCADRILL,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_IRON_HEAD, MOVE_ROCK_SLIDE, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_EXCADRILL,
            },
            },
        },
        {
            .family = SPECIES_MUDBRAY,
            .bands = {
            {
                .moves = {MOVE_MUD_SLAP, MOVE_ROCK_SMASH, MOVE_DOUBLE_KICK, MOVE_PROTECT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BULLDOZE, MOVE_HEAVY_SLAM, MOVE_COUNTER, MOVE_IRON_DEFENSE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HIGH_HORSEPOWER, MOVE_HEAVY_SLAM, MOVE_BODY_PRESS, MOVE_REST},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_MUDSDALE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_BODY_PRESS, MOVE_HEAVY_SLAM, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_MUDSDALE,
            },
            },
        },
};

const struct BossRosterPool gBerthaBossPool =
{
    .viableFamilies = sBerthaViableFamilies,
    .aces = sBerthaAces,
};

// - KKKK76 - Boss Roster - ELITE FOUR: FLINT

// - Normal Pool
static const enum Species sFlintViableFamilies[] =
{
    SPECIES_HOUNDOUR, // 1
    SPECIES_PONYTA, // 2
    SPECIES_CHIMCHAR, // 3
    SPECIES_MAGMAR, // 4
    SPECIES_GROWLITHE, // 5
    SPECIES_VULPIX, // 6
    SPECIES_SLUGMA, // 7
    SPECIES_NUMEL, // 8
    SPECIES_TORKOAL, // 9
    SPECIES_DARUMAKA, // 10
    SPECIES_LITWICK, // 11
    SPECIES_FLETCHLING, // 12
    SPECIES_LITLEO, // 13
    SPECIES_SALANDIT, // 14
    SPECIES_SIZZLIPEDE, // 15
    SPECIES_FUECOCO, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sFlintAces[] =
{
        {
            .family = SPECIES_MAGMAR,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_SMOG, MOVE_SMOKESCREEN, MOVE_CLEAR_SMOG},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_WHEEL, MOVE_CONFUSE_RAY, MOVE_CLEAR_SMOG, MOVE_FIRE_SPIN},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRE_PUNCH, MOVE_LAVA_PLUME, MOVE_THUNDERBOLT, MOVE_CONFUSE_RAY},
                .heldItem = ITEM_WISE_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MAGMORTAR,
            },
            {
                .moves = {MOVE_FIRE_BLAST, MOVE_THUNDERBOLT, MOVE_FOCUS_BLAST, MOVE_WILL_O_WISP},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_MAGMORTAR,
            },
            },
        },
        {
            .family = SPECIES_CHIMCHAR,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_EMBER, MOVE_MACH_PUNCH, MOVE_TAUNT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_WHEEL, MOVE_MACH_PUNCH, MOVE_THUNDER_PUNCH, MOVE_FURY_SWIPES},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRE_PUNCH, MOVE_MACH_PUNCH, MOVE_THUNDER_PUNCH, MOVE_U_TURN},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MONFERNO,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_CLOSE_COMBAT, MOVE_MACH_PUNCH, MOVE_U_TURN},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_INFERNAPE,
            },
            },
        },
        {
            .family = SPECIES_FUECOCO,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_EMBER, MOVE_YAWN, MOVE_ROUND},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_INCINERATE, MOVE_SNARL, MOVE_DISARMING_VOICE, MOVE_SLACK_OFF},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_TORCH_SONG, MOVE_HEX, MOVE_WILL_O_WISP, MOVE_SLACK_OFF},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROCALOR,
            },
            {
                .moves = {MOVE_TORCH_SONG, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_SLACK_OFF},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SKELEDIRGE,
            },
            },
        },
        {
            .family = SPECIES_LITWICK,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_ASTONISH, MOVE_SMOG, MOVE_CONFUSE_RAY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_BURST, MOVE_HEX, MOVE_WILL_O_WISP, MOVE_NIGHT_SHADE},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_SHADOW_BALL, MOVE_ENERGY_BALL, MOVE_WILL_O_WISP},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_LAMPENT,
            },
            {
                .moves = {MOVE_FIRE_BLAST, MOVE_SHADOW_BALL, MOVE_ENERGY_BALL, MOVE_TRICK},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CHANDELURE,
            },
            },
        },
};

const struct BossRosterPool gFlintBossPool =
{
    .viableFamilies = sFlintViableFamilies,
    .aces = sFlintAces,
};

// - KKKK77 - Boss Roster - ELITE FOUR: LUCIAN

// - Normal Pool
static const enum Species sLucianViableFamilies[] =
{
    SPECIES_MR_MIME, // 1
    SPECIES_BRONZOR, // 2
    SPECIES_ABRA, // 3
    SPECIES_DROWZEE, // 4
    SPECIES_NATU, // 5
    SPECIES_GIRAFARIG, // 6
    SPECIES_SPOINK, // 7
    SPECIES_MEDITITE, // 8
    SPECIES_CHIMECHO, // 9
    SPECIES_MUNNA, // 10
    SPECIES_GOTHITA, // 11
    SPECIES_SOLOSIS, // 12
    SPECIES_ESPURR, // 13
    SPECIES_ORANGURU, // 14
    SPECIES_HATENNA, // 15
    SPECIES_FLITTLE, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sLucianAces[] =
{
        {
            .family = SPECIES_RALTS,
            .bands = {
            {
                .moves = {MOVE_CONFUSION, MOVE_DISARMING_VOICE, MOVE_GROWL, MOVE_TELEPORT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYBEAM, MOVE_AERIAL_ACE, MOVE_BRICK_BREAK, MOVE_CALM_MIND},
                .heldItem = ITEM_TWISTED_SPOON,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYCHO_CUT, MOVE_NIGHT_SLASH, MOVE_BRICK_BREAK, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_MUSCLE_BAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_GALLADE,
            },
            {
                .moves = {MOVE_SACRED_SWORD, MOVE_PSYCHO_CUT, MOVE_LEAF_BLADE, MOVE_AGILITY},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_GALLADE,
            },
            },
        },
        {
            .family = SPECIES_BRONZOR,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_CONFUSION, MOVE_HYPNOSIS, MOVE_CONFUSE_RAY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GYRO_BALL, MOVE_PSYSHOCK, MOVE_REFLECT, MOVE_LIGHT_SCREEN},
                .heldItem = ITEM_LIGHT_CLAY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GYRO_BALL, MOVE_PSYCHIC, MOVE_STEALTH_ROCK, MOVE_IRON_DEFENSE},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BRONZONG,
            },
            {
                .moves = {MOVE_HEAVY_SLAM, MOVE_BODY_PRESS, MOVE_IRON_DEFENSE, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BRONZONG,
            },
            },
        },
        {
            .family = SPECIES_HATENNA,
            .bands = {
            {
                .moves = {MOVE_CONFUSION, MOVE_DISARMING_VOICE, MOVE_LIFE_DEW, MOVE_BRUTAL_SWING},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYBEAM, MOVE_DRAINING_KISS, MOVE_CALM_MIND, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_DAZZLING_GLEAM, MOVE_MYSTICAL_FIRE, MOVE_CALM_MIND},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_HATTREM,
            },
            {
                .moves = {MOVE_CALM_MIND, MOVE_PSYSHOCK, MOVE_DRAINING_KISS, MOVE_MYSTICAL_FIRE},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_HATTERENE,
            },
            },
        },
        {
            .family = SPECIES_SOLOSIS,
            .bands = {
            {
                .moves = {MOVE_CONFUSION, MOVE_PROTECT, MOVE_ENDEAVOR, MOVE_CHARM},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYSHOCK, MOVE_RECOVER, MOVE_LIGHT_SCREEN, MOVE_SNATCH},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_FOCUS_BLAST, MOVE_RECOVER, MOVE_CALM_MIND},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_DUOSION,
            },
            {
                .moves = {MOVE_CALM_MIND, MOVE_PSYSHOCK, MOVE_FOCUS_BLAST, MOVE_RECOVER},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_REUNICLUS,
            },
            },
        },
};

const struct BossRosterPool gLucianBossPool =
{
    .viableFamilies = sLucianViableFamilies,
    .aces = sLucianAces,
};

// - KKKK78 - Boss Roster - CHAMPION: CYNTHIA

// - Normal Pool
static const enum Species sCynthiaViableFamilies[] =
{
    SPECIES_SPIRITOMB, // 1
    SPECIES_ROSELIA, // 2
    SPECIES_TOGETIC, // 3
    SPECIES_LUCARIO, // 4
    SPECIES_FEEBAS, // 5
    SPECIES_GIBLE, // 6
    SPECIES_DRATINI, // 7
    SPECIES_GASTLY, // 8
    SPECIES_LARVITAR, // 9
    SPECIES_DEINO, // 10
    SPECIES_AXEW, // 11
    SPECIES_HONEDGE, // 12
    SPECIES_JANGMO_O, // 13
    SPECIES_MIMIKYU, // 14
    SPECIES_DREEPY, // 15
    SPECIES_FRIGIBAX, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sCynthiaAces[] =
{
        {
            .family = SPECIES_GIBLE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_SAND_ATTACK, MOVE_DRAGON_RAGE, MOVE_SAND_TOMB},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_CLAW, MOVE_BULLDOZE, MOVE_TAKE_DOWN, MOVE_SANDSTORM},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_DRAGON_CLAW, MOVE_FIRE_FANG, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_GABITE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_SCALE_SHOT, MOVE_FIRE_FANG, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_LOADED_DICE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_GARCHOMP,
            },
            },
        },
        {
            .family = SPECIES_SPIRITOMB,
            .bands = {
            {
                .moves = {MOVE_NIGHT_SHADE, MOVE_CONFUSE_RAY, MOVE_SHADOW_SNEAK, MOVE_SPITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PAYBACK, MOVE_HEX, MOVE_NASTY_PLOT, MOVE_WILL_O_WISP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SUCKER_PUNCH, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FOUL_PLAY, MOVE_SUCKER_PUNCH, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_DREEPY,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_INFESTATION, MOVE_QUICK_ATTACK, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_BREATH, MOVE_HEX, MOVE_U_TURN, MOVE_WILL_O_WISP},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DARTS, MOVE_PHANTOM_FORCE, MOVE_U_TURN, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_DRAKLOAK,
            },
            {
                .moves = {MOVE_DRACO_METEOR, MOVE_SHADOW_BALL, MOVE_U_TURN, MOVE_FLAMETHROWER},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_DRAGAPULT,
            },
            },
        },
        {
            .family = SPECIES_FRIGIBAX,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_LEER, MOVE_DRAGON_TAIL, MOVE_ICY_WIND},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_FANG, MOVE_DRAGON_CLAW, MOVE_BITE, MOVE_SNOWSCAPE},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GLAIVE_RUSH, MOVE_ICICLE_CRASH, MOVE_ICE_SHARD, MOVE_DRAGON_DANCE},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ARCTIBAX,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_GLAIVE_RUSH, MOVE_ICICLE_SPEAR, MOVE_EARTHQUAKE},
                .heldItem = ITEM_LOADED_DICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BAXCALIBUR,
            },
            },
        },
};

const struct BossRosterPool gCynthiaBossPool =
{
    .viableFamilies = sCynthiaViableFamilies,
    .aces = sCynthiaAces,
};

// - KKKK93 - Boss Roster - TEAM GALACTIC: CYRUS

// - Normal Pool
static const enum Species sCyrusViableFamilies[] =
{
    SPECIES_HOUNDOUR, // 1
    SPECIES_ZUBAT, // 2
    SPECIES_MURKROW, // 3
    SPECIES_MAGIKARP, // 4
    SPECIES_POOCHYENA, // 5
    SPECIES_CARVANHA, // 6
    SPECIES_STUNKY, // 7
    SPECIES_SKORUPI, // 8
    SPECIES_SPEAROW, // 9
    SPECIES_VULLABY, // 10
    SPECIES_DEINO, // 11
    SPECIES_SANDILE, // 12
    SPECIES_INKAY, // 13
    SPECIES_IMPIDIMP, // 14
    SPECIES_BOMBIRDIER, // 15
    SPECIES_MASCHIFF, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sCyrusAces[] =
{
        {
            .family = SPECIES_SNEASEL,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_LEER, MOVE_QUICK_ATTACK, MOVE_TAUNT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_ICY_WIND, MOVE_METAL_CLAW, MOVE_HONE_CLAWS},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_PUNCH, MOVE_NIGHT_SLASH, MOVE_BRICK_BREAK, MOVE_FAKE_OUT},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_WEAVILE,
            },
            {
                .moves = {MOVE_TRIPLE_AXEL, MOVE_KNOCK_OFF, MOVE_ICE_SHARD, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_WEAVILE,
            },
            },
        },
        {
            .family = SPECIES_MURKROW,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_ASTONISH, MOVE_PURSUIT, MOVE_HAZE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_ASSURANCE, MOVE_TAUNT, MOVE_ROOST},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRILL_PECK, MOVE_NIGHT_SLASH, MOVE_SUCKER_PUNCH, MOVE_ROOST},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_SUCKER_PUNCH, MOVE_SUPERPOWER, MOVE_ROOST},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_HONCHKROW,
            },
            },
        },
        {
            .family = SPECIES_PAWNIARD,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_LEER, MOVE_FURY_CUTTER, MOVE_METAL_CLAW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ASSURANCE, MOVE_IRON_HEAD, MOVE_TAUNT, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_METAL_COAT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BISHARP,
            },
            {
                .moves = {MOVE_NIGHT_SLASH, MOVE_IRON_HEAD, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_KINGAMBIT,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_KOWTOW_CLEAVE, MOVE_IRON_HEAD, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_KINGAMBIT,
            },
            },
        },
        {
            .family = SPECIES_ROOKIDEE,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_LEER, MOVE_POWER_TRIP, MOVE_HONE_CLAWS},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PLUCK, MOVE_SWAGGER, MOVE_TAUNT, MOVE_ROOST},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRILL_PECK, MOVE_IRON_HEAD, MOVE_BODY_PRESS, MOVE_ROOST},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CORVISQUIRE,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_U_TURN, MOVE_ROOST, MOVE_DEFOG},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CORVIKNIGHT,
            },
            },
        },
};

const struct BossRosterPool gCyrusBossPool =
{
    .viableFamilies = sCyrusViableFamilies,
    .aces = sCyrusAces,
};

// - KKKK94 - Boss Roster - TEAM GALACTIC: MARS

// - Normal Pool
static const enum Species sMarsViableFamilies[] =
{
    SPECIES_ZUBAT, // 1
    SPECIES_BRONZOR, // 2
    SPECIES_GLAMEOW, // 3
    SPECIES_MEOWTH, // 4
    SPECIES_RATTATA, // 5
    SPECIES_GRIMER, // 6
    SPECIES_EKANS, // 7
    SPECIES_SENTRET, // 8
    SPECIES_ZIGZAGOON, // 9
    SPECIES_SKITTY, // 10
    SPECIES_PURRLOIN, // 11
    SPECIES_TRUBBISH, // 12
    SPECIES_MINCCINO, // 13
    SPECIES_SALANDIT, // 14
    SPECIES_SKWOVET, // 15
    SPECIES_TANDEMAUS, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sMarsAces[] =
{
        {
            .family = SPECIES_GLAMEOW,
            .bands = {
            {
                .moves = {MOVE_FAKE_OUT, MOVE_SCRATCH, MOVE_GROWL, MOVE_FEINT_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SLASH, MOVE_HYPNOSIS, MOVE_ASSURANCE, MOVE_U_TURN},
                .heldItem = ITEM_SILK_SCARF,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BODY_SLAM, MOVE_PLAY_ROUGH, MOVE_SHADOW_CLAW, MOVE_U_TURN},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FAKE_OUT, MOVE_DOUBLE_EDGE, MOVE_KNOCK_OFF, MOVE_U_TURN},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_PURUGLY,
            },
            },
        },
        {
            .family = SPECIES_ZUBAT,
            .bands = {
            {
                .moves = {MOVE_ABSORB, MOVE_SUPERSONIC, MOVE_ASTONISH, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_POISON_FANG, MOVE_CONFUSE_RAY, MOVE_U_TURN},
                .heldItem = ITEM_POISON_BARB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GOLBAT,
            },
            {
                .moves = {MOVE_CROSS_POISON, MOVE_AIR_CUTTER, MOVE_BITE, MOVE_ROOST},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CROBAT,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_U_TURN, MOVE_ROOST, MOVE_TAUNT},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CROBAT,
            },
            },
        },
        {
            .family = SPECIES_VENIPEDE,
            .bands = {
            {
                .moves = {MOVE_ROLLOUT, MOVE_POISON_STING, MOVE_DEFENSE_CURL, MOVE_PROTECT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BUG_BITE, MOVE_POISON_TAIL, MOVE_TOXIC_SPIKES, MOVE_PROTECT},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_WHIRLIPEDE,
            },
            {
                .moves = {MOVE_MEGAHORN, MOVE_POISON_JAB, MOVE_ROCK_SLIDE, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SCOLIPEDE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_MEGAHORN, MOVE_EARTHQUAKE, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_SCOLIPEDE,
            },
            },
        },
        {
            .family = SPECIES_TANDEMAUS,
            .bands = {
            {
                .moves = {MOVE_POUND, MOVE_BABY_DOLL_EYES, MOVE_ECHOED_VOICE, MOVE_HELPING_HAND},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DOUBLE_HIT, MOVE_BITE, MOVE_ENCORE, MOVE_TIDY_UP},
                .heldItem = ITEM_SILK_SCARF,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POPULATION_BOMB, MOVE_BITE, MOVE_LOW_KICK, MOVE_TIDY_UP},
                .heldItem = ITEM_WIDE_LENS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MAUSHOLD,
            },
            {
                .moves = {MOVE_TIDY_UP, MOVE_POPULATION_BOMB, MOVE_BITE, MOVE_ENCORE},
                .heldItem = ITEM_WIDE_LENS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MAUSHOLD,
            },
            },
        },
};

const struct BossRosterPool gMarsBossPool =
{
    .viableFamilies = sMarsViableFamilies,
    .aces = sMarsAces,
};

// - KKKK95 - Boss Roster - TEAM GALACTIC: JUPITER

// - Normal Pool
static const enum Species sJupiterViableFamilies[] =
{
    SPECIES_BRONZOR, // 1
    SPECIES_ZUBAT, // 2
    SPECIES_STUNKY, // 3
    SPECIES_NIDORAN_F, // 4
    SPECIES_GRIMER, // 5
    SPECIES_EKANS, // 6
    SPECIES_VENONAT, // 7
    SPECIES_SPINARAK, // 8
    SPECIES_GULPIN, // 9
    SPECIES_SKORUPI, // 10
    SPECIES_PURRLOIN, // 11
    SPECIES_ZORUA, // 12
    SPECIES_SKRELP, // 13
    SPECIES_MAREANIE, // 14
    SPECIES_NICKIT, // 15
    SPECIES_SHROODLE, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sJupiterAces[] =
{
        {
            .family = SPECIES_STUNKY,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_POISON_GAS, MOVE_SMOKESCREEN, MOVE_FEINT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_VENOSHOCK, MOVE_ACID_SPRAY, MOVE_SNARL},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SUCKER_PUNCH, MOVE_POISON_JAB, MOVE_FLAMETHROWER, MOVE_TOXIC},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_SKUNTANK,
            },
            {
                .moves = {MOVE_KNOCK_OFF, MOVE_GUNK_SHOT, MOVE_SUCKER_PUNCH, MOVE_FLAMETHROWER},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_SKUNTANK,
            },
            },
        },
        {
            .family = SPECIES_BRONZOR,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_CONFUSION, MOVE_HYPNOSIS, MOVE_CONFUSE_RAY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PAYBACK, MOVE_EXTRASENSORY, MOVE_LIGHT_SCREEN, MOVE_REFLECT},
                .heldItem = ITEM_LIGHT_CLAY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GYRO_BALL, MOVE_PSYCHIC, MOVE_CONFUSE_RAY, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BRONZONG,
            },
            {
                .moves = {MOVE_HEAVY_SLAM, MOVE_BODY_PRESS, MOVE_IRON_DEFENSE, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BRONZONG,
            },
            },
        },
        {
            .family = SPECIES_SALANDIT,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_POISON_GAS, MOVE_EMBER, MOVE_SMOG},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_BURST, MOVE_VENOSHOCK, MOVE_DRAGON_RAGE, MOVE_TOXIC},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_SLUDGE_BOMB, MOVE_TOXIC, MOVE_PROTECT},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_SALAZZLE,
            },
            {
                .moves = {MOVE_TOXIC, MOVE_PROTECT, MOVE_FLAMETHROWER, MOVE_SUBSTITUTE},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_SALAZZLE,
            },
            },
        },
        {
            .family = SPECIES_SHROODLE,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_LEER, MOVE_ACID_SPRAY, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POISON_FANG, MOVE_KNOCK_OFF, MOVE_TAUNT, MOVE_U_TURN},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GUNK_SHOT, MOVE_KNOCK_OFF, MOVE_PARTING_SHOT, MOVE_ENCORE},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_GRAFAIAI,
            },
            {
                .moves = {MOVE_PARTING_SHOT, MOVE_ENCORE, MOVE_KNOCK_OFF, MOVE_GUNK_SHOT},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_GRAFAIAI,
            },
            },
        },
};

const struct BossRosterPool gJupiterBossPool =
{
    .viableFamilies = sJupiterViableFamilies,
    .aces = sJupiterAces,
};

// - KKKK96 - Boss Roster - TEAM GALACTIC: SATURN

// - Normal Pool
static const enum Species sSaturnViableFamilies[] =
{
    SPECIES_ZUBAT, // 1
    SPECIES_BRONZOR, // 2
    SPECIES_CROAGUNK, // 3
    SPECIES_ABRA, // 4
    SPECIES_NIDORAN_M, // 5
    SPECIES_MACHOP, // 6
    SPECIES_TENTACOOL, // 7
    SPECIES_HERACROSS, // 8
    SPECIES_MAKUHITA, // 9
    SPECIES_MEDITITE, // 10
    SPECIES_SCRAGGY, // 11
    SPECIES_TIMBURR, // 12
    SPECIES_VENIPEDE, // 13
    SPECIES_PANCHAM, // 14
    SPECIES_CLOBBOPUS, // 15
    SPECIES_GLIMMET, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sSaturnAces[] =
{
        {
            .family = SPECIES_CROAGUNK,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_MUD_SLAP, MOVE_POISON_STING, MOVE_TAUNT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LOW_KICK, MOVE_VENOSHOCK, MOVE_SUCKER_PUNCH, MOVE_FAKE_OUT},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POISON_JAB, MOVE_BRICK_BREAK, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_DRAIN_PUNCH, MOVE_GUNK_SHOT, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_TOXICROAK,
            },
            },
        },
        {
            .family = SPECIES_ZUBAT,
            .bands = {
            {
                .moves = {MOVE_ABSORB, MOVE_SUPERSONIC, MOVE_ASTONISH, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_POISON_FANG, MOVE_HAZE, MOVE_U_TURN},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_GOLBAT,
            },
            {
                .moves = {MOVE_CROSS_POISON, MOVE_AIR_SLASH, MOVE_GIGA_DRAIN, MOVE_U_TURN},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROBAT,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_CROSS_POISON, MOVE_U_TURN, MOVE_TAUNT},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROBAT,
            },
            },
        },
        {
            .family = SPECIES_SCRAGGY,
            .bands = {
            {
                .moves = {MOVE_LOW_KICK, MOVE_LEER, MOVE_PAYBACK, MOVE_HEADBUTT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRICK_BREAK, MOVE_BEAT_UP, MOVE_FAKE_OUT, MOVE_DRAGON_DANCE},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_KNOCK_OFF, MOVE_ICE_PUNCH, MOVE_DRAGON_DANCE},
                .heldItem = ITEM_SHED_SHELL,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_DRAIN_PUNCH, MOVE_KNOCK_OFF, MOVE_IRON_HEAD},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_SCRAFTY,
            },
            },
        },
        {
            .family = SPECIES_GLIMMET,
            .bands = {
            {
                .moves = {MOVE_ROCK_THROW, MOVE_HARDEN, MOVE_ACID_SPRAY, MOVE_MUD_SLAP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_VENOSHOCK, MOVE_ANCIENT_POWER, MOVE_MORTAL_SPIN, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SLUDGE_WAVE, MOVE_POWER_GEM, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GLIMMORA,
            },
            {
                .moves = {MOVE_MORTAL_SPIN, MOVE_STEALTH_ROCK, MOVE_EARTH_POWER, MOVE_SLUDGE_WAVE},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GLIMMORA,
            },
            },
        },
};

const struct BossRosterPool gSaturnBossPool =
{
    .viableFamilies = sSaturnViableFamilies,
    .aces = sSaturnAces,
};

// - KKKK97 - Boss Roster - RIVAL: BARRY (3 starters)

// - Normal Pool
static const enum Species sBarryViableFamilies[] =
{
    SPECIES_STARLY, // 1
    SPECIES_ROSELIA, // 2
    SPECIES_HERACROSS, // 3
    SPECIES_SNORLAX, // 4
    SPECIES_BUIZEL, // 5
    SPECIES_PONYTA, // 6
    SPECIES_BIDOOF, // 7
    SPECIES_SHINX, // 8
    SPECIES_GIBLE, // 9
    SPECIES_DARUMAKA, // 10
    SPECIES_JOLTIK, // 11
    SPECIES_FLETCHLING, // 12
    SPECIES_HAWLUCHA, // 13
    SPECIES_MIMIKYU, // 14
    SPECIES_ROOKIDEE, // 15
    SPECIES_PAWMI, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sBarryAces[] =
{
        {
            .family = SPECIES_TURTWIG,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_WITHDRAW, MOVE_ABSORB, MOVE_RAZOR_LEAF},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RAZOR_LEAF, MOVE_BITE, MOVE_BULLDOZE, MOVE_CURSE},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_GROTLE,
            },
            {
                .moves = {MOVE_SEED_BOMB, MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_LEECH_SEED},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_TORTERRA,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_WOOD_HAMMER, MOVE_HEADLONG_RUSH, MOVE_ROCK_SLIDE},
                .heldItem = ITEM_WHITE_HERB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_TORTERRA,
            },
            },
        },
        {
            .family = SPECIES_CHIMCHAR,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_LEER, MOVE_EMBER, MOVE_MACH_PUNCH},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_WHEEL, MOVE_MACH_PUNCH, MOVE_THUNDER_PUNCH, MOVE_FURY_SWIPES},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRE_PUNCH, MOVE_CLOSE_COMBAT, MOVE_THUNDER_PUNCH, MOVE_U_TURN},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MONFERNO,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_CLOSE_COMBAT, MOVE_MACH_PUNCH, MOVE_U_TURN},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_INFERNAPE,
            },
            },
        },
        {
            .family = SPECIES_PIPLUP,
            .bands = {
            {
                .moves = {MOVE_POUND, MOVE_GROWL, MOVE_BUBBLE, MOVE_WATER_GUN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BUBBLE_BEAM, MOVE_METAL_CLAW, MOVE_PECK, MOVE_ICY_WIND},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_FLASH_CANNON, MOVE_ICE_BEAM, MOVE_AQUA_JET},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_PRINPLUP,
            },
            {
                .moves = {MOVE_SURF, MOVE_ICE_BEAM, MOVE_FLASH_CANNON, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_EMPOLEON,
            },
            },
        },
};

const struct BossRosterPool gBarryBossPool =
{
    .viableFamilies = sBarryViableFamilies,
    .aces = sBarryAces,
};

// - KKKK79 - Boss Roster - RIVAL: ORO (3 starters)

// - Normal Pool
static const enum Species sOroViableFamilies[] =
{
    SPECIES_TOGETIC, // 1
    SPECIES_SUDOWOODO, // 2
    SPECIES_MAREEP, // 3
    SPECIES_AIPOM, // 4
    SPECIES_PHANPY, // 5
    SPECIES_HERACROSS, // 6
    SPECIES_HOUNDOUR, // 7
    SPECIES_LARVITAR, // 8
    SPECIES_HOOTHOOT, // 9
    SPECIES_DARUMAKA, // 10
    SPECIES_SANDILE, // 11
    SPECIES_HONEDGE, // 12
    SPECIES_GRUBBIN, // 13
    SPECIES_ROOKIDEE, // 14
    SPECIES_FUECOCO, // 15
    SPECIES_TINKATINK, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sOroAces[] =
{
        {
            .family = SPECIES_CHIKORITA,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_GROWL, MOVE_RAZOR_LEAF, MOVE_POISON_POWDER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RAZOR_LEAF, MOVE_REFLECT, MOVE_LIGHT_SCREEN, MOVE_SYNTHESIS},
                .heldItem = ITEM_LIGHT_CLAY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_BAYLEEF,
            },
            {
                .moves = {MOVE_GIGA_DRAIN, MOVE_BODY_SLAM, MOVE_LEECH_SEED, MOVE_SYNTHESIS},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MEGANIUM,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_SEED_BOMB, MOVE_EARTHQUAKE, MOVE_SYNTHESIS},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MEGANIUM,
            },
            },
        },
        {
            .family = SPECIES_CYNDAQUIL,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_LEER, MOVE_EMBER, MOVE_SMOKESCREEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_WHEEL, MOVE_QUICK_ATTACK, MOVE_ROLLOUT, MOVE_SWIFT},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_EXTRASENSORY, MOVE_FOCUS_BLAST, MOVE_LAVA_PLUME},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_QUILAVA,
            },
            {
                .moves = {MOVE_ERUPTION, MOVE_FLAMETHROWER, MOVE_FOCUS_BLAST, MOVE_SCORCHING_SANDS},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_TYPHLOSION,
            },
            },
        },
        {
            .family = SPECIES_TOTODILE,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_LEER, MOVE_WATER_GUN, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_ICE_FANG, MOVE_CRUNCH, MOVE_SCARY_FACE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_CROCONAW,
            },
            {
                .moves = {MOVE_WATERFALL, MOVE_ICE_PUNCH, MOVE_CRUNCH, MOVE_DRAGON_DANCE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_FERALIGATR,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_LIQUIDATION, MOVE_ICE_PUNCH, MOVE_CRUNCH},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_FERALIGATR,
            },
            },
        },
};

const struct BossRosterPool gOroBossPool =
{
    .viableFamilies = sOroViableFamilies,
    .aces = sOroAces,
};

// - KKKK80 - Boss Roster - RIVAL: LUCAS (3 starters)

// - Normal Pool
static const enum Species sLucasViableFamilies[] =
{
    SPECIES_CLEFAIRY, // 1
    SPECIES_ABRA, // 2
    SPECIES_BIDOOF, // 3
    SPECIES_STARLY, // 4
    SPECIES_SHINX, // 5
    SPECIES_GIBLE, // 6
    SPECIES_LUCARIO, // 7
    SPECIES_ROSELIA, // 8
    SPECIES_SNORLAX, // 9
    SPECIES_DRILBUR, // 10
    SPECIES_SOLOSIS, // 11
    SPECIES_FLETCHLING, // 12
    SPECIES_CUTIEFLY, // 13
    SPECIES_DREEPY, // 14
    SPECIES_PAWMI, // 15
    SPECIES_TINKATINK, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sLucasAces[] =
{
        {
            .family = SPECIES_TURTWIG,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_WITHDRAW, MOVE_ABSORB, MOVE_RAZOR_LEAF},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RAZOR_LEAF, MOVE_BITE, MOVE_BULLDOZE, MOVE_CURSE},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_GROTLE,
            },
            {
                .moves = {MOVE_SEED_BOMB, MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_LEECH_SEED},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_TORTERRA,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_WOOD_HAMMER, MOVE_HEADLONG_RUSH, MOVE_ROCK_SLIDE},
                .heldItem = ITEM_WHITE_HERB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_TORTERRA,
            },
            },
        },
        {
            .family = SPECIES_CHIMCHAR,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_LEER, MOVE_EMBER, MOVE_MACH_PUNCH},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_WHEEL, MOVE_MACH_PUNCH, MOVE_THUNDER_PUNCH, MOVE_FURY_SWIPES},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRE_PUNCH, MOVE_CLOSE_COMBAT, MOVE_THUNDER_PUNCH, MOVE_U_TURN},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MONFERNO,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_CLOSE_COMBAT, MOVE_MACH_PUNCH, MOVE_U_TURN},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_INFERNAPE,
            },
            },
        },
        {
            .family = SPECIES_PIPLUP,
            .bands = {
            {
                .moves = {MOVE_POUND, MOVE_GROWL, MOVE_BUBBLE, MOVE_WATER_GUN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BUBBLE_BEAM, MOVE_METAL_CLAW, MOVE_PECK, MOVE_ICY_WIND},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_FLASH_CANNON, MOVE_ICE_BEAM, MOVE_AQUA_JET},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_PRINPLUP,
            },
            {
                .moves = {MOVE_SURF, MOVE_ICE_BEAM, MOVE_FLASH_CANNON, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_EMPOLEON,
            },
            },
        },
};

const struct BossRosterPool gLucasBossPool =
{
    .viableFamilies = sLucasViableFamilies,
    .aces = sLucasAces,
};

// - KKKK81 - Boss Roster - RED

// - Normal Pool
static const enum Species sRedViableFamilies[] =
{
    SPECIES_LAPRAS, // 1
    SPECIES_SNORLAX, // 2
    SPECIES_BULBASAUR, // 3
    SPECIES_CHARMANDER, // 4
    SPECIES_SQUIRTLE, // 5
    SPECIES_DRATINI, // 6
    SPECIES_AERODACTYL, // 7
    SPECIES_GASTLY, // 8
    SPECIES_MACHOP, // 9
    SPECIES_LARVESTA, // 10
    SPECIES_AXEW, // 11
    SPECIES_FROAKIE, // 12
    SPECIES_MIMIKYU, // 13
    SPECIES_ROOKIDEE, // 14
    SPECIES_SPRIGATITO, // 15
    SPECIES_FRIGIBAX, // 16
    SPECIES_NONE,
};

// - Ace Pool
static const struct BossAceEntry sRedAces[] =
{
        {
            .family = SPECIES_PIKACHU,
            .bands = {
            {
                .moves = {MOVE_THUNDER_SHOCK, MOVE_QUICK_ATTACK, MOVE_GROWL, MOVE_TAIL_WHIP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_PIKACHU,
            },
            {
                .moves = {MOVE_SPARK, MOVE_QUICK_ATTACK, MOVE_IRON_TAIL, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_PIKACHU,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_IRON_TAIL, MOVE_VOLT_TACKLE, MOVE_QUICK_ATTACK},
                .heldItem = ITEM_LIGHT_BALL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_PIKACHU,
            },
            {
                .moves = {MOVE_VOLT_TACKLE, MOVE_THUNDERBOLT, MOVE_IRON_TAIL, MOVE_SURF},
                .heldItem = ITEM_LIGHT_BALL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_PIKACHU,
            },
            },
        },
        {
            .family = SPECIES_SNORLAX,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_DEFENSE_CURL, MOVE_AMNESIA, MOVE_LICK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BODY_SLAM, MOVE_BITE, MOVE_YAWN, MOVE_REST},
                .heldItem = ITEM_CHESTO_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BODY_SLAM, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_CURSE},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CURSE, MOVE_BODY_SLAM, MOVE_EARTHQUAKE, MOVE_REST},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            },
        },
        {
            .family = SPECIES_DREEPY,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_INFESTATION, MOVE_QUICK_ATTACK, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_BREATH, MOVE_HEX, MOVE_U_TURN, MOVE_WILL_O_WISP},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DARTS, MOVE_PHANTOM_FORCE, MOVE_U_TURN, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_DRAKLOAK,
            },
            {
                .moves = {MOVE_DRACO_METEOR, MOVE_SHADOW_BALL, MOVE_U_TURN, MOVE_FLAMETHROWER},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 1,
                .forcedSpecies = SPECIES_DRAGAPULT,
            },
            },
        },
        {
            .family = SPECIES_SPRIGATITO,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_LEAFAGE, MOVE_BITE, MOVE_HONE_CLAWS},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_MAGICAL_LEAF, MOVE_BITE, MOVE_U_TURN, MOVE_PLAY_ROUGH},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLOWER_TRICK, MOVE_KNOCK_OFF, MOVE_U_TURN, MOVE_PLAY_ROUGH},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_FLORAGATO,
            },
            {
                .moves = {MOVE_FLOWER_TRICK, MOVE_KNOCK_OFF, MOVE_TRIPLE_AXEL, MOVE_U_TURN},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 2,
                .forcedSpecies = SPECIES_MEOWSCARADA,
            },
            },
        },
};

const struct BossRosterPool gRedBossPool =
{
    .viableFamilies = sRedViableFamilies,
    .aces = sRedAces,
};

