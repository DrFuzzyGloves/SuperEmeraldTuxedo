#include "global.h"
#include "test/battle.h"
#include "event_data.h"
#include "se_pwt.h"
#include "constants/se_pwt.h"
#include "constants/vars.h"
#include "constants/battle_frontier.h"
#include "constants/frontier_util.h"
#include "battle_terastal.h"

// Super Emerald: PWT formats (AUDIT pass 29). The rules are those of the challenge entered (pass 35):
// a PWT challenge in progress (VAR_FRONTIER_FACILITY Dome, CHALLENGE_STATUS_SAVING) with its format.
static void SetPwtFormat(bool32 inPwt, u32 format)
{
    u16 map = inPwt ? MAP_POKEMON_WORLD_TOURNAMENT_ROOM : MAP_LITTLEROOT_TOWN;
    gSaveBlock1Ptr->location.mapNum = map & 0xFF; // MAP_* = num | (group << 8)
    gSaveBlock1Ptr->location.mapGroup = map >> 8;
    VarSet(VAR_SE_PWT_FORMAT, format);
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_DOME);
    VarSet(VAR_SE_FMT_CHALLENGE, format < SE_PWT_FORMATS_COUNT ? format + 1 : 0);
    gSaveBlock2Ptr->frontier.challengeStatus = inPwt ? CHALLENGE_STATUS_SAVING : 0;
}

TEST("SE PWT: the format comes from the var and only applies in the PWT")
{
    SetPwtFormat(TRUE, SE_PWT_FORMAT_STANDARD);
    EXPECT(!SE_PwtDynamaxAllowed());
    EXPECT(!SE_PwtTacticalRules());
    SetPwtFormat(TRUE, SE_PWT_FORMAT_TACTICAL);
    EXPECT(SE_PwtDynamaxAllowed());
    EXPECT(SE_PwtTacticalRules());
    SetPwtFormat(TRUE, SE_PWT_FORMAT_FREE);
    EXPECT(SE_PwtDynamaxAllowed());
    EXPECT(!SE_PwtTacticalRules());
    SetPwtFormat(FALSE, SE_PWT_FORMAT_TACTICAL);
    EXPECT(!SE_PwtDynamaxAllowed());
    EXPECT(!SE_PwtTacticalRules());
    SetPwtFormat(TRUE, 0x1234); // garbage: Standard
    EXPECT_EQ(SE_PwtFormat(), SE_PWT_FORMAT_STANDARD);
    SetPwtFormat(FALSE, SE_PWT_FORMAT_STANDARD);
}

SINGLE_BATTLE_TEST("SE PWT: after a Mega Evolution, Tactical blocks Dynamax and Free allows it")
{
    u32 format;
    PARAMETRIZE { format = SE_PWT_FORMAT_TACTICAL; }
    PARAMETRIZE { format = SE_PWT_FORMAT_FREE; }
    SetPwtFormat(TRUE, format);
    GIVEN {
        PLAYER(SPECIES_VENUSAUR) { Item(ITEM_VENUSAURITE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 1); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_SCRATCH, gimmick: GIMMICK_DYNAMAX); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
        if (format == SE_PWT_FORMAT_FREE) {
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_DYNAMAX_GROWTH, player);
            MESSAGE("Wobbuffet used Max Strike!");
        } else {
            NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_DYNAMAX_GROWTH, player);
            MESSAGE("Wobbuffet used Scratch!");
        }
    } THEN {
        SetPwtFormat(FALSE, SE_PWT_FORMAT_STANDARD);
    }
}

SINGLE_BATTLE_TEST("SE PWT: the opponent follows the Tactical rules too")
{
    u32 format;
    PARAMETRIZE { format = SE_PWT_FORMAT_TACTICAL; }
    PARAMETRIZE { format = SE_PWT_FORMAT_FREE; }
    SetPwtFormat(TRUE, format);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_VENUSAUR) { Item(ITEM_VENUSAURITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(player, MOVE_CELEBRATE); }
        TURN { SWITCH(opponent, 1); MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(opponent, MOVE_SCRATCH, gimmick: GIMMICK_DYNAMAX); MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, opponent);
        if (format == SE_PWT_FORMAT_FREE) {
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_DYNAMAX_GROWTH, opponent);
            MESSAGE("The opposing Wobbuffet used Max Strike!");
        } else {
            NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_DYNAMAX_GROWTH, opponent);
            MESSAGE("The opposing Wobbuffet used Scratch!");
        }
    } THEN {
        SetPwtFormat(FALSE, SE_PWT_FORMAT_STANDARD);
    }
}

DOUBLE_BATTLE_TEST("SE PWT: in Tactical doubles both Pokemon share the one gimmick")
{
    u32 format;
    PARAMETRIZE { format = SE_PWT_FORMAT_TACTICAL; }
    PARAMETRIZE { format = SE_PWT_FORMAT_FREE; }
    SetPwtFormat(TRUE, format);
    GIVEN {
        PLAYER(SPECIES_VENUSAUR) { Item(ITEM_VENUSAURITE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(playerRight, MOVE_SCRATCH, target: opponentLeft, gimmick: GIMMICK_DYNAMAX); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, playerLeft);
        if (format == SE_PWT_FORMAT_FREE) {
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_DYNAMAX_GROWTH, playerRight);
        } else {
            NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_DYNAMAX_GROWTH, playerRight);
            MESSAGE("Wobbuffet used Scratch!");
        }
    } THEN {
        SetPwtFormat(FALSE, SE_PWT_FORMAT_STANDARD);
    }
}

// The Tera Orb stays charged independently of the active tournament rules.
TEST("SE PWT: The Tera Orb stays charged and Standard still blocks Terastallization")
{
    SetPwtFormat(TRUE, SE_PWT_FORMAT_STANDARD);
    EXPECT(!SE_PwtTeraAllowed());
    EXPECT(IsTeraOrbCharged());
    SetPwtFormat(TRUE, SE_PWT_FORMAT_TACTICAL);
    EXPECT(SE_PwtTeraAllowed());
    SetPwtFormat(TRUE, SE_PWT_FORMAT_FREE);
    EXPECT(SE_PwtTeraAllowed());
    SetPwtFormat(FALSE, SE_PWT_FORMAT_STANDARD);
    EXPECT(SE_PwtTeraAllowed());
    FlagClear(FLAG_SE_TERA_ORB_CHARGED);
    EXPECT(IsTeraOrbCharged());
}

SINGLE_BATTLE_TEST("SE PWT: Standard blocks Terastallization, Tactical counts it as the one gimmick")
{
    u32 format;
    PARAMETRIZE { format = SE_PWT_FORMAT_STANDARD; }
    PARAMETRIZE { format = SE_PWT_FORMAT_TACTICAL; }
    PARAMETRIZE { format = SE_PWT_FORMAT_FREE; }
    SetPwtFormat(TRUE, format);
    GIVEN {
        PLAYER(SPECIES_VENUSAUR) { Item(ITEM_VENUSAURITE); }
        PLAYER(SPECIES_WOBBUFFET) { TeraType(TYPE_FLYING); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 1); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_TERA); MOVE(opponent, MOVE_EARTHQUAKE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
        if (format == SE_PWT_FORMAT_FREE) {
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TERA_ACTIVATE, player);
            MESSAGE("It doesn't affect Wobbuffet…");
        } else {
            NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_TERA_ACTIVATE, player);
            HP_BAR(player);
        }
    } THEN {
        SetPwtFormat(FALSE, SE_PWT_FORMAT_STANDARD);
    }
}
