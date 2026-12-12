#include "global.h"
#include "event_data.h"
#include "item.h"
#include "pokedex.h"
#include "pokemon.h"
#include "random.h"
#include "rtc.h"
#include "string_util.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/region_map_sections.h"
#include "constants/rtc.h"
#include "constants/se_wonder_trade.h"
#include "constants/species.h"

// Super Emerald: Wonder Trade with the Wonder Pokéfans. One trade per Pokéfan and game day;
// without a working clock (or if the player says the clock is stuck), one per 10 battles.
// Both ways share one record per Pokéfan, so switching never gives a free trade.

EWRAM_DATA bool8 gSeWonderTradeActive = FALSE; // trade.c names the partner from the created mon

struct SeWtPhase
{
    const u16 *species;
    u8 count;
    u8 minLevel;
    u8 maxLevel;
};

#define PHASE(list, lo, hi) { list, ARRAY_COUNT(list), lo, hi }

// --- Hoenn (Slateport): after the Oceanic Museum, more after 4 badges and after the League ---
static const u16 sHoenn0[] = {
    SPECIES_ZIGZAGOON, SPECIES_WURMPLE, SPECIES_TAILLOW, SPECIES_WINGULL, SPECIES_LOTAD, SPECIES_SEEDOT,
    SPECIES_RALTS, SPECIES_SHROOMISH, SPECIES_MAKUHITA, SPECIES_AZURILL, SPECIES_SKITTY, SPECIES_ELECTRIKE,
    SPECIES_PLUSLE, SPECIES_MINUN, SPECIES_GULPIN, SPECIES_WHISMUR, SPECIES_NINCADA, SPECIES_ARON,
    SPECIES_MEDITITE, SPECIES_SURSKIT,
};
static const u16 sHoenn1[] = {
    SPECIES_SPINDA, SPECIES_NUMEL, SPECIES_SPOINK, SPECIES_TRAPINCH, SPECIES_CACNEA, SPECIES_SWABLU,
    SPECIES_ZANGOOSE, SPECIES_SEVIPER, SPECIES_BARBOACH, SPECIES_CORPHISH, SPECIES_BALTOY, SPECIES_KECLEON,
    SPECIES_SHUPPET, SPECIES_DUSKULL, SPECIES_TORKOAL, SPECIES_SABLEYE, SPECIES_MAWILE, SPECIES_ROSELIA,
    SPECIES_CARVANHA, SPECIES_WAILMER, SPECIES_VOLBEAT, SPECIES_ILLUMISE, SPECIES_TROPIUS,
};
static const u16 sHoenn2[] = {
    SPECIES_ABSOL, SPECIES_FEEBAS, SPECIES_BAGON, SPECIES_SNORUNT, SPECIES_SPHEAL, SPECIES_CLAMPERL,
    SPECIES_RELICANTH, SPECIES_CHIMECHO, SPECIES_LUVDISC, SPECIES_LUNATONE, SPECIES_SOLROCK,
};

// --- Johto (Goldenrod): on arrival, more after 4 Johto badges ---
static const u16 sJohto0[] = {
    SPECIES_SENTRET, SPECIES_HOOTHOOT, SPECIES_LEDYBA, SPECIES_SPINARAK, SPECIES_CHINCHOU, SPECIES_MAREEP,
    SPECIES_HOPPIP, SPECIES_AIPOM, SPECIES_SUNKERN, SPECIES_YANMA, SPECIES_WOOPER, SPECIES_MURKROW,
    SPECIES_MISDREAVUS, SPECIES_PINECO, SPECIES_SNUBBULL, SPECIES_TEDDIURSA, SPECIES_SLUGMA, SPECIES_SWINUB,
    SPECIES_REMORAID, SPECIES_HOUNDOUR, SPECIES_PHANPY, SPECIES_STANTLER, SPECIES_NATU, SPECIES_GIRAFARIG,
    SPECIES_DUNSPARCE, SPECIES_QWILFISH,
};
static const u16 sJohto1[] = {
    SPECIES_LARVITAR, SPECIES_SKARMORY, SPECIES_GLIGAR, SPECIES_SNEASEL, SPECIES_CORSOLA, SPECIES_DELIBIRD,
    SPECIES_MANTINE, SPECIES_SMEARGLE, SPECIES_MILTANK, SPECIES_HERACROSS, SPECIES_SHUCKLE, SPECIES_TYROGUE,
};

// --- Kanto (Vermilion): on arrival, more after 4 Kanto badges ---
static const u16 sKanto0[] = {
    SPECIES_RATTATA, SPECIES_SPEAROW, SPECIES_EKANS, SPECIES_SANDSHREW, SPECIES_NIDORAN_F, SPECIES_NIDORAN_M,
    SPECIES_VULPIX, SPECIES_JIGGLYPUFF, SPECIES_ODDISH, SPECIES_PARAS, SPECIES_VENONAT, SPECIES_DIGLETT,
    SPECIES_MEOWTH, SPECIES_PSYDUCK, SPECIES_MANKEY, SPECIES_GROWLITHE, SPECIES_POLIWAG, SPECIES_ABRA,
    SPECIES_MACHOP, SPECIES_BELLSPROUT, SPECIES_TENTACOOL, SPECIES_GEODUDE, SPECIES_PONYTA, SPECIES_SLOWPOKE,
    SPECIES_MAGNEMITE, SPECIES_DODUO, SPECIES_SEEL, SPECIES_GRIMER, SPECIES_SHELLDER, SPECIES_GASTLY,
    SPECIES_DROWZEE, SPECIES_KRABBY, SPECIES_VOLTORB, SPECIES_EXEGGCUTE, SPECIES_CUBONE, SPECIES_KOFFING,
    SPECIES_HORSEA, SPECIES_GOLDEEN, SPECIES_STARYU,
};
static const u16 sKanto1[] = {
    SPECIES_SCYTHER, SPECIES_PINSIR, SPECIES_TAUROS, SPECIES_KANGASKHAN, SPECIES_CHANSEY, SPECIES_LICKITUNG,
    SPECIES_TANGELA, SPECIES_MR_MIME, SPECIES_JYNX, SPECIES_ELECTABUZZ, SPECIES_MAGMAR, SPECIES_DRATINI,
    SPECIES_ONIX, SPECIES_RHYHORN, SPECIES_FARFETCHD,
};

// --- Sevii Islands (One Island): Alolan Pokémon, as on Kindle Road; more after reaching Seven Island ---
static const u16 sSevii0[] = {
    SPECIES_PIKIPEK, SPECIES_YUNGOOS, SPECIES_GRUBBIN, SPECIES_CRABRAWLER, SPECIES_ORICORIO_BAILE,
    SPECIES_CUTIEFLY, SPECIES_ROCKRUFF, SPECIES_MAREANIE, SPECIES_MUDBRAY, SPECIES_DEWPIDER, SPECIES_FOMANTIS,
    SPECIES_MORELULL, SPECIES_SALANDIT, SPECIES_BOUNSWEET, SPECIES_WIMPOD, SPECIES_SANDYGAST,
    SPECIES_MEOWTH_ALOLA, SPECIES_RATTATA_ALOLA, SPECIES_GEODUDE_ALOLA, SPECIES_VULPIX_ALOLA,
    SPECIES_SANDSHREW_ALOLA, SPECIES_GRIMER_ALOLA, SPECIES_DIGLETT_ALOLA,
};
static const u16 sSevii1[] = {
    SPECIES_STUFFUL, SPECIES_COMFEY, SPECIES_ORANGURU, SPECIES_PASSIMIAN, SPECIES_PYUKUMUKU, SPECIES_KOMALA,
    SPECIES_TURTONATOR, SPECIES_TOGEDEMARU, SPECIES_MIMIKYU, SPECIES_BRUXISH, SPECIES_DRAMPA, SPECIES_DHELMISE,
    SPECIES_JANGMO_O, SPECIES_ORICORIO_POM_POM, SPECIES_ORICORIO_PAU, SPECIES_ORICORIO_SENSU,
};

// --- Sinnoh (Jubilife): on arrival, more after 4 Sinnoh badges ---
static const u16 sSinnoh0[] = {
    SPECIES_STARLY, SPECIES_BIDOOF, SPECIES_KRICKETOT, SPECIES_SHINX, SPECIES_BUDEW, SPECIES_BURMY_PLANT,
    SPECIES_COMBEE, SPECIES_PACHIRISU, SPECIES_BUIZEL, SPECIES_CHERUBI, SPECIES_SHELLOS_WEST, SPECIES_SHELLOS_EAST,
    SPECIES_DRIFLOON, SPECIES_BUNEARY, SPECIES_GLAMEOW, SPECIES_STUNKY, SPECIES_BRONZOR, SPECIES_CHINGLING,
    SPECIES_BONSLY, SPECIES_MIME_JR, SPECIES_HAPPINY, SPECIES_CHATOT, SPECIES_CROAGUNK, SPECIES_FINNEON,
};
static const u16 sSinnoh1[] = {
    SPECIES_GIBLE, SPECIES_MUNCHLAX, SPECIES_MANTYKE, SPECIES_SNOVER, SPECIES_SKORUPI, SPECIES_HIPPOPOTAS,
    SPECIES_CARNIVINE, SPECIES_BURMY_SANDY, SPECIES_BURMY_TRASH,
    // Hisuian forms living in Sinnoh
    SPECIES_GROWLITHE_HISUI, SPECIES_VOLTORB_HISUI, SPECIES_QWILFISH_HISUI, SPECIES_SNEASEL_HISUI,
    SPECIES_ZORUA_HISUI, SPECIES_PETILIL, SPECIES_RUFFLET, SPECIES_GOOMY, SPECIES_BERGMITE,
    SPECIES_BASCULIN_WHITE_STRIPED, SPECIES_STANTLER,
};

static const struct SeWtPhase sPhases[SE_WT_COUNT][3] = {
    [SE_WT_SLATEPORT]  = { PHASE(sHoenn0, 15, 24), PHASE(sHoenn1, 25, 38), PHASE(sHoenn2, 40, 55) },
    [SE_WT_GOLDENROD]  = { PHASE(sJohto0, 45, 53), PHASE(sJohto1, 54, 62) },
    [SE_WT_VERMILION]  = { PHASE(sKanto0, 50, 56), PHASE(sKanto1, 57, 63) },
    [SE_WT_ONE_ISLAND] = { PHASE(sSevii0, 58, 63), PHASE(sSevii1, 64, 70) },
    [SE_WT_JUBILIFE]   = { PHASE(sSinnoh0, 47, 54), PHASE(sSinnoh1, 55, 63) },
};

static const u8 sOtNames[][PLAYER_NAME_LENGTH + 1] = {
    _("ALEX"), _("MIA"), _("KAI"), _("NORA"), _("LEO"), _("IRIS"), _("SAM"), _("LUNA"),
};

static u32 CountBadges(u32 first)
{
    u32 i, n = 0;
    for (i = 0; i < 8; i++)
        n += FlagGet(first + i);
    return n;
}

// -1 while the Pokéfan is not open yet, else the highest phase unlocked
static s32 GetPhase(u32 fan)
{
    switch (fan)
    {
    case SE_WT_SLATEPORT:
        if (!FlagGet(FLAG_DELIVERED_DEVON_GOODS)) // the Oceanic Museum incident is over
            return -1;
        if (FlagGet(FLAG_SYS_GAME_CLEAR))
            return 2;
        return CountBadges(FLAG_BADGE01_GET) >= 4 ? 1 : 0; // any 4 badges, in any order
    case SE_WT_GOLDENROD:
        if (!FlagGet(FLAG_SE_VISITED_GOLDENROD_CITY))
            return -1;
        return CountBadges(FLAG_JOHTO_BADGE1_GET) >= 4 ? 1 : 0;
    case SE_WT_VERMILION:
        if (!FlagGet(FLAG_WORLD_MAP_VERMILION_CITY))
            return -1;
        return CountBadges(FLAG_BADGE09_GET) >= 4 ? 1 : 0;
    case SE_WT_ONE_ISLAND:
        if (!FlagGet(FLAG_WORLD_MAP_ONE_ISLAND))
            return -1;
        // the Sevii story (FireRed's) is already over: reaching Seven Island, the farthest isle
        return FlagGet(FLAG_WORLD_MAP_SEVEN_ISLAND) ? 1 : 0;
    case SE_WT_JUBILIFE:
        if (!FlagGet(FLAG_SE_VISITED_JUBILIFE_CITY_SINNOH))
            return -1;
        return CountBadges(FLAG_SINNOH_BADGE1_GET) >= 4 ? 1 : 0;
    }
    return -1;
}

static bool32 IsClockWorking(void)
{
    if (VarGet(VAR_SE_WT_FLAGS) & (1 << 15)) // the player said the clock is stuck
        return FALSE;
    return (RtcGetErrorStatus() & RTC_ERR_FLAG_MASK) == 0;
}

static s32 GetToday(void)
{
    RtcCalcLocalTime();
    return gLocalTime.days;
}

static u16 BattlesSince(u32 fan)
{
    return VarGet(VAR_SE_BATTLES_DONE) - VarGet(VAR_SE_WT_BATTLES_0 + fan);
}

// Called when a battle on the field is over
void SE_CountCompletedBattle(void)
{
    VarSet(VAR_SE_BATTLES_DONE, VarGet(VAR_SE_BATTLES_DONE) + 1);
}

static u32 GetState(u32 fan)
{
    u16 flags = VarGet(VAR_SE_WT_FLAGS);
    bool32 tradedWithoutClock = (flags >> (5 + fan)) & 1;
    bool32 clock = IsClockWorking();

    if (GetPhase(fan) < 0)
        return SE_WT_STATE_LOCKED;
    if (!((flags >> fan) & 1))
        return SE_WT_STATE_READY;
    // traded with the clock and it still works: a later date
    if (!tradedWithoutClock && clock)
    {
        if (GetToday() > (s16)VarGet(VAR_SE_WT_DAY_0 + fan))
            return SE_WT_STATE_READY;
        return SE_WT_STATE_WAIT_DAY;
    }
    // no clock then or now: battles since that trade
    if (BattlesSince(fan) >= SE_WT_BATTLES_TO_RENEW)
        return SE_WT_STATE_READY;
    return SE_WT_STATE_WAIT_BATTLES;
}

// VAR_0x8000 = Pokéfan. STR_VAR_1 = battles still needed (WAIT_BATTLES).
u16 SE_WonderTradeState(void)
{
    u32 fan = gSpecialVar_0x8000;
    u32 state = GetState(fan);
    if (state == SE_WT_STATE_WAIT_BATTLES)
    {
        u32 left = SE_WT_BATTLES_TO_RENEW - BattlesSince(fan);
        u8 *dst = ConvertIntToDecimalStringN(gStringVar1, left, STR_CONV_MODE_LEFT_ALIGN, 2);
        StringCopy(dst, left == 1 ? COMPOUND_STRING(" more battle") : COMPOUND_STRING(" more battles"));
    }
    return state;
}

// TRUE when this save uses battles instead of the clock (chosen, or the clock is broken)
u16 SE_WonderTradeUsesBattles(void)
{
    return !IsClockWorking();
}

// The player says the clock is stuck (or works again). The records stay as they are.
void SE_WonderTradeToggleClockMode(void)
{
    VarSet(VAR_SE_WT_FLAGS, VarGet(VAR_SE_WT_FLAGS) ^ (1 << 15));
}

// VAR_0x8004 = party slot
u16 SE_WonderTradeCheckMon(void)
{
    u32 i, others = 0;
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];

    if (GetMonData(mon, MON_DATA_IS_EGG))
        return SE_WT_MON_EGG;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *other = &gParties[B_TRAINER_PLAYER][i];
        if (i == gSpecialVar_0x8004 || GetMonData(other, MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        if (!GetMonData(other, MON_DATA_IS_EGG) && GetMonData(other, MON_DATA_HP) != 0)
            others++;
    }
    if (others == 0)
        return SE_WT_MON_LAST;
    return SE_WT_MON_OK;
}

static bool32 IsTradeableSpecies(u16 species)
{
    return species != SPECIES_NONE && species < NUM_SPECIES && IsSpeciesEnabled(species)
        && !gSpeciesInfo[species].isRestrictedLegendary && !gSpeciesInfo[species].isSubLegendary && !gSpeciesInfo[species].isMythical
        && !gSpeciesInfo[species].isUltraBeast && !gSpeciesInfo[species].isParadox && !gSpeciesInfo[species].isTotem;
}

// Picks the incoming Pokémon of this Pokéfan's table (all phases unlocked so far; the newer
// phase is picked more often) and builds it in the partner's slot. VAR_0x8000 = Pokéfan,
// VAR_0x8004 = the player's slot. Returns FALSE (nothing changed) if no species is valid.
u16 SE_WonderTradeCreate(void)
{
    u32 fan = gSpecialVar_0x8000;
    s32 phase = GetPhase(fan);
    const struct SeWtPhase *p;
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    u32 tries, level, otId, offered;
    u16 species = SPECIES_NONE;
    u8 otGender, metLocation = METLOC_IN_GAME_TRADE;

    if (phase < 0)
        return FALSE;
    for (tries = 0; tries < 20 && !IsTradeableSpecies(species); tries++)
    {
        // half of the time the newest phase, else any phase unlocked
        s32 pick = (Random() % 2) ? phase : (s32)(Random() % (phase + 1));
        p = &sPhases[fan][pick];
        species = p->species[Random() % p->count];
    }
    if (!IsTradeableSpecies(species))
        return FALSE;

    // the level follows the Pokémon sent, inside the range of the current phase
    p = &sPhases[fan][phase];
    offered = GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_LEVEL);
    level = offered;
    if (level < p->minLevel)
        level = p->minLevel;
    if (level > p->maxLevel)
        level = p->maxLevel;

    otId = Random32();
    CreateMon(mon, species, level, Random32(), OTID_STRUCT_PRESET(otId));
    GiveMonInitialMoveset(mon);
    SetMonData(mon, MON_DATA_OT_NAME, sOtNames[Random() % ARRAY_COUNT(sOtNames)]);
    otGender = Random() % 2;
    SetMonData(mon, MON_DATA_OT_GENDER, &otGender);
    SetMonData(mon, MON_DATA_MET_LOCATION, &metLocation);
    CalculateMonStats(mon);
    gSeWonderTradeActive = TRUE;
    StringCopy(gStringVar2, GetSpeciesName(species));
    return TRUE;
}

// After the trade scene: the turn is used now, and only now
void SE_WonderTradeDone(void)
{
    u32 fan = gSpecialVar_0x8000;
    u16 flags = VarGet(VAR_SE_WT_FLAGS) | (1 << fan);

    if (!gSeWonderTradeActive)
        return;
    gSeWonderTradeActive = FALSE;
    if (IsClockWorking())
    {
        flags &= ~(1 << (5 + fan));
        VarSet(VAR_SE_WT_DAY_0 + fan, (u16)GetToday());
    }
    else
    {
        flags |= 1 << (5 + fan);
    }
    VarSet(VAR_SE_WT_BATTLES_0 + fan, VarGet(VAR_SE_BATTLES_DONE));
    VarSet(VAR_SE_WT_FLAGS, flags);
}

// For the hint: the received Pokémon's name, after the trade
void SE_WonderTradeBufferReceived(void)
{
    GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_NICKNAME, gStringVar2);
}

// For tests: the table of a phase
const u16 *SE_WonderTradeGetTable(u32 fan, u32 phase, u32 *count, u32 *minLevel, u32 *maxLevel)
{
    const struct SeWtPhase *p = &sPhases[fan][phase];
    *count = p->count;
    *minLevel = p->minLevel;
    *maxLevel = p->maxLevel;
    return p->species;
}

s32 SE_WonderTradeGetPhase(u32 fan)
{
    return GetPhase(fan);
}

// Super Emerald: the travel journal reads each Pokéfan's state (SE_WT_STATE_*) without changing it
u32 SE_WonderTradeFanState(u32 fan)
{
    return GetState(fan);
}
