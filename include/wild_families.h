#ifndef GUARD_WILD_FAMILIES_H
#define GUARD_WILD_FAMILIES_H

#include "constants/wild_families.h"
#include "constants/regions.h"
#include "pokemon.h"

// - OOOO7 / VVVV5 - Home-region ticket weight (no habitat flags; gen→region from national dex).
#define REGION_HOME_TICKET_MULT 3

enum Region GetSpeciesHomeRegion(enum Species species);
u8 GetRegionHomeTicketMult(enum Species species);

// - OOOO1 / expanded - Look up a family by its spawn species and roll .forms.
const struct WildFamilyInfo *GetWildFamilyBySpawn(enum Species species);
enum Species RollWildFamilySpawnForms(enum Species species);

#endif // GUARD_WILD_FAMILIES_H
