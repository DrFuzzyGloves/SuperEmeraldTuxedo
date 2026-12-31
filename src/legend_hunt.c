#include "global.h"
#include "legend_hunt.h"
#include "battle.h"
#include "battle_setup.h"
#include "event_data.h"
#include "overworld.h"
#include "pokemon.h"
#include "random.h"
#include "region_map.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "strings.h"
#include "constants/characters.h"
#include "boss_roster.h"
#include "constants/tuning_values.h"
#include "pokedex.h"
#include "pokenav.h"
#include "wild_encounter.h"
#include "constants/flags.h"
#include "constants/rematches.h"
#include "constants/wild_families.h"
#include "constants/region_map_sections.h"
#include "constants/map_groups.h"
#include "regions.h"
#include "constants/regions.h"

// 0x4F drops a hunt record from before this roster, including 0x4E.
// The party and the dex stay. Only the hunt's own record is rebuilt.
#define LEGEND_HUNT_MAGIC 0x4F
#define LEGEND_HUNT_PRESSURE_START 50
#define LEGEND_HUNT_PRESSURE_STEP 1
#define LEGEND_HUNT_PRESSURE_ENCOUNTER 50
#define LEGEND_HUNT_PRESSURE_CAP 500
#define LEGEND_HUNT_ROLL_RANGE 1024
#define LEGEND_HUNT_SUB_CUTOFF 600
#define LEGEND_HUNT_LEGEND_CUTOFF 900
#define LEGEND_HUNT_RATING_CAP 10
#define LEGEND_HUNT_RATING_LEGEND 5
#define LEGEND_HUNT_RATING_MYTHICAL 10
#define LEGEND_HUNT_POINTS_SUB 1
#define LEGEND_HUNT_POINTS_LEGEND 2

enum {
    LEGEND_TIER_SUB,
    LEGEND_TIER_LEGEND,
    LEGEND_TIER_MYTHICAL,
};

// The save tracks 128 legends. 0xFF stays free for "no active hunt".
#define LEGEND_HUNT_MAX (LEGEND_HUNT_BIT_WORDS * 32)

  //================================================================//
 // - TTTT - Legend hunt                                            //
//================================================================//
// - TTTT2 - Legend Hunt - Roster
// T_5, T_6, and T_7 on the wild family sheet are this roster.
// The Pokémon offered is that family's spawn.
// A family stays in the pool until every national dex entry in its line is caught.
// Regirock, Regice, and Registeel stay locked until their story battle is won.
static bool8 IsLegendTier(u8 tier)
{
    return tier >= T_5 && tier <= T_7;
}

static u8 HuntTier(u8 familyTier)
{
    return familyTier - T_5;
}

static u16 StoryFlagFor(enum Species species)
{
    if (species == SPECIES_REGIROCK)
        return FLAG_DEFEATED_REGIROCK;
    if (species == SPECIES_REGICE)
        return FLAG_DEFEATED_REGICE;
    if (species == SPECIES_REGISTEEL)
        return FLAG_DEFEATED_REGISTEEL;
    if (species == SPECIES_ARTICUNO)
        return FLAG_FOUGHT_ARTICUNO;
    if (species == SPECIES_ZAPDOS)
        return FLAG_FOUGHT_ZAPDOS;
    if (species == SPECIES_MOLTRES)
        return FLAG_FOUGHT_MOLTRES;
    if (species == SPECIES_MEWTWO)
        return FLAG_FOUGHT_MEWTWO;
    if (species == SPECIES_GROUDON)
        return FLAG_DEFEATED_GROUDON;
    if (species == SPECIES_KYOGRE)
        return FLAG_DEFEATED_KYOGRE;
    if (species == SPECIES_RAYQUAZA)
        return FLAG_DEFEATED_RAYQUAZA;
    return 0;
}

static bool8 RegionChampion(u8 region)
{
    bool8 hoenn = FlagGet(FLAG_HOENN_CHAMPION);
    bool8 kanto = FlagGet(FLAG_KANTO_CHAMPION);
    bool8 johto = FlagGet(FLAG_SE_JOHTO_LEAGUE_CLEARED);
    bool8 sinnoh = FlagGet(FLAG_SE_SINNOH_LEAGUE_CLEARED);

    // Saves from before the regional clear flags still use the shared champion mark.
    if (!hoenn && !kanto && !johto && !sinnoh && FlagGet(FLAG_SYS_GAME_CLEAR))
        return TRUE;
    if (region == REGION_KANTO)
        return kanto;
    if (region == REGION_JOHTO)
        return johto;
    if (region == REGION_SINNOH)
        return sinnoh;
    return hoenn;
}

static bool8 HuntAllowsRegion(u8 region)
{
    bool8 hoenn = RegionChampion(REGION_HOENN);
    bool8 kanto = RegionChampion(REGION_KANTO);
    bool8 johto = RegionChampion(REGION_JOHTO);
    bool8 sinnoh = RegionChampion(REGION_SINNOH);

    if (hoenn && kanto && johto && sinnoh)
        return TRUE;
    if (region != GetCurrentRegion())
        return FALSE;
    return RegionChampion(region);
}

static u8 LegendRegionWeight(enum Species species)
{
    enum NationalDexOrder dex = SpeciesToNationalPokedexNum(species);
    u8 region = GetCurrentRegion();

    if (region == REGION_KANTO && dex >= NATIONAL_DEX_BULBASAUR && dex <= NATIONAL_DEX_MEW)
        return 5;
    if (region == REGION_HOENN && dex >= NATIONAL_DEX_TREECKO && dex <= NATIONAL_DEX_DEOXYS)
        return 5;
    return 1;
}

static u16 LegendHuntCount(void)
{
    u16 count = 0;
    u32 i;

    for (i = 0; i < gWildFamilyCount; i++)
    {
        if (IsLegendTier(gWildFamilies[i].tier))
            count++;
    }
    if (count > LEGEND_HUNT_MAX)
        count = LEGEND_HUNT_MAX;
    return count;
}

static const struct WildFamilyInfo *LegendAt(u8 index)
{
    u16 seen = 0;
    u32 i;

    for (i = 0; i < gWildFamilyCount; i++)
    {
        if (!IsLegendTier(gWildFamilies[i].tier))
            continue;
        if (seen == index)
            return &gWildFamilies[i];
        seen++;
        if (seen >= LEGEND_HUNT_MAX)
            break;
    }
    return NULL;
}

static enum Species LegendSpecies(u8 index)
{
    const struct WildFamilyInfo *family = LegendAt(index);

    if (family == NULL)
        return SPECIES_NONE;
    return family->spawn;
}

// One family can cover several national dex entries. Cosmog covers Cosmoem,
// Solgaleo, and Lunala. The family leaves the pool only when all of them are caught.
#define LEGEND_LINE_MAX 32
#define LEGEND_FORM_SCAN_MAX 96
#define LEGEND_EVO_SCAN_MAX 64

// These lists used to sit on the stack. The roll walks every legend in the
// tier, and that plus the script engine was enough to fall off the stack
// and reset to the title screen.
static EWRAM_DATA enum Species sCaughtLine[LEGEND_LINE_MAX] = {0};
static EWRAM_DATA enum NationalDexOrder sCaughtDex[LEGEND_LINE_MAX] = {0};
static EWRAM_DATA u8 sTierMatches[LEGEND_HUNT_MAX] = {0};
static EWRAM_DATA enum Species sRandomOptions[LEGEND_LINE_MAX] = {0};
static EWRAM_DATA enum Species sForwardLine[LEGEND_LINE_MAX] = {0};
static EWRAM_DATA u8 sForwardDepth[LEGEND_LINE_MAX] = {0};
static EWRAM_DATA enum Species sForwardWave[LEGEND_LINE_MAX] = {0};
static EWRAM_DATA enum Species sOpenSiblings[LEGEND_LINE_MAX] = {0};
static EWRAM_DATA enum Species sOpenLine[LEGEND_LINE_MAX] = {0};

static bool8 LineHasSpecies(const enum Species *line, u8 count, enum Species species)
{
    u8 i;

    for (i = 0; i < count; i++)
    {
        if (line[i] == species)
            return TRUE;
    }
    return FALSE;
}

static bool8 PointerInRom(const void *ptr)
{
    u32 addr = (u32)ptr;

    return addr >= 0x08000000 && addr < 0x0A000000;
}

static u16 NationalDexOf(enum Species species)
{
    if (species == SPECIES_NONE || species >= NUM_SPECIES)
        return NATIONAL_DEX_NONE;
    if (gSpeciesInfo[species].baseHP == 0)
        return NATIONAL_DEX_NONE;
    return gSpeciesInfo[species].natDexNum;
}

static u8 PushLineSpecies(enum Species *line, u8 count, enum Species species)
{
    if (species == SPECIES_NONE || species >= NUM_SPECIES)
        return count;
    // A form with no base data trips the species check and resets the game.
    if (gSpeciesInfo[species].baseHP == 0)
        return count;
    if (LineHasSpecies(line, count, species))
        return count;
    if (count >= LEGEND_LINE_MAX)
        return count;
    line[count] = species;
    return count + 1;
}

static void PushSheetForms(const struct WildFamilyInfo *family, enum Species *line, u8 *count)
{
    u32 i;

    if (PointerInRom(family->forms))
    {
        for (i = 0; i < LEGEND_FORM_SCAN_MAX && family->forms[i].species != SPECIES_NONE; i++)
            *count = PushLineSpecies(line, *count, family->forms[i].species);
    }

    if (!PointerInRom(family->stageForms))
        return;

    for (i = 0; i < LEGEND_FORM_SCAN_MAX && family->stageForms[i].stage != SPECIES_NONE; i++)
    {
        const struct WildFamilyForm *forms = family->stageForms[i].forms;
        u32 j;

        *count = PushLineSpecies(line, *count, family->stageForms[i].stage);
        if (!PointerInRom(forms))
            continue;
        for (j = 0; j < LEGEND_FORM_SCAN_MAX && forms[j].species != SPECIES_NONE; j++)
            *count = PushLineSpecies(line, *count, forms[j].species);
    }
}

static u8 BuildFamilyLine(const struct WildFamilyInfo *family, enum Species *line)
{
    u8 count = 0;
    u8 i;

    if (family == NULL)
        return 0;

    count = PushLineSpecies(line, count, family->spawn);
    PushSheetForms(family, line, &count);

    for (i = 0; i < count; i++)
    {
        const struct Evolution *evolutions;
        u32 j;

        if (line[i] >= NUM_SPECIES || gSpeciesInfo[line[i]].baseHP == 0)
            continue;
        evolutions = GetSpeciesEvolutions(line[i]);
        if (!PointerInRom(evolutions))
            continue;
        for (j = 0; j < LEGEND_EVO_SCAN_MAX && evolutions[j].method != EVOLUTIONS_END; j++)
        {
            if (evolutions[j].method == EVO_NONE)
                continue;
            count = PushLineSpecies(line, count, evolutions[j].targetSpecies);
        }
    }
    return count;
}

static bool8 FamilyLineCaught(const struct WildFamilyInfo *family)
{
    enum Species *line = sCaughtLine;
    enum NationalDexOrder *dex = sCaughtDex;
    enum NationalDexOrder spawnDex;
    u8 count;
    u8 dexCount = 0;
    u8 i;

    if (family == NULL)
        return FALSE;
    // The spawn is still open, so the family stays huntable. The species
    // check used here resets to the title screen, so the dex number is read
    // directly.
    spawnDex = NationalDexOf(family->spawn);
    if (spawnDex != NATIONAL_DEX_NONE && spawnDex <= NATIONAL_DEX_COUNT
     && !GetSetPokedexFlag(spawnDex, FLAG_GET_CAUGHT))
        return FALSE;

    count = BuildFamilyLine(family, line);
    if (count == 0)
        return FALSE;

    for (i = 0; i < count; i++)
    {
        enum NationalDexOrder num = NationalDexOf(line[i]);
        u8 k;
        bool8 noted = FALSE;

        if (num == NATIONAL_DEX_NONE || num > NATIONAL_DEX_COUNT)
            continue;
        for (k = 0; k < dexCount; k++)
        {
            if (dex[k] == num)
            {
                noted = TRUE;
                break;
            }
        }
        if (!noted && dexCount < LEGEND_LINE_MAX)
            dex[dexCount++] = num;
    }

    if (dexCount == 0)
        return FALSE;

    for (i = 0; i < dexCount; i++)
    {
        if (!GetSetPokedexFlag(dex[i], FLAG_GET_CAUGHT))
            return FALSE;
    }
    return TRUE;
}

STATIC_ASSERT(LEGEND_HUNT_MAX < LEGEND_HUNT_NONE, LegendHuntIndexMustLeaveNoneFree);
STATIC_ASSERT(sizeof(struct LegendHuntSave) == 40, LegendHuntSaveMustStayInDexFiller);

static const u8 sText_WasSeenAt[] = _(" was seen at\n");
static const u8 sText_Period[] = _(".");

static EWRAM_DATA bool8 sLegendHuntBattle = FALSE;
static EWRAM_DATA u16 sHuntSpecies = SPECIES_NONE;
static u8 sRolledOption[2];
static u16 sRolledZone[2];

static const u8 sCascade[3][3] =
{
    { LEGEND_TIER_SUB,    LEGEND_TIER_LEGEND,   LEGEND_TIER_MYTHICAL },
    { LEGEND_TIER_LEGEND, LEGEND_TIER_MYTHICAL, LEGEND_TIER_SUB },
    { LEGEND_TIER_MYTHICAL, LEGEND_TIER_LEGEND, LEGEND_TIER_SUB },
};

static u16 CurrentMap(void)
{
    return ((u16)(u8)gSaveBlock1Ptr->location.mapGroup << 8) | (u8)gSaveBlock1Ptr->location.mapNum;
}

static u8 ZoneMapSection(u16 zone)
{
    const struct MapHeader *header = NULL;

    if ((zone >> 8) < MAP_GROUPS_COUNT)
        header = Overworld_GetMapHeaderByGroupAndId(zone >> 8, zone & 0xFF);
    if (!PointerInRom(header))
        return MAPSEC_NONE;
    return header->regionMapSectionId;
}

// The hint names a place, such as Meteor Falls. Every map that shares that
// name is the hunt area, so one room is not the only place it can appear.
// A single map, such as Route 101, is unchanged.
static bool8 InHuntArea(u16 zone)
{
    u8 target = ZoneMapSection(zone);

    if (target >= MAPSEC_NONE || target == MAPSEC_DYNAMIC || target == MAPSEC_SPECIAL_AREA)
        return CurrentMap() == zone;
    return gMapHeader.regionMapSectionId == target;
}

static bool8 HuntBit(const u32 *words, u8 index)
{
    return (words[index >> 5] >> (index & 31)) & 1;
}

static void HuntSetBit(u32 *words, u8 index)
{
    words[index >> 5] |= 1u << (index & 31);
}

static bool8 SpeciesIsWater(enum Species species)
{
    return GetSpeciesType(species, 0) == TYPE_WATER
        || GetSpeciesType(species, 1) == TYPE_WATER;
}

static bool8 HeaderHasLand(const struct WildPokemonHeader *header)
{
    u32 time;

    for (time = 0; time < TIMES_OF_DAY_COUNT; time++)
    {
        if (header->encounterTypes[time].landMonsInfo != NULL
         || header->encounterTypes[time].rockSmashMonsInfo != NULL
         || header->encounterTypes[time].hiddenMonsInfo != NULL)
            return TRUE;
    }
    return FALSE;
}

static bool8 HeaderHasWater(const struct WildPokemonHeader *header)
{
    u32 time;

    for (time = 0; time < TIMES_OF_DAY_COUNT; time++)
    {
        if (header->encounterTypes[time].waterMonsInfo != NULL
         || header->encounterTypes[time].fishingMonsInfo != NULL)
            return TRUE;
    }
    return FALSE;
}

// Places that vanish, lock behind the story, or are safari-only stay out of
// the hunt pool so a legend is never parked somewhere the player cannot keep.
static bool8 HeaderExcludedFromLegendHunt(const struct WildPokemonHeader *header)
{
    const struct MapHeader *mapHeader;
    u8 section;

    mapHeader = Overworld_GetMapHeaderByGroupAndId(header->mapGroup, header->mapNum);
    if (!PointerInRom(mapHeader))
        return TRUE;

    section = mapHeader->regionMapSectionId;
    switch (section)
    {
    case MAPSEC_SAFARI_ZONE:
    case MAPSEC_KANTO_SAFARI_ZONE:
    case MAPSEC_MIRAGE_TOWER:
    case MAPSEC_MIRAGE_ISLAND:
    case MAPSEC_CAVE_OF_ORIGIN:
    case MAPSEC_ALTERING_CAVE:
    case MAPSEC_ALTERING_CAVE_FRLG:
    case MAPSEC_DESERT_UNDERPASS:
    case MAPSEC_MARINE_CAVE:
    case MAPSEC_SOUTHERN_ISLAND:
        return TRUE;
    default:
        return FALSE;
    }
}

static bool8 HeaderEligibleForLegendHunt(const struct WildPokemonHeader *header, bool8 water)
{
    const struct MapHeader *mapHeader;

    if (HeaderExcludedFromLegendHunt(header))
        return FALSE;

    mapHeader = Overworld_GetMapHeaderByGroupAndId(header->mapGroup, header->mapNum);
    if (!PointerInRom(mapHeader))
        return FALSE;
    if (!HuntAllowsRegion(GetRegionForSectionId(mapHeader->regionMapSectionId)))
        return FALSE;

    return water ? HeaderHasWater(header) : HeaderHasLand(header);
}

// Water legends are sent to a place that has surf or fishing.
// Every other legend is sent to a place that has grass, a cave, or rock smash.
// The saved map is only a representative of that place. The whole named area
// can roll the legend, on every wild table there.
// - TTTT3 - Legend Hunt - Water zones and land zones
static u16 PickZone(bool8 water)
{
    u16 count = 0;
    u16 pick;
    u32 i;

    for (i = 0; i < 512 && GetWildMonHeaders()[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
    {
        if (HeaderEligibleForLegendHunt(&GetWildMonHeaders()[i], water))
            count++;
    }

    if (count == 0)
        return GetCurrentRegion() == REGION_KANTO ? MAP_ROUTE1 : MAP_ROUTE101;

    pick = Random() % count;
    for (i = 0; i < 512 && GetWildMonHeaders()[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
    {
        if (HeaderEligibleForLegendHunt(&GetWildMonHeaders()[i], water))
        {
            if (pick == 0)
                return ((u16)GetWildMonHeaders()[i].mapGroup << 8) | GetWildMonHeaders()[i].mapNum;
            pick--;
        }
    }
    return MAP_ROUTE101;
}

static u8 *CopyBounded(u8 *dest, const u8 *src, u16 max)
{
    u16 i = 0;

    if (max == 0)
        return dest;
    if (src != NULL)
    {
        while (i + 1 < max && src[i] != EOS)
        {
            dest[i] = src[i];
            i++;
        }
    }
    dest[i] = EOS;
    return dest + i;
}

static u8 *BufferZoneName(u8 *dest, u16 zone, u16 max)
{
    const struct MapHeader *header = NULL;
    const u8 *name = NULL;

    if ((zone >> 8) < MAP_GROUPS_COUNT)
        header = Overworld_GetMapHeaderByGroupAndId(zone >> 8, zone & 0xFF);
    if (PointerInRom(header) && header->regionMapSectionId < MAPSEC_NONE)
        name = gRegionMapEntries[header->regionMapSectionId].name;
    if (!PointerInRom(name))
        name = gText_None;
    return CopyBounded(dest, name, max);
}

static void EnsureInit(void)
{
    struct LegendHuntSave *save = &gSaveBlock1Ptr->legendHunt;
    u32 i;

    if (save->magic == LEGEND_HUNT_MAGIC)
        return;

    memset(save, 0, sizeof(*save));
    save->active = LEGEND_HUNT_NONE;
    save->pressure = LEGEND_HUNT_PRESSURE_START;
    for (i = 0; i < LegendHuntCount(); i++)
    {
        u16 flag = StoryFlagFor(LegendSpecies(i));

        if (flag == 0 || FlagGet(flag))
            HuntSetBit(save->unlocked, i);
    }
    save->magic = LEGEND_HUNT_MAGIC;
}

static bool8 TierAllowed(u8 tier, u8 rating)
{
    if (tier == LEGEND_TIER_LEGEND)
        return rating >= LEGEND_HUNT_RATING_LEGEND;
    if (tier == LEGEND_TIER_MYTHICAL)
        return rating >= LEGEND_HUNT_RATING_MYTHICAL;
    return TRUE;
}

static bool8 IsSelectable(u8 index, u8 exclude)
{
    struct LegendHuntSave *save = &gSaveBlock1Ptr->legendHunt;
    u16 flag;

    if (index == exclude || index == save->active)
        return FALSE;
    if (FamilyLineCaught(LegendAt(index)))
        return FALSE;
    flag = StoryFlagFor(LegendSpecies(index));
    if (flag != 0)
    {
        // Static legends enter the pool only after that story battle is won or caught.
        if (!HuntBit(save->unlocked, index) || !FlagGet(flag))
            return FALSE;
    }
    else if (!HuntBit(save->unlocked, index))
    {
        return FALSE;
    }
    return TierAllowed(HuntTier(LegendAt(index)->tier), save->rating);
}

static s32 PickFromTier(u8 tier, u8 exclude)
{
    u16 totalWeight = 0;
    u16 roll;
    u16 total = LegendHuntCount();
    u32 i;

    for (i = 0; i < total; i++)
    {
        if (HuntTier(LegendAt(i)->tier) == tier && IsSelectable(i, exclude))
            totalWeight += LegendRegionWeight(LegendSpecies(i));
    }

    if (totalWeight == 0)
        return -1;

    roll = Random() % totalWeight;
    for (i = 0; i < total; i++)
    {
        u8 weight;

        if (HuntTier(LegendAt(i)->tier) != tier || !IsSelectable(i, exclude))
            continue;
        weight = LegendRegionWeight(LegendSpecies(i));
        if (roll < weight)
            return i;
        roll -= weight;
    }
    return -1;
}

// - TTTT5 - Legend Hunt - Roll and tier gates
// The tier is rolled first. A family whose national dex line is already
// complete is left out, and the name is rolled from whoever remains.
// An empty tier walks on through the cascade.
static s32 RollOne(u8 exclude)
{
    u16 roll = Random() % LEGEND_HUNT_ROLL_RANGE;
    u8 start;
    u32 i;

    if (roll <= LEGEND_HUNT_SUB_CUTOFF)
        start = LEGEND_TIER_SUB;
    else if (roll <= LEGEND_HUNT_LEGEND_CUTOFF)
        start = LEGEND_TIER_LEGEND;
    else
        start = LEGEND_TIER_MYTHICAL;

    for (i = 0; i < ARRAY_COUNT(sCascade[0]); i++)
    {
        u8 tier = sCascade[start][i];
        s32 pick;

        if (!TierAllowed(tier, gSaveBlock1Ptr->legendHunt.rating))
            continue;
        pick = PickFromTier(tier, exclude);
        if (pick >= 0)
            return pick;
    }
    return -1;
}

static s32 FindSpecies(enum Species species)
{
    u16 total = LegendHuntCount();
    u32 i;

    for (i = 0; i < total; i++)
    {
        if (LegendSpecies(i) == species)
            return i;
    }
    return -1;
}

// - TTTT6 - Legend Hunt - Catch and rating
// The caught bit means this family already paid its rating.
// It does not keep the family out of a later hunt. The dex does that.
static void MarkCaught(u8 index)
{
    struct LegendHuntSave *save = &gSaveBlock1Ptr->legendHunt;
    u8 points = 0;

    if (HuntBit(save->caught, index))
        return;

    HuntSetBit(save->caught, index);
    if (save->active == index)
        save->active = LEGEND_HUNT_NONE;

    if (save->rating >= LEGEND_HUNT_RATING_CAP)
        return;

    {
        const struct WildFamilyInfo *family = LegendAt(index);

        if (family == NULL)
            return;
        if (HuntTier(family->tier) == LEGEND_TIER_SUB)
            points = LEGEND_HUNT_POINTS_SUB;
        else if (HuntTier(family->tier) == LEGEND_TIER_LEGEND)
            points = LEGEND_HUNT_POINTS_LEGEND;
    }

    if (save->rating + points > LEGEND_HUNT_RATING_CAP)
        save->rating = LEGEND_HUNT_RATING_CAP;
    else
        save->rating += points;
}

// - TTTT4 - Legend Hunt - Pressure from steps
void LegendHunt_OnStep(void)
{
    struct LegendHuntSave *save;

    EnsureInit();
    save = &gSaveBlock1Ptr->legendHunt;
    if (save->active == LEGEND_HUNT_NONE)
        return;
    if (save->pressure < LEGEND_HUNT_PRESSURE_CAP)
        save->pressure += LEGEND_HUNT_PRESSURE_STEP;
}

// - TTTT10 - Legend Hunt - Story reset clears the hunt
// - RRRR12 - R.E.S.E.T. Systems - Clears the active legend hunt
void LegendHunt_OnStoryReset(void)
{
    struct LegendHuntSave *save;

    save = &gSaveBlock1Ptr->legendHunt;
    // Rebuild unlocks from the flags left after the reset wipe.
    save->magic = 0;
    EnsureInit();
    save = &gSaveBlock1Ptr->legendHunt;
    memset(save->caught, 0, sizeof(save->caught));
    save->active = LEGEND_HUNT_NONE;
    save->zone = 0;
    save->pressure = LEGEND_HUNT_PRESSURE_START;
    sLegendHuntBattle = FALSE;
}

// - TTTT11 - Legend Hunt - A story win unlocks that legend
void LegendHunt_OnBattleEnd(void)
{
    EnsureInit();

    if (sLegendHuntBattle)
    {
        s32 index = FindSpecies(sHuntSpecies);

        if (gBattleOutcome == B_OUTCOME_CAUGHT && index >= 0)
            MarkCaught(index);
        else if ((gBattleOutcome == B_OUTCOME_WON || gBattleOutcome == B_OUTCOME_CAUGHT) && index >= 0
              && StoryFlagFor(sHuntSpecies) != 0 && FlagGet(StoryFlagFor(sHuntSpecies)))
            HuntSetBit(gSaveBlock1Ptr->legendHunt.unlocked, index);
        else if (gBattleOutcome == B_OUTCOME_WON)
            gSaveBlock1Ptr->legendHunt.active = LEGEND_HUNT_NONE;

        sLegendHuntBattle = FALSE;
        sHuntSpecies = SPECIES_NONE;
        return;
    }

    if ((gBattleTypeFlags & BATTLE_TYPE_LEGENDARY)
     && (gBattleOutcome == B_OUTCOME_WON || gBattleOutcome == B_OUTCOME_CAUGHT))
    {
        enum Species species = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES);
        s32 index = FindSpecies(species);

        if (index >= 0 && StoryFlagFor(species) != 0)
            HuntSetBit(gSaveBlock1Ptr->legendHunt.unlocked, index);
    }
}

// - TTTT9 - Legend Hunt - Evolution follows the open dex entry
// The normal evolve and devolve runs first. If that stage is already caught,
// the other branch is used, then a later stage, then an earlier one.
static bool8 DexCaught(enum Species species)
{
    enum NationalDexOrder num = SpeciesToNationalPokedexNum(species);

    if (num == NATIONAL_DEX_NONE || num > NATIONAL_DEX_COUNT)
        return TRUE;
    return GetSetPokedexFlag(num, FLAG_GET_CAUGHT) != 0;
}

static enum Species RandomOpenSpecies(const enum Species *list, u8 count, enum Species skipDexOf)
{
    enum NationalDexOrder skip = (skipDexOf == SPECIES_NONE) ? NATIONAL_DEX_NONE : SpeciesToNationalPokedexNum(skipDexOf);
    enum Species *options = sRandomOptions;
    u8 n = 0;
    u8 i;

    for (i = 0; i < count; i++)
    {
        enum NationalDexOrder num = SpeciesToNationalPokedexNum(list[i]);

        if (list[i] == SPECIES_NONE || num == NATIONAL_DEX_NONE || num > NATIONAL_DEX_COUNT)
            continue;
        if (skip != NATIONAL_DEX_NONE && num == skip)
            continue;
        if (GetSetPokedexFlag(num, FLAG_GET_CAUGHT))
            continue;
        if (n < LEGEND_LINE_MAX)
            options[n++] = list[i];
    }

    if (n == 0)
        return SPECIES_NONE;
    return options[Random() % n];
}

static u8 SiblingSpecies(enum Species landed, enum Species *out)
{
    enum Species pre = GetSpeciesPreEvolution(landed);
    const struct Evolution *evolutions;
    enum NationalDexOrder landedDex;
    u8 count = 0;
    u32 j;

    if (pre == SPECIES_NONE)
        return 0;

    evolutions = GetSpeciesEvolutions(pre);
    if (evolutions == NULL)
        return 0;

    landedDex = SpeciesToNationalPokedexNum(landed);
    for (j = 0; evolutions[j].method != EVOLUTIONS_END && count < LEGEND_LINE_MAX && j < LEGEND_EVO_SCAN_MAX; j++)
    {
        enum Species target = evolutions[j].targetSpecies;

        if (evolutions[j].method == EVO_NONE || target == SPECIES_NONE)
            continue;
        if (SpeciesToNationalPokedexNum(target) == landedDex)
            continue;
        count = PushLineSpecies(out, count, target);
    }
    return count;
}

static enum Species OpenSpeciesForward(enum Species landed)
{
    enum Species *line = sForwardLine;
    u8 *depth = sForwardDepth;
    u8 count = 0;
    u8 i;
    u8 d;

    count = PushLineSpecies(line, count, landed);
    depth[0] = 0;

    for (i = 0; i < count; i++)
    {
        const struct Evolution *evolutions = GetSpeciesEvolutions(line[i]);
        u32 j;

        if (evolutions == NULL)
            continue;
        for (j = 0; j < LEGEND_EVO_SCAN_MAX && evolutions[j].method != EVOLUTIONS_END; j++)
        {
            u8 before;

            if (evolutions[j].method == EVO_NONE)
                continue;
            before = count;
            count = PushLineSpecies(line, count, evolutions[j].targetSpecies);
            if (count > before)
                depth[count - 1] = depth[i] + 1;
        }
    }

    for (d = 1; d < LEGEND_LINE_MAX; d++)
    {
        enum Species *wave = sForwardWave;
        u8 waveCount = 0;
        enum Species pick;

        for (i = 0; i < count; i++)
        {
            if (depth[i] == d && waveCount < LEGEND_LINE_MAX)
                wave[waveCount++] = line[i];
        }
        pick = RandomOpenSpecies(wave, waveCount, landed);
        if (pick != SPECIES_NONE)
            return pick;
    }
    return SPECIES_NONE;
}

static enum Species OpenSpeciesBackward(enum Species landed)
{
    enum Species current = landed;
    u8 guard;

    for (guard = 0; guard < LEGEND_LINE_MAX; guard++)
    {
        enum Species pre = GetSpeciesPreEvolution(current);

        if (pre == SPECIES_NONE || pre == current)
            break;
        if (!DexCaught(pre))
            return pre;
        current = pre;
    }
    return SPECIES_NONE;
}

static enum Species SpeciesForOpenDex(const struct WildFamilyInfo *family, enum Species landed)
{
    enum Species *siblings = sOpenSiblings;
    enum Species *line = sOpenLine;
    enum Species pick;
    u8 count;

    if (landed == SPECIES_NONE || !DexCaught(landed))
        return landed;

    count = SiblingSpecies(landed, siblings);
    pick = RandomOpenSpecies(siblings, count, landed);
    if (pick != SPECIES_NONE)
        return pick;

    pick = OpenSpeciesForward(landed);
    if (pick != SPECIES_NONE)
        return pick;

    pick = OpenSpeciesBackward(landed);
    if (pick != SPECIES_NONE)
        return pick;

    count = BuildFamilyLine(family, line);
    pick = RandomOpenSpecies(line, count, landed);
    if (pick != SPECIES_NONE)
        return pick;
    return landed;
}

static void SetHuntMonSpecies(struct Pokemon *mon, enum Species species)
{
    u16 current = GetMonData(mon, MON_DATA_SPECIES);
    u16 speciesId = species;
    u16 maxHP;

    if (species == SPECIES_NONE || speciesId == current)
        return;

    SetMonData(mon, MON_DATA_SPECIES, &speciesId);
    CalculateMonStats(mon);
    maxHP = GetMonData(mon, MON_DATA_MAX_HP);
    SetMonData(mon, MON_DATA_HP, &maxHP);
    SetMonData(mon, MON_DATA_NICKNAME, gSpeciesInfo[species].speciesName);
    GiveMonInitialMoveset(mon);
}

static void ApplyLegendHuntEvolution(struct Pokemon *mon, const struct WildFamilyInfo *family)
{
    enum Species before = GetMonData(mon, MON_DATA_SPECIES);
    enum Species landed;
    enum Species forced;

    ApplyDynamicEvolution(mon, EVO_ZERO_LEVEL_WILD);

    landed = GetMonData(mon, MON_DATA_SPECIES);
    forced = SpeciesForOpenDex(family, landed);
    if (forced != landed)
        SetHuntMonSpecies(mon, forced);
    else if (landed != before)
        GiveMonInitialMoveset(mon);
}

// - TTTT7 - Legend Hunt - Appears in a wild battle
bool8 LegendHunt_ClaimWildBattle(void)
{
    struct LegendHuntSave *save;
    enum Species species;
    u16 next;

    EnsureInit();
    save = &gSaveBlock1Ptr->legendHunt;
    if (save->active == LEGEND_HUNT_NONE || save->active >= LegendHuntCount())
        return FALSE;
    if (FamilyLineCaught(LegendAt(save->active)))
    {
        save->active = LEGEND_HUNT_NONE;
        save->zone = 0;
        return FALSE;
    }
    if (!InHuntArea(save->zone))
        return FALSE;

    species = LegendSpecies(save->active);

    next = save->pressure;
    if (save->pressure < LEGEND_HUNT_PRESSURE_CAP)
    {
        u16 raised = save->pressure + LEGEND_HUNT_PRESSURE_ENCOUNTER;
        save->pressure = (raised > LEGEND_HUNT_PRESSURE_CAP) ? LEGEND_HUNT_PRESSURE_CAP : raised;
    }

    if ((Random() % LEGEND_HUNT_ROLL_RANGE) >= next)
        return FALSE;

    sHuntSpecies = species;
    sLegendHuntBattle = TRUE;
    CreateScriptedWildMon(sHuntSpecies, 40, ITEM_NONE);
    ApplyLegendHuntEvolution(&gParties[B_TRAINER_OPPONENT_A][0], LegendAt(save->active));
    BattleSetup_StartLegendaryBattle();
    return TRUE;
}

// - TTTT8 - Legend Hunt - Ball block and run off
// - LLLL1 - Legendary battles outside the hunt: balls fail (story legends)
bool8 LegendHunt_BlocksBall(void)
{
    return (gBattleTypeFlags & BATTLE_TYPE_LEGENDARY) && !sLegendHuntBattle;
}

bool8 LegendHunt_IsHuntBattle(void)
{
    return sLegendHuntBattle;
}

// - TTTT8 - Legend runs off
bool8 LegendHunt_FoeShouldRunOff(u32 battler)
{
    if (IsOnPlayerSide((enum BattlerId)battler))
        return FALSE;
    return (gBattleTypeFlags & BATTLE_TYPE_LEGENDARY) != 0;
}

void Special_LegendHunt_HasActive(void)
{
    EnsureInit();
    gSpecialVar_Result = gSaveBlock1Ptr->legendHunt.active != LEGEND_HUNT_NONE;
}

void Special_LegendHunt_CurrentRegionReady(void)
{
    EnsureInit();
    gSpecialVar_Result = RegionChampion(GetCurrentRegion());
}

void Special_LegendHunt_BufferActive(void)
{
    u8 active;

    EnsureInit();
    active = gSaveBlock1Ptr->legendHunt.active;
    if (active < LegendHuntCount())
    {
        StringCopy(gStringVar1, GetSpeciesName(LegendSpecies(active)));
        BufferZoneName(gStringVar2, gSaveBlock1Ptr->legendHunt.zone, 32);
    }
    else
    {
        StringCopy(gStringVar1, gText_None);
        StringCopy(gStringVar2, gText_None);
    }
}

void Special_LegendHunt_Abandon(void)
{
    EnsureInit();
    gSaveBlock1Ptr->legendHunt.active = LEGEND_HUNT_NONE;
    gSaveBlock1Ptr->legendHunt.zone = 0;
}

void Special_LegendHunt_RollOptions(void)
{
    s32 first;
    s32 second;

    EnsureInit();
    sRolledOption[0] = LEGEND_HUNT_NONE;
    sRolledOption[1] = LEGEND_HUNT_NONE;
    sRolledZone[0] = 0;
    sRolledZone[1] = 0;

    first = RollOne(LEGEND_HUNT_NONE);
    if (first < 0)
    {
        gSpecialVar_Result = 0;
        return;
    }

    sRolledOption[0] = first;
    sRolledZone[0] = PickZone(SpeciesIsWater(LegendSpecies(first)));
    CopyBounded(gStringVar1, GetSpeciesName(LegendSpecies(first)), POKEMON_NAME_LENGTH + 1);
    BufferZoneName(gStringVar2, sRolledZone[0], 32);

    second = RollOne(first);
    if (second < 0)
    {
        gSpecialVar_Result = 1;
        return;
    }

    sRolledOption[1] = second;
    sRolledZone[1] = PickZone(SpeciesIsWater(LegendSpecies(second)));
    {
        u8 *end = CopyBounded(gStringVar3, GetSpeciesName(LegendSpecies(second)), POKEMON_NAME_LENGTH + 1);
        u16 used;

        end = CopyBounded(end, sText_WasSeenAt, 24);
        used = end - gStringVar3;
        if (used < 0xFE)
            end = BufferZoneName(end, sRolledZone[1], 0xFF - used);
        CopyBounded(end, sText_Period, 2);
    }
    gSpecialVar_Result = 2;
}

void Special_LegendHunt_BufferChoices(void)
{
    if (sRolledOption[0] < LegendHuntCount())
        StringCopy(gStringVar1, GetSpeciesName(LegendSpecies(sRolledOption[0])));
    if (sRolledOption[1] < LegendHuntCount())
        StringCopy(gStringVar2, GetSpeciesName(LegendSpecies(sRolledOption[1])));
}

void Special_LegendHunt_Begin(void)
{
    u8 which = gSpecialVar_0x8004;
    u8 index;

    EnsureInit();
    if (which > 1)
        which = 0;
    index = sRolledOption[which];
    if (index >= LegendHuntCount())
    {
        gSpecialVar_Result = 0;
        return;
    }

    gSaveBlock1Ptr->legendHunt.active = index;
    gSaveBlock1Ptr->legendHunt.zone = sRolledZone[which];
    gSaveBlock1Ptr->legendHunt.pressure = LEGEND_HUNT_PRESSURE_START;
    StringCopy(gStringVar1, GetSpeciesName(LegendSpecies(index)));
    BufferZoneName(gStringVar2, sRolledZone[which], 32);
    gSpecialVar_Result = 1;
}

bool8 LegendHunt_CopyActiveArea(u8 *dest, u16 max)
{
    u8 active;

    EnsureInit();
    active = gSaveBlock1Ptr->legendHunt.active;
    if (active >= LegendHuntCount())
    {
        if (max != 0)
            dest[0] = EOS;
        return FALSE;
    }

    BufferZoneName(dest, gSaveBlock1Ptr->legendHunt.zone, max);
    return TRUE;
}

static bool8 IsRegularMatchCall(u32 rematchIndex)
{
    return rematchIndex < REMATCH_TABLE_ENTRIES
        && !MatchCall_HasRematchId(rematchIndex)
        && FlagGet(TRAINER_REGISTERED_FLAGS_START + rematchIndex);
}

// Ian always gets a Match Call slot. A full list drops one ordinary
// trainer, never a story contact.
void Special_LegendHunt_RegisterIan(void)
{
#if IS_FRLG
    // Match Call researcher contact is Emerald-only.
    return;
#else
    u32 specials = 1;
    u32 regulars = 0;
    u32 i;

    if (FlagGet(FLAG_REGISTERED_RESEARCHER_IAN))
        return;

    for (i = 0; i < MC_HEADER_COUNT; i++)
    {
        if (i != MC_HEADER_IAN && MatchCall_GetEnabled(i))
            specials++;
    }

    for (i = 0; i < REMATCH_TABLE_ENTRIES; i++)
    {
        if (IsRegularMatchCall(i))
            regulars++;
    }

    while (specials + regulars > MAX_REMATCH_ENTRIES - 1 && regulars > 0)
    {
        u32 pick = Random() % regulars;
        u32 seen = 0;

        for (i = 0; i < REMATCH_TABLE_ENTRIES; i++)
        {
            if (!IsRegularMatchCall(i))
                continue;
            if (seen == pick)
            {
                FlagClear(TRAINER_REGISTERED_FLAGS_START + i);
                regulars--;
                break;
            }
            seen++;
        }
    }

    FlagSet(FLAG_REGISTERED_RESEARCHER_IAN);
#endif
}
