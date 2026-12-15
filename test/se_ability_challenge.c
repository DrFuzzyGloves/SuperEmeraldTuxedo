#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "test/test.h"
#include "constants/abilities.h"
#include "constants/vars.h"

TEST("SE ability challenge: is opt-in and stable for the save")
{
    enum Ability original = GetAbilityBySpecies(SPECIES_RATTATA, 0);
    VarSet(VAR_SE_RANDOM_ABILITIES, 0);
    EXPECT_EQ(SE_GetAdventureAbility(SPECIES_RATTATA, 0), original);

    VarSet(VAR_SE_RANDOM_ABILITIES, 1);
    enum Ability random = SE_GetAdventureAbility(SPECIES_RATTATA, 0);
    EXPECT(random != ABILITY_NONE);
    EXPECT(random != original);
    EXPECT_EQ(SE_GetAdventureAbility(SPECIES_RATTATA, 0), random);
    EXPECT_EQ(GetAbilityBySpecies(SPECIES_RATTATA, 0), original);
}

TEST("SE ability challenge: preserves abilities needed for a species mechanic")
{
    VarSet(VAR_SE_RANDOM_ABILITIES, 1);
    EXPECT_EQ(SE_GetAdventureAbility(SPECIES_CASTFORM, 0), ABILITY_FORECAST);
    EXPECT_EQ(SE_GetAdventureAbility(SPECIES_ZORUA, 0), ABILITY_ILLUSION);
    EXPECT_EQ(SE_GetAdventureAbility(SPECIES_SHEDINJA, 0), ABILITY_WONDER_GUARD);
}
