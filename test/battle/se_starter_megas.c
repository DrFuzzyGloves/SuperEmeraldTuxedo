#include "global.h"
#include "test/battle.h"

// Super Emerald: each HOENN starter Mega Evolves with the stone STEVEN points to on ROUTE 114.
SINGLE_BATTLE_TEST("SE starter Mega Stones: Sceptile, Blaziken and Swampert Mega Evolve")
{
    u32 species = 0, item = 0, mega = 0;
    PARAMETRIZE { species = SPECIES_SCEPTILE; item = ITEM_GRASSITE;  mega = SPECIES_SCEPTILE_MEGA; }
    PARAMETRIZE { species = SPECIES_BLAZIKEN; item = ITEM_FIREITE; mega = SPECIES_BLAZIKEN_MEGA; }
    PARAMETRIZE { species = SPECIES_SWAMPERT; item = ITEM_WATERITE; mega = SPECIES_SWAMPERT_MEGA; }
    GIVEN {
        PLAYER(species) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
    } THEN {
        EXPECT_EQ(player->species, mega);
    }
}
