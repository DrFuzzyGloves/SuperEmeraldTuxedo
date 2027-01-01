#include "global.h"
#include "option_menu.h"
#include "bg.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sprite.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "gba/m4a_internal.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "sound.h"
#include "event_data.h"
#include "pokemon.h"
#include "constants/tuxedo_wild.h"
#include "wild_encounter.h"
#include "constants/enemy_rosters.h"
#include "level_scale.h"
#include "string_util.h"
#include "nuzlocke.h"
#include "gameplay_data.h"
#include "line_break.h"
#include "battle_gimmick.h"
#include "constants/flags.h"
#include "new_game.h"
#include "config/battle.h"

  //================================================================//
 // - JJJJ - Difficulty / Options tree                             //
//================================================================//
// - JJJJ10 - Nested Options: Game Speed / Controls / Audio / Appearance / Experience / Gameplay
// - JJJJ11 - B backs up a level; root Exit leaves settings; locked Gameplay shows (LOCKED)
// - JJJJ12 - Option description panel on leaf menus (bottom 2 rows, with a blank row above)

#define tMenuSelection data[0]
#define tTextSpeed data[1]
#define tBattleSceneOff data[2]
#define tEnemyRosters data[3] // - VVVV1 / VVVV4 -
#define tSound data[4]
#define tButtonMode data[5]
#define tWindowFrameType data[6]
#define tDiffShop data[7] // - NNNN1 - Shop prices
#define tDiffAI data[8]
#define tDiffLevel data[9] // - HHHH13 - Enemy Level
#define tDiffStatEvolve data[10] // - XXXX3 - Stat & Evolve
#define tDiffBossRosters data[11] // - KKKK11 - Boss roster mode
#define tWildEncounter data[12] // - OOOO1 - Wild table mode
#define tBattleSpeed data[13] // - WWWW - Battle Speed
#define tRunShoes data[14] // - NNNN3 - Running shoes
#define tPlayerLevelMode data[15] // - UUUU1 -

// - JJJJ10 - Root Options menu
// --- Root ---
enum
{
    MENUITEM_ROOT_GAMESPEED,
    MENUITEM_ROOT_CONTROLS,
    MENUITEM_ROOT_SOUND,
    MENUITEM_ROOT_APPEARANCE,
    MENUITEM_ROOT_EXPERIENCE,
    MENUITEM_ROOT_GAMEPLAY,
    MENUITEM_ROOT_EXIT, // - JJJJ15 - Exit row only on root
    MENUITEM_ROOT_COUNT,
};

// --- Appearance ---
enum
{
    MENUITEM_APP_FRAME,
    MENUITEM_APP_FOLLOWER,
    MENUITEM_APP_SHINY_ODDS,
    MENUITEM_APP_OW_WILD,
    MENUITEM_APP_COUNT,
};

// --- Game speed ---
enum
{
    MENUITEM_GS_SCENE,
    MENUITEM_GS_BATTLE, // - WWWW - Battle Speed
    MENUITEM_GS_TEXT,
    MENUITEM_GS_COUNT,
};

// --- Controls ---
enum
{
    MENUITEM_CTRL_BUTTON,
    MENUITEM_CTRL_RUN, // - NNNN3 - Running shoes
    MENUITEM_CTRL_COUNT,
};

// --- Sound ---
enum
{
    MENUITEM_SND_SOUND,
    MENUITEM_SND_MUTE, // - JJJJ13 - Mute
    MENUITEM_SND_VOLUME,
    MENUITEM_SND_COUNT,
};

// --- Gameplay hub ---
enum
{
    MENUITEM_GP_DIFFICULTY,
    MENUITEM_GP_LEVELING,
    MENUITEM_GP_ENCOUNTERS,
    MENUITEM_GP_DATA, // - XXXX3 - Data
    MENUITEM_GP_GIMMICKS, // - JJJJ14 - Gimmicks
    MENUITEM_GP_NUZLOCKE, // - YYYY - Nuzlocke
    MENUITEM_GP_COUNT,
};

// - JJJJ14 - Gimmicks submenu
// --- Gimmicks ---
enum
{
    MENUITEM_GIM_ZMOVES,
    MENUITEM_GIM_MEGA,
    MENUITEM_GIM_DYNAMAX,
    MENUITEM_GIM_TERA,
    MENUITEM_GIM_COUNT,
};

// --- Difficulty ---
enum
{
    MENUITEM_DIFF_SHOP, // - NNNN1 - Shop prices
    MENUITEM_DIFF_AI,
    MENUITEM_DIFF_LEVEL, // - HHHH13 - Enemy Level
    MENUITEM_DIFF_ITEMS,
    MENUITEM_DIFF_COUNT,
};

// --- Experience ---
enum
{
    MENUITEM_XPRATE_RATE, // - GGGG5 - XP Rate
    MENUITEM_XPRATE_SHARE, // - GGGG - XP Share
    MENUITEM_XPRATE_COUNT,
};

// --- Leveling ---
enum
{
    MENUITEM_EXP_CAP, // - GGGG7 - XP Cap
    MENUITEM_EXP_PLAYERLEVEL, // - UUUU1 - Player Level mode
    MENUITEM_EXP_GRIND, // - JJJJ - Grind Type
    MENUITEM_EXP_ENEMY_SCALE, // - HHHH1 - Scale base
    MENUITEM_EXP_COUNT,
};

// --- Encounters ---
enum
{
    MENUITEM_ENC_WILD, // - OOOO1 - Wild table mode
    MENUITEM_ENC_ENEMY, // - VVVV4 - Enemy rosters
    MENUITEM_ENC_BOSS, // - KKKK11 - Boss roster mode
    MENUITEM_ENC_WEIGHTS, // - OOOO2 - Wild weights
    MENUITEM_ENC_COUNT,
};

// - XXXX3 - Gameplay > Data
// --- Data ---
enum
{
    MENUITEM_DATA_STAT_EVOLVE,
    MENUITEM_DATA_GEN1TO, // - XXXX2 - Generation cap
    MENUITEM_DATA_PHYSPEC, // - XXXX1 - Phys/Spec split
    MENUITEM_DATA_BATTLE_STYLE,
    MENUITEM_DATA_COUNT,
};

// - YYYY - Nuzlocke options
// --- Nuzlocke hub ---
enum
{
    MENUITEM_NUZ_LOSSES,
    MENUITEM_NUZ_ENCOUNTERS,
    MENUITEM_NUZ_FLOW,
    MENUITEM_NUZ_COUNT,
};

enum
{
    MENUITEM_NUZ_FAINT,
    MENUITEM_NUZ_WIPE,
    MENUITEM_NUZ_LOSS_COUNT,
};

enum
{
    MENUITEM_NUZ_CATCH, // - YYYY2 - Catch key
    MENUITEM_NUZ_DUPE,
    MENUITEM_NUZ_STATIC,
    MENUITEM_NUZ_SHINY,
    MENUITEM_NUZ_ENC_COUNT,
};

enum
{
    MENUITEM_NUZ_GRACE,
    MENUITEM_NUZ_NICK,
    MENUITEM_NUZ_RESET,
    MENUITEM_NUZ_FLOW_COUNT,
};

enum
{
    WIN_HEADER,
    WIN_OPTIONS
};

// - JJJJ12 - Description panel menus
// Menus that show the bottom description panel (not Root / Gameplay hub).
enum
{
    DESC_MENU_NONE,
    DESC_MENU_GAMESPEED,
    DESC_MENU_CONTROLS,
    DESC_MENU_SOUND,
    DESC_MENU_APPEARANCE,
    DESC_MENU_DIFFICULTY,
    DESC_MENU_EXPERIENCE,
    DESC_MENU_LEVELING,
    DESC_MENU_ENCOUNTERS,
    DESC_MENU_DATA,
    DESC_MENU_GIMMICKS,
    DESC_MENU_NUZ_LOSSES,
    DESC_MENU_NUZ_ENCOUNTERS,
    DESC_MENU_NUZ_FLOW,
};

// - JJJJ12 - Description panel position and size
#define OPTION_DESC_Y 81          // row 5 of 7, leaving row 4 blank under the settings
#define OPTION_DESC_HEIGHT 32     // 2 rows
#define OPTION_DESC_MAX_WIDTH 180 // ~2 lines of FONT_NORMAL in the desc panel
#define OPTION_DESC_MAX_LINES 2
#define OPTION_DESC_LINE_SPACING 0

static void Task_OptionMenuFadeIn(u8 taskId);
static void Task_OptionMenuSave(u8 taskId);
static void Task_OptionMenuFadeOut(u8 taskId);
static void HighlightOptionMenuItem(u8 selection);
static void DrawHeaderText(const u8 *str);
static void DrawBgWindowFrames(void);
static void DrawMenuItemLabels(const u8 *const *names, u8 count);
static void DrawDifficultyChoice(const u8 *text, u8 y);
static void SetOptionDescriptionMenu(u8 menuId, const u8 *const *itemNames, u8 exitIndex);
static void DrawOptionDescription(u8 taskId);
static const u8 *GetSelectedOptionLevelName(u8 taskId);
static u8 TextSpeedMenuIndex(u8 speed);

static void Task_ShowRootMenu(u8 taskId);
static void Task_ShowGameSpeedMenu(u8 taskId);
static void Task_ShowControlsMenu(u8 taskId);
static void Task_ShowSoundMenu(u8 taskId);
static void Task_ShowAppearanceMenu(u8 taskId);
static void Task_ShowGameplayMenu(u8 taskId);
static void Task_ShowDifficultyMenu(u8 taskId);
static void Task_ShowExperienceMenu(u8 taskId);
static void Task_ShowLevelingMenu(u8 taskId);
static void Task_ShowEncountersMenu(u8 taskId);
static void Task_ShowDataMenu(u8 taskId);
static void Task_ShowGimmicksMenu(u8 taskId);
static void Task_ShowNuzlockeMenu(u8 taskId);
static void Task_ShowNuzLossesMenu(u8 taskId);
static void Task_ShowNuzEncountersMenu(u8 taskId);
static void Task_ShowNuzFlowMenu(u8 taskId);

static void Task_RootMenuProcessInput(u8 taskId);
static void Task_GameSpeedMenuProcessInput(u8 taskId);
static void Task_ControlsMenuProcessInput(u8 taskId);
static void Task_SoundMenuProcessInput(u8 taskId);
static void Task_AppearanceMenuProcessInput(u8 taskId);
static void Task_GameplayMenuProcessInput(u8 taskId);
static void Task_DifficultyMenuProcessInput(u8 taskId);
static void Task_ExperienceMenuProcessInput(u8 taskId);
static void Task_LevelingMenuProcessInput(u8 taskId);
static void Task_EncountersMenuProcessInput(u8 taskId);
static void Task_DataMenuProcessInput(u8 taskId);
static void Task_GimmicksMenuProcessInput(u8 taskId);
static void Task_NuzlockeMenuProcessInput(u8 taskId);
static void Task_NuzLossesMenuProcessInput(u8 taskId);
static void Task_NuzEncountersMenuProcessInput(u8 taskId);
static void Task_NuzFlowMenuProcessInput(u8 taskId);

static u8 TextSpeed_ProcessInput(u8 selection);
static void TextSpeed_DrawChoices(u8 selection);
static u8 BattleScene_ProcessInput(u8 selection);
static void BattleScene_DrawChoices(u8 selection);
static u8 Sound_ProcessInput(u8 selection);
static void Sound_DrawChoices(u8 selection);
static u8 FrameType_ProcessInput(u8 selection);
static void FrameType_DrawChoices(u8 selection);
static u8 ButtonMode_ProcessInput(u8 selection);
static void ButtonMode_DrawChoices(u8 selection);
static void BattleSpeed_DrawChoices(u8 selection);
static void RunShoes_DrawChoices(u8 selection);
static void PlayerLevel_DrawChoices(u8 selection);
static u8 PlayerLevel_ProcessInput(u8 selection);
static void Grind_DrawChoices(u8 selection);
static u8 Grind_ProcessInput(u8 selection);
static void XpRate_DrawChoices(u8 selection);
static u8 XpRate_ProcessInput(u8 selection);
static void XpShare_DrawChoices(u8 selection);
static u8 XpShare_ProcessInput(u8 selection);
static void XpCap_DrawChoices(u8 selection);
static u8 XpCap_ProcessInput(u8 selection);
static void EnemyScale_DrawChoices(u8 selection);
static void DiffShop_DrawChoices(u8 selection);
static void DiffAI_DrawChoices(u8 selection);
static void DiffLevel_DrawChoices(u8 selection);
static void DiffStatEvolve_DrawChoices(u8 selection);
static void Gen1To_DrawChoices(u8 selection);
static void PhysSpec_DrawChoices(u8 selection);
static void BattleStyle_DrawChoices(u8 selection);
static void DiffBoss_DrawChoices(u8 selection);
static void DiffWild_DrawChoices(u8 selection);
static void EnemyRosters_DrawChoices(u8 selection);
static void Mute_DrawChoices(u8 selection);
static u8 Mute_ProcessInput(u8 selection);
static void Volume_DrawChoices(u8 selection);
static u8 Volume_ProcessInput(u8 selection);
static void Followers_DrawChoices(u8 selection);
static u8 Followers_ProcessInput(u8 selection);
static void ShinyOdds_DrawChoices(u8 selection);
static u8 ShinyOdds_ProcessInput(u8 selection);
static void OwWild_DrawChoices(u8 selection);
static u8 OwWild_ProcessInput(u8 selection);
static void GimmickToggle_DrawChoices(u8 selection, u8 yRow);
static void GimmickTriple_DrawChoices(u8 selection, u8 yRow, const u8 *const *labels);
static u8 GimmickTriple_ProcessInput(u8 selection);
static u8 OnOff_ProcessInput(u8 selection);
static bool8 TryOptionExitShortcut(u8 taskId);
static void UpdateHeaderExitHintMode(u8 buttonMode);

EWRAM_DATA static bool8 sArrowPressed = FALSE;
EWRAM_DATA static u8 sRootSelection = 0;
EWRAM_DATA static u8 sGameplaySelection = 0;
EWRAM_DATA static u8 sPrevStatEvolve = 0;
EWRAM_DATA static u8 sXpRate = 0; // task data is full; menu working copy for GGGG5
EWRAM_DATA static u8 sXpCap = 0;  // - GGGG7 -
EWRAM_DATA static u8 sEnemyLvlScale = 0; // - HHHH1 - Scale base
EWRAM_DATA static u8 sGrindMode = 0; // Leveling > Grind (SaveBlock3)
EWRAM_DATA static u8 sXpShare = 0;   // Experience > XP Share (SaveBlock3)
EWRAM_DATA static u8 sMute = 0;   // - JJJJ13 -
EWRAM_DATA static u8 sVolume = 0; // OPTIONS_VOLUME_*
EWRAM_DATA static u8 sFollowers = 0; // Appearance: overworld party lead (ON/OFF/SMART)
EWRAM_DATA static u8 sShinyOdds = 0;
EWRAM_DATA static u8 sOwWild = 0;
EWRAM_DATA static u8 sGimmickZMoves = 0; // - JJJJ14 - Gimmicks
EWRAM_DATA static u8 sGimmickMega = 0;
EWRAM_DATA static u8 sGimmickDynamax = 0;
EWRAM_DATA static u8 sGimmickTera = 0;
EWRAM_DATA static u8 sBattleItems = 0;
EWRAM_DATA static u8 sWildWeightsOff = 0; // - OOOO2 - Wild weights
EWRAM_DATA static u8 sGen1To = 0; // - XXXX2 - Generation cap
EWRAM_DATA static u8 sPhysSpecSplit = 0; // - XXXX1 - Phys/Spec split
EWRAM_DATA static u8 sBattleStyle = 0;
EWRAM_DATA static u8 sNuzSelection = 0;
EWRAM_DATA static u8 sExitHintButtonMode = 0;
EWRAM_DATA static u8 sDescMenu = DESC_MENU_NONE;
EWRAM_DATA static u8 sDescExitIndex = 0;
EWRAM_DATA static const u8 *const *sDescItemNames = NULL;

static const u8 gText_Option[]             = _("Option");
static const u8 gText_TextSpeedSlow[]      = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}Slow");
static const u8 gText_TextSpeedFast[]      = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}Fast");
static const u8 gText_TextSpeedInstant[]   = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}Instant");
static const u8 gText_BattleSceneOn[]      = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}On");
static const u8 gText_BattleSceneOff[]     = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}Off");
static const u8 gText_SoundMono[]          = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}Mono");
static const u8 gText_SoundStereo[]        = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}Stereo");
static const u8 gText_FrameType[]          = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}Type");
static const u8 gText_FrameTypeNumber[]    = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}");
static const u8 gText_ButtonTypeNormal[]   = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}Normal");
static const u8 gText_ButtonTypeLR[]       = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}LR");
static const u8 gText_ButtonTypeLEqualsA[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}L=A");
// - JJJJ11 - Locked Gameplay label
static const u8 sText_Locked[]             = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}(Locked)");
static const u8 sText_DescOn[]             = _("On");
static const u8 sText_DescOff[]            = _("Off");
static const u8 sText_DescMono[]           = _("Mono");
static const u8 sText_DescStereo[]         = _("Stereo");
static const u8 sText_DescSlow[]           = _("Slow");
static const u8 sText_DescFast[]           = _("Fast");
static const u8 sText_DescInstant[]        = _("Instant");
static const u8 sText_DescNormal[]         = _("Normal");
static const u8 sText_DescLR[]             = _("LR");
static const u8 sText_DescLA[]             = _("L=A");
static const u8 sText_DescDash[]           = _("----");
// GBA font has no '*'; angle brackets mark setting/level for later copy passes.
static const u8 sText_DescOpen[]           = _("<");
static const u8 sText_DescMid[]            = _("> at <");
static const u8 sText_DescClose[]          = _(">");
static const u8 sOptionDescColors[]        = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY};

static const u16 sOptionMenuText_Pal[] = INCBIN_U16("graphics/interface/option_menu_text.gbapal");
static const u8 sEqualSignGfx[] = INCBIN_U8("graphics/interface/option_menu_equals_sign.4bpp");

static const u8 sText_Rookie[]      = _("Rookie");
static const u8 sText_Novice[]      = _("Novice");
static const u8 sText_Average[]     = _("Average");
static const u8 sText_Experienced[] = _("Experienced");
static const u8 sText_Veteran[]     = _("Veteran");
static const u8 sText_Expert[]      = _("Expert");
static const u8 sText_Custom[]      = _("Custom");
static const u8 sText_Legendary[] = _("Legendary");
static const u8 sText_Highest[]     = _("Highest");
static const u8 sText_Casual[]      = _("Casual");
static const u8 sText_LevelLegendary[] = _("Legendary");
static const u8 sText_PartyAvg[]    = _("Party Avg");
static const u8 sText_Badges[]      = _("Badges");
static const u8 sText_Seeded[]      = _("Seeded");
static const u8 sText_Dynamic[]     = _("Dynamic");
static const u8 sText_RunBToRun[]   = _("B TO Run");
static const u8 sText_RunBToWalk[]  = _("B TO Walk");
static const u8 sText_Classic[]     = _("Classic");
static const u8 sText_Fast[]        = _("Fast");
static const u8 sText_Normal[]      = _("Normal");
static const u8 sText_Complete[]    = _("Complete");
static const u8 sText_Smooth[]      = _("Smooth");
static const u8 sText_Steep[]       = _("Steep");
static const u8 sText_Flat[]        = _("Flat");
static const u8 sText_Candy[]       = _("Candy");
static const u8 sText_CandyEv[]     = _("Candy + EV");
static const u8 sText_FreeTrain[]   = _("Free Train");
static const u8 sText_ShinyOff[]    = _("Stock (1/8192)");
static const u8 sText_Shiny8x[]     = _("8x (1/1024)");
static const u8 sText_Shiny32x[]    = _("32x (1/256)");
static const u8 sText_Shiny128x[]   = _("128x (1/64)");
static const u8 sText_Weighted[]    = _("Weighted");
static const u8 sText_Lowest[]      = _("Lowest");
static const u8 sText_Rebalanced[]  = _("Rebalanced");
static const u8 sText_Expanded[]    = _("Expanded");
static const u8 sText_Habitat[]     = _("Habitat");
static const u8 sText_HabLegend[]   = _("Hab + Legend");
static const u8 sText_HabAll[]      = _("Habitat All");
static const u8 sText_RandomWild[]  = _("Random");
static const u8 sText_RndLegend[]   = _("Rnd + Legend");
static const u8 sText_RndAll[]      = _("Random All");
static const u8 sText_ShopMinus75[] = _("-75%");
static const u8 sText_ShopMinus50[] = _("-50%");
static const u8 sText_ShopPlus50[]  = _("+50%");
static const u8 sText_ShopPlus100[] = _("+100%");
static const u8 sText_ShopPlus150[] = _("+150%");
static const u8 sText_ShopPlus200[] = _("+200%");
static const u8 sText_ShopFree[]    = _("Free");

static const u8 sText_HdrAppearance[] = _("Appearance");
static const u8 sText_HdrGameSpeed[]  = _("Game Speed");
static const u8 sText_HdrControls[]   = _("Controls");
static const u8 sText_HdrSound[]      = _("Audio");
static const u8 sText_HdrGameplay[]   = _("Gameplay");
static const u8 sText_HdrDifficulty[] = _("Difficulty");
static const u8 sText_HdrExperience[] = _("Experience");
static const u8 sText_HdrLeveling[]   = _("Leveling");
static const u8 sText_HdrEncounters[] = _("Encounters");
static const u8 sText_HdrData[]       = _("Data");
static const u8 sText_HdrNuzlocke[]   = _("Nuzlocke");
static const u8 sText_HdrNuzLosses[]  = _("Losses");
static const u8 sText_HdrNuzFlow[]    = _("Run Flow");
static const u8 sText_HdrGimmicks[]   = _("Gimmicks");
// - JJJJ15 - Header exit hint
static const u8 sText_HdrExitL[]      = _("L Exit");
static const u8 sText_HdrExitSelect[] = _("Select Exit");
static const u8 gText_MuteOn[]        = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}On");
static const u8 gText_MuteOff[]       = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}Off");

// - JJJJ10 - Root Options labels
static const u8 *const sRootMenuNames[MENUITEM_ROOT_COUNT] =
{
    [MENUITEM_ROOT_GAMESPEED]   = COMPOUND_STRING("Game Speed"),
    [MENUITEM_ROOT_CONTROLS]    = COMPOUND_STRING("Controls"),
    [MENUITEM_ROOT_SOUND]       = COMPOUND_STRING("Audio"),
    [MENUITEM_ROOT_APPEARANCE]  = COMPOUND_STRING("Appearance"),
    [MENUITEM_ROOT_EXPERIENCE]  = COMPOUND_STRING("Experience"),
    [MENUITEM_ROOT_GAMEPLAY]    = COMPOUND_STRING("Gameplay"),
    [MENUITEM_ROOT_EXIT]        = COMPOUND_STRING("Exit"),
};

static const u8 *const sAppearanceNames[MENUITEM_APP_COUNT] =
{
    [MENUITEM_APP_FRAME]      = COMPOUND_STRING("Frame"),
    [MENUITEM_APP_FOLLOWER]   = COMPOUND_STRING("{PKMN} Follower"),
    [MENUITEM_APP_SHINY_ODDS] = COMPOUND_STRING("Shiny Odds"),
    [MENUITEM_APP_OW_WILD]    = COMPOUND_STRING("Overworld Wild"),
};

static const u8 *const sGameSpeedNames[MENUITEM_GS_COUNT] =
{
    [MENUITEM_GS_SCENE]  = COMPOUND_STRING("Battle Scene"),
    [MENUITEM_GS_BATTLE] = COMPOUND_STRING("Battle Speed"),
    [MENUITEM_GS_TEXT]   = COMPOUND_STRING("Text Speed"),
};

static const u8 *const sControlsNames[MENUITEM_CTRL_COUNT] =
{
    [MENUITEM_CTRL_BUTTON] = COMPOUND_STRING("Button Mode"),
    [MENUITEM_CTRL_RUN]    = COMPOUND_STRING("Run"),
};

static const u8 *const sSoundMenuNames[MENUITEM_SND_COUNT] =
{
    [MENUITEM_SND_SOUND]  = COMPOUND_STRING("Sound"),
    [MENUITEM_SND_MUTE]   = COMPOUND_STRING("Mute"),
    [MENUITEM_SND_VOLUME] = COMPOUND_STRING("Volume"),
};

static const u8 *const sGameplayNames[MENUITEM_GP_COUNT] =
{
    [MENUITEM_GP_DIFFICULTY]  = COMPOUND_STRING("Difficulty"),
    [MENUITEM_GP_LEVELING]    = COMPOUND_STRING("Leveling"),
    [MENUITEM_GP_ENCOUNTERS]  = COMPOUND_STRING("Encounters"),
    [MENUITEM_GP_DATA]        = COMPOUND_STRING("Data"),
    [MENUITEM_GP_GIMMICKS]    = COMPOUND_STRING("Gimmicks"),
    [MENUITEM_GP_NUZLOCKE]    = COMPOUND_STRING("Nuzlocke"),
};

// - JJJJ14 - Gimmicks labels
static const u8 *const sGimmickMenuNames[MENUITEM_GIM_COUNT] =
{
    [MENUITEM_GIM_ZMOVES]   = COMPOUND_STRING("Z Moves"),
    [MENUITEM_GIM_MEGA]     = COMPOUND_STRING("Mega Evolve"),
    [MENUITEM_GIM_DYNAMAX]  = COMPOUND_STRING("D/G Max"),
    [MENUITEM_GIM_TERA]     = COMPOUND_STRING("Terastalize"),
};

// - JJJJ4 - Difficulty menu text
static const u8 *const sDiffMenuNames[MENUITEM_DIFF_COUNT] =
{
    [MENUITEM_DIFF_SHOP]  = COMPOUND_STRING("Shop Price"),
    [MENUITEM_DIFF_AI]    = COMPOUND_STRING("Trainer AI"),
    [MENUITEM_DIFF_LEVEL] = COMPOUND_STRING("Enemy Level"),
    [MENUITEM_DIFF_ITEMS] = COMPOUND_STRING("Battle Items"),
};

static const u8 *const sXpShareMenuNames[MENUITEM_XPRATE_COUNT] =
{
    [MENUITEM_XPRATE_RATE]  = COMPOUND_STRING("XP Rate"),
    [MENUITEM_XPRATE_SHARE] = COMPOUND_STRING("XP Share"),
};

// - GGGG7 / UUUU1 / HHHH1 - Leveling page labels
static const u8 *const sExpMenuNames[MENUITEM_EXP_COUNT] =
{
    [MENUITEM_EXP_CAP]         = COMPOUND_STRING("XP Cap"),
    [MENUITEM_EXP_PLAYERLEVEL] = COMPOUND_STRING("Player Level"),
    [MENUITEM_EXP_GRIND]       = COMPOUND_STRING("Grind Type"),
    [MENUITEM_EXP_ENEMY_SCALE] = COMPOUND_STRING("Lvl Scale From:"),
};

// - OOOO1 / VVVV4 - Encounters page labels
static const u8 *const sEncMenuNames[MENUITEM_ENC_COUNT] =
{
    [MENUITEM_ENC_WILD]    = COMPOUND_STRING("Wild Encounters"),
    [MENUITEM_ENC_ENEMY]   = COMPOUND_STRING("Enemy Rosters"),
    [MENUITEM_ENC_BOSS]    = COMPOUND_STRING("Boss Rosters"),
    [MENUITEM_ENC_WEIGHTS] = COMPOUND_STRING("Wild Weights"),
};

// - XXXX3 - Data page labels
static const u8 *const sDataMenuNames[MENUITEM_DATA_COUNT] =
{
    [MENUITEM_DATA_STAT_EVOLVE] = COMPOUND_STRING("Stat & Evolve"),
    [MENUITEM_DATA_GEN1TO]      = COMPOUND_STRING("Gens 1 through"),
    [MENUITEM_DATA_PHYSPEC]     = COMPOUND_STRING("Phys/Spec Split"),
    [MENUITEM_DATA_BATTLE_STYLE] = COMPOUND_STRING("Battle Style"),
};

static const u8 *const sNuzMenuNames[MENUITEM_NUZ_COUNT] =
{
    [MENUITEM_NUZ_LOSSES]     = COMPOUND_STRING("Losses"),
    [MENUITEM_NUZ_ENCOUNTERS] = COMPOUND_STRING("Encounters"),
    [MENUITEM_NUZ_FLOW]       = COMPOUND_STRING("Run Flow"),
};

static const u8 *const sNuzLossNames[] =
{
    [MENUITEM_NUZ_FAINT] = COMPOUND_STRING("Faint"),
    [MENUITEM_NUZ_WIPE]  = COMPOUND_STRING("Wipe Rule"),
};

static const u8 *const sNuzEncNames[] =
{
    [MENUITEM_NUZ_CATCH]  = COMPOUND_STRING("Catch"),
    [MENUITEM_NUZ_DUPE]   = COMPOUND_STRING("Dupe"),
    [MENUITEM_NUZ_STATIC] = COMPOUND_STRING("Static"),
    [MENUITEM_NUZ_SHINY]  = COMPOUND_STRING("Shiny"),
};

static const u8 *const sNuzFlowNames[] =
{
    [MENUITEM_NUZ_GRACE] = COMPOUND_STRING("Grace"),
    [MENUITEM_NUZ_NICK]  = COMPOUND_STRING("Nickname"),
    [MENUITEM_NUZ_RESET] = COMPOUND_STRING("Resets"),
};

static const u8 sText_Off[] = _("Off");
static const u8 sText_None[] = _("None");
static const u8 sText_Random[] = _("Random");
static const u8 sText_OnePerBattle[] = _("1/Battle");
static const u8 sText_HeldOnly[] = _("Held Only");
static const u8 sText_Graveyard[] = _("Graveyard");
static const u8 sText_LockSlot[] = _("Lock Slot");
static const u8 sText_Release[] = _("Release");
static const u8 sText_Continue[] = _("Continue");
static const u8 sText_RunOver[] = _("Run Over");
static const u8 sText_Mapsec[] = _("Mapsec");
static const u8 sText_Badge[] = _("Badge");
static const u8 sText_Exact[] = _("Exact");
static const u8 sText_Family[] = _("Family");
static const u8 sText_FamSkip[] = _("Fam. Skip");
static const u8 sText_Bonus[] = _("Bonus");
static const u8 sText_Zone[] = _("Zone");
static const u8 sText_GiftOnly[] = _("Gift Only");
static const u8 sText_Banned[] = _("Banned");
static const u8 sText_CatchOnly[] = _("Catch Only");
static const u8 sText_CatchUse[] = _("Catch+Use");
static const u8 sText_Immortal[] = _("Immortal");
static const u8 sText_PokeBall[] = _("Poke Ball");
static const u8 sText_Rival[] = _("Rival");
static const u8 sText_FirstGym[] = _("1ST Gym");
static const u8 sText_Forced[] = _("Forced");
static const u8 sText_Prompt[] = _("Prompt");
static const u8 sText_Auto[] = _("Auto");

static const u8 *const sBattleItemChoices[] =
{
    sText_Classic, sText_OnePerBattle, sText_HeldOnly, sText_Off,
};
static const u8 *const sFaintChoices[] =
{
    sText_Normal, sText_Graveyard, sText_LockSlot, sText_Release,
};
static const u8 *const sWipeChoices[] =
{
    sText_Normal, sText_Continue, sText_RunOver,
};
static const u8 *const sCatchChoices[] =
{
    sText_Off, sText_Mapsec, sText_Zone, sText_Badge,
};
static const u8 *const sDupeChoices[] =
{
    sText_Off, sText_Exact, sText_Family, sText_FamSkip,
};
static const u8 *const sStaticChoices[] =
{
    sText_Bonus, sText_Zone, sText_GiftOnly, sText_Banned,
};
static const u8 *const sShinyChoices[] =
{
    sText_Off, sText_CatchOnly, sText_CatchUse, sText_Immortal,
};
static const u8 *const sGraceChoices[] =
{
    sText_None, sText_PokeBall, sText_Rival, sText_FirstGym,
};
static const u8 *const sNickChoices[] =
{
    sText_Classic, sText_Forced, sText_Random,
};
static const u8 *const sResetChoices[] =
{
    sText_Off, sText_Prompt, sText_Auto,
};

// - JJJJ12 - Description panel text
// --- Option descriptions (max 3 lines, ~180px) ---

static const u8 sDesc_SceneOn[] = _("Show battle animations.");
static const u8 sDesc_SceneOff[] = _("Skip battle animations.");
static const u8 *const sBattleSceneDescs[] = { sDesc_SceneOn, sDesc_SceneOff };

static const u8 sDesc_BattleSpClassic[] = _("Normal battle text and attack timing.");
static const u8 sDesc_BattleSpFast[] = _("Faster battle text and attack timing.");
static const u8 *const sBattleSpeedDescs[] = { sDesc_BattleSpClassic, sDesc_BattleSpFast };

static const u8 sDesc_TextSlow[] = _("Text prints slowly.");
static const u8 sDesc_TextFast[] = _("Text prints quickly.");
static const u8 sDesc_TextInstant[] = _("Text appears all at once.");
static const u8 *const sTextSpeedDescs[] = { sDesc_TextSlow, sDesc_TextFast, sDesc_TextInstant };

static const u8 sDesc_BtnNormal[] = _("L and R scroll the bag and pages.");
static const u8 sDesc_BtnLR[] = _("L and R also work as A and B.");
static const u8 sDesc_BtnLA[] = _("L also presses A.");
static const u8 *const sButtonModeDescs[] = { sDesc_BtnNormal, sDesc_BtnLR, sDesc_BtnLA };

static const u8 sDesc_RunBToRun[] = _("Hold B to run. Tap B to walk.");
static const u8 sDesc_RunBToWalk[] = _("You run by default. Hold B to walk.");
static const u8 *const sRunDescs[] = { sDesc_RunBToRun, sDesc_RunBToWalk };

static const u8 sDesc_SoundMono[] = _("Sound plays in mono.");
static const u8 sDesc_SoundStereo[] = _("Sound plays in stereo.");
static const u8 *const sSoundDescs[] = { sDesc_SoundMono, sDesc_SoundStereo };

static const u8 sDesc_MuteOff[] = _("Music and sound effects play.");
static const u8 sDesc_MuteOn[] = _("All sounds are silenced.");
static const u8 *const sMuteDescs[] = { sDesc_MuteOff, sDesc_MuteOn };

static const u8 sDesc_VolFull[] = _("Music and sound effects play at full volume.");
static const u8 sDesc_VolQuiet[] = _("Music and sound effects play at 25 percent.");
static const u8 sDesc_VolSfxLow[] = _("Sound effects play at 25 percent. Music stays full.");
static const u8 sDesc_VolMusicLow[] = _("Music plays at 25 percent. Sound effects stay full.");
static const u8 *const sVolumeDescs[] = { sDesc_VolFull, sDesc_VolQuiet, sDesc_VolSfxLow, sDesc_VolMusicLow };

static const u8 sDesc_FrameType[] = _("Choose the window border style.");
// Edit this line anytime — shown under {PKMN} FOLLOWER in Appearance.
static const u8 sDesc_FollowerOn[] = _("Your lead {PKMN} walks behind you.");
static const u8 sDesc_FollowerOff[] = _("Hide the overworld {PKMN} follower.");
static const u8 sDesc_FollowerSmart[] = _("Hide inside buildings.");
static const u8 *const sFollowerDescs[] = { sDesc_FollowerOn, sDesc_FollowerOff, sDesc_FollowerSmart };

static const u8 sDesc_ShinyClassic[] = _("No change to shiny chance.");
static const u8 sDesc_Shiny8x[] = _("Shiny chance is 8 times higher.");
static const u8 sDesc_Shiny32x[] = _("Shiny chance is 32 times higher.");
static const u8 sDesc_Shiny128x[] = _("Shiny chance is 128 times higher.");
static const u8 *const sShinyOddsDescs[] =
{
    sDesc_ShinyClassic, sDesc_Shiny8x, sDesc_Shiny32x, sDesc_Shiny128x,
};

static const u8 sDesc_OwWildOff[] = _("Wild encounters start battles as usual.");
static const u8 sDesc_OwWildOn[] = _("Wilds appear in the overworld before battle. Experimental.");
static const u8 *const sOwWildDescs[] = { sDesc_OwWildOff, sDesc_OwWildOn };

static const u8 sDesc_ShopNormal[] = _("Standard shop prices.");
static const u8 sDesc_ShopM75[] = _("Shop prices are cut by 75%.");
static const u8 sDesc_ShopM50[] = _("Shop prices are cut by 50%.");
static const u8 sDesc_ShopP50[] = _("Shop prices are raised by 50%.");
static const u8 sDesc_ShopP100[] = _("Shop prices are doubled.");
static const u8 sDesc_ShopP150[] = _("Shop prices are raised by 150%.");
static const u8 sDesc_ShopP200[] = _("Shop prices are tripled.");
static const u8 sDesc_ShopFree[] = _("Items in shops cost nothing.");
static const u8 *const sShopDescs[] =
{
    [0] = sDesc_ShopNormal,
    [1] = sDesc_ShopM75,
    [2] = sDesc_ShopM50,
    [3] = sDesc_ShopP50,
    [4] = sDesc_ShopP100,
    [5] = sDesc_ShopP150,
    [6] = sDesc_ShopP200,
    [7] = sDesc_ShopFree,
};

static const u8 sDesc_AiClassic[] = _("Stock trainer AI.");
static const u8 sDesc_AiRookie[] = _("Trainers play poorly.");
static const u8 sDesc_AiNovice[] = _("Trainers play a bit softer.");
static const u8 sDesc_AiAverage[] = _("Trainers use solid basic play.");
static const u8 sDesc_AiExperienced[] = _("Trainers play smarter.");
static const u8 sDesc_AiVeteran[] = _("Trainers play very well.");
static const u8 sDesc_AiExpert[] = _("Trainers play very smart. Wild pokemon avoid bad moves.");
static const u8 sDesc_AiSelfLoathing[] = _("Trainers read locked actions. Wilds and legendaries fight back.");
static const u8 *const sAiDescs[] =
{
    sDesc_AiClassic, sDesc_AiRookie, sDesc_AiNovice, sDesc_AiAverage,
    sDesc_AiExperienced, sDesc_AiVeteran, sDesc_AiExpert, sDesc_AiSelfLoathing,
};

static const u8 sDesc_LvlCasual[] = _("Enemy levels are scaled well below the chosen base.");
static const u8 sDesc_LvlRookie[] = _("Enemy levels are scaled to you, only much lower.");
static const u8 sDesc_LvlNovice[] = _("Enemy levels are a scaled to you, only lower.");
static const u8 sDesc_LvlAverage[] = _("Enemy levels are scaled to roughly your level.");
static const u8 sDesc_LvlExperienced[] = _("Enemy levels are scaled to you, only a bit higher.");
static const u8 sDesc_LvlVeteran[] = _("Enemy levels are scaled to you, only much higher.");
static const u8 sDesc_LvlExpert[] = _("Enemy levels are scaled to you, only very high.");
static const u8 sDesc_LvlLegendary[] = _("Enemy levels are scaled above the chosen base.");
static const u8 *const sLevelDescs[] =
{
    sDesc_LvlCasual, sDesc_LvlRookie, sDesc_LvlNovice, sDesc_LvlAverage,
    sDesc_LvlExperienced, sDesc_LvlVeteran, sDesc_LvlExpert, sDesc_LvlLegendary,
};

static const u8 sDesc_ScalePartyAvg[] = _("Uses the average party level.");
static const u8 sDesc_ScaleWeighted[] = _("Uses the party average, raised toward the highest level.");
static const u8 sDesc_ScaleBadges[] = _("Sets scaling from the current region's badge count.");
static const u8 sDesc_ScaleHighest[] = _("Uses your party's highest level.");
static const u8 *const sEnemyScaleDescs[] =
{
    sDesc_ScalePartyAvg, sDesc_ScaleWeighted, sDesc_ScaleBadges, sDesc_ScaleHighest,
};

static const u8 sDesc_ItemsClassic[] = _("Bag and held items work as usual. Poke Balls are always allowed.");
static const u8 sDesc_ItemsOne[] = _("One bag item per battle. Poke Balls are not counted.");
static const u8 sDesc_ItemsHeld[] = _("No bag items. Held items still work. Poke Balls still work.");
static const u8 sDesc_ItemsOff[] = _("Held items do nothing and cannot be given. Bag items blocked.");
static const u8 *const sBattleItemDescs[] = { sDesc_ItemsClassic, sDesc_ItemsOne, sDesc_ItemsHeld, sDesc_ItemsOff };

static const u8 sDesc_XpShareOff[] = _("Only battlers and Exp. Share holders gain XP.");
static const u8 sDesc_XpShareOn[] = _("Living party members split battle XP, from 50% down to 30%.");
static const u8 sDesc_XpShareWeighted[] = _("Active and battling {PKMN} get 50%. Others share a smaller cut.");
static const u8 sDesc_XpShareLowest[] = _("Active {PKMN} and the lowest-level member each get 50%.");
static const u8 *const sXpShareDescs[] = { sDesc_XpShareOff, sDesc_XpShareOn, sDesc_XpShareWeighted, sDesc_XpShareLowest };

static const u8 sDesc_XpSmooth[] = _("XP scales with level gap. Mild drop-off when you outlevel foes.");
static const u8 sDesc_XpSteep[] = _("XP scales hard with level gap. Overleveling earns almost nothing.");
static const u8 sDesc_XpClassic[] = _("Stock XP with modern level scaling.");
static const u8 sDesc_XpFlat[] = _("Stock XP with no level scaling.");
static const u8 *const sXpRateDescs[] = { sDesc_XpSmooth, sDesc_XpSteep, sDesc_XpClassic, sDesc_XpFlat };

static const u8 sDesc_CapClassic[] = _("No Options hard cap. Uses the game's default level cap rules.");
static const u8 sDesc_CapRookie[] = _("Caps levels at 19 plus 6 per badge.");
static const u8 sDesc_CapNovice[] = _("Caps levels at 18 plus 6 per badge.");
static const u8 sDesc_CapAverage[] = _("Caps levels at 17 plus 6 per badge.");
static const u8 sDesc_CapExperienced[] = _("Caps levels at 16 plus 6 per badge.");
static const u8 sDesc_CapVeteran[] = _("Caps levels at 15 plus 6 per badge.");
static const u8 sDesc_CapExpert[] = _("Caps levels at 14 plus 6 per badge.");
static const u8 *const sXpCapDescs[] =
{
    sDesc_CapClassic, sDesc_CapRookie, sDesc_CapNovice, sDesc_CapAverage,
    sDesc_CapExperienced, sDesc_CapVeteran, sDesc_CapExpert,
};

static const u8 sDesc_PlClassic[] = _("Player Level is off. No catch, shop, or friendship perks.");
static const u8 sDesc_PlFast[] = _("Player Level is on. XP awards are doubled.");
static const u8 sDesc_PlNormal[] = _("Player Level is on. Earn perks as you rank up.");
static const u8 sDesc_PlComplete[] = _("Player Level starts at max with all perks unlocked.");
static const u8 *const sPlayerLevelDescs[] = { sDesc_PlClassic, sDesc_PlFast, sDesc_PlNormal, sDesc_PlComplete };

static const u8 sDesc_GrindClassic[] = _("Gain XP through battles.");
static const u8 sDesc_GrindCandy[] = _("Rare Candy is always free in shops.");
static const u8 sDesc_GrindCandyEv[] = _("Free Rare Candy, vitamins, and feathers always in shops.");
static const u8 sDesc_GrindFreeTrain[] = _("Update stats in party menu, all train items free in shops.");
static const u8 *const sGrindDescs[] =
{
    sDesc_GrindClassic, sDesc_GrindCandy, sDesc_GrindCandyEv, sDesc_GrindFreeTrain,
};

static const u8 sDesc_EnemyClassic[] = _("Regular trainers keep their stock parties.");
static const u8 sDesc_EnemySeeded[] = _("Regular trainers get type and tier matches. Same party each fight.");
static const u8 sDesc_EnemyDynamic[] = _("Regular trainers get type and tier matches. Fresh party each fight.");
static const u8 sDesc_EnemyRandom[] = _("Regular trainers pull any wild family of similar strength for their roster.");
static const u8 *const sEnemyRosterDescs[] =
{
    sDesc_EnemyClassic, sDesc_EnemySeeded, sDesc_EnemyDynamic, sDesc_EnemyRandom,
};

static const u8 sDesc_BossClassic[] = _("Gym Leaders and bosses keep their classic parties.");
static const u8 sDesc_BossSeeded[] = _("Bosses rosters are pulled from a lineup. Seeded has lower variance.");
static const u8 sDesc_BossDynamic[] = _("Bosses rosters are pulled from a lineup. Dynamic has high varinace.");
static const u8 *const sBossRosterDescs[] = { sDesc_BossClassic, sDesc_BossSeeded, sDesc_BossDynamic };

static const u8 sDesc_StatClassic[] = _("Stock base stats and evolution methods.");
static const u8 sDesc_StatRebalanced[] = _("Rebalanced base stats and evolution methods.");
static const u8 *const sStatEvolveDescs[] = { sDesc_StatClassic, sDesc_StatRebalanced };

static const u8 sDesc_GimmickZOn[] = _("Z-Moves can be used in battle.");
static const u8 sDesc_GimmickZOff[] = _("Z-Moves cannot be used.");
static const u8 *const sGimmickZDescs[] = { sDesc_GimmickZOff, sDesc_GimmickZOn };

static const u8 sDesc_GimmickMOff[] = _("Mega Evolution cannot be used.");
static const u8 sDesc_GimmickMOn[] = _("Mega Evolution can be used in battle.");
static const u8 sDesc_GimmickMPermanent[] = _("Mega forms stay after battle until this setting is changed.");
static const u8 *const sGimmickMDescs[] = { sDesc_GimmickMOff, sDesc_GimmickMOn, sDesc_GimmickMPermanent };
static const u8 sText_GimmickPermanent[] = _("Permanent");
static const u8 *const sGimmickMLabels[] = { gText_MuteOff, gText_MuteOn, sText_GimmickPermanent };

static const u8 sDesc_GimmickDOn[] = _("Dynamax and Gigantamax can be used in battle.");
static const u8 sDesc_GimmickDOff[] = _("Dynamax and Gigantamax cannot be used.");
static const u8 *const sGimmickDDescs[] = { sDesc_GimmickDOff, sDesc_GimmickDOn };

static const u8 sDesc_GimmickTOff[] = _("Terastallization cannot be used.");
static const u8 sDesc_GimmickTOn[] = _("Terastallization can be used in battle.");
static const u8 sDesc_GimmickTRefresh[] = _("Recharges Terastallize after each battle.");
static const u8 *const sGimmickTDescs[] = { sDesc_GimmickTOff, sDesc_GimmickTOn, sDesc_GimmickTRefresh };
static const u8 sText_GimmickRefresh[] = _("Refresh");
static const u8 *const sGimmickTLabels[] = { gText_MuteOff, gText_MuteOn, sText_GimmickRefresh };

enum
{
    GIMMICK_OPT_OFF = 0,
    GIMMICK_OPT_ON = 1,
    GIMMICK_OPT_MEGA_PERMANENT = 2,
    GIMMICK_OPT_TERA_REFRESH = 2,
};

static const u8 sDesc_FaintNormal[] = _("Fainted Pokemon can be healed as usual.");
static const u8 sDesc_FaintGrave[] = _("Fainted Pokemon are sent to the PC and locked there.");
static const u8 sDesc_FaintLock[] = _("Fainted Pokemon stay in the party and cannot be healed.");
static const u8 sDesc_FaintRelease[] = _("Fainted Pokemon cannot be revived, and are released.");
static const u8 *const sFaintDescs[] = { sDesc_FaintNormal, sDesc_FaintGrave, sDesc_FaintLock, sDesc_FaintRelease };

static const u8 sDesc_WipeNormal[] = _("Blacking out heals you at a Pokemon Center.");
static const u8 sDesc_WipeContinue[] = _("Wiping empties the party to the PC. Continue with Box members.");
static const u8 sDesc_WipeOver[] = _("Blacking out ends the run.");
static const u8 *const sWipeDescs[] = { sDesc_WipeNormal, sDesc_WipeContinue, sDesc_WipeOver };

static const u8 sDesc_CatchOff[] = _("Unlimited catches.");
static const u8 sDesc_CatchMap[] = _("One catch per table. Land, water, and fishing share it.");
static const u8 sDesc_CatchZone[] = _("One catch per biome or zone.");
static const u8 sDesc_CatchBadge[] = _("One catch per badge.");
static const u8 *const sCatchDescs[] = { sDesc_CatchOff, sDesc_CatchMap, sDesc_CatchZone, sDesc_CatchBadge };

static const u8 sDesc_DupeOff[] = _("Duplicates can be caught.");
static const u8 sDesc_DupeExact[] = _("A species you own is skipped, and the next encounter is allowed.");
static const u8 sDesc_DupeFamily[] = _("An evolution family you own is skipped, and the next is allowed.");
static const u8 sDesc_DupeSkip[] = _("A family you own is skipped, and that encounter is still used.");
static const u8 *const sDupeDescs[] = { sDesc_DupeOff, sDesc_DupeExact, sDesc_DupeFamily, sDesc_DupeSkip };

static const u8 sDesc_StaticBonus[] = _("Static Pokemon and gifts do not use your catch slot.");
static const u8 sDesc_StaticZone[] = _("Static Pokemon and gifts count for the area you were in.");
static const u8 sDesc_StaticGift[] = _("Gifts allowed. Static and trades are not.");
static const u8 sDesc_StaticBanned[] = _("No statics, gifts, or trades after the starter.");
static const u8 *const sStaticDescs[] = { sDesc_StaticBonus, sDesc_StaticZone, sDesc_StaticGift, sDesc_StaticBanned };

static const u8 sDesc_ShinyOff[] = _("Shinies follow the other Nuzlocke rules.");
static const u8 sDesc_ShinyCatch[] = _("A later shiny can be caught, then it is sent to the PC.");
static const u8 sDesc_ShinyUse[] = _("Shinies ignore the first-encounter rule and can be used.");
static const u8 sDesc_ShinyImm[] = _("Shinies can be revived after they faint.");
static const u8 *const sShinyDescs[] = { sDesc_ShinyOff, sDesc_ShinyCatch, sDesc_ShinyUse, sDesc_ShinyImm };

static const u8 sDesc_GraceNone[] = _("Fainting rules apply from the start.");
static const u8 sDesc_GraceBall[] = _("Fainting rules wait until you have a Poke Ball.");
static const u8 sDesc_GraceRival[] = _("Fainting rules wait until your rival battle starts.");
static const u8 sDesc_GraceGym[] = _("Fainting rules wait until you enter the first Gym.");
static const u8 *const sGraceDescs[] = { sDesc_GraceNone, sDesc_GraceBall, sDesc_GraceRival, sDesc_GraceGym };

static const u8 sDesc_NickClassic[] = _("Nickname prompt works as usual.");
static const u8 sDesc_NickForced[] = _("The nickname screen opens on its own.");
static const u8 sDesc_NickRandom[] = _("Catches and gifts get a random nickname.");
static const u8 *const sNickDescs[] = { sDesc_NickClassic, sDesc_NickForced, sDesc_NickRandom };

static const u8 sDesc_ResetOff[] = _("A lost run returns to the title screen.");
static const u8 sDesc_ResetPrompt[] = _("A lost run asks before sending you back to the school.");
static const u8 sDesc_ResetAuto[] = _("A lost run returns you to the school with these settings.");
static const u8 *const sResetDescs[] = { sDesc_ResetOff, sDesc_ResetPrompt, sDesc_ResetAuto };

static const u8 *const sShopPriceStrings[] =
{
    [0] = sText_Normal,
    [1] = sText_ShopMinus75,
    [2] = sText_ShopMinus50,
    [3] = sText_ShopPlus50,
    [4] = sText_ShopPlus100,
    [5] = sText_ShopPlus150,
    [6] = sText_ShopPlus200,
    [7] = sText_ShopFree,
};

static const u8 sShopPriceCycle[] = { 1, 2, 0, 3, 4, 5, 6, 7 };
#define SHOP_PRICE_OPTION_COUNT (sizeof(sShopPriceCycle) / sizeof(sShopPriceCycle[0]))

static const u8 *const sBossRosterStrings[] =
{
    sText_Classic,
    sText_Seeded,
    sText_Dynamic
};

static const u8 *const sEnemyRosterStrings[] =
{
    sText_Classic,
    sText_Seeded,
    sText_Dynamic,
    sText_RandomWild
};

static const u8 *const sWildEncounterStrings[] =
{
    [WILD_ENCOUNTER_CLASSIC]        = sText_Classic,
    [WILD_ENCOUNTER_EXPANDED]       = sText_Expanded,
    [WILD_ENCOUNTER_HABITAT]        = sText_Habitat,
    [WILD_ENCOUNTER_RANDOM]         = sText_RandomWild,
    [WILD_ENCOUNTER_HABITAT_LEGEND] = sText_HabLegend,
    [WILD_ENCOUNTER_HABITAT_ALL]    = sText_HabAll,
    [WILD_ENCOUNTER_RANDOM_LEGEND]  = sText_RndLegend,
    [WILD_ENCOUNTER_RANDOM_ALL]     = sText_RndAll,
};

// - OOOO1 - Wild table mode order
// Menu order. Stored values 0-3 stay where older saves put them.
static const u8 sWildEncounterOrder[] =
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

static const u8 sDesc_WildClassic[] = _("Stock wild encounter tables for each area.");
static const u8 sDesc_WildExpanded[] = _("Expanded wild encounter tables for each area. Gens 1-9.");
static const u8 sDesc_WildHabitat[] = _("Any Pokemon appears in a sensible zone.");
static const u8 sDesc_WildRandom[] = _("Any family can roll. No legends or mythics.");
static const u8 sDesc_WildHabLegend[] = _("Habitat system. No mythical.");
static const u8 sDesc_WildHabAll[] = _("Habitat system. All Pokemon.");
static const u8 sDesc_WildRndLegend[] = _("Random system. No Mythical.");
static const u8 sDesc_WildRndAll[] = _("Random system. All Pokemon.");
static const u8 *const sWildEncounterDescs[] =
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

static const u8 sDesc_WeightsOn[] = _("Weighted tiers and table slots. Weaker are more common.");
static const u8 sDesc_WeightsOff[] = _("Equal odds for each avalable Pokemon in the pool.");
static const u8 *const sWildWeightDescs[] =
{
    sDesc_WeightsOn,
    sDesc_WeightsOff,
};

static const u8 sText_GenNum4[] = _("4");
static const u8 sText_GenNum5[] = _("5");
static const u8 sText_GenNum6[] = _("6");
static const u8 sText_GenNum7[] = _("7");
static const u8 sText_GenNum8[] = _("8");
static const u8 sText_GenNum9[] = _("9");
static const u8 *const sGen1ToStrings[] =
{
    [GEN1_TO_3] = sText_GenNum4,
    [GEN1_TO_4] = sText_GenNum4,
    [GEN1_TO_5] = sText_GenNum5,
    [GEN1_TO_6] = sText_GenNum6,
    [GEN1_TO_7] = sText_GenNum7,
    [GEN1_TO_8] = sText_GenNum8,
    [GEN1_TO_9] = sText_GenNum9,
};

static const u8 sDesc_Gen1To[] = _("Allow this generation range for future encounters.");
static const u8 sDesc_PhysSpecOn[] = _("Moves use their Physical or Special category.");
static const u8 sDesc_PhysSpecOff[] = _("Category follows the move's type, Gens 1 through 3 style.");
static const u8 sText_Shift[] = _("Shift");
static const u8 sText_Set[] = _("Set");
static const u8 sDesc_BattleStyleShift[] = _("You may switch POKéMON after a foe faints.");
static const u8 sDesc_BattleStyleSet[] = _("You keep the same POKéMON after a foe faints.");
static const u8 *const sBattleStyleDescs[] = { sDesc_BattleStyleShift, sDesc_BattleStyleSet };
static const u8 *const sPhysSpecDescs[] =
{
    [PHYS_SPEC_OFF] = sDesc_PhysSpecOff,
    [PHYS_SPEC_ON]  = sDesc_PhysSpecOn,
};

static u8 StepWildEncounter(u8 mode, int step)
{
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sWildEncounterOrder); i++)
    {
        if (sWildEncounterOrder[i] == mode)
            break;
    }
    if (i >= ARRAY_COUNT(sWildEncounterOrder))
        return WILD_ENCOUNTER_HABITAT;
    if (step > 0 && i + 1 < ARRAY_COUNT(sWildEncounterOrder))
        return sWildEncounterOrder[i + 1];
    if (step < 0 && i > 0)
        return sWildEncounterOrder[i - 1];
    return mode;
}

static const u8 *const sBattleSpeedStrings[] =
{
    sText_Classic,
    sText_Fast,
};

static const u8 *const sPlayerLevelStrings[] =
{
    sText_Classic,
    sText_Fast,
    sText_Normal,
    sText_Complete,
};

static const u8 *const sGrindStrings[] =
{
    sText_Classic,
    sText_Candy,
    sText_CandyEv,
    sText_FreeTrain,
};

static const u8 *const sShinyOddsStrings[] =
{
    sText_ShinyOff,
    sText_Shiny8x,
    sText_Shiny32x,
    sText_Shiny128x,
};

static const u8 *const sXpShareStrings[] =
{
    sText_DescOff,
    sText_DescOn,
    sText_Weighted,
    sText_Lowest,
};

static const u8 sText_FollowerOn[] = _("On");
static const u8 sText_FollowerSmart[] = _("Smart");
static const u8 *const sFollowerStrings[] =
{
    sText_FollowerOn,
    sText_DescOff,
    sText_FollowerSmart,
};

static const u8 sText_VolFull[] = _("Full");
static const u8 sText_VolQuiet[] = _("Quiet");
static const u8 sText_VolSfxLow[] = _("SFX Low");
static const u8 sText_VolMusicLow[] = _("Music Low");
static const u8 *const sVolumeStrings[] =
{
    sText_VolFull,
    sText_VolQuiet,
    sText_VolSfxLow,
    sText_VolMusicLow,
};

static const u8 *const sXpRateStrings[] =
{
    sText_Smooth,
    sText_Steep,
    sText_Classic,
    sText_Flat,
};

static const u8 *const sRunShoesStrings[] =
{
    sText_RunBToRun,
    sText_RunBToWalk,
};

static const u8 *const sStatEvolveStrings[] =
{
    sText_Classic,
    sText_Rebalanced
};

static const u8 *const sDifficultyStrings[] =
{
    sText_Classic,
    sText_Rookie,
    sText_Novice,
    sText_Average,
    sText_Experienced,
    sText_Veteran,
    sText_Expert,
    sText_Custom
};

static const u8 *const sAiDifficultyStrings[] =
{
    sText_Classic,
    sText_Rookie,
    sText_Novice,
    sText_Average,
    sText_Experienced,
    sText_Veteran,
    sText_Expert,
    sText_Legendary
};

static const u8 *const sLevelStrings[] =
{
    sText_Casual,
    sText_Rookie,
    sText_Novice,
    sText_Average,
    sText_Experienced,
    sText_Veteran,
    sText_Expert,
    sText_LevelLegendary
};

static const u8 *const sEnemyScaleStrings[] =
{
    sText_PartyAvg,
    sText_Weighted,
    sText_Badges,
    sText_Highest
};

static const struct WindowTemplate sOptionMenuWinTemplates[] =
{
    [WIN_HEADER] = {
        .bg = 1,
        .tilemapLeft = 2,
        .tilemapTop = 1,
        .width = 26,
        .height = 2,
        .paletteNum = 1,
        .baseBlock = 2
    },
    [WIN_OPTIONS] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 5,
        .width = 26,
        .height = 14,
        .paletteNum = 1,
        .baseBlock = 0x36
    },
    DUMMY_WIN_TEMPLATE
};

static const struct BgTemplate sOptionMenuBgTemplates[] =
{
    {
        .bg = 1,
        .charBaseIndex = 1,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 0,
        .charBaseIndex = 1,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    }
};

static const u16 sOptionMenuBg_Pal[] = {RGB(17, 18, 31)};

static void MainCB2(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

// - JJJJ5 - Difficulty menu drawing
static void DrawDifficultyChoice(const u8 *text, u8 y)
{
    FillWindowPixelRect(WIN_OPTIONS, PIXEL_FILL(1), 104, y, 104, 16);
    AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, text, 104, y, TEXT_SKIP_DRAW, NULL);
}

static void DrawMenuItemLabels(const u8 *const *names, u8 count)
{
    u8 i;

    for (i = 0; i < count; i++)
        AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, names[i], 8, (i * 16) + 1, TEXT_SKIP_DRAW, NULL);
}

static const u8 *DescFrom(const u8 *const *descs, u8 count, u8 level)
{
    if (level >= count)
        level = 0;
    return descs[level];
}

// - JJJJ12 - Pick the description for the selected option
static const u8 *TryGetOptionDescription(u8 menu, u8 item, u8 level)
{
    switch (menu)
    {
    case DESC_MENU_GAMESPEED:
        switch (item)
        {
        case MENUITEM_GS_SCENE: return DescFrom(sBattleSceneDescs, ARRAY_COUNT(sBattleSceneDescs), level);
        case MENUITEM_GS_BATTLE: return DescFrom(sBattleSpeedDescs, ARRAY_COUNT(sBattleSpeedDescs), level);
        case MENUITEM_GS_TEXT: return DescFrom(sTextSpeedDescs, ARRAY_COUNT(sTextSpeedDescs), level);
        }
        break;
    case DESC_MENU_CONTROLS:
        switch (item)
        {
        case MENUITEM_CTRL_BUTTON: return DescFrom(sButtonModeDescs, ARRAY_COUNT(sButtonModeDescs), level);
        case MENUITEM_CTRL_RUN: return DescFrom(sRunDescs, ARRAY_COUNT(sRunDescs), level);
        }
        break;
    case DESC_MENU_SOUND:
        switch (item)
        {
        case MENUITEM_SND_SOUND: return DescFrom(sSoundDescs, ARRAY_COUNT(sSoundDescs), level);
        case MENUITEM_SND_MUTE: return DescFrom(sMuteDescs, ARRAY_COUNT(sMuteDescs), level);
        case MENUITEM_SND_VOLUME: return DescFrom(sVolumeDescs, ARRAY_COUNT(sVolumeDescs), level);
        }
        break;
    case DESC_MENU_APPEARANCE:
        switch (item)
        {
        case MENUITEM_APP_FRAME: return sDesc_FrameType;
        case MENUITEM_APP_FOLLOWER: return DescFrom(sFollowerDescs, ARRAY_COUNT(sFollowerDescs), level);
        case MENUITEM_APP_SHINY_ODDS: return DescFrom(sShinyOddsDescs, ARRAY_COUNT(sShinyOddsDescs), level);
        case MENUITEM_APP_OW_WILD: return DescFrom(sOwWildDescs, ARRAY_COUNT(sOwWildDescs), level);
        }
        break;
    case DESC_MENU_DIFFICULTY:
        switch (item)
        {
        case MENUITEM_DIFF_SHOP: return DescFrom(sShopDescs, ARRAY_COUNT(sShopDescs), level);
        case MENUITEM_DIFF_AI: return DescFrom(sAiDescs, ARRAY_COUNT(sAiDescs), level);
        case MENUITEM_DIFF_LEVEL: return DescFrom(sLevelDescs, ARRAY_COUNT(sLevelDescs), level);
        case MENUITEM_DIFF_ITEMS: return DescFrom(sBattleItemDescs, ARRAY_COUNT(sBattleItemDescs), level);
        }
        break;
    case DESC_MENU_EXPERIENCE:
        switch (item)
        {
        case MENUITEM_XPRATE_RATE: return DescFrom(sXpRateDescs, ARRAY_COUNT(sXpRateDescs), level);
        case MENUITEM_XPRATE_SHARE: return DescFrom(sXpShareDescs, ARRAY_COUNT(sXpShareDescs), level);
        }
        break;
    case DESC_MENU_LEVELING:
        switch (item)
        {
        case MENUITEM_EXP_CAP: return DescFrom(sXpCapDescs, ARRAY_COUNT(sXpCapDescs), level);
        case MENUITEM_EXP_PLAYERLEVEL: return DescFrom(sPlayerLevelDescs, ARRAY_COUNT(sPlayerLevelDescs), level);
        case MENUITEM_EXP_GRIND: return DescFrom(sGrindDescs, ARRAY_COUNT(sGrindDescs), level);
        case MENUITEM_EXP_ENEMY_SCALE: return DescFrom(sEnemyScaleDescs, ARRAY_COUNT(sEnemyScaleDescs), level);
        }
        break;
    case DESC_MENU_ENCOUNTERS:
        switch (item)
        {
        case MENUITEM_ENC_WILD: return DescFrom(sWildEncounterDescs, ARRAY_COUNT(sWildEncounterDescs), level);
        case MENUITEM_ENC_ENEMY: return DescFrom(sEnemyRosterDescs, ARRAY_COUNT(sEnemyRosterDescs), level);
        case MENUITEM_ENC_BOSS: return DescFrom(sBossRosterDescs, ARRAY_COUNT(sBossRosterDescs), level);
        case MENUITEM_ENC_WEIGHTS: return DescFrom(sWildWeightDescs, ARRAY_COUNT(sWildWeightDescs), level);
        }
        break;
    case DESC_MENU_DATA:
        switch (item)
        {
        case MENUITEM_DATA_STAT_EVOLVE: return DescFrom(sStatEvolveDescs, ARRAY_COUNT(sStatEvolveDescs), level);
        case MENUITEM_DATA_GEN1TO: return sDesc_Gen1To;
        case MENUITEM_DATA_PHYSPEC: return DescFrom(sPhysSpecDescs, ARRAY_COUNT(sPhysSpecDescs), level);
        case MENUITEM_DATA_BATTLE_STYLE: return DescFrom(sBattleStyleDescs, ARRAY_COUNT(sBattleStyleDescs), level);
        }
        break;
    case DESC_MENU_GIMMICKS:
        switch (item)
        {
        case MENUITEM_GIM_ZMOVES: return DescFrom(sGimmickZDescs, ARRAY_COUNT(sGimmickZDescs), level);
        case MENUITEM_GIM_MEGA: return DescFrom(sGimmickMDescs, ARRAY_COUNT(sGimmickMDescs), level);
        case MENUITEM_GIM_DYNAMAX: return DescFrom(sGimmickDDescs, ARRAY_COUNT(sGimmickDDescs), level);
        case MENUITEM_GIM_TERA: return DescFrom(sGimmickTDescs, ARRAY_COUNT(sGimmickTDescs), level);
        }
        break;
    case DESC_MENU_NUZ_LOSSES:
        if (item == MENUITEM_NUZ_FAINT)
            return DescFrom(sFaintDescs, ARRAY_COUNT(sFaintDescs), level);
        if (item == MENUITEM_NUZ_WIPE)
            return DescFrom(sWipeDescs, ARRAY_COUNT(sWipeDescs), level);
        break;
    case DESC_MENU_NUZ_ENCOUNTERS:
        switch (item)
        {
        case MENUITEM_NUZ_CATCH: return DescFrom(sCatchDescs, ARRAY_COUNT(sCatchDescs), level);
        case MENUITEM_NUZ_DUPE: return DescFrom(sDupeDescs, ARRAY_COUNT(sDupeDescs), level);
        case MENUITEM_NUZ_STATIC: return DescFrom(sStaticDescs, ARRAY_COUNT(sStaticDescs), level);
        case MENUITEM_NUZ_SHINY: return DescFrom(sShinyDescs, ARRAY_COUNT(sShinyDescs), level);
        }
        break;
    case DESC_MENU_NUZ_FLOW:
        switch (item)
        {
        case MENUITEM_NUZ_GRACE: return DescFrom(sGraceDescs, ARRAY_COUNT(sGraceDescs), level);
        case MENUITEM_NUZ_NICK: return DescFrom(sNickDescs, ARRAY_COUNT(sNickDescs), level);
        case MENUITEM_NUZ_RESET: return DescFrom(sResetDescs, ARRAY_COUNT(sResetDescs), level);
        }
        break;
    }
    return NULL;
}

static void SetOptionDescriptionMenu(u8 menuId, const u8 *const *itemNames, u8 exitIndex)
{
    sDescMenu = menuId;
    sDescItemNames = itemNames;
    sDescExitIndex = exitIndex;
}

static const u8 *GetSelectedOptionLevelName(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;

    switch (sDescMenu)
    {
    case DESC_MENU_GAMESPEED:
        switch (selection)
        {
        case MENUITEM_GS_SCENE:
            return gTasks[taskId].tBattleSceneOff ? sText_DescOff : sText_DescOn;
        case MENUITEM_GS_BATTLE:
            return sBattleSpeedStrings[gTasks[taskId].tBattleSpeed];
        case MENUITEM_GS_TEXT:
            switch (TextSpeedMenuIndex(gTasks[taskId].tTextSpeed))
            {
            case 0: return sText_DescSlow;
            case 1: return sText_DescFast;
            default: return sText_DescInstant;
            }
        }
        break;
    case DESC_MENU_CONTROLS:
        switch (selection)
        {
        case MENUITEM_CTRL_BUTTON:
            switch (gTasks[taskId].tButtonMode)
            {
            case OPTIONS_BUTTON_MODE_LR: return sText_DescLR;
            case OPTIONS_BUTTON_MODE_L_EQUALS_A: return sText_DescLA;
            default: return sText_DescNormal;
            }
        case MENUITEM_CTRL_RUN:
            return sRunShoesStrings[gTasks[taskId].tRunShoes];
        }
        break;
    case DESC_MENU_SOUND:
        switch (selection)
        {
        case MENUITEM_SND_SOUND:
            return gTasks[taskId].tSound ? sText_DescStereo : sText_DescMono;
        case MENUITEM_SND_MUTE:
            return sMute ? sText_DescOn : sText_DescOff;
        case MENUITEM_SND_VOLUME:
            return sVolumeStrings[sVolume];
        }
        break;
    case DESC_MENU_APPEARANCE:
        switch (selection)
        {
        case MENUITEM_APP_FOLLOWER:
            return sFollowerStrings[sFollowers];
        case MENUITEM_APP_SHINY_ODDS:
            return sShinyOddsStrings[sShinyOdds];
        case MENUITEM_APP_OW_WILD:
            return sOwWild ? sText_DescOn : sText_DescOff;
        default:
            return sText_DescDash;
        }
    case DESC_MENU_DIFFICULTY:
        switch (selection)
        {
        case MENUITEM_DIFF_SHOP:
            return sShopPriceStrings[gTasks[taskId].tDiffShop];
        case MENUITEM_DIFF_AI:
            return sAiDifficultyStrings[gTasks[taskId].tDiffAI];
        case MENUITEM_DIFF_LEVEL:
            return sLevelStrings[gTasks[taskId].tDiffLevel];
        case MENUITEM_DIFF_ITEMS:
            return sBattleItemChoices[sBattleItems];
        }
        break;
    case DESC_MENU_NUZ_LOSSES:
        if (selection == MENUITEM_NUZ_FAINT)
            return sFaintChoices[gNuzlockeSave.faint];
        return sWipeChoices[gNuzlockeSave.wipe];
    case DESC_MENU_NUZ_ENCOUNTERS:
        switch (selection)
        {
        case MENUITEM_NUZ_CATCH: return sCatchChoices[gNuzlockeSave.catchClause];
        case MENUITEM_NUZ_DUPE: return sDupeChoices[gNuzlockeSave.dupe];
        case MENUITEM_NUZ_STATIC: return sStaticChoices[gNuzlockeSave.staticGift];
        case MENUITEM_NUZ_SHINY: return sShinyChoices[gNuzlockeSave.shiny];
        }
        break;
    case DESC_MENU_NUZ_FLOW:
        switch (selection)
        {
        case MENUITEM_NUZ_GRACE: return sGraceChoices[gNuzlockeSave.grace];
        case MENUITEM_NUZ_NICK: return sNickChoices[gNuzlockeSave.nickname];
        case MENUITEM_NUZ_RESET: return sResetChoices[gNuzlockeSave.resets];
        }
        break;
    case DESC_MENU_EXPERIENCE:
        switch (selection)
        {
        case MENUITEM_XPRATE_RATE:
            return sXpRateStrings[sXpRate];
        case MENUITEM_XPRATE_SHARE:
            return sXpShareStrings[sXpShare];
        }
        break;
    case DESC_MENU_LEVELING:
        switch (selection)
        {
        case MENUITEM_EXP_CAP:
            return sDifficultyStrings[sXpCap];
        case MENUITEM_EXP_PLAYERLEVEL:
            return sPlayerLevelStrings[gTasks[taskId].tPlayerLevelMode];
        case MENUITEM_EXP_GRIND:
            return sGrindStrings[sGrindMode];
        case MENUITEM_EXP_ENEMY_SCALE:
            return sEnemyScaleStrings[sEnemyLvlScale];
        }
        break;
    case DESC_MENU_ENCOUNTERS:
        switch (selection)
        {
        case MENUITEM_ENC_WILD:
            if (gTasks[taskId].tWildEncounter < ARRAY_COUNT(sWildEncounterStrings))
                return sWildEncounterStrings[gTasks[taskId].tWildEncounter];
            return sWildEncounterStrings[WILD_ENCOUNTER_HABITAT];
        case MENUITEM_ENC_ENEMY:
            return sEnemyRosterStrings[gTasks[taskId].tEnemyRosters];
        case MENUITEM_ENC_BOSS:
            return sBossRosterStrings[gTasks[taskId].tDiffBossRosters];
        case MENUITEM_ENC_WEIGHTS:
            return sWildWeightsOff ? sText_DescOff : sText_DescOn;
        }
        break;
    case DESC_MENU_DATA:
        switch (selection)
        {
        case MENUITEM_DATA_STAT_EVOLVE:
            return sStatEvolveStrings[gTasks[taskId].tDiffStatEvolve];
        case MENUITEM_DATA_GEN1TO:
            if (sGen1To <= GEN1_TO_MENU_MAX)
                return sGen1ToStrings[sGen1To];
            return sGen1ToStrings[GEN1_TO_9];
        case MENUITEM_DATA_PHYSPEC:
            return sPhysSpecSplit ? sText_DescOn : sText_DescOff;
        case MENUITEM_DATA_BATTLE_STYLE:
            return sBattleStyle ? sText_Set : sText_Shift;
        }
        break;
    case DESC_MENU_GIMMICKS:
        switch (selection)
        {
        case MENUITEM_GIM_ZMOVES: return sGimmickZMoves ? sText_DescOn : sText_DescOff;
        case MENUITEM_GIM_MEGA:
            if (sGimmickMega == GIMMICK_OPT_MEGA_PERMANENT)
                return sText_GimmickPermanent;
            return sGimmickMega ? sText_DescOn : sText_DescOff;
        case MENUITEM_GIM_DYNAMAX: return sGimmickDynamax ? sText_DescOn : sText_DescOff;
        case MENUITEM_GIM_TERA:
            if (sGimmickTera == GIMMICK_OPT_TERA_REFRESH)
                return sText_GimmickRefresh;
            return sGimmickTera ? sText_DescOn : sText_DescOff;
        }
        break;
    }

    return sText_DescDash;
}

static u8 GetSelectedOptionLevelIndex(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;

    switch (sDescMenu)
    {
    case DESC_MENU_GAMESPEED:
        switch (selection)
        {
        case MENUITEM_GS_SCENE: return gTasks[taskId].tBattleSceneOff;
        case MENUITEM_GS_BATTLE: return gTasks[taskId].tBattleSpeed;
        case MENUITEM_GS_TEXT: return TextSpeedMenuIndex(gTasks[taskId].tTextSpeed);
        }
        break;
    case DESC_MENU_CONTROLS:
        switch (selection)
        {
        case MENUITEM_CTRL_BUTTON: return gTasks[taskId].tButtonMode;
        case MENUITEM_CTRL_RUN: return gTasks[taskId].tRunShoes;
        }
        break;
    case DESC_MENU_SOUND:
        switch (selection)
        {
        case MENUITEM_SND_SOUND: return gTasks[taskId].tSound;
        case MENUITEM_SND_MUTE: return sMute;
        case MENUITEM_SND_VOLUME: return sVolume;
        default: return 0;
        }
    case DESC_MENU_APPEARANCE:
        switch (selection)
        {
        case MENUITEM_APP_FOLLOWER: return sFollowers;
        case MENUITEM_APP_SHINY_ODDS: return sShinyOdds;
        case MENUITEM_APP_OW_WILD: return sOwWild;
        default: return 0;
        }
    case DESC_MENU_GIMMICKS:
        switch (selection)
        {
        case MENUITEM_GIM_ZMOVES: return sGimmickZMoves;
        case MENUITEM_GIM_MEGA: return sGimmickMega;
        case MENUITEM_GIM_DYNAMAX: return sGimmickDynamax;
        case MENUITEM_GIM_TERA: return sGimmickTera;
        }
        break;
    case DESC_MENU_DIFFICULTY:
        switch (selection)
        {
        case MENUITEM_DIFF_SHOP: return gTasks[taskId].tDiffShop;
        case MENUITEM_DIFF_AI: return gTasks[taskId].tDiffAI;
        case MENUITEM_DIFF_LEVEL: return gTasks[taskId].tDiffLevel;
        case MENUITEM_DIFF_ITEMS: return sBattleItems;
        }
        break;
    case DESC_MENU_NUZ_LOSSES:
        return (selection == MENUITEM_NUZ_FAINT) ? gNuzlockeSave.faint : gNuzlockeSave.wipe;
    case DESC_MENU_NUZ_ENCOUNTERS:
        switch (selection)
        {
        case MENUITEM_NUZ_CATCH: return gNuzlockeSave.catchClause;
        case MENUITEM_NUZ_DUPE: return gNuzlockeSave.dupe;
        case MENUITEM_NUZ_STATIC: return gNuzlockeSave.staticGift;
        case MENUITEM_NUZ_SHINY: return gNuzlockeSave.shiny;
        }
        break;
    case DESC_MENU_NUZ_FLOW:
        switch (selection)
        {
        case MENUITEM_NUZ_GRACE: return gNuzlockeSave.grace;
        case MENUITEM_NUZ_NICK: return gNuzlockeSave.nickname;
        case MENUITEM_NUZ_RESET: return gNuzlockeSave.resets;
        }
        break;
    case DESC_MENU_EXPERIENCE:
        switch (selection)
        {
        case MENUITEM_XPRATE_RATE: return sXpRate;
        case MENUITEM_XPRATE_SHARE: return sXpShare;
        }
        break;
    case DESC_MENU_LEVELING:
        switch (selection)
        {
        case MENUITEM_EXP_CAP: return sXpCap;
        case MENUITEM_EXP_PLAYERLEVEL: return gTasks[taskId].tPlayerLevelMode;
        case MENUITEM_EXP_GRIND: return sGrindMode;
        case MENUITEM_EXP_ENEMY_SCALE: return sEnemyLvlScale;
        }
        break;
    case DESC_MENU_ENCOUNTERS:
        switch (selection)
        {
        case MENUITEM_ENC_WILD: return gTasks[taskId].tWildEncounter;
        case MENUITEM_ENC_ENEMY: return gTasks[taskId].tEnemyRosters;
        case MENUITEM_ENC_BOSS: return gTasks[taskId].tDiffBossRosters;
        case MENUITEM_ENC_WEIGHTS: return sWildWeightsOff;
        }
        break;
    case DESC_MENU_DATA:
        switch (selection)
        {
        case MENUITEM_DATA_STAT_EVOLVE:
            return gTasks[taskId].tDiffStatEvolve;
        case MENUITEM_DATA_GEN1TO:
            return sGen1To;
        case MENUITEM_DATA_PHYSPEC:
            return sPhysSpecSplit;
        case MENUITEM_DATA_BATTLE_STYLE:
            return sBattleStyle;
        }
        break;
    }

    return 0;
}

// - JJJJ12 - Draw the description panel
static void DrawOptionDescription(u8 taskId)
{
    u8 buf[96];
    u8 *ptr;
    u8 selection;
    const u8 *custom;

    FillWindowPixelRect(WIN_OPTIONS, PIXEL_FILL(1), 0, OPTION_DESC_Y - 1, 208, OPTION_DESC_HEIGHT);

    if (sDescMenu == DESC_MENU_NONE || sDescItemNames == NULL)
        return;

    selection = gTasks[taskId].tMenuSelection;
    if (selection == sDescExitIndex)
        return;

    custom = TryGetOptionDescription(sDescMenu, selection, GetSelectedOptionLevelIndex(taskId));
    if (custom != NULL)
    {
        StringCopy(buf, custom);
    }
    else
    {
        // Placeholder formula: <SETTING> at <LEVEL>
        ptr = StringCopy(buf, sText_DescOpen);
        ptr = StringAppend(ptr, sDescItemNames[selection]);
        ptr = StringAppend(ptr, sText_DescMid);
        ptr = StringAppend(ptr, GetSelectedOptionLevelName(taskId));
        StringAppend(ptr, sText_DescClose);
    }

    BreakStringAutomatic(buf, OPTION_DESC_MAX_WIDTH, OPTION_DESC_MAX_LINES, FONT_NORMAL, HIDE_SCROLL_PROMPT);
    AddTextPrinterParameterized4(WIN_OPTIONS, FONT_NORMAL, 8, OPTION_DESC_Y, 0, OPTION_DESC_LINE_SPACING, sOptionDescColors, TEXT_SKIP_DRAW, buf);
}

static void RefreshOptionDescription(u8 taskId)
{
    DrawOptionDescription(taskId);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_GFX);
}

static bool8 ProcessVerticalCursor(u8 taskId, u8 lastIndex)
{
    u8 currentSelection = gTasks[taskId].tMenuSelection;

    if (JOY_NEW(DPAD_UP))
    {
        if (currentSelection > 0)
            gTasks[taskId].tMenuSelection--;
        else
            gTasks[taskId].tMenuSelection = lastIndex;
        HighlightOptionMenuItem(gTasks[taskId].tMenuSelection);
        if (sDescMenu != DESC_MENU_NONE)
            RefreshOptionDescription(taskId);
        return TRUE;
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        if (currentSelection < lastIndex)
            gTasks[taskId].tMenuSelection++;
        else
            gTasks[taskId].tMenuSelection = 0;
        HighlightOptionMenuItem(gTasks[taskId].tMenuSelection);
        if (sDescMenu != DESC_MENU_NONE)
            RefreshOptionDescription(taskId);
        return TRUE;
    }
    return FALSE;
}

// - JJJJ3 - Open the Options menu
void CB2_InitOptionMenu(void)
{
    switch (gMain.state)
    {
    default:
    case 0:
        SetVBlankCallback(NULL);
        gMain.state++;
        break;
    case 1:
        DmaClearLarge16(3, (void *)(VRAM), VRAM_SIZE, 0x1000);
        DmaClear32(3, OAM, OAM_SIZE);
        DmaClear16(3, PLTT, PLTT_SIZE);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sOptionMenuBgTemplates, ARRAY_COUNT(sOptionMenuBgTemplates));
        ChangeBgX(0, 0, BG_COORD_SET);
        ChangeBgY(0, 0, BG_COORD_SET);
        ChangeBgX(1, 0, BG_COORD_SET);
        ChangeBgY(1, 0, BG_COORD_SET);
        ChangeBgX(2, 0, BG_COORD_SET);
        ChangeBgY(2, 0, BG_COORD_SET);
        ChangeBgX(3, 0, BG_COORD_SET);
        ChangeBgY(3, 0, BG_COORD_SET);
        InitWindows(sOptionMenuWinTemplates);
        DeactivateAllTextPrinters();
        SetGpuReg(REG_OFFSET_WIN0H, 0);
        SetGpuReg(REG_OFFSET_WIN0V, 0);
        SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG0);
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_CLR);
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_DARKEN);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        SetGpuReg(REG_OFFSET_BLDY, 4);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        ShowBg(1);
        gMain.state++;
        break;
    case 2:
        ResetPaletteFade();
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        gMain.state++;
        break;
    case 3:
        LoadBgTiles(1, GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->tiles, 0x120, 0x1A2);
        gMain.state++;
        break;
    case 4:
        LoadPalette(sOptionMenuBg_Pal, BG_PLTT_ID(0), sizeof(sOptionMenuBg_Pal));
        LoadPalette(GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->pal, BG_PLTT_ID(7), PLTT_SIZE_4BPP);
        gMain.state++;
        break;
    case 5:
        LoadPalette(sOptionMenuText_Pal, BG_PLTT_ID(1), sizeof(sOptionMenuText_Pal));
        gMain.state++;
        break;
    case 6:
        PutWindowTilemap(WIN_HEADER);
        DrawHeaderText(gText_Option);
        gMain.state++;
        break;
    case 7:
        gMain.state++;
        break;
    case 8:
        PutWindowTilemap(WIN_OPTIONS);
        FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
        gMain.state++;
        __attribute__((fallthrough));
    case 9:
        DrawBgWindowFrames();
        gMain.state++;
        break;
    case 10:
    {
        u8 taskId = CreateTask(Task_OptionMenuFadeIn, 0);

        if (gSaveBlock2Ptr->optionsTextSpeed == OPTIONS_TEXT_SPEED_MID)
            gSaveBlock2Ptr->optionsTextSpeed = OPTIONS_TEXT_SPEED_FAST;

        // - JJJJ2 - Preload saved options into the menu
        gTasks[taskId].tTextSpeed = gSaveBlock2Ptr->optionsTextSpeed;
        gTasks[taskId].tBattleSceneOff = gSaveBlock2Ptr->optionsBattleSceneOff;
        gTasks[taskId].tEnemyRosters = gSaveBlock2Ptr->enemyRosters;
        gTasks[taskId].tSound = gSaveBlock2Ptr->optionsSound;
        gTasks[taskId].tButtonMode = gSaveBlock2Ptr->optionsButtonMode;
        gTasks[taskId].tWindowFrameType = gSaveBlock2Ptr->optionsWindowFrameType;
        gTasks[taskId].tBattleSpeed = gSaveBlock2Ptr->optionsBattleSpeed;
        gTasks[taskId].tRunShoes = gSaveBlock2Ptr->optionsRunShoes;
        gTasks[taskId].tPlayerLevelMode = gSaveBlock2Ptr->playerLevelMode;
        sMute = gSaveBlock2Ptr->optionsMute;
        MigrateOptionsVolume();
        sVolume = gSaveBlock3Ptr->optionsVolume;
        if (sVolume > OPTIONS_VOLUME_MUSIC_LOW)
            sVolume = OPTIONS_VOLUME_FULL;
        // One-time migrate followers from legacy SaveBlock2 bit into SaveBlock3.
        if (!gSaveBlock3Ptr->followersMigrated)
        {
            gSaveBlock3Ptr->optionsFollowers = gSaveBlock2Ptr->optionsFollowersLegacy
                ? OPTIONS_FOLLOWERS_OFF
                : OPTIONS_FOLLOWERS_ON;
            gSaveBlock3Ptr->followersMigrated = TRUE;
        }
        sFollowers = gSaveBlock3Ptr->optionsFollowers;
        if (sFollowers > OPTIONS_FOLLOWERS_SMART)
            sFollowers = OPTIONS_FOLLOWERS_ON;
        sShinyOdds = gSaveBlock3Ptr->shinyOdds;
        if (sShinyOdds > OPTIONS_SHINY_128X)
            sShinyOdds = OPTIONS_SHINY_CLASSIC;
        sOwWild = gSaveBlock2Ptr->overworldWild;
        sGimmickZMoves = gSaveBlock2Ptr->gimmickZMoves;
        sGimmickMega = gSaveBlock2Ptr->gimmickMega;
        if (sGimmickMega && gSaveBlock3Ptr->gimmickMegaPermanent)
            sGimmickMega = GIMMICK_OPT_MEGA_PERMANENT;
        sGimmickDynamax = gSaveBlock2Ptr->gimmickDynamax;
        sGimmickTera = gSaveBlock2Ptr->gimmickTera;
        if (sGimmickTera && gSaveBlock3Ptr->gimmickTeraRefresh)
            sGimmickTera = GIMMICK_OPT_TERA_REFRESH;
        UpdateHeaderExitHintMode(gTasks[taskId].tButtonMode);
        gTasks[taskId].tDiffShop = gSaveBlock2Ptr->diffShop;
        gTasks[taskId].tDiffAI = gSaveBlock2Ptr->diffAI;
        gTasks[taskId].tDiffLevel = gSaveBlock2Ptr->diffLevel;
        gTasks[taskId].tDiffBossRosters = gSaveBlock2Ptr->diffBossRosters;
        gTasks[taskId].tWildEncounter = GetWildEncounterMode();
        if (gTasks[taskId].tWildEncounter >= WILD_ENCOUNTER_COUNT)
            gTasks[taskId].tWildEncounter = WILD_ENCOUNTER_HABITAT;
        gTasks[taskId].tDiffStatEvolve = gSaveBlock2Ptr->diffStatEvolve;
        sPrevStatEvolve = gSaveBlock2Ptr->diffStatEvolve;
        sBattleItems = gSaveBlock2Ptr->battleItems;
        if (sBattleItems > NUZ_ITEMS_OFF)
            sBattleItems = NUZ_ITEMS_CLASSIC;
        sWildWeightsOff = gSaveBlock2Ptr->wildWeightsOff;
        sGen1To = gSaveBlock3Ptr->gen1To;
        if (sGen1To > GEN1_TO_MENU_MAX)
            sGen1To = GEN1_TO_9;
        else if (sGen1To < GEN1_TO_MENU_MIN)
            sGen1To = GEN1_TO_MENU_MIN;
        sPhysSpecSplit = gSaveBlock3Ptr->physSpecSplit;
        sBattleStyle = gSaveBlock2Ptr->optionsBattleStyle;
        if (sBattleStyle > OPTIONS_BATTLE_STYLE_SET)
            sBattleStyle = OPTIONS_BATTLE_STYLE_SHIFT;
        sXpRate = gSaveBlock2Ptr->xpRate;
        sXpCap = gSaveBlock2Ptr->xpCap;
        EnsureEnemyLvlScale();
        sEnemyLvlScale = gSaveBlock2Ptr->enemyLvlScale;
        if (sEnemyLvlScale >= ENEMY_LVL_SCALE_COUNT)
            sEnemyLvlScale = ENEMY_LVL_WEIGHTED;
        sGrindMode = gSaveBlock3Ptr->grindMode;
        sXpShare = gSaveBlock3Ptr->xpShare;
        if (sXpShare > OPTIONS_XP_SHARE_LOWEST)
            sXpShare = OPTIONS_XP_SHARE_OFF;
        if (sGrindMode > OPTIONS_GRIND_FREE_TRAIN)
            sGrindMode = OPTIONS_GRIND_CLASSIC;
        sRootSelection = 0;
        sGameplaySelection = 0;

        Task_ShowRootMenu(taskId);
        gMain.state++;
        break;
    }
    case 11:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB);
        SetMainCallback2(MainCB2);
        return;
    }
}

static void Task_OptionMenuFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_RootMenuProcessInput;
}

// - JJJJ10 - Root Options menu
static void Task_ShowRootMenu(u8 taskId)
{
    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    DrawHeaderText(gText_Option);
    SetOptionDescriptionMenu(DESC_MENU_NONE, NULL, 0);
    DrawMenuItemLabels(sRootMenuNames, MENUITEM_ROOT_COUNT);

    // - JJJJ11 / JJJJ7 - Locked Gameplay
    if (gSaveBlock2Ptr->isDifficultyLocked)
        DrawDifficultyChoice(sText_Locked, (MENUITEM_ROOT_GAMEPLAY * 16) + 1);

    gTasks[taskId].tMenuSelection = sRootSelection;
    HighlightOptionMenuItem(gTasks[taskId].tMenuSelection);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
    gTasks[taskId].func = Task_RootMenuProcessInput;
}

// - WWWW - Game Speed page
static void Task_ShowGameSpeedMenu(u8 taskId)
{
    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    DrawHeaderText(sText_HdrGameSpeed);
    SetOptionDescriptionMenu(DESC_MENU_GAMESPEED, sGameSpeedNames, 0xFF);
    DrawMenuItemLabels(sGameSpeedNames, MENUITEM_GS_COUNT);
    BattleScene_DrawChoices(gTasks[taskId].tBattleSceneOff);
    BattleSpeed_DrawChoices(gTasks[taskId].tBattleSpeed);
    TextSpeed_DrawChoices(gTasks[taskId].tTextSpeed);
    gTasks[taskId].tMenuSelection = 0;
    HighlightOptionMenuItem(0);
    DrawOptionDescription(taskId);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
    gTasks[taskId].func = Task_GameSpeedMenuProcessInput;
}

// - NNNN3 - Controls page
static void Task_ShowControlsMenu(u8 taskId)
{
    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    DrawHeaderText(sText_HdrControls);
    SetOptionDescriptionMenu(DESC_MENU_CONTROLS, sControlsNames, 0xFF);
    DrawMenuItemLabels(sControlsNames, MENUITEM_CTRL_COUNT);
    ButtonMode_DrawChoices(gTasks[taskId].tButtonMode);
    RunShoes_DrawChoices(gTasks[taskId].tRunShoes);
    gTasks[taskId].tMenuSelection = 0;
    HighlightOptionMenuItem(0);
    DrawOptionDescription(taskId);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
    gTasks[taskId].func = Task_ControlsMenuProcessInput;
}

// - JJJJ13 - Audio page
static void Task_ShowSoundMenu(u8 taskId)
{
    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    DrawHeaderText(sText_HdrSound);
    SetOptionDescriptionMenu(DESC_MENU_SOUND, sSoundMenuNames, 0xFF);
    DrawMenuItemLabels(sSoundMenuNames, MENUITEM_SND_COUNT);
    Sound_DrawChoices(gTasks[taskId].tSound);
    Mute_DrawChoices(sMute);
    Volume_DrawChoices(sVolume);
    gTasks[taskId].tMenuSelection = 0;
    HighlightOptionMenuItem(0);
    DrawOptionDescription(taskId);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
    gTasks[taskId].func = Task_SoundMenuProcessInput;
}

static void Task_ShowAppearanceMenu(u8 taskId)
{
    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    DrawHeaderText(sText_HdrAppearance);
    SetOptionDescriptionMenu(DESC_MENU_APPEARANCE, sAppearanceNames, 0xFF);
    DrawMenuItemLabels(sAppearanceNames, MENUITEM_APP_COUNT);
    FrameType_DrawChoices(gTasks[taskId].tWindowFrameType);
    Followers_DrawChoices(sFollowers);
    ShinyOdds_DrawChoices(sShinyOdds);
    OwWild_DrawChoices(sOwWild);
    gTasks[taskId].tMenuSelection = 0;
    HighlightOptionMenuItem(0);
    DrawOptionDescription(taskId);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
    gTasks[taskId].func = Task_AppearanceMenuProcessInput;
}

// - JJJJ10 - Gameplay hub
static void Task_ShowGameplayMenu(u8 taskId)
{
    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    DrawHeaderText(sText_HdrGameplay);
    SetOptionDescriptionMenu(DESC_MENU_NONE, NULL, 0);
    DrawMenuItemLabels(sGameplayNames, MENUITEM_GP_COUNT);
    gTasks[taskId].tMenuSelection = sGameplaySelection;
    HighlightOptionMenuItem(gTasks[taskId].tMenuSelection);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
    gTasks[taskId].func = Task_GameplayMenuProcessInput;
}

// - JJJJ5 - Draw the difficulty menu
static void Task_ShowDifficultyMenu(u8 taskId)
{
    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    DrawHeaderText(sText_HdrDifficulty);
    SetOptionDescriptionMenu(DESC_MENU_DIFFICULTY, sDiffMenuNames, 0xFF);
    DrawMenuItemLabels(sDiffMenuNames, MENUITEM_DIFF_COUNT);
    DiffShop_DrawChoices(gTasks[taskId].tDiffShop);
    DiffAI_DrawChoices(gTasks[taskId].tDiffAI);
    DiffLevel_DrawChoices(gTasks[taskId].tDiffLevel);
    DrawDifficultyChoice(sBattleItemChoices[sBattleItems], (MENUITEM_DIFF_ITEMS * 16) + 1);
    gTasks[taskId].tMenuSelection = 0;
    HighlightOptionMenuItem(0);
    DrawOptionDescription(taskId);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
    gTasks[taskId].func = Task_DifficultyMenuProcessInput;
}

// - GGGG5 - Experience page
static void Task_ShowExperienceMenu(u8 taskId)
{
    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    DrawHeaderText(sText_HdrExperience);
    SetOptionDescriptionMenu(DESC_MENU_EXPERIENCE, sXpShareMenuNames, 0xFF);
    DrawMenuItemLabels(sXpShareMenuNames, MENUITEM_XPRATE_COUNT);
    XpRate_DrawChoices(sXpRate);
    XpShare_DrawChoices(sXpShare);
    gTasks[taskId].tMenuSelection = 0;
    HighlightOptionMenuItem(0);
    DrawOptionDescription(taskId);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
    gTasks[taskId].func = Task_ExperienceMenuProcessInput;
}

// - HHHH1 / UUUU1 / GGGG7 - Leveling page
static void Task_ShowLevelingMenu(u8 taskId)
{
    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    DrawHeaderText(sText_HdrLeveling);
    SetOptionDescriptionMenu(DESC_MENU_LEVELING, sExpMenuNames, 0xFF);
    DrawMenuItemLabels(sExpMenuNames, MENUITEM_EXP_COUNT);
    XpCap_DrawChoices(sXpCap);
    PlayerLevel_DrawChoices(gTasks[taskId].tPlayerLevelMode);
    Grind_DrawChoices(sGrindMode);
    EnemyScale_DrawChoices(sEnemyLvlScale);
    gTasks[taskId].tMenuSelection = 0;
    HighlightOptionMenuItem(0);
    DrawOptionDescription(taskId);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
    gTasks[taskId].func = Task_LevelingMenuProcessInput;
}

// - VVVV4 / OOOO1 - Options Encounters menu (wild / enemy rosters / boss / weights)
static void Task_ShowEncountersMenu(u8 taskId)
{
    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    DrawHeaderText(sText_HdrEncounters);
    SetOptionDescriptionMenu(DESC_MENU_ENCOUNTERS, sEncMenuNames, 0xFF);
    DrawMenuItemLabels(sEncMenuNames, MENUITEM_ENC_COUNT);
    DiffWild_DrawChoices(gTasks[taskId].tWildEncounter);
    EnemyRosters_DrawChoices(gTasks[taskId].tEnemyRosters);
    DiffBoss_DrawChoices(gTasks[taskId].tDiffBossRosters);
    DrawDifficultyChoice(sWildWeightsOff ? sText_DescOff : sText_DescOn, (MENUITEM_ENC_WEIGHTS * 16) + 1);
    gTasks[taskId].tMenuSelection = 0;
    HighlightOptionMenuItem(0);
    DrawOptionDescription(taskId);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
    gTasks[taskId].func = Task_EncountersMenuProcessInput;
}

// - XXXX3 - Options > Gameplay > Data page
static void Task_ShowDataMenu(u8 taskId)
{
    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    DrawHeaderText(sText_HdrData);
    SetOptionDescriptionMenu(DESC_MENU_DATA, sDataMenuNames, 0xFF);
    DrawMenuItemLabels(sDataMenuNames, MENUITEM_DATA_COUNT);
    DiffStatEvolve_DrawChoices(gTasks[taskId].tDiffStatEvolve);
    Gen1To_DrawChoices(sGen1To);
    PhysSpec_DrawChoices(sPhysSpecSplit);
    BattleStyle_DrawChoices(sBattleStyle);
    gTasks[taskId].tMenuSelection = 0;
    HighlightOptionMenuItem(0);
    DrawOptionDescription(taskId);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
    gTasks[taskId].func = Task_DataMenuProcessInput;
}

// - JJJJ14 - Gameplay Gimmicks submenu (Z / Mega / D-G Max / Tera)
static void Task_ShowGimmicksMenu(u8 taskId)
{
    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    DrawHeaderText(sText_HdrGimmicks);
    SetOptionDescriptionMenu(DESC_MENU_GIMMICKS, sGimmickMenuNames, 0xFF);
    DrawMenuItemLabels(sGimmickMenuNames, MENUITEM_GIM_COUNT);
    GimmickToggle_DrawChoices(sGimmickZMoves, MENUITEM_GIM_ZMOVES);
    GimmickTriple_DrawChoices(sGimmickMega, MENUITEM_GIM_MEGA, sGimmickMLabels);
    GimmickToggle_DrawChoices(sGimmickDynamax, MENUITEM_GIM_DYNAMAX);
    GimmickTriple_DrawChoices(sGimmickTera, MENUITEM_GIM_TERA, sGimmickTLabels);
    gTasks[taskId].tMenuSelection = 0;
    HighlightOptionMenuItem(0);
    DrawOptionDescription(taskId);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
    gTasks[taskId].func = Task_GimmicksMenuProcessInput;
}

// - YYYY - Nuzlocke hub
static void Task_ShowNuzlockeMenu(u8 taskId)
{
    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    DrawHeaderText(sText_HdrNuzlocke);
    SetOptionDescriptionMenu(DESC_MENU_NONE, NULL, 0);
    DrawMenuItemLabels(sNuzMenuNames, MENUITEM_NUZ_COUNT);
    gTasks[taskId].tMenuSelection = sNuzSelection;
    HighlightOptionMenuItem(sNuzSelection);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
    gTasks[taskId].func = Task_NuzlockeMenuProcessInput;
}

static void ShowNuzLeaf(u8 taskId, const u8 *header, u8 descMenu, const u8 *const *names, u8 count)
{
    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    DrawHeaderText(header);
    SetOptionDescriptionMenu(descMenu, names, 0xFF);
    DrawMenuItemLabels(names, count);
    gTasks[taskId].tMenuSelection = 0;
    HighlightOptionMenuItem(0);
}

static void Task_ShowNuzLossesMenu(u8 taskId)
{
    ShowNuzLeaf(taskId, sText_HdrNuzLosses, DESC_MENU_NUZ_LOSSES, sNuzLossNames, MENUITEM_NUZ_LOSS_COUNT);
    DrawDifficultyChoice(sFaintChoices[gNuzlockeSave.faint], (MENUITEM_NUZ_FAINT * 16) + 1);
    DrawDifficultyChoice(sWipeChoices[gNuzlockeSave.wipe], (MENUITEM_NUZ_WIPE * 16) + 1);
    DrawOptionDescription(taskId);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
    gTasks[taskId].func = Task_NuzLossesMenuProcessInput;
}

static void Task_ShowNuzEncountersMenu(u8 taskId)
{
    ShowNuzLeaf(taskId, sText_HdrEncounters, DESC_MENU_NUZ_ENCOUNTERS, sNuzEncNames, MENUITEM_NUZ_ENC_COUNT);
    DrawDifficultyChoice(sCatchChoices[gNuzlockeSave.catchClause], (MENUITEM_NUZ_CATCH * 16) + 1);
    DrawDifficultyChoice(sDupeChoices[gNuzlockeSave.dupe], (MENUITEM_NUZ_DUPE * 16) + 1);
    DrawDifficultyChoice(sStaticChoices[gNuzlockeSave.staticGift], (MENUITEM_NUZ_STATIC * 16) + 1);
    DrawDifficultyChoice(sShinyChoices[gNuzlockeSave.shiny], (MENUITEM_NUZ_SHINY * 16) + 1);
    DrawOptionDescription(taskId);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
    gTasks[taskId].func = Task_NuzEncountersMenuProcessInput;
}

static void Task_ShowNuzFlowMenu(u8 taskId)
{
    ShowNuzLeaf(taskId, sText_HdrNuzFlow, DESC_MENU_NUZ_FLOW, sNuzFlowNames, MENUITEM_NUZ_FLOW_COUNT);
    DrawDifficultyChoice(sGraceChoices[gNuzlockeSave.grace], (MENUITEM_NUZ_GRACE * 16) + 1);
    DrawDifficultyChoice(sNickChoices[gNuzlockeSave.nickname], (MENUITEM_NUZ_NICK * 16) + 1);
    DrawDifficultyChoice(sResetChoices[gNuzlockeSave.resets], (MENUITEM_NUZ_RESET * 16) + 1);
    DrawOptionDescription(taskId);
    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
    gTasks[taskId].func = Task_NuzFlowMenuProcessInput;
}

// - JJJJ10 - Open a nested Options page
static void Task_RootMenuProcessInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;

    if (TryOptionExitShortcut(taskId))
        return;

    // - JJJJ11 - Root B or Exit leaves settings
    if (JOY_NEW(B_BUTTON) || (JOY_NEW(A_BUTTON) && selection == MENUITEM_ROOT_EXIT))
    {
        PlaySE(SE_SELECT);
        gTasks[taskId].func = Task_OptionMenuSave;
        return;
    }

    if (ProcessVerticalCursor(taskId, MENUITEM_ROOT_EXIT))
        return;

    if (JOY_NEW(A_BUTTON))
    {
        switch (selection)
        {
        case MENUITEM_ROOT_GAMESPEED:
            PlaySE(SE_SELECT);
            sRootSelection = selection;
            Task_ShowGameSpeedMenu(taskId);
            break;
        case MENUITEM_ROOT_CONTROLS:
            PlaySE(SE_SELECT);
            sRootSelection = selection;
            Task_ShowControlsMenu(taskId);
            break;
        case MENUITEM_ROOT_SOUND:
            PlaySE(SE_SELECT);
            sRootSelection = selection;
            Task_ShowSoundMenu(taskId);
            break;
        case MENUITEM_ROOT_APPEARANCE:
            PlaySE(SE_SELECT);
            sRootSelection = selection;
            Task_ShowAppearanceMenu(taskId);
            break;
        case MENUITEM_ROOT_EXPERIENCE:
            PlaySE(SE_SELECT);
            sRootSelection = selection;
            Task_ShowExperienceMenu(taskId);
            break;
        case MENUITEM_ROOT_GAMEPLAY:
            if (gSaveBlock2Ptr->isDifficultyLocked)
            {
                PlaySE(SE_BOO);
            }
            else
            {
                PlaySE(SE_SELECT);
                sRootSelection = selection;
                sGameplaySelection = 0;
                Task_ShowGameplayMenu(taskId);
            }
            break;
        }
        return;
    }

}

static void Task_GameSpeedMenuProcessInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;
    int step;
    bool8 redrawn = FALSE;
    u8 previousOption;

    if (TryOptionExitShortcut(taskId))
        return;

    // - JJJJ11 - B backs up a level
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Task_ShowRootMenu(taskId);
        return;
    }
    if (ProcessVerticalCursor(taskId, MENUITEM_GS_COUNT - 1))
        return;

    if (!(JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT)))
        return;

    step = JOY_NEW(DPAD_RIGHT) ? 1 : -1;
    switch (selection)
    {
    case MENUITEM_GS_SCENE:
        previousOption = gTasks[taskId].tBattleSceneOff;
        gTasks[taskId].tBattleSceneOff = BattleScene_ProcessInput(gTasks[taskId].tBattleSceneOff);
        if (previousOption != gTasks[taskId].tBattleSceneOff)
        {
            BattleScene_DrawChoices(gTasks[taskId].tBattleSceneOff);
            redrawn = TRUE;
        }
        break;
    case MENUITEM_GS_BATTLE:
        if ((step > 0 && gTasks[taskId].tBattleSpeed < OPTIONS_BATTLE_SPEED_FAST)
         || (step < 0 && gTasks[taskId].tBattleSpeed > OPTIONS_BATTLE_SPEED_CLASSIC))
        {
            gTasks[taskId].tBattleSpeed += step;
            BattleSpeed_DrawChoices(gTasks[taskId].tBattleSpeed);
            redrawn = TRUE;
        }
        break;
    case MENUITEM_GS_TEXT:
        previousOption = gTasks[taskId].tTextSpeed;
        gTasks[taskId].tTextSpeed = TextSpeed_ProcessInput(gTasks[taskId].tTextSpeed);
        if (previousOption != gTasks[taskId].tTextSpeed)
        {
            TextSpeed_DrawChoices(gTasks[taskId].tTextSpeed);
            redrawn = TRUE;
        }
        break;
    }

    if (redrawn)
    {
        sArrowPressed = FALSE;
        PlaySE(SE_SELECT);
        RefreshOptionDescription(taskId);
    }
}

static void Task_ControlsMenuProcessInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;
    int step;
    bool8 redrawn = FALSE;
    u8 previousOption;

    if (TryOptionExitShortcut(taskId))
        return;

    // - JJJJ11 - B backs up a level
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Task_ShowRootMenu(taskId);
        return;
    }
    if (ProcessVerticalCursor(taskId, MENUITEM_CTRL_COUNT - 1))
        return;

    if (!(JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT)))
        return;

    step = JOY_NEW(DPAD_RIGHT) ? 1 : -1;
    switch (selection)
    {
    case MENUITEM_CTRL_BUTTON:
        previousOption = gTasks[taskId].tButtonMode;
        gTasks[taskId].tButtonMode = ButtonMode_ProcessInput(gTasks[taskId].tButtonMode);
        if (previousOption != gTasks[taskId].tButtonMode)
        {
            ButtonMode_DrawChoices(gTasks[taskId].tButtonMode);
            UpdateHeaderExitHintMode(gTasks[taskId].tButtonMode);
            DrawHeaderText(sText_HdrControls);
            redrawn = TRUE;
        }
        break;
    case MENUITEM_CTRL_RUN:
        if ((step > 0 && gTasks[taskId].tRunShoes < OPTIONS_RUN_B_TO_WALK)
         || (step < 0 && gTasks[taskId].tRunShoes > OPTIONS_RUN_B_TO_RUN))
        {
            gTasks[taskId].tRunShoes += step;
            RunShoes_DrawChoices(gTasks[taskId].tRunShoes);
            redrawn = TRUE;
        }
        break;
    }

    if (redrawn)
    {
        sArrowPressed = FALSE;
        PlaySE(SE_SELECT);
        RefreshOptionDescription(taskId);
    }
}

static void Task_SoundMenuProcessInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;
    u8 previousOption;

    if (TryOptionExitShortcut(taskId))
        return;

    // - JJJJ11 - B backs up a level
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Task_ShowRootMenu(taskId);
        return;
    }
    if (ProcessVerticalCursor(taskId, MENUITEM_SND_COUNT - 1))
        return;

    if (!(JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT)))
        return;

    if (selection == MENUITEM_SND_SOUND)
    {
        previousOption = gTasks[taskId].tSound;
        gTasks[taskId].tSound = Sound_ProcessInput(gTasks[taskId].tSound);
        if (previousOption != gTasks[taskId].tSound)
        {
            Sound_DrawChoices(gTasks[taskId].tSound);
            sArrowPressed = FALSE;
            PlaySE(SE_SELECT);
            RefreshOptionDescription(taskId);
        }
    }
    else if (selection == MENUITEM_SND_MUTE)
    {
        previousOption = sMute;
        sMute = Mute_ProcessInput(sMute);
        if (previousOption != sMute)
        {
            Mute_DrawChoices(sMute);
            sArrowPressed = FALSE;
            // Apply immediately so mute doesn't wait for menu exit.
            gSaveBlock2Ptr->optionsMute = sMute;
            ApplyOptionsMute();
            PlaySE(SE_SELECT);
            RefreshOptionDescription(taskId);
        }
    }
    else if (selection == MENUITEM_SND_VOLUME)
    {
        previousOption = sVolume;
        sVolume = Volume_ProcessInput(sVolume);
        if (previousOption != sVolume)
        {
            Volume_DrawChoices(sVolume);
            sArrowPressed = FALSE;
            gSaveBlock3Ptr->optionsVolume = sVolume;
            ApplyOptionsVolume();
            PlaySE(SE_SELECT);
            RefreshOptionDescription(taskId);
        }
    }
}

static void Task_AppearanceMenuProcessInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;
    u8 previous;
    bool8 redrawn = FALSE;

    if (TryOptionExitShortcut(taskId))
        return;

    // - JJJJ11 - B backs up a level
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Task_ShowRootMenu(taskId);
        return;
    }
    if (ProcessVerticalCursor(taskId, MENUITEM_APP_COUNT - 1))
        return;

    if (!(JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT)))
        return;

    switch (selection)
    {
    case MENUITEM_APP_FRAME:
        previous = gTasks[taskId].tWindowFrameType;
        gTasks[taskId].tWindowFrameType = FrameType_ProcessInput(gTasks[taskId].tWindowFrameType);
        if (previous != gTasks[taskId].tWindowFrameType)
        {
            FrameType_DrawChoices(gTasks[taskId].tWindowFrameType);
            redrawn = TRUE;
        }
        break;
    case MENUITEM_APP_FOLLOWER:
        previous = sFollowers;
        sFollowers = Followers_ProcessInput(sFollowers);
        if (previous != sFollowers)
        {
            Followers_DrawChoices(sFollowers);
            redrawn = TRUE;
        }
        break;
    case MENUITEM_APP_SHINY_ODDS:
        previous = sShinyOdds;
        sShinyOdds = ShinyOdds_ProcessInput(sShinyOdds);
        if (previous != sShinyOdds)
        {
            ShinyOdds_DrawChoices(sShinyOdds);
            redrawn = TRUE;
        }
        break;
    case MENUITEM_APP_OW_WILD:
        previous = sOwWild;
        sOwWild = OwWild_ProcessInput(sOwWild);
        if (previous != sOwWild)
        {
            OwWild_DrawChoices(sOwWild);
            redrawn = TRUE;
        }
        break;
    }

    if (redrawn)
    {
        sArrowPressed = FALSE;
        PlaySE(SE_SELECT);
        RefreshOptionDescription(taskId);
        CopyWindowToVram(WIN_OPTIONS, COPYWIN_GFX);
    }
}

static void Task_GameplayMenuProcessInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;

    if (TryOptionExitShortcut(taskId))
        return;

    // - JJJJ11 - B backs up a level
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Task_ShowRootMenu(taskId);
        return;
    }
    if (ProcessVerticalCursor(taskId, MENUITEM_GP_COUNT - 1))
        return;

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        sGameplaySelection = selection;
        switch (selection)
        {
        case MENUITEM_GP_DIFFICULTY:
            Task_ShowDifficultyMenu(taskId);
            break;
        case MENUITEM_GP_LEVELING:
            Task_ShowLevelingMenu(taskId);
            break;
        case MENUITEM_GP_ENCOUNTERS:
            Task_ShowEncountersMenu(taskId);
            break;
        case MENUITEM_GP_DATA:
            Task_ShowDataMenu(taskId);
            break;
        case MENUITEM_GP_GIMMICKS:
            Task_ShowGimmicksMenu(taskId);
            break;
        case MENUITEM_GP_NUZLOCKE:
            sNuzSelection = 0;
            Task_ShowNuzlockeMenu(taskId);
            break;
        }
    }
}

// - JJJJ6 - Difficulty menu input
static void Task_DifficultyMenuProcessInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;
    int step;
    bool8 redrawn = FALSE;

    if (TryOptionExitShortcut(taskId))
        return;

    // - JJJJ11 - B backs up a level
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Task_ShowGameplayMenu(taskId);
        return;
    }
    if (ProcessVerticalCursor(taskId, MENUITEM_DIFF_COUNT - 1))
        return;

    if (!(JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT)))
        return;

    step = JOY_NEW(DPAD_RIGHT) ? 1 : -1;
    switch (selection)
    {
    case MENUITEM_DIFF_SHOP:
    {
        u8 i;
        u8 idx = 2;

        for (i = 0; i < SHOP_PRICE_OPTION_COUNT; i++)
        {
            if (sShopPriceCycle[i] == gTasks[taskId].tDiffShop)
            {
                idx = i;
                break;
            }
        }
        if ((step > 0 && idx < SHOP_PRICE_OPTION_COUNT - 1) || (step < 0 && idx > 0))
        {
            idx += step;
            gTasks[taskId].tDiffShop = sShopPriceCycle[idx];
            DiffShop_DrawChoices(gTasks[taskId].tDiffShop);
            redrawn = TRUE;
        }
        break;
    }
    case MENUITEM_DIFF_AI:
        if ((step > 0 && gTasks[taskId].tDiffAI < 7) || (step < 0 && gTasks[taskId].tDiffAI > 0))
        {
            gTasks[taskId].tDiffAI += step;
            DiffAI_DrawChoices(gTasks[taskId].tDiffAI);
            redrawn = TRUE;
        }
        break;
    case MENUITEM_DIFF_LEVEL:
        if ((step > 0 && gTasks[taskId].tDiffLevel < 7) || (step < 0 && gTasks[taskId].tDiffLevel > 0))
        {
            gTasks[taskId].tDiffLevel += step;
            DiffLevel_DrawChoices(gTasks[taskId].tDiffLevel);
            redrawn = TRUE;
        }
        break;
    case MENUITEM_DIFF_ITEMS:
        if ((step > 0 && sBattleItems < NUZ_ITEMS_OFF) || (step < 0 && sBattleItems > 0))
        {
            sBattleItems += step;
            DrawDifficultyChoice(sBattleItemChoices[sBattleItems], (MENUITEM_DIFF_ITEMS * 16) + 1);
            redrawn = TRUE;
        }
        break;
    }

    if (redrawn)
    {
        PlaySE(SE_SELECT);
        RefreshOptionDescription(taskId);
    }
}

// - GGGG5 - XP Rate input
static void Task_ExperienceMenuProcessInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;
    u8 previousOption;

    if (TryOptionExitShortcut(taskId))
        return;

    // - JJJJ11 - B backs up a level
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Task_ShowRootMenu(taskId);
        return;
    }
    if (ProcessVerticalCursor(taskId, MENUITEM_XPRATE_COUNT - 1))
        return;

    if (!(JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT)))
        return;

    if (selection == MENUITEM_XPRATE_RATE)
    {
        previousOption = sXpRate;
        sXpRate = XpRate_ProcessInput(sXpRate);
        if (previousOption != sXpRate)
        {
            XpRate_DrawChoices(sXpRate);
            sArrowPressed = FALSE;
            PlaySE(SE_SELECT);
            RefreshOptionDescription(taskId);
        }
    }
    else if (selection == MENUITEM_XPRATE_SHARE)
    {
        previousOption = sXpShare;
        sXpShare = XpShare_ProcessInput(sXpShare);
        if (previousOption != sXpShare)
        {
            XpShare_DrawChoices(sXpShare);
            sArrowPressed = FALSE;
            PlaySE(SE_SELECT);
            RefreshOptionDescription(taskId);
        }
    }
}

// - HHHH1 / UUUU1 / GGGG7 - Leveling input
static void Task_LevelingMenuProcessInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;
    u8 previousOption;

    if (TryOptionExitShortcut(taskId))
        return;

    // - JJJJ11 - B backs up a level
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Task_ShowGameplayMenu(taskId);
        return;
    }
    if (ProcessVerticalCursor(taskId, MENUITEM_EXP_COUNT - 1))
        return;

    if (!(JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT)))
        return;

    if (selection == MENUITEM_EXP_CAP)
    {
        previousOption = sXpCap;
        sXpCap = XpCap_ProcessInput(sXpCap);
        if (previousOption != sXpCap)
        {
            XpCap_DrawChoices(sXpCap);
            sArrowPressed = FALSE;
            PlaySE(SE_SELECT);
            RefreshOptionDescription(taskId);
        }
    }
    else if (selection == MENUITEM_EXP_PLAYERLEVEL)
    {
        previousOption = gTasks[taskId].tPlayerLevelMode;
        gTasks[taskId].tPlayerLevelMode = PlayerLevel_ProcessInput(gTasks[taskId].tPlayerLevelMode);
        if (previousOption != gTasks[taskId].tPlayerLevelMode)
        {
            PlayerLevel_DrawChoices(gTasks[taskId].tPlayerLevelMode);
            sArrowPressed = FALSE;
            PlaySE(SE_SELECT);
            RefreshOptionDescription(taskId);
        }
    }
    else if (selection == MENUITEM_EXP_GRIND)
    {
        previousOption = sGrindMode;
        sGrindMode = Grind_ProcessInput(sGrindMode);
        if (previousOption != sGrindMode)
        {
            Grind_DrawChoices(sGrindMode);
            sArrowPressed = FALSE;
            PlaySE(SE_SELECT);
            RefreshOptionDescription(taskId);
        }
    }
    else if (selection == MENUITEM_EXP_ENEMY_SCALE)
    {
        previousOption = sEnemyLvlScale;
        if (JOY_NEW(DPAD_RIGHT) && sEnemyLvlScale < ENEMY_LVL_HIGHEST)
            sEnemyLvlScale++;
        else if (JOY_NEW(DPAD_LEFT) && sEnemyLvlScale > ENEMY_LVL_PARTY_AVG)
            sEnemyLvlScale--;
        if (previousOption != sEnemyLvlScale)
        {
            EnemyScale_DrawChoices(sEnemyLvlScale);
            sArrowPressed = FALSE;
            PlaySE(SE_SELECT);
            RefreshOptionDescription(taskId);
        }
    }
}

// - OOOO1 / VVVV4 - Encounters input
static void Task_EncountersMenuProcessInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;
    int step;
    bool8 redrawn = FALSE;

    if (TryOptionExitShortcut(taskId))
        return;

    // - JJJJ11 - B backs up a level
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Task_ShowGameplayMenu(taskId);
        return;
    }
    if (ProcessVerticalCursor(taskId, MENUITEM_ENC_COUNT - 1))
        return;

    if (!(JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT)))
        return;

    step = JOY_NEW(DPAD_RIGHT) ? 1 : -1;
    switch (selection)
    {
    case MENUITEM_ENC_WILD:
    {
        u8 next = StepWildEncounter(gTasks[taskId].tWildEncounter, step);
        if (next != gTasks[taskId].tWildEncounter)
        {
            gTasks[taskId].tWildEncounter = next;
            DiffWild_DrawChoices(gTasks[taskId].tWildEncounter);
            redrawn = TRUE;
        }
        break;
    }
    case MENUITEM_ENC_ENEMY:
        if ((step > 0 && gTasks[taskId].tEnemyRosters < ENEMY_ROSTERS_RANDOM)
         || (step < 0 && gTasks[taskId].tEnemyRosters > ENEMY_ROSTERS_CLASSIC))
        {
            gTasks[taskId].tEnemyRosters += step;
            EnemyRosters_DrawChoices(gTasks[taskId].tEnemyRosters);
            redrawn = TRUE;
        }
        break;
    case MENUITEM_ENC_BOSS:
        if ((step > 0 && gTasks[taskId].tDiffBossRosters < 2)
         || (step < 0 && gTasks[taskId].tDiffBossRosters > 0))
        {
            gTasks[taskId].tDiffBossRosters += step;
            DiffBoss_DrawChoices(gTasks[taskId].tDiffBossRosters);
            redrawn = TRUE;
        }
        break;
    case MENUITEM_ENC_WEIGHTS:
        if ((step > 0 && sWildWeightsOff == 0) || (step < 0 && sWildWeightsOff != 0))
        {
            sWildWeightsOff ^= 1;
            DrawDifficultyChoice(sWildWeightsOff ? sText_DescOff : sText_DescOn, (MENUITEM_ENC_WEIGHTS * 16) + 1);
            redrawn = TRUE;
        }
        break;
    }

    if (redrawn)
    {
        PlaySE(SE_SELECT);
        RefreshOptionDescription(taskId);
    }
}

// - XXXX3 - Data page input
static void Task_DataMenuProcessInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;
    int step;
    bool8 redrawn = FALSE;

    if (TryOptionExitShortcut(taskId))
        return;

    // - JJJJ11 - B backs up a level
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Task_ShowGameplayMenu(taskId);
        return;
    }
    if (ProcessVerticalCursor(taskId, MENUITEM_DATA_COUNT - 1))
        return;

    if (!(JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT)))
        return;

    step = JOY_NEW(DPAD_RIGHT) ? 1 : -1;
    switch (selection)
    {
    case MENUITEM_DATA_STAT_EVOLVE:
        if ((step > 0 && gTasks[taskId].tDiffStatEvolve < 1)
         || (step < 0 && gTasks[taskId].tDiffStatEvolve > 0))
        {
            gTasks[taskId].tDiffStatEvolve += step;
            DiffStatEvolve_DrawChoices(gTasks[taskId].tDiffStatEvolve);
            redrawn = TRUE;
        }
        break;
    case MENUITEM_DATA_GEN1TO:
        if ((step > 0 && sGen1To < GEN1_TO_MENU_MAX)
         || (step < 0 && sGen1To > GEN1_TO_MENU_MIN))
        {
            sGen1To += step;
            Gen1To_DrawChoices(sGen1To);
            redrawn = TRUE;
        }
        break;
    case MENUITEM_DATA_PHYSPEC:
        if ((step > 0 && sPhysSpecSplit == PHYS_SPEC_OFF)
         || (step < 0 && sPhysSpecSplit == PHYS_SPEC_ON))
        {
            sPhysSpecSplit ^= 1;
            PhysSpec_DrawChoices(sPhysSpecSplit);
            redrawn = TRUE;
        }
        break;
    case MENUITEM_DATA_BATTLE_STYLE:
        if ((step > 0 && sBattleStyle == OPTIONS_BATTLE_STYLE_SHIFT)
         || (step < 0 && sBattleStyle == OPTIONS_BATTLE_STYLE_SET))
        {
            sBattleStyle ^= 1;
            BattleStyle_DrawChoices(sBattleStyle);
            redrawn = TRUE;
        }
        break;
    }

    if (redrawn)
    {
        PlaySE(SE_SELECT);
        RefreshOptionDescription(taskId);
    }
}


// - JJJJ14 - Gimmicks input
static void Task_GimmicksMenuProcessInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;
    u8 previousOption;
    u8 *value;
    bool8 isTriple = FALSE;

    if (TryOptionExitShortcut(taskId))
        return;

    // - JJJJ11 - B backs up a level
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Task_ShowGameplayMenu(taskId);
        return;
    }
    if (ProcessVerticalCursor(taskId, MENUITEM_GIM_COUNT - 1))
        return;

    if (!(JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT)))
        return;

    switch (selection)
    {
    case MENUITEM_GIM_ZMOVES:
        value = &sGimmickZMoves;
        break;
    case MENUITEM_GIM_MEGA:
        value = &sGimmickMega;
        isTriple = TRUE;
        break;
    case MENUITEM_GIM_DYNAMAX:
        value = &sGimmickDynamax;
        break;
    case MENUITEM_GIM_TERA:
        value = &sGimmickTera;
        isTriple = TRUE;
        break;
    default:
        return;
    }

    previousOption = *value;
    *value = isTriple ? GimmickTriple_ProcessInput(*value) : OnOff_ProcessInput(*value);
    if (previousOption != *value)
    {
        if (selection == MENUITEM_GIM_MEGA)
            GimmickTriple_DrawChoices(*value, selection, sGimmickMLabels);
        else if (selection == MENUITEM_GIM_TERA)
            GimmickTriple_DrawChoices(*value, selection, sGimmickTLabels);
        else
            GimmickToggle_DrawChoices(*value, selection);
        sArrowPressed = FALSE;
        PlaySE(SE_SELECT);
        RefreshOptionDescription(taskId);
    }
}

static bool8 StepNuzChoice(u8 value, u8 max, int step, u8 *out)
{
    if (step > 0 && value < max)
    {
        *out = value + 1;
        return TRUE;
    }
    if (step < 0 && value > 0)
    {
        *out = value - 1;
        return TRUE;
    }
    *out = value;
    return FALSE;
}

static void Task_NuzlockeMenuProcessInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;

    if (TryOptionExitShortcut(taskId))
        return;

    // - JJJJ11 - B backs up a level
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Task_ShowGameplayMenu(taskId);
        return;
    }
    if (ProcessVerticalCursor(taskId, MENUITEM_NUZ_COUNT - 1))
        return;
    if (!JOY_NEW(A_BUTTON))
        return;

    PlaySE(SE_SELECT);
    sNuzSelection = selection;
    switch (selection)
    {
    case MENUITEM_NUZ_LOSSES:
        Task_ShowNuzLossesMenu(taskId);
        break;
    case MENUITEM_NUZ_ENCOUNTERS:
        Task_ShowNuzEncountersMenu(taskId);
        break;
    case MENUITEM_NUZ_FLOW:
        Task_ShowNuzFlowMenu(taskId);
        break;
    }
}

static void Task_NuzLossesMenuProcessInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;
    u8 next;
    int step;

    if (TryOptionExitShortcut(taskId))
        return;
    // - JJJJ11 - B backs up a level
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Task_ShowNuzlockeMenu(taskId);
        return;
    }
    if (ProcessVerticalCursor(taskId, MENUITEM_NUZ_LOSS_COUNT - 1))
        return;
    if (!(JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT)))
        return;

    step = JOY_NEW(DPAD_RIGHT) ? 1 : -1;
    if (selection == MENUITEM_NUZ_FAINT && StepNuzChoice(gNuzlockeSave.faint, NUZ_FAINT_RELEASE, step, &next))
    {
        gNuzlockeSave.faint = next;
        DrawDifficultyChoice(sFaintChoices[next], (MENUITEM_NUZ_FAINT * 16) + 1);
    }
    else if (selection == MENUITEM_NUZ_WIPE && StepNuzChoice(gNuzlockeSave.wipe, NUZ_WIPE_RUN_OVER, step, &next))
    {
        gNuzlockeSave.wipe = next;
        DrawDifficultyChoice(sWipeChoices[next], (MENUITEM_NUZ_WIPE * 16) + 1);
    }
    else
    {
        return;
    }
    PlaySE(SE_SELECT);
    RefreshOptionDescription(taskId);
}

static void Task_NuzEncountersMenuProcessInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;
    u8 next;
    int step;
    bool8 changed = FALSE;

    if (TryOptionExitShortcut(taskId))
        return;
    // - JJJJ11 - B backs up a level
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Task_ShowNuzlockeMenu(taskId);
        return;
    }
    if (ProcessVerticalCursor(taskId, MENUITEM_NUZ_ENC_COUNT - 1))
        return;
    if (!(JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT)))
        return;

    step = JOY_NEW(DPAD_RIGHT) ? 1 : -1;
    switch (selection)
    {
    case MENUITEM_NUZ_CATCH:
        if (StepNuzChoice(gNuzlockeSave.catchClause, NUZ_CATCH_BADGE, step, &next))
        {
            gNuzlockeSave.catchClause = next;
            DrawDifficultyChoice(sCatchChoices[next], (MENUITEM_NUZ_CATCH * 16) + 1);
            changed = TRUE;
        }
        break;
    case MENUITEM_NUZ_DUPE:
        if (StepNuzChoice(gNuzlockeSave.dupe, NUZ_DUPE_FAM_SKIP, step, &next))
        {
            gNuzlockeSave.dupe = next;
            DrawDifficultyChoice(sDupeChoices[next], (MENUITEM_NUZ_DUPE * 16) + 1);
            changed = TRUE;
        }
        break;
    case MENUITEM_NUZ_STATIC:
        if (StepNuzChoice(gNuzlockeSave.staticGift, NUZ_STATIC_BANNED, step, &next))
        {
            gNuzlockeSave.staticGift = next;
            DrawDifficultyChoice(sStaticChoices[next], (MENUITEM_NUZ_STATIC * 16) + 1);
            changed = TRUE;
        }
        break;
    case MENUITEM_NUZ_SHINY:
        if (StepNuzChoice(gNuzlockeSave.shiny, NUZ_SHINY_IMMORTAL, step, &next))
        {
            gNuzlockeSave.shiny = next;
            DrawDifficultyChoice(sShinyChoices[next], (MENUITEM_NUZ_SHINY * 16) + 1);
            changed = TRUE;
        }
        break;
    }
    if (changed)
    {
        PlaySE(SE_SELECT);
        RefreshOptionDescription(taskId);
    }
}

static void Task_NuzFlowMenuProcessInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tMenuSelection;
    u8 next;
    int step;
    bool8 changed = FALSE;

    if (TryOptionExitShortcut(taskId))
        return;
    // - JJJJ11 - B backs up a level
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Task_ShowNuzlockeMenu(taskId);
        return;
    }
    if (ProcessVerticalCursor(taskId, MENUITEM_NUZ_FLOW_COUNT - 1))
        return;
    if (!(JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT)))
        return;

    step = JOY_NEW(DPAD_RIGHT) ? 1 : -1;
    switch (selection)
    {
    case MENUITEM_NUZ_GRACE:
        if (StepNuzChoice(gNuzlockeSave.grace, NUZ_GRACE_GYM, step, &next))
        {
            gNuzlockeSave.grace = next;
            DrawDifficultyChoice(sGraceChoices[next], (MENUITEM_NUZ_GRACE * 16) + 1);
            changed = TRUE;
        }
        break;
    case MENUITEM_NUZ_NICK:
        if (StepNuzChoice(gNuzlockeSave.nickname, NUZ_NICK_RANDOM, step, &next))
        {
            gNuzlockeSave.nickname = next;
            DrawDifficultyChoice(sNickChoices[next], (MENUITEM_NUZ_NICK * 16) + 1);
            changed = TRUE;
        }
        break;
    case MENUITEM_NUZ_RESET:
        if (StepNuzChoice(gNuzlockeSave.resets, NUZ_RESET_AUTO, step, &next))
        {
            gNuzlockeSave.resets = next;
            DrawDifficultyChoice(sResetChoices[next], (MENUITEM_NUZ_RESET * 16) + 1);
            changed = TRUE;
        }
        break;
    }
    if (changed)
    {
        PlaySE(SE_SELECT);
        RefreshOptionDescription(taskId);
    }
}

// - JJJJ7 - Write options back to the save
static void Task_OptionMenuSave(u8 taskId)
{
    gSaveBlock2Ptr->optionsTextSpeed = gTasks[taskId].tTextSpeed;
    gSaveBlock2Ptr->optionsBattleSpeed = gTasks[taskId].tBattleSpeed;
    gSaveBlock2Ptr->optionsRunShoes = gTasks[taskId].tRunShoes;
    if (gSaveBlock2Ptr->optionsRunShoes == OPTIONS_RUN_B_TO_WALK)
        FlagSet(FLAG_SE_AUTO_RUN);
    else
        FlagClear(FLAG_SE_AUTO_RUN);
    gSaveBlock2Ptr->optionsBattleSceneOff = gTasks[taskId].tBattleSceneOff;
    gSaveBlock2Ptr->optionsSound = gTasks[taskId].tSound;
    gSaveBlock2Ptr->optionsMute = sMute;
    gSaveBlock3Ptr->optionsVolume = sVolume;
    gSaveBlock3Ptr->optionsFollowers = sFollowers;
    gSaveBlock3Ptr->followersMigrated = TRUE;
    gSaveBlock2Ptr->optionsFollowersLegacy = (sFollowers == OPTIONS_FOLLOWERS_OFF);
    gSaveBlock3Ptr->shinyOdds = sShinyOdds;
    gSaveBlock2Ptr->overworldWild = sOwWild;
    gSaveBlock2Ptr->optionsButtonMode = gTasks[taskId].tButtonMode;
    gSaveBlock2Ptr->optionsWindowFrameType = gTasks[taskId].tWindowFrameType;
    gSaveBlock2Ptr->playerLevelMode = gTasks[taskId].tPlayerLevelMode;
    gSaveBlock2Ptr->xpRate = sXpRate;
    gSaveBlock2Ptr->xpCap = sXpCap;
    gSaveBlock2Ptr->enemyLvlScale = sEnemyLvlScale;
    gSaveBlock3Ptr->enemyLvlScaleSet = TRUE;
    gSaveBlock3Ptr->grindMode = sGrindMode;
    gSaveBlock3Ptr->xpShare = sXpShare;
    gSaveBlock2Ptr->gimmickZMoves = sGimmickZMoves;
    {
        u8 wasMegaPermanent = gSaveBlock3Ptr->gimmickMegaPermanent;
        gSaveBlock2Ptr->gimmickMega = (sGimmickMega != GIMMICK_OPT_OFF);
        gSaveBlock3Ptr->gimmickMegaPermanent = (sGimmickMega == GIMMICK_OPT_MEGA_PERMANENT);
        if (wasMegaPermanent && sGimmickMega != GIMMICK_OPT_MEGA_PERMANENT)
            RevertMegaFormsInPartyAndBoxes();
    }
    gSaveBlock2Ptr->gimmickDynamax = sGimmickDynamax;
    gSaveBlock2Ptr->gimmickTera = (sGimmickTera != GIMMICK_OPT_OFF);
    gSaveBlock3Ptr->gimmickTeraRefresh = (sGimmickTera == GIMMICK_OPT_TERA_REFRESH);
    if (gSaveBlock2Ptr->gimmickTera)
        FlagSet(B_FLAG_TERA_ORB_CHARGED);
    gSaveBlock2Ptr->battleItems = sBattleItems;
    gSaveBlock2Ptr->wildWeightsOff = sWildWeightsOff;
    gSaveBlock3Ptr->gen1To = sGen1To;
    gSaveBlock3Ptr->physSpecSplit = sPhysSpecSplit;
    gSaveBlock2Ptr->optionsBattleStyle = sBattleStyle;
    ApplyOptionsSoundLive();
    gSaveBlock2Ptr->diffShop = gTasks[taskId].tDiffShop;
    gSaveBlock2Ptr->diffAI = gTasks[taskId].tDiffAI;
    gSaveBlock2Ptr->diffLevel = gTasks[taskId].tDiffLevel;
    gSaveBlock2Ptr->diffBossRosters = gTasks[taskId].tDiffBossRosters;
    SetWildEncounterMode(gTasks[taskId].tWildEncounter);
    gSaveBlock2Ptr->diffStatEvolve = gTasks[taskId].tDiffStatEvolve;
    gSaveBlock2Ptr->enemyRosters = gTasks[taskId].tEnemyRosters;
    // Gen cap below 9 cannot use expanded wild tables or dynamic trainer/boss drafts.
    ClampModesForGenCap();
    // Reflect any clamps back into the task values that were already written.
    gTasks[taskId].tWildEncounter = GetWildEncounterMode();
    gTasks[taskId].tEnemyRosters = gSaveBlock2Ptr->enemyRosters;
    gTasks[taskId].tDiffBossRosters = gSaveBlock2Ptr->diffBossRosters;

    if (sPrevStatEvolve != gSaveBlock2Ptr->diffStatEvolve)
        RecalculatePlayerPartyStats();

    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_OptionMenuFadeOut;
}

static void Task_OptionMenuFadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        FreeAllWindowBuffers();
        SetMainCallback2(gMain.savedCallback);
    }
}

static void HighlightOptionMenuItem(u8 index)
{
    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(16, DISPLAY_WIDTH - 16));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(index * 16 + 40, index * 16 + 56));
}

static void DrawOptionMenuChoice(const u8 *text, u8 x, u8 y, u8 style)
{
    u8 dst[16];
    u16 i;

    for (i = 0; *text != EOS && i < ARRAY_COUNT(dst) - 1; i++)
        dst[i] = *(text++);

    if (style != 0)
    {
        dst[2] = TEXT_COLOR_RED;
        dst[5] = TEXT_COLOR_LIGHT_RED;
    }

    dst[i] = EOS;
    AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, dst, x, y + 1, TEXT_SKIP_DRAW, NULL);
}

static void DiffShop_DrawChoices(u8 selection) { DrawDifficultyChoice(sShopPriceStrings[selection], (MENUITEM_DIFF_SHOP * 16) + 1); }
static void DiffAI_DrawChoices(u8 selection) { DrawDifficultyChoice(sAiDifficultyStrings[selection], (MENUITEM_DIFF_AI * 16) + 1); }
static void DiffLevel_DrawChoices(u8 selection) { DrawDifficultyChoice(sLevelStrings[selection], (MENUITEM_DIFF_LEVEL * 16) + 1); }
static void DiffStatEvolve_DrawChoices(u8 selection) { DrawDifficultyChoice(sStatEvolveStrings[selection], (MENUITEM_DATA_STAT_EVOLVE * 16) + 1); }
static void Gen1To_DrawChoices(u8 selection) { DrawDifficultyChoice(sGen1ToStrings[selection], (MENUITEM_DATA_GEN1TO * 16) + 1); }
static void PhysSpec_DrawChoices(u8 selection) { DrawDifficultyChoice(selection ? sText_DescOn : sText_DescOff, (MENUITEM_DATA_PHYSPEC * 16) + 1); }
static void BattleStyle_DrawChoices(u8 selection) { DrawDifficultyChoice(selection ? sText_Set : sText_Shift, (MENUITEM_DATA_BATTLE_STYLE * 16) + 1); }
static void DiffBoss_DrawChoices(u8 selection) { DrawDifficultyChoice(sBossRosterStrings[selection], (MENUITEM_ENC_BOSS * 16) + 1); }
static void DiffWild_DrawChoices(u8 selection) { DrawDifficultyChoice(sWildEncounterStrings[selection], (MENUITEM_ENC_WILD * 16) + 1); }
static void EnemyRosters_DrawChoices(u8 selection) { DrawDifficultyChoice(sEnemyRosterStrings[selection], (MENUITEM_ENC_ENEMY * 16) + 1); }
static void BattleSpeed_DrawChoices(u8 selection) { DrawDifficultyChoice(sBattleSpeedStrings[selection], (MENUITEM_GS_BATTLE * 16) + 1); }
static void RunShoes_DrawChoices(u8 selection) { DrawDifficultyChoice(sRunShoesStrings[selection], (MENUITEM_CTRL_RUN * 16) + 1); }
static void PlayerLevel_DrawChoices(u8 selection) { DrawDifficultyChoice(sPlayerLevelStrings[selection], (MENUITEM_EXP_PLAYERLEVEL * 16) + 1); }
static void Grind_DrawChoices(u8 selection) { DrawDifficultyChoice(sGrindStrings[selection], (MENUITEM_EXP_GRIND * 16) + 1); }
static void XpRate_DrawChoices(u8 selection) { DrawDifficultyChoice(sXpRateStrings[selection], (MENUITEM_XPRATE_RATE * 16) + 1); }
static void XpShare_DrawChoices(u8 selection) { DrawDifficultyChoice(sXpShareStrings[selection], (MENUITEM_XPRATE_SHARE * 16) + 1); }
static void XpCap_DrawChoices(u8 selection) { DrawDifficultyChoice(sDifficultyStrings[selection], (MENUITEM_EXP_CAP * 16) + 1); }
static void EnemyScale_DrawChoices(u8 selection) { DrawDifficultyChoice(sEnemyScaleStrings[selection], (MENUITEM_EXP_ENEMY_SCALE * 16) + 1); }

static const u8 sTextSpeedValues[] =
{
    OPTIONS_TEXT_SPEED_SLOW,
    OPTIONS_TEXT_SPEED_FAST,
    OPTIONS_TEXT_SPEED_INSTANT,
};

static u8 TextSpeedMenuIndex(u8 speed)
{
    if (speed == OPTIONS_TEXT_SPEED_INSTANT)
        return 2;
    if (speed == OPTIONS_TEXT_SPEED_FAST || speed == OPTIONS_TEXT_SPEED_MID)
        return 1;
    return 0;
}

static u8 TextSpeed_ProcessInput(u8 selection)
{
    u8 index = TextSpeedMenuIndex(selection);

    if (JOY_NEW(DPAD_RIGHT))
    {
        index = (index + 1) % ARRAY_COUNT(sTextSpeedValues);
        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        index = (index == 0) ? ARRAY_COUNT(sTextSpeedValues) - 1 : index - 1;
        sArrowPressed = TRUE;
    }
    return sTextSpeedValues[index];
}

static void TextSpeed_DrawChoices(u8 selection)
{
    u8 styles[3];
    s32 widthSlow, widthFast, xFast, xInstant;
    u8 y = MENUITEM_GS_TEXT * 16;

    styles[0] = 0;
    styles[1] = 0;
    styles[2] = 0;
    styles[TextSpeedMenuIndex(selection)] = 1;

    DrawOptionMenuChoice(gText_TextSpeedSlow, 104, y, styles[0]);
    xInstant = GetStringRightAlignXOffset(FONT_NORMAL, gText_TextSpeedInstant, 198);
    widthSlow = GetStringWidth(FONT_NORMAL, gText_TextSpeedSlow, 0);
    widthFast = GetStringWidth(FONT_NORMAL, gText_TextSpeedFast, 0);
    xFast = 104 + widthSlow + (xInstant - (104 + widthSlow) - widthFast) / 2;
    DrawOptionMenuChoice(gText_TextSpeedFast, xFast, y, styles[1]);
    DrawOptionMenuChoice(gText_TextSpeedInstant, xInstant, y, styles[2]);
}

static u8 BattleScene_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        selection ^= 1;
        sArrowPressed = TRUE;
    }
    return selection;
}

static void BattleScene_DrawChoices(u8 selection)
{
    u8 styles[2];
    u8 y = MENUITEM_GS_SCENE * 16;

    styles[0] = 0;
    styles[1] = 0;
    styles[selection] = 1;
    DrawOptionMenuChoice(gText_BattleSceneOn, 104, y, styles[0]);
    DrawOptionMenuChoice(gText_BattleSceneOff, GetStringRightAlignXOffset(FONT_NORMAL, gText_BattleSceneOff, 198), y, styles[1]);
}

// - UUUU1 - Player Level mode input
static u8 PlayerLevel_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < OPTIONS_PLAYER_LEVEL_COMPLETE)
            selection++;
        else
            selection = OPTIONS_PLAYER_LEVEL_CLASSIC;
        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection > OPTIONS_PLAYER_LEVEL_CLASSIC)
            selection--;
        else
            selection = OPTIONS_PLAYER_LEVEL_COMPLETE;
        sArrowPressed = TRUE;
    }
    return selection;
}

static u8 Grind_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < OPTIONS_GRIND_FREE_TRAIN)
            selection++;
        else
            selection = OPTIONS_GRIND_CLASSIC;
        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection > OPTIONS_GRIND_CLASSIC)
            selection--;
        else
            selection = OPTIONS_GRIND_FREE_TRAIN;
        sArrowPressed = TRUE;
    }
    return selection;
}

static u8 XpShare_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < OPTIONS_XP_SHARE_LOWEST)
            selection++;
        else
            selection = OPTIONS_XP_SHARE_OFF;
        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection > OPTIONS_XP_SHARE_OFF)
            selection--;
        else
            selection = OPTIONS_XP_SHARE_LOWEST;
        sArrowPressed = TRUE;
    }
    return selection;
}

// - GGGG5 - XP Rate input
static u8 XpRate_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < OPTIONS_XP_RATE_FLAT)
            selection++;
        else
            selection = OPTIONS_XP_RATE_SMOOTH;
        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection > OPTIONS_XP_RATE_SMOOTH)
            selection--;
        else
            selection = OPTIONS_XP_RATE_FLAT;
        sArrowPressed = TRUE;
    }
    return selection;
}

// - GGGG7 - XP Cap input
static u8 XpCap_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < OPTIONS_XP_CAP_EXPERT)
            selection++;
        else
            selection = OPTIONS_XP_CAP_CLASSIC;
        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection > OPTIONS_XP_CAP_CLASSIC)
            selection--;
        else
            selection = OPTIONS_XP_CAP_EXPERT;
        sArrowPressed = TRUE;
    }
    return selection;
}

static u8 Sound_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        selection ^= 1;
        SetPokemonCryStereo(selection);
        sArrowPressed = TRUE;
    }
    return selection;
}

static void Sound_DrawChoices(u8 selection)
{
    u8 styles[2];
    u8 y = MENUITEM_SND_SOUND * 16;

    styles[0] = 0;
    styles[1] = 0;
    styles[selection] = 1;
    DrawOptionMenuChoice(gText_SoundMono, 104, y, styles[0]);
    DrawOptionMenuChoice(gText_SoundStereo, GetStringRightAlignXOffset(FONT_NORMAL, gText_SoundStereo, 198), y, styles[1]);
}

static u8 FrameType_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < WINDOW_FRAMES_COUNT - 1)
            selection++;
        else
            selection = 0;
        LoadBgTiles(1, GetWindowFrameTilesPal(selection)->tiles, 0x120, 0x1A2);
        LoadPalette(GetWindowFrameTilesPal(selection)->pal, BG_PLTT_ID(7), PLTT_SIZE_4BPP);
        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection != 0)
            selection--;
        else
            selection = WINDOW_FRAMES_COUNT - 1;
        LoadBgTiles(1, GetWindowFrameTilesPal(selection)->tiles, 0x120, 0x1A2);
        LoadPalette(GetWindowFrameTilesPal(selection)->pal, BG_PLTT_ID(7), PLTT_SIZE_4BPP);
        sArrowPressed = TRUE;
    }
    return selection;
}

static void FrameType_DrawChoices(u8 selection)
{
    u8 text[16] = {EOS};
    u8 n = selection + 1;
    u16 i;
    u8 y = MENUITEM_APP_FRAME * 16;

    for (i = 0; gText_FrameTypeNumber[i] != EOS && i <= 5; i++)
        text[i] = gText_FrameTypeNumber[i];

    if (n / 10 != 0)
    {
        text[i] = n / 10 + CHAR_0;
        i++;
        text[i] = n % 10 + CHAR_0;
        i++;
    }
    else
    {
        text[i] = n % 10 + CHAR_0;
        i++;
        text[i] = CHAR_SPACER;
        i++;
    }
    text[i] = EOS;

    DrawOptionMenuChoice(gText_FrameType, 104, y, 0);
    DrawOptionMenuChoice(text, 128, y, 1);
}

static u8 ButtonMode_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection <= 1)
            selection++;
        else
            selection = 0;
        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection != 0)
            selection--;
        else
            selection = 2;
        sArrowPressed = TRUE;
    }
    return selection;
}

static void ButtonMode_DrawChoices(u8 selection)
{
    s32 widthNormal, widthLR, widthLA, xLR;
    u8 styles[3];
    u8 y = MENUITEM_CTRL_BUTTON * 16;

    styles[0] = 0;
    styles[1] = 0;
    styles[2] = 0;
    styles[selection] = 1;

    DrawOptionMenuChoice(gText_ButtonTypeNormal, 104, y, styles[0]);
    widthNormal = GetStringWidth(FONT_NORMAL, gText_ButtonTypeNormal, 0);
    widthLR = GetStringWidth(FONT_NORMAL, gText_ButtonTypeLR, 0);
    widthLA = GetStringWidth(FONT_NORMAL, gText_ButtonTypeLEqualsA, 0);
    widthLR -= 94;
    xLR = (widthNormal - widthLR - widthLA) / 2 + 104;
    DrawOptionMenuChoice(gText_ButtonTypeLR, xLR, y, styles[1]);
    DrawOptionMenuChoice(gText_ButtonTypeLEqualsA, GetStringRightAlignXOffset(FONT_NORMAL, gText_ButtonTypeLEqualsA, 198), y, styles[2]);
}


static u8 OnOff_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        selection ^= 1;
        sArrowPressed = TRUE;
    }
    return selection;
}

// - JJJJ13 - Mute input
static u8 Mute_ProcessInput(u8 selection)
{
    return OnOff_ProcessInput(selection);
}

static u8 Followers_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < OPTIONS_FOLLOWERS_SMART)
            selection++;
        else
            selection = OPTIONS_FOLLOWERS_ON;
        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection > OPTIONS_FOLLOWERS_ON)
            selection--;
        else
            selection = OPTIONS_FOLLOWERS_SMART;
        sArrowPressed = TRUE;
    }
    return selection;
}

static u8 Volume_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < OPTIONS_VOLUME_MUSIC_LOW)
            selection++;
        else
            selection = OPTIONS_VOLUME_FULL;
        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection > OPTIONS_VOLUME_FULL)
            selection--;
        else
            selection = OPTIONS_VOLUME_MUSIC_LOW;
        sArrowPressed = TRUE;
    }
    return selection;
}

static u8 ShinyOdds_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < OPTIONS_SHINY_128X)
            selection++;
        else
            selection = OPTIONS_SHINY_CLASSIC;
        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection > OPTIONS_SHINY_CLASSIC)
            selection--;
        else
            selection = OPTIONS_SHINY_128X;
        sArrowPressed = TRUE;
    }
    return selection;
}

static u8 OwWild_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT))
    {
        selection ^= 1;
        sArrowPressed = TRUE;
    }
    return selection;
}

static void Followers_DrawChoices(u8 selection)
{
    DrawDifficultyChoice(sFollowerStrings[selection], (MENUITEM_APP_FOLLOWER * 16) + 1);
}

static void Volume_DrawChoices(u8 selection)
{
    DrawDifficultyChoice(sVolumeStrings[selection], (MENUITEM_SND_VOLUME * 16) + 1);
}

static void ShinyOdds_DrawChoices(u8 selection)
{
    DrawDifficultyChoice(sShinyOddsStrings[selection], (MENUITEM_APP_SHINY_ODDS * 16) + 1);
}

static void OwWild_DrawChoices(u8 selection)
{
    DrawDifficultyChoice(selection ? sText_DescOn : sText_DescOff, (MENUITEM_APP_OW_WILD * 16) + 1);
}

static void Mute_DrawChoices(u8 selection)
{
    u8 styles[2];
    u8 y = MENUITEM_SND_MUTE * 16;

    styles[0] = 0;
    styles[1] = 0;
    styles[selection] = 1;
    DrawOptionMenuChoice(gText_MuteOff, 104, y, styles[0]);
    DrawOptionMenuChoice(gText_MuteOn, GetStringRightAlignXOffset(FONT_NORMAL, gText_MuteOn, 198), y, styles[1]);
}

static void GimmickToggle_DrawChoices(u8 selection, u8 yRow)
{
    u8 styles[2];
    u8 y = yRow * 16;

    styles[0] = 0;
    styles[1] = 0;
    styles[selection] = 1;
    DrawOptionMenuChoice(gText_MuteOff, 104, y, styles[0]);
    DrawOptionMenuChoice(gText_MuteOn, GetStringRightAlignXOffset(FONT_NORMAL, gText_MuteOn, 198), y, styles[1]);
}

static void GimmickTriple_DrawChoices(u8 selection, u8 yRow, const u8 *const *labels)
{
    if (selection > GIMMICK_OPT_MEGA_PERMANENT)
        selection = GIMMICK_OPT_OFF;
    DrawDifficultyChoice(labels[selection], (yRow * 16) + 1);
}

static u8 GimmickTriple_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < GIMMICK_OPT_MEGA_PERMANENT)
            selection++;
        else
            selection = GIMMICK_OPT_OFF;
        sArrowPressed = TRUE;
    }
    else if (JOY_NEW(DPAD_LEFT))
    {
        if (selection > GIMMICK_OPT_OFF)
            selection--;
        else
            selection = GIMMICK_OPT_MEGA_PERMANENT;
        sArrowPressed = TRUE;
    }
    return selection;
}

static void UpdateHeaderExitHintMode(u8 buttonMode)
{
    sExitHintButtonMode = buttonMode;
}

static void DrawHeaderText(const u8 *str)
{
    const u8 *hint;

    // - JJJJ15 - L EXIT on the right (SELECT EXIT while L=A to avoid A conflict).
    FillWindowPixelBuffer(WIN_HEADER, PIXEL_FILL(1));
    AddTextPrinterParameterized(WIN_HEADER, FONT_NORMAL, str, 8, 1, TEXT_SKIP_DRAW, NULL);
    hint = (sExitHintButtonMode == OPTIONS_BUTTON_MODE_L_EQUALS_A) ? sText_HdrExitSelect : sText_HdrExitL;
    AddTextPrinterParameterized(WIN_HEADER, FONT_NORMAL, hint,
        GetStringRightAlignXOffset(FONT_NORMAL, hint, 200), 1, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(WIN_HEADER, COPYWIN_FULL);
}

// - JJJJ15 - L EXIT shortcut (SELECT EXIT while L=A)
static bool8 TryOptionExitShortcut(u8 taskId)
{
    bool8 pressed;

    if (sExitHintButtonMode == OPTIONS_BUTTON_MODE_L_EQUALS_A)
        pressed = (JOY_NEW(SELECT_BUTTON) != 0);
    else
        pressed = (JOY_NEW(L_BUTTON) != 0);

    if (!pressed)
        return FALSE;

    PlaySE(SE_SELECT);
    gTasks[taskId].func = Task_OptionMenuSave;
    return TRUE;
}

#define TILE_TOP_CORNER_L 0x1A2
#define TILE_TOP_EDGE     0x1A3
#define TILE_TOP_CORNER_R 0x1A4
#define TILE_LEFT_EDGE    0x1A5
#define TILE_RIGHT_EDGE   0x1A7
#define TILE_BOT_CORNER_L 0x1A8
#define TILE_BOT_EDGE     0x1A9
#define TILE_BOT_CORNER_R 0x1AA

static void DrawBgWindowFrames(void)
{
    FillBgTilemapBufferRect(1, TILE_TOP_CORNER_L,  1,  0,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_TOP_EDGE,      2,  0, 27,  1,  7);
    FillBgTilemapBufferRect(1, TILE_TOP_CORNER_R, 28,  0,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_LEFT_EDGE,     1,  1,  1,  2,  7);
    FillBgTilemapBufferRect(1, TILE_RIGHT_EDGE,   28,  1,  1,  2,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_CORNER_L,  1,  3,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_EDGE,      2,  3, 27,  1,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_CORNER_R, 28,  3,  1,  1,  7);

    FillBgTilemapBufferRect(1, TILE_TOP_CORNER_L,  1,  4,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_TOP_EDGE,      2,  4, 26,  1,  7);
    FillBgTilemapBufferRect(1, TILE_TOP_CORNER_R, 28,  4,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_LEFT_EDGE,     1,  5,  1, 18,  7);
    FillBgTilemapBufferRect(1, TILE_RIGHT_EDGE,   28,  5,  1, 18,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_CORNER_L,  1, 19,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_EDGE,      2, 19, 26,  1,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_CORNER_R, 28, 19,  1,  1,  7);

    CopyBgTilemapBufferToVram(1);
}

// - JJJJ1 - New game writes the starting difficulty
void SetInitialDifficulty(void)
{
    u16 choice = VarGet(VAR_0x8004);
    u8 diffVal = 0;

    switch (choice)
    {
        case 0: diffVal = 1; break;
        case 1: diffVal = 2; break;
        case 2: diffVal = 3; break;
        case 3: diffVal = 4; break;
        case 4: diffVal = 5; break;
        case 5: diffVal = 6; break;
        case 6: diffVal = 7; break;
        default: diffVal = 3; break;
    }

    ApplyDifficultyPreset(diffVal);
    gSaveBlock2Ptr->isDifficultyLocked = FALSE;
}

// - JJJJ7 - Saved difficulty and the lock flag
void LockDifficulty(void)
{
    gSaveBlock2Ptr->isDifficultyLocked = TRUE;
}

// - JJJJ8 - Unlock difficulty after Hall of Fame / survey
void UnlockDifficulty(void)
{
    gSaveBlock2Ptr->isDifficultyLocked = FALSE;
}

// - JJJJ8 - Award clear mark after locked HoF (paired with EnterHallOfFame)
// - JJJJ9 - Locked Hall of Fame clear mark (bronze / silver / gold / red).
void AwardLockedClearMark(void)
{
    u8 rank = 0;

    if (!gSaveBlock2Ptr->isDifficultyLocked && !FlagGet(FLAG_DIFF_LOCKED))
        return;

    switch (gSaveBlock2Ptr->diffLevel)
    {
    case 4: rank = 1; break;
    case 5: rank = 2; break;
    case 6: rank = 3; break;
    case 7: rank = 4; break;
    default: return;
    }

    if (rank > gSaveBlock2Ptr->diffClearRank)
        gSaveBlock2Ptr->diffClearRank = rank;
}
