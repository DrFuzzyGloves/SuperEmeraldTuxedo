#include "global.h"
#include "free_train_screen.h"
#include "bg.h"
#include "data.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "international_string_util.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "trainer_pokemon_sprites.h"
#include "window.h"
#include "constants/characters.h"
#include "constants/pokemon.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Free Train: summary-skills look with Nature/Ability banners and sticky L/R IV/EV editing.

enum
{
    FT_MODE_STATS,
    FT_MODE_IVS,
    FT_MODE_EVS,
};

enum
{
    FT_FIELD_NATURE,
    FT_FIELD_ABILITY,
    FT_FIELD_HP,
    FT_FIELD_ATK,
    FT_FIELD_DEF,
    FT_FIELD_SPATK,
    FT_FIELD_SPDEF,
    FT_FIELD_SPEED,
    FT_FIELD_COUNT,
};

enum
{
    WIN_TITLE,
    WIN_PROMPT,
    WIN_NICKNAME,
    WIN_SPECIES,
    WIN_BANNER_NATURE,
    WIN_BANNER_ABILITY,
    WIN_NATURE_VALUE,
    WIN_ABILITY_VALUE,
    WIN_STATS_LEFT,
    WIN_STATS_RIGHT,
    WIN_STAT_VALS_LEFT,
    WIN_STAT_VALS_RIGHT,
    WIN_EXP_LABELS,
    WIN_EXP_VALUES,
    WIN_COUNT,
};

static EWRAM_DATA struct {
    MainCallback callback;
    struct Pokemon *party;
    u8 slotId;
    u8 monSpriteId;
    u8 taskId;
    u8 mode;       // FT_MODE_*
    u8 field;      // FT_FIELD_*
    bool8 editing;
    u8 savedNature; // committed nature while previewing a nature change
    u16 *skillsTilemap;
    u16 *infoTilemap;
} *sFreeTrain = NULL;

static const struct BgTemplate sBgTemplates[] =
{
    { .bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0 },
    { .bg = 1, .charBaseIndex = 2, .mapBaseIndex = 27, .screenSize = 0, .paletteMode = 0, .priority = 1, .baseTile = 0 },
    { .bg = 2, .charBaseIndex = 2, .mapBaseIndex = 25, .screenSize = 0, .paletteMode = 0, .priority = 2, .baseTile = 0 },
    { .bg = 3, .charBaseIndex = 2, .mapBaseIndex = 29, .screenSize = 0, .paletteMode = 0, .priority = 3, .baseTile = 0 },
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_TITLE] = {
        .bg = 0, .tilemapLeft = 0, .tilemapTop = 0, .width = 11, .height = 2, .paletteNum = 6, .baseBlock = 1,
    },
    [WIN_PROMPT] = {
        .bg = 0, .tilemapLeft = 22, .tilemapTop = 0, .width = 8, .height = 2, .paletteNum = 7, .baseBlock = 23,
    },
    [WIN_NICKNAME] = {
        .bg = 0, .tilemapLeft = 1, .tilemapTop = 12, .width = 9, .height = 2, .paletteNum = 6, .baseBlock = 39,
    },
    [WIN_SPECIES] = {
        .bg = 0, .tilemapLeft = 1, .tilemapTop = 14, .width = 9, .height = 4, .paletteNum = 6, .baseBlock = 57,
    },
    [WIN_BANNER_NATURE] = {
        .bg = 0, .tilemapLeft = 12, .tilemapTop = 2, .width = 7, .height = 2, .paletteNum = 6, .baseBlock = 93,
    },
    [WIN_BANNER_ABILITY] = {
        .bg = 0, .tilemapLeft = 22, .tilemapTop = 2, .width = 7, .height = 2, .paletteNum = 6, .baseBlock = 107,
    },
    [WIN_NATURE_VALUE] = {
        .bg = 0, .tilemapLeft = 10, .tilemapTop = 4, .width = 10, .height = 2, .paletteNum = 6, .baseBlock = 135,
    },
    [WIN_ABILITY_VALUE] = {
        .bg = 0, .tilemapLeft = 20, .tilemapTop = 4, .width = 10, .height = 2, .paletteNum = 6, .baseBlock = 155,
    },
    [WIN_STATS_LEFT] = {
        .bg = 0, .tilemapLeft = 10, .tilemapTop = 7, .width = 6, .height = 6, .paletteNum = 6, .baseBlock = 175,
    },
    [WIN_STATS_RIGHT] = {
        .bg = 0, .tilemapLeft = 22, .tilemapTop = 7, .width = 5, .height = 6, .paletteNum = 6, .baseBlock = 211,
    },
    [WIN_STAT_VALS_LEFT] = {
        .bg = 0, .tilemapLeft = 16, .tilemapTop = 7, .width = 6, .height = 6, .paletteNum = 6, .baseBlock = 241,
    },
    [WIN_STAT_VALS_RIGHT] = {
        .bg = 0, .tilemapLeft = 27, .tilemapTop = 7, .width = 3, .height = 6, .paletteNum = 6, .baseBlock = 277,
    },
    [WIN_EXP_LABELS] = {
        .bg = 0, .tilemapLeft = 10, .tilemapTop = 14, .width = 11, .height = 4, .paletteNum = 6, .baseBlock = 295,
    },
    [WIN_EXP_VALUES] = {
        .bg = 0, .tilemapLeft = 24, .tilemapTop = 14, .width = 6, .height = 4, .paletteNum = 6, .baseBlock = 339,
    },
    DUMMY_WIN_TEMPLATE,
};

static const u8 sTextColors[][3] =
{
    {0, 1, 2}, // data
    {0, 3, 4}, // labels
    {0, 5, 6}, // selected / nature up (red) — matches summary COLOR 05
    {0, 8, 9}, // nature down (blue) — matches summary COLOR 08
};

static const u8 sText_Nature[] = _("NATURE");
static const u8 sText_Ability[] = _("ABILITY");
static const u8 sText_IvEvHold[] = _("{L_BUTTON}IV {R_BUTTON}EV");

static void CB2_InitFreeTrain(void);
static void CB2_FreeTrain(void);
static void VBlankCB_FreeTrain(void);
static void Task_FreeTrain(u8 taskId);
static void ExitFreeTrain(u8 taskId);
static void PrintAll(void);
static void BlankItemRibbonBanners(void);
static void PrintBannerLabel(u8 windowId, const u8 *text);
static void DrawPagination(void);
static void DrawMonXpBar(void);
static struct Pokemon *GetMon(void);
static u8 StatIndexFromField(u8 field);
static u16 GetMaxEvForStat(struct Pokemon *mon, u8 stat);
static void ApplyDeltaToField(s16 delta);
static void RefreshAfterEdit(void);

void ShowFreeTrainScreen(struct Pokemon *party, u8 slotId, void (*callback)(void))
{
    sFreeTrain = AllocZeroed(sizeof(*sFreeTrain));
    if (sFreeTrain == NULL)
    {
        SetMainCallback2(callback);
        return;
    }

    sFreeTrain->callback = callback;
    sFreeTrain->party = party;
    sFreeTrain->slotId = slotId;
    sFreeTrain->monSpriteId = SPRITE_NONE;
    sFreeTrain->mode = FT_MODE_STATS;
    sFreeTrain->field = FT_FIELD_NATURE;
    sFreeTrain->editing = FALSE;
    SetMainCallback2(CB2_InitFreeTrain);
}

static void VBlankCB_FreeTrain(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_FreeTrain(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static struct Pokemon *GetMon(void)
{
    return &sFreeTrain->party[sFreeTrain->slotId];
}

static u8 StatIndexFromField(u8 field)
{
    switch (field)
    {
    case FT_FIELD_HP:    return STAT_HP;
    case FT_FIELD_ATK:   return STAT_ATK;
    case FT_FIELD_DEF:   return STAT_DEF;
    case FT_FIELD_SPATK: return STAT_SPATK;
    case FT_FIELD_SPDEF: return STAT_SPDEF;
    case FT_FIELD_SPEED: return STAT_SPEED;
    default:             return STAT_HP;
    }
}

static u16 GetEvTotalExcept(struct Pokemon *mon, u8 excludeStat)
{
    u8 i;
    u16 total = 0;

    for (i = 0; i < NUM_STATS; i++)
    {
        if (i != excludeStat)
            total += GetMonData(mon, MON_DATA_HP_EV + i);
    }
    return total;
}

static u16 GetMaxEvForStat(struct Pokemon *mon, u8 stat)
{
    u16 others = GetEvTotalExcept(mon, stat);
    u16 room;

    if (others >= MAX_TOTAL_EVS)
        return 0;
    room = MAX_TOTAL_EVS - others;
    if (room > MAX_PER_STAT_EVS)
        room = MAX_PER_STAT_EVS;
    return room;
}

static void BlankItemRibbonBanners(void)
{
    // Keep STATS + EXP. baked banners; replace ITEM / RIBBON lettering only.
    FillBgTilemapBufferRect(1, 0xBD, 12, 3, 7, 1, 2);
    FillBgTilemapBufferRect(1, 0xBD, 22, 3, 7, 1, 2);
}

static void PrintBannerLabel(u8 windowId, const u8 *text)
{
    int x;
    u8 y = 4;

    FillWindowPixelBuffer(windowId, PIXEL_FILL(0));
    x = GetStringCenterAlignXOffset(FONT_SMALL, text, 56) - 10;
    if (x < 0)
        x = 0;
    AddTextPrinterParameterized3(windowId, FONT_SMALL, x, y, sTextColors[1], TEXT_SKIP_DRAW, text);
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void DrawPagination(void)
{
    // Skills page is index 1 of 4 (Info / Skills / Moves / Contest).
    u16 *tilemap = Alloc(8 * PSS_PAGE_COUNT);
    u8 i;
    u8 maxPage = PSS_PAGE_COUNT - 1;
    u8 curr = PSS_PAGE_SKILLS;

    if (tilemap == NULL)
        return;

    for (i = 0; i < PSS_PAGE_COUNT; i++)
    {
        u8 j = i * 2;

        if (i < curr)
        {
            tilemap[j + 0] = 0x46;
            tilemap[j + 1] = 0x47;
            tilemap[j + 2 * PSS_PAGE_COUNT] = 0x56;
            tilemap[j + 2 * PSS_PAGE_COUNT + 1] = 0x57;
        }
        else if (i == curr)
        {
            if (i != maxPage)
            {
                tilemap[j + 0] = 0x41;
                tilemap[j + 1] = 0x42;
                tilemap[j + 2 * PSS_PAGE_COUNT] = 0x51;
                tilemap[j + 2 * PSS_PAGE_COUNT + 1] = 0x52;
            }
            else
            {
                tilemap[j + 0] = 0x4B;
                tilemap[j + 1] = 0x4C;
                tilemap[j + 2 * PSS_PAGE_COUNT] = 0x5B;
                tilemap[j + 2 * PSS_PAGE_COUNT + 1] = 0x5C;
            }
        }
        else if (i != maxPage)
        {
            tilemap[j + 0] = 0x43;
            tilemap[j + 1] = 0x44;
            tilemap[j + 2 * PSS_PAGE_COUNT] = 0x53;
            tilemap[j + 2 * PSS_PAGE_COUNT + 1] = 0x54;
        }
        else
        {
            tilemap[j + 0] = 0x48;
            tilemap[j + 1] = 0x49;
            tilemap[j + 2 * PSS_PAGE_COUNT] = 0x58;
            tilemap[j + 2 * PSS_PAGE_COUNT + 1] = 0x59;
        }
    }
    CopyToBgTilemapBufferRect_ChangePalette(3, tilemap, 11, 0, PSS_PAGE_COUNT * 2, 2, 16);
    ScheduleBgCopyTilemapToVram(3);
    Free(tilemap);
}

static void DrawMonXpBar(void)
{
    struct Pokemon *mon = GetMon();
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u8 level = GetMonData(mon, MON_DATA_LEVEL);
    u32 exp = GetMonData(mon, MON_DATA_EXP);
    u8 growth = gSpeciesInfo[SanitizeSpeciesId(species)].growthRate;
    s64 ticks;
    u16 *dst;
    u8 i;

    if (level >= MAX_LEVEL)
    {
        ticks = 64;
    }
    else
    {
        u32 curStart = gExperienceTables[growth][level];
        u32 nextStart = gExperienceTables[growth][level + 1];
        u32 span = nextStart - curStart;
        u32 into = exp - curStart;

        if (span == 0)
            ticks = 64;
        else
        {
            ticks = (s64)into * 64 / span;
            if (ticks == 0 && into != 0)
                ticks = 1;
        }
    }

    dst = &sFreeTrain->skillsTilemap[0x255];
    for (i = 0; i < 8; i++)
    {
        if (ticks > 7)
            dst[i] = 0x206A;
        else
            dst[i] = 0x2062 + (ticks % 8);
        ticks -= 8;
        if (ticks < 0)
            ticks = 0;
    }
}

static void PrintPrompt(void)
{
    int x;

    FillWindowPixelBuffer(WIN_PROMPT, PIXEL_FILL(0));
    // Match summary L/R IV EV nudge (~15px left via align width 63).
    x = GetStringRightAlignXOffset(FONT_NORMAL, sText_IvEvHold, 63);
    AddTextPrinterParameterized3(WIN_PROMPT, FONT_NORMAL, x, 1, sTextColors[0], TEXT_SKIP_DRAW, sText_IvEvHold);
    PutWindowTilemap(WIN_PROMPT);
    CopyWindowToVram(WIN_PROMPT, COPYWIN_FULL);
}

static const u8 *ColorForField(u8 field)
{
    if (sFreeTrain->field == field)
        return sTextColors[2];
    return sTextColors[0];
}

// Summary-style red/blue for nature-affected calculated stats.
static const u8 *ColorForStatValue(u8 field)
{
    u8 nature;
    enum Stat stat;

    if (sFreeTrain->mode != FT_MODE_STATS || field == FT_FIELD_HP)
        return ColorForField(field);

    nature = GetMonData(GetMon(), MON_DATA_HIDDEN_NATURE);
    if (gNaturesInfo[nature].statUp == gNaturesInfo[nature].statDown)
        return ColorForField(field);

    stat = StatIndexFromField(field);
    if (stat == gNaturesInfo[nature].statUp)
        return sTextColors[2]; // red
    if (stat == gNaturesInfo[nature].statDown)
        return sTextColors[3]; // blue
    return ColorForField(field);
}

static void PrintNatureAbilityValues(void)
{
    struct Pokemon *mon = GetMon();
    u8 nature = GetMonData(mon, MON_DATA_HIDDEN_NATURE);
    u8 abilityNum = GetMonData(mon, MON_DATA_ABILITY_NUM);
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    enum Ability ability = GetSpeciesAbility(species, abilityNum);
    const u8 *color;
    int x;

    PrintBannerLabel(WIN_BANNER_NATURE, sText_Nature);
    PrintBannerLabel(WIN_BANNER_ABILITY, sText_Ability);

    FillWindowPixelBuffer(WIN_NATURE_VALUE, PIXEL_FILL(0));
    color = ColorForField(FT_FIELD_NATURE);
    x = GetStringCenterAlignXOffset(FONT_NORMAL, gNaturesInfo[nature].name, 80);
    AddTextPrinterParameterized3(WIN_NATURE_VALUE, FONT_NORMAL, x, 1, color, TEXT_SKIP_DRAW, gNaturesInfo[nature].name);
    PutWindowTilemap(WIN_NATURE_VALUE);
    CopyWindowToVram(WIN_NATURE_VALUE, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_ABILITY_VALUE, PIXEL_FILL(0));
    color = ColorForField(FT_FIELD_ABILITY);
    x = GetStringCenterAlignXOffset(FONT_SMALL, gAbilitiesInfo[ability].name, 80);
    AddTextPrinterParameterized3(WIN_ABILITY_VALUE, FONT_SMALL, x, 1, color, TEXT_SKIP_DRAW, gAbilitiesInfo[ability].name);
    PutWindowTilemap(WIN_ABILITY_VALUE);
    CopyWindowToVram(WIN_ABILITY_VALUE, COPYWIN_FULL);
}

static void FormatStatValue(u8 *dst, u8 field)
{
    struct Pokemon *mon = GetMon();
    u8 stat = StatIndexFromField(field);
    u8 temp[16];

    if (sFreeTrain->mode == FT_MODE_IVS)
    {
        ConvertIntToDecimalStringN(temp, GetMonData(mon, MON_DATA_HP_IV + stat), STR_CONV_MODE_RIGHT_ALIGN, 2);
        StringCopy(dst, temp);
    }
    else if (sFreeTrain->mode == FT_MODE_EVS)
    {
        ConvertIntToDecimalStringN(temp, GetMonData(mon, MON_DATA_HP_EV + stat), STR_CONV_MODE_RIGHT_ALIGN, 3);
        StringCopy(dst, temp);
    }
    else if (field == FT_FIELD_HP)
    {
        ConvertIntToDecimalStringN(temp, GetMonData(mon, MON_DATA_HP), STR_CONV_MODE_RIGHT_ALIGN, 3);
        StringCopy(dst, temp);
        StringAppend(dst, gText_Slash);
        ConvertIntToDecimalStringN(temp, GetMonData(mon, MON_DATA_MAX_HP), STR_CONV_MODE_LEFT_ALIGN, 3);
        StringAppend(dst, temp);
    }
    else
    {
        u16 value;
        switch (field)
        {
        case FT_FIELD_ATK:   value = GetMonData(mon, MON_DATA_ATK); break;
        case FT_FIELD_DEF:   value = GetMonData(mon, MON_DATA_DEF); break;
        case FT_FIELD_SPATK: value = GetMonData(mon, MON_DATA_SPATK); break;
        case FT_FIELD_SPDEF: value = GetMonData(mon, MON_DATA_SPDEF); break;
        case FT_FIELD_SPEED: value = GetMonData(mon, MON_DATA_SPEED); break;
        default:             value = 0; break;
        }
        ConvertIntToDecimalStringN(dst, value, STR_CONV_MODE_RIGHT_ALIGN, 3);
    }
}

static void PrintStatColumns(void)
{
    int x;
    u8 valueBuf[24];
    const u8 *color;
    u8 rowY[3] = {1, 17, 33};
    u8 leftFields[3] = {FT_FIELD_HP, FT_FIELD_ATK, FT_FIELD_DEF};
    u8 rightFields[3] = {FT_FIELD_SPATK, FT_FIELD_SPDEF, FT_FIELD_SPEED};
    const u8 *leftLabels[3] = {gText_HP4, gText_Attack3, gText_Defense3};
    const u8 *rightLabels[3] = {gText_SpAtk4, gText_SpDef4, gText_Speed2};
    u8 i;

    FillWindowPixelBuffer(WIN_STATS_LEFT, PIXEL_FILL(0));
    for (i = 0; i < 3; i++)
    {
        x = 6 + GetStringCenterAlignXOffset(FONT_NORMAL, leftLabels[i], 42);
        AddTextPrinterParameterized3(WIN_STATS_LEFT, FONT_NORMAL, x, rowY[i], sTextColors[1], TEXT_SKIP_DRAW, leftLabels[i]);
    }
    PutWindowTilemap(WIN_STATS_LEFT);
    CopyWindowToVram(WIN_STATS_LEFT, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_STATS_RIGHT, PIXEL_FILL(0));
    for (i = 0; i < 3; i++)
    {
        x = 2 + GetStringCenterAlignXOffset(FONT_NORMAL, rightLabels[i], 36);
        AddTextPrinterParameterized3(WIN_STATS_RIGHT, FONT_NORMAL, x, rowY[i], sTextColors[1], TEXT_SKIP_DRAW, rightLabels[i]);
    }
    PutWindowTilemap(WIN_STATS_RIGHT);
    CopyWindowToVram(WIN_STATS_RIGHT, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_STAT_VALS_LEFT, PIXEL_FILL(0));
    for (i = 0; i < 3; i++)
    {
        FormatStatValue(valueBuf, leftFields[i]);
        color = ColorForStatValue(leftFields[i]);
        x = GetStringCenterAlignXOffset(FONT_NORMAL, valueBuf, 48);
        AddTextPrinterParameterized3(WIN_STAT_VALS_LEFT, FONT_NORMAL, x, rowY[i], color, TEXT_SKIP_DRAW, valueBuf);
    }
    PutWindowTilemap(WIN_STAT_VALS_LEFT);
    CopyWindowToVram(WIN_STAT_VALS_LEFT, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_STAT_VALS_RIGHT, PIXEL_FILL(0));
    for (i = 0; i < 3; i++)
    {
        FormatStatValue(valueBuf, rightFields[i]);
        color = ColorForStatValue(rightFields[i]);
        x = GetStringCenterAlignXOffset(FONT_NORMAL, valueBuf, 24);
        AddTextPrinterParameterized3(WIN_STAT_VALS_RIGHT, FONT_NORMAL, x, rowY[i], color, TEXT_SKIP_DRAW, valueBuf);
    }
    PutWindowTilemap(WIN_STAT_VALS_RIGHT);
    CopyWindowToVram(WIN_STAT_VALS_RIGHT, COPYWIN_FULL);
}

static void PrintExpBlock(void)
{
    struct Pokemon *mon = GetMon();
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u8 level = GetMonData(mon, MON_DATA_LEVEL);
    u32 exp = GetMonData(mon, MON_DATA_EXP);
    u8 growth = gSpeciesInfo[SanitizeSpeciesId(species)].growthRate;
    u32 next;
    u8 buffer[16];
    int x;

    FillWindowPixelBuffer(WIN_EXP_LABELS, PIXEL_FILL(0));
    AddTextPrinterParameterized3(WIN_EXP_LABELS, FONT_NORMAL, 6, 1, sTextColors[1], TEXT_SKIP_DRAW, gText_ExpPoints);
    AddTextPrinterParameterized3(WIN_EXP_LABELS, FONT_NORMAL, 6, 17, sTextColors[1], TEXT_SKIP_DRAW, gText_NextLv);
    PutWindowTilemap(WIN_EXP_LABELS);
    CopyWindowToVram(WIN_EXP_LABELS, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_EXP_VALUES, PIXEL_FILL(0));
    ConvertIntToDecimalStringN(buffer, exp, STR_CONV_MODE_RIGHT_ALIGN, 7);
    x = GetStringRightAlignXOffset(FONT_NORMAL, buffer, 42) + 2;
    AddTextPrinterParameterized3(WIN_EXP_VALUES, FONT_NORMAL, x, 1, sTextColors[0], TEXT_SKIP_DRAW, buffer);

    if (level < MAX_LEVEL)
        next = gExperienceTables[growth][level + 1] - exp;
    else
        next = 0;
    ConvertIntToDecimalStringN(buffer, next, STR_CONV_MODE_RIGHT_ALIGN, 6);
    x = GetStringRightAlignXOffset(FONT_NORMAL, buffer, 42) + 2;
    AddTextPrinterParameterized3(WIN_EXP_VALUES, FONT_NORMAL, x, 17, sTextColors[0], TEXT_SKIP_DRAW, buffer);
    PutWindowTilemap(WIN_EXP_VALUES);
    CopyWindowToVram(WIN_EXP_VALUES, COPYWIN_FULL);
}

static void PrintLeftPanel(void)
{
    struct Pokemon *mon = GetMon();
    u8 buffer[32];
    u8 *txtPtr;
    u8 level = GetMonData(mon, MON_DATA_LEVEL);

    GetMonData(mon, MON_DATA_NICKNAME, buffer);
    FillWindowPixelBuffer(WIN_NICKNAME, PIXEL_FILL(0));
    AddTextPrinterParameterized3(WIN_NICKNAME, FONT_NORMAL, 0, 1, sTextColors[1], TEXT_SKIP_DRAW, buffer);
    PutWindowTilemap(WIN_NICKNAME);
    CopyWindowToVram(WIN_NICKNAME, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_SPECIES, PIXEL_FILL(0));
    buffer[0] = CHAR_SLASH;
    StringCopy(&buffer[1], GetSpeciesName(GetMonData(mon, MON_DATA_SPECIES)));
    AddTextPrinterParameterized3(WIN_SPECIES, FONT_NORMAL, 0, 1, sTextColors[1], TEXT_SKIP_DRAW, buffer);

    txtPtr = StringCopy(buffer, gText_LevelSymbol);
    ConvertIntToDecimalStringN(txtPtr, level, STR_CONV_MODE_LEFT_ALIGN, 3);
    AddTextPrinterParameterized3(WIN_SPECIES, FONT_NORMAL, 0, 17, sTextColors[1], TEXT_SKIP_DRAW, buffer);
    PutWindowTilemap(WIN_SPECIES);
    CopyWindowToVram(WIN_SPECIES, COPYWIN_FULL);
}

static void PrintAll(void)
{
    FillWindowPixelBuffer(WIN_TITLE, PIXEL_FILL(0));
    AddTextPrinterParameterized3(WIN_TITLE, FONT_NORMAL, 2, 1, sTextColors[1], TEXT_SKIP_DRAW, gText_PkmnSkills);
    PutWindowTilemap(WIN_TITLE);
    CopyWindowToVram(WIN_TITLE, COPYWIN_FULL);

    PrintPrompt();
    PrintLeftPanel();
    PrintNatureAbilityValues();
    PrintStatColumns();
    PrintExpBlock();
    DrawMonXpBar();
    ScheduleBgCopyTilemapToVram(1);
}

static void RefreshAfterEdit(void)
{
    CalculateMonStats(GetMon());
    PrintNatureAbilityValues();
    PrintStatColumns();
    PrintLeftPanel();
    DrawMonXpBar();
    ScheduleBgCopyTilemapToVram(1);
}

static s8 NextAbilitySlot(enum Species species, u8 current, s8 dir)
{
    s8 slot = current;
    u8 tries = NUM_ABILITY_SLOTS;

    do
    {
        slot += dir;
        if (slot < 0)
            slot = NUM_ABILITY_SLOTS - 1;
        if (slot >= NUM_ABILITY_SLOTS)
            slot = 0;
        if (GetSpeciesAbility(species, slot) != ABILITY_NONE)
            return slot;
    } while (--tries);

    return current;
}

static void ApplyDeltaToField(s16 delta)
{
    struct Pokemon *mon = GetMon();
    u8 field = sFreeTrain->field;

    if (field == FT_FIELD_NATURE)
    {
        s16 nature = GetMonData(mon, MON_DATA_HIDDEN_NATURE);
        nature += delta;
        while (nature < 0)
            nature += NUM_NATURES;
        nature %= NUM_NATURES;
        SetMonData(mon, MON_DATA_HIDDEN_NATURE, &nature);
    }
    else if (field == FT_FIELD_ABILITY)
    {
        enum Species species = GetMonData(mon, MON_DATA_SPECIES);
        u8 abilityNum = GetMonData(mon, MON_DATA_ABILITY_NUM);
        s8 step = (delta < 0) ? -1 : 1;
        u8 steps = (delta < 0) ? -delta : delta;
        u8 i;

        // ±10 on ability still advances one legal slot per unit.
        for (i = 0; i < steps; i++)
            abilityNum = NextAbilitySlot(species, abilityNum, step);
        SetMonData(mon, MON_DATA_ABILITY_NUM, &abilityNum);
    }
    else
    {
        u8 stat = StatIndexFromField(field);

        if (sFreeTrain->mode == FT_MODE_IVS)
        {
            s16 value = GetMonData(mon, MON_DATA_HP_IV + stat);
            value += delta;
            if (value < 0)
                value = MAX_PER_STAT_IVS;
            else if (value > MAX_PER_STAT_IVS)
                value = 0;
            SetMonData(mon, MON_DATA_HP_IV + stat, &value);
        }
        else if (sFreeTrain->mode == FT_MODE_EVS)
        {
            s16 value = GetMonData(mon, MON_DATA_HP_EV + stat);
            u16 maxLegal = GetMaxEvForStat(mon, stat);

            value += delta;
            if (value < 0)
                value = maxLegal;
            else if (value > maxLegal)
                value = 0;
            SetMonData(mon, MON_DATA_HP_EV + stat, &value);
        }
    }

    RefreshAfterEdit();
}

static void SetStickyMode(u8 newMode)
{
    if (sFreeTrain->mode == newMode)
        return;
    sFreeTrain->mode = newMode;
    if (sFreeTrain->editing
     && sFreeTrain->field >= FT_FIELD_HP
     && newMode == FT_MODE_STATS)
    {
        // Can't keep editing a calculated-stat row in STATS mode.
        sFreeTrain->editing = FALSE;
    }
    PlaySE(SE_SELECT);
    PrintStatColumns();
}

static void HandleLButton(void)
{
    if (sFreeTrain->mode == FT_MODE_IVS)
        SetStickyMode(FT_MODE_STATS);
    else
        SetStickyMode(FT_MODE_IVS);
}

static void HandleRButton(void)
{
    if (sFreeTrain->mode == FT_MODE_EVS)
        SetStickyMode(FT_MODE_STATS);
    else
        SetStickyMode(FT_MODE_EVS);
}

static void MoveFieldCursor(s8 delta)
{
    s8 next = (s8)sFreeTrain->field + delta;

    if (next < 0)
        next = FT_FIELD_COUNT - 1;
    if (next >= FT_FIELD_COUNT)
        next = 0;
    sFreeTrain->field = next;
    PlaySE(SE_SELECT);
    PrintNatureAbilityValues();
    PrintStatColumns();
}

static void TryEnterEdit(void)
{
    if (sFreeTrain->field >= FT_FIELD_HP && sFreeTrain->mode == FT_MODE_STATS)
    {
        PlaySE(SE_FAILURE);
        return;
    }
    if (sFreeTrain->field == FT_FIELD_NATURE)
    {
        // Nature preview needs calculated stats + red/blue, not IV/EV columns.
        sFreeTrain->savedNature = GetMonData(GetMon(), MON_DATA_HIDDEN_NATURE);
        sFreeTrain->mode = FT_MODE_STATS;
    }
    sFreeTrain->editing = TRUE;
    PlaySE(SE_SELECT);
    PrintNatureAbilityValues();
    PrintStatColumns();
}

static void ExitEdit(void)
{
    sFreeTrain->editing = FALSE;
    PlaySE(SE_SELECT);
    PrintNatureAbilityValues();
    PrintStatColumns();
}

// Nature changes are previewed (stats + red/blue) until A confirms; B restores.
static void ConfirmEdit(void)
{
    ExitEdit();
}

static void CancelEdit(void)
{
    if (sFreeTrain->field == FT_FIELD_NATURE)
    {
        struct Pokemon *mon = GetMon();
        SetMonData(mon, MON_DATA_HIDDEN_NATURE, &sFreeTrain->savedNature);
        sFreeTrain->editing = FALSE;
        PlaySE(SE_SELECT);
        RefreshAfterEdit();
        return;
    }
    ExitEdit();
}

static void CB2_InitFreeTrain(void)
{
    u8 i;
    struct Pokemon *mon;

    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        ResetVramOamAndBgCntRegs();
        ClearScheduledBgCopiesToVram();
        ScanlineEffect_Stop();
        ResetPaletteFade();
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetTasks();
        gMain.state++;
        break;
    case 1:
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        sFreeTrain->skillsTilemap = AllocZeroed(BG_SCREEN_SIZE);
        sFreeTrain->infoTilemap = AllocZeroed(BG_SCREEN_SIZE);
        SetBgTilemapBuffer(1, sFreeTrain->skillsTilemap);
        SetBgTilemapBuffer(2, AllocZeroed(BG_SCREEN_SIZE));
        SetBgTilemapBuffer(3, sFreeTrain->infoTilemap);
        ResetTempTileDataBuffers();
        DecompressAndCopyTileDataToVram(1, &gSummaryScreen_Gfx, 0, 0, 0);
        gMain.state++;
        break;
    case 2:
        if (FreeTempTileDataBuffersIfPossible())
            break;
        DecompressDataWithHeaderWram(gSummaryPage_Info_Tilemap, sFreeTrain->infoTilemap);
        DecompressDataWithHeaderWram(gSummaryPage_Skills_Tilemap, sFreeTrain->skillsTilemap);
        BlankItemRibbonBanners();
        LoadPalette(gSummaryScreen_Pal, BG_PLTT_ID(0), 8 * PLTT_SIZE_4BPP);
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        for (i = 0; i < WIN_COUNT; i++)
            FillWindowPixelBuffer(i, PIXEL_FILL(0));
        gMain.state++;
        break;
    case 3:
        PrintAll();
        DrawPagination();
        CopyBgTilemapBufferToVram(1);
        CopyBgTilemapBufferToVram(3);
        gMain.state++;
        break;
    case 4:
        mon = GetMon();
        sFreeTrain->monSpriteId = CreateMonPicSprite(
            GetMonData(mon, MON_DATA_SPECIES),
            IsMonShiny(mon),
            GetMonData(mon, MON_DATA_PERSONALITY),
            TRUE,
            40, 64,
            0,
            TAG_NONE);
        if (sFreeTrain->monSpriteId < MAX_SPRITES)
            gSprites[sFreeTrain->monSpriteId].oam.priority = 1;
        gMain.state++;
        break;
    case 5:
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB_FreeTrain);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        ShowBg(1);
        ShowBg(2);
        ShowBg(3);
        sFreeTrain->taskId = CreateTask(Task_FreeTrain, 0);
        SetMainCallback2(CB2_FreeTrain);
        gMain.state = 0;
        break;
    }
}

static void ExitFreeTrain(u8 taskId)
{
    if (sFreeTrain->monSpriteId < MAX_SPRITES)
        FreeAndDestroyMonPicSprite(sFreeTrain->monSpriteId);

    FreeAllWindowBuffers();
    if (GetBgTilemapBuffer(2) != NULL)
        Free(GetBgTilemapBuffer(2));
    FREE_AND_SET_NULL(sFreeTrain->skillsTilemap);
    FREE_AND_SET_NULL(sFreeTrain->infoTilemap);

    {
        MainCallback cb = sFreeTrain->callback;
        FREE_AND_SET_NULL(sFreeTrain);
        DestroyTask(taskId);
        SetMainCallback2(cb);
    }
}

static void Task_FreeTrainFadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
        ExitFreeTrain(taskId);
}

static void Task_FreeTrain(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    // Nature preview stays on STATS; other edits still allow sticky L/R.
    if (!(sFreeTrain->editing && sFreeTrain->field == FT_FIELD_NATURE))
    {
        if (JOY_NEW(L_BUTTON))
        {
            HandleLButton();
            return;
        }
        if (JOY_NEW(R_BUTTON))
        {
            HandleRButton();
            return;
        }
    }

    if (sFreeTrain->editing)
    {
        if (JOY_NEW(A_BUTTON))
        {
            ConfirmEdit();
        }
        else if (JOY_NEW(B_BUTTON))
        {
            CancelEdit();
        }
        else if (JOY_REPEAT(DPAD_LEFT))
        {
            ApplyDeltaToField(-1);
            PlaySE(SE_SELECT);
        }
        else if (JOY_REPEAT(DPAD_RIGHT))
        {
            ApplyDeltaToField(1);
            PlaySE(SE_SELECT);
        }
        else if (JOY_REPEAT(DPAD_UP))
        {
            ApplyDeltaToField(10);
            PlaySE(SE_SELECT);
        }
        else if (JOY_REPEAT(DPAD_DOWN))
        {
            ApplyDeltaToField(-10);
            PlaySE(SE_SELECT);
        }
        return;
    }

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_FreeTrainFadeOut;
    }
    else if (JOY_NEW(A_BUTTON))
    {
        TryEnterEdit();
    }
    else if (JOY_REPEAT(DPAD_UP))
    {
        MoveFieldCursor(-1);
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        MoveFieldCursor(1);
    }
    else if (JOY_REPEAT(DPAD_LEFT))
    {
        // Nature <-> Ability horizontal convenience; stats stay in column order via up/down.
        if (sFreeTrain->field == FT_FIELD_ABILITY)
            MoveFieldCursor(-1);
        else if (sFreeTrain->field == FT_FIELD_SPATK)
            MoveFieldCursor(-3);
        else if (sFreeTrain->field == FT_FIELD_SPDEF)
            MoveFieldCursor(-3);
        else if (sFreeTrain->field == FT_FIELD_SPEED)
            MoveFieldCursor(-3);
    }
    else if (JOY_REPEAT(DPAD_RIGHT))
    {
        if (sFreeTrain->field == FT_FIELD_NATURE)
            MoveFieldCursor(1);
        else if (sFreeTrain->field == FT_FIELD_HP)
            MoveFieldCursor(3);
        else if (sFreeTrain->field == FT_FIELD_ATK)
            MoveFieldCursor(3);
        else if (sFreeTrain->field == FT_FIELD_DEF)
            MoveFieldCursor(3);
    }
}
