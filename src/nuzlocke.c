#include "global.h"
#include "level_scale.h"
#include "nuzlocke.h"
  //================================================================//
 // - YYYY - Nuzlocke                                               //
//================================================================//
// - YYYY - Nuzlocke
#include "battle.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "field_message_box.h"
#include "fieldmap.h"
#include "gba/isagbprint.h"
#include "item.h"
#include "main.h"
#include "new_game.h"
#include "overworld.h"
#include "play_time.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "script.h"
#include "string_util.h"
#include "task.h"
#include "wild_encounter.h"
#include "constants/battle_setup.h"
#include "constants/characters.h"
#include "constants/items.h"
#include "constants/map_groups.h"
#include "constants/map_types.h"
#include "constants/trainers.h"

static u8 sBagItemsUsed;
static bool8 sScriptedWild;
static bool8 sMapWasUsed; // catch slot was already spent before this encounter
static u8 sWhiteoutAction;

static const u8 sText_NuzlockeZoneSpent[] = _("Nuzlocke rules: this catch\nzone is already spent!\p");
static const u8 sText_NuzlockeBadgeSpent[] = _("Nuzlocke rules: your catch\nfor this badge is spent!\p");
static const u8 sText_NuzlockeDupe[] = _("Nuzlocke rules: you already\nhave this Pokémon!\p");
static const u8 sText_NuzlockeStatic[] = _("Nuzlocke rules: this encounter\ncan't be caught!\p");

static const u8 sNick01[] = _("Ace");
static const u8 sNick02[] = _("Bud");
static const u8 sNick03[] = _("Buzz");
static const u8 sNick04[] = _("Cinder");
static const u8 sNick05[] = _("Dash");
static const u8 sNick06[] = _("Echo");
static const u8 sNick07[] = _("Ember");
static const u8 sNick08[] = _("Fang");
static const u8 sNick09[] = _("Fern");
static const u8 sNick10[] = _("Flash");
static const u8 sNick11[] = _("Gale");
static const u8 sNick12[] = _("Gizmo");
static const u8 sNick13[] = _("Hero");
static const u8 sNick14[] = _("Ivy");
static const u8 sNick15[] = _("Jade");
static const u8 sNick16[] = _("Jet");
static const u8 sNick17[] = _("Kiwi");
static const u8 sNick18[] = _("Luna");
static const u8 sNick19[] = _("Max");
static const u8 sNick20[] = _("Nova");
static const u8 sNick21[] = _("Nyx");
static const u8 sNick22[] = _("Pebble");
static const u8 sNick23[] = _("Pip");
static const u8 sNick24[] = _("Pixel");
static const u8 sNick25[] = _("Rocky");
static const u8 sNick26[] = _("Rudy");
static const u8 sNick27[] = _("Sage");
static const u8 sNick28[] = _("Scout");
static const u8 sNick29[] = _("Skip");
static const u8 sNick30[] = _("Sol");
static const u8 sNick31[] = _("Sparky");
static const u8 sNick32[] = _("Spike");
static const u8 sNick33[] = _("Sunny");
static const u8 sNick34[] = _("Zigzag");

static const u8 *const sNicknames[] =
{
    sNick01, sNick02, sNick03, sNick04, sNick05, sNick06, sNick07,
    sNick08, sNick09, sNick10, sNick11, sNick12, sNick13, sNick14,
    sNick15, sNick16, sNick17, sNick18, sNick19, sNick20, sNick21,
    sNick22, sNick23, sNick24, sNick25, sNick26, sNick27, sNick28,
    sNick29, sNick30, sNick31, sNick32, sNick33, sNick34,
};

static const u8 sText_NuzContinue[] = _("Your party is at the PC.\nWithdraw from the Box to go on.");
static const u8 sText_NuzRunOver[] = _("Run over.");
const u8 gText_NuzlockeRunOverAsk[] = _("Run over.\nReset back to the school?");
const u8 gText_NuzlockeNoBattleItem[] = _("Battle items are restricted.");
const u8 gText_NuzlockeNoGiveHeldItem[] = _("Held items can't be given.");
static const u8 sText_NoTrade[] = _("You can't trade for a Pokemon.");

static u8 CurrentBadgeCount(void)
{
    u8 count = 0;
    u32 i;

    for (i = 0; i < ARRAY_COUNT(gBadgeFlags); i++)
    {
        if (FlagGet(gBadgeFlags[i]))
            count++;
    }
    return count;
}

// - YYYY2 - Catch key (map / MAPSEC / badge)
static u16 CurrentCatchKey(void)
{
    switch (gNuzlockeSave.catchClause)
    {
    case NUZ_CATCH_ZONE:
        return GetCurrentRegionMapSectionId();
    case NUZ_CATCH_BADGE:
        return CurrentBadgeCount();
    default:
        return (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    }
}

static bool32 CatchKeyIsUsed(u16 key)
{
    u32 i;

    for (i = 0; i < gNuzlockeSave.caughtCount && i < NUZ_CAUGHT_MAP_CAP; i++)
    {
        if (gNuzlockeSave.caughtMaps[i] == key)
            return TRUE;
    }
    return FALSE;
}

static bool32 CatchSlotUsed(void)
{
    return CatchKeyIsUsed(CurrentCatchKey())
        || gNuzlockeSave.caughtCount >= NUZ_CAUGHT_MAP_CAP;
}

// - YYYY3 - Mark the catch slot
static void MarkCatchSlot(void)
{
    u16 key = CurrentCatchKey();

    if (CatchKeyIsUsed(key))
        return;
    if (gNuzlockeSave.caughtCount >= NUZ_CAUGHT_MAP_CAP)
        return;
    gNuzlockeSave.caughtMaps[gNuzlockeSave.caughtCount++] = key;
}

static bool32 CatchClauseActive(void)
{
    return gNuzlockeSave.catchClause != NUZ_CATCH_OFF;
}

static bool32 PlayerHasPokeBalls(void)
{
    return IsBagPocketNonEmpty(POCKET_POKE_BALLS);
}

static enum Species FamilyRoot(enum Species species)
{
    u32 guard;

    for (guard = 0; guard < 8; guard++)
    {
        enum Species pre = GetSpeciesPreEvolution(species);

        if (pre == SPECIES_NONE || pre == species)
            break;
        species = pre;
    }
    return species;
}

static bool32 SpeciesMatches(enum Species owned, enum Species wild, bool32 family)
{
    if (owned == SPECIES_NONE || wild == SPECIES_NONE)
        return FALSE;
    if (!family)
        return owned == wild;
    return FamilyRoot(owned) == FamilyRoot(wild);
}

static bool32 PlayerOwns(enum Species species, bool32 family)
{
    u32 i, box, pos;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Species owned = GetMonData(mon, MON_DATA_SPECIES);

        if (owned == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        if (SpeciesMatches(owned, species, family))
            return TRUE;
    }

    for (box = 0; box < PLAYER_BOXES_COUNT; box++)
    {
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
        {
            struct BoxPokemon *boxMon = &gPokemonStoragePtr->boxes[box][pos];
            enum Species owned = GetBoxMonData(boxMon, MON_DATA_SPECIES);

            if (owned == SPECIES_NONE || GetBoxMonData(boxMon, MON_DATA_IS_EGG))
                continue;
            if (SpeciesMatches(owned, species, family))
                return TRUE;
        }
    }
    return FALSE;
}

// - YYYY4 - Dupe clause
static bool32 IsDupe(enum Species species)
{
    switch (gNuzlockeSave.dupe)
    {
    case NUZ_DUPE_EXACT:
        return PlayerOwns(species, FALSE);
    case NUZ_DUPE_FAMILY:
    case NUZ_DUPE_FAM_SKIP:
        return PlayerOwns(species, TRUE);
    default:
        return FALSE;
    }
}

// - YYYY4 - Shiny clause
static bool32 ShinySpared(struct Pokemon *mon)
{
    return gNuzlockeSave.shiny == NUZ_SHINY_IMMORTAL
        && GetMonData(mon, MON_DATA_IS_SHINY);
}

// - YYYY4 - Grace period
static bool32 GraceActive(void)
{
    switch (gNuzlockeSave.grace)
    {
    case NUZ_GRACE_BALL:
        if (gNuzlockeSave.graceBallGot)
            return FALSE;
        if (GetBagItemId(POCKET_POKE_BALLS, 0) != ITEM_NONE)
        {
            gNuzlockeSave.graceBallGot = TRUE;
            return FALSE;
        }
        return TRUE;
    case NUZ_GRACE_RIVAL:
        return !gNuzlockeSave.graceRivalDone;
    case NUZ_GRACE_GYM:
        return !gNuzlockeSave.graceGymDone;
    default:
        return FALSE;
    }
}

static bool32 IsRivalClass(enum TrainerClassID class)
{
    return class == TRAINER_CLASS_RIVAL
        || class == TRAINER_CLASS_RIVAL_EARLY_FRLG
        || class == TRAINER_CLASS_RIVAL_LATE_FRLG;
}

static void CompactPlayerParty(void)
{
    u32 i, j;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) != SPECIES_NONE)
            continue;
        for (j = i + 1; j < PARTY_SIZE; j++)
        {
            if (GetMonData(&gParties[B_TRAINER_PLAYER][j], MON_DATA_SPECIES) == SPECIES_NONE)
                continue;
            CopyMon(&gParties[B_TRAINER_PLAYER][i], &gParties[B_TRAINER_PLAYER][j], sizeof(struct Pokemon));
            ZeroMonData(&gParties[B_TRAINER_PLAYER][j]);
            break;
        }
    }
    gPartiesCount[B_TRAINER_PLAYER] = CalculatePlayerPartyCount();
}

// - RRRR2 - Nuzlocke SendToBox (optional lock)
static void SendToBox(struct Pokemon *mon, bool32 lock)
{
    mon->box.isResetLocked = lock;
    if (CopyMonToPC(mon) != MON_CANT_GIVE)
        ZeroMonData(mon);
}

// - YYYY4 - Fainted Pokemon handling
static void ApplyFaints(bool32 emptyParty)
{
    u32 i;
    bool32 hole = FALSE;
    u8 mode = gNuzlockeSave.faint;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        if (GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        if (!emptyParty && GetMonData(mon, MON_DATA_HP) != 0 && !mon->box.isResetLocked)
            continue;
        if (ShinySpared(mon))
        {
            mon->box.isResetLocked = FALSE;
            continue;
        }

        switch (mode)
        {
        case NUZ_FAINT_GRAVEYARD:
            SendToBox(mon, TRUE);
            hole = TRUE;
            break;
        case NUZ_FAINT_LOCK:
            if (emptyParty)
            {
                SendToBox(mon, TRUE);
                hole = TRUE;
            }
            else
            {
                mon->box.isResetLocked = TRUE;
            }
            break;
        case NUZ_FAINT_RELEASE:
            ZeroMonData(mon);
            hole = TRUE;
            break;
        default:
            if (emptyParty)
            {
                SendToBox(mon, FALSE);
                hole = TRUE;
            }
            break;
        }
    }

    if (hole)
        CompactPlayerParty();
}

static bool32 CanContinue(void)
{
    u32 i, box, pos;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        if (ShinySpared(mon) || !mon->box.isResetLocked)
            return TRUE;
    }

    for (box = 0; box < PLAYER_BOXES_COUNT; box++)
    {
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
        {
            struct BoxPokemon *boxMon = &gPokemonStoragePtr->boxes[box][pos];

            if (GetBoxMonData(boxMon, MON_DATA_SPECIES) == SPECIES_NONE)
                continue;
            if (GetBoxMonData(boxMon, MON_DATA_IS_EGG))
                continue;
            if (!boxMon->isResetLocked)
                return TRUE;
        }
    }
    return FALSE;
}

static void Task_NuzlockeDeclineTrade(u8 taskId)
{
    if (gTasks[taskId].data[0] == 0)
    {
        if (ShowFieldMessage(sText_NoTrade))
            gTasks[taskId].data[0] = 1;
        return;
    }
    if (IsFieldMessageBoxHidden())
    {
        ScriptContext_Enable();
        DestroyTask(taskId);
    }
}

static enum Species CurrentWildSpecies(bool32 *shiny)
{
    if (gBattlerTarget < gBattlersCount && gBattleMons[gBattlerTarget].species != SPECIES_NONE)
    {
        *shiny = gBattleMons[gBattlerTarget].isShiny;
        return gBattleMons[gBattlerTarget].species;
    }
    *shiny = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_IS_SHINY);
    return GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES);
}

void Nuzlocke_ResetBattleItemCount(void)
{
    sBagItemsUsed = 0;
}

bool32 Nuzlocke_AllowBattleItem(void)
{
    switch (gSaveBlock2Ptr->battleItems)
    {
    case NUZ_ITEMS_ONE:
        return sBagItemsUsed == 0;
    case NUZ_ITEMS_HELD:
    case NUZ_ITEMS_OFF:
        return FALSE;
    default:
        return TRUE;
    }
}

void Nuzlocke_NoteBattleItemUsed(void)
{
    if (gSaveBlock2Ptr->battleItems == NUZ_ITEMS_ONE && sBagItemsUsed < 255)
        sBagItemsUsed++;
}

bool32 Nuzlocke_BlocksHeldItems(void)
{
    return gSaveBlock2Ptr->battleItems == NUZ_ITEMS_OFF;
}

bool32 Nuzlocke_BlocksGiveHeldItem(void)
{
    return gSaveBlock2Ptr->battleItems == NUZ_ITEMS_OFF;
}

void Nuzlocke_OnMapLoad(void)
{
    if (gMapHeader.battleType == MAP_BATTLE_SCENE_GYM)
        gNuzlockeSave.graceGymDone = TRUE;
}

void Nuzlocke_OnTrainerBattle(void)
{
    sScriptedWild = FALSE;
    if (GetTrainerBattleMode() == TRAINER_BATTLE_EARLY_RIVAL
        || IsRivalClass(GetTrainerClassFromId(TRAINER_BATTLE_PARAM.opponentA)))
        gNuzlockeSave.graceRivalDone = TRUE;
}

// - YYYY4 / YYYY2 - Static and wild encounter rules
void Nuzlocke_NoteWildEncounter(bool32 scripted)
{
    enum Species species = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES);

    sScriptedWild = scripted;
    // Snapshot whether this catch key was already spent before this battle.
    // Do NOT mark on encounter: KO/flee without throwing must not burn the slot.
    // Mark happens in Nuzlocke_OnBallThrown when a ball is actually used.
    sMapWasUsed = CatchSlotUsed();
    if (species == SPECIES_NONE)
        return;

    // Static-as-zone: seeing the static still spends the key (no ball required).
    if (scripted
     && gNuzlockeSave.staticGift == NUZ_STATIC_ZONE
     && !CatchSlotUsed())
        MarkCatchSlot();

    DebugPrintf("nuz: note wild scripted=%u key=%u used=%u balls=%u count=%u",
                scripted,
                CurrentCatchKey(),
                sMapWasUsed,
                PlayerHasPokeBalls(),
                gNuzlockeSave.caughtCount);
}

void Nuzlocke_OnPlayerFaint(enum BattlerId battler)
{
    struct Pokemon *mon;
    u8 mode;

    if (!IsOnPlayerSide(battler))
        return;
    if (GraceActive())
        return;
    mode = gNuzlockeSave.faint;
    if (mode != NUZ_FAINT_LOCK && mode != NUZ_FAINT_RELEASE)
        return;

    mon = &gParties[B_TRAINER_PLAYER][gBattlerPartyIndexes[battler]];
    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || ShinySpared(mon))
        return;
    mon->box.isResetLocked = TRUE;
}

// Battle mons are cleared before the overworld battle-end callback.
// Copy a fainted battler's 0 HP onto the party while that data is still valid.
void Nuzlocke_SyncFaintedBattlerHp(void)
{
    enum BattlerId battler;

    for (battler = 0; battler < gBattlersCount; battler++)
    {
        if (!IsOnPlayerSide(battler) || gBattleMons[battler].hp != 0)
            continue;
        if (gBattlerPartyIndexes[battler] < PARTY_SIZE)
        {
            u32 hp = 0;
            SetMonData(&gParties[B_TRAINER_PLAYER][gBattlerPartyIndexes[battler]], MON_DATA_HP, &hp);
        }
    }
}

void Nuzlocke_OnBattleEnd(bool32 playerDefeated)
{
    sBagItemsUsed = 0;

    if (GraceActive())
        return;
    if (playerDefeated)
    {
        if (gNuzlockeSave.wipe == NUZ_WIPE_NORMAL)
            return;
        ApplyFaints(TRUE);
        return;
    }
    if (gNuzlockeSave.faint != NUZ_FAINT_NORMAL)
        ApplyFaints(FALSE);
}

// - YYYY2 / YYYY4 - Whether this catch is blocked
bool32 Nuzlocke_BlockCurrentCatch(void)
{
    bool32 shiny;
    enum Species species = CurrentWildSpecies(&shiny);
    u8 staticGift = gNuzlockeSave.staticGift;
    u8 shinyMode = gNuzlockeSave.shiny;

    if (sScriptedWild && (staticGift == NUZ_STATIC_GIFT || staticGift == NUZ_STATIC_BANNED))
        return TRUE;
    if (sScriptedWild && staticGift == NUZ_STATIC_BONUS)
        return FALSE;
    // Any shiny clause mode can still be caught after the slot is spent.
    if (shiny && shinyMode != NUZ_SHINY_OFF)
        return FALSE;
    if (IsDupe(species))
        return TRUE;
    if (sScriptedWild && staticGift != NUZ_STATIC_ZONE)
        return FALSE;
    if (!sScriptedWild && !CatchClauseActive())
        return FALSE;
    // Block only if the key was already spent before this encounter started.
    // This encounter stays throwable until a ball is thrown (see OnBallThrown).
    return sMapWasUsed;
}

// - YYYY3 - Mark on ball throw
void Nuzlocke_OnBallThrown(void)
{
    bool32 shiny;
    enum Species species;

    if (!CatchClauseActive())
        return;
    if (sMapWasUsed)
        return;
    if (sScriptedWild && gNuzlockeSave.staticGift != NUZ_STATIC_ZONE)
        return;

    species = CurrentWildSpecies(&shiny);
    if (species == SPECIES_NONE)
        return;
    // Dupes do not spend the catch key.
    if (IsDupe(species) && gNuzlockeSave.dupe != NUZ_DUPE_FAM_SKIP)
        return;
    // Shiny clause catch on a spent route still should not double-mark; sMapWasUsed
    // already gates that. Mark the key on the first legal throw of this opportunity.
    MarkCatchSlot();
    DebugPrintf("nuz: ball throw marked key=%u count=%u",
                CurrentCatchKey(),
                gNuzlockeSave.caughtCount);
}

const u8 *Nuzlocke_GetBallBlockText(void)
{
    bool32 shiny;
    enum Species species = CurrentWildSpecies(&shiny);
    u8 staticGift = gNuzlockeSave.staticGift;

    if (sScriptedWild && (staticGift == NUZ_STATIC_GIFT || staticGift == NUZ_STATIC_BANNED))
        return sText_NuzlockeStatic;
    if (IsDupe(species))
        return sText_NuzlockeDupe;
    if (gNuzlockeSave.catchClause == NUZ_CATCH_BADGE)
        return sText_NuzlockeBadgeSpent;
    return sText_NuzlockeZoneSpent;
}

bool32 Nuzlocke_ShouldSendCatchToBox(struct Pokemon *mon)
{
    if (gNuzlockeSave.shiny != NUZ_SHINY_CATCH)
        return FALSE;
    if (!GetMonData(mon, MON_DATA_IS_SHINY))
        return FALSE;
    return sMapWasUsed || IsDupe(GetMonData(mon, MON_DATA_SPECIES));
}

// - YYYY4 - Nickname rules
void Nuzlocke_ApplyRandomNickname(struct Pokemon *mon)
{
    u8 name[POKEMON_NAME_LENGTH + 1];
    u8 current[POKEMON_NAME_LENGTH + 1];
    const u8 *pick;

    if (mon == NULL || gNuzlockeSave.nickname != NUZ_NICK_RANDOM)
        return;
    GetMonData(mon, MON_DATA_NICKNAME, current);
    if (StringCompare(current, GetSpeciesName(GetMonData(mon, MON_DATA_SPECIES))) != 0)
        return;

    pick = sNicknames[Random() % ARRAY_COUNT(sNicknames)];
    memset(name, EOS, sizeof(name));
    StringCopy(name, pick);
    SetMonData(mon, MON_DATA_NICKNAME, name);
}

bool32 Nuzlocke_NicknameIsForced(void)
{
    return gNuzlockeSave.nickname == NUZ_NICK_FORCED;
}

bool32 Nuzlocke_NicknameIsRandom(void)
{
    return gNuzlockeSave.nickname == NUZ_NICK_RANDOM;
}

// - YYYY4 - Static and gift rules
bool32 Nuzlocke_GiftBlocked(void)
{
    return gNuzlockeSave.staticGift == NUZ_STATIC_BANNED
        && gNuzlockeSave.starterGot;
}

void Nuzlocke_PrepareGiftMon(struct Pokemon *mon)
{
    Nuzlocke_ApplyRandomNickname(mon);
}

void Nuzlocke_OnGiftGiven(void)
{
    gNuzlockeSave.starterGot = TRUE;
    if (gNuzlockeSave.staticGift == NUZ_STATIC_ZONE)
        MarkCatchSlot();
}

bool32 Nuzlocke_TradesBlocked(void)
{
    return gNuzlockeSave.staticGift == NUZ_STATIC_GIFT
        || gNuzlockeSave.staticGift == NUZ_STATIC_BANNED;
}

void Nuzlocke_DeclineTrade(void)
{
    LockPlayerFieldControls();
    CreateTask(Task_NuzlockeDeclineTrade, 10);
}

// - RRRR3 - Locked Pokemon fade gate (PC)
bool32 Nuzlocke_MonIsLocked(struct Pokemon *mon)
{
    return mon->box.isResetLocked && !ShinySpared(mon);
}

bool32 Nuzlocke_BoxMonIsLocked(const struct BoxPokemon *boxMon)
{
    struct Pokemon temp;

    if (boxMon == NULL || !boxMon->hasSpecies)
        return FALSE;
    BoxMonToMon(boxMon, &temp);
    return Nuzlocke_MonIsLocked(&temp);
}

// - YYYY4 / YYYY5 - Wipe handling
u8 Nuzlocke_BeginWhiteout(void)
{
    sWhiteoutAction = NUZ_WO_NORMAL;
    if (GraceActive() || gNuzlockeSave.wipe == NUZ_WIPE_NORMAL)
        return sWhiteoutAction;

    if (gNuzlockeSave.wipe == NUZ_WIPE_CONTINUE && CanContinue())
    {
        sWhiteoutAction = NUZ_WO_CONTINUE;
        return sWhiteoutAction;
    }

    switch (gNuzlockeSave.resets)
    {
    case NUZ_RESET_PROMPT:
        sWhiteoutAction = NUZ_WO_PROMPT;
        break;
    case NUZ_RESET_AUTO:
        sWhiteoutAction = NUZ_WO_DESK;
        break;
    default:
        sWhiteoutAction = NUZ_WO_TITLE;
        break;
    }
    return sWhiteoutAction;
}

u8 Nuzlocke_WhiteoutAction(void)
{
    return sWhiteoutAction;
}

const u8 *Nuzlocke_WhiteoutText(const u8 *fallback)
{
    switch (sWhiteoutAction)
    {
    case NUZ_WO_CONTINUE:
        return sText_NuzContinue;
    case NUZ_WO_TITLE:
    case NUZ_WO_DESK:
    case NUZ_WO_PROMPT:
        return sText_NuzRunOver;
    default:
        return fallback;
    }
}

void Nuzlocke_SoftReset(void)
{
    DoSoftReset();
}

// - YYYY5 - Desk reset
void Nuzlocke_ResetToSchoolDesk(void)
{
    struct NuzlockeSave nuz;

    EnsureEnemyLvlScale();
    u8 diffShop = gSaveBlock2Ptr->diffShop;
    u8 diffAI = gSaveBlock2Ptr->diffAI;
    u8 diffLevel = gSaveBlock2Ptr->diffLevel;
    u8 diffBoss = gSaveBlock2Ptr->diffBossRosters;
    u8 enemyRosters = gSaveBlock2Ptr->enemyRosters;
    u8 wildEncounter = GetWildEncounterMode();
    u8 diffStatEvolve = gSaveBlock2Ptr->diffStatEvolve;
    u8 playerLevelMode = gSaveBlock2Ptr->playerLevelMode;
    u8 xpRate = gSaveBlock2Ptr->xpRate;
    u8 xpCap = gSaveBlock2Ptr->xpCap;
    u8 battleItems = gSaveBlock2Ptr->battleItems;
    u8 gimmickZ = gSaveBlock2Ptr->gimmickZMoves;
    u8 gimmickM = gSaveBlock2Ptr->gimmickMega;
    u8 gimmickMPerm = gSaveBlock3Ptr->gimmickMegaPermanent;
    u8 gimmickD = gSaveBlock2Ptr->gimmickDynamax;
    u8 gimmickT = gSaveBlock2Ptr->gimmickTera;
    u8 gimmickTRef = gSaveBlock3Ptr->gimmickTeraRefresh;
    u8 wildWeightsOff = gSaveBlock2Ptr->wildWeightsOff;
    u8 enemyLvlScale = gSaveBlock2Ptr->enemyLvlScale;
    u8 physSpecSplit = gSaveBlock3Ptr->physSpecSplit;
    u8 gen1To = gSaveBlock3Ptr->gen1To;
    u8 grindMode = gSaveBlock3Ptr->grindMode;
    u8 shinyOdds = gSaveBlock3Ptr->shinyOdds;
    u8 xpShare = gSaveBlock3Ptr->xpShare;
    u8 overworldWild = gSaveBlock2Ptr->overworldWild;

    nuz = gNuzlockeSave;
    nuz.caughtCount = 0;
    memset(nuz.caughtMaps, 0, sizeof(nuz.caughtMaps));
    nuz.graceBallGot = FALSE;
    nuz.graceRivalDone = FALSE;
    nuz.graceGymDone = FALSE;
    nuz.starterGot = FALSE;

    NewGameInitData();

    gSaveBlock2Ptr->diffShop = diffShop;
    gSaveBlock2Ptr->diffAI = diffAI;
    gSaveBlock2Ptr->diffLevel = diffLevel;
    gSaveBlock2Ptr->diffBossRosters = diffBoss;
    gSaveBlock2Ptr->enemyRosters = enemyRosters;
    SetWildEncounterMode(wildEncounter);
    gSaveBlock2Ptr->diffStatEvolve = diffStatEvolve;
    gSaveBlock2Ptr->playerLevelMode = playerLevelMode;
    gSaveBlock2Ptr->xpRate = xpRate;
    gSaveBlock2Ptr->xpCap = xpCap;
    gSaveBlock2Ptr->battleItems = battleItems;
    gSaveBlock2Ptr->gimmickZMoves = gimmickZ;
    gSaveBlock2Ptr->gimmickMega = gimmickM;
    gSaveBlock3Ptr->gimmickMegaPermanent = gimmickMPerm;
    gSaveBlock2Ptr->gimmickDynamax = gimmickD;
    gSaveBlock2Ptr->gimmickTera = gimmickT;
    gSaveBlock3Ptr->gimmickTeraRefresh = gimmickTRef;
    gSaveBlock2Ptr->wildWeightsOff = wildWeightsOff;
    gSaveBlock2Ptr->enemyLvlScale = enemyLvlScale;
    gSaveBlock3Ptr->enemyLvlScaleSet = TRUE;
    gSaveBlock2Ptr->preserveOptions = TRUE;
    gNuzlockeSave = nuz;
    gSaveBlock3Ptr->physSpecSplit = physSpecSplit;
    gSaveBlock3Ptr->gen1To = gen1To;
    gSaveBlock3Ptr->grindMode = grindMode;
    gSaveBlock3Ptr->shinyOdds = shinyOdds;
    gSaveBlock3Ptr->xpShare = xpShare;
    gSaveBlock2Ptr->overworldWild = overworldWild;

    SetWarpDestination(MAP_GROUP(MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB_2F), MAP_NUM(MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB_2F), WARP_ID_NONE, 6, 4);
    WarpIntoMap();
    PlayTimeCounter_Start();
    SetMainCallback2(CB2_LoadMap);
}

void IsNuzlockeNicknamingActive(void)
{
    gSpecialVar_Result = Nuzlocke_NicknameIsForced();
}

void IsNuzlockeCatchClauseActive(void)
{
    gSpecialVar_Result = (gNuzlockeSave.catchClause != NUZ_CATCH_OFF);
}

// - YYYY1 - Nuzlocke presets
// School form: VAR_0x8004 is 0 Casual / 1 Hard Core / 2 LEGENDARY!
void ApplyNuzlockeSchoolPreset(void)
{
    u16 preset = VarGet(VAR_0x8004);
    struct NuzlockeSave *nuz = &gNuzlockeSave;

    // Fresh run tracking even if SaveBlock3 still held a prior attempt.
    nuz->caughtCount = 0;
    memset(nuz->caughtMaps, 0, sizeof(nuz->caughtMaps));
    nuz->graceBallGot = FALSE;
    nuz->graceRivalDone = FALSE;
    nuz->graceGymDone = FALSE;
    nuz->starterGot = FALSE;

    switch (preset)
    {
    case 1: // Hard Core
        nuz->faint = NUZ_FAINT_GRAVEYARD;
        nuz->wipe = NUZ_WIPE_CONTINUE;
        nuz->catchClause = NUZ_CATCH_ZONE;
        nuz->dupe = NUZ_DUPE_FAMILY;
        nuz->staticGift = NUZ_STATIC_GIFT;
        nuz->shiny = NUZ_SHINY_CATCH;
        nuz->grace = NUZ_GRACE_RIVAL;
        nuz->nickname = NUZ_NICK_FORCED;
        nuz->resets = NUZ_RESET_PROMPT;
        break;
    case 2: // LEGENDARY!
        nuz->faint = NUZ_FAINT_LOCK;
        nuz->wipe = NUZ_WIPE_RUN_OVER;
        nuz->catchClause = NUZ_CATCH_BADGE;
        nuz->dupe = NUZ_DUPE_FAM_SKIP;
        nuz->staticGift = NUZ_STATIC_BANNED;
        nuz->shiny = NUZ_SHINY_CATCH;
        nuz->grace = NUZ_GRACE_BALL;
        nuz->nickname = NUZ_NICK_FORCED;
        nuz->resets = NUZ_RESET_AUTO;
        break;
    case 0: // Casual
    default:
        nuz->faint = NUZ_FAINT_GRAVEYARD;
        nuz->wipe = NUZ_WIPE_CONTINUE;
        nuz->catchClause = NUZ_CATCH_MAP;
        nuz->dupe = NUZ_DUPE_FAMILY;
        nuz->staticGift = NUZ_STATIC_BONUS;
        nuz->shiny = NUZ_SHINY_IMMORTAL;
        nuz->grace = NUZ_GRACE_GYM;
        nuz->nickname = NUZ_NICK_FORCED;
        nuz->resets = NUZ_RESET_PROMPT;
        break;
    }
}
