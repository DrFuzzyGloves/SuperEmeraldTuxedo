#include "global.h"
#include "wild_families.h"
#include "regions.h"
#include "random.h"
#include "constants/pokedex.h"
#include "constants/wild_families.h"
#include "data/wild_families.h"

// - OOOO7 / VVVV5 - Map national dex bands to home regions.
// Gen 4+ map to later regions so future Kanto/Johto/Sinnoh maps can bias the same way.
enum Region GetSpeciesHomeRegion(enum Species species)
{
    enum NationalDexOrder dex;

    if (species == SPECIES_NONE || species >= NUM_SPECIES)
        return REGION_NONE;

    dex = SpeciesToNationalPokedexNum(GET_BASE_SPECIES_ID(species));
    if (dex == 0)
        return REGION_NONE;
    if (dex <= NATIONAL_DEX_MEW)
        return REGION_KANTO;
    if (dex <= NATIONAL_DEX_CELEBI)
        return REGION_JOHTO;
    if (dex <= NATIONAL_DEX_DEOXYS)
        return REGION_HOENN;
    if (dex <= NATIONAL_DEX_ARCEUS)
        return REGION_SINNOH;
    if (dex <= NATIONAL_DEX_GENESECT)
        return REGION_UNOVA;
    if (dex <= NATIONAL_DEX_VOLCANION)
        return REGION_KALOS;
    if (dex <= NATIONAL_DEX_MELMETAL)
        return REGION_ALOLA;
    if (dex <= NATIONAL_DEX_ENAMORUS)
        return REGION_GALAR;
    return REGION_PALDEA;
}

// - OOOO7 / VVVV5 - Home-region ticket weight
u8 GetRegionHomeTicketMult(enum Species species)
{
    enum Region home = GetSpeciesHomeRegion(species);

    if (home != REGION_NONE && home == GetCurrentRegion())
        return REGION_HOME_TICKET_MULT;

    return 1;
}

// First family whose spawn matches. Built once; later lookups do not rescan the sheet.
static EWRAM_DATA u16 sFamilyBySpawn[NUM_SPECIES] = {0};
static EWRAM_DATA bool8 sFamilyBySpawnReady = FALSE;

static void EnsureFamilyBySpawn(void)
{
    u32 i;

    if (sFamilyBySpawnReady)
        return;

    for (i = 0; i < NUM_SPECIES; i++)
        sFamilyBySpawn[i] = 0xFFFF;

    for (i = 0; i < gWildFamilyCount && i < 0xFFFF; i++)
    {
        enum Species spawn = gWildFamilies[i].spawn;

        if (spawn != SPECIES_NONE && spawn < NUM_SPECIES && sFamilyBySpawn[spawn] == 0xFFFF)
            sFamilyBySpawn[spawn] = i;
    }

    sFamilyBySpawnReady = TRUE;
}

// - OOOO12 - Find a family by spawn species
const struct WildFamilyInfo *GetWildFamilyBySpawn(enum Species species)
{
    u16 index;

    if (species == SPECIES_NONE || species >= NUM_SPECIES)
        return NULL;

    EnsureFamilyBySpawn();
    index = sFamilyBySpawn[species];
    if (index == 0xFFFF)
        return NULL;
    return &gWildFamilies[index];
}

static enum Species RollFamilyFormList(const struct WildFamilyForm *forms, enum Species fallback)
{
    u16 roll;

    if (forms == NULL)
        return fallback;

    roll = Random() & WILD_FORM_LAST;
    while (forms->species != SPECIES_NONE)
    {
        if (roll >= forms->start && roll <= forms->end)
            return forms->species;
        forms++;
    }

    return fallback;
}

// - OOOO9 - Spawn form roll
enum Species RollWildFamilySpawnForms(enum Species species)
{
    const struct WildFamilyInfo *family = GetWildFamilyBySpawn(species);

    if (family == NULL)
        return species;

    // Same weighted form roll Habitat uses on family->forms before CreateWildMon.
    return RollFamilyFormList(family->forms, family->spawn);
}
