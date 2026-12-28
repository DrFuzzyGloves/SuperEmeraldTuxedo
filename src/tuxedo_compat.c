#include "global.h"
#include "random.h"
#include "wild_encounter.h"
#include "constants/tuxedo_wild.h"

// - OOOO1 - Which table a wild battle uses
u8 GetWildEncounterMode(void)
{
    return gSaveBlock2Ptr->wildEncounter | (gSaveBlock2Ptr->wildEncounterHi << 2);
}

void SetWildEncounterMode(u8 mode)
{
    gSaveBlock2Ptr->wildEncounter = mode & 3;
    gSaveBlock2Ptr->wildEncounterHi = (mode >> 2) & 1;
}

// - OOOO1 - Habitat and Random use zones
bool8 WildEncounterUsesZones(void)
{
    return GetWildEncounterMode() >= WILD_ENCOUNTER_HABITAT;
}

// - OOOO10 - Random ignores habitat tags
bool8 WildEncounterIgnoresHabitat(void)
{
    switch (GetWildEncounterMode())
    {
    case WILD_ENCOUNTER_RANDOM:
    case WILD_ENCOUNTER_RANDOM_LEGEND:
    case WILD_ENCOUNTER_RANDOM_ALL:
        return TRUE;
    default:
        return FALSE;
    }
}

// - OOOO2 - Wild weights off gives equal odds
bool8 WildEncounterWeightsOff(void)
{
    return gSaveBlock2Ptr->wildWeightsOff;
}

// - OOOO8 - Expanded tables (currently the same table as Classic)
const struct WildPokemonHeader *GetWildMonHeaders(void)
{
    return gWildMonHeaders;
}

// - HHHH2 - Unseeded level variance of -1 / 0 / +1
u8 ApplyEncounterLevelVariance(u8 level)
{
    u16 roll = Random() & 1023;
    s16 varied = level;

    if (roll <= 255)
        varied--;
    else if (roll >= 767)
        varied++;

    if (varied < 1)
        varied = 1;
    else if (varied > MAX_LEVEL)
        varied = MAX_LEVEL;

    return (u8)varied;
}

