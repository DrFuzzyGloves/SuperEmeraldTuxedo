#include "global.h"
#include <string.h>
#include "new_game_survey.h"
#include "new_game.h"
  //================================================================//
 // - MMMM - Intro                                                  //
//================================================================//
// - MMMM4 - Intro - Post-name settings survey (Dive In / Set Up → hint)
#include "bg.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "line_break.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "nuzlocke.h"
#include "option_menu.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "wild_encounter.h"
#include "constants/characters.h"
#include "constants/enemy_rosters.h"
#include "constants/flags.h"
#include "constants/gameplay_data.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/vars.h"
#include "constants/wild_encounter.h"

// Runs as its own menu screen (after region select, before Birch/Oak intro).
// Layout mirrors region select: cream BG, frame borders, left choices / right desc+question.

enum {
    SURVEY_STEP_DIVE_IN,
    SURVEY_STEP_NUZLOCKE,
    SURVEY_STEP_NUZ_MODE,
    SURVEY_STEP_GRIND,
    SURVEY_STEP_EXPERIENCE,
    SURVEY_STEP_LOCK_ASK,
    SURVEY_STEP_LOCK_CONFIRM,
    SURVEY_STEP_GENERATION,
    SURVEY_STEP_WILD,
    SURVEY_STEP_WEIGHT,
    SURVEY_STEP_STATS,
    SURVEY_STEP_GIMMICKS,
    SURVEY_STEP_GIMMICK_Z,
    SURVEY_STEP_GIMMICK_MEGA,
    SURVEY_STEP_GIMMICK_DYNAMAX,
    SURVEY_STEP_GIMMICK_TERA,
    SURVEY_STEP_HINT,
    SURVEY_STEP_DONE,
};

enum {
    SURVEY_PHASE_MENU,
    SURVEY_PHASE_HINT,
};

enum {
    WIN_SURVEY_MENU,
    WIN_SURVEY_DESC,
    WIN_SURVEY_QUESTION,
};

struct NewGameSurveyStaging
{
    bool8 valid;
    bool8 nuzlockeOn;
    u8 nuzlockePreset;
    u8 grindMode;
    u8 diffAI;
    u8 diffLevel;
    bool8 locked;
    u8 gen1To;
    u8 wildMode;
    u8 enemyRosters;
    u8 diffBossRosters;
    bool8 wildWeightsOff;
    u8 diffStatEvolve;
    bool8 gimmicksOn;
    u8 gimmickZ;
    u8 gimmickMega;
    u8 gimmickDynamax;
    u8 gimmickTera;
};

static EWRAM_DATA struct NewGameSurveyStaging sSurveyStaging;
static EWRAM_DATA TaskFunc sSurveyResumeFunc;
static EWRAM_DATA u8 sSurveyStep;
static EWRAM_DATA u8 sSurveyPhase;
static EWRAM_DATA u8 sSurveyCursor;
static EWRAM_DATA u8 sSurveyChoiceCount;
static EWRAM_DATA u8 sSurveyWildChoices[WILD_ENCOUNTER_COUNT];
static EWRAM_DATA const u8 *const *sSurveyMenuLabels;
static EWRAM_DATA const u8 *const *sSurveyMenuDescs;
static EWRAM_DATA bool8 sSurveyMenuIsWild;
static EWRAM_DATA bool8 sSurveyHintFromDiveIn;
static EWRAM_DATA u8 sSurveyTextBuf[256];

// Same horizontal panel width / positions as region select.
#define SURVEY_PANEL_W             15
#define SURVEY_LEFT                0
#define SURVEY_RIGHT               15
#define SURVEY_TOP                 0
#define SURVEY_SCREEN_H            20
#define SURVEY_DESC_H              11  // +8px again; abuts question panel
#define SURVEY_QUESTION_TOP        11
#define SURVEY_QUESTION_H          9
// ~RGB(240,240,232) in 5-bit GBA space — matches region select.
#define SURVEY_BG_CREAM            RGB(29, 29, 28)

#define SURVEY_WIN_INSET_L         1
#define SURVEY_WIN_INSET_T         1
#define SURVEY_MENU_WIN_W          (SURVEY_PANEL_W - 2)
#define SURVEY_MENU_WIN_H          (SURVEY_SCREEN_H - 2)
#define SURVEY_DESC_WIN_W          (SURVEY_PANEL_W - 2)
#define SURVEY_DESC_WIN_H          (SURVEY_DESC_H - 2)
#define SURVEY_QUESTION_WIN_W      (SURVEY_PANEL_W - 2)
#define SURVEY_QUESTION_WIN_H      (SURVEY_QUESTION_H - 2)

// Desc keep current wrap; question nudged from -32 toward desc width.
#define SURVEY_DESC_TEXT_WIDTH_PX      ((SURVEY_DESC_WIN_W * 8) - 8)
#define SURVEY_QUESTION_TEXT_WIDTH_PX  (SURVEY_DESC_TEXT_WIDTH_PX) // was -32, then +20, then +12
#define SURVEY_DESC_MAX_LINES          5
#define SURVEY_QUESTION_MAX_LINES      4

// Hint: SetWindowAttribute ignores WIDTH/HEIGHT, so MENU stayed 13×18 and
// spilled off-screen. Size from that real window: +80px right, bottom up 32px.
// Then nudged +16px right / -16px up to center the floating frame.
#define SURVEY_HINT_WIN_W          (SURVEY_MENU_WIN_W + 10) // +80px
#define SURVEY_HINT_WIN_H          (SURVEY_MENU_WIN_H - 4)  // bottom up 32px
#define SURVEY_HINT_WIN_LEFT       3  // was 1; +16px right
#define SURVEY_HINT_WIN_TOP        3  // was 5; +16px up
#define SURVEY_HINT_TEXT_WIDTH_PX  ((SURVEY_HINT_WIN_W * 8) - 16)

// tileData must cover the larger of menu (13×18) and hint (23×14).
#define SURVEY_MENU_ALLOC_W        SURVEY_HINT_WIN_W
#define SURVEY_MENU_ALLOC_H        SURVEY_MENU_WIN_H

#define SURVEY_BASE_MENU           1
#define SURVEY_BASE_DESC           (SURVEY_BASE_MENU + SURVEY_MENU_WIN_W * SURVEY_MENU_WIN_H)
#define SURVEY_BASE_QUESTION       (SURVEY_BASE_DESC + SURVEY_DESC_WIN_W * SURVEY_DESC_WIN_H)
#define SURVEY_BORDER_TILE         (SURVEY_BASE_QUESTION + SURVEY_QUESTION_WIN_W * SURVEY_QUESTION_WIN_H)
#define SURVEY_SOLID_TILE          (SURVEY_BORDER_TILE + 9)

static const u8 sText_MenuCursor[] = _("▶");
static const u8 sText_MenuPad[] = _(" ");
static const u8 sText_BackWord[] = _("Back");
// Bright chrome: white fill always. Selection = dark text + cursor only.
static const u8 sSurveyColorNormal[] = { TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY };
static const u8 sSurveyColorSelected[] = { TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY };

// No manual newlines — BreakStringAutomatic wraps (manual breaks skip reflow).
static const u8 sText_DiveInAsk[] = _("Would you like to pick settings or dive in?");
static const u8 sText_SetUp[] = _("Set UP");
static const u8 sText_DiveIn[] = _("Dive IN");
static const u8 sText_NuzlockeAsk[] = _("Interested in a nuzlocke?");
static const u8 sText_NuzModeAsk[] = _("How would you like to play?");
static const u8 sText_Casual[] = _("Casual");
static const u8 sText_HardCore[] = _("Hard-Core");
static const u8 sText_GrindAsk[] = _("How would you like to train?");
static const u8 sText_Candy[] = _("Candy");
static const u8 sText_CandyEv[] = _("Candy + EV");
static const u8 sText_FreeTrain[] = _("Free Train");
static const u8 sText_ExperienceAsk[] = _("How experienced are you with Pokemon?");
static const u8 sText_Rookie[] = _("Rookie");
static const u8 sText_Novice[] = _("Novice");
static const u8 sText_Average[] = _("Average");
static const u8 sText_Experienced[] = _("Experienced");
static const u8 sText_Veteran[] = _("Veteran");
static const u8 sText_Expert[] = _("Expert");
static const u8 sText_Legendary[] = _("Legendary");
static const u8 sText_LockAsk[] = _("Lock settings until Champion for a card mark?");
static const u8 sText_LockConfirm[] = _("Confirm lock? You won't be able to change them.");
static const u8 sText_GenAsk[] = _("What generations do you want to experience?");
static const u8 sText_Gen14[] = _("1-4");
static const u8 sText_Gen15[] = _("1-5");
static const u8 sText_Gen16[] = _("1-6");
static const u8 sText_Gen17[] = _("1-7");
static const u8 sText_Gen18[] = _("1-8");
static const u8 sText_Gen19[] = _("1-9");
static const u8 sText_WildAsk[] = _("How would you like enemy encounters to be?");
static const u8 sText_Classic[] = _("Classic");
static const u8 sText_Expanded[] = _("Expanded");
static const u8 sText_Habitat[] = _("Habitat");
static const u8 sText_HabLegend[] = _("Hab + Legend");
static const u8 sText_HabAll[] = _("Habitat All");
static const u8 sText_Random[] = _("Random");
static const u8 sText_RndLegend[] = _("Rnd + Legend");
static const u8 sText_RndAll[] = _("Random All");
static const u8 sText_WeightAsk[] = _("How would you like wild encounters?");
static const u8 sText_Weighted[] = _("Weighted");
static const u8 sText_Independent[] = _("Independent");
static const u8 sText_StatsAsk[] = _("Would you like classic stats or rebalanced?");
static const u8 sText_Rebalanced[] = _("Rebalanced");
static const u8 sText_GimmickAsk[] = _("Would you like to play with gimmicks?");
static const u8 sText_GimmickZAsk[] = _("Z Moves?");
static const u8 sText_GimmickMegaAsk[] = _("Mega Evolve?");
static const u8 sText_GimmickDynamaxAsk[] = _("D/G Max?");
static const u8 sText_GimmickTeraAsk[] = _("Terastalize?");
static const u8 sText_GimmickOff[] = _("Off");
static const u8 sText_GimmickOn[] = _("On");
static const u8 sText_GimmickPermanent[] = _("Permanent");
static const u8 sText_GimmickRefresh[] = _("Refresh");
static const u8 sText_SettingsHint[] = _("You can visit Settings to change any of these later.");
static const u8 sText_Yes[] = _("Yes");
static const u8 sText_No[] = _("No");

// Option-menu wording (kept in sync with src/option_menu.c).
static const u8 sDesc_SetUp[] = _("Answer each question to tune your run.");
static const u8 sDesc_DiveIn[] = _("Start with the recommended defaults.");
static const u8 sDesc_NuzYes[] = _("Turn on nuzlocke rules for this run.");
static const u8 sDesc_NuzNo[] = _("Play without nuzlocke rules.");
static const u8 sDesc_Casual[] = _("Softer nuzlocke rules for a casual run.");
static const u8 sDesc_HardCore[] = _("Strict nuzlocke rules for a hard-core run.");
static const u8 sDesc_GrindClassic[] = _("Gain XP through battles.");
static const u8 sDesc_GrindCandy[] = _("Rare Candy is always free in shops.");
static const u8 sDesc_GrindCandyEv[] = _("Free Rare Candy, vitamins, and feathers always in shops.");
static const u8 sDesc_GrindFreeTrain[] = _("Update stats in party menu, all train items free in shops.");
static const u8 sDesc_AiRookie[] = _("None or very little experience.");
static const u8 sDesc_AiNovice[] = _("A little experience.");
static const u8 sDesc_AiAverage[] = _("Casually played before.");
static const u8 sDesc_AiExperienced[] = _("A lot of experience.");
static const u8 sDesc_AiVeteran[] = _("A lot of experience over time.");
static const u8 sDesc_AiExpert[] = _("Extensive understanding of mechanics.");
static const u8 sDesc_AiLegendary[] = _("Arceus fears me.");
static const u8 sDesc_LockYes[] = _("Lock difficulty settings until you become Champion.");
static const u8 sDesc_LockNo[] = _("Keep difficulty settings changeable in the menu.");
static const u8 sDesc_LockConfirmYes[] = _("Lock them now. You won't be able to change them.");
static const u8 sDesc_LockConfirmNo[] = _("Do not lock. You can still change them later.");
static const u8 sDesc_Gen1To[] = _("Allow this generation range for future encounters.");
static const u8 sDesc_WildClassic[] = _("Stock wild encounter tables for each area.");
static const u8 sDesc_WildExpanded[] = _("Expanded wild encounter tables for each area. Gens 1-9.");
static const u8 sDesc_WildHabitat[] = _("Any Pokemon appears in a sensible zone.");
static const u8 sDesc_WildRandom[] = _("Any family can roll. No legends or mythics.");
static const u8 sDesc_WildHabLegend[] = _("Habitat system. No mythical.");
static const u8 sDesc_WildHabAll[] = _("Habitat system. All Pokemon.");
static const u8 sDesc_WildRndLegend[] = _("Random system. No Mythical.");
static const u8 sDesc_WildRndAll[] = _("Random system. All Pokemon.");
static const u8 sDesc_WeightsOn[] = _("Weighted tiers and table slots. Weaker are more common.");
static const u8 sDesc_WeightsOff[] = _("Equal odds for each avalable Pokemon in the pool.");
static const u8 sDesc_StatClassic[] = _("Stock base stats and evolution methods.");
static const u8 sDesc_StatRebalanced[] = _("Rebalanced base stats and evolution methods.");
static const u8 sDesc_GimmickYes[] = _("Play with Z Moves, Mega Evolution, D/G Max, and Terastallize.");
static const u8 sDesc_GimmickNo[] = _("Play without battle gimmicks.");
static const u8 sDesc_GimmickZOff[] = _("Z-Moves cannot be used.");
static const u8 sDesc_GimmickZOn[] = _("Z-Moves can be used in battle.");
static const u8 sDesc_GimmickMOff[] = _("Mega Evolution cannot be used.");
static const u8 sDesc_GimmickMOn[] = _("Mega Evolution can be used in battle.");
static const u8 sDesc_GimmickMPermanent[] = _("Mega forms stay after battle until this setting is changed.");
static const u8 sDesc_GimmickDOff[] = _("Dynamax and Gigantamax cannot be used.");
static const u8 sDesc_GimmickDOn[] = _("Dynamax and Gigantamax can be used in battle.");
static const u8 sDesc_GimmickTOff[] = _("Terastallization cannot be used.");
static const u8 sDesc_GimmickTOn[] = _("Terastallization can be used in battle.");
static const u8 sDesc_GimmickTRefresh[] = _("Recharges Terastallize after each battle.");

static const u8 *const sGrindLabels[] =
{
    sText_Classic,
    sText_Candy,
    sText_CandyEv,
    sText_FreeTrain,
};
static const u8 *const sGrindDescs[] =
{
    sDesc_GrindClassic,
    sDesc_GrindCandy,
    sDesc_GrindCandyEv,
    sDesc_GrindFreeTrain,
};

static const u8 *const sExperienceLabels[] =
{
    sText_Rookie,
    sText_Novice,
    sText_Average,
    sText_Experienced,
    sText_Veteran,
    sText_Expert,
    sText_Legendary,
};
static const u8 *const sExperienceDescs[] =
{
    sDesc_AiRookie,
    sDesc_AiNovice,
    sDesc_AiAverage,
    sDesc_AiExperienced,
    sDesc_AiVeteran,
    sDesc_AiExpert,
    sDesc_AiLegendary,
};

static const u8 *const sGenLabels[] =
{
    sText_Gen19,
    sText_Gen18,
    sText_Gen17,
    sText_Gen16,
    sText_Gen15,
    sText_Gen14,
};
static const u8 *const sGenDescs[] =
{
    sDesc_Gen1To,
    sDesc_Gen1To,
    sDesc_Gen1To,
    sDesc_Gen1To,
    sDesc_Gen1To,
    sDesc_Gen1To,
};

static const u8 *const sWildDescs[] =
{
    [WILD_ENCOUNTER_CLASSIC]        = sDesc_WildClassic,
    [WILD_ENCOUNTER_EXPANDED]       = sDesc_WildExpanded,
    [WILD_ENCOUNTER_HABITAT]        = sDesc_WildHabitat,
    [WILD_ENCOUNTER_RANDOM]         = sDesc_WildRandom,
    [WILD_ENCOUNTER_HABITAT_LEGEND] = sDesc_WildHabLegend,
    [WILD_ENCOUNTER_HABITAT_ALL]    = sDesc_WildHabAll,
    [WILD_ENCOUNTER_RANDOM_LEGEND]  = sDesc_WildRndLegend,
    [WILD_ENCOUNTER_RANDOM_ALL]     = sDesc_WildRndAll,
};

static const u8 *const sWildLabels[] =
{
    [WILD_ENCOUNTER_CLASSIC]        = sText_Classic,
    [WILD_ENCOUNTER_EXPANDED]       = sText_Expanded,
    [WILD_ENCOUNTER_HABITAT]        = sText_Habitat,
    [WILD_ENCOUNTER_RANDOM]         = sText_Random,
    [WILD_ENCOUNTER_HABITAT_LEGEND] = sText_HabLegend,
    [WILD_ENCOUNTER_HABITAT_ALL]    = sText_HabAll,
    [WILD_ENCOUNTER_RANDOM_LEGEND]  = sText_RndLegend,
    [WILD_ENCOUNTER_RANDOM_ALL]     = sText_RndAll,
};

static const u8 sWildOrderAll[] =
{
    WILD_ENCOUNTER_CLASSIC,
    WILD_ENCOUNTER_EXPANDED,
    WILD_ENCOUNTER_HABITAT,
    WILD_ENCOUNTER_HABITAT_LEGEND,
    WILD_ENCOUNTER_HABITAT_ALL,
    WILD_ENCOUNTER_RANDOM,
    WILD_ENCOUNTER_RANDOM_LEGEND,
    WILD_ENCOUNTER_RANDOM_ALL,
};

static const u16 sSurveyBgPal[] = INCGFX_U16("graphics/interface/main_menu_bg.pal", ".gbapal");
static const u16 sSurveyTextPal[] = INCGFX_U16("graphics/interface/main_menu_text.pal", ".gbapal");

static const struct BgTemplate sSurveyBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    }
};

static const struct WindowTemplate sSurveyWindowTemplates[] =
{
    [WIN_SURVEY_MENU] =
    {
        .bg = 0,
        .tilemapLeft = SURVEY_LEFT + SURVEY_WIN_INSET_L,
        .tilemapTop = SURVEY_TOP + SURVEY_WIN_INSET_T,
        // Alloc for hint (23×18); display size set to 13×18 after InitWindows.
        .width = SURVEY_MENU_ALLOC_W,
        .height = SURVEY_MENU_ALLOC_H,
        .paletteNum = 15,
        .baseBlock = SURVEY_BASE_MENU,
    },
    [WIN_SURVEY_DESC] =
    {
        .bg = 0,
        .tilemapLeft = SURVEY_RIGHT + SURVEY_WIN_INSET_L,
        .tilemapTop = SURVEY_TOP + SURVEY_WIN_INSET_T,
        .width = SURVEY_DESC_WIN_W,
        .height = SURVEY_DESC_WIN_H,
        .paletteNum = 15,
        .baseBlock = SURVEY_BASE_DESC,
    },
    [WIN_SURVEY_QUESTION] =
    {
        .bg = 0,
        .tilemapLeft = SURVEY_RIGHT + SURVEY_WIN_INSET_L,
        .tilemapTop = SURVEY_QUESTION_TOP + SURVEY_WIN_INSET_T,
        .width = SURVEY_QUESTION_WIN_W,
        .height = SURVEY_QUESTION_WIN_H,
        .paletteNum = 15,
        .baseBlock = SURVEY_BASE_QUESTION,
    },
    DUMMY_WIN_TEMPLATE
};

static void Task_NewGameSurvey(u8 taskId);
static void Survey_BeginStep(u8 taskId);
static void Survey_DrawRectBorder(u8 tileLeft, u8 tileTop, u8 width, u8 height);
static void Survey_DrawChrome(void);
static void Survey_RestoreMenuWindow(void);
static void Survey_PrintWrapped(u8 windowId, const u8 *str, u32 maxWidth, u32 maxLines);
static void Survey_PrintQuestion(const u8 *str);
static void Survey_UpdateDesc(void);
static void Survey_ShowMenu(const u8 *const *labels, const u8 *const *descs, u8 count, u8 cursor);
static void Survey_ShowWildMenu(void);
static void Survey_ShowHint(void);
static void Survey_RedrawMenuChoices(void);
static void Survey_GoBack(u8 taskId);
static void Survey_MapWildToRosters(u8 wildMode);
static void Survey_Finish(u8 taskId);
static void Survey_BuildWildChoices(void);
static u8 Survey_RowHeight(void);

static void Survey_DrawRectBorder(u8 tileLeft, u8 tileTop, u8 width, u8 height)
{
    u16 tileNum = SURVEY_BORDER_TILE;
    u8 palNum = 2;

    FillBgTilemapBufferRect(0, tileNum + 0, tileLeft,             tileTop,                1,         1,          palNum);
    FillBgTilemapBufferRect(0, tileNum + 1, tileLeft + 1,         tileTop,                width - 2, 1,          palNum);
    FillBgTilemapBufferRect(0, tileNum + 2, tileLeft + width - 1, tileTop,                1,         1,          palNum);
    FillBgTilemapBufferRect(0, tileNum + 3, tileLeft,             tileTop + 1,            1,         height - 2, palNum);
    FillBgTilemapBufferRect(0, tileNum + 5, tileLeft + width - 1, tileTop + 1,            1,         height - 2, palNum);
    FillBgTilemapBufferRect(0, tileNum + 6, tileLeft,             tileTop + height - 1,   1,         1,          palNum);
    FillBgTilemapBufferRect(0, tileNum + 7, tileLeft + 1,         tileTop + height - 1,   width - 2, 1,          palNum);
    FillBgTilemapBufferRect(0, tileNum + 8, tileLeft + width - 1, tileTop + height - 1,   1,         1,          palNum);
}

static void Survey_DrawChrome(void)
{
    // Borders only — never fill panel interiors. Filling with solid tiles was
    // overwriting PutWindowTilemap and blanking the question/desc after each step.
    Survey_DrawRectBorder(SURVEY_LEFT, SURVEY_TOP, SURVEY_PANEL_W, SURVEY_SCREEN_H);
    Survey_DrawRectBorder(SURVEY_RIGHT, SURVEY_TOP, SURVEY_PANEL_W, SURVEY_DESC_H);
    Survey_DrawRectBorder(SURVEY_RIGHT, SURVEY_QUESTION_TOP, SURVEY_PANEL_W, SURVEY_QUESTION_H);
    CopyBgTilemapBufferToVram(0);
}

static u8 Survey_RowHeight(void)
{
    // - MMMM4 - Experience and wild encounter lists use 16px rows
    if (sSurveyStep == SURVEY_STEP_EXPERIENCE || sSurveyStep == SURVEY_STEP_WILD)
        return 16;
    return (sSurveyChoiceCount > 6) ? 12 : 16;
}

static void Survey_SetMenuWindowRect(u8 left, u8 top, u8 width, u8 height)
{
    // SetWindowAttribute ignores WIDTH/HEIGHT — write the template fields directly.
    gWindows[WIN_SURVEY_MENU].window.tilemapLeft = left;
    gWindows[WIN_SURVEY_MENU].window.tilemapTop = top;
    gWindows[WIN_SURVEY_MENU].window.width = width;
    gWindows[WIN_SURVEY_MENU].window.height = height;
}

static void Survey_RestoreMenuWindow(void)
{
    Survey_SetMenuWindowRect(SURVEY_LEFT + SURVEY_WIN_INSET_L,
                             SURVEY_TOP + SURVEY_WIN_INSET_T,
                             SURVEY_MENU_WIN_W,
                             SURVEY_MENU_WIN_H);
}

static void Survey_PrintWrapped(u8 windowId, const u8 *str, u32 maxWidth, u32 maxLines)
{
    FillWindowPixelBuffer(windowId, PIXEL_FILL(1));
    if (str != NULL)
    {
        StringCopy(sSurveyTextBuf, str);
        BreakStringAutomatic(sSurveyTextBuf, maxWidth, maxLines, FONT_NORMAL, HIDE_SCROLL_PROMPT);
        AddTextPrinterParameterized4(windowId, FONT_NORMAL, 4, 4, 0, 0,
                                      sSurveyColorNormal, TEXT_SKIP_DRAW, sSurveyTextBuf);
    }
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void Survey_PrintQuestion(const u8 *str)
{
    Survey_PrintWrapped(WIN_SURVEY_QUESTION, str, SURVEY_QUESTION_TEXT_WIDTH_PX, SURVEY_QUESTION_MAX_LINES);
}

static void Survey_UpdateDesc(void)
{
    const u8 *desc = NULL;

    if (sSurveyChoiceCount != 0 && sSurveyCursor < sSurveyChoiceCount)
    {
        if (sSurveyMenuIsWild)
            desc = sWildDescs[sSurveyWildChoices[sSurveyCursor]];
        else if (sSurveyMenuDescs != NULL)
            desc = sSurveyMenuDescs[sSurveyCursor];
    }
    Survey_PrintWrapped(WIN_SURVEY_DESC, desc, SURVEY_DESC_TEXT_WIDTH_PX, SURVEY_DESC_MAX_LINES);
}

// Port of shop.c BuyMenuLoadHintPalettes: keypad icon uses indices 1 (face) /
// 2+3 (letter). Swap them so the face is dark and the letter is cream.
static u8 Survey_RemapKeypadColor(u8 c)
{
    if (c == 0)
        return 1;
    if (c == 1)
        return 2;
    if (c == 2 || c == 3)
        return 1;
    return c;
}

static void Survey_SwapKeypadIconColors(u8 windowId, u16 x, u16 y, u16 width, u16 height)
{
    u8 *tileData = gWindows[windowId].tileData;
    u16 winW = gWindows[windowId].window.width;
    u16 i, j;

    for (j = 0; j < height; j++)
    {
        for (i = 0; i < width; i++)
        {
            u16 px = x + i;
            u16 py = y + j;
            u16 tileIndex = (py / 8) * winW + (px / 8);
            u8 *tile = tileData + tileIndex * TILE_SIZE_4BPP;
            u16 offset = (py % 8) * 4 + (px % 8) / 2;
            u8 byte = tile[offset];
            u8 lo = byte & 0xF;
            u8 hi = byte >> 4;

            if ((px & 1) == 0)
                lo = Survey_RemapKeypadColor(lo);
            else
                hi = Survey_RemapKeypadColor(hi);
            tile[offset] = (hi << 4) | lo;
        }
    }
}

// Same glyph + color swap as shop.c BuyMenuDrawPlayerShopHints ({B_BUTTON}).
static void Survey_DrawBBackHint(u8 windowId, u8 x, u8 y)
{
    u8 iconW = GetKeypadIconWidth(CHAR_B_BUTTON);
    u8 iconH = GetKeypadIconHeight(CHAR_B_BUTTON);

    // Clear to 0 first so the white background (index 1) is not remapped as the button face.
    FillWindowPixelRect(windowId, PIXEL_FILL(0), x, y, iconW, iconH);
    DrawKeypadIcon(windowId, CHAR_B_BUTTON, x, y);
    Survey_SwapKeypadIconColors(windowId, x, y, iconW, iconH);
    // Shop keeps a 2px gap between the icon and BACK.
    AddTextPrinterParameterized4(windowId, FONT_SMALL, x + iconW + 2, y, 0, 0,
                                  sSurveyColorNormal, TEXT_SKIP_DRAW, sText_BackWord);
}

static void Survey_RedrawMenuChoices(void)
{
    u8 i;
    u8 font = sSurveyMenuIsWild ? FONT_NARROW : FONT_NORMAL;
    u8 rowH = Survey_RowHeight();
    u8 backY = SURVEY_MENU_WIN_H * 8 - 14;

    FillWindowPixelBuffer(WIN_SURVEY_MENU, PIXEL_FILL(1));
    for (i = 0; i < sSurveyChoiceCount; i++)
    {
        const u8 *label;
        const u8 *colors = sSurveyColorNormal;
        u8 y = 2 + i * rowH;
        const u8 *cursorGlyph = sText_MenuPad;

        if (sSurveyMenuIsWild)
            label = sWildLabels[sSurveyWildChoices[i]];
        else
            label = sSurveyMenuLabels[i];

        if (i == sSurveyCursor)
        {
            colors = sSurveyColorSelected;
            cursorGlyph = sText_MenuCursor;
        }

        AddTextPrinterParameterized4(WIN_SURVEY_MENU, font, 2, y, 0, 0, colors, TEXT_SKIP_DRAW, cursorGlyph);
        AddTextPrinterParameterized4(WIN_SURVEY_MENU, font, 14, y, 0, 0, colors, TEXT_SKIP_DRAW, label);
    }
    Survey_DrawBBackHint(WIN_SURVEY_MENU, 4, backY);
    PutWindowTilemap(WIN_SURVEY_MENU);
    CopyWindowToVram(WIN_SURVEY_MENU, COPYWIN_FULL);
}

static void Survey_ShowHint(void)
{
    u8 *ptr;
    u8 line;
    u8 numLines;
    u8 y;
    u8 fontH = GetFontAttribute(FONT_NORMAL, FONTATTR_MAX_LETTER_HEIGHT);
    u8 winWpx = SURVEY_HINT_WIN_W * 8;
    u8 winHpx = SURVEY_HINT_WIN_H * 8;

    // Drop desc/question so their white interiors can't cover the frame.
    ClearWindowTilemap(WIN_SURVEY_DESC);
    ClearWindowTilemap(WIN_SURVEY_QUESTION);
    FillWindowPixelBuffer(WIN_SURVEY_DESC, PIXEL_FILL(0));
    FillWindowPixelBuffer(WIN_SURVEY_QUESTION, PIXEL_FILL(0));
    FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, DISPLAY_TILE_WIDTH, DISPLAY_TILE_HEIGHT);

    // Cream BG; frame only around the hint text window (not full-screen).
    FillBgTilemapBufferRect(0, SURVEY_SOLID_TILE, 0, 0, DISPLAY_TILE_WIDTH, DISPLAY_TILE_HEIGHT, 15);
    Survey_DrawRectBorder(SURVEY_HINT_WIN_LEFT - 1,
                          SURVEY_HINT_WIN_TOP - 1,
                          SURVEY_HINT_WIN_W + 2,
                          SURVEY_HINT_WIN_H + 2);
    CopyBgTilemapBufferToVram(0);

    Survey_SetMenuWindowRect(SURVEY_HINT_WIN_LEFT, SURVEY_HINT_WIN_TOP,
                             SURVEY_HINT_WIN_W, SURVEY_HINT_WIN_H);

    StringCopy(sSurveyTextBuf, sText_SettingsHint);
    BreakStringAutomatic(sSurveyTextBuf, SURVEY_HINT_TEXT_WIDTH_PX, 4, FONT_NORMAL, HIDE_SCROLL_PROMPT);
    numLines = CountLineBreaks(sSurveyTextBuf) + 1;
    if (numLines * fontH > winHpx)
        y = 0;
    else
        y = (winHpx - numLines * fontH) / 2;

    FillWindowPixelBuffer(WIN_SURVEY_MENU, PIXEL_FILL(1));
    ptr = sSurveyTextBuf;
    for (line = 0; line < numLines; line++)
    {
        u8 *lineStart = ptr;
        u8 *eol = ptr;
        u8 saved;

        while (*eol != CHAR_NEWLINE && *eol != EOS)
            eol++;
        saved = *eol;
        *eol = EOS;
        AddTextPrinterParameterized4(WIN_SURVEY_MENU, FONT_NORMAL,
                                      GetStringCenterAlignXOffset(FONT_NORMAL, lineStart, winWpx),
                                      y + line * fontH, 0, 0, sSurveyColorNormal, TEXT_SKIP_DRAW, lineStart);
        if (saved == EOS)
            break;
        *eol = saved;
        ptr = eol + 1;
    }
    Survey_DrawBBackHint(WIN_SURVEY_MENU, 4, winHpx - 14);
    PutWindowTilemap(WIN_SURVEY_MENU);
    CopyWindowToVram(WIN_SURVEY_MENU, COPYWIN_FULL);
    CopyBgTilemapBufferToVram(0);
}

static void Survey_GoBack(u8 taskId)
{
    u8 next = sSurveyStep;

    switch (sSurveyStep)
    {
    case SURVEY_STEP_DIVE_IN:
        return;
    case SURVEY_STEP_NUZLOCKE:
        next = SURVEY_STEP_DIVE_IN;
        break;
    case SURVEY_STEP_NUZ_MODE:
        next = SURVEY_STEP_NUZLOCKE;
        break;
    case SURVEY_STEP_GRIND:
        next = sSurveyStaging.nuzlockeOn ? SURVEY_STEP_NUZ_MODE : SURVEY_STEP_NUZLOCKE;
        break;
    case SURVEY_STEP_EXPERIENCE:
        next = SURVEY_STEP_GRIND;
        break;
    case SURVEY_STEP_LOCK_ASK:
        next = SURVEY_STEP_EXPERIENCE;
        break;
    case SURVEY_STEP_LOCK_CONFIRM:
        next = SURVEY_STEP_LOCK_ASK;
        break;
    case SURVEY_STEP_GENERATION:
        next = (sSurveyStaging.diffLevel >= 4) ? SURVEY_STEP_LOCK_ASK : SURVEY_STEP_EXPERIENCE;
        break;
    case SURVEY_STEP_WILD:
        next = SURVEY_STEP_GENERATION;
        break;
    case SURVEY_STEP_WEIGHT:
        next = SURVEY_STEP_WILD;
        break;
    case SURVEY_STEP_STATS:
        next = SURVEY_STEP_WEIGHT;
        break;
    case SURVEY_STEP_GIMMICKS:
        next = SURVEY_STEP_STATS;
        break;
    case SURVEY_STEP_GIMMICK_Z:
        next = SURVEY_STEP_GIMMICKS;
        break;
    case SURVEY_STEP_GIMMICK_MEGA:
        next = SURVEY_STEP_GIMMICK_Z;
        break;
    case SURVEY_STEP_GIMMICK_DYNAMAX:
        next = SURVEY_STEP_GIMMICK_MEGA;
        break;
    case SURVEY_STEP_GIMMICK_TERA:
        next = SURVEY_STEP_GIMMICK_DYNAMAX;
        break;
    case SURVEY_STEP_HINT:
        if (sSurveyHintFromDiveIn)
            next = SURVEY_STEP_DIVE_IN;
        else if (sSurveyStaging.gimmicksOn)
            next = SURVEY_STEP_GIMMICK_TERA;
        else
            next = SURVEY_STEP_GIMMICKS;
        break;
    default:
        return;
    }

    PlaySE(SE_SELECT);
    sSurveyStep = next;
    Survey_BeginStep(taskId);
}

static void Survey_ShowMenu(const u8 *const *labels, const u8 *const *descs, u8 count, u8 cursor)
{
    u8 rowH;

    sSurveyMenuLabels = labels;
    sSurveyMenuDescs = descs;
    sSurveyMenuIsWild = FALSE;
    sSurveyChoiceCount = count;
    sSurveyCursor = cursor;
    if (sSurveyCursor >= sSurveyChoiceCount)
        sSurveyCursor = 0;
    rowH = Survey_RowHeight();

    InitMenuNormal(WIN_SURVEY_MENU, FONT_NORMAL, 0, 2, rowH, count, sSurveyCursor);
    Survey_RedrawMenuChoices();
    Survey_UpdateDesc();
}

static void Survey_BuildWildChoices(void)
{
    u8 i;
    u8 count = 0;

    for (i = 0; i < ARRAY_COUNT(sWildOrderAll); i++)
    {
        u8 mode = sWildOrderAll[i];
        if (mode == WILD_ENCOUNTER_EXPANDED && sSurveyStaging.gen1To != GEN1_TO_9)
            continue;
        sSurveyWildChoices[count++] = mode;
    }
    sSurveyChoiceCount = count;
}

static void Survey_ShowWildMenu(void)
{
    u8 rowH;
    u8 cursor = 0;
    u8 i;

    Survey_BuildWildChoices();
    sSurveyMenuLabels = NULL;
    sSurveyMenuDescs = NULL;
    sSurveyMenuIsWild = TRUE;

    // Default cursor on Habitat when present.
    for (i = 0; i < sSurveyChoiceCount; i++)
    {
        if (sSurveyWildChoices[i] == WILD_ENCOUNTER_HABITAT)
        {
            cursor = i;
            break;
        }
    }
    sSurveyCursor = cursor;
    rowH = Survey_RowHeight();

    InitMenuNormal(WIN_SURVEY_MENU, FONT_NARROW, 0, 2, rowH, sSurveyChoiceCount, sSurveyCursor);
    Survey_RedrawMenuChoices();
    Survey_UpdateDesc();
}

bool8 NewGameSurvey_HasStagedAnswers(void)
{
    return sSurveyStaging.valid;
}

// - MMMM4 / JJJJ1 / NNNN2 - Write survey answers into the new save
void ApplyStagedNewGameSurvey(void)
{
    if (!sSurveyStaging.valid)
        return;

    if (sSurveyStaging.nuzlockeOn)
    {
        VarSet(VAR_0x8004, sSurveyStaging.nuzlockePreset);
        ApplyNuzlockeSchoolPreset();
    }

    ApplyDifficultyPreset(sSurveyStaging.diffLevel);
    gSaveBlock2Ptr->diffAI = sSurveyStaging.diffAI;
    gSaveBlock2Ptr->diffLevel = sSurveyStaging.diffLevel;
    gSaveBlock3Ptr->grindMode = sSurveyStaging.grindMode;
    gSaveBlock3Ptr->gen1To = sSurveyStaging.gen1To;
    SetWildEncounterMode(sSurveyStaging.wildMode);
    gSaveBlock2Ptr->enemyRosters = sSurveyStaging.enemyRosters;
    gSaveBlock2Ptr->diffBossRosters = sSurveyStaging.diffBossRosters;
    gSaveBlock2Ptr->wildWeightsOff = sSurveyStaging.wildWeightsOff;
    gSaveBlock2Ptr->diffStatEvolve = sSurveyStaging.diffStatEvolve;
    gSaveBlock2Ptr->gimmickZMoves = sSurveyStaging.gimmickZ;
    gSaveBlock2Ptr->gimmickMega = (sSurveyStaging.gimmickMega != 0);
    gSaveBlock3Ptr->gimmickMegaPermanent = (sSurveyStaging.gimmickMega == 2);
    gSaveBlock2Ptr->gimmickDynamax = sSurveyStaging.gimmickDynamax;
    gSaveBlock2Ptr->gimmickTera = (sSurveyStaging.gimmickTera != 0);
    gSaveBlock3Ptr->gimmickTeraRefresh = (sSurveyStaging.gimmickTera == 2);
    if (gSaveBlock2Ptr->gimmickTera)
        FlagSet(FLAG_SE_TERA_ORB_CHARGED);

    if (sSurveyStaging.locked)
    {
        LockDifficulty();
        FlagSet(FLAG_DIFF_LOCKED);
    }
    else
    {
        UnlockDifficulty();
        FlagClear(FLAG_DIFF_LOCKED);
    }

    sSurveyStaging.valid = FALSE;
}

// - MMMM4 - Start the survey
void StartNewGameSurvey(u8 taskId, TaskFunc resumeFunc, u16 borderTile)
{
    u32 i;
    static EWRAM_DATA ALIGNED(4) u8 sSolidTile[TILE_SIZE_4BPP] = {0};

    (void)borderTile;

    memset(&sSurveyStaging, 0, sizeof(sSurveyStaging));
    // - NNNN2 - Survey defaults
    sSurveyStaging.valid = TRUE;
    sSurveyStaging.nuzlockeOn = FALSE;
    sSurveyStaging.nuzlockePreset = 0;
    sSurveyStaging.grindMode = OPTIONS_GRIND_CLASSIC;
    sSurveyStaging.diffAI = 3;
    sSurveyStaging.diffLevel = 3;
    sSurveyStaging.locked = FALSE;
    sSurveyStaging.gen1To = GEN1_TO_9;
    sSurveyStaging.wildMode = WILD_ENCOUNTER_HABITAT;
    sSurveyStaging.enemyRosters = ENEMY_ROSTERS_SEEDED;
    sSurveyStaging.diffBossRosters = 1;
    sSurveyStaging.wildWeightsOff = FALSE;
    sSurveyStaging.diffStatEvolve = 1;
    sSurveyStaging.gimmicksOn = FALSE;
    sSurveyStaging.gimmickZ = 0;
    sSurveyStaging.gimmickMega = 0;
    sSurveyStaging.gimmickDynamax = 0;
    sSurveyStaging.gimmickTera = 0;

    sSurveyResumeFunc = resumeFunc;
    sSurveyStep = SURVEY_STEP_DIVE_IN;
    sSurveyPhase = SURVEY_PHASE_MENU;
    sSurveyCursor = 0;
    sSurveyChoiceCount = 0;
    sSurveyMenuLabels = NULL;
    sSurveyMenuDescs = NULL;
    sSurveyMenuIsWild = FALSE;
    sSurveyHintFromDiveIn = FALSE;

    // Kill any leftover main-menu / region WIN0 dimmer.
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    SetGpuReg(REG_OFFSET_WIN0H, 0);
    SetGpuReg(REG_OFFSET_WIN0V, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    ScanlineEffect_Stop();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sSurveyBgTemplates, ARRAY_COUNT(sSurveyBgTemplates));
    ChangeBgX(0, 0, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    InitWindows(sSurveyWindowTemplates);
    // Template allocates hint-sized tileData; clamp to menu display size.
    Survey_RestoreMenuWindow();
    DeactivateAllTextPrinters();
    ResetSpriteData();
    FreeAllSpritePalettes();

    LoadPalette(sSurveyBgPal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    FillPalette(SURVEY_BG_CREAM, BG_PLTT_ID(0), PLTT_SIZEOF(1));
    LoadPalette(sSurveyTextPal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    FillPalette(RGB_WHITE, BG_PLTT_ID(15), PLTT_SIZEOF(2));

    LoadBgTiles(0, GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->tiles, 0x120, SURVEY_BORDER_TILE);
    LoadPalette(GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->pal, BG_PLTT_ID(2), PLTT_SIZE_4BPP);

    for (i = 0; i < TILE_SIZE_4BPP; i++)
        sSolidTile[i] = 0x11;
    LoadBgTiles(0, sSolidTile, sizeof(sSolidTile), SURVEY_SOLID_TILE);

    FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, DISPLAY_TILE_WIDTH, DISPLAY_TILE_HEIGHT);
    ShowBg(0);
    Survey_DrawChrome();

    FillWindowPixelBuffer(WIN_SURVEY_MENU, PIXEL_FILL(1));
    FillWindowPixelBuffer(WIN_SURVEY_DESC, PIXEL_FILL(1));
    FillWindowPixelBuffer(WIN_SURVEY_QUESTION, PIXEL_FILL(1));
    PutWindowTilemap(WIN_SURVEY_MENU);
    PutWindowTilemap(WIN_SURVEY_DESC);
    PutWindowTilemap(WIN_SURVEY_QUESTION);
    CopyWindowToVram(WIN_SURVEY_MENU, COPYWIN_FULL);
    CopyWindowToVram(WIN_SURVEY_DESC, COPYWIN_FULL);
    CopyWindowToVram(WIN_SURVEY_QUESTION, COPYWIN_FULL);

    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    gTasks[taskId].func = Task_NewGameSurvey;
    Survey_BeginStep(taskId);
}

static void Survey_MapWildToRosters(u8 wildMode)
{
    sSurveyStaging.wildMode = wildMode;
    switch (wildMode)
    {
    case WILD_ENCOUNTER_CLASSIC:
        sSurveyStaging.enemyRosters = ENEMY_ROSTERS_CLASSIC;
        sSurveyStaging.diffBossRosters = 0;
        break;
    case WILD_ENCOUNTER_RANDOM:
    case WILD_ENCOUNTER_RANDOM_LEGEND:
    case WILD_ENCOUNTER_RANDOM_ALL:
        sSurveyStaging.enemyRosters = ENEMY_ROSTERS_RANDOM;
        sSurveyStaging.diffBossRosters = 2;
        break;
    case WILD_ENCOUNTER_EXPANDED:
    case WILD_ENCOUNTER_HABITAT:
    case WILD_ENCOUNTER_HABITAT_LEGEND:
    case WILD_ENCOUNTER_HABITAT_ALL:
    default:
        sSurveyStaging.enemyRosters = ENEMY_ROSTERS_SEEDED;
        sSurveyStaging.diffBossRosters = 1;
        break;
    }
}

static void Survey_BeginStep(u8 taskId)
{
    static const u8 *const sDiveLabels[] = { sText_SetUp, sText_DiveIn };
    static const u8 *const sDiveDescs[] = { sDesc_SetUp, sDesc_DiveIn };
    static const u8 *const sNuzLabels[] = { sText_Yes, sText_No };
    static const u8 *const sNuzDescs[] = { sDesc_NuzYes, sDesc_NuzNo };
    static const u8 *const sNuzModeLabels[] = { sText_Casual, sText_HardCore };
    static const u8 *const sNuzModeDescs[] = { sDesc_Casual, sDesc_HardCore };
    static const u8 *const sLockLabels[] = { sText_Yes, sText_No };
    static const u8 *const sLockDescs[] = { sDesc_LockYes, sDesc_LockNo };
    static const u8 *const sLockConfirmDescs[] = { sDesc_LockConfirmYes, sDesc_LockConfirmNo };
    static const u8 *const sWeightLabels[] = { sText_Weighted, sText_Independent };
    static const u8 *const sWeightDescs[] = { sDesc_WeightsOn, sDesc_WeightsOff };
    static const u8 *const sStatsLabels[] = { sText_Classic, sText_Rebalanced };
    static const u8 *const sStatsDescs[] = { sDesc_StatClassic, sDesc_StatRebalanced };
    static const u8 *const sGimmickAskLabels[] = { sText_Yes, sText_No };
    static const u8 *const sGimmickAskDescs[] = { sDesc_GimmickYes, sDesc_GimmickNo };
    static const u8 *const sGimmickToggleLabels[] = { sText_GimmickOff, sText_GimmickOn };
    static const u8 *const sGimmickZDescs[] = { sDesc_GimmickZOff, sDesc_GimmickZOn };
    static const u8 *const sGimmickMegaLabels[] = { sText_GimmickOff, sText_GimmickOn, sText_GimmickPermanent };
    static const u8 *const sGimmickMegaDescs[] = { sDesc_GimmickMOff, sDesc_GimmickMOn, sDesc_GimmickMPermanent };
    static const u8 *const sGimmickDDescs[] = { sDesc_GimmickDOff, sDesc_GimmickDOn };
    static const u8 *const sGimmickTeraLabels[] = { sText_GimmickOff, sText_GimmickOn, sText_GimmickRefresh };
    static const u8 *const sGimmickTeraDescs[] = { sDesc_GimmickTOff, sDesc_GimmickTOn, sDesc_GimmickTRefresh };

    sSurveyPhase = SURVEY_PHASE_MENU;

    if (sSurveyStep != SURVEY_STEP_HINT && sSurveyStep != SURVEY_STEP_DONE)
    {
        Survey_RestoreMenuWindow();
        PutWindowTilemap(WIN_SURVEY_DESC);
        PutWindowTilemap(WIN_SURVEY_QUESTION);
        Survey_DrawChrome();
    }

    switch (sSurveyStep)
    {
    case SURVEY_STEP_DIVE_IN:
        Survey_PrintQuestion(sText_DiveInAsk);
        Survey_ShowMenu(sDiveLabels, sDiveDescs, 2, 0);
        break;
    case SURVEY_STEP_NUZLOCKE:
        Survey_PrintQuestion(sText_NuzlockeAsk);
        Survey_ShowMenu(sNuzLabels, sNuzDescs, 2, 1);
        break;
    case SURVEY_STEP_NUZ_MODE:
        Survey_PrintQuestion(sText_NuzModeAsk);
        Survey_ShowMenu(sNuzModeLabels, sNuzModeDescs, 2, 0);
        break;
    case SURVEY_STEP_GRIND:
        Survey_PrintQuestion(sText_GrindAsk);
        Survey_ShowMenu(sGrindLabels, sGrindDescs, ARRAY_COUNT(sGrindLabels), 0);
        break;
    case SURVEY_STEP_EXPERIENCE:
        Survey_PrintQuestion(sText_ExperienceAsk);
        Survey_ShowMenu(sExperienceLabels, sExperienceDescs, ARRAY_COUNT(sExperienceLabels), 2);
        break;
    case SURVEY_STEP_LOCK_ASK:
        Survey_PrintQuestion(sText_LockAsk);
        Survey_ShowMenu(sLockLabels, sLockDescs, 2, 1);
        break;
    case SURVEY_STEP_LOCK_CONFIRM:
        Survey_PrintQuestion(sText_LockConfirm);
        Survey_ShowMenu(sLockLabels, sLockConfirmDescs, 2, 1);
        break;
    case SURVEY_STEP_GENERATION:
        Survey_PrintQuestion(sText_GenAsk);
        Survey_ShowMenu(sGenLabels, sGenDescs, ARRAY_COUNT(sGenLabels), 0);
        break;
    case SURVEY_STEP_WILD:
        Survey_PrintQuestion(sText_WildAsk);
        Survey_ShowWildMenu();
        break;
    case SURVEY_STEP_WEIGHT:
        Survey_PrintQuestion(sText_WeightAsk);
        Survey_ShowMenu(sWeightLabels, sWeightDescs, 2, 0);
        break;
    case SURVEY_STEP_STATS:
        Survey_PrintQuestion(sText_StatsAsk);
        Survey_ShowMenu(sStatsLabels, sStatsDescs, 2, 1);
        break;
    case SURVEY_STEP_GIMMICKS:
        Survey_PrintQuestion(sText_GimmickAsk);
        Survey_ShowMenu(sGimmickAskLabels, sGimmickAskDescs, 2, 1);
        break;
    case SURVEY_STEP_GIMMICK_Z:
        Survey_PrintQuestion(sText_GimmickZAsk);
        Survey_ShowMenu(sGimmickToggleLabels, sGimmickZDescs, 2, sSurveyStaging.gimmickZ);
        break;
    case SURVEY_STEP_GIMMICK_MEGA:
        Survey_PrintQuestion(sText_GimmickMegaAsk);
        Survey_ShowMenu(sGimmickMegaLabels, sGimmickMegaDescs, 3, sSurveyStaging.gimmickMega);
        break;
    case SURVEY_STEP_GIMMICK_DYNAMAX:
        Survey_PrintQuestion(sText_GimmickDynamaxAsk);
        Survey_ShowMenu(sGimmickToggleLabels, sGimmickDDescs, 2, sSurveyStaging.gimmickDynamax);
        break;
    case SURVEY_STEP_GIMMICK_TERA:
        Survey_PrintQuestion(sText_GimmickTeraAsk);
        Survey_ShowMenu(sGimmickTeraLabels, sGimmickTeraDescs, 3, sSurveyStaging.gimmickTera);
        break;
    case SURVEY_STEP_HINT:
        sSurveyPhase = SURVEY_PHASE_HINT;
        sSurveyChoiceCount = 0;
        Survey_ShowHint();
        break;
    case SURVEY_STEP_DONE:
    default:
        Survey_Finish(taskId);
        return;
    }
}

static void Survey_AdvanceAfterGimmicks(void)
{
    if (!sSurveyStaging.locked)
    {
        sSurveyHintFromDiveIn = FALSE;
        sSurveyStep = SURVEY_STEP_HINT;
    }
    else
    {
        sSurveyStep = SURVEY_STEP_DONE;
    }
}

static void Survey_HandleMenuChoice(u8 taskId, u8 choice)
{
    PlaySE(SE_SELECT);
    switch (sSurveyStep)
    {
    case SURVEY_STEP_DIVE_IN:
        if (choice == 0)
        {
            sSurveyHintFromDiveIn = FALSE;
            sSurveyStep = SURVEY_STEP_NUZLOCKE;
        }
        else
        {
            // Same settings-later note as the end of Set Up.
            sSurveyHintFromDiveIn = TRUE;
            sSurveyStep = SURVEY_STEP_HINT;
        }
        break;
    case SURVEY_STEP_NUZLOCKE:
        if (choice == 0)
        {
            sSurveyStaging.nuzlockeOn = TRUE;
            sSurveyStep = SURVEY_STEP_NUZ_MODE;
        }
        else
        {
            sSurveyStaging.nuzlockeOn = FALSE;
            sSurveyStep = SURVEY_STEP_GRIND;
        }
        break;
    case SURVEY_STEP_NUZ_MODE:
        sSurveyStaging.nuzlockePreset = choice;
        sSurveyStep = SURVEY_STEP_GRIND;
        break;
    case SURVEY_STEP_GRIND:
        sSurveyStaging.grindMode = choice;
        sSurveyStep = SURVEY_STEP_EXPERIENCE;
        break;
    case SURVEY_STEP_EXPERIENCE:
        sSurveyStaging.diffAI = choice + 1;
        sSurveyStaging.diffLevel = choice + 1;
        if (sSurveyStaging.diffLevel >= 4)
            sSurveyStep = SURVEY_STEP_LOCK_ASK;
        else
        {
            sSurveyStaging.locked = FALSE;
            sSurveyStep = SURVEY_STEP_GENERATION;
        }
        break;
    case SURVEY_STEP_LOCK_ASK:
        if (choice == 0)
            sSurveyStep = SURVEY_STEP_LOCK_CONFIRM;
        else
        {
            sSurveyStaging.locked = FALSE;
            sSurveyStep = SURVEY_STEP_GENERATION;
        }
        break;
    case SURVEY_STEP_LOCK_CONFIRM:
        sSurveyStaging.locked = (choice == 0);
        sSurveyStep = SURVEY_STEP_GENERATION;
        break;
    case SURVEY_STEP_GENERATION:
        sSurveyStaging.gen1To = GEN1_TO_9 - choice;
        sSurveyStep = SURVEY_STEP_WILD;
        break;
    case SURVEY_STEP_WILD:
        Survey_MapWildToRosters(sSurveyWildChoices[choice]);
        sSurveyStep = SURVEY_STEP_WEIGHT;
        break;
    case SURVEY_STEP_WEIGHT:
        sSurveyStaging.wildWeightsOff = (choice != 0);
        sSurveyStep = SURVEY_STEP_STATS;
        break;
    case SURVEY_STEP_STATS:
        sSurveyStaging.diffStatEvolve = choice;
        sSurveyStep = SURVEY_STEP_GIMMICKS;
        break;
    case SURVEY_STEP_GIMMICKS:
        if (choice == 0)
        {
            sSurveyStaging.gimmicksOn = TRUE;
            sSurveyStep = SURVEY_STEP_GIMMICK_Z;
        }
        else
        {
            sSurveyStaging.gimmicksOn = FALSE;
            sSurveyStaging.gimmickZ = 0;
            sSurveyStaging.gimmickMega = 0;
            sSurveyStaging.gimmickDynamax = 0;
            sSurveyStaging.gimmickTera = 0;
            Survey_AdvanceAfterGimmicks();
        }
        break;
    case SURVEY_STEP_GIMMICK_Z:
        sSurveyStaging.gimmickZ = choice;
        sSurveyStep = SURVEY_STEP_GIMMICK_MEGA;
        break;
    case SURVEY_STEP_GIMMICK_MEGA:
        sSurveyStaging.gimmickMega = choice;
        sSurveyStep = SURVEY_STEP_GIMMICK_DYNAMAX;
        break;
    case SURVEY_STEP_GIMMICK_DYNAMAX:
        sSurveyStaging.gimmickDynamax = choice;
        sSurveyStep = SURVEY_STEP_GIMMICK_TERA;
        break;
    case SURVEY_STEP_GIMMICK_TERA:
        sSurveyStaging.gimmickTera = choice;
        Survey_AdvanceAfterGimmicks();
        break;
    default:
        sSurveyStep = SURVEY_STEP_DONE;
        break;
    }
    Survey_BeginStep(taskId);
}

static void Survey_Finish(u8 taskId)
{
    TaskFunc resume = sSurveyResumeFunc;

    ClearWindowTilemap(WIN_SURVEY_MENU);
    ClearWindowTilemap(WIN_SURVEY_DESC);
    ClearWindowTilemap(WIN_SURVEY_QUESTION);
    FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, DISPLAY_TILE_WIDTH, DISPLAY_TILE_HEIGHT);
    CopyBgTilemapBufferToVram(0);
    FreeAllWindowBuffers();
    sSurveyResumeFunc = NULL;
    if (resume != NULL)
        gTasks[taskId].func = resume;
}

static void Task_NewGameSurvey(u8 taskId)
{
    s8 input;

    if (gPaletteFade.active)
        return;

    switch (sSurveyPhase)
    {
    case SURVEY_PHASE_HINT:
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            sSurveyStep = SURVEY_STEP_DONE;
            Survey_BeginStep(taskId);
        }
        else if (JOY_NEW(B_BUTTON))
        {
            Survey_GoBack(taskId);
        }
        break;
    case SURVEY_PHASE_MENU:
        input = Menu_ProcessInputNoWrap();
        if (input == MENU_NOTHING_CHOSEN)
        {
            u8 newCursor = Menu_GetCursorPos();
            if (newCursor != sSurveyCursor && newCursor < sSurveyChoiceCount)
            {
                sSurveyCursor = newCursor;
                Survey_RedrawMenuChoices();
                Survey_UpdateDesc();
            }
            return;
        }
        if (input == MENU_B_PRESSED)
        {
            Survey_GoBack(taskId);
            return;
        }
        if (input >= 0 && input < sSurveyChoiceCount)
            Survey_HandleMenuChoice(taskId, (u8)input);
        break;
    }
}
