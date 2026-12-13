#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "battle.h"
#include "fieldmap.h"
#include "item.h"
#include "overworld.h"
#include "pokemon.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/metatile_labels.h"
#include "constants/vars.h"

// Super Emerald: Kukui's expedition in Sevii (AUDIT pass 27)
void SE_ZQ_PickPrimaCrystal(void);
void SE_ZQ_MarkPrimaCrystal(void);
void SE_ZQ_CountTrials(void);
void SE_ZQ_SensorsChecked(void);
void SE_ZQ_CheckPractice(void);
void SE_ZQ_UpdateKiaweVents(void);
bool32 SE_ZQ_IsObjectHidden(u16 flagId);

static void ClearPrima(void)
{
    FlagClear(FLAG_SE_ZC_PRIMA_NORMALIUM);
    FlagClear(FLAG_SE_ZC_PRIMA_FIRIUM);
    FlagClear(FLAG_SE_ZC_PRIMA_ROCKIUM);
}

TEST("SE Z-quest: continuing an old Cape Brink save replaces the old item ball with the new NPCs")
{
    const u8 group = MAP_GROUP(MAP_TWO_ISLAND_CAPE_BRINK);
    const u8 num = MAP_NUM(MAP_TWO_ISLAND_CAPE_BRINK);
    gSaveBlock1Ptr->location.mapGroup = group;
    gSaveBlock1Ptr->location.mapNum = num;
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(group, num);
    struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    LoadObjEventTemplatesFromHeader();
    const u8 oldBallId = templates[2].localId;
    templates[0].x = 123;
    templates[2].graphicsId = OBJ_EVENT_GFX_ITEM_BALL;
    templates[2].flagId = FLAG_SE_ZC_ELECTRIUM;
    memset(&templates[3], 0, sizeof(templates[3]));
    gObjectEvents[0].active = TRUE;
    gObjectEvents[0].mapGroup = group;
    gObjectEvents[0].mapNum = num;
    gObjectEvents[0].localId = oldBallId;

    VarSet(VAR_SE_MAPVIEW_VERSION, 5);
    EXPECT(SE_RefreshSavedMapObjects());
    EXPECT(!gObjectEvents[0].active);
    EXPECT_EQ(templates[0].x, 123);
    EXPECT_EQ(templates[2].graphicsId, OBJ_EVENT_GFX_SE_SOPHOCLES);
    EXPECT_EQ(templates[2].flagId, FLAG_SE_ZOBJ_TRIAL_CAPTAIN);
    EXPECT_EQ(templates[3].graphicsId, OBJ_EVENT_GFX_SE_MOLAYNE);
    VarSet(VAR_SE_MAPVIEW_VERSION, SE_MAPVIEW_VERSION);
    EXPECT(!SE_RefreshSavedMapObjects());
}

TEST("SE map saves: Reshiram's old Cinnabar slot is removed safely")
{
    const u8 group = MAP_GROUP(MAP_CINNABAR_ISLAND);
    const u8 num = MAP_NUM(MAP_CINNABAR_ISLAND);
    gSaveBlock1Ptr->location.mapGroup = group;
    gSaveBlock1Ptr->location.mapNum = num;
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(group, num);
    LoadObjEventTemplatesFromHeader();
    struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    const u8 oldSlot = 4;
    for (u32 i = gMapHeader.events->objectEventCount; i > oldSlot; i--)
    {
        templates[i] = templates[i - 1];
        templates[i].localId++;
    }
    const u8 oldLocalId = oldSlot + 1;
    templates[oldSlot] = (struct ObjectEventTemplate){
        .localId = oldLocalId,
        .graphicsId = OBJ_EVENT_GFX_SPECIES(RESHIRAM),
        .flagId = FLAG_SE_LEG_RESHIRAM,
        .x = 12,
        .y = -4,
    };
    templates[2].x = 21; // Bill's scripted position
    for (u32 i = 0; i < 2; i++)
    {
        gObjectEvents[i].active = TRUE;
        gObjectEvents[i].mapGroup = group;
        gObjectEvents[i].mapNum = num;
        gObjectEvents[i].localId = oldLocalId + i;
    }
    VarSet(VAR_SE_MAPVIEW_VERSION, SE_MAPVIEW_VERSION);
    FlagSet(FLAG_SE_LEG_RESHIRAM);
    EXPECT(SE_RefreshSavedMapObjects());
    EXPECT(!gObjectEvents[0].active);
    EXPECT(gObjectEvents[1].active);
    EXPECT_EQ(gObjectEvents[1].localId, oldLocalId);
    EXPECT_EQ(templates[oldSlot].graphicsId, gMapHeader.events->objectEvents[oldSlot].graphicsId);
    EXPECT_EQ(templates[2].x, 21);
    EXPECT(FlagGet(FLAG_SE_LEG_RESHIRAM));
    EXPECT(!SE_RefreshSavedMapObjects());
}

TEST("SE map saves: continuing in Kanto Victory Road loads the new Reshiram event")
{
    const u8 group = MAP_GROUP(MAP_VICTORY_ROAD_KANTO_B2F_HNS);
    const u8 num = MAP_NUM(MAP_VICTORY_ROAD_KANTO_B2F_HNS);
    gSaveBlock1Ptr->location.mapGroup = group;
    gSaveBlock1Ptr->location.mapNum = num;
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(group, num);
    LoadObjEventTemplatesFromHeader();
    struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    const u8 slot = LOCALID_SE_LEG_RESHIRAM - 1;
    EXPECT_EQ(templates[slot].flagId, FLAG_SE_LEG_RESHIRAM);
    memset(&templates[slot], 0, sizeof(templates[slot]));
    templates[0].x = 123;
    EXPECT(SE_RefreshSavedMapObjects());
    EXPECT_EQ(templates[slot].flagId, FLAG_SE_LEG_RESHIRAM);
    EXPECT_EQ(templates[slot].x, 16);
    EXPECT_EQ(templates[slot].y, 17);
    EXPECT_EQ(templates[0].x, 123);
    EXPECT(!SE_RefreshSavedMapObjects());

    gObjectEvents[0].active = TRUE;
    gObjectEvents[0].mapGroup = group;
    gObjectEvents[0].mapNum = num;
    gObjectEvents[0].localId = LOCALID_SE_LEG_RESHIRAM;
    FlagClear(FLAG_SE_KANTO_CHAMPION);
    FlagSet(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    SE_RemoveHiddenSavedLegends();
    EXPECT(!gObjectEvents[0].active);
}

TEST("SE postgame: visiting legendaries unlock after their host region's League")
{
    static const struct {
        u16 encounter;
        mapsec_u16_t mapSection;
        u16 league;
    } cases[] = {
        {FLAG_SE_LEG_XERNEAS, MAPSEC_ROUTE_120, FLAG_SYS_GAME_CLEAR},
        {FLAG_SE_LEG_YVELTAL, MAPSEC_MT_PYRE, FLAG_SYS_GAME_CLEAR},
        {FLAG_SE_LEG_KORAIDON, MAPSEC_MT_MORTAR, FLAG_SE_JOHTO_LEAGUE_CLEARED},
        {FLAG_SE_LEG_TING_LU, MAPSEC_UNION_CAVE, FLAG_SE_JOHTO_LEAGUE_CLEARED},
        {FLAG_HIDE_MOLTRES, MAPSEC_MT_SILVER, FLAG_SE_JOHTO_LEAGUE_CLEARED},
        {FLAG_SE_LEG_RESHIRAM, MAPSEC_KANTO_VICTORY_ROAD, FLAG_SE_KANTO_CHAMPION},
        {FLAG_SE_LEG_COBALION, MAPSEC_ROCK_TUNNEL, FLAG_SE_KANTO_CHAMPION},
        {FLAG_SE_LEG_ZACIAN, MAPSEC_ETERNA_FOREST, FLAG_SE_SINNOH_LEAGUE_CLEARED},
        {FLAG_SE_LEG_ARTICUNO_GALAR, MAPSEC_PAL_PARK, FLAG_SE_SINNOH_LEAGUE_CLEARED},
        {FLAG_SN_HIDE_REGISTEEL, MAPSEC_IRON_RUINS, FLAG_SE_SINNOH_LEAGUE_CLEARED},
        {FLAG_SN_HIDE_REGIROCK, MAPSEC_ROCK_PEAK_RUINS, FLAG_SE_SINNOH_LEAGUE_CLEARED},
        {FLAG_SE_LEG_COSMOG, MAPSEC_RUIN_VALLEY, FLAG_SE_SINNOH_LEAGUE_CLEARED},
    };

    for (u32 i = 0; i < ARRAY_COUNT(cases); i++)
    {
        FlagClear(cases[i].encounter);
        FlagClear(cases[i].league);
        EXPECT(SE_ShouldHideLegend(cases[i].encounter, cases[i].mapSection));
        FlagSet(cases[i].league);
        EXPECT(!SE_ShouldHideLegend(cases[i].encounter, cases[i].mapSection));
    }

    FlagClear(FLAG_SE_KANTO_CHAMPION);
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_RESHIRAM, MAPSEC_KANTO_VICTORY_ROAD));
    EXPECT(!SE_ShouldHideLegend(FLAG_SE_LEG_COSMOG, MAPSEC_RUIN_VALLEY));
    FlagSet(FLAG_SE_KANTO_CHAMPION);
    FlagSet(FLAG_SE_LEG_RESHIRAM);
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_RESHIRAM, MAPSEC_KANTO_VICTORY_ROAD));
    EXPECT(!SE_ShouldHideLegend(FLAG_HIDE_ARTICUNO, MAPSEC_SEAFOAM_ISLANDS));
    EXPECT(!SE_ShouldHideLegend(FLAG_HIDE_REGICE, MAPSEC_ISLAND_CAVE));

    FlagClear(FLAG_SE_LEG_VICTINI);
    FlagClear(FLAG_SE_LEG_GOUGING_FIRE);
    FlagClear(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_VICTINI, MAPSEC_POKEMON_MANSION));
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_GOUGING_FIRE, MAPSEC_ROUTE_28));
    FlagSet(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    EXPECT(!SE_ShouldHideLegend(FLAG_SE_LEG_VICTINI, MAPSEC_POKEMON_MANSION));
    EXPECT(!SE_ShouldHideLegend(FLAG_SE_LEG_GOUGING_FIRE, MAPSEC_ROUTE_28));
}

TEST("SE map saves: a cloned object keeps the script of its source on continue")
{
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_FIVE_ISLAND), MAP_NUM(MAP_FIVE_ISLAND));
    LoadObjEventTemplatesFromHeader();
    for (u32 i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        struct ObjectEventTemplate *clone = &gSaveBlock1Ptr->objectEventTemplates[i];
        if (clone->kind != OBJ_KIND_CLONE)
            continue;
        const u8 *script = clone->script;
        EXPECT(script != NULL);
        clone->script = NULL;
        LoadSaveblockObjEventScripts();
        EXPECT(clone->script == script);
        return;
    }
    EXPECT(FALSE);
}

TEST("SE Z-quest: Kiawe's vents show their saved state and preserve collision and elevation")
{
    gBackupMapLayout = (struct BackupMapLayout) { .width = 32, .height = 36, .map = sBackupMapData };
    const u16 cold = METATILE_SeviiIslands123_FireVent | PACK_COLLISION(1) | PACK_ELEVATION(3);
    MapGridSetMetatileEntryAt(6 + MAP_OFFSET, 14 + MAP_OFFSET, cold);
    MapGridSetMetatileEntryAt(12 + MAP_OFFSET, 13 + MAP_OFFSET, cold);
    MapGridSetMetatileEntryAt(8 + MAP_OFFSET, 13 + MAP_OFFSET, cold);

    FlagClear(FLAG_SE_ZQ_KIAWE_LIT);
    VarSet(VAR_TEMP_4, 1);
    SE_ZQ_UpdateKiaweVents();
    EXPECT_EQ(MapGridGetMetatileIdAt(6 + MAP_OFFSET, 14 + MAP_OFFSET), METATILE_SeviiIslands123_LitFireVent);
    EXPECT_EQ(MapGridGetMetatileIdAt(12 + MAP_OFFSET, 13 + MAP_OFFSET), METATILE_SeviiIslands123_FireVent);
    EXPECT_EQ(MapGridGetCollisionAt(6 + MAP_OFFSET, 14 + MAP_OFFSET), 1);
    EXPECT_EQ(MapGridGetElevationAt(6 + MAP_OFFSET, 14 + MAP_OFFSET), 3);

    VarSet(VAR_TEMP_4, 0);
    SE_ZQ_UpdateKiaweVents();
    EXPECT_EQ(MapGridGetMetatileIdAt(6 + MAP_OFFSET, 14 + MAP_OFFSET), METATILE_SeviiIslands123_FireVent);
    FlagSet(FLAG_SE_ZQ_KIAWE_LIT);
    SE_ZQ_UpdateKiaweVents();
    EXPECT_EQ(MapGridGetMetatileIdAt(8 + MAP_OFFSET, 13 + MAP_OFFSET), METATILE_SeviiIslands123_LitFireVent);
}

static u16 Take(u16 preferred)
{
    gSpecialVar_0x8004 = preferred;
    SE_ZQ_PickPrimaCrystal();
    gSpecialVar_0x8004 = gSpecialVar_Result;
    SE_ZQ_MarkPrimaCrystal();
    return gSpecialVar_Result;
}

TEST("SE Z-quest: the three One Island sources always give the three One Island crystals")
{
    static const u16 orders[][3] = {
        {ITEM_FIRIUM_Z, ITEM_FIRIUM_Z, ITEM_ROCKIUM_Z},
        {ITEM_ROCKIUM_Z, ITEM_FIRIUM_Z, ITEM_ROCKIUM_Z},
        {ITEM_NORMALIUM_Z, ITEM_ROCKIUM_Z, ITEM_FIRIUM_Z},
        {ITEM_ROCKIUM_Z, ITEM_ROCKIUM_Z, ITEM_ROCKIUM_Z},
    };
    u32 i;
    for (i = 0; i < ARRAY_COUNT(orders); i++)
    {
        u16 a, b, c;
        ClearPrima();
        a = Take(orders[i][0]);
        b = Take(orders[i][1]);
        c = Take(orders[i][2]);
        EXPECT(a != b && b != c && a != c);
        EXPECT(a == ITEM_NORMALIUM_Z || a == ITEM_FIRIUM_Z || a == ITEM_ROCKIUM_Z);
        EXPECT(b == ITEM_NORMALIUM_Z || b == ITEM_FIRIUM_Z || b == ITEM_ROCKIUM_Z);
        EXPECT(c == ITEM_NORMALIUM_Z || c == ITEM_FIRIUM_Z || c == ITEM_ROCKIUM_Z);
        EXPECT_EQ(Take(ITEM_FIRIUM_Z), ITEM_NONE);
    }
}

TEST("SE Z-quest: trials counted, Tapus and Ultra Beasts wait for Burnet's report")
{
    FlagClear(FLAG_SE_ZQ_TRIAL_MALLOW);
    FlagClear(FLAG_SE_ZQ_TRIAL_LANA);
    FlagSet(FLAG_SE_ZQ_TRIAL_OLIVIA);
    FlagSet(FLAG_SE_ZQ_TRIAL_MINA);
    SE_ZQ_CountTrials();
    EXPECT_EQ(gSpecialVar_Result, 2);

    FlagClear(FLAG_SE_ZQ_REPORTED);
    FlagClear(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    FlagClear(FLAG_SE_LEG_TAPU_KOKO);
    FlagClear(FLAG_SE_LEG_NIHILEGO);
    FlagClear(FLAG_SE_LEG_NAGANADEL);
    FlagClear(FLAG_SE_LEG_COSMOG);
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_TAPU_KOKO, MAPSEC_KINDLE_ROAD));
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_NIHILEGO, MAPSEC_CAPE_BRINK));
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_NAGANADEL, MAPSEC_CANYON_ENTRANCE));
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_COSMOG, MAPSEC_RUIN_VALLEY));
    FlagSet(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_TAPU_KOKO, MAPSEC_KINDLE_ROAD));
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_NIHILEGO, MAPSEC_CAPE_BRINK));
    FlagClear(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_LUSAMINE_TOWN));
    EXPECT(SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_LUSAMINE_CAPE));
    FlagSet(FLAG_SE_ZQ_REPORTED);
    EXPECT(!SE_ShouldHideLegend(FLAG_SE_LEG_TAPU_KOKO, MAPSEC_KINDLE_ROAD));
    EXPECT(!SE_ShouldHideLegend(FLAG_SE_LEG_NIHILEGO, MAPSEC_CAPE_BRINK));
    EXPECT(!SE_ShouldHideLegend(FLAG_SE_LEG_NAGANADEL, MAPSEC_CANYON_ENTRANCE));
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_COSMOG, MAPSEC_RUIN_VALLEY));
    FlagSet(FLAG_SE_LEG_TAPU_KOKO);
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_TAPU_KOKO, MAPSEC_KINDLE_ROAD));
    FlagSet(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    EXPECT(!SE_ShouldHideLegend(FLAG_SE_LEG_COSMOG, MAPSEC_RUIN_VALLEY));
    FlagClear(FLAG_SE_LEG_TAPU_KOKO);
    FlagClear(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    EXPECT(SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_LUSAMINE_TOWN));
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_LUSAMINE_CAPE));
}

TEST("SE Z-quest: Hau and Gladion follow the quest state, the captains are always there")
{
    VarSet(VAR_SE_ZQ_STATE, 0);
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_HAU_ARRIVAL));
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_HAU_HOUSE));
    EXPECT(SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_HAU_OUTSIDE));
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_TRIAL_CAPTAIN)); // they send the player to Kukui
    VarSet(VAR_SE_ZQ_STATE, 1);
    EXPECT(SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_HAU_ARRIVAL));
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_HAU_HOUSE));
    VarSet(VAR_SE_ZQ_STATE, 2);
    EXPECT(SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_HAU_HOUSE));
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_HAU_OUTSIDE));
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_TRIAL_CAPTAIN));
    VarSet(VAR_SE_ROCKET_QUEST, 6);
    EXPECT(SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_GLADION));
    VarSet(VAR_SE_ROCKET_QUEST, 7);
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_GLADION));
}

TEST("SE Z-quest: Hau checks the ring and a healthy crystal holder with PP")
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    struct Pokemon saved[PARTY_SIZE];
    const u16 moves[MAX_MON_MOVES] = {MOVE_THUNDERBOLT, MOVE_NONE, MOVE_NONE, MOVE_NONE};
    const u16 crystal = ITEM_ELECTRIUM_Z, zeroHp = 0;
    const u8 noPp = 0, usablePp = 1;
    bool32 ringWasInBag = CheckBagHasItem(ITEM_Z_POWER_RING, 1);
    u32 i;

    memcpy(saved, party, sizeof(saved));
    memset(party, 0, sizeof(saved));
    if (ringWasInBag)
        EXPECT(RemoveBagItem(ITEM_Z_POWER_RING, 1));

    CreateMonWithIVs(&party[0], SPECIES_PIKACHU, 30, 0, OTID_STRUCT_PRESET(0), 0);
    for (i = 0; i < MAX_MON_MOVES; i++)
        SetMonData(&party[0], MON_DATA_MOVE1 + i, &moves[i]);
    SetMonData(&party[0], MON_DATA_PP1, &usablePp);
    SetMonData(&party[0], MON_DATA_HELD_ITEM, &crystal);
    party[1] = party[0];

    SE_ZQ_CheckPractice();
    EXPECT_EQ(gSpecialVar_Result, 3);

    EXPECT(AddBagItem(ITEM_Z_POWER_RING, 1));
    SetMonData(&party[0], MON_DATA_HP, &zeroHp);
    SetMonData(&party[1], MON_DATA_PP1, &noPp);
    SE_ZQ_CheckPractice();
    EXPECT_EQ(gSpecialVar_Result, 4);

    SetMonData(&party[1], MON_DATA_PP1, &usablePp);
    SE_ZQ_CheckPractice();
    EXPECT_EQ(gSpecialVar_Result, 1);

    const u16 statusMove = MOVE_THUNDER_WAVE;
    SetMonData(&party[1], MON_DATA_MOVE1, &statusMove);
    SE_ZQ_CheckPractice();
    EXPECT_EQ(gSpecialVar_Result, 1); // Z-Thunder Wave also works.

    if (!ringWasInBag)
        EXPECT(RemoveBagItem(ITEM_Z_POWER_RING, 1));
    memcpy(party, saved, sizeof(saved));
}

// AUDIT pass 39: seven trials (Ilima, Kiawe and Sophocles joined later)
static void ClearTrials(void)
{
    FlagClear(FLAG_SE_ZQ_TRIAL_MALLOW);
    FlagClear(FLAG_SE_ZQ_TRIAL_LANA);
    FlagClear(FLAG_SE_ZQ_TRIAL_OLIVIA);
    FlagClear(FLAG_SE_ZQ_TRIAL_MINA);
    FlagClear(FLAG_SE_ZQ_TRIAL_ILIMA);
    FlagClear(FLAG_SE_ZQ_TRIAL_KIAWE);
    FlagClear(FLAG_SE_ZQ_TRIAL_SOPHOCLES);
}

TEST("SE Z-quest: the seven trials are counted, in any order")
{
    ClearTrials();
    FlagSet(FLAG_SE_ZQ_TRIAL_SOPHOCLES);
    FlagSet(FLAG_SE_ZQ_TRIAL_KIAWE);
    SE_ZQ_CountTrials();
    EXPECT_EQ(gSpecialVar_Result, 2);
    FlagSet(FLAG_SE_ZQ_TRIAL_MALLOW);
    FlagSet(FLAG_SE_ZQ_TRIAL_LANA);
    FlagSet(FLAG_SE_ZQ_TRIAL_OLIVIA);
    FlagSet(FLAG_SE_ZQ_TRIAL_MINA);
    SE_ZQ_CountTrials();
    EXPECT_EQ(gSpecialVar_Result, 6);
    FlagSet(FLAG_SE_ZQ_TRIAL_ILIMA);
    SE_ZQ_CountTrials();
    EXPECT_EQ(gSpecialVar_Result, 7);
    ClearTrials();
}

TEST("SE Z-quest: Sophocles' sensors, Kahili after the introduction, the new captains always there")
{
    FlagClear(FLAG_SE_ZQ_SOPH_SENSOR_1);
    FlagClear(FLAG_SE_ZQ_SOPH_SENSOR_2);
    FlagClear(FLAG_SE_ZQ_SOPH_SENSOR_3);
    SE_ZQ_SensorsChecked();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    FlagSet(FLAG_SE_ZQ_SOPH_SENSOR_3);
    FlagSet(FLAG_SE_ZQ_SOPH_SENSOR_1);
    SE_ZQ_SensorsChecked();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    FlagSet(FLAG_SE_ZQ_SOPH_SENSOR_2);
    SE_ZQ_SensorsChecked();
    EXPECT_EQ(gSpecialVar_Result, TRUE);

    VarSet(VAR_SE_ZQ_STATE, 1);
    EXPECT(SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_KAHILI));
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_TRIAL_CAPTAIN));
    VarSet(VAR_SE_ZQ_STATE, 2);
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_KAHILI));
    VarSet(VAR_SE_ZQ_STATE, 3);
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_KAHILI));
    VarSet(VAR_SE_ZQ_STATE, 0);
}
