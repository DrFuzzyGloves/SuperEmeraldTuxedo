#include "global.h"
#include "reset_system.h"
#include "new_game.h"
#include "pokemon_storage_system.h"
#include "event_data.h"
#include "item.h"
#include "money.h"
#include "player_pc.h"
#include "constants/items.h"
#include "boss_roster.h"

//================================================================//
// - RRRR - R.E.S.E.T.
//================================================================//
// - RRRR7 - Reset archive layout
#define RESET_ARCHIVE_MAGIC 0x52534554u // 'RSET'
#define RESET_ARCHIVE_VERSION 2
#define RESET_ARCHIVE_VERSION_LEGACY 1

struct ResetArchive
{
    u32 magic;
    u32 money;
    u16 registeredItem;
    u8 pending;
    u8 version;
    struct ItemSlot bagItems[SE_BAG_ITEMS_COUNT];
    struct ItemSlot keyItems[SE_BAG_KEYITEMS_COUNT];
    struct ItemSlot pokeBalls[BAG_POKEBALLS_COUNT];
    struct ItemSlot tmhms[SE_BAG_TMHM_COUNT];
    struct ItemSlot berries[BAG_BERRIES_COUNT];
    struct ItemSlot pcItems[PC_ITEMS_COUNT];
};

// Version 1 stored the old 30/30/64 pockets. A pending archive from that build
// still has to come back, so the restore path reads this layout when version is 1.
struct ResetArchiveLegacy
{
    u32 magic;
    u32 money;
    u16 registeredItem;
    u8 pending;
    u8 version;
    struct ItemSlot bagItems[BAG_ITEMS_COUNT];
    struct ItemSlot keyItems[BAG_KEYITEMS_COUNT];
    struct ItemSlot pokeBalls[BAG_POKEBALLS_COUNT];
    struct ItemSlot tmhms[BAG_TMHM_COUNT];
    struct ItemSlot berries[BAG_BERRIES_COUNT];
    struct ItemSlot pcItems[PC_ITEMS_COUNT];
};

STATIC_ASSERT(sizeof(struct ResetArchive) <= sizeof(struct BoxPokemon) * IN_BOX_COUNT, ResetArchiveFitsInHiddenBox);

// - RRRR8 - Difficulty snapshot
struct ResetDifficultySnapshot
{
    u8 shop;
    u8 ai;
    u8 level;
    u8 rosters;
    u8 enemyRosters; // - VVVV -
    u8 locked;
    bool8 flag;
    bool8 active;
};

static EWRAM_DATA struct ResetDifficultySnapshot sDifficultySnapshot = {0};
static EWRAM_DATA bool8 sReleasingArchive = FALSE;

// - RRRR7 - Archive lives in hidden Box 14
static struct ResetArchive *GetResetArchive(void)
{
    return (struct ResetArchive *)gPokemonStoragePtr->boxes[RESET_ARCHIVE_BOX_ID];
}

bool8 IsResetArchiveBoxMon(const struct BoxPokemon *mon)
{
    const struct BoxPokemon *start;

    if (mon == NULL || gPokemonStoragePtr == NULL)
        return FALSE;

    start = &gPokemonStoragePtr->boxes[RESET_ARCHIVE_BOX_ID][0];
    return mon >= start && mon < (start + IN_BOX_COUNT);
}

void ResetArchive_Init(void)
{
    struct ResetArchive *archive = GetResetArchive();

    memset(gPokemonStoragePtr->boxes[RESET_ARCHIVE_BOX_ID], 0, sizeof(gPokemonStoragePtr->boxes[RESET_ARCHIVE_BOX_ID]));
    archive->magic = RESET_ARCHIVE_MAGIC;
    archive->version = RESET_ARCHIVE_VERSION;
    archive->pending = FALSE;
    archive->registeredItem = ITEM_NONE;
}

static struct BoxPokemon *FindFreePlayerBoxSlot(void)
{
    u32 box, slot;

    for (box = 0; box < PLAYER_BOXES_COUNT; box++)
    {
        for (slot = 0; slot < IN_BOX_COUNT; slot++)
        {
            struct BoxPokemon *mon = &gPokemonStoragePtr->boxes[box][slot];

            if (!GetBoxMonData(mon, MON_DATA_SANITY_HAS_SPECIES)
             && !GetBoxMonData(mon, MON_DATA_SANITY_IS_EGG))
                return mon;
        }
    }

    return NULL;
}

// Moves real Pokémon out of the hidden box. Item-archive data is left alone.
void ResetArchive_Settle(void)
{
    struct ResetArchive *archive;
    u32 i;

    if (gPokemonStoragePtr == NULL)
        return;

    archive = GetResetArchive();
    if (archive->magic == RESET_ARCHIVE_MAGIC)
        return;

    for (i = 0; i < IN_BOX_COUNT; i++)
    {
        struct BoxPokemon *src = &gPokemonStoragePtr->boxes[RESET_ARCHIVE_BOX_ID][i];
        struct BoxPokemon *dst;

        if (!src->hasSpecies)
            continue;

        dst = FindFreePlayerBoxSlot();
        if (dst == NULL)
            return;

        CopyMon(dst, src, sizeof(*src));
        ZeroBoxMonData(src);
    }

    ResetArchive_Init();
}

static u16 CountFreePlayerBoxSlots(void)
{
    u32 box, slot;
    u16 count = 0;

    for (box = 0; box < PLAYER_BOXES_COUNT; box++)
    {
        for (slot = 0; slot < IN_BOX_COUNT; slot++)
        {
            struct BoxPokemon *mon = &gPokemonStoragePtr->boxes[box][slot];

            if (!GetBoxMonData(mon, MON_DATA_SANITY_HAS_SPECIES)
             && !GetBoxMonData(mon, MON_DATA_SANITY_IS_EGG))
                count++;
        }
    }

    return count;
}

static u8 CountPartyMonsForReset(void)
{
    u8 i, count = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) != SPECIES_NONE
         || GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG))
            count++;
    }

    return count;
}

// - RRRR6 - R.E.S.E.T. Systems - Room check before a reset
void Special_ResetPlusHasRoom(void)
{
    struct ResetArchive *archive;

    ResetArchive_Settle();
    archive = GetResetArchive();

    // 0: not enough visible PC space. 2: a previous RESET+ is still stored.
    if (archive->magic != RESET_ARCHIVE_MAGIC)
        gSpecialVar_Result = 0;
    else if (archive->pending)
        gSpecialVar_Result = 2;
    else
        gSpecialVar_Result = CountFreePlayerBoxSlots() >= CountPartyMonsForReset();
}

static void CopyItemList(struct ItemSlot *dst, const struct ItemSlot *src, u32 count)
{
    memcpy(dst, src, sizeof(*dst) * count);
}

// - RRRR7 - R.E.S.E.T. Systems - Bag and PC item archive
void Special_ArchiveResetPlusInventory(void)
{
    struct ResetArchive *archive;

    ResetArchive_Settle();
    archive = GetResetArchive();
    if (archive->magic != RESET_ARCHIVE_MAGIC || archive->pending)
        return;

    memset(gPokemonStoragePtr->boxes[RESET_ARCHIVE_BOX_ID], 0, sizeof(gPokemonStoragePtr->boxes[RESET_ARCHIVE_BOX_ID]));
    archive->magic = RESET_ARCHIVE_MAGIC;
    archive->version = RESET_ARCHIVE_VERSION;
    archive->pending = TRUE;
    archive->money = GetMoney(&gSaveBlock1Ptr->money);
    archive->registeredItem = gSaveBlock1Ptr->registeredItem;
    CopyItemList(archive->bagItems, gSaveBlock1Ptr->seItems, SE_BAG_ITEMS_COUNT);
    CopyItemList(archive->keyItems, gSaveBlock1Ptr->seKeyItems, SE_BAG_KEYITEMS_COUNT);
    CopyItemList(archive->pokeBalls, gSaveBlock1Ptr->bag.pokeBalls, BAG_POKEBALLS_COUNT);
    CopyItemList(archive->tmhms, gSaveBlock3Ptr->seTMsHMs, SE_BAG_TMHM_COUNT);
    CopyItemList(archive->berries, gSaveBlock1Ptr->bag.berries, BAG_BERRIES_COUNT);
    CopyItemList(archive->pcItems, gSaveBlock1Ptr->pcItems, PC_ITEMS_COUNT);

    ClearBag();
    NewGameInitPCItems();
    SetMoney(&gSaveBlock1Ptr->money, 0);
    gSaveBlock1Ptr->registeredItem = ITEM_NONE;
    sDifficultySnapshot.active = FALSE;
    BossRoster_OnReset();
    Special_MarkResetPlusRun();
}

static void PourStoredItem(bool8 toPc, enum Item itemId, u16 quantity)
{
    u16 chunk;

    if (itemId == ITEM_NONE || quantity == 0)
        return;

    while (quantity > 0)
    {
        chunk = quantity;
        if (chunk > MAX_BAG_ITEM_CAPACITY)
            chunk = MAX_BAG_ITEM_CAPACITY;

        if (toPc ? AddPCItem(itemId, chunk) : AddBagItem(itemId, chunk))
        {
            quantity -= chunk;
            continue;
        }

        if (chunk == 1)
            break;

        chunk /= 2;
        while (chunk > 0 && !(toPc ? AddPCItem(itemId, chunk) : AddBagItem(itemId, chunk)))
            chunk /= 2;

        if (chunk == 0)
            break;

        quantity -= chunk;
    }
}

static void PourStoredList(bool8 toPc, const struct ItemSlot *slots, u32 count)
{
    u32 i;

    for (i = 0; i < count; i++)
        PourStoredItem(toPc, slots[i].itemId, slots[i].quantity);
}

// - RRRR7 / RRRR2 - Return the archive and unlock boxes at Champion
void ReleaseResetArchive(void)
{
    struct ResetArchive *archive;
    u16 registeredItem;

    if (sReleasingArchive || gPokemonStoragePtr == NULL || gSaveBlock1Ptr == NULL)
        return;

    archive = GetResetArchive();
    if (archive->magic != RESET_ARCHIVE_MAGIC || !archive->pending)
        return;

    sReleasingArchive = TRUE;
    registeredItem = archive->registeredItem;

    AddMoney(&gSaveBlock1Ptr->money, archive->money);
    if (archive->version == RESET_ARCHIVE_VERSION_LEGACY)
    {
        struct ResetArchiveLegacy *legacy = (struct ResetArchiveLegacy *)archive;

        PourStoredList(FALSE, legacy->bagItems, BAG_ITEMS_COUNT);
        PourStoredList(FALSE, legacy->keyItems, BAG_KEYITEMS_COUNT);
        PourStoredList(FALSE, legacy->pokeBalls, BAG_POKEBALLS_COUNT);
        PourStoredList(FALSE, legacy->tmhms, BAG_TMHM_COUNT);
        PourStoredList(FALSE, legacy->berries, BAG_BERRIES_COUNT);
        PourStoredList(TRUE, legacy->pcItems, PC_ITEMS_COUNT);
    }
    else
    {
        PourStoredList(FALSE, archive->bagItems, SE_BAG_ITEMS_COUNT);
        PourStoredList(FALSE, archive->keyItems, SE_BAG_KEYITEMS_COUNT);
        PourStoredList(FALSE, archive->pokeBalls, BAG_POKEBALLS_COUNT);
        PourStoredList(FALSE, archive->tmhms, SE_BAG_TMHM_COUNT);
        PourStoredList(FALSE, archive->berries, BAG_BERRIES_COUNT);
        PourStoredList(TRUE, archive->pcItems, PC_ITEMS_COUNT);
    }

    if (registeredItem != ITEM_NONE && CheckBagHasItem(registeredItem, 1))
        gSaveBlock1Ptr->registeredItem = registeredItem;

    ResetArchive_Init();
    UnlockAllBoxedPokemon();
    sReleasingArchive = FALSE;
}

// - RRRR8 - R.E.S.E.T. Systems - Difficulty snapshot
void Special_SnapshotResetDifficulty(void)
{
    sDifficultySnapshot.shop = gSaveBlock2Ptr->diffShop;
    sDifficultySnapshot.ai = gSaveBlock2Ptr->diffAI;
    sDifficultySnapshot.level = gSaveBlock2Ptr->diffLevel;
    sDifficultySnapshot.rosters = gSaveBlock2Ptr->diffBossRosters;
    sDifficultySnapshot.enemyRosters = gSaveBlock2Ptr->enemyRosters;
    sDifficultySnapshot.locked = gSaveBlock2Ptr->isDifficultyLocked;
    sDifficultySnapshot.flag = FlagGet(FLAG_DIFF_LOCKED);
    sDifficultySnapshot.active = TRUE;
}

// - RRRR8 - Put the difficulty back
void Special_RestoreResetDifficulty(void)
{
    if (!sDifficultySnapshot.active)
        return;

    gSaveBlock2Ptr->diffShop = sDifficultySnapshot.shop;
    gSaveBlock2Ptr->diffAI = sDifficultySnapshot.ai;
    gSaveBlock2Ptr->diffLevel = sDifficultySnapshot.level;
    gSaveBlock2Ptr->diffBossRosters = sDifficultySnapshot.rosters;
    gSaveBlock2Ptr->enemyRosters = sDifficultySnapshot.enemyRosters;
    gSaveBlock2Ptr->isDifficultyLocked = sDifficultySnapshot.locked;

    if (sDifficultySnapshot.flag)
        FlagSet(FLAG_DIFF_LOCKED);
    else
        FlagClear(FLAG_DIFF_LOCKED);

    sDifficultySnapshot.active = FALSE;
}

void Special_GetPlayerGender(void)
{
    gSpecialVar_Result = gSaveBlock2Ptr->playerGender;
}

// - PPPP - Region Ticket
void Special_HasRegionTicket(void)
{
    gSpecialVar_Result = CheckBagHasItem(ITEM_REGION_TICKET, 1);
}
