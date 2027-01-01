#include "global.h"
#include "player_skills_screen.h"
#include "player_level.h"
#include "level_scale.h"
#include "bg.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "international_string_util.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "palette.h"
#include "pokedex.h"
#include "pokemon.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "trainer_pokemon_sprites.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// - UUUU9 - Player Skills: summary Info frame (BG3) + Skills panel (BG1).
// One screen only; header page dots are cleared.

enum
{
    WIN_TITLE,
    WIN_PROMPT,
    WIN_NICKNAME,
    WIN_SPECIES,
    WIN_BANNER_POKEDEX,
    WIN_BANNER_XPRATE,
    WIN_BANNER_UNLOCKS,
    WIN_DEX_VALUE,
    WIN_XPRATE_VALUE,
    WIN_STATS_LEFT,
    WIN_STATS_RIGHT,
    WIN_UNLOCK_VALS_LEFT,
    WIN_UNLOCK_VALS_RIGHT,
    WIN_EXP_LABELS,
    WIN_EXP_VALUES,
    WIN_COUNT,
};

static EWRAM_DATA struct {
    MainCallback callback;
    u16 *skillsTilemap; // BG1 — right panel (transparent left)
    u16 *infoTilemap;   // BG3 — green portrait frame + purple header
    u8 trainerSpriteId;
    u8 taskId;
} *sPlayerSkills = NULL;

static const struct BgTemplate sBgTemplates[] =
{
    { .bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0 },
    { .bg = 1, .charBaseIndex = 2, .mapBaseIndex = 27, .screenSize = 0, .paletteMode = 0, .priority = 1, .baseTile = 0 },
    { .bg = 2, .charBaseIndex = 2, .mapBaseIndex = 25, .screenSize = 0, .paletteMode = 0, .priority = 2, .baseTile = 0 },
    { .bg = 3, .charBaseIndex = 2, .mapBaseIndex = 29, .screenSize = 0, .paletteMode = 0, .priority = 3, .baseTile = 0 },
};

// Banner overlays use summary palette 2 (yellow pill colors).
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
    // Height 2 starting one row above the yellow pills; palette 6 matches sheet label contrast.
    [WIN_BANNER_POKEDEX] = {
        .bg = 0, .tilemapLeft = 12, .tilemapTop = 2, .width = 7, .height = 2, .paletteNum = 6, .baseBlock = 93,
    },
    [WIN_BANNER_XPRATE] = {
        .bg = 0, .tilemapLeft = 22, .tilemapTop = 2, .width = 7, .height = 2, .paletteNum = 6, .baseBlock = 107,
    },
    [WIN_BANNER_UNLOCKS] = {
        .bg = 0, .tilemapLeft = 12, .tilemapTop = 5, .width = 7, .height = 2, .paletteNum = 6, .baseBlock = 121,
    },
    [WIN_DEX_VALUE] = {
        .bg = 0, .tilemapLeft = 10, .tilemapTop = 4, .width = 10, .height = 2, .paletteNum = 6, .baseBlock = 135,
    },
    [WIN_XPRATE_VALUE] = {
        .bg = 0, .tilemapLeft = 20, .tilemapTop = 4, .width = 10, .height = 2, .paletteNum = 6, .baseBlock = 155,
    },
    [WIN_STATS_LEFT] = {
        .bg = 0, .tilemapLeft = 10, .tilemapTop = 7, .width = 6, .height = 6, .paletteNum = 6, .baseBlock = 175,
    },
    [WIN_STATS_RIGHT] = {
        .bg = 0, .tilemapLeft = 22, .tilemapTop = 7, .width = 5, .height = 6, .paletteNum = 6, .baseBlock = 211,
    },
    // Unlock values — same slots as summary HP/Atk value columns.
    [WIN_UNLOCK_VALS_LEFT] = {
        .bg = 0, .tilemapLeft = 16, .tilemapTop = 7, .width = 6, .height = 6, .paletteNum = 6, .baseBlock = 241,
    },
    [WIN_UNLOCK_VALS_RIGHT] = {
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
    {0, 1, 2}, // transparent, dark, white (data)
    {0, 3, 4}, // title / labels on green
};

static const u8 sText_PlayerSkills[] = _("PLAYER SKILLS");
static const u8 sText_Cancel[] = _("CANCEL");
static const u8 sText_Pokedex[] = _("POKEDEX");
static const u8 sText_XpRate[] = _("XP RATE");
static const u8 sText_Unlocks[] = _("UNLOCKS");
static const u8 sText_Income[] = _("INCOME");
static const u8 sText_TmTier[] = _("TM TIER");
static const u8 sText_Evolve[] = _("EVOLVE");
static const u8 sText_ObeyLvl[] = _("OBEY LvL");
static const u8 sText_Luck[] = _("LUCK");
static const u8 sText_Catch[] = _("CATCH");
static const u8 sText_Friend[] = _("FRIEND");
static const u8 sText_Dashes[] = _("----");
static const u8 sText_Percent[] = _("%");
static const u8 sText_RateClassic[] = _("CLASSIC");
static const u8 sText_RateFast[] = _("FAST");
static const u8 sText_RateNormal[] = _("NORMAL");
static const u8 sText_RateComplete[] = _("COMPLETE");

static void CB2_InitPlayerSkills(void);
static void CB2_PlayerSkills(void);
static void VBlankCB_PlayerSkills(void);
static void Task_PlayerSkills(u8 taskId);
static void ExitPlayerSkills(u8 taskId);
static void DrawPlayerXpBar(void);
static void HideHeaderPageDots(void);
static void PrintPlayerSkillsText(void);
static void PrintPage0Content(void);
static void BlankBakedBannerLetters(void);
static void PrintBannerLabel(u8 windowId, const u8 *text);

void ShowPlayerSkillsScreen(void (*callback)(void))
{
    if (!IsPlayerLevelSystemActive())
    {
        SetMainCallback2(callback);
        return;
    }

    sPlayerSkills = AllocZeroed(sizeof(*sPlayerSkills));
    if (sPlayerSkills == NULL)
    {
        SetMainCallback2(callback);
        return;
    }

    sPlayerSkills->callback = callback;
    sPlayerSkills->trainerSpriteId = SPRITE_NONE;
    SetMainCallback2(CB2_InitPlayerSkills);
}

static void VBlankCB_PlayerSkills(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_PlayerSkills(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void HideHeaderPageDots(void)
{
    // page_info bakes the summary page dots into the purple header.
    // 0x40 / 0x50 are the plain header tiles on either side of that slot.
    FillBgTilemapBufferRect(3, 0x40, 11, 0, 8, 1, 4);
    FillBgTilemapBufferRect(3, 0x50, 11, 1, 8, 1, 4);
}

static void CB2_InitPlayerSkills(void)
{
    u8 i;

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
        sPlayerSkills->skillsTilemap = AllocZeroed(BG_SCREEN_SIZE);
        sPlayerSkills->infoTilemap = AllocZeroed(BG_SCREEN_SIZE);
        SetBgTilemapBuffer(1, sPlayerSkills->skillsTilemap);
        SetBgTilemapBuffer(2, AllocZeroed(BG_SCREEN_SIZE));
        SetBgTilemapBuffer(3, sPlayerSkills->infoTilemap);
        ResetTempTileDataBuffers();
        DecompressAndCopyTileDataToVram(1, &gPlayerSkills_Gfx, 0, 0, 0);
        gMain.state++;
        break;
    case 2:
        if (FreeTempTileDataBuffersIfPossible())
            break;
        // Info = purple header + green portrait frame; Skills = right panel only.
        DecompressDataWithHeaderWram(gSummaryPage_Info_Tilemap, sPlayerSkills->infoTilemap);
        DecompressDataWithHeaderWram(gSummaryPage_Skills_Tilemap, sPlayerSkills->skillsTilemap);
        HideHeaderPageDots();
        BlankBakedBannerLetters();
        LoadPalette(gSummaryScreen_Pal, BG_PLTT_ID(0), 8 * PLTT_SIZE_4BPP);
        LoadPalette(gPlayerSkills_Pal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        for (i = 0; i < WIN_COUNT; i++)
            FillWindowPixelBuffer(i, PIXEL_FILL(0));
        gMain.state++;
        break;
    case 3:
        PrintPlayerSkillsText();
        DrawPlayerXpBar();
        CopyBgTilemapBufferToVram(1);
        CopyBgTilemapBufferToVram(3);
        gMain.state++;
        break;
    case 4:
        // Same coords as summary mon sprite (sits in the green portrait box).
        sPlayerSkills->trainerSpriteId = CreateTrainerPicSprite(
            PlayerGenderToFrontTrainerPicId(gSaveBlock2Ptr->playerGender),
            TRUE, 40, 64, 0, TAG_NONE);
        if (sPlayerSkills->trainerSpriteId < MAX_SPRITES)
            gSprites[sPlayerSkills->trainerSpriteId].oam.priority = 1;
        gMain.state++;
        break;
    case 5:
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB_PlayerSkills);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        ShowBg(1);
        ShowBg(2);
        ShowBg(3);
        sPlayerSkills->taskId = CreateTask(Task_PlayerSkills, 0);
        SetMainCallback2(CB2_PlayerSkills);
        gMain.state = 0;
        break;
    }
}

static void BlankBakedBannerLetters(void)
{
    // Solid yellow tile from the summary sheet (no letters). Leaves stock EXP. banner alone.
    FillBgTilemapBufferRect(1, 0xBD, 12, 3, 7, 1, 2); // ITEM → blank yellow
    FillBgTilemapBufferRect(1, 0xBD, 22, 3, 7, 1, 2); // RIBBON → blank yellow
    FillBgTilemapBufferRect(1, 0xBD, 12, 6, 7, 1, 2); // STATS → blank yellow
}

static void PrintBannerLabel(u8 windowId, const u8 *text)
{
    int x;
    // POKEDEX / XP RATE at y=4; UNLOCKS +2px down from prior (y=2 → y=4).
    u8 y = 4;

    FillWindowPixelBuffer(windowId, PIXEL_FILL(0)); // transparent overlay
    x = GetStringCenterAlignXOffset(FONT_SMALL, text, 56) - 10; // ~10px left
    if (x < 0)
        x = 0;
    // Same contrast as EXP. POINTS / CATCH labels (pal 6, colors 3/4).
    AddTextPrinterParameterized3(windowId, FONT_SMALL, x, y, sTextColors[1], TEXT_SKIP_DRAW, text);
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static const u8 *GetXpRateName(void)
{
    switch (gSaveBlock2Ptr->playerLevelMode)
    {
    case OPTIONS_PLAYER_LEVEL_CLASSIC:
        return sText_RateClassic;
    case OPTIONS_PLAYER_LEVEL_FAST:
        return sText_RateFast;
    case OPTIONS_PLAYER_LEVEL_COMPLETE:
        return sText_RateComplete;
    case OPTIONS_PLAYER_LEVEL_NORMAL:
    default:
        return sText_RateNormal;
    }
}

static void PrintCenteredValue(u8 windowId, const u8 *text, u8 fontId, u8 widthPx, u8 y)
{
    int x = GetStringCenterAlignXOffset(fontId, text, widthPx);
    AddTextPrinterParameterized3(windowId, fontId, x, y, sTextColors[0], TEXT_SKIP_DRAW, text);
}

static void PrintPage0Content(void)
{
    u8 buffer[32];
    int x;
    u16 totalXp = GetPlayerXp();
    u16 toNext;
    u16 dexCount = GetNationalPokedexCount(FLAG_GET_CAUGHT);
    const u8 *rateName;
    const u8 *unlockName;

    PrintBannerLabel(WIN_BANNER_POKEDEX, sText_Pokedex);
    PrintBannerLabel(WIN_BANNER_XPRATE, sText_XpRate);
    PrintBannerLabel(WIN_BANNER_UNLOCKS, sText_Unlocks);

    // National caught count — centered in the cream ITEM box.
    FillWindowPixelBuffer(WIN_DEX_VALUE, PIXEL_FILL(0));
    ConvertIntToDecimalStringN(buffer, dexCount, STR_CONV_MODE_LEFT_ALIGN, 4);
    PrintCenteredValue(WIN_DEX_VALUE, buffer, FONT_NORMAL, 80, 1);
    PutWindowTilemap(WIN_DEX_VALUE);
    CopyWindowToVram(WIN_DEX_VALUE, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_XPRATE_VALUE, PIXEL_FILL(0));
    rateName = GetXpRateName();
    PrintCenteredValue(WIN_XPRATE_VALUE, rateName, FONT_NORMAL, 80, 1);
    PutWindowTilemap(WIN_XPRATE_VALUE);
    CopyWindowToVram(WIN_XPRATE_VALUE, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_STATS_LEFT, PIXEL_FILL(0));
    x = 6 + GetStringCenterAlignXOffset(FONT_SMALL, sText_Income, 42);
    AddTextPrinterParameterized3(WIN_STATS_LEFT, FONT_SMALL, x, 0, sTextColors[1], TEXT_SKIP_DRAW, sText_Income);
    x = 6 + GetStringCenterAlignXOffset(FONT_SMALL, sText_TmTier, 42);
    AddTextPrinterParameterized3(WIN_STATS_LEFT, FONT_SMALL, x, 12, sTextColors[1], TEXT_SKIP_DRAW, sText_TmTier);
    x = 6 + GetStringCenterAlignXOffset(FONT_SMALL, sText_Evolve, 42);
    AddTextPrinterParameterized3(WIN_STATS_LEFT, FONT_SMALL, x, 24, sTextColors[1], TEXT_SKIP_DRAW, sText_Evolve);
    x = 6 + GetStringCenterAlignXOffset(FONT_SMALL, sText_ObeyLvl, 42);
    AddTextPrinterParameterized3(WIN_STATS_LEFT, FONT_SMALL, x, 36, sTextColors[1], TEXT_SKIP_DRAW, sText_ObeyLvl);
    PutWindowTilemap(WIN_STATS_LEFT);
    CopyWindowToVram(WIN_STATS_LEFT, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_STATS_RIGHT, PIXEL_FILL(0));
    x = 2 + GetStringCenterAlignXOffset(FONT_SMALL, sText_Luck, 36);
    AddTextPrinterParameterized3(WIN_STATS_RIGHT, FONT_SMALL, x, 1, sTextColors[1], TEXT_SKIP_DRAW, sText_Luck);
    x = 2 + GetStringCenterAlignXOffset(FONT_SMALL, sText_Catch, 36);
    AddTextPrinterParameterized3(WIN_STATS_RIGHT, FONT_SMALL, x, 17, sTextColors[1], TEXT_SKIP_DRAW, sText_Catch);
    x = 2 + GetStringCenterAlignXOffset(FONT_SMALL, sText_Friend, 36);
    AddTextPrinterParameterized3(WIN_STATS_RIGHT, FONT_SMALL, x, 33, sTextColors[1], TEXT_SKIP_DRAW, sText_Friend);
    PutWindowTilemap(WIN_STATS_RIGHT);
    CopyWindowToVram(WIN_STATS_RIGHT, COPYWIN_FULL);

    // Income / TM tier / evolve drop / obedience level, then luck / catch / friend.
    FillWindowPixelBuffer(WIN_UNLOCK_VALS_LEFT, PIXEL_FILL(0));
    buffer[0] = CHAR_PLUS;
    ConvertIntToDecimalStringN(buffer + 1, GetPlayerIncomeBonusPct(), STR_CONV_MODE_LEFT_ALIGN, 2);
    StringAppend(buffer, sText_Percent);
    PrintCenteredValue(WIN_UNLOCK_VALS_LEFT, buffer, FONT_SMALL, 48, 0);
    if (GetPlayerTmTier() == 0)
        unlockName = sText_Dashes;
    else
    {
        ConvertIntToDecimalStringN(buffer, GetPlayerTmTier(), STR_CONV_MODE_LEFT_ALIGN, 2);
        unlockName = buffer;
    }
    PrintCenteredValue(WIN_UNLOCK_VALS_LEFT, unlockName, FONT_SMALL, 48, 12);
    if (GetPlayerEvolutionLevelReduction() == 0)
        unlockName = sText_Dashes;
    else
    {
        buffer[0] = CHAR_HYPHEN;
        ConvertIntToDecimalStringN(buffer + 1, GetPlayerEvolutionLevelReduction(), STR_CONV_MODE_LEFT_ALIGN, 2);
        unlockName = buffer;
    }
    PrintCenteredValue(WIN_UNLOCK_VALS_LEFT, unlockName, FONT_SMALL, 48, 24);
    ConvertIntToDecimalStringN(buffer, GetObedienceLevel(), STR_CONV_MODE_LEFT_ALIGN, 3);
    PrintCenteredValue(WIN_UNLOCK_VALS_LEFT, buffer, FONT_SMALL, 48, 36);
    PutWindowTilemap(WIN_UNLOCK_VALS_LEFT);
    CopyWindowToVram(WIN_UNLOCK_VALS_LEFT, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_UNLOCK_VALS_RIGHT, PIXEL_FILL(0));
    buffer[0] = CHAR_PLUS;
    ConvertIntToDecimalStringN(buffer + 1, GetPlayerLuckBonus(), STR_CONV_MODE_LEFT_ALIGN, 2);
    PrintCenteredValue(WIN_UNLOCK_VALS_RIGHT, buffer, FONT_SMALL, 24, 1);
    unlockName = GetPlayerUnlockCatchPctName();
    PrintCenteredValue(WIN_UNLOCK_VALS_RIGHT, unlockName, FONT_SMALL, 24, 17);
    unlockName = GetPlayerUnlockFriendName();
    PrintCenteredValue(WIN_UNLOCK_VALS_RIGHT, unlockName, FONT_SMALL, 24, 33);
    PutWindowTilemap(WIN_UNLOCK_VALS_RIGHT);
    CopyWindowToVram(WIN_UNLOCK_VALS_RIGHT, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_EXP_LABELS, PIXEL_FILL(0));
    AddTextPrinterParameterized3(WIN_EXP_LABELS, FONT_NORMAL, 6, 1, sTextColors[1], TEXT_SKIP_DRAW, gText_ExpPoints);
    AddTextPrinterParameterized3(WIN_EXP_LABELS, FONT_NORMAL, 6, 17, sTextColors[1], TEXT_SKIP_DRAW, gText_NextLv);
    PutWindowTilemap(WIN_EXP_LABELS);
    CopyWindowToVram(WIN_EXP_LABELS, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_EXP_VALUES, PIXEL_FILL(0));
    ConvertIntToDecimalStringN(buffer, totalXp, STR_CONV_MODE_RIGHT_ALIGN, 7);
    x = GetStringRightAlignXOffset(FONT_NORMAL, buffer, 42) + 2;
    AddTextPrinterParameterized3(WIN_EXP_VALUES, FONT_NORMAL, x, 1, sTextColors[0], TEXT_SKIP_DRAW, buffer);

    toNext = GetPlayerXpRemainingToNextLevel();
    ConvertIntToDecimalStringN(buffer, toNext, STR_CONV_MODE_RIGHT_ALIGN, 6);
    x = GetStringRightAlignXOffset(FONT_NORMAL, buffer, 42) + 2;
    AddTextPrinterParameterized3(WIN_EXP_VALUES, FONT_NORMAL, x, 17, sTextColors[0], TEXT_SKIP_DRAW, buffer);
    PutWindowTilemap(WIN_EXP_VALUES);
    CopyWindowToVram(WIN_EXP_VALUES, COPYWIN_FULL);
}

static void PrintPlayerSkillsText(void)
{
    u8 buffer[32];
    u8 *txtPtr;
    int x;
    u8 level = GetEffectivePlayerLevel();

    FillWindowPixelBuffer(WIN_TITLE, PIXEL_FILL(0));
    AddTextPrinterParameterized3(WIN_TITLE, FONT_NORMAL, 2, 1, sTextColors[1], TEXT_SKIP_DRAW, sText_PlayerSkills);
    PutWindowTilemap(WIN_TITLE);
    CopyWindowToVram(WIN_TITLE, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_PROMPT, PIXEL_FILL(0));
    x = GetStringRightAlignXOffset(FONT_NORMAL, sText_Cancel, 62);
    AddTextPrinterParameterized3(WIN_PROMPT, FONT_NORMAL, x, 1, sTextColors[0], TEXT_SKIP_DRAW, sText_Cancel);
    PutWindowTilemap(WIN_PROMPT);
    CopyWindowToVram(WIN_PROMPT, COPYWIN_FULL);

    StringCopy(buffer, gSaveBlock2Ptr->playerName);
    ConvertInternationalString(buffer, LANGUAGE_ENGLISH);
    FillWindowPixelBuffer(WIN_NICKNAME, PIXEL_FILL(0));
    AddTextPrinterParameterized3(WIN_NICKNAME, FONT_NORMAL, 0, 1, sTextColors[1], TEXT_SKIP_DRAW, buffer);
    PutWindowTilemap(WIN_NICKNAME);
    CopyWindowToVram(WIN_NICKNAME, COPYWIN_FULL);

    FillWindowPixelBuffer(WIN_SPECIES, PIXEL_FILL(0));
    // IDno. — same lower-16 trainer ID the trainer card uses.
    AddTextPrinterParameterized3(WIN_SPECIES, FONT_NORMAL, 0, 1, sTextColors[1], TEXT_SKIP_DRAW, gText_IDNumber);
    ConvertIntToDecimalStringN(buffer,
        (u16)((gSaveBlock2Ptr->playerTrainerId[1] << 8) | gSaveBlock2Ptr->playerTrainerId[0]),
        STR_CONV_MODE_LEADING_ZEROS, 5);
    AddTextPrinterParameterized3(WIN_SPECIES, FONT_NORMAL, 32, 1, sTextColors[1], TEXT_SKIP_DRAW, buffer);

    txtPtr = StringCopy(buffer, gText_LevelSymbol);
    ConvertIntToDecimalStringN(txtPtr, level, STR_CONV_MODE_LEFT_ALIGN, 3);
    AddTextPrinterParameterized3(WIN_SPECIES, FONT_NORMAL, 24, 17, sTextColors[1], TEXT_SKIP_DRAW, buffer);
    PutWindowTilemap(WIN_SPECIES);
    CopyWindowToVram(WIN_SPECIES, COPYWIN_FULL);

    PrintPage0Content();
}

static void DrawPlayerXpBar(void)
{
    s64 ticks;
    u16 into = GetPlayerXpIntoLevel();
    u16 span = GetPlayerXpToNextLevel();
    u16 *dst;
    u8 i;

    if (GetPlayerLevel() >= PLAYER_LEVEL_MAX || span == 0)
    {
        ticks = 64;
    }
    else
    {
        ticks = into * 64 / span;
        if (ticks == 0 && into != 0)
            ticks = 1;
    }

    dst = &sPlayerSkills->skillsTilemap[0x255];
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

static void ExitPlayerSkills(u8 taskId)
{
    if (sPlayerSkills->trainerSpriteId < MAX_SPRITES)
        FreeAndDestroyTrainerPicSprite(sPlayerSkills->trainerSpriteId);

    FreeAllWindowBuffers();
    if (GetBgTilemapBuffer(2) != NULL)
        Free(GetBgTilemapBuffer(2));
    FREE_AND_SET_NULL(sPlayerSkills->skillsTilemap);
    FREE_AND_SET_NULL(sPlayerSkills->infoTilemap);

    {
        MainCallback cb = sPlayerSkills->callback;
        FREE_AND_SET_NULL(sPlayerSkills);
        DestroyTask(taskId);
        SetMainCallback2(cb);
    }
}

static void Task_PlayerSkillsFadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
        ExitPlayerSkills(taskId);
}

static void Task_PlayerSkills(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (JOY_NEW(B_BUTTON) || JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_PlayerSkillsFadeOut;
    }
}
