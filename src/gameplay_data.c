#include "global.h"
#include "gameplay_data.h"
#include "wild_encounter.h"
#include "constants/enemy_rosters.h"
#include "constants/gameplay_data.h"
#include "constants/pokedex.h"
#include "constants/tuxedo_wild.h"
#include "pokemon.h"

// - XXXX - Gameplay Data (phys/spec split + gen cap)

// - XXXX2 - Generation cap
u8 GetMaxAllowedGeneration(void)
{
    switch (gSaveBlock3Ptr->gen1To)
    {
    case GEN1_TO_3:
    case GEN1_TO_4: return 4;
    case GEN1_TO_5: return 5;
    case GEN1_TO_6: return 6;
    case GEN1_TO_7: return 7;
    case GEN1_TO_8: return 8;
    case GEN1_TO_9:
    default:        return 9;
    }
}

bool32 IsGenCapActive(void)
{
    return gSaveBlock3Ptr->gen1To < GEN1_TO_9;
}

// - XXXX5 - Species generation
// Same national-dex cutoffs as GetSpeciesHomeRegion (wild_families.c).
u8 GetSpeciesGeneration(enum Species species)
{
    enum NationalDexOrder dex;

    if (species == SPECIES_NONE || species >= NUM_SPECIES)
        return 0;

    dex = SpeciesToNationalPokedexNum(GET_BASE_SPECIES_ID(species));
    if (dex == 0)
        return 0;
    if (dex <= NATIONAL_DEX_MEW)
        return 1;
    if (dex <= NATIONAL_DEX_CELEBI)
        return 2;
    if (dex <= NATIONAL_DEX_DEOXYS)
        return 3;
    if (dex <= NATIONAL_DEX_ARCEUS)
        return 4;
    if (dex <= NATIONAL_DEX_GENESECT)
        return 5;
    if (dex <= NATIONAL_DEX_VOLCANION)
        return 6;
    if (dex <= NATIONAL_DEX_MELMETAL)
        return 7;
    if (dex <= NATIONAL_DEX_ENAMORUS)
        return 8;
    return 9;
}

// - XXXX5 - Move generation
u8 GetMoveGeneration(enum Move move)
{
    if (move == MOVE_NONE || move >= MOVES_COUNT_ALL)
        return 0;
    if (move < MOVES_COUNT_GEN1)
        return 1;
    if (move < MOVES_COUNT_GEN2)
        return 2;
    if (move < MOVES_COUNT_GEN3)
        return 3;
    if (move < MOVES_COUNT_GEN4)
        return 4;
    if (move < MOVES_COUNT_GEN5)
        return 5;
    if (move < MOVES_COUNT_GEN6)
        return 6;
    if (move < MOVES_COUNT_GEN7)
        return 7;
    if (move < MOVES_COUNT_GEN8)
        return 8;
    return 9;
}

// - XXXX5 - Species generation filter
bool32 IsSpeciesAllowedByGenCap(enum Species species)
{
    u8 gen = GetSpeciesGeneration(species);

    if (gen == 0)
        return TRUE;
    return gen <= GetMaxAllowedGeneration();
}

// - XXXX5 - Move generation filter for learnsets, TMs, tutors, and egg moves
bool32 IsMoveAllowedByGenCap(enum Move move)
{
    u8 gen = GetMoveGeneration(move);

    if (gen == 0)
        return TRUE;
    return gen <= GetMaxAllowedGeneration();
}

// - XXXX2 / OOOO8 - Expanded wilds require gens 1-9
void ClampModesForGenCap(void)
{
    if (!IsGenCapActive())
        return;

    if (GetWildEncounterMode() == WILD_ENCOUNTER_EXPANDED)
        SetWildEncounterMode(WILD_ENCOUNTER_HABITAT);

    if (gSaveBlock2Ptr->enemyRosters == ENEMY_ROSTERS_DYNAMIC
     || gSaveBlock2Ptr->enemyRosters == ENEMY_ROSTERS_RANDOM)
        gSaveBlock2Ptr->enemyRosters = ENEMY_ROSTERS_SEEDED;

    // Boss: 0 Classic, 1 Seeded, 2 Dynamic.
    if (gSaveBlock2Ptr->diffBossRosters == 2)
        gSaveBlock2Ptr->diffBossRosters = 1;
}
