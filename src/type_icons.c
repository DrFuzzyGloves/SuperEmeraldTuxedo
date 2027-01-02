#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_gimmick.h"
#include "decompress.h"
#include "graphics.h"
#include "pokedex.h"
#include "sprite.h"
#include "type_icons.h"

static void LoadTypeSpritesAndPalettes(void);
static void LoadTypeIconsPerBattler(enum BattlerId, u32);
static bool32 ShouldShowTypeIconsForBattler(enum BattlerId battler);
static bool32 IsTypeIconSprite(struct Sprite *sprite);
static bool32 TypeIconsMatchBattler(u32 position, enum BattlerId battlerId);
static void DestroyTypeIconsAtPosition(u32 position);
static void UpdateTypeIconVisibility(void);

static bool32 UseDoubleBattleCoords(u32);

static enum Type GetMonPublicType(enum BattlerId, u32);
static bool32 ShouldHideUncaughtType(enum Species species);
static bool32 ShouldHideUnseenType(enum Species species);
static enum Type GetMonDefensiveTeraType(struct Pokemon *, struct Pokemon *, enum BattlerId, u32, enum Species, enum Species);
static bool32 IsIllusionActiveAndTypeUnchanged(struct Pokemon *, enum Species, enum BattlerId);

static void CreateSpriteFromType(u32, bool32, enum Type[], u32, enum BattlerId);
static bool32 ShouldSkipSecondType(enum Type[], u32);
static void SetTypeIconXY(s32*, s32*, u32, bool32, u32);

static void CreateSpriteAndSetTypeSpriteAttributes(enum Type, u32 x, u32 y, u32, enum BattlerId, bool32);
static bool32 ShouldFlipTypeIcon(bool32, u32, enum Type);

static void SpriteCB_TypeIcon(struct Sprite*);
static void DestroyTypeIcon(struct Sprite*);
static void FreeAllTypeIconResources(void);
static s32 GetTypeIconSlideMovement(bool32, u32, s32);
static void FollowHealthboxTypeIcon(struct Sprite *sprite, enum BattlerId battlerId);

const struct Coords16 sTypeIconPositions[][2] =
{
    [B_POSITION_PLAYER_LEFT] =
    {
        [FALSE] = {222, 86},
        [TRUE] = {143, 71},
    },
    [B_POSITION_OPPONENT_LEFT] =
    {
        [FALSE] = {19, 26},
        [TRUE] = {98, 14},
    },
    [B_POSITION_PLAYER_RIGHT] =
    {
        [TRUE] = {155, 96},
    },
    [B_POSITION_OPPONENT_RIGHT] =
    {
        [TRUE] = {86, 39},
    },
};

const union AnimCmd sSpriteAnim_TypeIcon_Normal[] =
{
    ANIMCMD_FRAME(TYPE_ICON_1_FRAME(TYPE_NORMAL), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Fighting[] =
{
    ANIMCMD_FRAME(TYPE_ICON_1_FRAME(TYPE_FIGHTING), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Flying[] =
{
    ANIMCMD_FRAME(TYPE_ICON_1_FRAME(TYPE_FLYING), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Poison[] =
{
    ANIMCMD_FRAME(TYPE_ICON_1_FRAME(TYPE_POISON), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Ground[] =
{
    ANIMCMD_FRAME(TYPE_ICON_1_FRAME(TYPE_GROUND), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Rock[] =
{
    ANIMCMD_FRAME(TYPE_ICON_1_FRAME(TYPE_ROCK), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Bug[] =
{
    ANIMCMD_FRAME(TYPE_ICON_1_FRAME(TYPE_BUG), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Ghost[] =
{
    ANIMCMD_FRAME(TYPE_ICON_1_FRAME(TYPE_GHOST), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Steel[] =
{
    ANIMCMD_FRAME(TYPE_ICON_1_FRAME(TYPE_STEEL), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Mystery[] =
{
    ANIMCMD_FRAME(TYPE_ICON_1_FRAME(TYPE_MYSTERY), 0),
    ANIMCMD_END
};

const union AnimCmd sSpriteAnim_TypeIcon_Fire[] =
{
    ANIMCMD_FRAME(TYPE_ICON_2_FRAME(TYPE_FIRE), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Water[] =
{
    ANIMCMD_FRAME(TYPE_ICON_2_FRAME(TYPE_WATER), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Grass[] =
{
    ANIMCMD_FRAME(TYPE_ICON_2_FRAME(TYPE_GRASS), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Electric[] =
{
    ANIMCMD_FRAME(TYPE_ICON_2_FRAME(TYPE_ELECTRIC), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Psychic[] =
{
    ANIMCMD_FRAME(TYPE_ICON_2_FRAME(TYPE_PSYCHIC), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Ice[] =
{
    ANIMCMD_FRAME(TYPE_ICON_2_FRAME(TYPE_ICE), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Dragon[] =
{
    ANIMCMD_FRAME(TYPE_ICON_2_FRAME(TYPE_DRAGON), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Dark[] =
{
    ANIMCMD_FRAME(TYPE_ICON_2_FRAME(TYPE_DARK), 0),
    ANIMCMD_END
};
const union AnimCmd sSpriteAnim_TypeIcon_Fairy[] =
{
    ANIMCMD_FRAME(TYPE_ICON_2_FRAME(TYPE_FAIRY), 0),
    ANIMCMD_END
};

const union AnimCmd *const sSpriteAnimTable_TypeIcons[] =
{
    [TYPE_NONE] =       sSpriteAnim_TypeIcon_Mystery,
    [TYPE_NORMAL] =     sSpriteAnim_TypeIcon_Normal,
    [TYPE_FIGHTING] =   sSpriteAnim_TypeIcon_Fighting,
    [TYPE_FLYING] =     sSpriteAnim_TypeIcon_Flying,
    [TYPE_POISON] =     sSpriteAnim_TypeIcon_Poison,
    [TYPE_GROUND] =     sSpriteAnim_TypeIcon_Ground,
    [TYPE_ROCK] =       sSpriteAnim_TypeIcon_Rock,
    [TYPE_BUG] =        sSpriteAnim_TypeIcon_Bug,
    [TYPE_GHOST] =      sSpriteAnim_TypeIcon_Ghost,
    [TYPE_STEEL] =      sSpriteAnim_TypeIcon_Steel,
    [TYPE_MYSTERY] =    sSpriteAnim_TypeIcon_Mystery,
    [TYPE_FIRE] =       sSpriteAnim_TypeIcon_Fire,
    [TYPE_WATER] =      sSpriteAnim_TypeIcon_Water,
    [TYPE_GRASS] =      sSpriteAnim_TypeIcon_Grass,
    [TYPE_ELECTRIC] =   sSpriteAnim_TypeIcon_Electric,
    [TYPE_PSYCHIC] =    sSpriteAnim_TypeIcon_Psychic,
    [TYPE_ICE] =        sSpriteAnim_TypeIcon_Ice,
    [TYPE_DRAGON] =     sSpriteAnim_TypeIcon_Dragon,
    [TYPE_DARK] =       sSpriteAnim_TypeIcon_Dark,
    [TYPE_FAIRY] =      sSpriteAnim_TypeIcon_Fairy,
    [TYPE_STELLAR] =    sSpriteAnim_TypeIcon_Mystery,
};

const struct SpritePalette sTypeIconPal1 =
{
    .data = gBattleIcons_Pal1,
    .tag = TYPE_ICON_TAG
};

const struct SpritePalette sTypeIconPal2 =
{
    .data = gBattleIcons_Pal2,
    .tag = TYPE_ICON_TAG_2
};

const struct OamData sOamData_TypeIcons =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(8x16),
    .size = SPRITE_SIZE(8x16),
    .priority = 1,
};

// Both sheets are 8x160 4bpp strips: ten 8x16 icons, 64 bytes each.
const struct CompressedSpriteSheet sSpriteSheet_TypeIcons2 =
{
    .data = gBattleIcons_Gfx2,
    .size = (8 * 16 * 10) / 2,
    .tag = TYPE_ICON_TAG_2,
};

const struct CompressedSpriteSheet sSpriteSheet_TypeIcons1 =
{
    .data = gBattleIcons_Gfx1,
    .size = (8 * 16 * 10) / 2,
    .tag = TYPE_ICON_TAG,
};

const struct SpriteTemplate sSpriteTemplate_TypeIcons1 =
{
    .tileTag = TYPE_ICON_TAG,
    .paletteTag = TYPE_ICON_TAG,
    .oam = &sOamData_TypeIcons,
    .anims = sSpriteAnimTable_TypeIcons,
    .callback = SpriteCB_TypeIcon
};

const struct SpriteTemplate sSpriteTemplate_TypeIcons2 =
{
    .tileTag = TYPE_ICON_TAG_2,
    .paletteTag = TYPE_ICON_TAG_2,
    .oam = &sOamData_TypeIcons,
    .anims = sSpriteAnimTable_TypeIcons,
    .callback = SpriteCB_TypeIcon
};

void LoadTypeIcons(enum BattlerId battler)
{
    (void)battler;
    SyncBattleTypeIcons();
}

void SyncBattleTypeIcons(void)
{
    u32 position;

    if (B_SHOW_TYPES == SHOW_TYPES_NEVER)
        return;

    for (position = 0; position < MAX_BATTLERS_COUNT; ++position)
    {
        enum BattlerId battlerId;

        if (position >= gBattlersCount)
        {
            DestroyTypeIconsAtPosition(position);
            continue;
        }

        battlerId = GetBattlerAtPosition(position);
        if (!ShouldShowTypeIconsForBattler(battlerId))
            continue;

        if (TypeIconsMatchBattler(position, battlerId))
            continue;

        DestroyTypeIconsAtPosition(position);
        LoadTypeSpritesAndPalettes();
        LoadTypeIconsPerBattler(battlerId, position);
    }

    UpdateTypeIconVisibility();
}

static bool32 ShouldShowTypeIconsForBattler(enum BattlerId battler)
{
    u8 healthboxSpriteId;
    enum BattlerPosition position;

    if (B_SHOW_TYPES == SHOW_TYPES_NEVER || battler >= gBattlersCount)
        return FALSE;

    position = GetBattlerPosition(battler);
    if ((HasAnyBattleFlags(BATTLE_TYPE_SAFARI) || HasAnyBattleFlags(BATTLE_TYPE_CATCH_TUTORIAL))
        && position == B_POSITION_PLAYER_LEFT)
        return FALSE;

    if (gBattleMons[battler].species == SPECIES_NONE)
        return FALSE;

    healthboxSpriteId = gHealthboxSpriteIds[battler];
    if (!gSprites[healthboxSpriteId].inUse || gSprites[healthboxSpriteId].invisible)
        return FALSE;

    return TRUE;
}

static bool32 IsTypeIconSprite(struct Sprite *sprite)
{
    if (!sprite->inUse || sprite->template == NULL)
        return FALSE;

    return sprite->template->tileTag == TYPE_ICON_TAG
        || sprite->template->tileTag == TYPE_ICON_TAG_2;
}

static bool32 TypeIconsMatchBattler(u32 position, enum BattlerId battlerId)
{
    enum Type types[2];
    bool32 matched[2] = {FALSE, FALSE};
    u32 expectedCount = 1;
    u32 foundCount = 0;
    u32 spriteId;
    u32 typeNum;

    for (typeNum = 0; typeNum < 2; ++typeNum)
        types[typeNum] = GetMonPublicType(battlerId, typeNum);

    if (types[0] != types[1])
        expectedCount = 2;

    for (spriteId = 0; spriteId < MAX_SPRITES; ++spriteId)
    {
        struct Sprite *sprite = &gSprites[spriteId];

        if (!IsTypeIconSprite(sprite) || sprite->tMonPosition != position)
            continue;

        foundCount++;
        for (typeNum = 0; typeNum < expectedCount; ++typeNum)
        {
            if (!matched[typeNum] && sprite->tType == types[typeNum])
            {
                matched[typeNum] = TRUE;
                break;
            }
        }
    }

    if (foundCount != expectedCount)
        return FALSE;

    for (typeNum = 0; typeNum < expectedCount; ++typeNum)
    {
        if (!matched[typeNum])
            return FALSE;
    }

    return TRUE;
}

static void DestroyTypeIconsAtPosition(u32 position)
{
    u32 spriteId;

    for (spriteId = 0; spriteId < MAX_SPRITES; ++spriteId)
    {
        struct Sprite *sprite = &gSprites[spriteId];

        if (IsTypeIconSprite(sprite) && sprite->tMonPosition == position)
            DestroyTypeIcon(sprite);
    }
}

static void UpdateTypeIconVisibility(void)
{
    u32 spriteId;

    for (spriteId = 0; spriteId < MAX_SPRITES; ++spriteId)
    {
        struct Sprite *sprite = &gSprites[spriteId];
        enum BattlerId battlerId;

        if (!IsTypeIconSprite(sprite))
            continue;

        battlerId = GetBattlerAtPosition(sprite->tMonPosition);
        sprite->invisible = !ShouldShowTypeIconsForBattler(battlerId);
    }
}

static void LoadTypeSpritesAndPalettes(void)
{
    // Sheets and palettes are shared by every type icon. Reload a tag only if it is gone.
    if (IndexOfSpritePaletteTag(TYPE_ICON_TAG) != UCHAR_MAX
     && IndexOfSpritePaletteTag(TYPE_ICON_TAG_2) != UCHAR_MAX
     && IndexOfSpriteTileTag(TYPE_ICON_TAG) != 0xFF
     && IndexOfSpriteTileTag(TYPE_ICON_TAG_2) != 0xFF)
        return;

    if (IndexOfSpriteTileTag(TYPE_ICON_TAG) == 0xFF)
        LoadCompressedSpriteSheet(&sSpriteSheet_TypeIcons1);
    if (IndexOfSpriteTileTag(TYPE_ICON_TAG_2) == 0xFF)
        LoadCompressedSpriteSheet(&sSpriteSheet_TypeIcons2);
    if (IndexOfSpritePaletteTag(TYPE_ICON_TAG) == UCHAR_MAX)
        LoadSpritePalette(&sTypeIconPal1);
    if (IndexOfSpritePaletteTag(TYPE_ICON_TAG_2) == UCHAR_MAX)
        LoadSpritePalette(&sTypeIconPal2);
}

static void LoadTypeIconsPerBattler(enum BattlerId battler, u32 position)
{
    u32 typeNum;
    enum Type types[2];
    enum BattlerId battlerId = GetBattlerAtPosition(position);
    bool32 useDoubleBattleCoords = UseDoubleBattleCoords(battlerId);

    if (gBattleMons[battlerId].species == SPECIES_NONE)
        return;

    for (typeNum = 0; typeNum < 2; ++typeNum)
        types[typeNum] = GetMonPublicType(battlerId, typeNum);

    for (typeNum = 0; typeNum < 2; ++typeNum)
        CreateSpriteFromType(position, useDoubleBattleCoords, types, typeNum, battler);
}

static bool32 UseDoubleBattleCoords(u32 position)
{
    if (!IsDoubleBattle())
        return FALSE;

    if ((position == B_POSITION_PLAYER_LEFT) && (gBattleMons[B_POSITION_PLAYER_RIGHT].species == SPECIES_NONE))
        return FALSE;

    if ((position == B_POSITION_OPPONENT_LEFT) && (gBattleMons[B_POSITION_OPPONENT_RIGHT].species == SPECIES_NONE))
        return FALSE;

    return TRUE;
}

static enum Type GetMonPublicType(enum BattlerId battlerId, u32 typeNum)
{
    struct Pokemon *mon = GetBattlerMon(battlerId);
    enum Species monSpecies = GetMonData(mon,MON_DATA_SPECIES,NULL);
    struct Pokemon *monIllusion;
    enum Species illusionSpecies;

    if (ShouldHideUncaughtType(monSpecies) || ShouldHideUnseenType(monSpecies))
        return TYPE_MYSTERY;

    monIllusion = GetIllusionMonPtr(battlerId);
    illusionSpecies = GetMonData(monIllusion,MON_DATA_SPECIES,NULL);

    if (GetActiveGimmick(battlerId) == GIMMICK_TERA)
        return GetMonDefensiveTeraType(mon,monIllusion,battlerId,typeNum,illusionSpecies,monSpecies);

    if (IsIllusionActiveAndTypeUnchanged(monIllusion,monSpecies, battlerId))
        return GetSpeciesType(illusionSpecies, typeNum);

    return gBattleMons[battlerId].types[typeNum];
}

static bool32 ShouldHideUncaughtType(enum Species species)
{
    if (B_SHOW_TYPES != SHOW_TYPES_CAUGHT)
        return FALSE;

    if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT))
        return FALSE;

    return TRUE;
}

static bool32 ShouldHideUnseenType(enum Species species)
{
    if (B_SHOW_TYPES != SHOW_TYPES_SEEN)
        return FALSE;

    if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_SEEN))
        return FALSE;

    return TRUE;
}

static enum Type GetMonDefensiveTeraType(struct Pokemon *mon, struct Pokemon *monIllusion, enum BattlerId battlerId, u32 typeNum, enum Species illusionSpecies, enum Species monSpecies)
{
    enum Type teraType = GetBattlerTeraType(battlerId);
    enum Species targetSpecies;

    if (teraType != TYPE_STELLAR)
        return teraType;

    targetSpecies = (monIllusion != NULL) ? illusionSpecies : monSpecies;

    return GetSpeciesType(targetSpecies, typeNum);
}

static bool32 IsIllusionActiveAndTypeUnchanged(struct Pokemon *monIllusion, enum Species monSpecies, enum BattlerId battlerId)
{
    u32 typeNum;

    if (monIllusion == NULL)
        return FALSE;

    for (typeNum = 0; typeNum < 2; typeNum++)
        if (GetSpeciesType(monSpecies, typeNum) != gBattleMons[battlerId].types[typeNum])
        return FALSE;

    return TRUE;
}

static void CreateSpriteFromType(u32 position, bool32 useDoubleBattleCoords, enum Type types[], u32 typeNum, enum BattlerId battler)
{
    s32 x = 0, y = 0;

    if (ShouldSkipSecondType(types, typeNum))
        return;

    SetTypeIconXY(&x, &y, position, useDoubleBattleCoords, typeNum);

    CreateSpriteAndSetTypeSpriteAttributes(types[typeNum], x, y, position, battler, useDoubleBattleCoords);
}

static bool32 ShouldSkipSecondType(enum Type types[], u32 typeNum)
{
    if (!typeNum)
        return FALSE;

    if (types[0] != types[1])
        return FALSE;

    return TRUE;
}

static void SetTypeIconXY(s32* x, s32* y, u32 position, bool32 useDoubleBattleCoords, u32 typeNum)
{
    *x = sTypeIconPositions[position][useDoubleBattleCoords].x;
    // Dual-type: keep the top icon, sit the bottom icon 1 pixel higher than the old 11px gap.
    *y = sTypeIconPositions[position][useDoubleBattleCoords].y + (10 * typeNum);
}

static void CreateSpriteAndSetTypeSpriteAttributes(enum Type type, u32 x, u32 y, u32 position, enum BattlerId battler, bool32 useDoubleBattleCoords)
{
    struct Sprite* sprite;
    const struct SpriteTemplate* spriteTemplate = gTypesInfo[type].useSecondTypeIconPalette ? &sSpriteTemplate_TypeIcons2 : &sSpriteTemplate_TypeIcons1;
    u32 spriteId = CreateSpriteAtEndUnchecked(spriteTemplate, x, y, UCHAR_MAX);

    if (spriteId == MAX_SPRITES)
        return;

    sprite = &gSprites[spriteId];
    sprite->tMonPosition = position;
    sprite->tBattlerId = GetBattlerAtPosition(position);
    sprite->tVerticalPosition = y;
    sprite->tType = type;

    FollowHealthboxTypeIcon(sprite, battler);

    sprite->hFlip = ShouldFlipTypeIcon(useDoubleBattleCoords, position, type);

    StartSpriteAnim(sprite, type);
}

static bool32 ShouldFlipTypeIcon(bool32 useDoubleBattleCoords, u32 position, enum Type typeId)
{
    enum BattleSide side = (useDoubleBattleCoords) ? B_SIDE_OPPONENT : B_SIDE_PLAYER;

    if (GetBattlerSide(GetBattlerAtPosition(position)) != side)
        return FALSE;

    return !gTypesInfo[typeId].isSpecialCaseType;
}

static void SpriteCB_TypeIcon(struct Sprite *sprite)
{
    u32 position = sprite->tMonPosition;
    enum BattlerId battlerId = GetBattlerAtPosition(position);
    bool32 useDoubleBattleCoords = UseDoubleBattleCoords(battlerId);

    // - WWWW1 - ExtraFrame would double-slide the icons
    if (gBattleAnimExtraFrame)
        return;

    if (!ShouldShowTypeIconsForBattler(battlerId))
    {
        sprite->invisible = TRUE;
        return;
    }

    sprite->invisible = FALSE;
    FollowHealthboxTypeIcon(sprite, battlerId);

    // Peek-slide only after the healthbox has finished its own slide/bounce.
    if (gSprites[gHealthboxSpriteIds[battlerId]].x2 == 0
     && gSprites[gHealthboxSpriteIds[battlerId]].y2 == 0)
        sprite->x += GetTypeIconSlideMovement(useDoubleBattleCoords, position, sprite->x);
}

static const u32 typeIconTags[] =
{
    TYPE_ICON_TAG,
    TYPE_ICON_TAG_2
};

static void DestroyTypeIcon(struct Sprite* sprite)
{
    u32 spriteId;

    // Type icons share two sheets and palettes. DestroySpriteAndFreeResources would
    // free those tags while the other battler's icons still point at that VRAM.
    DestroySprite(sprite);

    for (spriteId = 0; spriteId < MAX_SPRITES; ++spriteId)
    {
        if (IsTypeIconSprite(&gSprites[spriteId]))
            return;
    }

    FreeAllTypeIconResources();
}

static void FreeAllTypeIconResources(void)
{
    u32 tag;

    for (tag = 0; tag < 2; tag++)
    {
        FreeSpriteTilesByTag(typeIconTags[tag]);
        FreeSpritePaletteByTag(typeIconTags[tag]);
    }
}

static s32 GetTypeIconSlideMovement(bool32 useDoubleBattleCoords, u32 position, s32 xPos)
{
    if (useDoubleBattleCoords)
    {
        switch (position)
        {
        case B_POSITION_PLAYER_LEFT:
        case B_POSITION_PLAYER_RIGHT:
            if (xPos > sTypeIconPositions[position][useDoubleBattleCoords].x - 10)
                return -1;
            break;
        default:
        case B_POSITION_OPPONENT_LEFT:
        case B_POSITION_OPPONENT_RIGHT:
            if (xPos < sTypeIconPositions[position][useDoubleBattleCoords].x + 10)
                return 1;
            break;
        }
        return 0;
    }

    if (position == B_POSITION_PLAYER_LEFT)
    {
        if (xPos < sTypeIconPositions[position][useDoubleBattleCoords].x + 10)
            return 1;
    }
    else
    {
        if (xPos > sTypeIconPositions[position][useDoubleBattleCoords].x - 10)
            return -1;
    }
    return 0;
}

static void FollowHealthboxTypeIcon(struct Sprite *sprite, enum BattlerId battlerId)
{
    struct Sprite *healthbox = &gSprites[gHealthboxSpriteIds[battlerId]];

    if (!healthbox->inUse)
        return;

    // Share the healthbox's slide-in (x2) and hit bounce (y2) instead of a second animation.
    sprite->x2 = healthbox->x2;
    sprite->y = sprite->tVerticalPosition + healthbox->y2;
}
