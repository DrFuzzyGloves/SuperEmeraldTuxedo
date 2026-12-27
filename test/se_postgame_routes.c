#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "item.h"
#include "overworld.h"
#include "script.h"
#include "se_ships.h"
#include "string_util.h"
#include "constants/items.h"
#include "constants/se_ships.h"

extern const u8 CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_CheckAddHelixFossilToList[];
extern const u8 CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_CheckAddDomeFossilToList[];
extern const u8 CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_CheckAddOldAmberToList[];

// Super Emerald: the Region Ticket opens Vermilion, Olivine, Slateport, and Canalave.
// Lilycove, the Battle Frontier, and the Sevii Islands keep their own rules.

static void SetUpRegionTicket(void)
{
    FlagSet(FLAG_SYS_GAME_CLEAR);
    AddBagItem(ITEM_REGION_TICKET, 1);
}

TEST("SE postgame: the four ports stay closed without the Region Ticket")
{
    FlagSet(FLAG_SYS_GAME_CLEAR);

    EXPECT(!SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_OLIVINE));
    EXPECT(!SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_SLATEPORT));
    EXPECT(!SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_VERMILION));
    EXPECT(!SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_CANALAVE));
    EXPECT(!SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_CANALAVE));
}

TEST("SE postgame: the Region Ticket opens every trip among the four ports")
{
    SetUpRegionTicket();

    EXPECT(SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_OLIVINE));
    EXPECT(SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_SLATEPORT));
    EXPECT(SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_VERMILION));
    EXPECT(SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_CANALAVE));
    EXPECT(SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_CANALAVE));
    EXPECT(SeIsShipRouteOpen(SE_PORT_CANALAVE, SE_PORT_SLATEPORT));
    EXPECT(SeIsShipRouteOpen(SE_PORT_CANALAVE, SE_PORT_OLIVINE));
    EXPECT(SeIsShipRouteOpen(SE_PORT_CANALAVE, SE_PORT_VERMILION));
    EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_SLATEPORT));
    EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_OLIVINE));
    EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_CANALAVE));

    EXPECT(!SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_SEVII));
    AddBagItem(ITEM_RAINBOW_PASS, 1);
    EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_SEVII));
}

TEST("SE postgame: Lilycove still waits for the Hoenn League")
{
    EXPECT(!SeIsShipRouteOpen(SE_PORT_LILYCOVE, SE_PORT_SLATEPORT));
    FlagSet(FLAG_SYS_GAME_CLEAR);
    EXPECT(SeIsShipRouteOpen(SE_PORT_LILYCOVE, SE_PORT_SLATEPORT));
}

TEST("SE postgame: the port card names what a closed route still needs")
{
    FlagSet(FLAG_SYS_GAME_CLEAR);
    EXPECT(SeGetShipRequirement(SE_PORT_SLATEPORT, SE_PORT_CANALAVE) != NULL);
    EXPECT_EQ(StringCompare(SeGetShipRequirement(SE_PORT_SLATEPORT, SE_PORT_CANALAVE), COMPOUND_STRING("Need REGION TICKET")), 0);
}

TEST("SE postgame: leaving a cruise with a field move clears the destination and sailing state")
{
    static void (*const resetAfterFieldMove[])(void) = {
        Overworld_ResetStateAfterFly,
        Overworld_ResetStateAfterTeleport,
        Overworld_ResetStateAfterDigEscRope,
    };

    for (u32 i = 0; i < ARRAY_COUNT(resetAfterFieldMove); i++)
    {
        VarSet(VAR_SE_CRUISE_STATE, 2);
        VarSet(VAR_SE_CRUISE_DEST, SE_PORT_CANALAVE);
        FlagSet(FLAG_SYS_CRUISE_MODE);

        resetAfterFieldMove[i]();

        EXPECT_EQ(VarGet(VAR_SE_CRUISE_STATE), 0);
        EXPECT_EQ(VarGet(VAR_SE_CRUISE_DEST), 0);
        EXPECT(!FlagGet(FLAG_SYS_CRUISE_MODE));
    }
}

TEST("SE postgame: Cinnabar needs the fossil in the Bag even if it was obtained before")
{
    static const struct {
        const u8 *script;
        u16 item;
        u16 obtained;
        u16 revived;
    } fossils[] = {
        {CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_CheckAddHelixFossilToList, ITEM_HELIX_FOSSIL, FLAG_GOT_HELIX_FOSSIL, FLAG_REVIVED_HELIX},
        {CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_CheckAddDomeFossilToList, ITEM_DOME_FOSSIL, FLAG_GOT_DOME_FOSSIL, FLAG_REVIVED_DOME},
        {CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_CheckAddOldAmberToList, ITEM_OLD_AMBER, FLAG_GOT_OLD_AMBER, FLAG_REVIVED_AMBER},
    };

    for (u32 i = 0; i < ARRAY_COUNT(fossils); i++)
    {
        FlagSet(fossils[i].obtained);
        EXPECT(AddBagItem(fossils[i].item, 1));
        RunScriptImmediately(fossils[i].script);
        EXPECT_EQ(gSpecialVar_Result, TRUE);

        EXPECT(RemoveBagItem(fossils[i].item, 1));
        RunScriptImmediately(fossils[i].script);
        EXPECT_EQ(gSpecialVar_Result, FALSE);

        EXPECT(AddBagItem(fossils[i].item, 1));
        FlagSet(fossils[i].revived);
        RunScriptImmediately(fossils[i].script);
        EXPECT_EQ(gSpecialVar_Result, FALSE);
    }
}
