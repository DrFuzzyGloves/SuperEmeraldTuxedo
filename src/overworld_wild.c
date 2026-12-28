#include "global.h"
#include "overworld_wild.h"
#include "battle_setup.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect_helpers.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "metatile_behavior.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "random.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "wild_encounter.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/pokemon.h"
#include "constants/species.h"
#include "constants/trainer_types.h"

// - OOOO - Overworld Wild
#define OW_WILD_MAX_REROLLS      16
#define OW_WILD_CELL_COUNT       72
#define OW_WILD_SPAWN_DELAY      30 // frames after spawn before first wander roll
#define OW_WILD_MAX_SLOTS        OBJ_EVENT_ID_OW_WILD_COUNT // 8
#define OW_WILD_SLOT_NONE        0xFF
#define OW_WILD_OBJECT_SOFT_CAP  15 // leave one object-event slot free
#define OW_WILD_MIN_FREE_TILES   80
#define OW_WILD_MIN_FREE_PALS    2  // species pal; reflective needs another for the tint
#define OW_WILD_SPRITE_RESERVE   6  // leave room for map FX / shadows during enter
#define OW_WILD_IDLE_ARMED       180
#define OW_WILD_POPULATE_COUNT   3
#define OW_WILD_POPULATE_INTERVAL 45 // give palette/tile load breathing room between bursts
#define OW_WILD_POPULATE_START_DELAY 60 // wait after map enter before first populate spawn

enum
{
    OW_WILD_STATE_NONE,
    OW_WILD_STATE_ACTIVE,
    OW_WILD_STATE_STARTING_BATTLE,
};

enum
{
    OW_IDLE_PHASE_ARMED,
    OW_IDLE_PHASE_SECONDARY,
};

struct OwWildSlot
{
    u8 state;
    u8 objectId;
    u8 wanderTimer;
    bool8 surfing;
    bool8 reflective; // calm/pond water (etc.) draws a reflection sprite → costs 2 toward visual budget
    s16 x;
    s16 y;
    struct Pokemon pending;
};

static EWRAM_DATA struct OwWildSlot sOwWildSlots[OW_WILD_MAX_SLOTS];
static EWRAM_DATA bool8 sOwWildPaused;
static EWRAM_DATA u8 sOwWildEngagedSlot;
static EWRAM_DATA u8 sOwWildQueuedSlot;
static EWRAM_DATA u8 sOwIdlePhase;
static EWRAM_DATA u16 sOwIdleTimer;
static EWRAM_DATA u16 sOwIdleSecondary;
static EWRAM_DATA u8 sOwPopulateRemaining;
static EWRAM_DATA u8 sOwPopulateTimer;
static EWRAM_DATA u8 sOwTrackedMapGroup;
static EWRAM_DATA u8 sOwTrackedMapNum;
static EWRAM_DATA bool8 sOwMapTrackValid;
static EWRAM_DATA u8 sOwWildRestoreBudget;
static EWRAM_DATA u16 sOwWildPendingCry;
static EWRAM_DATA bool8 sOwWildLoadedSpriteThisFrame;
static EWRAM_DATA bool8 sOwWildCryThisFrame;
static EWRAM_DATA bool8 sOwWildOccupancyValid;
static EWRAM_DATA s16 sOwWildOccLeft;
static EWRAM_DATA s16 sOwWildOccTop;
static EWRAM_DATA u8 sOwWildOcc[17][20];

enum
{
    OW_WILD_STAGE_NONE,
    OW_WILD_STAGE_STEP,
    OW_WILD_STAGE_IDLE,
    OW_WILD_STAGE_POPULATE,
};

struct OwWildStagedSpawn
{
    bool8 ready;
    bool8 createdThisFrame;
    bool8 surfing;
    bool8 playCry;
    u8 source;
    s16 x;
    s16 y;
    struct Pokemon mon;
};

static EWRAM_DATA struct OwWildStagedSpawn sOwWildStaged;

static bool8 TryStartOwWildBattle(u8 slot, u8 partnerSlot, u8 queuedSlot);
static void ClearStagedOwWildSpawn(void);

static u16 GetOwWildGraphicsId(struct Pokemon *mon, bool8 allowShinyGfx)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    bool32 shiny = allowShinyGfx && IsMonShiny(mon);
    bool32 female = GetMonGender(mon) == MON_FEMALE;

    return species + OBJ_EVENT_MON
        + (shiny ? OBJ_EVENT_MON_SHINY : 0)
        + (female ? OBJ_EVENT_MON_FEMALE : 0);
}

static bool8 OwWildHasGraphics(struct Pokemon *mon, bool8 shiny)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    bool32 female = GetMonGender(mon) == MON_FEMALE;
    return SpeciesToGraphicsInfo(species, shiny, female) != NULL;
}

// Missing species data still has a substitute overworld sprite, so graphics
// alone would let a ?????????? wild onto the map.
static bool8 OwWildMonCanSpawn(struct Pokemon *mon)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);

    if (species == SPECIES_NONE || species >= NUM_SPECIES)
        return FALSE;
    return IsSpeciesEnabled(species);
}

static u8 Chebyshev(s8 x, s8 y)
{
    u8 ax = (x < 0) ? -x : x;
    u8 ay = (y < 0) ? -y : y;
    return (ax > ay) ? ax : ay;
}

static u8 RollToCellIndex(u16 roll)
{
    if (roll < 256)
        return roll / 8;
    if (roll < 544)
        return 32 + (roll - 256) / 12;
    return 56 + (roll - 544) / 30;
}

static void RemapOwWildSpawnOffset(s8 *dx, s8 *dy)
{
    static const s8 sRemap[][4] =
    {
        {-4, -4, -5,  1},
        {-4, -3, -5,  0},
        {-3, -4, -5, -1},
        {-4,  4,  1,  5},
        {-4,  3,  0,  5},
        {-3,  4, -1,  5},
        { 4,  4,  5, -1},
        { 4,  3,  5,  0},
        { 3,  4,  5,  1},
        { 4, -4,  1, -5},
        { 4, -3,  0, -5},
        { 3, -4, -1, -5},
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sRemap); i++)
    {
        if (*dx == sRemap[i][0] && *dy == sRemap[i][1])
        {
            *dx = sRemap[i][2];
            *dy = sRemap[i][3];
            return;
        }
    }
}

static void CellIndexToOffset(u8 index, s8 *dx, s8 *dy)
{
    u8 wantDist;
    u8 count = 0;
    s8 y, x;

    if (index < 32)
    {
        wantDist = 4;
    }
    else if (index < 56)
    {
        wantDist = 3;
        index -= 32;
    }
    else
    {
        wantDist = 2;
        index -= 56;
    }

    for (y = 4; y >= -4; y--)
    {
        for (x = -4; x <= 4; x++)
        {
            if (Chebyshev(x, y) != wantDist)
                continue;
            if (count == index)
            {
                *dx = x;
                *dy = y;
                RemapOwWildSpawnOffset(dx, dy);
                return;
            }
            count++;
        }
    }

    *dx = 0;
    *dy = 2;
}

static void GetPlayerAbsCoords(s16 *x, s16 *y)
{
    *x = gSaveBlock1Ptr->pos.x + MAP_OFFSET;
    *y = gSaveBlock1Ptr->pos.y + MAP_OFFSET;
}

static u8 CountActiveObjectEvents(void)
{
    u8 i, n = 0;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active)
            n++;
    }
    return n;
}

static bool8 TileOccupied(s16 x, s16 y)
{
    u8 i;

    if (sOwWildOccupancyValid
     && x >= sOwWildOccLeft && x < sOwWildOccLeft + 20
     && y >= sOwWildOccTop && y < sOwWildOccTop + 17)
        return sOwWildOcc[y - sOwWildOccTop][x - sOwWildOccLeft];

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active
         && gObjectEvents[i].currentCoords.x == x
         && gObjectEvents[i].currentCoords.y == y)
            return TRUE;
    }
    return FALSE;
}

static void BuildViewOccupancy(s16 left, s16 top)
{
    u8 i;

    memset(sOwWildOcc, 0, sizeof(sOwWildOcc));
    sOwWildOccLeft = left;
    sOwWildOccTop = top;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        s16 x;
        s16 y;

        if (!gObjectEvents[i].active)
            continue;
        x = gObjectEvents[i].currentCoords.x;
        y = gObjectEvents[i].currentCoords.y;
        if (x < left || x >= left + 20 || y < top || y >= top + 17)
            continue;
        sOwWildOcc[y - top][x - left] = TRUE;
    }
    sOwWildOccupancyValid = TRUE;
}

static bool8 IsOwWildTileValid(s16 x, s16 y, bool8 surfing, bool8 forSpawn)
{
    u8 behavior;

    if (MapGridGetCollisionAt(x, y))
        return FALSE;
    if (TileOccupied(x, y))
        return FALSE;

    behavior = MapGridGetMetatileBehaviorAt(x, y);
    if (surfing)
    {
        if (!MetatileBehavior_IsSurfableWaterOrUnderwater(behavior)
         && !MetatileBehavior_IsWaterWildEncounter(behavior))
            return FALSE;
    }
    else if (forSpawn)
    {
        if (!MetatileBehavior_IsLandWildEncounter(behavior))
            return FALSE;
    }
    else
    {
        if (MetatileBehavior_IsSurfableWaterOrUnderwater(behavior))
            return FALSE;
    }

    return TRUE;
}

static bool8 PickSpawnTile(s16 *outX, s16 *outY, bool8 surfing)
{
    u8 attempt;
    s16 playerX, playerY;

    GetPlayerAbsCoords(&playerX, &playerY);

    for (attempt = 0; attempt < OW_WILD_MAX_REROLLS; attempt++)
    {
        u8 index = RollToCellIndex(Random() % 1024);
        s8 dx, dy;
        s16 x, y;

        CellIndexToOffset(index, &dx, &dy);
        x = playerX + dx;
        y = playerY - dy;
        if (IsOwWildTileValid(x, y, surfing, TRUE))
        {
            *outX = x;
            *outY = y;
            return TRUE;
        }
    }
    return FALSE;
}

static void GetViewBounds(s16 *left, s16 *right, s16 *top, s16 *bottom)
{
    // Match IsOutsideView / RemoveObjectEventIfOutsideView coordinate space.
    *left = gSaveBlock1Ptr->pos.x - 2;
    *right = gSaveBlock1Ptr->pos.x + 17;
    *top = gSaveBlock1Ptr->pos.y;
    *bottom = gSaveBlock1Ptr->pos.y + 16;
}

static bool8 ClassifyWildTile(s16 x, s16 y, bool8 *outWater)
{
    u8 behavior;

    *outWater = FALSE;
    if (TileOccupied(x, y))
        return FALSE;

    behavior = MapGridGetMetatileBehaviorAt(x, y);
    if (MetatileBehavior_IsLandWildEncounter(behavior))
    {
        if (MapGridGetCollisionAt(x, y))
            return FALSE;
        *outWater = FALSE;
        return TRUE;
    }
    if (MetatileBehavior_IsWaterWildEncounter(behavior)
     || MetatileBehavior_IsSurfableWaterOrUnderwater(behavior))
    {
        *outWater = TRUE;
        return TRUE;
    }
    return FALSE;
}

// Pick a random wild-capable tile currently inside the camera view (reservoir sample).
static bool8 PickVisibleWildTile(s16 *outX, s16 *outY, bool8 *outWater)
{
    s16 left, right, top, bottom;
    s16 x, y;
    u16 count = 0;
    bool8 water;
    bool8 found = FALSE;

    GetViewBounds(&left, &right, &top, &bottom);
    BuildViewOccupancy(left, top);

    for (y = top; y <= bottom; y++)
    {
        for (x = left; x <= right; x++)
        {
            if (!ClassifyWildTile(x, y, &water))
                continue;
            if (!IsOwWildTileValid(x, y, water, TRUE))
                continue;
            count++;
            // Reservoir: keep this tile with probability 1/count.
            if ((Random() % count) == 0)
            {
                *outX = x;
                *outY = y;
                *outWater = water;
                found = TRUE;
            }
        }
    }

    sOwWildOccupancyValid = FALSE;
    return found;
}

static bool8 MapAllowsWildSpawns(void)
{
    u16 headerId = GetCurrentMapWildMonHeaderId();
    enum TimeOfDay timeOfDay;

    if (headerId == HEADER_NONE)
        return FALSE;
    if (WildEncounterUsesZones())
        return TRUE;

    timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_LAND);
    if (GetWildMonHeaders()[headerId].encounterTypes[timeOfDay].landMonsInfo != NULL)
        return TRUE;
    timeOfDay = GetTimeOfDayForEncounters(headerId, WILD_AREA_WATER);
    if (GetWildMonHeaders()[headerId].encounterTypes[timeOfDay].waterMonsInfo != NULL)
        return TRUE;
    return FALSE;
}

static bool8 PlayerIsOnWildEncounterTile(bool8 *outSurfing)
{
    s16 x, y;
    u8 behavior;

    *outSurfing = FALSE;
    GetPlayerAbsCoords(&x, &y);
    behavior = MapGridGetMetatileBehaviorAt(x, y);

    if (MetatileBehavior_IsLandWildEncounter(behavior))
        return TRUE;
    if (MetatileBehavior_IsWaterWildEncounter(behavior)
     || (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING)
      && MetatileBehavior_IsBridgeOverWater(behavior)))
    {
        *outSurfing = TRUE;
        return TRUE;
    }
    return FALSE;
}

static bool8 TileCausesObjectReflection(s16 x, s16 y)
{
    // Same set the engine uses for water/ice reflections (pond/calm, puddle, sootopolis, ice, bridge).
    return MetatileBehavior_IsReflective(MapGridGetMetatileBehaviorAt(x, y));
}

static u8 OwWildSlotVisualCost(const struct OwWildSlot *s)
{
    if (s->state != OW_WILD_STATE_ACTIVE && s->state != OW_WILD_STATE_STARTING_BATTLE)
        return 0;
    return s->reflective ? 2 : 1;
}

static u8 CountActiveOwWildSlots(void)
{
    u8 i, n = 0;

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
    {
        if (sOwWildSlots[i].state == OW_WILD_STATE_ACTIVE
         || sOwWildSlots[i].state == OW_WILD_STATE_STARTING_BATTLE)
            n++;
    }
    return n;
}

// Reflective-water OW wilds count as 2 toward the 10-slot visual budget.
static u8 CountOwWildVisualWeight(void)
{
    u8 i, n = 0;

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
        n += OwWildSlotVisualCost(&sOwWildSlots[i]);
    return n;
}

static bool8 OwWildVisualBudgetAllows(u8 additionalCost)
{
    return (CountOwWildVisualWeight() + additionalCost) <= OW_WILD_MAX_SLOTS;
}

static u8 FindFreeOwWildSlot(void)
{
    u8 i;

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
    {
        if (sOwWildSlots[i].state == OW_WILD_STATE_NONE)
            return i;
    }
    return OW_WILD_SLOT_NONE;
}

static u8 OwWildLocalIdForSlot(u8 slot)
{
    return OBJ_EVENT_ID_OW_WILD_FIRST + slot;
}

static struct ObjectEvent *GetOwWildObject(u8 slot)
{
    u8 i;
    u8 localId;

    if (slot >= OW_WILD_MAX_SLOTS || sOwWildSlots[slot].state == OW_WILD_STATE_NONE)
        return NULL;

    localId = OwWildLocalIdForSlot(slot);
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active && gObjectEvents[i].localId == localId)
            return &gObjectEvents[i];
    }
    return NULL;
}

static bool8 IsOutsideView(s16 x, s16 y)
{
    s16 left = gSaveBlock1Ptr->pos.x - 2;
    s16 right = gSaveBlock1Ptr->pos.x + 17;
    s16 top = gSaveBlock1Ptr->pos.y;
    s16 bottom = gSaveBlock1Ptr->pos.y + 16;

    return (x < left || x > right || y < top || y > bottom);
}

static bool8 IsAdjacentToPlayer(s16 x, s16 y)
{
    s16 playerX, playerY;
    s16 dx, dy;

    GetPlayerAbsCoords(&playerX, &playerY);
    dx = x - playerX;
    dy = y - playerY;
    if (dx < 0)
        dx = -dx;
    if (dy < 0)
        dy = -dy;
    return (dx <= 1 && dy <= 1);
}

static u16 ManhattanFromPlayer(s16 x, s16 y)
{
    s16 playerX, playerY;
    s16 dx, dy;

    GetPlayerAbsCoords(&playerX, &playerY);
    dx = x - playerX;
    dy = y - playerY;
    if (dx < 0)
        dx = -dx;
    if (dy < 0)
        dy = -dy;
    return (u16)dx + (u16)dy;
}

static bool8 SpawnOwWildObjectAt(u8 slot, s16 x, s16 y, bool8 surfing, u8 movementType);

static void RemoveOwWildObject(u8 slot)
{
    struct ObjectEvent *objectEvent;

    if (slot >= OW_WILD_MAX_SLOTS)
        return;

    objectEvent = GetOwWildObject(slot);
    if (objectEvent != NULL)
        RemoveObjectEvent(objectEvent);
    sOwWildSlots[slot].objectId = 0;
}

static void ClearOwWildSlot(u8 slot)
{
    if (slot >= OW_WILD_MAX_SLOTS)
        return;

    RemoveOwWildObject(slot);
    memset(&sOwWildSlots[slot], 0, sizeof(sOwWildSlots[slot]));
    sOwWildSlots[slot].state = OW_WILD_STATE_NONE;
    if (sOwWildEngagedSlot == slot)
        sOwWildEngagedSlot = OW_WILD_SLOT_NONE;
    if (sOwWildQueuedSlot == slot)
        sOwWildQueuedSlot = OW_WILD_SLOT_NONE;
}

static void ResetIdleTimer(void)
{
    sOwIdlePhase = OW_IDLE_PHASE_ARMED;
    sOwIdleTimer = 0;
    sOwIdleSecondary = 0;
}

void OverworldWild_NotifyEncounterOccurred(void)
{
    ResetIdleTimer();
}

void OverworldWild_DiscardLoaded(void)
{
    u8 i;

    // Continue restores object events before field sprites exist. Clearing the
    // slot RAM is enough: inactive saved wilds are not spawned, and a leftover
    // slot must not respawn a wild whose Pokemon was never saved.
    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
    {
        memset(&sOwWildSlots[i], 0, sizeof(sOwWildSlots[i]));
        sOwWildSlots[i].state = OW_WILD_STATE_NONE;
    }

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (IsOwWildLocalId(gObjectEvents[i].localId))
            memset(&gObjectEvents[i], 0, sizeof(gObjectEvents[i]));
    }

    sOwWildPaused = FALSE;
    sOwWildEngagedSlot = OW_WILD_SLOT_NONE;
    sOwWildQueuedSlot = OW_WILD_SLOT_NONE;
    sOwWildPendingCry = SPECIES_NONE;
    sOwWildCryThisFrame = FALSE;
    memset(&sOwWildStaged, 0, sizeof(sOwWildStaged));
    sOwPopulateRemaining = 0;
    sOwPopulateTimer = 0;
    sOwMapTrackValid = FALSE;
    ResetIdleTimer();
}

bool8 OverworldWild_TryInteract(u8 objectEventId)
{
    u8 slot;
    u8 localId;

    if (objectEventId >= OBJECT_EVENTS_COUNT)
        return FALSE;

    localId = gObjectEvents[objectEventId].localId;
    if (!gObjectEvents[objectEventId].active || !IsOwWildLocalId(localId))
        return FALSE;

    slot = localId - OBJ_EVENT_ID_OW_WILD_FIRST;
    if (slot < OW_WILD_MAX_SLOTS && sOwWildSlots[slot].state == OW_WILD_STATE_ACTIVE)
        TryStartOwWildBattle(slot, OW_WILD_SLOT_NONE, OW_WILD_SLOT_NONE);

    // Handled either way. These local IDs have no map script, and looking one
    // up freezes the field.
    return TRUE;
}

void OverworldWild_Clear(void)
{
    u8 i;

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
        ClearOwWildSlot(i);

    // Sweep orphans: connection transitions can leave OW-wild localIds active
    // after slot state was already wiped, which shows up as negative sprites.
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active && IsOwWildLocalId(gObjectEvents[i].localId))
        {
            gObjectEvents[i].hasReflection = FALSE;
            DestroyObjectEventReflectionSprites(&gObjectEvents[i]);
            RemoveObjectEvent(&gObjectEvents[i]);
        }
    }

    // Belt-and-suspenders: kill any flipped reflection still tagged with an
    // OW-wild localId even if its object event slot was already reused/cleared.
    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
        DestroyReflectionSpritesForLocalId(OwWildLocalIdForSlot(i));

    sOwWildPaused = FALSE;
    sOwWildEngagedSlot = OW_WILD_SLOT_NONE;
    sOwWildQueuedSlot = OW_WILD_SLOT_NONE;
    sOwWildPendingCry = SPECIES_NONE;
    sOwWildCryThisFrame = FALSE;
    memset(&sOwWildStaged, 0, sizeof(sOwWildStaged));
    sOwPopulateRemaining = 0;
    sOwPopulateTimer = 0;
    // Force UpdateMapEnterPopulate to re-arm on the next map.
    sOwMapTrackValid = FALSE;
    ResetIdleTimer();
}

static void RememberOwWildCoords(u8 slot, s16 x, s16 y)
{
    sOwWildSlots[slot].x = x;
    sOwWildSlots[slot].y = y;
}

static void SyncOwWildCoordsFromObject(u8 slot, struct ObjectEvent *objectEvent)
{
    if (objectEvent == NULL)
        return;
    RememberOwWildCoords(slot, objectEvent->currentCoords.x, objectEvent->currentCoords.y);
    sOwWildSlots[slot].reflective = TileCausesObjectReflection(objectEvent->currentCoords.x, objectEvent->currentCoords.y);
}

void OverworldWild_OnMapConnection(void)
{
    u8 i;
    struct ObjectEvent *objectEvent;

    // Camera transitions remap coordinates after this call. Screen checks here
    // would use the new player position against the old wild coordinates.
    // Off-screen wilds are cleared on the next update, after that remap.
    ClearStagedOwWildSpawn();
    sOwWildOccupancyValid = FALSE;
    sOwMapTrackValid = FALSE;
    ResetIdleTimer();

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
    {
        if (sOwWildSlots[i].state == OW_WILD_STATE_NONE)
            continue;

        objectEvent = GetOwWildObject(i);
        if (objectEvent == NULL)
            continue;

        objectEvent->mapNum = gSaveBlock1Ptr->location.mapNum;
        objectEvent->mapGroup = gSaveBlock1Ptr->location.mapGroup;
        RememberOwWildCoords(i, objectEvent->currentCoords.x, objectEvent->currentCoords.y);
    }

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        u8 slot;

        if (!gObjectEvents[i].active || !IsOwWildLocalId(gObjectEvents[i].localId))
            continue;

        slot = gObjectEvents[i].localId - OBJ_EVENT_ID_OW_WILD_FIRST;
        if (slot < OW_WILD_MAX_SLOTS && sOwWildSlots[slot].state != OW_WILD_STATE_NONE)
            continue;

        gObjectEvents[i].hasReflection = FALSE;
        DestroyObjectEventReflectionSprites(&gObjectEvents[i]);
        RemoveObjectEvent(&gObjectEvents[i]);
    }
}

static bool8 TryRestoreOwWildObject(u8 slot)
{
    struct OwWildSlot *s;

    if (slot >= OW_WILD_MAX_SLOTS)
        return FALSE;
    s = &sOwWildSlots[slot];
    if (s->state != OW_WILD_STATE_ACTIVE)
        return FALSE;
    if (GetOwWildObject(slot) != NULL)
        return TRUE;
    if (!OwWildMonCanSpawn(&s->pending))
        return FALSE;
    if (IsOutsideView(s->x, s->y))
        return FALSE;
    if (sOwWildLoadedSpriteThisFrame)
        return TRUE;
    if (!SpawnOwWildObjectAt(slot, s->x, s->y, s->surfing, MOVEMENT_TYPE_FACE_DOWN))
        return FALSE;
    return TRUE;
}

void OverworldWild_OnReturnToField(void)
{
    u8 i;

    // Battle return rebuilds every field sprite. Respawning every remaining
    // wild in this one call is the hitch when those wilds reappear.
    // Drop slots that cannot come back, and let Update restore one per frame.
    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
    {
        if (sOwWildSlots[i].state != OW_WILD_STATE_ACTIVE)
            continue;
        if (GetOwWildObject(i) != NULL)
            continue;
        if (!OwWildMonCanSpawn(&sOwWildSlots[i].pending)
         || IsOutsideView(sOwWildSlots[i].x, sOwWildSlots[i].y))
            ClearOwWildSlot(i);
    }

    if (sOwWildQueuedSlot < OW_WILD_MAX_SLOTS
     && sOwWildSlots[sOwWildQueuedSlot].state == OW_WILD_STATE_ACTIVE)
    {
        u8 slot = sOwWildQueuedSlot;
        struct OwWildSlot *s = &sOwWildSlots[slot];

        sOwWildQueuedSlot = OW_WILD_SLOT_NONE;
        s->state = OW_WILD_STATE_STARTING_BATTLE;
        sOwWildEngagedSlot = slot;
        gParties[B_TRAINER_1][0] = s->pending;
        if (s->surfing)
            gIsSurfingEncounter = TRUE;
        s->wanderTimer = 0;
        sOwWildPaused = TRUE;
        BattleSetup_StartWildBattle();
        return;
    }

    // A battle pauses wilds even when it clears the last slot. Leaving that
    // pause set blocks both the idle timer and grass-step spawns.
    sOwWildPaused = FALSE;
}

static bool8 BirchRescueBlocksOwWild(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_ROUTE101)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_ROUTE101)
        && !FlagGet(FLAG_RESCUED_BIRCH);
}

// - OOOO - Overworld Wild option
bool8 OverworldWild_IsEnabled(void)
{
    if (BirchRescueBlocksOwWild())
        return FALSE;
    return gSaveBlock2Ptr->overworldWild == OPTIONS_OW_WILD_ON;
}

bool8 OverworldWild_IsActive(void)
{
    return CountActiveOwWildSlots() != 0;
}

bool8 OverworldWild_IsFull(void)
{
    // Full when no room for even a non-reflective (cost 1) spawn.
    return CountOwWildVisualWeight() >= OW_WILD_MAX_SLOTS
        || CountActiveOwWildSlots() >= OW_WILD_MAX_SLOTS;
}

static u8 OwWildSpritesNeededForTile(s16 x, s16 y)
{
    // Main OW sprite + optional reflection + typical shadow.
    return TileCausesObjectReflection(x, y) ? 3 : 2;
}

static u8 OwWildPalsNeededForTile(s16 x, s16 y)
{
    // Species palette (+ filtered reflection palette on calm/pond water).
    return TileCausesObjectReflection(x, y) ? 2 : 1;
}

static bool8 OwWildSpritePoolAllows(u8 spritesNeeded)
{
    return CountFreeSprites() >= (u32)(spritesNeeded + OW_WILD_SPRITE_RESERVE);
}

static bool8 OwWildPalettePoolAllows(u8 palsNeeded)
{
    return CountFreeSpritePalettes() >= (u32)(palsNeeded + (OW_WILD_MIN_FREE_PALS - 1));
}

bool8 OverworldWild_CanSpawnNow(void)
{
    if (!OverworldWild_IsEnabled())
        return FALSE;
    if (OverworldWild_IsFull())
        return FALSE;
    if (CountActiveObjectEvents() >= OW_WILD_OBJECT_SOFT_CAP)
        return FALSE;
    // Worst-case reflective spawn (main + reflection + shadow) + reserve.
    if (!OwWildSpritePoolAllows(3))
        return FALSE;
    if (CountFreeSpriteTiles() < OW_WILD_MIN_FREE_TILES)
        return FALSE;
    // Worst-case: species pal + reflection tint pal, keep a spare free.
    if (!OwWildPalettePoolAllows(2))
        return FALSE;
    return TRUE;
}

bool8 OverworldWild_EvictFurthestFromPlayer(void)
{
    u8 i;
    u8 best = OW_WILD_SLOT_NONE;
    u16 bestDist = 0;

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
    {
        u16 dist;

        if (sOwWildSlots[i].state != OW_WILD_STATE_ACTIVE)
            continue;

        dist = ManhattanFromPlayer(sOwWildSlots[i].x, sOwWildSlots[i].y);
        if (best == OW_WILD_SLOT_NONE || dist > bestDist)
        {
            best = i;
            bestDist = dist;
        }
    }

    if (best == OW_WILD_SLOT_NONE)
        return FALSE;

    ClearOwWildSlot(best);
    return TRUE;
}

static void ClearStagedOwWildSpawn(void)
{
    memset(&sOwWildStaged, 0, sizeof(sOwWildStaged));
}

void OverworldWild_Pause(void)
{
    sOwWildPaused = TRUE;
    // A staged spawn must not appear once a battle or script has taken the field.
    ClearStagedOwWildSpawn();
}

void OverworldWild_Unpause(void)
{
    sOwWildPaused = FALSE;
}

void OverworldWild_OnBattleBegin(void)
{
    u8 i;

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
    {
        if (sOwWildSlots[i].state == OW_WILD_STATE_STARTING_BATTLE)
            ClearOwWildSlot(i);
    }
    sOwWildEngagedSlot = OW_WILD_SLOT_NONE;
}

static u8 MovementTypeFacingPlayer(u8 playerDir)
{
    switch (playerDir)
    {
    case DIR_NORTH: return MOVEMENT_TYPE_FACE_DOWN;
    case DIR_SOUTH: return MOVEMENT_TYPE_FACE_UP;
    case DIR_WEST:  return MOVEMENT_TYPE_FACE_RIGHT;
    case DIR_EAST:  return MOVEMENT_TYPE_FACE_LEFT;
    default:        return MOVEMENT_TYPE_FACE_DOWN;
    }
}

static bool8 IsRevealTileOk(s16 x, s16 y, bool8 onWater)
{
    u8 behavior;

    if (TileOccupied(x, y))
        return FALSE;

    behavior = MapGridGetMetatileBehaviorAt(x, y);
    if (onWater)
    {
        return MetatileBehavior_IsSurfableWaterOrUnderwater(behavior)
            || MetatileBehavior_IsWaterWildEncounter(behavior);
    }

    if (MapGridGetCollisionAt(x, y))
        return FALSE;
    return TRUE;
}

static bool8 SpawnOwWildObjectAt(u8 slot, s16 x, s16 y, bool8 surfing, u8 movementType)
{
    u16 graphicsId;
    u8 objectId;
    struct ObjectEventTemplate template;
    struct OwWildSlot *s = &sOwWildSlots[slot];
    bool8 shinyWanted = IsMonShiny(&s->pending);

    if (!OwWildHasGraphics(&s->pending, FALSE))
        return FALSE;

    if (shinyWanted && OwWildHasGraphics(&s->pending, TRUE))
        graphicsId = GetOwWildGraphicsId(&s->pending, TRUE);
    else
        graphicsId = GetOwWildGraphicsId(&s->pending, FALSE);

    template.localId = OwWildLocalIdForSlot(slot);
    template.graphicsId = graphicsId;
    template.kind = OBJ_KIND_NORMAL;
    template.x = x - MAP_OFFSET;
    template.y = y - MAP_OFFSET;
    template.elevation = gObjectEvents[gPlayerAvatar.objectEventId].currentElevation;
    template.movementType = movementType;
    template.movementRangeX = 0;
    template.movementRangeY = 0;
    template.trainerType = TRAINER_TYPE_NONE;
    template.trainerRange_berryTreeId = 0;
    template.flagId = 0;

    objectId = SpawnSpecialObjectEvent(&template);
    if (objectId >= OBJECT_EVENTS_COUNT)
        return FALSE;

    sOwWildLoadedSpriteThisFrame = TRUE;
    s->objectId = objectId;
    s->surfing = surfing;
    s->reflective = TileCausesObjectReflection(x, y);
    RememberOwWildCoords(slot, x, y);
    return TRUE;
}

static void PlayOwWildSpawnCry(struct Pokemon *mon)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);

    // Cry setup hitches if it shares the spawn frame with the sprite load.
    if (species != SPECIES_NONE)
        sOwWildPendingCry = species;
}

// Returns TRUE when the cry actually started. The caller then keeps this
// frame free of wild sprite loads so the cry setup is not stacked on one.
static bool8 PlayPendingOwWildCry(void)
{
    if (sOwWildPendingCry == SPECIES_NONE || sOwWildPaused)
        return FALSE;
    if (sOwWildLoadedSpriteThisFrame)
        return FALSE;

    PlayCry_Normal(sOwWildPendingCry, 0);
    sOwWildPendingCry = SPECIES_NONE;
    return TRUE;
}

static bool8 StageOwWildSpawnAt(s16 x, s16 y, bool8 surfing, bool8 playCry, u8 source)
{
    if (sOwWildStaged.ready)
        return FALSE;
    if (!OwWildMonCanSpawn(&gParties[B_TRAINER_1][0]))
        return FALSE;

    sOwWildStaged.ready = TRUE;
    sOwWildStaged.createdThisFrame = TRUE;
    sOwWildStaged.surfing = surfing;
    sOwWildStaged.playCry = playCry;
    sOwWildStaged.source = source;
    sOwWildStaged.x = x;
    sOwWildStaged.y = y;
    sOwWildStaged.mon = gParties[B_TRAINER_1][0];
    return TRUE;
}

// partnerSlot / queuedSlot use OW_WILD_SLOT_NONE when unused.
static bool8 TryStartOwWildBattle(u8 slot, u8 partnerSlot, u8 queuedSlot)
{
    struct OwWildSlot *s;
    struct OwWildSlot *otherSlot;
    u8 other;

    if (slot >= OW_WILD_MAX_SLOTS)
        return FALSE;
    for (other = 0; other < OW_WILD_MAX_SLOTS; other++)
    {
        if (sOwWildSlots[other].state == OW_WILD_STATE_STARTING_BATTLE)
            return FALSE;
    }
    s = &sOwWildSlots[slot];
    if (s->state != OW_WILD_STATE_ACTIVE)
        return FALSE;

    s->wanderTimer = 0;
    sOwWildPaused = TRUE;
    s->state = OW_WILD_STATE_STARTING_BATTLE;
    sOwWildEngagedSlot = slot;
    if (s->surfing)
        gIsSurfingEncounter = TRUE;

    sOwWildQueuedSlot = queuedSlot;

    if (partnerSlot < OW_WILD_MAX_SLOTS
     && sOwWildSlots[partnerSlot].state == OW_WILD_STATE_ACTIVE)
    {
        otherSlot = &sOwWildSlots[partnerSlot];
        otherSlot->state = OW_WILD_STATE_STARTING_BATTLE;
        otherSlot->wanderTimer = 0;
        ZeroEnemyPartyMons();
        gParties[B_TRAINER_1][0] = s->pending;
        gParties[B_TRAINER_1][1] = otherSlot->pending;
        BattleSetup_StartDoubleWildBattle();
        return TRUE;
    }

    gParties[B_TRAINER_1][0] = s->pending;
    BattleSetup_StartWildBattle();
    return TRUE;
}

static bool8 TrySpawnPendingAt(s16 x, s16 y, bool8 surfing, bool8 playCry)
{
    u8 slot;
    u8 cost = TileCausesObjectReflection(x, y) ? 2 : 1;
    u8 spritesNeeded = OwWildSpritesNeededForTile(x, y);
    u8 palsNeeded = OwWildPalsNeededForTile(x, y);
    struct ObjectEvent *objectEvent;
    struct Sprite *sprite;

    if (!OverworldWild_IsEnabled())
        return FALSE;
    if (sOwWildLoadedSpriteThisFrame)
        return FALSE;
    if (gPaletteFade.active)
        return FALSE;
    if (CountActiveObjectEvents() >= OW_WILD_OBJECT_SOFT_CAP)
        return FALSE;
    if (CountFreeSpriteTiles() < OW_WILD_MIN_FREE_TILES)
        return FALSE;
    // Reflective calm/pond water draws a second sprite; budget it as 2 wild slots.
    if (!OwWildVisualBudgetAllows(cost))
        return FALSE;
    // Hard gate: keep enough free sprite slots so CreateSpriteAtEnd cannot assert.
    if (!OwWildSpritePoolAllows(spritesNeeded))
        return FALSE;
    if (!OwWildPalettePoolAllows(palsNeeded))
        return FALSE;

    slot = FindFreeOwWildSlot();
    if (slot == OW_WILD_SLOT_NONE)
        return FALSE;

    sOwWildSlots[slot].pending = gParties[B_TRAINER_1][0];
    if (!OwWildMonCanSpawn(&sOwWildSlots[slot].pending))
    {
        ClearOwWildSlot(slot);
        return FALSE;
    }

    if (!IsOwWildTileValid(x, y, surfing, TRUE)
     || !SpawnOwWildObjectAt(slot, x, y, surfing, MOVEMENT_TYPE_FACE_DOWN))
    {
        ClearOwWildSlot(slot);
        return FALSE;
    }

    // Reject spawns that ended up without a real loaded palette (black/ghost look).
    if (sOwWildSlots[slot].objectId >= OBJECT_EVENTS_COUNT)
    {
        ClearOwWildSlot(slot);
        return FALSE;
    }
    objectEvent = &gObjectEvents[sOwWildSlots[slot].objectId];
    sprite = &gSprites[objectEvent->spriteId];
    if (!objectEvent->active || !sprite->inUse
     || GetSpritePaletteTagByPaletteNum(sprite->oam.paletteNum) == TAG_NONE)
    {
        ClearOwWildSlot(slot);
        return FALSE;
    }

    sOwWildSlots[slot].wanderTimer = OW_WILD_SPAWN_DELAY;
    sOwWildSlots[slot].state = OW_WILD_STATE_ACTIVE;
    sOwWildPaused = FALSE;
    if (playCry)
        PlayOwWildSpawnCry(&sOwWildSlots[slot].pending);
    OverworldWild_NotifyEncounterOccurred();
    return TRUE;
}

bool8 OverworldWild_TrySpawnFromPending(bool8 surfing)
{
    s16 x, y;

    if (sOwWildStaged.ready)
        return FALSE;
    if (!PickSpawnTile(&x, &y, surfing))
        return FALSE;
    // Sprite creation waits until the next frame so tile pick and mon
    // generation are not stacked on the frame the wild appears.
    return StageOwWildSpawnAt(x, y, surfing, TRUE, OW_WILD_STAGE_STEP);
}

static bool8 TrySpawnPendingOnVisibleWildTile(u8 source)
{
    s16 x, y;
    bool8 water;
    bool8 surfing;

    if (sOwWildStaged.ready)
        return FALSE;
    if (!PickVisibleWildTile(&x, &y, &water))
        return FALSE;
    if (!TryPrepareOwWildEncounterArea(water, &surfing))
        return FALSE;
    return StageOwWildSpawnAt(x, y, surfing, TRUE, source);
}

static void FinishStagedOwWildSpawn(bool8 spawned)
{
    u8 source = sOwWildStaged.source;

    ClearStagedOwWildSpawn();

    if (source == OW_WILD_STAGE_POPULATE && sOwPopulateRemaining > 0)
    {
        sOwPopulateRemaining--;
        if (sOwPopulateRemaining > 0)
            sOwPopulateTimer = OW_WILD_POPULATE_INTERVAL;
    }
    else if (source == OW_WILD_STAGE_IDLE && !spawned)
    {
        ResetIdleTimer();
    }
}

static void CommitStagedOwWildSpawn(void)
{
    bool8 spawned;

    if (!sOwWildStaged.ready || sOwWildStaged.createdThisFrame)
        return;
    if (sOwWildPaused)
    {
        ClearStagedOwWildSpawn();
        return;
    }
    if (sOwWildCryThisFrame || sOwWildLoadedSpriteThisFrame || gPaletteFade.active)
        return;
    if (ArePlayerFieldControlsLocked())
        return;

    gParties[B_TRAINER_1][0] = sOwWildStaged.mon;
    spawned = TrySpawnPendingAt(sOwWildStaged.x, sOwWildStaged.y, sOwWildStaged.surfing, sOwWildStaged.playCry);
    FinishStagedOwWildSpawn(spawned);
}

bool8 OverworldWild_TryRevealInFront(bool8 onWater)
{
    s16 playerX, playerY, x, y;
    u8 dir;
    u8 slot;

    if (!OverworldWild_IsEnabled())
        return FALSE;

    OverworldWild_Clear();

    slot = 0;
    sOwWildSlots[slot].pending = gParties[B_TRAINER_1][0];
    if (!OwWildMonCanSpawn(&sOwWildSlots[slot].pending))
        return FALSE;

    dir = GetPlayerFacingDirection();
    GetPlayerAbsCoords(&playerX, &playerY);
    x = playerX + gDirectionToVectors[dir].x;
    y = playerY + gDirectionToVectors[dir].y;

    if (!IsRevealTileOk(x, y, onWater)
     || !SpawnOwWildObjectAt(slot, x, y, onWater, MovementTypeFacingPlayer(dir)))
    {
        ClearOwWildSlot(slot);
        return FALSE;
    }

    sOwWildSlots[slot].wanderTimer = 0;
    sOwWildPaused = TRUE;
    sOwWildSlots[slot].state = OW_WILD_STATE_ACTIVE;
    PlayOwWildSpawnCry(&sOwWildSlots[slot].pending);
    OverworldWild_NotifyEncounterOccurred();
    return TRUE;
}

bool8 OverworldWild_StartRevealedBattle(void)
{
    u8 i;

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
    {
        if (sOwWildSlots[i].state == OW_WILD_STATE_ACTIVE)
            return TryStartOwWildBattle(i, OW_WILD_SLOT_NONE, OW_WILD_SLOT_NONE);
    }
    return FALSE;
}

static u8 RollWanderDelay(void)
{
    u16 roll = Random() % 1024;

    if (roll < 256)
        return 16;
    if (roll < 512)
        return 32;
    if (roll < 768)
        return 64;
    return 96;
}

static u16 RollIdleSecondaryDelay(void)
{
    u16 roll = Random() % 1024;

    if (roll < 256)
        return 20;
    if (roll < 512)
        return 40;
    if (roll < 768)
        return 80;
    return 120;
}

static bool8 TryWanderOneStep(u8 slot, struct ObjectEvent *objectEvent)
{
    u8 dirs[4] = { DIR_SOUTH, DIR_NORTH, DIR_WEST, DIR_EAST };
    u8 i;
    u8 start = Random() % 4;
    u8 oldCost = OwWildSlotVisualCost(&sOwWildSlots[slot]);

    for (i = 0; i < 4; i++)
    {
        u8 dir = dirs[(start + i) % 4];
        s16 x = objectEvent->currentCoords.x + gDirectionToVectors[dir].x;
        s16 y = objectEvent->currentCoords.y + gDirectionToVectors[dir].y;
        u8 action;
        u8 newCost;

        if (!IsOwWildTileValid(x, y, sOwWildSlots[slot].surfing, FALSE))
            continue;

        // Don't walk onto calm/reflective water if that would blow the visual budget.
        newCost = TileCausesObjectReflection(x, y) ? 2 : 1;
        if (CountOwWildVisualWeight() - oldCost + newCost > OW_WILD_MAX_SLOTS)
            continue;

        switch (dir)
        {
        default:
        case DIR_SOUTH: action = MOVEMENT_ACTION_WALK_NORMAL_DOWN; break;
        case DIR_NORTH: action = MOVEMENT_ACTION_WALK_NORMAL_UP; break;
        case DIR_WEST:  action = MOVEMENT_ACTION_WALK_NORMAL_LEFT; break;
        case DIR_EAST:  action = MOVEMENT_ACTION_WALK_NORMAL_RIGHT; break;
        }

        if (!ObjectEventSetHeldMovement(objectEvent, action))
            return TRUE;
    }
    return FALSE;
}

static bool8 StartBattleFromAdjacentList(u8 *adjacent, u8 adjCount)
{
    u8 partner = OW_WILD_SLOT_NONE;
    u8 queued = OW_WILD_SLOT_NONE;

    if (adjCount == 0)
        return FALSE;
    if (adjCount >= 2)
        partner = adjacent[1];
    if (adjCount >= 3)
        queued = adjacent[2];
    return TryStartOwWildBattle(adjacent[0], partner, queued);
}

bool8 OverworldWild_OnPlayerStep(void)
{
    u8 i;
    u8 adjacent[OW_WILD_MAX_SLOTS];
    u8 adjCount = 0;

    sOwWildLoadedSpriteThisFrame = FALSE;

    if (BirchRescueBlocksOwWild())
    {
        OverworldWild_Clear();
        return FALSE;
    }

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
    {
        struct ObjectEvent *objectEvent;

        if (sOwWildSlots[i].state != OW_WILD_STATE_ACTIVE)
            continue;

        objectEvent = GetOwWildObject(i);
        if (objectEvent == NULL)
        {
            if (!TryRestoreOwWildObject(i))
                ClearOwWildSlot(i);
            continue;
        }

        SyncOwWildCoordsFromObject(i, objectEvent);

        if (IsOutsideView(objectEvent->currentCoords.x, objectEvent->currentCoords.y))
        {
            ClearOwWildSlot(i);
            continue;
        }

        if (IsAdjacentToPlayer(objectEvent->currentCoords.x, objectEvent->currentCoords.y))
            adjacent[adjCount++] = i;
    }

    return StartBattleFromAdjacentList(adjacent, adjCount);
}

static void UpdateOwWildSlot(u8 slot)
{
    struct OwWildSlot *s = &sOwWildSlots[slot];
    struct ObjectEvent *objectEvent;

    if (s->state != OW_WILD_STATE_ACTIVE)
        return;

    objectEvent = GetOwWildObject(slot);
    if (objectEvent == NULL)
    {
        if (sOwWildPaused)
            return;
        if (sOwWildCryThisFrame || sOwWildRestoreBudget == 0 || sOwWildLoadedSpriteThisFrame)
            return;
        sOwWildRestoreBudget--;
        if (!TryRestoreOwWildObject(slot))
            ClearOwWildSlot(slot);
        return;
    }

    SyncOwWildCoordsFromObject(slot, objectEvent);

    if (IsOutsideView(objectEvent->currentCoords.x, objectEvent->currentCoords.y))
    {
        ClearOwWildSlot(slot);
        return;
    }

    ObjectEventClearHeldMovementIfFinished(objectEvent);

    if (IsAdjacentToPlayer(objectEvent->currentCoords.x, objectEvent->currentCoords.y))
    {
        u8 adjacent[OW_WILD_MAX_SLOTS];
        u8 adjCount = 0;
        u8 i;

        for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
        {
            struct ObjectEvent *other = GetOwWildObject(i);

            if (sOwWildSlots[i].state != OW_WILD_STATE_ACTIVE)
                continue;
            if (other != NULL)
                SyncOwWildCoordsFromObject(i, other);
            if (IsAdjacentToPlayer(sOwWildSlots[i].x, sOwWildSlots[i].y))
                adjacent[adjCount++] = i;
        }
        StartBattleFromAdjacentList(adjacent, adjCount);
        return;
    }

    if (ArePlayerFieldControlsLocked() || sOwWildPaused)
        return;

    if (s->wanderTimer > 0)
    {
        s->wanderTimer--;
        return;
    }

    if (ObjectEventIsMovementOverridden(objectEvent))
        return;

    TryWanderOneStep(slot, objectEvent);
    SyncOwWildCoordsFromObject(slot, objectEvent);
    s->wanderTimer = RollWanderDelay();

    if (IsAdjacentToPlayer(objectEvent->currentCoords.x, objectEvent->currentCoords.y))
        TryStartOwWildBattle(slot, OW_WILD_SLOT_NONE, OW_WILD_SLOT_NONE);
}

static void UpdateMapEnterPopulate(void)
{
    u8 group = gSaveBlock1Ptr->location.mapGroup;
    u8 num = gSaveBlock1Ptr->location.mapNum;

    if (sOwMapTrackValid
     && group == sOwTrackedMapGroup
     && num == sOwTrackedMapNum)
        return;

    sOwTrackedMapGroup = group;
    sOwTrackedMapNum = num;
    sOwMapTrackValid = TRUE;

    if (OverworldWild_IsEnabled() && MapAllowsWildSpawns())
    {
        sOwPopulateRemaining = OW_WILD_POPULATE_COUNT;
        sOwPopulateTimer = OW_WILD_POPULATE_START_DELAY;
    }
    else
    {
        sOwPopulateRemaining = 0;
        sOwPopulateTimer = 0;
    }
}

static void UpdatePopulateSpawns(void)
{
    if (sOwPopulateRemaining == 0)
        return;
    if (sOwWildStaged.ready || sOwWildCryThisFrame || sOwWildLoadedSpriteThisFrame)
        return;

    if (!OverworldWild_IsEnabled()
     || ArePlayerFieldControlsLocked()
     || sOwWildPaused
     || !MapAllowsWildSpawns())
    {
        sOwPopulateRemaining = 0;
        sOwPopulateTimer = 0;
        return;
    }

    // Wait out map-enter fades so NPC/palette load can finish first.
    if (gPaletteFade.active)
        return;

    if (sOwPopulateTimer > 0)
    {
        sOwPopulateTimer--;
        return;
    }

    // Attempt one populate spawn.
    if (!OverworldWild_CanSpawnNow())
    {
        // Soft-retry next interval without consuming the burst count.
        sOwPopulateTimer = OW_WILD_POPULATE_INTERVAL;
        return;
    }

    if (!TrySpawnPendingOnVisibleWildTile(OW_WILD_STAGE_POPULATE))
    {
        // Transient spawn miss (tile/gen/VRAM): soft-retry once per remaining
        // burst slot rather than wiping the whole populate on first failure.
        sOwPopulateRemaining--;
        if (sOwPopulateRemaining > 0)
            sOwPopulateTimer = OW_WILD_POPULATE_INTERVAL;
        return;
    }

    // Sprite load happens next frame. The burst count waits for that commit.
}

static void UpdateIdleSpawnTimer(void)
{
    bool8 surfing;
    bool8 onWildTile;

    if (sOwWildStaged.ready || sOwWildCryThisFrame || sOwWildLoadedSpriteThisFrame)
        return;

    if (!OverworldWild_IsEnabled()
     || ArePlayerFieldControlsLocked()
     || sOwWildPaused
     || !MapAllowsWildSpawns())
    {
        ResetIdleTimer();
        return;
    }

    // Populate burst owns the spawn cadence while active.
    if (sOwPopulateRemaining > 0)
        return;

    if (sOwIdlePhase == OW_IDLE_PHASE_ARMED)
    {
        if (sOwIdleTimer < OW_WILD_IDLE_ARMED)
        {
            sOwIdleTimer++;
            return;
        }
        sOwIdleSecondary = RollIdleSecondaryDelay();
        sOwIdleTimer = 0;
        sOwIdlePhase = OW_IDLE_PHASE_SECONDARY;
        return;
    }

    // SECONDARY
    if (sOwIdleTimer < sOwIdleSecondary)
    {
        sOwIdleTimer++;
        return;
    }

    if (!OverworldWild_CanSpawnNow())
    {
        sOwIdleSecondary = RollIdleSecondaryDelay();
        sOwIdleTimer = 0;
        return;
    }

    onWildTile = PlayerIsOnWildEncounterTile(&surfing);
    if (onWildTile)
    {
        if (TryPrepareIdleOwWildEncounter(&surfing))
        {
            s16 x, y;

            if (PickSpawnTile(&x, &y, surfing)
             && StageOwWildSpawnAt(x, y, surfing, TRUE, OW_WILD_STAGE_IDLE))
                return;
        }
        ResetIdleTimer();
        return;
    }

    // Off wild tile but on a wild-capable map: spawn onto a visible wild tile.
    if (TrySpawnPendingOnVisibleWildTile(OW_WILD_STAGE_IDLE))
        return;

    // No visible wild tiles (or generate failed): skip this fire, reset idle.
    ResetIdleTimer();
}

void OverworldWild_Update(void)
{
    u8 i;

    if (BirchRescueBlocksOwWild())
    {
        if (CountActiveOwWildSlots() != 0)
            OverworldWild_Clear();
        ClearStagedOwWildSpawn();
        sOwWildLoadedSpriteThisFrame = FALSE;
        return;
    }

    UpdateMapEnterPopulate();

    // Play the previous spawn's cry before any new wild sprite load. A restore
    // during the player step already claimed this frame, so the cry waits.
    sOwWildCryThisFrame = PlayPendingOwWildCry();

    sOwWildRestoreBudget = 1;
    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
        UpdateOwWildSlot(i);

    CommitStagedOwWildSpawn();
    UpdatePopulateSpawns();
    UpdateIdleSpawnTimer();
    sOwWildStaged.createdThisFrame = FALSE;
    sOwWildLoadedSpriteThisFrame = FALSE;
    sOwWildCryThisFrame = FALSE;
}
