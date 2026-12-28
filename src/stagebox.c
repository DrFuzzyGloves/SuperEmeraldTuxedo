#include "global.h"
#include "battle.h"
#include "battle_interface.h"
#include "constants/pokemon.h"
#include "decompress.h"
#include "graphics.h"
#include "sprite.h"
#include "stagebox.h"

// - JJJJ16 - In-battle stat stage view (Select overlay)
// Singles Select overlay:
// - Reuses each side's healthbox OBJ VRAM (0x1000 tiles already allocated) so
//   unique player/opponent stagebox art fits without a second 256-tile alloc.
// - Healthboxes are hidden while the overlay is up (avoids nameplate bleed).
// - up/down marker sheets (left 64x64) for ATT/DEF/SPA/SPD/SPE/ACC/EVA.
// - Player box: +8x/+2y from healthbox; opponent: +0x.
// - Markers: -10x from box origin (attack), then +12 per column (both sides).
// - Player side copies healthbox bounce (y2).

#define TAG_STAGEBOX_PAL            0xD7E2
#define TAG_STAGE_MARKER_FIRST      0xD7E3  // through +11 for 12 up/down sheets

#define STAGEBOX_SHEET_SIZE         0x1000  // 128x64 @ 4bpp
#define STAGE_MARKER_SHEET_SIZE     0x800   // left 64x64 only
#define STAGEBOX_RIGHT_TILE_OFF     64
#define STAGE_COLUMN_STRIDE         12
#define STAGE_MARKER_X_SHIFT        (-10) // markers only; box origin unchanged
#define STAGE_PLAYER_X_SHIFT        8
#define STAGE_PLAYER_Y_SHIFT        2
#define STAGE_OPPONENT_X_SHIFT      0
#define STAGE_OPPONENT_Y_SHIFT      0
#define STAGE_STAT_COUNT            7
#define STAGE_MARKER_SLOT_COUNT     (STAGE_STAT_COUNT * 2)

#define sFollowBattler              data[0]
#define sLinkedSpriteId             data[1]
#define sOffsetX                    data[2]
#define sOffsetY                    data[3]
#define sFollowHealthbox            data[4] // TRUE = copy player healthbox bounce

static const u32 sStageboxPlayerGfx[] = INCBIN_U32("graphics/battle_interface/stage_box/stagebox_singles.4bpp");
static const u32 sStageboxOpponentGfx[] = INCBIN_U32("graphics/battle_interface/stage_box/stagebox_singles_opponent.4bpp");
static const u16 sStageboxPal[] = INCBIN_U16("graphics/battle_interface/stage_box/stagebox_singles.gbapal");

static const u32 sStageUp1Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/up1_stagebox_singles.4bpp");
static const u32 sStageUp2Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/up2_stagebox_singles.4bpp");
static const u32 sStageUp3Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/up3_stagebox_singles.4bpp");
static const u32 sStageUp4Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/up4_stagebox_singles.4bpp");
static const u32 sStageUp5Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/up5_stagebox_singles.4bpp");
static const u32 sStageUp6Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/up6_stagebox_singles.4bpp");
static const u32 sStageDown1Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/down1_stagebox_singles.4bpp");
static const u32 sStageDown2Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/down2_stagebox_singles.4bpp");
static const u32 sStageDown3Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/down3_stagebox_singles.4bpp");
static const u32 sStageDown4Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/down4_stagebox_singles.4bpp");
static const u32 sStageDown5Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/down5_stagebox_singles.4bpp");
static const u32 sStageDown6Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/down6_stagebox_singles.4bpp");

static const u8 sStageboxStats[STAGE_STAT_COUNT] =
{
    STAT_ATK, STAT_DEF, STAT_SPATK, STAT_SPDEF, STAT_SPEED, STAT_ACC, STAT_EVASION
};

static const u32 *const sStageMarkerGfx[12] =
{
    sStageDown6Gfx, sStageDown5Gfx, sStageDown4Gfx, sStageDown3Gfx, sStageDown2Gfx, sStageDown1Gfx,
    sStageUp1Gfx,   sStageUp2Gfx,   sStageUp3Gfx,   sStageUp4Gfx,   sStageUp5Gfx,   sStageUp6Gfx,
};

static const struct OamData sOam_Stagebox =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpritePalette sStageboxSpritePal =
{
    .data = sStageboxPal,
    .tag = TAG_STAGEBOX_PAL,
};

static u8 sStageboxMainSpriteIds[2];
static u8 sMarkerSpriteIds[STAGE_MARKER_SLOT_COUNT];
static u16 sLoadedMarkerTags[12];
static u8 sLoadedMarkerCount;
static bool8 sStageboxesVisible;

static void SyncToHealthbox(struct Sprite *sprite)
{
    u8 hbId = gHealthboxSpriteIds[sprite->sFollowBattler];

    sprite->x = gSprites[hbId].x + sprite->sOffsetX;
    sprite->y = gSprites[hbId].y + sprite->sOffsetY;
    if (sprite->sFollowHealthbox)
    {
        sprite->x2 = gSprites[hbId].x2;
        sprite->y2 = gSprites[hbId].y2;
    }
    else
    {
        sprite->x2 = 0;
        sprite->y2 = 0;
    }
}

static void SpriteCB_StageboxLeft(struct Sprite *sprite)
{
    SyncToHealthbox(sprite);
}

static void SpriteCB_StageboxRight(struct Sprite *sprite)
{
    SyncToHealthbox(sprite);
}

static void SpriteCB_StageMarker(struct Sprite *sprite)
{
    SyncToHealthbox(sprite);
}

static void DestroyStageboxPair(u8 mainId)
{
    u8 rightId;

    if (mainId >= MAX_SPRITES)
        return;

    rightId = gSprites[mainId].sLinkedSpriteId;
    if (rightId < MAX_SPRITES)
        DestroySprite(&gSprites[rightId]);
    DestroySprite(&gSprites[mainId]);
}

static s8 GetStageDelta(enum BattlerId battler, u32 column)
{
    s8 stage = gBattleMons[battler].statStages[sStageboxStats[column]];
    s8 delta = stage - DEFAULT_STAT_STAGE;

    if (delta > 6)
        delta = 6;
    if (delta < -6)
        delta = -6;
    return delta;
}

static u32 MarkerIndexFromDelta(s8 delta)
{
    if (delta < 0)
        return (u32)(delta + 6);
    return (u32)(delta + 5);
}

static u16 EnsureMarkerSheetLoaded(s8 delta)
{
    u32 i;
    u32 idx = MarkerIndexFromDelta(delta);
    u16 tag = TAG_STAGE_MARKER_FIRST + idx;
    struct SpriteSheet sheet;

    for (i = 0; i < sLoadedMarkerCount; i++)
    {
        if (sLoadedMarkerTags[i] == tag)
            return tag;
    }

    sheet.data = sStageMarkerGfx[idx];
    sheet.size = STAGE_MARKER_SHEET_SIZE;
    sheet.tag = tag;
    LoadSpriteSheet(&sheet);
    if (GetSpriteTileStartByTag(tag) == 0xFFFF)
        return TAG_NONE;

    sLoadedMarkerTags[sLoadedMarkerCount++] = tag;
    return tag;
}

static void GetStageboxBaseOffsets(bool32 isPlayer, s16 *baseX, s16 *baseY)
{
    if (isPlayer)
    {
        *baseX = STAGE_PLAYER_X_SHIFT;
        *baseY = STAGE_PLAYER_Y_SHIFT;
    }
    else
    {
        *baseX = STAGE_OPPONENT_X_SHIFT;
        *baseY = STAGE_OPPONENT_Y_SHIFT;
    }
}

static u16 GetHealthboxTileTag(bool32 isPlayer)
{
    return isPlayer ? TAG_HEALTHBOX_PLAYER1_TILE : TAG_HEALTHBOX_OPPONENT1_TILE;
}

static bool32 PaintStageboxIntoHealthboxVram(bool32 isPlayer)
{
    u16 tag = GetHealthboxTileTag(isPlayer);
    u16 tileStart = GetSpriteTileStartByTag(tag);
    const u32 *src = isPlayer ? sStageboxPlayerGfx : sStageboxOpponentGfx;

    if (tileStart == 0xFFFF)
        return FALSE;

    CpuCopy16(src, (void *)(OBJ_VRAM0 + TILE_SIZE_4BPP * tileStart), STAGEBOX_SHEET_SIZE);
    return TRUE;
}

static void RestoreHealthboxVram(enum BattlerId battler, bool32 isPlayer)
{
    u16 tag = GetHealthboxTileTag(isPlayer);
    u16 tileStart = GetSpriteTileStartByTag(tag);
    const u32 *src = isPlayer ? gHealthboxSinglesPlayerGfx : gHealthboxSinglesOpponentGfx;

    if (tileStart == 0xFFFF)
        return;

    DecompressDataWithHeaderVram(src, (void *)(OBJ_VRAM0 + TILE_SIZE_4BPP * tileStart));
    UpdateHealthboxAttribute(gHealthboxSpriteIds[battler], GetBattlerMon(battler), HEALTHBOX_ALL);
}

static u8 CreateStageboxPair(enum BattlerId battler, bool32 isPlayer, bool32 followBounce)
{
    u8 leftId, rightId;
    s16 baseX, baseY;
    u16 tileTag = GetHealthboxTileTag(isPlayer);
    struct SpriteTemplate tmpl;

    if (GetSpriteTileStartByTag(tileTag) == 0xFFFF)
        return MAX_SPRITES;

    GetStageboxBaseOffsets(isPlayer, &baseX, &baseY);

    tmpl.tileTag = tileTag;
    tmpl.paletteTag = TAG_STAGEBOX_PAL;
    tmpl.oam = &sOam_Stagebox;
    tmpl.anims = gDummySpriteAnimTable;
    tmpl.images = NULL;
    tmpl.affineAnims = gDummySpriteAffineAnimTable;
    tmpl.callback = SpriteCallbackDummy;

    leftId = CreateSprite(&tmpl, 0, 0, 1);
    if (leftId == MAX_SPRITES)
        return MAX_SPRITES;

    rightId = CreateSpriteAtEnd(&tmpl, 0, 0, 1);
    if (rightId == MAX_SPRITES)
    {
        DestroySprite(&gSprites[leftId]);
        return MAX_SPRITES;
    }

    gSprites[rightId].oam.tileNum += STAGEBOX_RIGHT_TILE_OFF;

    gSprites[leftId].sFollowBattler = battler;
    gSprites[leftId].sLinkedSpriteId = rightId;
    gSprites[leftId].sOffsetX = baseX;
    gSprites[leftId].sOffsetY = baseY;
    gSprites[leftId].sFollowHealthbox = followBounce;
    gSprites[leftId].callback = SpriteCB_StageboxLeft;

    gSprites[rightId].sFollowBattler = battler;
    gSprites[rightId].sLinkedSpriteId = leftId;
    gSprites[rightId].sOffsetX = baseX + 64;
    gSprites[rightId].sOffsetY = baseY;
    gSprites[rightId].sFollowHealthbox = followBounce;
    gSprites[rightId].callback = SpriteCB_StageboxRight;

    SyncToHealthbox(&gSprites[leftId]);
    SyncToHealthbox(&gSprites[rightId]);
    return leftId;
}

static void CreateMarkersForBattler(enum BattlerId battler, bool32 isPlayer, bool32 followBounce, u32 slotBase)
{
    u32 col;
    s16 baseX, baseY;

    GetStageboxBaseOffsets(isPlayer, &baseX, &baseY);

    for (col = 0; col < STAGE_STAT_COUNT; col++)
    {
        s8 delta = GetStageDelta(battler, col);
        u32 slot = slotBase + col;
        struct SpriteTemplate tmpl;
        u16 tag;
        u8 spriteId;

        sMarkerSpriteIds[slot] = MAX_SPRITES;
        if (delta == 0)
            continue;

        tag = EnsureMarkerSheetLoaded(delta);
        if (tag == TAG_NONE)
            continue;

        tmpl.tileTag = tag;
        tmpl.paletteTag = TAG_STAGEBOX_PAL;
        tmpl.oam = &sOam_Stagebox;
        tmpl.anims = gDummySpriteAnimTable;
        tmpl.images = NULL;
        tmpl.affineAnims = gDummySpriteAffineAnimTable;
        tmpl.callback = SpriteCB_StageMarker;

        spriteId = CreateSprite(&tmpl, 0, 0, 0);
        if (spriteId == MAX_SPRITES)
            continue;

        gSprites[spriteId].oam.priority = 0;
        gSprites[spriteId].sFollowBattler = battler;
        gSprites[spriteId].sOffsetX = baseX + STAGE_MARKER_X_SHIFT
            + (s16)(col * STAGE_COLUMN_STRIDE);
        gSprites[spriteId].sOffsetY = baseY;
        gSprites[spriteId].sFollowHealthbox = followBounce;
        SyncToHealthbox(&gSprites[spriteId]);
        sMarkerSpriteIds[slot] = spriteId;
    }
}

static void DestroyAllMarkers(void)
{
    u32 i;

    for (i = 0; i < STAGE_MARKER_SLOT_COUNT; i++)
    {
        if (sMarkerSpriteIds[i] < MAX_SPRITES)
        {
            DestroySprite(&gSprites[sMarkerSpriteIds[i]]);
            sMarkerSpriteIds[i] = MAX_SPRITES;
        }
    }

    for (i = 0; i < sLoadedMarkerCount; i++)
        FreeSpriteTilesByTag(sLoadedMarkerTags[i]);
    sLoadedMarkerCount = 0;
}

static void SetOverlayHealthboxesInvisible(bool32 invisible)
{
    enum BattlerId player = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
    enum BattlerId opponent = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);

    if (invisible)
    {
        SetHealthboxSpriteInvisible(gHealthboxSpriteIds[player]);
        SetHealthboxSpriteInvisible(gHealthboxSpriteIds[opponent]);
    }
    else
    {
        SetHealthboxSpriteVisible(gHealthboxSpriteIds[player]);
        SetHealthboxSpriteVisible(gHealthboxSpriteIds[opponent]);
    }
}

static void ShowBattleStageboxes(void)
{
    enum BattlerId player = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
    enum BattlerId opponent = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
    u32 i;

    if (sStageboxesVisible)
        return;

    for (i = 0; i < STAGE_MARKER_SLOT_COUNT; i++)
        sMarkerSpriteIds[i] = MAX_SPRITES;
    sLoadedMarkerCount = 0;
    sStageboxMainSpriteIds[0] = MAX_SPRITES;
    sStageboxMainSpriteIds[1] = MAX_SPRITES;

    // Hide last-used-ball chrome while stagebox owns the corner UI.
    TryHideLastUsedBall();
    SetOverlayHealthboxesInvisible(TRUE);

    if (!PaintStageboxIntoHealthboxVram(TRUE) || !PaintStageboxIntoHealthboxVram(FALSE))
    {
        SetOverlayHealthboxesInvisible(FALSE);
        TryRestoreStageInfoSprite();
        TryRestoreLastUsedBall();
        return;
    }

    LoadSpritePalette(&sStageboxSpritePal);

    sStageboxMainSpriteIds[0] = CreateStageboxPair(player, TRUE, TRUE);
    sStageboxMainSpriteIds[1] = CreateStageboxPair(opponent, FALSE, FALSE);
    if (sStageboxMainSpriteIds[0] == MAX_SPRITES || sStageboxMainSpriteIds[1] == MAX_SPRITES)
    {
        DestroyStageboxPair(sStageboxMainSpriteIds[0]);
        DestroyStageboxPair(sStageboxMainSpriteIds[1]);
        sStageboxMainSpriteIds[0] = MAX_SPRITES;
        sStageboxMainSpriteIds[1] = MAX_SPRITES;
        FreeSpritePaletteByTag(TAG_STAGEBOX_PAL);
        RestoreHealthboxVram(player, TRUE);
        RestoreHealthboxVram(opponent, FALSE);
        SetOverlayHealthboxesInvisible(FALSE);
        TryRestoreStageInfoSprite();
        TryRestoreLastUsedBall();
        return;
    }

    CreateMarkersForBattler(player, TRUE, TRUE, 0);
    CreateMarkersForBattler(opponent, FALSE, FALSE, STAGE_STAT_COUNT);

    sStageboxesVisible = TRUE;
}

void HideBattleStageboxes(void)
{
    enum BattlerId player = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
    enum BattlerId opponent = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);

    if (!sStageboxesVisible)
        return;

    DestroyAllMarkers();
    DestroyStageboxPair(sStageboxMainSpriteIds[0]);
    DestroyStageboxPair(sStageboxMainSpriteIds[1]);
    sStageboxMainSpriteIds[0] = MAX_SPRITES;
    sStageboxMainSpriteIds[1] = MAX_SPRITES;
    FreeSpritePaletteByTag(TAG_STAGEBOX_PAL);

    RestoreHealthboxVram(player, TRUE);
    RestoreHealthboxVram(opponent, FALSE);
    SetOverlayHealthboxesInvisible(FALSE);

    sStageboxesVisible = FALSE;
    // Callers that return to the action menu restore stage info / last-ball themselves.
    // Do not restore here — Fight/Bag/etc. hide stageboxes then leave the action menu,
    // and restoring would flash the SEL STAGE INFO prompt over move select.
}

void ToggleBattleStageboxes(void)
{
    if (IsDoubleBattle())
        return;

    if (sStageboxesVisible)
    {
        HideBattleStageboxes();
        // Stagebox took the last-ball icon down; bring it back on dismiss.
        TryRestoreLastUsedBall();
    }
    else
    {
        ShowBattleStageboxes();
    }
}

bool32 AreBattleStageboxesVisible(void)
{
    return sStageboxesVisible;
}
