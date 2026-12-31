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
    MOVE_POUNCE,  // TM001
    MOVE_STRUGGLE_BUG,  // TM002
    MOVE_SNARL,  // TM003
    MOVE_THIEF,  // TM004
    MOVE_BREAKING_SWIPE,  // TM005
    MOVE_DRAGON_BREATH,  // TM006
    MOVE_SHOCK_WAVE,  // TM007
    MOVE_DRAINING_KISS,  // TM008
    MOVE_BULK_UP,  // TM009
    MOVE_FLAME_CHARGE,  // TM010
    MOVE_AIR_CUTTER,  // TM011
    MOVE_PLUCK,  // TM012
    MOVE_HEX,  // TM013
    MOVE_MAGICAL_LEAF,  // TM014
    MOVE_TRAILBLAZE,  // TM015
    MOVE_MUD_SHOT,  // TM016
    MOVE_ICY_WIND,  // TM017
    MOVE_SWIFT,  // TM018
    MOVE_WORK_UP,  // TM019
    MOVE_VENOSHOCK,  // TM020
    MOVE_CALM_MIND,  // TM021
    MOVE_LIGHT_SCREEN,  // TM022
    MOVE_REFLECT,  // TM023
    MOVE_ROCK_TOMB,  // TM024
    MOVE_METAL_CLAW,  // TM025
    MOVE_WATER_PULSE,  // TM026
    MOVE_X_SCISSOR,  // TM027
    MOVE_NASTY_PLOT,  // TM028
    MOVE_DRAGON_CLAW,  // TM029
    MOVE_THUNDER_PUNCH,  // TM030
    MOVE_BRICK_BREAK,  // TM031
    MOVE_LOW_SWEEP,  // TM032
    MOVE_FIRE_PUNCH,  // TM033
    MOVE_SUNNY_DAY,  // TM034
    MOVE_AIR_SLASH,  // TM035
    MOVE_SEED_BOMB,  // TM036
    MOVE_HAZE,  // TM037
    MOVE_ICE_FANG,  // TM038
    MOVE_ICE_PUNCH,  // TM039
    MOVE_SNOWSCAPE,  // TM040
    MOVE_SWORDS_DANCE,  // TM041
    MOVE_AGILITY,  // TM042
    MOVE_AMNESIA,  // TM043
    MOVE_PSYBEAM,  // TM044
    MOVE_ROCK_SLIDE,  // TM045
    MOVE_SANDSTORM,  // TM046
    MOVE_FLASH_CANNON,  // TM047
    MOVE_IRON_DEFENSE,  // TM048
    MOVE_MIRROR_SHOT,  // TM049
    MOVE_RAIN_DANCE,  // TM050
    MOVE_CRUNCH,  // TM051
    MOVE_DARK_PULSE,  // TM052
    MOVE_THROAT_CHOP,  // TM053
    MOVE_DRAGON_DANCE,  // TM054
    MOVE_DRAGON_PULSE,  // TM055
    MOVE_ELECTRIC_TERRAIN,  // TM056
    MOVE_WILD_CHARGE,  // TM057
    MOVE_MISTY_TERRAIN,  // TM058
    MOVE_AURA_SPHERE,  // TM059
    MOVE_DRILL_PECK,  // TM060
    MOVE_SHADOW_BALL,  // TM061
    MOVE_GRASSY_TERRAIN,  // TM062
    MOVE_SPIKES,  // TM063
    MOVE_ICICLE_CRASH,  // TM064
    MOVE_BODY_SLAM,  // TM065
    MOVE_POISON_JAB,  // TM066
    MOVE_TOXIC_SPIKES,  // TM067
    MOVE_PSYCHIC_FANGS,  // TM068
    MOVE_PSYCHIC_TERRAIN,  // TM069
    MOVE_ZEN_HEADBUTT,  // TM070
    MOVE_POWER_GEM,  // TM071
    MOVE_STEALTH_ROCK,  // TM072
    MOVE_IRON_HEAD,  // TM073
    MOVE_LIQUIDATION,  // TM074
    MOVE_SCALD,  // TM075
    MOVE_BUG_BUZZ,  // TM076
    MOVE_MEGAHORN,  // TM077
    MOVE_OUTRAGE,  // TM078
    MOVE_THUNDER,  // TM079
    MOVE_THUNDERBOLT,  // TM080
    MOVE_MOONBLAST,  // TM081
    MOVE_PLAY_ROUGH,  // TM082
    MOVE_FOCUS_BLAST,  // TM083
    MOVE_FIRE_BLAST,  // TM084
    MOVE_FLAMETHROWER,  // TM085
    MOVE_SKY_ATTACK,  // TM086
    MOVE_ENERGY_BALL,  // TM087
    MOVE_SOLAR_BEAM,  // TM088
    MOVE_EARTH_POWER,  // TM089
    MOVE_EARTHQUAKE,  // TM090
    MOVE_BLIZZARD,  // TM091
    MOVE_ICE_BEAM,  // TM092
    MOVE_GIGA_IMPACT,  // TM093
    MOVE_HYPER_BEAM,  // TM094
    MOVE_HYPER_VOICE,  // TM095
    MOVE_GUNK_SHOT,  // TM096
    MOVE_SLUDGE_BOMB,  // TM097
    MOVE_FUTURE_SIGHT,  // TM098
    MOVE_PSYCHIC,  // TM099
    MOVE_HYDRO_PUMP,  // TM100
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
