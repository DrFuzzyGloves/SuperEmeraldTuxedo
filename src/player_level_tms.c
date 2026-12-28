#include "global.h"
#include "item.h"
#include "line_break.h"
#include "move.h"
#include "player_level_tms.h"
#include "string_util.h"
#include "text.h"

// - UUUU7 - Player Level TMs
#define PLAYER_LEVEL_TM_DESC_WIDTH 104
#define PLAYER_LEVEL_TM_DESC_LINES 5

static EWRAM_DATA u8 sPlayerLevelTmDescBuffer[256] = {0};

static const enum Move sPlayerLevelTmMoves[PLAYER_LEVEL_TM_COUNT] =
{
    MOVE_TAKE_DOWN,  // TM001 (400 LP)
    MOVE_CHARM,  // TM002 (400 LP)
    MOVE_FAKE_TEARS,  // TM003 (400 LP)
    MOVE_AGILITY,  // TM004 (800 LP)
    MOVE_MUD_SLAP,  // TM005 (200 LP)
    MOVE_SCARY_FACE,  // TM006 (400 LP)
    MOVE_PROTECT,  // TM007 (400 LP)
    MOVE_FIRE_FANG,  // TM008 (800 LP)
    MOVE_THUNDER_FANG,  // TM009 (800 LP)
    MOVE_ICE_FANG,  // TM010 (800 LP)
    MOVE_WATER_PULSE,  // TM011 (1500 LP)
    MOVE_LOW_KICK,  // TM012 (400 LP)
    MOVE_ACID_SPRAY,  // TM013 (800 LP)
    MOVE_ACROBATICS,  // TM014 (3000 LP)
    MOVE_STRUGGLE_BUG,  // TM015 (400 LP)
    MOVE_PSYBEAM,  // TM016 (800 LP)
    MOVE_CONFUSE_RAY,  // TM017 (400 LP)
    MOVE_THIEF,  // TM018 (3000 LP)
    MOVE_DISARMING_VOICE,  // TM019 (200 LP)
    MOVE_TRAILBLAZE,  // TM020 (800 LP)
    MOVE_POUNCE,  // TM021 (800 LP)
    MOVE_CHILLING_WATER,  // TM022 (3000 LP)
    MOVE_CHARGE_BEAM,  // TM023 (800 LP)
    MOVE_FIRE_SPIN,  // TM024 (800 LP)
    MOVE_FACADE,  // TM025 (5000 LP)
    MOVE_POISON_TAIL,  // TM026 (800 LP)
    MOVE_AERIAL_ACE,  // TM027 (800 LP)
    MOVE_BULLDOZE,  // TM028 (1500 LP)
    MOVE_HEX,  // TM029 (3000 LP)
    MOVE_SNARL,  // TM030 (800 LP)
    MOVE_METAL_CLAW,  // TM031 (400 LP)
    MOVE_SWIFT,  // TM032 (200 LP)
    MOVE_MAGICAL_LEAF,  // TM033 (1500 LP)
    MOVE_ICY_WIND,  // TM034 (800 LP)
    MOVE_MUD_SHOT,  // TM035 (800 LP)
    MOVE_ROCK_TOMB,  // TM036 (1500 LP)
    MOVE_DRAINING_KISS,  // TM037 (800 LP)
    MOVE_FLAME_CHARGE,  // TM038 (800 LP)
    MOVE_LOW_SWEEP,  // TM039 (3000 LP)
    MOVE_AIR_CUTTER,  // TM040 (400 LP)
    MOVE_STORED_POWER,  // TM041 (800 LP)
    MOVE_NIGHT_SHADE,  // TM042 (400 LP)
    MOVE_FLING,  // TM043 (3000 LP)
    MOVE_DRAGON_TAIL,  // TM044 (1500 LP)
    MOVE_VENOSHOCK,  // TM045 (3000 LP)
    MOVE_AVALANCHE,  // TM046 (1500 LP)
    MOVE_ENDURE,  // TM047 (200 LP)
    MOVE_VOLT_SWITCH,  // TM048 (3000 LP)
    MOVE_SUNNY_DAY,  // TM049 (3000 LP)
    MOVE_RAIN_DANCE,  // TM050 (3000 LP)
    MOVE_SANDSTORM,  // TM051 (3000 LP)
    MOVE_SNOWSCAPE,  // TM052 (3000 LP)
    MOVE_SMART_STRIKE,  // TM053 (3000 LP)
    MOVE_PSYSHOCK,  // TM054 (5000 LP)
    MOVE_DIG,  // TM055 (5000 LP)
    MOVE_BULLET_SEED,  // TM056 (3000 LP)
    MOVE_FALSE_SWIPE,  // TM057 (400 LP)
    MOVE_BRICK_BREAK,  // TM058 (5000 LP)
    MOVE_ZEN_HEADBUTT,  // TM059 (5000 LP)
    MOVE_U_TURN,  // TM060 (3000 LP)
    MOVE_SHADOW_CLAW,  // TM061 (3000 LP)
    MOVE_FOUL_PLAY,  // TM062 (3000 LP)
    MOVE_PSYCHIC_FANGS,  // TM063 (10000 LP)
    MOVE_BULK_UP,  // TM064 (3000 LP)
    MOVE_AIR_SLASH,  // TM065 (5000 LP)
    MOVE_BODY_SLAM,  // TM066 (5000 LP)
    MOVE_FIRE_PUNCH,  // TM067 (5000 LP)
    MOVE_THUNDER_PUNCH,  // TM068 (5000 LP)
    MOVE_ICE_PUNCH,  // TM069 (5000 LP)
    MOVE_SLEEP_TALK,  // TM070 (400 LP)
    MOVE_SEED_BOMB,  // TM071 (8000 LP)
    MOVE_ELECTRO_BALL,  // TM072 (5000 LP)
    MOVE_DRAIN_PUNCH,  // TM073 (8000 LP)
    MOVE_REFLECT,  // TM074 (800 LP)
    MOVE_LIGHT_SCREEN,  // TM075 (800 LP)
    MOVE_ROCK_BLAST,  // TM076 (3000 LP)
    MOVE_SHADOW_BALL,  // TM077 (8000 LP)
    MOVE_DRAGON_CLAW,  // TM078 (8000 LP)
    MOVE_DAZZLING_GLEAM,  // TM079 (8000 LP)
    MOVE_METRONOME,  // TM080 (400 LP)
    MOVE_GRASS_KNOT,  // TM081 (3000 LP)
    MOVE_THUNDER_WAVE,  // TM082 (400 LP)
    MOVE_POISON_JAB,  // TM083 (5000 LP)
    MOVE_STOMPING_TANTRUM,  // TM084 (5000 LP)
    MOVE_REST,  // TM085 (400 LP)
    MOVE_ROCK_SLIDE,  // TM086 (5000 LP)
    MOVE_TAUNT,  // TM087 (3000 LP)
    MOVE_SWORDS_DANCE,  // TM088 (5000 LP)
    MOVE_BODY_PRESS,  // TM089 (8000 LP)
    MOVE_SPIKES,  // TM090 (3000 LP)
    MOVE_TOXIC_SPIKES,  // TM091 (3000 LP)
    MOVE_IMPRISON,  // TM092 (3000 LP)
    MOVE_FLASH_CANNON,  // TM093 (8000 LP)
    MOVE_DARK_PULSE,  // TM094 (8000 LP)
    MOVE_LEECH_LIFE,  // TM095 (8000 LP)
    MOVE_EERIE_IMPULSE,  // TM096 (400 LP)
    MOVE_CRUNCH,  // TM097 (5000 LP)
    MOVE_SKILL_SWAP,  // TM098 (3000 LP)
    MOVE_IRON_HEAD,  // TM099 (8000 LP)
    MOVE_DRAGON_DANCE,  // TM100 (5000 LP)
};

bool32 IsPlayerLevelTmItem(enum Item item)
{
    return item >= ITEM_TM01 && item <= ITEM_TM100;
}

static u32 PlayerLevelTmIndex(enum Item item)
{
    if (item >= ITEM_TM01 && item <= ITEM_TM100)
        return item - ITEM_TM01;
    return PLAYER_LEVEL_TM_COUNT;
}

enum Move GetPlayerLevelTmMove(enum Item item)
{
    u32 index = PlayerLevelTmIndex(item);
    if (index >= PLAYER_LEVEL_TM_COUNT)
        return MOVE_NONE;
    return sPlayerLevelTmMoves[index];
}

u32 GetPlayerLevelTmNumber(enum Item item)
{
    u32 index = PlayerLevelTmIndex(item);
    if (index >= PLAYER_LEVEL_TM_COUNT)
        return 0;
    return index + 1;
}

const u8 *BuildPlayerLevelTmDescriptionWrapped(enum Item item, u8 width, u8 lines)
{
    static const u8 sText_TM[] = _("TM");
    static const u8 sText_ColonSpace[] = _(": ");
    u8 number[4];
    enum Move move = GetPlayerLevelTmMove(item);

    ConvertIntToDecimalStringN(number, GetPlayerLevelTmNumber(item), STR_CONV_MODE_LEFT_ALIGN, 3);
    StringCopy(sPlayerLevelTmDescBuffer, sText_TM);
    StringAppend(sPlayerLevelTmDescBuffer, number);
    StringAppend(sPlayerLevelTmDescBuffer, sText_ColonSpace);
    StringAppend(sPlayerLevelTmDescBuffer, GetMoveDescription(move));
    BreakStringAutomatic(sPlayerLevelTmDescBuffer, width, lines, FONT_NARROW, HIDE_SCROLL_PROMPT);
    return sPlayerLevelTmDescBuffer;
}

const u8 *BuildPlayerLevelTmDescription(enum Item item)
{
    return BuildPlayerLevelTmDescriptionWrapped(item, PLAYER_LEVEL_TM_DESC_WIDTH, PLAYER_LEVEL_TM_DESC_LINES);
}
