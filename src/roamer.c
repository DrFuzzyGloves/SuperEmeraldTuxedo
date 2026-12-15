#include "global.h"
#include "event_data.h"
#include "ow_abilities.h"
#include "overworld.h"
#include "pokemon.h"
#include "pokedex.h"
#include "constants/region_map_sections.h"
#include "random.h"
#include "roamer.h"
#include "regions.h"

// Despite having a variable to track it, the roamer is
// hard-coded to only ever be in map group 0
#define ROAMER_MAP_GROUP 0

enum
{
    MAP_GRP, // map group
    MAP_NUM, // map number
};

#define ROAMER(index) GetRoamer(index)

// Super Emerald: the first roamer keeps its place in SaveBlock1, extra ones are appended
struct Roamer *GetRoamer(u32 index)
{
    if (index < ROAMER_COUNT_SAVE1)
        return &gSaveBlock1Ptr->roamer[index];
    if (index < LEGACY_ROAMER_COUNT)
        return &gSaveBlock1Ptr->roamerExt[index - ROAMER_COUNT_SAVE1];
    return &gSaveBlock3Ptr->sinnohRoamers[index - LEGACY_ROAMER_COUNT];
}
EWRAM_DATA static u8 sLocationHistory[ROAMER_COUNT][3][2] = {0};
EWRAM_DATA static u8 sRoamerLocation[ROAMER_COUNT][2] = {0};
EWRAM_DATA u8 gEncounteredRoamerIndex = 0;

#define ___ MAP_NUM(MAP_UNDEFINED) // For empty spots in the location table

// Note: There are two potential softlocks that can occur with this table if its maps are
//       changed in particular ways. They can be avoided by ensuring the following:
//       - There must be at least 2 location sets that start with a different map,
//         i.e. every location set cannot start with the same map. This is because of
//         the while loop in RoamerMoveToOtherLocationSet.
//       - Each location set must have at least 3 unique maps. This is because of
//         the while loop in RoamerMove. In this loop the first map in the set is
//         ignored, and an additional map is ignored if the roamer was there recently.
//       - Additionally, while not a softlock, it's worth noting that if for any
//         map in the location table there is not a location set that starts with
//         that map then the roamer will be significantly less likely to move away
//         from that map when it lands there.
static const u8 sRoamerLocations[][6] =
{
    { MAP_NUM(MAP_ROUTE110), MAP_NUM(MAP_ROUTE111), MAP_NUM(MAP_ROUTE117), MAP_NUM(MAP_ROUTE118), MAP_NUM(MAP_ROUTE134), ___ },
    { MAP_NUM(MAP_ROUTE111), MAP_NUM(MAP_ROUTE110), MAP_NUM(MAP_ROUTE117), MAP_NUM(MAP_ROUTE118), ___, ___ },
    { MAP_NUM(MAP_ROUTE117), MAP_NUM(MAP_ROUTE111), MAP_NUM(MAP_ROUTE110), MAP_NUM(MAP_ROUTE118), ___, ___ },
    { MAP_NUM(MAP_ROUTE118), MAP_NUM(MAP_ROUTE117), MAP_NUM(MAP_ROUTE110), MAP_NUM(MAP_ROUTE111), MAP_NUM(MAP_ROUTE119), MAP_NUM(MAP_ROUTE123) },
    { MAP_NUM(MAP_ROUTE119), MAP_NUM(MAP_ROUTE118), MAP_NUM(MAP_ROUTE120), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE120), MAP_NUM(MAP_ROUTE119), MAP_NUM(MAP_ROUTE121), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE121), MAP_NUM(MAP_ROUTE120), MAP_NUM(MAP_ROUTE122), MAP_NUM(MAP_ROUTE123), ___, ___ },
    { MAP_NUM(MAP_ROUTE122), MAP_NUM(MAP_ROUTE121), MAP_NUM(MAP_ROUTE123), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE123), MAP_NUM(MAP_ROUTE122), MAP_NUM(MAP_ROUTE118), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE124), MAP_NUM(MAP_ROUTE121), MAP_NUM(MAP_ROUTE125), MAP_NUM(MAP_ROUTE126), ___, ___ },
    { MAP_NUM(MAP_ROUTE125), MAP_NUM(MAP_ROUTE124), MAP_NUM(MAP_ROUTE127), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE126), MAP_NUM(MAP_ROUTE124), MAP_NUM(MAP_ROUTE127), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE127), MAP_NUM(MAP_ROUTE125), MAP_NUM(MAP_ROUTE126), MAP_NUM(MAP_ROUTE128), ___, ___ },
    { MAP_NUM(MAP_ROUTE128), MAP_NUM(MAP_ROUTE127), MAP_NUM(MAP_ROUTE129), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE129), MAP_NUM(MAP_ROUTE128), MAP_NUM(MAP_ROUTE130), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE130), MAP_NUM(MAP_ROUTE129), MAP_NUM(MAP_ROUTE131), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE131), MAP_NUM(MAP_ROUTE130), MAP_NUM(MAP_ROUTE132), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE132), MAP_NUM(MAP_ROUTE131), MAP_NUM(MAP_ROUTE133), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE133), MAP_NUM(MAP_ROUTE132), MAP_NUM(MAP_ROUTE134), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE134), MAP_NUM(MAP_ROUTE133), MAP_NUM(MAP_ROUTE110), ___, ___, ___ },
    { ___, ___, ___, ___, ___, ___ },
};


// Super Fire Red: the legendary beasts roam Kanto, as in FireRed
static const u8 sRoamerLocationsKanto[][6] =
{
    { MAP_NUM(MAP_ROUTE1), MAP_NUM(MAP_ROUTE2), MAP_NUM(MAP_ROUTE21_NORTH), MAP_NUM(MAP_ROUTE22), ___, ___ },
    { MAP_NUM(MAP_ROUTE2), MAP_NUM(MAP_ROUTE1), MAP_NUM(MAP_ROUTE3), MAP_NUM(MAP_ROUTE22), ___, ___ },
    { MAP_NUM(MAP_ROUTE3), MAP_NUM(MAP_ROUTE2), MAP_NUM(MAP_ROUTE4), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE4), MAP_NUM(MAP_ROUTE3), MAP_NUM(MAP_ROUTE24), MAP_NUM(MAP_ROUTE9), ___, ___ },
    { MAP_NUM(MAP_ROUTE5), MAP_NUM(MAP_ROUTE6), MAP_NUM(MAP_ROUTE7), MAP_NUM(MAP_ROUTE8), MAP_NUM(MAP_ROUTE24), ___ },
    { MAP_NUM(MAP_ROUTE6), MAP_NUM(MAP_ROUTE5), MAP_NUM(MAP_ROUTE11), MAP_NUM(MAP_ROUTE7), MAP_NUM(MAP_ROUTE8), ___ },
    { MAP_NUM(MAP_ROUTE7), MAP_NUM(MAP_ROUTE5), MAP_NUM(MAP_ROUTE8), MAP_NUM(MAP_ROUTE16), ___, ___ },
    { MAP_NUM(MAP_ROUTE8), MAP_NUM(MAP_ROUTE7), MAP_NUM(MAP_ROUTE12), MAP_NUM(MAP_ROUTE10), ___, ___ },
    { MAP_NUM(MAP_ROUTE9), MAP_NUM(MAP_ROUTE10), MAP_NUM(MAP_ROUTE24), MAP_NUM(MAP_ROUTE4), ___, ___ },
    { MAP_NUM(MAP_ROUTE10), MAP_NUM(MAP_ROUTE9), MAP_NUM(MAP_ROUTE8), MAP_NUM(MAP_ROUTE12), ___, ___ },
    { MAP_NUM(MAP_ROUTE11), MAP_NUM(MAP_ROUTE6), MAP_NUM(MAP_ROUTE12), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE12), MAP_NUM(MAP_ROUTE11), MAP_NUM(MAP_ROUTE13), MAP_NUM(MAP_ROUTE10), ___, ___ },
    { MAP_NUM(MAP_ROUTE13), MAP_NUM(MAP_ROUTE12), MAP_NUM(MAP_ROUTE14), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE14), MAP_NUM(MAP_ROUTE13), MAP_NUM(MAP_ROUTE15), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE15), MAP_NUM(MAP_ROUTE14), MAP_NUM(MAP_ROUTE18), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE16), MAP_NUM(MAP_ROUTE7), MAP_NUM(MAP_ROUTE17), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE17), MAP_NUM(MAP_ROUTE16), MAP_NUM(MAP_ROUTE18), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE18), MAP_NUM(MAP_ROUTE17), MAP_NUM(MAP_ROUTE15), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE21_NORTH), MAP_NUM(MAP_ROUTE1), MAP_NUM(MAP_ROUTE21_SOUTH), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE21_SOUTH), MAP_NUM(MAP_ROUTE21_NORTH), ___, ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE22), MAP_NUM(MAP_ROUTE1), MAP_NUM(MAP_ROUTE2), MAP_NUM(MAP_ROUTE23), ___, ___ },
    { MAP_NUM(MAP_ROUTE23), MAP_NUM(MAP_ROUTE22), ___, ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE24), MAP_NUM(MAP_ROUTE25), MAP_NUM(MAP_ROUTE4), MAP_NUM(MAP_ROUTE9), MAP_NUM(MAP_ROUTE5), ___ },
    { MAP_NUM(MAP_ROUTE25), MAP_NUM(MAP_ROUTE24), ___, ___, ___, ___ },
    { ___, ___, ___, ___, ___, ___ },
};

// Super Emerald: Raikou and Entei roam Johto after the Burned Tower
static const u8 sRoamerLocationsJohto[][6] =
{
    { MAP_NUM(MAP_ROUTE29_HNS), MAP_NUM(MAP_ROUTE30_HNS), MAP_NUM(MAP_ROUTE46_HNS), MAP_NUM(MAP_ROUTE27_HNS), ___, ___ },
    { MAP_NUM(MAP_ROUTE30_HNS), MAP_NUM(MAP_ROUTE29_HNS), MAP_NUM(MAP_ROUTE31_HNS), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE31_HNS), MAP_NUM(MAP_ROUTE30_HNS), MAP_NUM(MAP_ROUTE32_HNS), MAP_NUM(MAP_ROUTE36_HNS), ___, ___ },
    { MAP_NUM(MAP_ROUTE32_HNS), MAP_NUM(MAP_ROUTE31_HNS), MAP_NUM(MAP_ROUTE33_HNS), MAP_NUM(MAP_ROUTE36_HNS), ___, ___ },
    { MAP_NUM(MAP_ROUTE33_HNS), MAP_NUM(MAP_ROUTE32_HNS), MAP_NUM(MAP_ROUTE34_HNS), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE34_HNS), MAP_NUM(MAP_ROUTE33_HNS), MAP_NUM(MAP_ROUTE35_HNS), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE35_HNS), MAP_NUM(MAP_ROUTE34_HNS), MAP_NUM(MAP_ROUTE36_HNS), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE36_HNS), MAP_NUM(MAP_ROUTE35_HNS), MAP_NUM(MAP_ROUTE37_HNS), MAP_NUM(MAP_ROUTE31_HNS), MAP_NUM(MAP_ROUTE32_HNS), ___ },
    { MAP_NUM(MAP_ROUTE37_HNS), MAP_NUM(MAP_ROUTE36_HNS), MAP_NUM(MAP_ROUTE38_HNS), MAP_NUM(MAP_ROUTE42_HNS), ___, ___ },
    { MAP_NUM(MAP_ROUTE38_HNS), MAP_NUM(MAP_ROUTE37_HNS), MAP_NUM(MAP_ROUTE39_HNS), MAP_NUM(MAP_ROUTE42_HNS), ___, ___ },
    { MAP_NUM(MAP_ROUTE39_HNS), MAP_NUM(MAP_ROUTE38_HNS), MAP_NUM(MAP_ROUTE37_HNS), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE42_HNS), MAP_NUM(MAP_ROUTE37_HNS), MAP_NUM(MAP_ROUTE38_HNS), MAP_NUM(MAP_ROUTE43_HNS), MAP_NUM(MAP_ROUTE44_HNS), ___ },
    { MAP_NUM(MAP_ROUTE43_HNS), MAP_NUM(MAP_ROUTE42_HNS), MAP_NUM(MAP_ROUTE44_HNS), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE44_HNS), MAP_NUM(MAP_ROUTE42_HNS), MAP_NUM(MAP_ROUTE43_HNS), MAP_NUM(MAP_ROUTE45_HNS), ___, ___ },
    { MAP_NUM(MAP_ROUTE45_HNS), MAP_NUM(MAP_ROUTE44_HNS), MAP_NUM(MAP_ROUTE46_HNS), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE46_HNS), MAP_NUM(MAP_ROUTE45_HNS), MAP_NUM(MAP_ROUTE29_HNS), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE27_HNS), MAP_NUM(MAP_ROUTE29_HNS), MAP_NUM(MAP_ROUTE26_HNS), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE26_HNS), MAP_NUM(MAP_ROUTE27_HNS), MAP_NUM(MAP_ROUTE29_HNS), ___, ___, ___ },
    { ___, ___, ___, ___, ___, ___ },
};

// Early Sinnoh routes with grass encounters, all in the same map group.
static const u8 sRoamerLocationsSinnoh[][6] =
{
    { MAP_NUM(MAP_ROUTE201_SINNOH), MAP_NUM(MAP_ROUTE202_SINNOH), MAP_NUM(MAP_ROUTE203_SINNOH), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE202_SINNOH), MAP_NUM(MAP_ROUTE201_SINNOH), MAP_NUM(MAP_ROUTE203_SINNOH), MAP_NUM(MAP_ROUTE204_SINNOH), ___, ___ },
    { MAP_NUM(MAP_ROUTE203_SINNOH), MAP_NUM(MAP_ROUTE202_SINNOH), MAP_NUM(MAP_ROUTE204_SINNOH), MAP_NUM(MAP_ROUTE207_SINNOH), ___, ___ },
    { MAP_NUM(MAP_ROUTE204_SINNOH), MAP_NUM(MAP_ROUTE202_SINNOH), MAP_NUM(MAP_ROUTE203_SINNOH), MAP_NUM(MAP_ROUTE205_SOUTH_SINNOH), ___, ___ },
    { MAP_NUM(MAP_ROUTE205_SOUTH_SINNOH), MAP_NUM(MAP_ROUTE204_SINNOH), MAP_NUM(MAP_ROUTE203_SINNOH), ___, ___, ___ },
    { MAP_NUM(MAP_ROUTE207_SINNOH), MAP_NUM(MAP_ROUTE203_SINNOH), MAP_NUM(MAP_ROUTE204_SINNOH), ___, ___, ___ },
};

static const struct
{
    enum Species species;
    u16 roamingFlag;
    u16 doneFlag;
} sSinnohRoamers[SINNOH_ROAMER_COUNT] =
{
    { SPECIES_MESPRIT, FLAG_SE_MESPRIT_ROAMING, FLAG_SE_DONE_MESPRIT },
    { SPECIES_CRESSELIA, FLAG_SE_CRESSELIA_ROAMING, FLAG_SE_DONE_CRESSELIA },
};

bool32 IsRoamerActive(u32 index)
{
    if (index >= LEGACY_ROAMER_COUNT)
    {
        u32 slot = index - LEGACY_ROAMER_COUNT;
        // The extra SaveBlock3 bytes were unused in older saves.
        return FlagGet(sSinnohRoamers[slot].roamingFlag) && !FlagGet(sSinnohRoamers[slot].doneFlag)
            && ROAMER(index)->active && ROAMER(index)->species == sSinnohRoamers[slot].species;
    }
    return ROAMER(index)->active;
}

#undef ___
#define NUM_LOCATIONS_PER_SET (ARRAY_COUNT(sRoamerLocations[0]))

static bool32 IsJohtoRoamer(u32 index)
{
    enum Species species = ROAMER(index)->species;
    return species == SPECIES_RAIKOU || species == SPECIES_ENTEI || species == SPECIES_SUICUNE;
}

// Super Emerald: Johto comes before Kanto now, so the beasts roam Johto
static const u8 (*RoamerTable(u32 index))[6]
{
    if (index >= LEGACY_ROAMER_COUNT)
        return sRoamerLocationsSinnoh;
    return IsJohtoRoamer(index) ? sRoamerLocationsJohto : sRoamerLocations;
}

static u32 RoamerNumSets(u32 index)
{
    if (index >= LEGACY_ROAMER_COUNT)
        return ARRAY_COUNT(sRoamerLocationsSinnoh);
    return IsJohtoRoamer(index) ? ARRAY_COUNT(sRoamerLocationsJohto) - 1 : ARRAY_COUNT(sRoamerLocations) - 1;
}

static u8 RoamerMapGroup(u32 index)
{
    if (index >= LEGACY_ROAMER_COUNT)
        return MAP_GROUP(MAP_ROUTE201_SINNOH);
    return IsJohtoRoamer(index) ? MAP_GROUP(MAP_ROUTE29_HNS) : ROAMER_MAP_GROUP;
}

void DeactivateAllRoamers(void)
{
    u32 i;

    for (i = 0; i < ROAMER_COUNT; i++)
        SetRoamerInactive(i);
}

static void ClearRoamerLocationHistory(u32 roamerIndex)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sLocationHistory[roamerIndex]); i++)
    {
        sLocationHistory[roamerIndex][i][MAP_GRP] = 0;
        sLocationHistory[roamerIndex][i][MAP_NUM] = 0;
    }
}

void MoveAllRoamersToOtherLocationSets(void)
{
    u32 i;

    for (i = 0; i < ROAMER_COUNT; i++)
        RoamerMoveToOtherLocationSet(i);
}

void MoveAllRoamers(void)
{
    u32 i;

    for (i = 0; i < ROAMER_COUNT; i++)
        RoamerMove(i);
}

static void CreateInitialRoamerMon(u8 index, enum Species species, u8 level)
{
    ClearRoamerLocationHistory(index);
    u32 personality = GetMonPersonality(species,
        GetSynchronizedGender(ROAMER_ORIGIN, species),
        GetSynchronizedNature(ROAMER_ORIGIN, species),
        RANDOM_UNOWN_LETTER);
    CreateMonWithIVs(&gParties[B_TRAINER_OPPONENT_A][0], species, level, personality, OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
    GiveMonInitialMoveset(&gParties[B_TRAINER_OPPONENT_A][0]);
    ROAMER(index)->ivs = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_IVS);
    ROAMER(index)->personality = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_PERSONALITY);
    ROAMER(index)->species = species;
    ROAMER(index)->level = level;
    ROAMER(index)->statusA = 0;
    ROAMER(index)->statusB = 0;
    ROAMER(index)->hp = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_MAX_HP);
    ROAMER(index)->cool = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_COOL);
    ROAMER(index)->beauty = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_BEAUTY);
    ROAMER(index)->cute = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_CUTE);
    ROAMER(index)->smart = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SMART);
    ROAMER(index)->tough = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_TOUGH);
    ROAMER(index)->shiny = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_IS_SHINY);
    ROAMER(index)->active = TRUE;
    sRoamerLocation[index][MAP_GRP] = RoamerMapGroup(index);
    sRoamerLocation[index][MAP_NUM] = RoamerTable(index)[Random() % RoamerNumSets(index)][0];
}

bool8 TryAddRoamer(enum Species species, u8 level)
{
    for (u32 index = 0; index < LEGACY_ROAMER_COUNT; index++)
    {
        if (!IsRoamerActive(index))
        {
            CreateInitialRoamerMon(index, species, level);
            return TRUE;
        }
    }
    return FALSE;
}

void SE_StartSinnohRoamer(void)
{
    gSpecialVar_Result = FALSE;
    for (u32 slot = 0; slot < ARRAY_COUNT(sSinnohRoamers); slot++)
    {
        if (sSinnohRoamers[slot].species != gSpecialVar_0x8004)
            continue;
        if (FlagGet(sSinnohRoamers[slot].roamingFlag) || FlagGet(sSinnohRoamers[slot].doneFlag))
            return;

        CreateInitialRoamerMon(LEGACY_ROAMER_COUNT + slot, sSinnohRoamers[slot].species, 65);
        FlagSet(sSinnohRoamers[slot].roamingFlag);
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(sSinnohRoamers[slot].species), FLAG_SET_SEEN);
        gSpecialVar_Result = TRUE;
        return;
    }
}

void SE_ResolveSinnohRoamerBattle(u32 index, u32 outcome)
{
    if (outcome == B_OUTCOME_WON || outcome == B_OUTCOME_CAUGHT || outcome == B_OUTCOME_DREW)
    {
        FlagSet(sSinnohRoamers[index - LEGACY_ROAMER_COUNT].doneFlag);
        SetRoamerInactive(index);
    }
}

u16 SE_GetSinnohRoamerMapSection(enum Species species)
{
    for (u32 index = LEGACY_ROAMER_COUNT; index < ROAMER_COUNT; index++)
    {
        if (GetRoamer(index)->species == species && IsRoamerActive(index)
         && sRoamerLocation[index][MAP_GRP] == RoamerMapGroup(index))
            return Overworld_GetMapHeaderByGroupAndId(sRoamerLocation[index][MAP_GRP], sRoamerLocation[index][MAP_NUM])->regionMapSectionId;
    }
    return MAPSEC_NONE;
}

// gSpecialVar_0x8004 here corresponds to the options in the multichoice MULTI_TV_LATI (0 for 'Red', 1 for 'Blue')
// Super Fire Red: in Kanto (One Island, after the National Dex) the beast depends on the
// starter, as in FireRed; in Hoenn (after beating May) Latias or Latios roams.
void InitRoamer(void)
{
    if (IsInKanto())
    {
        // Super Emerald: the legendary beasts belong to Johto (see StartJohtoBeasts)
    }
    else if (gSpecialVar_0x8004 == 0) // Red
        TryAddRoamer(SPECIES_LATIAS, 75); // Super Emerald: postgame legendaries at 75
    else
        TryAddRoamer(SPECIES_LATIOS, 75);
}

void UpdateLocationHistoryForRoamer(void)
{
    u32 i;

    for (i = 0; i < ROAMER_COUNT; i++)
    {
        sLocationHistory[i][2][MAP_GRP] = sLocationHistory[i][1][MAP_GRP];
        sLocationHistory[i][2][MAP_NUM] = sLocationHistory[i][1][MAP_NUM];

        sLocationHistory[i][1][MAP_GRP] = sLocationHistory[i][0][MAP_GRP];
        sLocationHistory[i][1][MAP_NUM] = sLocationHistory[i][0][MAP_NUM];

        sLocationHistory[i][0][MAP_GRP] = gSaveBlock1Ptr->location.mapGroup;
        sLocationHistory[i][0][MAP_NUM] = gSaveBlock1Ptr->location.mapNum;
    }
}

void RoamerMoveToOtherLocationSet(u32 roamerIndex)
{
    u8 mapNum = 0;

    if (!IsRoamerActive(roamerIndex))
        return;

    sRoamerLocation[roamerIndex][MAP_GRP] = RoamerMapGroup(roamerIndex);

    // Choose a location set that starts with a map
    // different from the roamer's current map
    do
    {
        mapNum = RoamerTable(roamerIndex)[Random() % RoamerNumSets(roamerIndex)][0];
        if (sRoamerLocation[roamerIndex][MAP_NUM] != mapNum)
        {
            sRoamerLocation[roamerIndex][MAP_NUM] = mapNum;
            return;
        }
    } while (sRoamerLocation[roamerIndex][MAP_NUM] == mapNum);
    sRoamerLocation[roamerIndex][MAP_NUM] = mapNum;
}

void RoamerMove(u32 roamerIndex)
{
    u8 locSet = 0;

    if ((Random() % 16) == 0)
    {
        RoamerMoveToOtherLocationSet(roamerIndex);
    }
    else
    {
        if (!IsRoamerActive(roamerIndex))
            return;

        while (locSet < RoamerNumSets(roamerIndex))
        {
            // Find the location set that starts with the roamer's current map
            if (sRoamerLocation[roamerIndex][MAP_NUM] == RoamerTable(roamerIndex)[locSet][0])
            {
                u8 mapNum;
                // Choose a new map (excluding the first) within this set
                // Also exclude a map if the roamer was there 2 moves ago
                do
                {
                    mapNum = RoamerTable(roamerIndex)[locSet][(Random() % (NUM_LOCATIONS_PER_SET - 1)) + 1];
                } while ((sLocationHistory[roamerIndex][2][MAP_GRP] == RoamerMapGroup(roamerIndex)
                        && sLocationHistory[roamerIndex][2][MAP_NUM] == mapNum)
                        || mapNum == MAP_NUM(MAP_UNDEFINED));
                sRoamerLocation[roamerIndex][MAP_NUM] = mapNum;
                return;
            }
            locSet++;
        }
    }
}

bool8 IsRoamerAt(u32 roamerIndex, u8 mapGroup, u8 mapNum)
{
    if (IsRoamerActive(roamerIndex) && mapGroup == sRoamerLocation[roamerIndex][MAP_GRP] && mapNum == sRoamerLocation[roamerIndex][MAP_NUM])
        return TRUE;
    else
        return FALSE;
}

void CreateRoamerMonInstance(u32 roamerIndex)
{
    u32 status = ROAMER(roamerIndex)->statusA + (ROAMER(roamerIndex)->statusB << 8);
    struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][0];
    ZeroEnemyPartyMons();
    CreateMonWithIVsPersonality(mon, ROAMER(roamerIndex)->species, ROAMER(roamerIndex)->level, ROAMER(roamerIndex)->ivs, ROAMER(roamerIndex)->personality);
    SetMonData(mon, MON_DATA_STATUS, &status);
    SetMonData(mon, MON_DATA_HP, &ROAMER(roamerIndex)->hp);
    SetMonData(mon, MON_DATA_COOL, &ROAMER(roamerIndex)->cool);
    SetMonData(mon, MON_DATA_BEAUTY, &ROAMER(roamerIndex)->beauty);
    SetMonData(mon, MON_DATA_CUTE, &ROAMER(roamerIndex)->cute);
    SetMonData(mon, MON_DATA_SMART, &ROAMER(roamerIndex)->smart);
    SetMonData(mon, MON_DATA_TOUGH, &ROAMER(roamerIndex)->tough);
    SetMonData(mon, MON_DATA_IS_SHINY, &ROAMER(roamerIndex)->shiny);
}

bool8 TryStartRoamerEncounter(void)
{
    u32 i;

    for (i = 0; i < ROAMER_COUNT; i++)
    {
        if (IsRoamerAt(i, gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum) == TRUE && (Random() % 4) == 0)
        {
            CreateRoamerMonInstance(i);
            gEncounteredRoamerIndex = i;
            return TRUE;
        }
    }
    return FALSE;
}

void UpdateRoamerHPStatus(struct Pokemon *mon)
{
    u32 status = GetMonData(mon, MON_DATA_STATUS);

    ROAMER(gEncounteredRoamerIndex)->hp = GetMonData(mon, MON_DATA_HP);
    ROAMER(gEncounteredRoamerIndex)->statusA = status;
    ROAMER(gEncounteredRoamerIndex)->statusB = status >> 8;

    RoamerMoveToOtherLocationSet(gEncounteredRoamerIndex);
}

void SetRoamerInactive(u32 roamerIndex)
{
    ROAMER(roamerIndex)->active = FALSE;
}

void GetRoamerLocation(u32 roamerIndex, u8 *mapGroup, u8 *mapNum)
{
    *mapGroup = sRoamerLocation[roamerIndex][MAP_GRP];
    *mapNum = sRoamerLocation[roamerIndex][MAP_NUM];
}

// Super Emerald: called when the player first enters the Burned Tower basement
void StartJohtoBeasts(void)
{
    TryAddRoamer(SPECIES_RAIKOU, 60);
    TryAddRoamer(SPECIES_ENTEI, 60);
}
