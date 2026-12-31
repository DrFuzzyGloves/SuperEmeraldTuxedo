#ifndef GUARD_WILD_FAMILIES_H
#define GUARD_WILD_FAMILIES_H

#include "constants/wild_families.h"
#include "constants/regions.h"
#include "constants/tuning_values.h"
#include "pokemon.h"

// - OOOO7 / VVVV5 - Home-region ticket weight lives in include/constants/tuning_values.h

enum Region GetSpeciesHomeRegion(enum Species species);
u8 GetRegionHomeTicketMult(enum Species species);

// - OOOO9 / OOOO12 - Look up a family by its spawn species and roll .forms.
const struct WildFamilyInfo *GetWildFamilyBySpawn(enum Species species);
enum Species RollWildFamilySpawnForms(enum Species species);

#endif // GUARD_WILD_FAMILIES_H
