#include "global.h"
#include "main.h"
#include "menu.h"
#include "bg.h"
#include "window.h"
#include "text.h"
#include "string_util.h"
#include "international_string_util.h"
#include "script_menu.h"
#include "field_message_box.h"
#include "graphics.h"
#include "script.h"
#include "field_name_box.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "match_call.h"
#include "malloc.h"
#include "data.h"
#include "pokemon.h"
#include "strings.h"
#include "battle_setup.h"
#include "battle_pyramid.h"
#include "battle_frontier.h"
#include "trainer_hill.h"
#include "trainer_see.h"
#include "constants/speaker_names.h"
#include "constants/event_objects.h"
#include "constants/script_commands.h"
#include "constants/trainer_types.h"
#include "constants/trainers.h"
#include "constants/opponents.h"
#include "constants/species.h"

EWRAM_DATA u8 gSeSpeakerNameBuffers[SE_SPEAKER_INLINE_COUNT][SE_SPEAKER_NAME_LENGTH + 1] = {0};
EWRAM_DATA bool8 gSeSpeakerFromScript = FALSE;

#include "data/speaker_names.h"

static EWRAM_INIT u8 sNameboxWindowId = WINDOW_NONE;
EWRAM_DATA const u8 *gSpeakerName = NULL;

static const u32 sNameBoxDefaultGfx[] = INCGFX_U32("graphics/text_window/name_box.png", ".4bpp");
static const u32 sNameBoxPokenavGfx[] = INCGFX_U32("graphics/pokenav/name_box.png", ".4bpp");

static void DestroyNameboxFrame(void);
static void WindowFunc_DrawNamebox(u32, u32, u32, u32, u32, u32, u32);
static void WindowFunc_ClearNamebox(u8, u8, u8, u8, u8, u8);

void PrepareNamebox(u32 tileNum)
{
    u8 *strbuf = AllocZeroed(32 * sizeof(u8));
    if (FlagGet(OW_FLAG_SUPPRESS_NAME_BOX) || !gSpeakerName || !strbuf)
    {
        // Re-check again in case anything but !strbuf is TRUE.
        if (strbuf)
            Free(strbuf);

        DestroyNamebox();
        RedrawDialogueFrame();
        return;
    }

    StringExpandPlaceholders(strbuf, gSpeakerName);

    u32 fontId = FONT_SMALL;
    u32 winWidth = OW_NAME_BOX_DEFAULT_WIDTH;

    if (OW_NAME_BOX_USE_DYNAMIC_WIDTH)
    {
        winWidth = ConvertPixelWidthToTileWidth(GetStringWidth(fontId, strbuf, -1));
        if (winWidth > OW_NAME_BOX_DEFAULT_WIDTH)
            winWidth = OW_NAME_BOX_DEFAULT_WIDTH;
    }

    if (sNameboxWindowId != WINDOW_NONE)
    {
        DestroyNameboxFrame();
        RedrawDialogueFrame();
    }

    bool32 matchCall = IsMatchCallTaskActive();

    struct WindowTemplate template =
    {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 13,
        .width = winWidth,
        .height = OW_NAME_BOX_DEFAULT_HEIGHT,
        .paletteNum = matchCall ? 14 : DLG_WINDOW_PALETTE_NUM,
        .baseBlock = tileNum,
    };

    sNameboxWindowId = AddWindow(&template);
    if (sNameboxWindowId == WINDOW_NONE)
    {
        Free(strbuf);
        return;
    }
    FillNamebox();

    u8 colors[3] = {TEXT_COLOR_TRANSPARENT, OW_NAME_BOX_FOREGROUND_COLOR, OW_NAME_BOX_SHADOW_COLOR};
    int strX = GetStringCenterAlignXOffset(fontId, strbuf, (winWidth * 8));
    if (matchCall)
    {
        colors[1] = 1;
        colors[2] = 0;
    }

    union TextColor savedTextColors = SaveTextColors();
    AddTextPrinterParameterized3(sNameboxWindowId, fontId, strX, 0, colors, TEXT_SKIP_DRAW, strbuf);
    RestoreTextColors(savedTextColors);
    Free(strbuf);
}

u32 GetNameboxWindowId(void)
{
    return sNameboxWindowId;
}

void ResetNameboxData(void)
{
    sNameboxWindowId = WINDOW_NONE;
    gSpeakerName = NULL;
}

static void DestroyNameboxFrame(void)
{
    ClearNamebox(sNameboxWindowId, FALSE);
    ClearWindowTilemap(sNameboxWindowId);
    RemoveWindow(sNameboxWindowId);
}

void DestroyNamebox(void)
{
    if (sNameboxWindowId == WINDOW_NONE)
        return;

    DestroyNameboxFrame();
    ResetNameboxData();
}

u32 GetNameboxWidth(void)
{
    return gWindows[sNameboxWindowId].window.width;
}

static const u32 *GetNameboxGraphics(void)
{
    if (IsMatchCallTaskActive())
        return sNameBoxPokenavGfx;
    else
        return sNameBoxDefaultGfx;
}

void FillNamebox(void)
{
    u32 winSize = GetNameboxWidth();
    const u32 *gfx = GetNameboxGraphics();

    for (u32 i = 0; i < winSize; i++)
    {
        #define TILE(x) (8 * x)
        CopyToWindowPixelBuffer(sNameboxWindowId, &gfx[TILE(1)], TILE_SIZE_4BPP, i);
        CopyToWindowPixelBuffer(sNameboxWindowId, &gfx[TILE(4)], TILE_SIZE_4BPP, i + winSize);
        #undef TILE
    }
}

void DrawNamebox(u32 windowId, u32 tileNum, bool32 copyToVram)
{
    // manual instead of using CallWindowFunction for extra tileNum param
    struct WindowTemplate *w = &gWindows[windowId].window;
    u32 size = TILE_OFFSET_4BPP(NAME_BOX_BASE_TILES_TOTAL);

    LoadBgTiles(GetWindowAttribute(sNameboxWindowId, WINDOW_BG), GetNameboxGraphics(), size, tileNum);
    WindowFunc_DrawNamebox(w->bg, w->tilemapLeft, w->tilemapTop, w->width, w->height, w->paletteNum, tileNum);
    PutWindowTilemap(windowId);
    if (copyToVram == TRUE)
        CopyWindowToVram(windowId, COPYWIN_FULL);
}

void ClearNamebox(u32 windowId, bool32 copyToVram)
{
    CallWindowFunction(windowId, WindowFunc_ClearNamebox);
    ClearWindowTilemap(windowId);
    if (copyToVram == TRUE)
        CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void WindowFunc_DrawNamebox(u32 bg, u32 L, u32 T, u32 w, u32 h, u32 p, u32 tileNum)
{
    // left-most
    FillBgTilemapBufferRect(bg, tileNum,     L - 1, T,     1, 1, p);
    FillBgTilemapBufferRect(bg, tileNum + 3, L - 1, T + 1, 1, 1, p);

    // right-most
    FillBgTilemapBufferRect(bg, tileNum + 2, L + w, T,     1, 1, p);
    FillBgTilemapBufferRect(bg, tileNum + 5, L + w, T + 1, 1, 1, p);
}

static void WindowFunc_ClearNamebox(u8 bg, u8 L, u8 T, u8 w, u8 h, u8 p)
{
    FillBgTilemapBufferRect(bg, 0, L - 1, T, w + 2, h, 0); // palette doesn't matter
}

void SetSpeaker(struct ScriptContext *ctx)
{
    u32 arg = ScriptReadWord(ctx);
    const u8 *speaker = NULL;

    if (arg < SP_NAME_COUNT)
        speaker = gSpeakerNamesTable[arg];
    else if (arg >= ROM_START && arg < ROM_END)
        speaker = (const u8 *)arg;

    gSpeakerName = speaker;
    gSeSpeakerFromScript = (speaker != NULL);
}

// useful for other context e.g. match call
void TrySpawnAndShowNamebox(const u8 *speaker, u32 tileNum)
{
    gSpeakerName = speaker;
    if (sNameboxWindowId != WINDOW_NONE && gSpeakerName == NULL)
    {
        ClearNamebox(sNameboxWindowId, TRUE);
        DestroyNamebox();
        RedrawDialogueFrame();
        return;
    }
    else if (gSpeakerName == NULL)
    {
        return;
    }

    PrepareNamebox(tileNum);
    if (sNameboxWindowId != WINDOW_NONE)
        DrawNamebox(sNameboxWindowId, tileNum - NAME_BOX_BASE_TILES_TOTAL, TRUE);
}

bool32 IsSpeakerBuffered(const u8 *str)
{
    if (str[0] == EXT_CTRL_CODE_BEGIN
     && str[1] == EXT_CTRL_CODE_SPEAKER
     && str[2] < SP_NAME_COUNT)
    {
        gSpeakerName = gSpeakerNamesTable[str[2]];
    }

    u32 res = FALSE;
    if (gSpeakerName)
        res = TRUE;

    return res;
}

// Super Emerald: the dialogue used to name the speaker inline, as
// "{TEXT_COLORS x y z}Name:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} text".
// Move the prefix into the namebox. When a speaker changes mid-page, start a
// new page so the box always names the speaker of the visible dialogue.
static bool32 SE_IsDefaultTextColors(const u8 *s)
{
    return s[0] == EXT_CTRL_CODE_BEGIN && s[1] == EXT_CTRL_CODE_TEXT_COLORS
        && s[2] == TEXT_COLOR_DARK_GRAY && s[3] == TEXT_COLOR_LIGHT_GRAY && s[4] == TEXT_COLOR_WHITE;
}

static bool32 SE_TryCutSpeakerPrefix(u8 *str, u32 pos, u32 *nameCount)
{
    u32 q = pos, nameStart, nameEnd, end, len, i, slot;

    // skip font and similar codes in front of the name
    while (str[q] == EXT_CTRL_CODE_BEGIN && str[q + 1] != EXT_CTRL_CODE_TEXT_COLORS && str[q + 1] != EXT_CTRL_CODE_SPEAKER)
        q += 1 + max(1, GetExtCtrlCodeLength(str[q + 1]));
    if (str[q] != EXT_CTRL_CODE_BEGIN || str[q + 1] != EXT_CTRL_CODE_TEXT_COLORS)
        return 0;
    nameStart = q + 5;
    for (nameEnd = nameStart; nameEnd < nameStart + SE_SPEAKER_NAME_LENGTH; nameEnd++)
    {
        u8 c = str[nameEnd];
        if (c == CHAR_COLON || c == EOS || c == EXT_CTRL_CODE_BEGIN || c == CHAR_NEWLINE
         || c == CHAR_PROMPT_CLEAR || c == CHAR_PROMPT_SCROLL)
            break;
    }
    if (str[nameEnd] != CHAR_COLON || nameEnd == nameStart || !SE_IsDefaultTextColors(&str[nameEnd + 1]))
        return 0;
    end = nameEnd + 6;
    if (str[end] == CHAR_SPACE)
        end++;

    len = nameEnd - nameStart;
    for (slot = 0; slot < *nameCount; slot++)
    {
        const u8 *name = gSeSpeakerNameBuffers[slot];
        for (i = 0; i < len && name[i] == str[nameStart + i]; i++)
            ;
        if (i == len && name[i] == EOS)
            break;
    }

    if (slot == *nameCount)
    {
        if (slot == SE_SPEAKER_INLINE_COUNT)
            return FALSE;
        for (i = 0; i < len; i++)
            gSeSpeakerNameBuffers[slot][i] = str[nameStart + i];
        gSeSpeakerNameBuffers[slot][len] = EOS;
        ++*nameCount;
    }

    // [q, end) becomes {SPEAKER slot}
    str[q] = EXT_CTRL_CODE_BEGIN;
    str[q + 1] = EXT_CTRL_CODE_SPEAKER;
    str[q + 2] = SP_NAME_SE_INLINE_0 + slot;
    i = q + 3;
    while (str[end] != EOS)
        str[i++] = str[end++];
    str[i] = EOS;
    return TRUE;
}

void SE_MoveSpeakerNamesToNamebox(u8 *str)
{
    u32 i, nameCount = 0;

    if (!gSeSpeakerFromScript)
        gSpeakerName = NULL;
    gSeSpeakerFromScript = FALSE;

    bool32 atLineStart = TRUE;
    for (i = 0; str[i] != EOS; i++)
    {
        if (atLineStart && SE_TryCutSpeakerPrefix(str, i, &nameCount) && i != 0)
            str[i - 1] = CHAR_PROMPT_CLEAR;

        atLineStart = str[i] == CHAR_NEWLINE || str[i] == CHAR_PROMPT_SCROLL || str[i] == CHAR_PROMPT_CLEAR;
        if (str[i] == EXT_CTRL_CODE_BEGIN)
            i += max(1, GetExtCtrlCodeLength(str[i + 1]));
    }
}

static EWRAM_DATA u8 sSeDefaultSpeakerName[SE_SPEAKER_NAME_LENGTH + 1] = {0};

static const u8 sText_RoleBoy[] = _("Boy");
static const u8 sText_RoleGirl[] = _("Girl");
static const u8 sText_RoleMan[] = _("Man");
static const u8 sText_RoleWoman[] = _("Woman");
static const u8 sText_RoleOldMan[] = _("Old Man");
static const u8 sText_RoleOldWoman[] = _("Old Woman");
static const u8 sText_RoleNurse[] = _("Nurse");
static const u8 sText_RoleClerk[] = _("Clerk");
static const u8 sText_RoleCook[] = _("Cook");
static const u8 sText_RoleFatMan[] = _("Man");
static const u8 sText_RoleBaldingMan[] = _("Man");
static const u8 sText_RoleGameBoyKid[] = _("Boy");
static const u8 sText_RoleWorker[] = _("Worker");
static const u8 sText_RoleScientist[] = _("Scientist");
static const u8 sText_RolePoliceman[] = _("Policeman");
static const u8 sText_RoleCaptain[] = _("Captain");
static const u8 sText_RoleReceptionist[] = _("Receptionist");
static const u8 sText_RoleDeliveryman[] = _("Deliveryman");
static const u8 sText_RoleLittleBoy[] = _("Boy");
static const u8 sText_RoleLittleGirl[] = _("Girl");
static const u8 sText_RoleReporter[] = _("Reporter");
static const u8 sText_RoleArtist[] = _("Artist");
static const u8 sText_RoleGymGuy[] = _("Gym Guy");
static const u8 sText_RoleAttendant[] = _("Attendant");
static const u8 sText_RoleWaiter[] = _("Waiter");
static const u8 sText_RoleWaitress[] = _("Waitress");
static const u8 sText_RoleClown[] = _("Clown");
static const u8 sText_RoleMaid[] = _("Maid");
static const u8 sText_RolePokefan[] = _("PokéFan");
static const u8 sText_RoleTuber[] = _("Tuber");
static const u8 sText_RoleBeauty[] = _("Beauty");
static const u8 sText_RoleLady[] = _("Lady");
static const u8 sText_RoleDreamer[] = _("Dreamer");
static const u8 sText_NameProfBirch[] = _("Prof. Birch");
static const u8 sText_NameProfOak[] = _("Prof. Oak");
static const u8 sText_NameProfElm[] = _("Prof. Elm");
static const u8 sText_NameProfRowan[] = _("Prof. Rowan");
static const u8 sText_NameMay[] = _("May");
static const u8 sText_NameBrendan[] = _("Brendan");
static const u8 sText_NameWally[] = _("Wally");
static const u8 sText_NameSteven[] = _("Steven");
static const u8 sText_NameScott[] = _("Scott");
static const u8 sText_NameArchie[] = _("Archie");
static const u8 sText_NameMaxie[] = _("Maxie");
static const u8 sText_NameRed[] = _("Red");
static const u8 sText_NameLeaf[] = _("Leaf");

static const u8 sText_NameQuinty[] = _("Quinty");
static const u8 sText_NameAnabel[] = _("Anabel");
static const u8 sText_NameTucker[] = _("Tucker");
static const u8 sText_NameGreta[] = _("Greta");
static const u8 sText_NameSpenser[] = _("Spenser");
static const u8 sText_NameNoland[] = _("Noland");
static const u8 sText_NameLucy[] = _("Lucy");
static const u8 sText_NameTeala[] = _("Teala");
static const u8 sText_NameSidney[] = _("Sidney");
static const u8 sText_NamePhoebe[] = _("Phoebe");
static const u8 sText_NameGlacia[] = _("Glacia");
static const u8 sText_NameDrake[] = _("Drake");
static const u8 sText_NameRoxanne[] = _("Roxanne");
static const u8 sText_NameBrawly[] = _("Brawly");
static const u8 sText_NameWattson[] = _("Wattson");
static const u8 sText_NameFlannery[] = _("Flannery");
static const u8 sText_NameNorman[] = _("Norman");
static const u8 sText_NameWinona[] = _("Winona");
static const u8 sText_NameLiza[] = _("Liza");
static const u8 sText_NameTate[] = _("Tate");
static const u8 sText_NameWallace[] = _("Wallace");
static const u8 sText_NameJuan[] = _("Juan");
static const u8 sText_NameBrandon[] = _("Brandon");
static const u8 sText_NameBlue[] = _("Blue");
static const u8 sText_NameBill[] = _("Bill");
static const u8 sText_NameLance[] = _("Lance");
static const u8 sText_NameAgatha[] = _("Agatha");
static const u8 sText_NameDaisy[] = _("Daisy");
static const u8 sText_NameLorelei[] = _("Lorelei");
static const u8 sText_NameMrFuji[] = _("Mr. Fuji");
static const u8 sText_NameBruno[] = _("Bruno");
static const u8 sText_NameBrock[] = _("Brock");
static const u8 sText_NameMisty[] = _("Misty");
static const u8 sText_NameLtSurge[] = _("Lt. Surge");
static const u8 sText_NameErika[] = _("Erika");
static const u8 sText_NameKoga[] = _("Koga");
static const u8 sText_NameSabrina[] = _("Sabrina");
static const u8 sText_NameBlaine[] = _("Blaine");
static const u8 sText_NameGiovanni[] = _("Giovanni");
static const u8 sText_NameCelio[] = _("Celio");
static const u8 sText_NameJanine[] = _("Janine");
static const u8 sText_NameKaren[] = _("Karen");
static const u8 sText_NameArcher[] = _("Archer");
static const u8 sText_NameAriana[] = _("Ariana");
static const u8 sText_NameBugsy[] = _("Bugsy");
static const u8 sText_NameChuck[] = _("Chuck");
static const u8 sText_NameClair[] = _("Clair");
static const u8 sText_NameEusine[] = _("Eusine");
static const u8 sText_NameFalkner[] = _("Falkner");
static const u8 sText_NameGold[] = _("Gold");
static const u8 sText_NameJasmine[] = _("Jasmine");
static const u8 sText_NameKurt[] = _("Kurt");
static const u8 sText_NameMorty[] = _("Morty");
static const u8 sText_NamePetrel[] = _("Petrel");
static const u8 sText_NameProton[] = _("Proton");
static const u8 sText_NamePryce[] = _("Pryce");
static const u8 sText_NameSilver[] = _("Silver");
static const u8 sText_NameWhitney[] = _("Whitney");
static const u8 sText_NameWill[] = _("Will");
static const u8 sText_NameAaron[] = _("Aaron");
static const u8 sText_NameBarry[] = _("Barry");
static const u8 sText_NameBertha[] = _("Bertha");
static const u8 sText_NameBuck[] = _("Buck");
static const u8 sText_NameByron[] = _("Byron");
static const u8 sText_NameCandice[] = _("Candice");
static const u8 sText_NameCharon[] = _("Charon");
static const u8 sText_NameCheryl[] = _("Cheryl");
static const u8 sText_NameCynthia[] = _("Cynthia");
static const u8 sText_NameCyrus[] = _("Cyrus");
static const u8 sText_NameDawn[] = _("Dawn");
static const u8 sText_NameFantina[] = _("Fantina");
static const u8 sText_NameFlint[] = _("Flint");
static const u8 sText_NameGardenia[] = _("Gardenia");
static const u8 sText_NameJupiter[] = _("Jupiter");
static const u8 sText_NameLooker[] = _("Looker");
static const u8 sText_NameLucas[] = _("Lucas");
static const u8 sText_NameLucian[] = _("Lucian");
static const u8 sText_NameMarley[] = _("Marley");
static const u8 sText_NameMars[] = _("Mars");
static const u8 sText_NameMaylene[] = _("Maylene");
static const u8 sText_NameMira[] = _("Mira");
static const u8 sText_NamePalmer[] = _("Palmer");
static const u8 sText_NameRiley[] = _("Riley");
static const u8 sText_NameRoark[] = _("Roark");
static const u8 sText_NameSaturn[] = _("Saturn");
static const u8 sText_NameVolkner[] = _("Volkner");
static const u8 sText_NameWake[] = _("Wake");
static const u8 sText_NameAlder[] = _("Alder");
static const u8 sText_NameClemont[] = _("Clemont");
static const u8 sText_NameDiantha[] = _("Diantha");
static const u8 sText_NameGrant[] = _("Grant");
static const u8 sText_NameIris[] = _("Iris");
static const u8 sText_NameKorrina[] = _("Korrina");
static const u8 sText_NameLisia[] = _("Lisia");
static const u8 sText_NameMrStone[] = _("Mr. Stone");
static const u8 sText_NameOlympia[] = _("Olympia");
static const u8 sText_NameRamos[] = _("Ramos");
static const u8 sText_NameValerie[] = _("Valerie");
static const u8 sText_NameViola[] = _("Viola");
static const u8 sText_NameWulfric[] = _("Wulfric");
static const u8 sText_NameKris[] = _("Kris");
static const u8 sText_NameKukui[] = _("Kukui");
static const u8 sText_NameBurnet[] = _("Burnet");
static const u8 sText_NameHau[] = _("Hau");
static const u8 sText_NameMallow[] = _("Mallow");
static const u8 sText_NameLana[] = _("Lana");
static const u8 sText_NameOlivia[] = _("Olivia");
static const u8 sText_NameMina[] = _("Mina");
static const u8 sText_NameGladion[] = _("Gladion");
static const u8 sText_NameLusamine[] = _("Lusamine");
static const u8 sText_NameHop[] = _("Hop");
static const u8 sText_NameLeon[] = _("Leon");
static const u8 sText_NameMagnolia[] = _("Magnolia");
static const u8 sText_NameIlima[] = _("Ilima");
static const u8 sText_NameKiawe[] = _("Kiawe");
static const u8 sText_NameSophocles[] = _("Sophocles");
static const u8 sText_NameMolayne[] = _("Molayne");
static const u8 sText_NameKahili[] = _("Kahili");
static const u8 sText_NameMilo[] = _("Milo");
static const u8 sText_NameNessa[] = _("Nessa");
static const u8 sText_NameKabu[] = _("Kabu");
static const u8 sText_NameBea[] = _("Bea");
static const u8 sText_NameAllister[] = _("Allister");
static const u8 sText_NameOpal[] = _("Opal");
static const u8 sText_NameBede[] = _("Bede");
static const u8 sText_NameGordie[] = _("Gordie");
static const u8 sText_NameMelony[] = _("Melony");
static const u8 sText_NamePiers[] = _("Piers");
static const u8 sText_NameMarnie[] = _("Marnie");
static const u8 sText_NameRaihan[] = _("Raihan");
static const u8 sText_NameAvery[] = _("Avery");
static const u8 sText_NameKlara[] = _("Klara");
static const u8 sText_NameKaty[] = _("Katy");
static const u8 sText_NameBrassius[] = _("Brassius");
static const u8 sText_NameIono[] = _("Iono");
static const u8 sText_NameKofu[] = _("Kofu");
static const u8 sText_NameLarry[] = _("Larry");
static const u8 sText_NameRyme[] = _("Ryme");
static const u8 sText_NameTulip[] = _("Tulip");
static const u8 sText_NameGrusha[] = _("Grusha");
static const u8 sText_NameGeeta[] = _("Geeta");
static const u8 sText_NameZinnia[] = _("Zinnia");
static const u8 sText_NameAsh[] = _("Ash");
static const u8 sText_RoleBard[] = _("Bard");
static const u8 sText_RoleJudge[] = _("Judge");
static const u8 sText_RoleCameraman[] = _("Cameraman");
static const u8 sText_RoleHost[] = _("Host");

static bool32 SE_StringStartsWith(const u8 *str, const u8 *prefix)
{
    u32 i;

    for (i = 0; prefix[i] != EOS; i++)
    {
        if (str[i] != prefix[i])
            return FALSE;
    }
    return TRUE;
}

static bool32 SE_StringContains(const u8 *str, const u8 *needle)
{
    u32 i, j;

    for (i = 0; str[i] != EOS; i++)
    {
        for (j = 0; needle[j] != EOS && str[i + j] == needle[j]; j++)
            ;
        if (needle[j] == EOS)
            return TRUE;
    }
    return FALSE;
}

static bool32 SE_IsSystemFieldMessage(const u8 *str)
{
    static const u8 sObtained[] = _("Obtained ");
    static const u8 sBagFull[] = _("The Bag is full");
    static const u8 sTooBad[] = _("Too bad");
    static const u8 sFound[] = _(" found ");
    static const u8 sPut[] = _(" put ");
    static const u8 sTransferred[] = _(" was transferred");
    u32 nameLen = 0;

    if (str == NULL || str[0] == EOS)
        return TRUE;
    if (SE_StringStartsWith(str, sObtained)
     || SE_StringStartsWith(str, sBagFull)
     || SE_StringStartsWith(str, sTooBad)
     || SE_StringContains(str, sTransferred))
        return TRUE;

    while (gSaveBlock2Ptr->playerName[nameLen] != EOS)
        nameLen++;
    if (nameLen != 0 && SE_StringStartsWith(str, gSaveBlock2Ptr->playerName)
     && (SE_StringContains(str, sFound) || SE_StringContains(str, sPut)))
        return TRUE;

    return FALSE;
}

static u16 SE_ReadTrainerIdFromScript(const u8 *script, bool32 trainerObject)
{
    u32 i;
    u32 limit = trainerObject ? 128 : 64;

    if (script == NULL)
        return TRAINER_NONE;

    for (i = 0; i < limit; i++)
    {
        if (script[i] == SCR_OP_END || script[i] == SCR_OP_RETURN)
            break;
        if (script[i] == SCR_OP_TRAINERBATTLE)
        {
            u16 trainerId = script[i + 3] | (script[i + 4] << 8);
            if (trainerId != TRAINER_NONE && trainerId < TRAINERS_COUNT)
                return trainerId;
            return TRAINER_NONE;
        }
        if (!trainerObject && (script[i] == SCR_OP_GOTO || script[i] == SCR_OP_CALL))
            break;
    }
    return TRAINER_NONE;
}

static const u8 *SE_CopySpeakerName(const u8 *src)
{
    u32 i;

    if (src == NULL)
        return NULL;
    for (i = 0; i < SE_SPEAKER_NAME_LENGTH && src[i] != EOS; i++)
        sSeDefaultSpeakerName[i] = src[i];
    sSeDefaultSpeakerName[i] = EOS;
    if (sSeDefaultSpeakerName[0] == EOS)
        return NULL;
    return sSeDefaultSpeakerName;
}

static const u8 *SE_GetPokemonSpeakerName(u16 graphicsId)
{
    enum Species species = SPECIES_NONE;

    if (graphicsId & OBJ_EVENT_MON)
        species = graphicsId & OBJ_EVENT_MON_SPECIES_MASK;

    switch (graphicsId)
    {
    case OBJ_EVENT_GFX_ZIGZAGOON_1:
    case OBJ_EVENT_GFX_ZIGZAGOON_2:
        species = SPECIES_ZIGZAGOON;
        break;
    case OBJ_EVENT_GFX_PIKACHU:
    case OBJ_EVENT_GFX_PIKACHU_FRLG:
        species = SPECIES_PIKACHU;
        break;
    case OBJ_EVENT_GFX_AZUMARILL:
        species = SPECIES_AZUMARILL;
        break;
    case OBJ_EVENT_GFX_WINGULL:
        species = SPECIES_WINGULL;
        break;
    case OBJ_EVENT_GFX_AZURILL:
        species = SPECIES_AZURILL;
        break;
    case OBJ_EVENT_GFX_POOCHYENA:
        species = SPECIES_POOCHYENA;
        break;
    case OBJ_EVENT_GFX_KIRLIA:
        species = SPECIES_KIRLIA;
        break;
    case OBJ_EVENT_GFX_DUSCLOPS:
        species = SPECIES_DUSCLOPS;
        break;
    case OBJ_EVENT_GFX_SKITTY:
        species = SPECIES_SKITTY;
        break;
    case OBJ_EVENT_GFX_KECLEON:
        species = SPECIES_KECLEON;
        break;
    case OBJ_EVENT_GFX_SUDOWOODO:
        species = SPECIES_SUDOWOODO;
        break;
    case OBJ_EVENT_GFX_MEW:
        species = SPECIES_MEW;
        break;
    case OBJ_EVENT_GFX_LATIAS:
        species = SPECIES_LATIAS;
        break;
    case OBJ_EVENT_GFX_LATIOS:
        species = SPECIES_LATIOS;
        break;
    case OBJ_EVENT_GFX_KYOGRE_FRONT:
    case OBJ_EVENT_GFX_KYOGRE_ASLEEP:
    case OBJ_EVENT_GFX_KYOGRE_SIDE:
        species = SPECIES_KYOGRE;
        break;
    case OBJ_EVENT_GFX_GROUDON_FRONT:
    case OBJ_EVENT_GFX_GROUDON_ASLEEP:
    case OBJ_EVENT_GFX_GROUDON_SIDE:
        species = SPECIES_GROUDON;
        break;
    case OBJ_EVENT_GFX_RAYQUAZA:
    case OBJ_EVENT_GFX_RAYQUAZA_STILL:
        species = SPECIES_RAYQUAZA;
        break;
    case OBJ_EVENT_GFX_REGIROCK:
        species = SPECIES_REGIROCK;
        break;
    case OBJ_EVENT_GFX_REGICE:
        species = SPECIES_REGICE;
        break;
    case OBJ_EVENT_GFX_REGISTEEL:
        species = SPECIES_REGISTEEL;
        break;
    case OBJ_EVENT_GFX_DEOXYS:
    case OBJ_EVENT_GFX_DEOXYS_TRIANGLE:
    case OBJ_EVENT_GFX_DEOXYS_D:
    case OBJ_EVENT_GFX_DEOXYS_A:
    case OBJ_EVENT_GFX_DEOXYS_N:
        species = SPECIES_DEOXYS;
        break;
    case OBJ_EVENT_GFX_LUGIA:
        species = SPECIES_LUGIA;
        break;
    case OBJ_EVENT_GFX_HOOH:
        species = SPECIES_HO_OH;
        break;
    case OBJ_EVENT_GFX_SNORLAX:
    case OBJ_EVENT_GFX_SLEEPING_SNORLAX_HNS:
        species = SPECIES_SNORLAX;
        break;
    case OBJ_EVENT_GFX_SPEAROW:
        species = SPECIES_SPEAROW;
        break;
    case OBJ_EVENT_GFX_CUBONE:
        species = SPECIES_CUBONE;
        break;
    case OBJ_EVENT_GFX_POLIWRATH:
        species = SPECIES_POLIWRATH;
        break;
    case OBJ_EVENT_GFX_CLEFAIRY:
        species = SPECIES_CLEFAIRY;
        break;
    case OBJ_EVENT_GFX_PIDGEOT:
        species = SPECIES_PIDGEOT;
        break;
    case OBJ_EVENT_GFX_JIGGLYPUFF:
        species = SPECIES_JIGGLYPUFF;
        break;
    case OBJ_EVENT_GFX_PIDGEY:
        species = SPECIES_PIDGEY;
        break;
    case OBJ_EVENT_GFX_CHANSEY:
        species = SPECIES_CHANSEY;
        break;
    case OBJ_EVENT_GFX_OMANYTE:
        species = SPECIES_OMANYTE;
        break;
    case OBJ_EVENT_GFX_KANGASKHAN:
        species = SPECIES_KANGASKHAN;
        break;
    case OBJ_EVENT_GFX_PSYDUCK:
        species = SPECIES_PSYDUCK;
        break;
    case OBJ_EVENT_GFX_NIDORAN_F:
        species = SPECIES_NIDORAN_F;
        break;
    case OBJ_EVENT_GFX_NIDORAN_M:
        species = SPECIES_NIDORAN_M;
        break;
    case OBJ_EVENT_GFX_NIDORINO:
        species = SPECIES_NIDORINO;
        break;
    case OBJ_EVENT_GFX_MEOWTH:
        species = SPECIES_MEOWTH;
        break;
    case OBJ_EVENT_GFX_SEEL:
        species = SPECIES_SEEL;
        break;
    case OBJ_EVENT_GFX_VOLTORB:
        species = SPECIES_VOLTORB;
        break;
    case OBJ_EVENT_GFX_SLOWPOKE:
    case OBJ_EVENT_GFX_NO_TAIL_SLOWPOKE_HNS:
        species = SPECIES_SLOWPOKE;
        break;
    case OBJ_EVENT_GFX_SLOWBRO:
        species = SPECIES_SLOWBRO;
        break;
    case OBJ_EVENT_GFX_MACHOP:
        species = SPECIES_MACHOP;
        break;
    case OBJ_EVENT_GFX_WIGGLYTUFF:
        species = SPECIES_WIGGLYTUFF;
        break;
    case OBJ_EVENT_GFX_DODUO:
        species = SPECIES_DODUO;
        break;
    case OBJ_EVENT_GFX_FEAROW:
        species = SPECIES_FEAROW;
        break;
    case OBJ_EVENT_GFX_MACHOKE:
        species = SPECIES_MACHOKE;
        break;
    case OBJ_EVENT_GFX_LAPRAS:
    case OBJ_EVENT_GFX_SWIMMING_LAPRAS_HNS:
        species = SPECIES_LAPRAS;
        break;
    case OBJ_EVENT_GFX_ZAPDOS:
        species = SPECIES_ZAPDOS;
        break;
    case OBJ_EVENT_GFX_MOLTRES:
        species = SPECIES_MOLTRES;
        break;
    case OBJ_EVENT_GFX_ARTICUNO:
        species = SPECIES_ARTICUNO;
        break;
    case OBJ_EVENT_GFX_MEWTWO:
        species = SPECIES_MEWTWO;
        break;
    case OBJ_EVENT_GFX_ENTEI:
        species = SPECIES_ENTEI;
        break;
    case OBJ_EVENT_GFX_SUICUNE:
        species = SPECIES_SUICUNE;
        break;
    case OBJ_EVENT_GFX_RAIKOU:
        species = SPECIES_RAIKOU;
        break;
    case OBJ_EVENT_GFX_CELEBI:
        species = SPECIES_CELEBI;
        break;
    case OBJ_EVENT_GFX_KABUTO:
        species = SPECIES_KABUTO;
        break;
    case OBJ_EVENT_GFX_SHINY_GYARADOS_HNS:
        species = SPECIES_GYARADOS;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_ARCEUS:
        species = SPECIES_ARCEUS;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_AZELF:
        species = SPECIES_AZELF;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_BUNEARY:
        species = SPECIES_BUNEARY;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_CLEFAIRY:
        species = SPECIES_CLEFAIRY;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_CRESSELIA:
        species = SPECIES_CRESSELIA;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_DARKRAI:
        species = SPECIES_DARKRAI;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_DIALGA:
        species = SPECIES_DIALGA;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_DRIFLOON:
        species = SPECIES_DRIFLOON;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_GIRATINA_ALTERED:
        species = SPECIES_GIRATINA;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_HAPPINY:
        species = SPECIES_HAPPINY;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_HEATRAN:
        species = SPECIES_HEATRAN;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_MACHOP:
        species = SPECIES_MACHOP;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_MAGIKARP:
        species = SPECIES_MAGIKARP;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_MESPRIT:
        species = SPECIES_MESPRIT;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_PACHIRISU:
        species = SPECIES_PACHIRISU;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_PALKIA:
        species = SPECIES_PALKIA;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_PIKACHU:
        species = SPECIES_PIKACHU;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_PSYDUCK:
        species = SPECIES_PSYDUCK;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_REGIGIGAS:
        species = SPECIES_REGIGIGAS;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_SHAYMIN:
        species = SPECIES_SHAYMIN;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_SHROOMISH:
        species = SPECIES_SHROOMISH;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_SKITTY:
        species = SPECIES_SKITTY;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_TORCHIC:
        species = SPECIES_TORCHIC;
        break;
    case OBJ_EVENT_GFX_SINNOH_MON_UXIE:
        species = SPECIES_UXIE;
        break;
    case OBJ_EVENT_GFX_VIGOROTH_CARRYING_BOX:
    case OBJ_EVENT_GFX_VIGOROTH_FACING_AWAY:
        species = SPECIES_VIGOROTH;
        break;
    case OBJ_EVENT_GFX_KECLEON_BRIDGE_SHADOW:
        species = SPECIES_KECLEON;
        break;
    default:
        break;
    }

    if (species != SPECIES_NONE)
        return GetSpeciesName(species);
    return NULL;
}

static const u8 *SE_GetRoleLabelFromGraphics(u16 graphicsId)
{
    switch (graphicsId)
    {
    case OBJ_EVENT_GFX_MOM:
    case OBJ_EVENT_GFX_MOM_FRLG:
    case OBJ_EVENT_GFX_MOM_HNS:
        return gSpeakerNamesTable[SP_NAME_MOM];
    case OBJ_EVENT_GFX_NURSE:
    case OBJ_EVENT_GFX_NURSE_FRLG:
    case OBJ_EVENT_GFX_NURSE_HNS:
    case OBJ_EVENT_GFX_NURSE_CHANSEY_HNS:
    case OBJ_EVENT_GFX_UNION_ROOM_NURSE:
        return sText_RoleNurse;
    case OBJ_EVENT_GFX_MART_EMPLOYEE:
    case OBJ_EVENT_GFX_MART_EMPLOYEE_HNS:
    case OBJ_EVENT_GFX_CLERK:
        return sText_RoleClerk;
    case OBJ_EVENT_GFX_BOY_1:
    case OBJ_EVENT_GFX_BOY_2:
    case OBJ_EVENT_GFX_BOY_3:
    case OBJ_EVENT_GFX_BOY:
    case OBJ_EVENT_GFX_BOY_2_HNS:
        return sText_RoleBoy;
    case OBJ_EVENT_GFX_GIRL_1:
    case OBJ_EVENT_GFX_GIRL_2:
    case OBJ_EVENT_GFX_GIRL_3:
    case OBJ_EVENT_GFX_GIRL_1_HNS:
        return sText_RoleGirl;
    case OBJ_EVENT_GFX_LITTLE_BOY:
    case OBJ_EVENT_GFX_LITTLE_BOY_3:
    case OBJ_EVENT_GFX_LITTLE_BOY_FRLG:
    case OBJ_EVENT_GFX_LITTLE_BOY_HNS:
        return sText_RoleLittleBoy;
    case OBJ_EVENT_GFX_LITTLE_GIRL:
    case OBJ_EVENT_GFX_LITTLE_GIRL_FRLG:
    case OBJ_EVENT_GFX_LITTLE_GIRL_HNS:
        return sText_RoleLittleGirl;
    case OBJ_EVENT_GFX_MAN_1:
    case OBJ_EVENT_GFX_MAN_2:
    case OBJ_EVENT_GFX_MAN_3:
    case OBJ_EVENT_GFX_MAN_4:
    case OBJ_EVENT_GFX_MAN_5:
    case OBJ_EVENT_GFX_MAN:
    case OBJ_EVENT_GFX_MAN_HNS:
        return sText_RoleMan;
    case OBJ_EVENT_GFX_WOMAN_1:
    case OBJ_EVENT_GFX_WOMAN_2:
    case OBJ_EVENT_GFX_WOMAN_3:
    case OBJ_EVENT_GFX_WOMAN_4:
    case OBJ_EVENT_GFX_WOMAN_5:
    case OBJ_EVENT_GFX_WOMAN_1_FRLG:
    case OBJ_EVENT_GFX_WOMAN_2_FRLG:
    case OBJ_EVENT_GFX_WOMAN_3_FRLG:
    case OBJ_EVENT_GFX_WOMAN_1_HNS:
    case OBJ_EVENT_GFX_WOMAN_2_HNS:
    case OBJ_EVENT_GFX_WOMAN_3_HNS:
    case OBJ_EVENT_GFX_ROOFTOP_SALE_WOMAN:
    case OBJ_EVENT_GFX_SINNOH_MIDDLE_AGED_WOMAN:
        return sText_RoleWoman;
    case OBJ_EVENT_GFX_FAT_MAN:
    case OBJ_EVENT_GFX_FAT_MAN_FRLG:
    case OBJ_EVENT_GFX_FAT_MAN_HNS:
    case OBJ_EVENT_GFX_SINNOH_FAT_MAN:
        return sText_RoleFatMan;
    case OBJ_EVENT_GFX_OLD_MAN:
    case OBJ_EVENT_GFX_OLD_MAN_1:
    case OBJ_EVENT_GFX_OLD_MAN_2:
    case OBJ_EVENT_GFX_OLD_MAN_LYING_DOWN:
    case OBJ_EVENT_GFX_OLD_MAN_HNS:
    case OBJ_EVENT_GFX_OLD_MAN_2_HNS:
        return sText_RoleOldMan;
    case OBJ_EVENT_GFX_OLD_WOMAN:
    case OBJ_EVENT_GFX_OLD_WOMAN_FRLG:
    case OBJ_EVENT_GFX_OLD_WOMAN_HNS:
    case OBJ_EVENT_GFX_HOT_SPRINGS_OLD_WOMAN:
        return sText_RoleOldWoman;
    case OBJ_EVENT_GFX_BALDING_MAN:
    case OBJ_EVENT_GFX_BALDING_MAN_HNS:
        return sText_RoleBaldingMan;
    case OBJ_EVENT_GFX_COOK:
    case OBJ_EVENT_GFX_COOK_HNS:
    case OBJ_EVENT_GFX_CHEF:
        return sText_RoleCook;
    case OBJ_EVENT_GFX_GAMEBOY_KID:
    case OBJ_EVENT_GFX_GBA_KID:
    case OBJ_EVENT_GFX_GAMEBOY_KID_HNS:
        return sText_RoleGameBoyKid;
    case OBJ_EVENT_GFX_WORKER_M:
    case OBJ_EVENT_GFX_WORKER_F:
    case OBJ_EVENT_GFX_WORKER_M_HNS:
    case OBJ_EVENT_GFX_WORKER_F_HNS:
    case OBJ_EVENT_GFX_SINNOH_WORKER:
        return sText_RoleWorker;
    case OBJ_EVENT_GFX_SCIENTIST_1:
    case OBJ_EVENT_GFX_SCIENTIST_2:
    case OBJ_EVENT_GFX_SCIENTIST:
    case OBJ_EVENT_GFX_SCIENTIST_M_HNS:
    case OBJ_EVENT_GFX_SCIENTIST_F_HNS:
    case OBJ_EVENT_GFX_SINNOH_SCIENTIST_M:
    case OBJ_EVENT_GFX_SINNOH_SCIENTIST_F:
    case OBJ_EVENT_GFX_DEVON_EMPLOYEE:
        return sText_RoleScientist;
    case OBJ_EVENT_GFX_POLICEMAN:
    case OBJ_EVENT_GFX_OFFICER_HNS:
    case OBJ_EVENT_GFX_SINNOH_POLICEMAN:
        return sText_RolePoliceman;
    case OBJ_EVENT_GFX_CAPTAIN:
    case OBJ_EVENT_GFX_CAPTAIN_HNS:
        return sText_RoleCaptain;
    case OBJ_EVENT_GFX_LINK_RECEPTIONIST:
    case OBJ_EVENT_GFX_CABLE_CLUB_RECEPTIONIST:
    case OBJ_EVENT_GFX_UNION_ROOM_RECEPTIONIST:
    case OBJ_EVENT_GFX_LINK_RECEPTIONIST_HNS:
    case OBJ_EVENT_GFX_SINNOH_RECEPTIONIST:
    case OBJ_EVENT_GFX_SE_RECEPTIONIST_COUNTER:
        return sText_RoleReceptionist;
    case OBJ_EVENT_GFX_MG_DELIVERYMAN:
    case OBJ_EVENT_GFX_MYSTERY_GIFT_MAN:
    case OBJ_EVENT_GFX_MYSTERY_EVENT_DELIVERYMAN_HNS:
        return sText_RoleDeliveryman;
    case OBJ_EVENT_GFX_REPORTER_M:
    case OBJ_EVENT_GFX_REPORTER_F:
        return sText_RoleReporter;
    case OBJ_EVENT_GFX_ARTIST:
    case OBJ_EVENT_GFX_SINNOH_ARTIST:
        return sText_RoleArtist;
    case OBJ_EVENT_GFX_GYM_GUY:
    case OBJ_EVENT_GFX_GYM_GUY_HNS:
        return sText_RoleGymGuy;
    case OBJ_EVENT_GFX_ATTENDANT_F_HNS:
    case OBJ_EVENT_GFX_ATTENDANT_M_HNS:
        return sText_RoleAttendant;
    case OBJ_EVENT_GFX_SINNOH_WAITER:
        return sText_RoleWaiter;
    case OBJ_EVENT_GFX_SINNOH_WAITRESS:
        return sText_RoleWaitress;
    case OBJ_EVENT_GFX_SINNOH_CLOWN:
        return sText_RoleClown;
    case OBJ_EVENT_GFX_SINNOH_MAID:
        return sText_RoleMaid;
    case OBJ_EVENT_GFX_POKEFAN_M:
    case OBJ_EVENT_GFX_POKEFAN_F:
    case OBJ_EVENT_GFX_SINNOH_POKEFAN_M:
    case OBJ_EVENT_GFX_SINNOH_POKEFAN_F:
        return sText_RolePokefan;
    case OBJ_EVENT_GFX_TUBER_M:
    case OBJ_EVENT_GFX_TUBER_F:
    case OBJ_EVENT_GFX_TUBER_M_LAND:
    case OBJ_EVENT_GFX_TUBER_M_WATER:
    case OBJ_EVENT_GFX_TUBER_F_FRLG:
    case OBJ_EVENT_GFX_TUBER_M_HNS:
    case OBJ_EVENT_GFX_TUBER_M_SWIMMING:
        return sText_RoleTuber;
    case OBJ_EVENT_GFX_BEAUTY:
    case OBJ_EVENT_GFX_BEAUTY_FRLG:
    case OBJ_EVENT_GFX_BEAUTY_HNS:
    case OBJ_EVENT_GFX_SINNOH_BEAUTY:
        return sText_RoleBeauty;
    case OBJ_EVENT_GFX_SINNOH_LADY:
        return sText_RoleLady;
    case OBJ_EVENT_GFX_YOUNGSTER:
    case OBJ_EVENT_GFX_YOUNGSTER_FRLG:
    case OBJ_EVENT_GFX_YOUNGSTER_HNS:
        return gTrainerClasses[TRAINER_CLASS_YOUNGSTER].name;
    case OBJ_EVENT_GFX_BUG_CATCHER:
    case OBJ_EVENT_GFX_BUG_CATCHER_FRLG:
    case OBJ_EVENT_GFX_BUG_CATCHER_HNS:
    case OBJ_EVENT_GFX_SINNOH_BUG_CATCHER:
        return gTrainerClasses[TRAINER_CLASS_BUG_CATCHER].name;
    case OBJ_EVENT_GFX_LASS:
    case OBJ_EVENT_GFX_LASS_FRLG:
    case OBJ_EVENT_GFX_LASS_HNS:
    case OBJ_EVENT_GFX_SINNOH_LASS:
        return gTrainerClasses[TRAINER_CLASS_LASS].name;
    case OBJ_EVENT_GFX_CAMPER:
    case OBJ_EVENT_GFX_CAMPER_FRLG:
    case OBJ_EVENT_GFX_CAMPER_HNS:
        return gTrainerClasses[TRAINER_CLASS_CAMPER].name;
    case OBJ_EVENT_GFX_PICNICKER:
    case OBJ_EVENT_GFX_PICNICKER_FRLG:
    case OBJ_EVENT_GFX_PICNICKER_HNS:
        return gTrainerClasses[TRAINER_CLASS_PICNICKER].name;
    case OBJ_EVENT_GFX_HIKER:
    case OBJ_EVENT_GFX_HIKER_FRLG:
    case OBJ_EVENT_GFX_HIKER_HNS:
    case OBJ_EVENT_GFX_SINNOH_HIKER:
        return gTrainerClasses[TRAINER_CLASS_HIKER].name;
    case OBJ_EVENT_GFX_FISHERMAN:
    case OBJ_EVENT_GFX_FISHER:
    case OBJ_EVENT_GFX_FISHERMAN_HNS:
        return gTrainerClasses[TRAINER_CLASS_FISHERMAN].name;
    case OBJ_EVENT_GFX_SAILOR:
    case OBJ_EVENT_GFX_SAILOR_FRLG:
    case OBJ_EVENT_GFX_SAILOR_HNS:
        return gTrainerClasses[TRAINER_CLASS_SAILOR].name;
    case OBJ_EVENT_GFX_GENTLEMAN:
    case OBJ_EVENT_GFX_GENTLEMAN_FRLG:
    case OBJ_EVENT_GFX_GENTLEMAN_HNS:
    case OBJ_EVENT_GFX_SINNOH_GENTLEMAN:
        return gTrainerClasses[TRAINER_CLASS_GENTLEMAN].name;
    case OBJ_EVENT_GFX_BLACK_BELT:
    case OBJ_EVENT_GFX_BLACK_BELT_FRLG:
    case OBJ_EVENT_GFX_BLACK_BELT_HNS:
        return gTrainerClasses[TRAINER_CLASS_BLACK_BELT].name;
    case OBJ_EVENT_GFX_SWIMMER_M:
    case OBJ_EVENT_GFX_SWIMMER_M_LAND:
    case OBJ_EVENT_GFX_SWIMMER_M_WATER:
    case OBJ_EVENT_GFX_SWIMMER_M_HNS:
        return gTrainerClasses[TRAINER_CLASS_SWIMMER_M].name;
    case OBJ_EVENT_GFX_SWIMMER_F:
    case OBJ_EVENT_GFX_SWIMMER_F_LAND:
    case OBJ_EVENT_GFX_SWIMMER_F_WATER:
    case OBJ_EVENT_GFX_SWIMMER_F_HNS:
        return gTrainerClasses[TRAINER_CLASS_SWIMMER_F].name;
    case OBJ_EVENT_GFX_PSYCHIC_M:
    case OBJ_EVENT_GFX_PSYCHIC_M_HNS:
    case OBJ_EVENT_GFX_SINNOH_PSYCHIC_M:
        return gTrainerClasses[TRAINER_CLASS_PSYCHIC].name;
    case OBJ_EVENT_GFX_HEX_MANIAC:
        return gTrainerClasses[TRAINER_CLASS_HEX_MANIAC].name;
    case OBJ_EVENT_GFX_SCHOOL_KID_M:
    case OBJ_EVENT_GFX_SINNOH_SCHOOL_KID_F:
        return gTrainerClasses[TRAINER_CLASS_SCHOOL_KID].name;
    case OBJ_EVENT_GFX_RICH_BOY:
    case OBJ_EVENT_GFX_SINNOH_RICH_BOY:
        return gTrainerClasses[TRAINER_CLASS_RICH_BOY].name;
    case OBJ_EVENT_GFX_NINJA_BOY:
        return gTrainerClasses[TRAINER_CLASS_NINJA_BOY].name;
    case OBJ_EVENT_GFX_MANIAC:
    case OBJ_EVENT_GFX_POKE_MANIAC_FRLG:
        return gTrainerClasses[TRAINER_CLASS_POKEMANIAC].name;
    case OBJ_EVENT_GFX_COOLTRAINER_M:
    case OBJ_EVENT_GFX_COOLTRAINER_M_HNS:
        return gTrainerClasses[TRAINER_CLASS_COOLTRAINER].name;
    case OBJ_EVENT_GFX_COOLTRAINER_F:
    case OBJ_EVENT_GFX_COOLTRAINER_F_HNS:
        return gTrainerClasses[TRAINER_CLASS_COOLTRAINER].name;
    case OBJ_EVENT_GFX_RUNNING_TRIATHLETE_M:
    case OBJ_EVENT_GFX_RUNNING_TRIATHLETE_F:
    case OBJ_EVENT_GFX_CYCLING_TRIATHLETE_M:
    case OBJ_EVENT_GFX_CYCLING_TRIATHLETE_F:
        return gTrainerClasses[TRAINER_CLASS_TRIATHLETE].name;
    case OBJ_EVENT_GFX_EXPERT_M:
    case OBJ_EVENT_GFX_EXPERT_F:
        return gTrainerClasses[TRAINER_CLASS_EXPERT].name;
    case OBJ_EVENT_GFX_AQUA_MEMBER_M:
    case OBJ_EVENT_GFX_AQUA_MEMBER_F:
        return gTrainerClasses[TRAINER_CLASS_TEAM_AQUA].name;
    case OBJ_EVENT_GFX_MAGMA_MEMBER_M:
    case OBJ_EVENT_GFX_MAGMA_MEMBER_F:
        return gTrainerClasses[TRAINER_CLASS_TEAM_MAGMA].name;
    case OBJ_EVENT_GFX_ROCKET_M:
    case OBJ_EVENT_GFX_ROCKET_F:
    case OBJ_EVENT_GFX_ROCKET_M_HNS:
    case OBJ_EVENT_GFX_ROCKET_F_HNS:
        return gTrainerClasses[TRAINER_CLASS_TEAM_ROCKET_FRLG].name;
    case OBJ_EVENT_GFX_BIKER:
    case OBJ_EVENT_GFX_BIKER_HNS:
        return gTrainerClasses[TRAINER_CLASS_BIKER_FRLG].name;
    case OBJ_EVENT_GFX_CHANNELER:
    case OBJ_EVENT_GFX_CHANNELER_HNS:
        return gTrainerClasses[TRAINER_CLASS_CHANNELER_FRLG].name;
    case OBJ_EVENT_GFX_BURGLAR_HNS:
        return gTrainerClasses[TRAINER_CLASS_BURGLAR_FRLG].name;
    case OBJ_EVENT_GFX_ENGINEER_HNS:
        return gTrainerClasses[TRAINER_CLASS_ENGINEER_FRLG].name;
    case OBJ_EVENT_GFX_SUPER_NERD_HNS:
        return gTrainerClasses[TRAINER_CLASS_SUPER_NERD_FRLG].name;
    case OBJ_EVENT_GFX_JUGGLER_HNS:
        return gTrainerClasses[TRAINER_CLASS_JUGGLER_FRLG].name;
    case OBJ_EVENT_GFX_FIREBREATHER_HNS:
        return gTrainerClasses[TRAINER_CLASS_KINDLER].name;
    case OBJ_EVENT_GFX_SAGE_HNS:
    case OBJ_EVENT_GFX_SAGE_ELDER_HNS:
        return gTrainerClasses[TRAINER_CLASS_SAGE].name;
    case OBJ_EVENT_GFX_KIMONO_HNS:
        return gTrainerClasses[TRAINER_CLASS_KIMONO_GIRL].name;
    case OBJ_EVENT_GFX_SKIER_M_HNS:
    case OBJ_EVENT_GFX_SKIER_F_HNS:
    case OBJ_EVENT_GFX_SINNOH_SKIER_M:
    case OBJ_EVENT_GFX_SINNOH_SKIER_F:
        return gTrainerClasses[TRAINER_CLASS_SKIER].name;
    case OBJ_EVENT_GFX_BATTLE_GIRL_HNS:
    case OBJ_EVENT_GFX_SINNOH_BATTLE_GIRL:
        return gTrainerClasses[TRAINER_CLASS_BATTLE_GIRL].name;
    case OBJ_EVENT_GFX_TWIN:
    case OBJ_EVENT_GFX_TWIN_HNS:
        return gTrainerClasses[TRAINER_CLASS_TWINS].name;
    case OBJ_EVENT_GFX_ROCKER:
    case OBJ_EVENT_GFX_ROCKER_HNS:
        return gTrainerClasses[TRAINER_CLASS_ROCKER_FRLG].name;
    case OBJ_EVENT_GFX_CRUSH_GIRL:
        return gTrainerClasses[TRAINER_CLASS_CRUSH_GIRL_FRLG].name;
    case OBJ_EVENT_GFX_SINNOH_ACE_TRAINER_M:
    case OBJ_EVENT_GFX_SINNOH_ACE_TRAINER_F:
    case OBJ_EVENT_GFX_SINNOH_ACE_TRAINER_SNOW_M:
    case OBJ_EVENT_GFX_SINNOH_ACE_TRAINER_SNOW_F:
        return gTrainerClasses[TRAINER_CLASS_ACE_TRAINER].name;
    case OBJ_EVENT_GFX_SINNOH_AROMA_LADY:
        return gTrainerClasses[TRAINER_CLASS_AROMA_LADY].name;
    case OBJ_EVENT_GFX_SINNOH_BIRD_KEEPER:
        return gTrainerClasses[TRAINER_CLASS_BIRD_KEEPER].name;
    case OBJ_EVENT_GFX_SINNOH_BREEDER_M:
    case OBJ_EVENT_GFX_SINNOH_BREEDER_F:
        return gTrainerClasses[TRAINER_CLASS_PKMN_BREEDER].name;
    case OBJ_EVENT_GFX_SINNOH_COLLECTOR:
        return gTrainerClasses[TRAINER_CLASS_COLLECTOR].name;
    case OBJ_EVENT_GFX_SINNOH_CYCLIST_M:
        return gTrainerClasses[TRAINER_CLASS_CYCLIST].name;
    case OBJ_EVENT_GFX_SINNOH_DRAGON_TAMER:
        return gTrainerClasses[TRAINER_CLASS_DRAGON_TAMER].name;
    case OBJ_EVENT_GFX_SINNOH_GALAXY_GRUNT_M:
    case OBJ_EVENT_GFX_SINNOH_GALAXY_GRUNT_F:
        return gTrainerClasses[TRAINER_CLASS_TEAM_GALACTIC].name;
    case OBJ_EVENT_GFX_SINNOH_GUITARIST:
        return gTrainerClasses[TRAINER_CLASS_GUITARIST].name;
    case OBJ_EVENT_GFX_SINNOH_PARASOL_LADY:
        return gTrainerClasses[TRAINER_CLASS_PARASOL_LADY].name;
    case OBJ_EVENT_GFX_SINNOH_POKE_KID:
        return gTrainerClasses[TRAINER_CLASS_POKE_KID].name;
    case OBJ_EVENT_GFX_SINNOH_PSYCHIC_F:
        return gTrainerClasses[TRAINER_CLASS_PSYCHIC].name;
    case OBJ_EVENT_GFX_SINNOH_RANGER_M:
    case OBJ_EVENT_GFX_SINNOH_RANGER_F:
        return gTrainerClasses[TRAINER_CLASS_PKMN_RANGER].name;
    case OBJ_EVENT_GFX_SINNOH_RUIN_MANIAC:
        return gTrainerClasses[TRAINER_CLASS_RUIN_MANIAC].name;
    case OBJ_EVENT_GFX_SINNOH_SOCIALITE:
        return gTrainerClasses[TRAINER_CLASS_SOCIALITE].name;
    case OBJ_EVENT_GFX_SE_DREAMER:
        return sText_RoleDreamer;
    case OBJ_EVENT_GFX_BARD:
        return sText_RoleBard;
    case OBJ_EVENT_GFX_CONTEST_JUDGE:
        return sText_RoleJudge;
    case OBJ_EVENT_GFX_CAMERAMAN:
        return sText_RoleCameraman;
    case OBJ_EVENT_GFX_TEACHY_TV_HOST:
        return sText_RoleHost;
    case OBJ_EVENT_GFX_TRAINER_TOWER_DUDE:
    case OBJ_EVENT_GFX_BATTLE_TOWER_TRAINER_DUDE_HNS:
        return sText_RoleAttendant;
    case OBJ_EVENT_GFX_SINNOH_BRUJA:
        return gTrainerClasses[TRAINER_CLASS_HEX_MANIAC].name;
    case OBJ_EVENT_GFX_PLAYER_XY_G_NORMAL:
    case OBJ_EVENT_GFX_PLAYER_XY_G_MACH_BIKE:
    case OBJ_EVENT_GFX_PLAYER_XY_G_ACRO_BIKE:
    case OBJ_EVENT_GFX_PLAYER_XY_G_FISHING:
        return sText_RoleGirl;
    default:
        return NULL;
    }
}

static const u8 *SE_GetNamedCharacterLabel(u16 graphicsId)
{
    switch (graphicsId)
    {
    case OBJ_EVENT_GFX_PROF_BIRCH:
        return sText_NameProfBirch;
    case OBJ_EVENT_GFX_PROF_OAK:
    case OBJ_EVENT_GFX_PROF_OAK_HNS:
        return sText_NameProfOak;
    case OBJ_EVENT_GFX_ELM_HNS:
        return sText_NameProfElm;
    case OBJ_EVENT_GFX_SINNOH_ROWAN:
        return sText_NameProfRowan;
    case OBJ_EVENT_GFX_MAY_NORMAL:
    case OBJ_EVENT_GFX_MAY_MACH_BIKE:
    case OBJ_EVENT_GFX_MAY_ACRO_BIKE:
    case OBJ_EVENT_GFX_MAY_SURFING:
    case OBJ_EVENT_GFX_MAY_UNDERWATER:
    case OBJ_EVENT_GFX_MAY_FIELD_MOVE:
    case OBJ_EVENT_GFX_MAY_FISHING:
    case OBJ_EVENT_GFX_MAY_WATERING:
    case OBJ_EVENT_GFX_MAY_DECORATING:
    case OBJ_EVENT_GFX_RIVAL_MAY_NORMAL:
    case OBJ_EVENT_GFX_RIVAL_MAY_MACH_BIKE:
    case OBJ_EVENT_GFX_RIVAL_MAY_ACRO_BIKE:
    case OBJ_EVENT_GFX_RIVAL_MAY_SURFING:
    case OBJ_EVENT_GFX_RIVAL_MAY_FIELD_MOVE:
    case OBJ_EVENT_GFX_LINK_MAY:
    case OBJ_EVENT_GFX_LINK_RS_MAY:
        return sText_NameMay;
    case OBJ_EVENT_GFX_BRENDAN_NORMAL:
    case OBJ_EVENT_GFX_BRENDAN_MACH_BIKE:
    case OBJ_EVENT_GFX_BRENDAN_ACRO_BIKE:
    case OBJ_EVENT_GFX_BRENDAN_SURFING:
    case OBJ_EVENT_GFX_BRENDAN_UNDERWATER:
    case OBJ_EVENT_GFX_BRENDAN_FIELD_MOVE:
    case OBJ_EVENT_GFX_BRENDAN_FISHING:
    case OBJ_EVENT_GFX_BRENDAN_WATERING:
    case OBJ_EVENT_GFX_BRENDAN_DECORATING:
    case OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL:
    case OBJ_EVENT_GFX_RIVAL_BRENDAN_MACH_BIKE:
    case OBJ_EVENT_GFX_RIVAL_BRENDAN_ACRO_BIKE:
    case OBJ_EVENT_GFX_RIVAL_BRENDAN_SURFING:
    case OBJ_EVENT_GFX_RIVAL_BRENDAN_FIELD_MOVE:
    case OBJ_EVENT_GFX_LINK_BRENDAN:
    case OBJ_EVENT_GFX_LINK_RS_BRENDAN:
        return sText_NameBrendan;
    case OBJ_EVENT_GFX_WALLY:
        return sText_NameWally;
    case OBJ_EVENT_GFX_STEVEN:
    case OBJ_EVENT_GFX_STEVEN_HNS:
        return sText_NameSteven;
    case OBJ_EVENT_GFX_SCOTT:
        return sText_NameScott;
    case OBJ_EVENT_GFX_ARCHIE:
        return sText_NameArchie;
    case OBJ_EVENT_GFX_MAXIE:
        return sText_NameMaxie;
    case OBJ_EVENT_GFX_RED:
    case OBJ_EVENT_GFX_RED_NORMAL:
    case OBJ_EVENT_GFX_RED_BIKE:
    case OBJ_EVENT_GFX_RED_SURF:
    case OBJ_EVENT_GFX_RED_FIELD_MOVE:
    case OBJ_EVENT_GFX_RED_FISH:
    case OBJ_EVENT_GFX_RED_VS_SEEKER:
    case OBJ_EVENT_GFX_RED_VS_SEEKER_BIKE:
    case OBJ_EVENT_GFX_RED_NORMAL_HNS:
    case OBJ_EVENT_GFX_PLAYER_RED_NORMAL:
    case OBJ_EVENT_GFX_PLAYER_RED_MACH_BIKE:
    case OBJ_EVENT_GFX_PLAYER_RED_ACRO_BIKE:
    case OBJ_EVENT_GFX_PLAYER_RED_FISHING:
        return sText_NameRed;
    case OBJ_EVENT_GFX_LEAF:
    case OBJ_EVENT_GFX_GREEN_NORMAL:
    case OBJ_EVENT_GFX_GREEN_BIKE:
    case OBJ_EVENT_GFX_GREEN_SURF:
    case OBJ_EVENT_GFX_GREEN_FIELD_MOVE:
    case OBJ_EVENT_GFX_GREEN_FISH:
    case OBJ_EVENT_GFX_GREEN_VS_SEEKER:
    case OBJ_EVENT_GFX_GREEN_VS_SEEKER_BIKE:
    case OBJ_EVENT_GFX_PLAYER_LEAF_NORMAL:
    case OBJ_EVENT_GFX_PLAYER_LEAF_MACH_BIKE:
    case OBJ_EVENT_GFX_PLAYER_LEAF_ACRO_BIKE:
    case OBJ_EVENT_GFX_PLAYER_LEAF_FISHING:
        return sText_NameLeaf;
    case OBJ_EVENT_GFX_QUINTY_PLUMP:
        return sText_NameQuinty;
    case OBJ_EVENT_GFX_ANABEL:
        return sText_NameAnabel;
    case OBJ_EVENT_GFX_TUCKER:
        return sText_NameTucker;
    case OBJ_EVENT_GFX_GRETA:
        return sText_NameGreta;
    case OBJ_EVENT_GFX_SPENSER:
        return sText_NameSpenser;
    case OBJ_EVENT_GFX_NOLAND:
        return sText_NameNoland;
    case OBJ_EVENT_GFX_LUCY:
        return sText_NameLucy;
    case OBJ_EVENT_GFX_TEALA:
        return sText_NameTeala;
    case OBJ_EVENT_GFX_SIDNEY:
        return sText_NameSidney;
    case OBJ_EVENT_GFX_PHOEBE:
        return sText_NamePhoebe;
    case OBJ_EVENT_GFX_GLACIA:
        return sText_NameGlacia;
    case OBJ_EVENT_GFX_DRAKE:
        return sText_NameDrake;
    case OBJ_EVENT_GFX_ROXANNE:
        return sText_NameRoxanne;
    case OBJ_EVENT_GFX_BRAWLY:
        return sText_NameBrawly;
    case OBJ_EVENT_GFX_WATTSON:
        return sText_NameWattson;
    case OBJ_EVENT_GFX_FLANNERY:
        return sText_NameFlannery;
    case OBJ_EVENT_GFX_NORMAN:
        return sText_NameNorman;
    case OBJ_EVENT_GFX_WINONA:
        return sText_NameWinona;
    case OBJ_EVENT_GFX_LIZA:
        return sText_NameLiza;
    case OBJ_EVENT_GFX_TATE:
        return sText_NameTate;
    case OBJ_EVENT_GFX_WALLACE:
        return sText_NameWallace;
    case OBJ_EVENT_GFX_JUAN:
        return sText_NameJuan;
    case OBJ_EVENT_GFX_BRANDON:
        return sText_NameBrandon;
    case OBJ_EVENT_GFX_BLUE:
    case OBJ_EVENT_GFX_BLUE_HNS:
        return sText_NameBlue;
    case OBJ_EVENT_GFX_BILL:
    case OBJ_EVENT_GFX_BILL_HNS:
        return sText_NameBill;
    case OBJ_EVENT_GFX_LANCE:
    case OBJ_EVENT_GFX_LANCE_HNS:
        return sText_NameLance;
    case OBJ_EVENT_GFX_AGATHA:
        return sText_NameAgatha;
    case OBJ_EVENT_GFX_DAISY:
        return sText_NameDaisy;
    case OBJ_EVENT_GFX_LORELEI:
        return sText_NameLorelei;
    case OBJ_EVENT_GFX_MR_FUJI:
        return sText_NameMrFuji;
    case OBJ_EVENT_GFX_BRUNO:
    case OBJ_EVENT_GFX_BRUNO_HNS:
        return sText_NameBruno;
    case OBJ_EVENT_GFX_BROCK:
    case OBJ_EVENT_GFX_BROCK_HNS:
        return sText_NameBrock;
    case OBJ_EVENT_GFX_MISTY:
    case OBJ_EVENT_GFX_MISTY_HNS:
        return sText_NameMisty;
    case OBJ_EVENT_GFX_LT_SURGE:
    case OBJ_EVENT_GFX_SURGE_HNS:
        return sText_NameLtSurge;
    case OBJ_EVENT_GFX_ERIKA:
    case OBJ_EVENT_GFX_ERIKA_HNS:
        return sText_NameErika;
    case OBJ_EVENT_GFX_KOGA:
    case OBJ_EVENT_GFX_KOGA_HNS:
        return sText_NameKoga;
    case OBJ_EVENT_GFX_SABRINA:
    case OBJ_EVENT_GFX_SABRINA_HNS:
        return sText_NameSabrina;
    case OBJ_EVENT_GFX_BLAINE:
    case OBJ_EVENT_GFX_BLAINE_HNS:
        return sText_NameBlaine;
    case OBJ_EVENT_GFX_GIOVANNI:
    case OBJ_EVENT_GFX_GIOVANNI_HNS:
        return sText_NameGiovanni;
    case OBJ_EVENT_GFX_CELIO:
        return sText_NameCelio;
    case OBJ_EVENT_GFX_JANINE:
    case OBJ_EVENT_GFX_JANINE_HNS:
        return sText_NameJanine;
    case OBJ_EVENT_GFX_KAREN:
    case OBJ_EVENT_GFX_KAREN_HNS:
        return sText_NameKaren;
    case OBJ_EVENT_GFX_ARCHER_HNS:
        return sText_NameArcher;
    case OBJ_EVENT_GFX_ARIANA_HNS:
        return sText_NameAriana;
    case OBJ_EVENT_GFX_BUGSY_HNS:
        return sText_NameBugsy;
    case OBJ_EVENT_GFX_CHUCK_HNS:
        return sText_NameChuck;
    case OBJ_EVENT_GFX_CLAIR_HNS:
        return sText_NameClair;
    case OBJ_EVENT_GFX_EUSINE_HNS:
        return sText_NameEusine;
    case OBJ_EVENT_GFX_FALKNER_HNS:
        return sText_NameFalkner;
    case OBJ_EVENT_GFX_GOLD_NORMAL_HNS:
    case OBJ_EVENT_GFX_PLAYER_GOLD_NORMAL:
    case OBJ_EVENT_GFX_PLAYER_GOLD_MACH_BIKE:
    case OBJ_EVENT_GFX_PLAYER_GOLD_ACRO_BIKE:
    case OBJ_EVENT_GFX_PLAYER_GOLD_FISHING:
        return sText_NameGold;
    case OBJ_EVENT_GFX_JASMINE_HNS:
    case OBJ_EVENT_GFX_SINNOH_JASMINE:
        return sText_NameJasmine;
    case OBJ_EVENT_GFX_KURT_HNS:
    case OBJ_EVENT_GFX_KURT_LYING_DOWN_HNS:
        return sText_NameKurt;
    case OBJ_EVENT_GFX_MORTY_HNS:
        return sText_NameMorty;
    case OBJ_EVENT_GFX_PETREL_HNS:
        return sText_NamePetrel;
    case OBJ_EVENT_GFX_PROTON_HNS:
        return sText_NameProton;
    case OBJ_EVENT_GFX_PRYCE_HNS:
        return sText_NamePryce;
    case OBJ_EVENT_GFX_SILVER_HNS:
        return sText_NameSilver;
    case OBJ_EVENT_GFX_WHITNEY_HNS:
        return sText_NameWhitney;
    case OBJ_EVENT_GFX_WILL_HNS:
        return sText_NameWill;
    case OBJ_EVENT_GFX_SINNOH_AARON:
        return sText_NameAaron;
    case OBJ_EVENT_GFX_SINNOH_BARRY:
        return sText_NameBarry;
    case OBJ_EVENT_GFX_SINNOH_BERTHA:
        return sText_NameBertha;
    case OBJ_EVENT_GFX_SINNOH_BUCK:
        return sText_NameBuck;
    case OBJ_EVENT_GFX_SINNOH_BYRON:
        return sText_NameByron;
    case OBJ_EVENT_GFX_SINNOH_CANDICE:
        return sText_NameCandice;
    case OBJ_EVENT_GFX_SINNOH_CHARON:
        return sText_NameCharon;
    case OBJ_EVENT_GFX_SINNOH_CHERYL:
        return sText_NameCheryl;
    case OBJ_EVENT_GFX_SINNOH_CYNTHIA:
        return sText_NameCynthia;
    case OBJ_EVENT_GFX_SINNOH_CYRUS:
        return sText_NameCyrus;
    case OBJ_EVENT_GFX_SINNOH_DAWN:
        return sText_NameDawn;
    case OBJ_EVENT_GFX_SINNOH_FANTINA:
        return sText_NameFantina;
    case OBJ_EVENT_GFX_SINNOH_FLINT:
        return sText_NameFlint;
    case OBJ_EVENT_GFX_SINNOH_GARDENIA:
        return sText_NameGardenia;
    case OBJ_EVENT_GFX_SINNOH_JUPITER:
        return sText_NameJupiter;
    case OBJ_EVENT_GFX_SINNOH_LOOKER:
        return sText_NameLooker;
    case OBJ_EVENT_GFX_SINNOH_LUCAS:
    case OBJ_EVENT_GFX_PLAYER_LUCAS_NORMAL:
    case OBJ_EVENT_GFX_PLAYER_LUCAS_MACH_BIKE:
    case OBJ_EVENT_GFX_PLAYER_LUCAS_ACRO_BIKE:
    case OBJ_EVENT_GFX_PLAYER_LUCAS_FISHING:
        return sText_NameLucas;
    case OBJ_EVENT_GFX_SINNOH_LUCIAN:
        return sText_NameLucian;
    case OBJ_EVENT_GFX_SINNOH_MARLEY:
        return sText_NameMarley;
    case OBJ_EVENT_GFX_SINNOH_MARS:
        return sText_NameMars;
    case OBJ_EVENT_GFX_SINNOH_MAYLENE:
        return sText_NameMaylene;
    case OBJ_EVENT_GFX_SINNOH_MIRA:
        return sText_NameMira;
    case OBJ_EVENT_GFX_SINNOH_PALMER:
        return sText_NamePalmer;
    case OBJ_EVENT_GFX_SINNOH_RILEY:
        return sText_NameRiley;
    case OBJ_EVENT_GFX_SINNOH_ROARK:
        return sText_NameRoark;
    case OBJ_EVENT_GFX_SINNOH_SATURN:
        return sText_NameSaturn;
    case OBJ_EVENT_GFX_SINNOH_VOLKNER:
        return sText_NameVolkner;
    case OBJ_EVENT_GFX_SINNOH_WAKE:
        return sText_NameWake;
    case OBJ_EVENT_GFX_SE_ALDER:
        return sText_NameAlder;
    case OBJ_EVENT_GFX_SE_CLEMONT:
        return sText_NameClemont;
    case OBJ_EVENT_GFX_SE_DIANTHA:
        return sText_NameDiantha;
    case OBJ_EVENT_GFX_SE_GRANT:
        return sText_NameGrant;
    case OBJ_EVENT_GFX_SE_IRIS:
        return sText_NameIris;
    case OBJ_EVENT_GFX_SE_KORRINA:
        return sText_NameKorrina;
    case OBJ_EVENT_GFX_SE_LISIA:
        return sText_NameLisia;
    case OBJ_EVENT_GFX_SE_MR_STONE:
        return sText_NameMrStone;
    case OBJ_EVENT_GFX_SE_OLYMPIA:
        return sText_NameOlympia;
    case OBJ_EVENT_GFX_SE_RAMOS:
        return sText_NameRamos;
    case OBJ_EVENT_GFX_SE_VALERIE:
        return sText_NameValerie;
    case OBJ_EVENT_GFX_SE_VIOLA:
        return sText_NameViola;
    case OBJ_EVENT_GFX_SE_WULFRIC:
        return sText_NameWulfric;
    case OBJ_EVENT_GFX_SE_KRIS:
    case OBJ_EVENT_GFX_PLAYER_KRIS_NORMAL:
    case OBJ_EVENT_GFX_PLAYER_KRIS_MACH_BIKE:
    case OBJ_EVENT_GFX_PLAYER_KRIS_ACRO_BIKE:
    case OBJ_EVENT_GFX_PLAYER_KRIS_FISHING:
        return sText_NameKris;
    case OBJ_EVENT_GFX_SE_KUKUI:
        return sText_NameKukui;
    case OBJ_EVENT_GFX_SE_BURNET:
        return sText_NameBurnet;
    case OBJ_EVENT_GFX_SE_HAU:
        return sText_NameHau;
    case OBJ_EVENT_GFX_SE_MALLOW:
        return sText_NameMallow;
    case OBJ_EVENT_GFX_SE_LANA:
        return sText_NameLana;
    case OBJ_EVENT_GFX_SE_OLIVIA:
        return sText_NameOlivia;
    case OBJ_EVENT_GFX_SE_MINA:
        return sText_NameMina;
    case OBJ_EVENT_GFX_SE_GLADION:
        return sText_NameGladion;
    case OBJ_EVENT_GFX_SE_LUSAMINE:
        return sText_NameLusamine;
    case OBJ_EVENT_GFX_SE_HOP:
        return sText_NameHop;
    case OBJ_EVENT_GFX_SE_LEON:
        return sText_NameLeon;
    case OBJ_EVENT_GFX_SE_MAGNOLIA:
        return sText_NameMagnolia;
    case OBJ_EVENT_GFX_SE_ILIMA:
        return sText_NameIlima;
    case OBJ_EVENT_GFX_SE_KIAWE:
        return sText_NameKiawe;
    case OBJ_EVENT_GFX_SE_SOPHOCLES:
        return sText_NameSophocles;
    case OBJ_EVENT_GFX_SE_MOLAYNE:
        return sText_NameMolayne;
    case OBJ_EVENT_GFX_SE_KAHILI:
        return sText_NameKahili;
    case OBJ_EVENT_GFX_SE_MILO:
        return sText_NameMilo;
    case OBJ_EVENT_GFX_SE_NESSA:
        return sText_NameNessa;
    case OBJ_EVENT_GFX_SE_KABU:
        return sText_NameKabu;
    case OBJ_EVENT_GFX_SE_BEA:
        return sText_NameBea;
    case OBJ_EVENT_GFX_SE_ALLISTER:
        return sText_NameAllister;
    case OBJ_EVENT_GFX_SE_OPAL:
        return sText_NameOpal;
    case OBJ_EVENT_GFX_SE_BEDE:
        return sText_NameBede;
    case OBJ_EVENT_GFX_SE_GORDIE:
        return sText_NameGordie;
    case OBJ_EVENT_GFX_SE_MELONY:
        return sText_NameMelony;
    case OBJ_EVENT_GFX_SE_PIERS:
        return sText_NamePiers;
    case OBJ_EVENT_GFX_SE_MARNIE:
        return sText_NameMarnie;
    case OBJ_EVENT_GFX_SE_RAIHAN:
        return sText_NameRaihan;
    case OBJ_EVENT_GFX_SE_AVERY:
        return sText_NameAvery;
    case OBJ_EVENT_GFX_SE_KLARA:
        return sText_NameKlara;
    case OBJ_EVENT_GFX_SE_KATY:
        return sText_NameKaty;
    case OBJ_EVENT_GFX_SE_BRASSIUS:
        return sText_NameBrassius;
    case OBJ_EVENT_GFX_SE_IONO:
        return sText_NameIono;
    case OBJ_EVENT_GFX_SE_KOFU:
        return sText_NameKofu;
    case OBJ_EVENT_GFX_SE_LARRY:
        return sText_NameLarry;
    case OBJ_EVENT_GFX_SE_RYME:
        return sText_NameRyme;
    case OBJ_EVENT_GFX_SE_TULIP:
        return sText_NameTulip;
    case OBJ_EVENT_GFX_SE_GRUSHA:
        return sText_NameGrusha;
    case OBJ_EVENT_GFX_SE_GEETA:
        return sText_NameGeeta;
    case OBJ_EVENT_GFX_SE_ZINNIA:
        return sText_NameZinnia;
    case OBJ_EVENT_GFX_PLAYER_S_ASH_NORMAL:
    case OBJ_EVENT_GFX_PLAYER_S_ASH_MACH_BIKE:
    case OBJ_EVENT_GFX_PLAYER_S_ASH_ACRO_BIKE:
    case OBJ_EVENT_GFX_PLAYER_S_ASH_FISHING:
    case OBJ_EVENT_GFX_PLAYER_H_ASH_NORMAL:
    case OBJ_EVENT_GFX_PLAYER_H_ASH_MACH_BIKE:
    case OBJ_EVENT_GFX_PLAYER_H_ASH_ACRO_BIKE:
    case OBJ_EVENT_GFX_PLAYER_H_ASH_FISHING:
        return sText_NameAsh;
    default:
        return NULL;
    }
}

static struct ObjectEvent *SE_GetTalkedNpc(void)
{
    u8 objectEventId;

    if (gSpecialVar_LastTalked == LOCALID_NONE || gSpecialVar_LastTalked == LOCALID_PLAYER)
        return NULL;
    if (TryGetObjectEventIdByLocalIdAndMap(gSpecialVar_LastTalked, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &objectEventId))
        return NULL;
    if (!gObjectEvents[objectEventId].active || gObjectEvents[objectEventId].isPlayer)
        return NULL;
    return &gObjectEvents[objectEventId];
}

static bool32 SE_IsTalkingPerson(struct ObjectEvent *objectEvent)
{
    const struct ObjectEventGraphicsInfo *info;

    if (objectEvent == NULL)
        return FALSE;
    if (objectEvent->inanimate)
        return FALSE;
    info = GetObjectEventGraphicsInfo(objectEvent->graphicsId);
    if (info != NULL && info->inanimate)
        return FALSE;
    return TRUE;
}

static const u8 *SE_GetFacilityTrainerName(void)
{
    u16 trainerId;

    if (CurrentBattlePyramidLocation() != PYRAMID_LOCATION_NONE)
    {
        trainerId = LocalIdToPyramidTrainerId(gSpecialVar_LastTalked);
        return SE_CopySpeakerName(gFacilityTrainers[trainerId].trainerName);
    }
    if (InTrainerHillChallenge())
    {
        GetTrainerHillTrainerName(sSeDefaultSpeakerName, LocalIdToHillTrainerId(gSpecialVar_LastTalked));
        if (sSeDefaultSpeakerName[0] != EOS)
            return sSeDefaultSpeakerName;
    }
    return NULL;
}

static const u8 *SE_GetTrainerSpeakerName(struct ObjectEvent *objectEvent)
{
    u16 trainerId = TRAINER_NONE;
    const u8 *script;

    if (CurrentBattlePyramidLocation() != PYRAMID_LOCATION_NONE
     || InTrainerHillChallenge())
        return SE_GetFacilityTrainerName();

    script = GetObjectEventScriptPointerByObjectEventId(objectEvent - gObjectEvents);
    trainerId = SE_ReadTrainerIdFromScript(script, objectEvent->trainerType != TRAINER_TYPE_NONE
                                               && objectEvent->trainerType != TRAINER_TYPE_OW_WILD_ENCOUNTER);

    if (trainerId == TRAINER_NONE
     && TRAINER_BATTLE_PARAM.objEventLocalIdA == objectEvent->localId
     && TRAINER_BATTLE_PARAM.opponentA != TRAINER_NONE
     && TRAINER_BATTLE_PARAM.opponentA < TRAINERS_COUNT)
        trainerId = TRAINER_BATTLE_PARAM.opponentA;
    else if (trainerId == TRAINER_NONE
          && TRAINER_BATTLE_PARAM.objEventLocalIdB == objectEvent->localId
          && TRAINER_BATTLE_PARAM.opponentB != TRAINER_NONE
          && TRAINER_BATTLE_PARAM.opponentB < TRAINERS_COUNT)
        trainerId = TRAINER_BATTLE_PARAM.opponentB;

    if (trainerId != TRAINER_NONE)
        return GetTrainerNameFromId(trainerId);
    return NULL;
}

void SE_TryAssignDefaultNpcSpeaker(const u8 *str)
{
    struct ObjectEvent *objectEvent;
    const u8 *speaker;

    if (gSpeakerName != NULL)
        return;
    if (gMsgIsSignPost)
        return;
    if (SE_IsSystemFieldMessage(str))
        return;

    objectEvent = SE_GetTalkedNpc();
    if (!SE_IsTalkingPerson(objectEvent))
        return;

    speaker = SE_GetTrainerSpeakerName(objectEvent);
    if (speaker == NULL)
        speaker = SE_GetPokemonSpeakerName(objectEvent->graphicsId);
    if (speaker == NULL)
        speaker = SE_GetNamedCharacterLabel(objectEvent->graphicsId);
    if (speaker == NULL)
        speaker = SE_GetRoleLabelFromGraphics(objectEvent->graphicsId);

    if (speaker != NULL)
        gSpeakerName = speaker;
}
