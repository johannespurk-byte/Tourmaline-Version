#include "global.h"
#include "bg.h"
#include "debug.h"
#include "decompress.h"
#include "dexnav.h"
#include "difficulty.h"
#include "event_data.h"
#include "event_object_lock.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "frontier_pass.h"
#include "gpu_regs.h"
#include "item_menu.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "money.h"
#include "new_game.h"
#include "option_menu.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokenav.h"
#include "region_map.h"
#include "rtc.h"
#include "save.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "start_menu.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "tourmaline_lang.h"
#include "tourmaline_quest_log.h"
#include "tourmaline_secret_codes.h"
#include "tourmaline_start_menu.h"
#include "trainer_card.h"
#include "wild_encounter.h"
#include "window.h"
#include "constants/difficulty.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Tourmaline: the full-screen start menu. It shows the party on the left, the menu on the
// right, the place and the time on top and money, badges and the difficulty mode below.
// It is its own screen (like the bag): the screens it opens come back to it through
// CB2_ReturnToFieldWithOpenMenu.

enum
{
    ITEM_POKEDEX,
    ITEM_DEXNAV,
    ITEM_POKEMON,
    ITEM_BAG,
    ITEM_POKENAV,
    ITEM_PLAYER,
    ITEM_SAVE,
    ITEM_OPTIONS,
    ITEM_CODES,
    ITEM_DEBUG,
    ITEM_QUESTS,
    ITEM_COUNT,
};

enum
{
    WIN_TOP,
    WIN_PARTY,
    WIN_INFO,
    WIN_MENU,
    WIN_MSG,
    WIN_COUNT,
};

enum
{
    STATE_FADE_IN,
    STATE_INPUT,
    STATE_SAVE_ASK,
    STATE_SAVE_DO,
    STATE_MSG_WAIT,
    STATE_FADE_OUT,
};

// colors of text.pal
#define C_CLEAR   0
#define C_WHITE   1
#define C_SHADOW  2
#define C_GRAY    3
#define C_PINK    4
#define C_PINK_LT 5
#define C_HP_HI   6
#define C_HP_MID  7
#define C_HP_LOW  8
#define C_BAR_BG  9
#define C_SELECT  10
#define C_GOLD    11
#define C_GREEN   14

#define ROW_HEIGHT (sMenu->count > 9 ? 13 : 14)
#define MENU_TOP   4

struct TourmalineStartMenu
{
    u8 state;
    u8 cursor;
    u8 count;
    u8 items[ITEM_COUNT];
    u8 iconSprites[PARTY_SIZE];
    u8 action;
    u8 lastMinute;
    u8 msgOpen;
};

static EWRAM_DATA struct TourmalineStartMenu *sMenu = NULL;
static EWRAM_DATA u8 sCursorPos = 0;
static EWRAM_DATA bool8 sReturnToMenu = FALSE;

static const u32 sBg_Gfx[] = INCGFX_U32("graphics/tourmaline_start_menu/bg.png", ".4bpp.smol");
static const u32 sBg_Tilemap[] = INCGFX_U32("graphics/tourmaline_start_menu/bg.bin", ".smolTM");
static const u16 sBg_Pal[] = INCBIN_U16("graphics/tourmaline_start_menu/bg.gbapal");
static const u16 sText_Pal[] = INCBIN_U16("graphics/tourmaline_start_menu/text.gbapal");
static const u8 sIcons_Gfx[] = INCGFX_U8("graphics/tourmaline_start_menu/icons.png", ".4bpp");

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0},
    {.bg = 1, .charBaseIndex = 2, .mapBaseIndex = 30, .screenSize = 0, .paletteMode = 0, .priority = 2, .baseTile = 0},
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_TOP]   = {.bg = 0, .tilemapLeft = 0,  .tilemapTop = 0,  .width = 30, .height = 2,  .paletteNum = 15, .baseBlock = 1},
    [WIN_PARTY] = {.bg = 0, .tilemapLeft = 0,  .tilemapTop = 2,  .width = 16, .height = 16, .paletteNum = 15, .baseBlock = 61},
    [WIN_INFO]  = {.bg = 0, .tilemapLeft = 0,  .tilemapTop = 18, .width = 16, .height = 2,  .paletteNum = 15, .baseBlock = 317},
    [WIN_MENU]  = {.bg = 0, .tilemapLeft = 16, .tilemapTop = 2,  .width = 14, .height = 18, .paletteNum = 15, .baseBlock = 349},
    [WIN_MSG]   = {.bg = 0, .tilemapLeft = 1,  .tilemapTop = 14, .width = 28, .height = 5,  .paletteNum = 15, .baseBlock = 601},
    DUMMY_WIN_TEMPLATE,
};

static const u8 sText_Pokedex[]    = _("POKéDEX");
static const u8 sText_DexNav[]     = _("DEXNAV");
static const u8 sText_Pokemon[]    = _("POKéMON");
static const u8 sText_Bag_EN[]     = _("BAG");
static const u8 sText_Bag_DE[]     = _("BEUTEL");
static const u8 sText_PokeNav[]    = _("POKéNAV");
static const u8 sText_Save_EN[]    = _("SAVE");
static const u8 sText_Save_DE[]    = _("SPEICHERN");
static const u8 sText_Options_EN[] = _("OPTIONS");
static const u8 sText_Options_DE[] = _("OPTIONEN");
static const u8 sText_Codes_EN[]   = _("SECRET CODES");
static const u8 sText_Codes_DE[]   = _("GEHEIMCODES");
static const u8 sText_Quests_EN[]  = _("QUESTS");
static const u8 sText_Quests_DE[]  = _("AUFGABEN");
static const u8 sText_Debug[]      = _("DEBUG");
static const u8 sText_Egg_EN[]     = _("EGG");
static const u8 sText_Egg_DE[]     = _("EI");
static const u8 sText_Lv[]         = _("Lv");
static const u8 sText_Badges_EN[]  = _("Badges");
static const u8 sText_Badges_DE[]  = _("Orden");
static const u8 sText_Normal[]     = _("NORMAL");
static const u8 sText_Hard[]       = _("HARD");
static const u8 sText_Extreme[]    = _("EXTREME");
static const u8 sText_SaveAsk_EN[] = _("Do you want to save the game?\nA: Yes    B: No");
static const u8 sText_SaveAsk_DE[] = _("Möchtest du das Spiel speichern?\nA: Ja    B: Nein");
static const u8 sText_Saving_EN[]  = _("Saving…\nDon't turn off the power.");
static const u8 sText_Saving_DE[]  = _("Speichere…\nBitte nicht ausschalten.");
static const u8 sText_Saved_EN[]   = _("{PLAYER} saved the game.");
static const u8 sText_Saved_DE[]   = _("{PLAYER} hat das Spiel gespeichert.");
static const u8 sText_SaveError_EN[] = _("Save error.\nPlease try again.");
static const u8 sText_SaveError_DE[] = _("Speicherfehler.\nBitte versuch es noch einmal.");

static const u8 sTextColors_Normal[] = {C_CLEAR, C_WHITE, C_SHADOW};
static const u8 sTextColors_Dim[]    = {C_CLEAR, C_GRAY, C_SHADOW};
static const u8 sTextColors_Gold[]   = {C_CLEAR, C_GOLD, C_SHADOW};
static const u8 sTextColors_Pink[]   = {C_CLEAR, C_PINK_LT, C_SHADOW};
static const u8 sTextColors_Green[]  = {C_CLEAR, C_GREEN, C_SHADOW};
static const u8 sTextColors_Msg[]    = {C_BAR_BG, C_WHITE, C_SHADOW};

static void CB2_TourmalineStartMenu(void);
static void CB2_SetUp(void);
static void CloseAndGo(u8 action);

// ---------------------------------------------------------------- which items there are

static const u8 *GetMenuItemName(u32 item)
{
    switch (item)
    {
    case ITEM_POKEDEX: return sText_Pokedex;
    case ITEM_DEXNAV:  return sText_DexNav;
    case ITEM_POKEMON: return sText_Pokemon;
    case ITEM_BAG:     return TM_TEXT(sText_Bag_EN, sText_Bag_DE);
    case ITEM_POKENAV: return sText_PokeNav;
    case ITEM_PLAYER:  return gSaveBlock2Ptr->playerName;
    case ITEM_SAVE:    return TM_TEXT(sText_Save_EN, sText_Save_DE);
    case ITEM_OPTIONS: return TM_TEXT(sText_Options_EN, sText_Options_DE);
    case ITEM_CODES:   return TM_TEXT(sText_Codes_EN, sText_Codes_DE);
    case ITEM_QUESTS:  return TM_TEXT(sText_Quests_EN, sText_Quests_DE);
    default:           return sText_Debug;
    }
}

static void BuildItems(void)
{
    u32 n = 0;

    if (FlagGet(FLAG_SYS_POKEDEX_GET))
        sMenu->items[n++] = ITEM_POKEDEX;
    if (DN_FLAG_DEXNAV_GET != 0 && FlagGet(DN_FLAG_DEXNAV_GET))
        sMenu->items[n++] = ITEM_DEXNAV;
    if (FlagGet(FLAG_SYS_POKEMON_GET))
        sMenu->items[n++] = ITEM_POKEMON;
    sMenu->items[n++] = ITEM_BAG;
    sMenu->items[n++] = ITEM_QUESTS;
    if (FlagGet(FLAG_SYS_POKENAV_GET))
        sMenu->items[n++] = ITEM_POKENAV;
    sMenu->items[n++] = ITEM_PLAYER;
    sMenu->items[n++] = ITEM_SAVE;
    sMenu->items[n++] = ITEM_OPTIONS;
    sMenu->items[n++] = ITEM_CODES;
    if (DEBUG_OVERWORLD_MENU == TRUE)
        sMenu->items[n++] = ITEM_DEBUG;
    sMenu->count = n;
    if (sCursorPos >= n)
        sCursorPos = 0;
    sMenu->cursor = sCursorPos;
}

// ---------------------------------------------------------------- drawing

static void DrawTop(void)
{
    u8 buf[32];
    u8 time[8];
    const u8 *mode;
    u32 x;

    FillWindowPixelBuffer(WIN_TOP, PIXEL_FILL(C_CLEAR));
    GetMapName(buf, gMapHeader.regionMapSectionId, 0);
    AddTextPrinterParameterized3(WIN_TOP, FONT_NORMAL, 6, 0, sTextColors_Normal, TEXT_SKIP_DRAW, buf);

    RtcCalcLocalTime();
    ConvertIntToDecimalStringN(time, gLocalTime.hours, STR_CONV_MODE_LEADING_ZEROS, 2);
    StringAppend(time, gText_Colon2);
    ConvertIntToDecimalStringN(buf, gLocalTime.minutes, STR_CONV_MODE_LEADING_ZEROS, 2);
    StringAppend(time, buf);
    x = 240 - 6 - GetStringWidth(FONT_NORMAL, time, 0);
    AddTextPrinterParameterized3(WIN_TOP, FONT_NORMAL, x, 0, sTextColors_Gold, TEXT_SKIP_DRAW, time);
    switch (GetCurrentDifficultyLevel())
    {
    case DIFFICULTY_HARD:    mode = sText_Hard;    break;
    case DIFFICULTY_EXTREME: mode = sText_Extreme; break;
    default:                 mode = sText_Normal;  break;
    }
    AddTextPrinterParameterized3(WIN_TOP, FONT_SMALL_NARROW, x - 8 - GetStringWidth(FONT_SMALL_NARROW, mode, 0), 3,
                                 GetCurrentDifficultyLevel() >= DIFFICULTY_HARD ? sTextColors_Pink : sTextColors_Green,
                                 TEXT_SKIP_DRAW, mode);
    sMenu->lastMinute = gLocalTime.minutes;
    CopyWindowToVram(WIN_TOP, COPYWIN_FULL);
}

static void DrawHpBar(u32 x, u32 y, u32 width, u32 hp, u32 maxHp)
{
    u32 fill, color;

    FillWindowPixelRect(WIN_PARTY, PIXEL_FILL(C_SHADOW), x - 1, y - 1, width + 2, 5);
    FillWindowPixelRect(WIN_PARTY, PIXEL_FILL(C_BAR_BG), x, y, width, 3);
    if (maxHp == 0 || hp == 0)
        return;
    fill = hp * width / maxHp;
    if (fill == 0)
        fill = 1;
    if (hp * 2 > maxHp)
        color = C_HP_HI;
    else if (hp * 5 > maxHp)
        color = C_HP_MID;
    else
        color = C_HP_LOW;
    FillWindowPixelRect(WIN_PARTY, PIXEL_FILL(color), x, y, fill, 3);
}

static void DrawParty(void)
{
    u32 i;
    u8 buf[POKEMON_NAME_BUFFER_SIZE + 4];

    FillWindowPixelBuffer(WIN_PARTY, PIXEL_FILL(C_CLEAR));
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        u32 y = 4 + i * 21;
        u32 hp, maxHp;
        bool32 fainted;

        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        if (GetMonData(mon, MON_DATA_IS_EGG))
        {
            AddTextPrinterParameterized3(WIN_PARTY, FONT_SMALL_NARROW, 38, y, sTextColors_Dim, TEXT_SKIP_DRAW,
                                         TM_TEXT(sText_Egg_EN, sText_Egg_DE));
            continue;
        }
        hp = GetMonData(mon, MON_DATA_HP);
        maxHp = GetMonData(mon, MON_DATA_MAX_HP);
        fainted = (hp == 0);
        GetMonData(mon, MON_DATA_NICKNAME, buf);
        StringGet_Nickname(buf);
        AddTextPrinterParameterized3(WIN_PARTY, FONT_SMALL_NARROW, 38, y,
                                     fainted ? sTextColors_Dim : sTextColors_Normal, TEXT_SKIP_DRAW, buf);
        StringCopy(buf, sText_Lv);
        ConvertIntToDecimalStringN(buf + StringLength(buf), GetMonData(mon, MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 3);
        AddTextPrinterParameterized3(WIN_PARTY, FONT_SMALL_NARROW, 118 - GetStringWidth(FONT_SMALL_NARROW, buf, 0), y,
                                     i % 2 == 0 ? sTextColors_Pink : sTextColors_Green, TEXT_SKIP_DRAW, buf);
        DrawHpBar(39, y + 12, 78, hp, maxHp);
    }
    CopyWindowToVram(WIN_PARTY, COPYWIN_FULL);
}

static void CreatePartyIcons(void)
{
    u32 i;

    LoadMonIconPalettes();
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        u32 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);

        sMenu->iconSprites[i] = MAX_SPRITES;
        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        sMenu->iconSprites[i] = CreateMonIcon(species, SpriteCB_MonIcon, 24, 19 + i * 21 + 8, 1,
                                              GetMonData(mon, MON_DATA_PERSONALITY));
        gSprites[sMenu->iconSprites[i]].oam.priority = 1;
        if (GetMonData(mon, MON_DATA_HP) == 0 && !GetMonData(mon, MON_DATA_IS_EGG))
            gSprites[sMenu->iconSprites[i]].callback = SpriteCallbackDummy; // a fainted Pokémon does not move
    }
}

static void DrawInfo(void)
{
    u8 buf[24];
    u32 badges = 0, i;

    FillWindowPixelBuffer(WIN_INFO, PIXEL_FILL(C_CLEAR));
    buf[0] = CHAR_CURRENCY;
    ConvertIntToDecimalStringN(buf + 1, GetMoney(&gSaveBlock1Ptr->money), STR_CONV_MODE_LEFT_ALIGN, 7);
    AddTextPrinterParameterized3(WIN_INFO, FONT_SMALL_NARROW, 8, 3, sTextColors_Gold, TEXT_SKIP_DRAW, buf);

    for (i = FLAG_BADGE01_GET; i < FLAG_BADGE01_GET + NUM_BADGES; i++)
    {
        if (FlagGet(i))
            badges++;
    }
    StringCopy(buf, TM_TEXT(sText_Badges_EN, sText_Badges_DE));
    StringAppend(buf, gText_Space);
    ConvertIntToDecimalStringN(buf + StringLength(buf), badges, STR_CONV_MODE_LEFT_ALIGN, 1);
    AddTextPrinterParameterized3(WIN_INFO, FONT_SMALL_NARROW, 120 - GetStringWidth(FONT_SMALL_NARROW, buf, 0), 3, sTextColors_Normal, TEXT_SKIP_DRAW, buf);

    CopyWindowToVram(WIN_INFO, COPYWIN_FULL);
}

static void DrawMenu(void)
{
    u32 i;

    FillWindowPixelBuffer(WIN_MENU, PIXEL_FILL(C_CLEAR));
    for (i = 0; i < sMenu->count; i++)
    {
        u32 y = MENU_TOP + 4 + i * ROW_HEIGHT;
        u32 item = sMenu->items[i];
        bool32 selected = (i == sMenu->cursor);

        if (selected)
        {
            FillWindowPixelRect(WIN_MENU, PIXEL_FILL(C_SELECT), 3, y - 1, 104, ROW_HEIGHT);
            FillWindowPixelRect(WIN_MENU, PIXEL_FILL(item == ITEM_CODES ? C_GOLD : C_PINK), 3, y - 1, 2, ROW_HEIGHT);
        }
        BlitBitmapToWindow(WIN_MENU, sIcons_Gfx + item * 16 * 16 / 2, 7, y - 2, 16, 16);
        AddTextPrinterParameterized3(WIN_MENU, FONT_NARROW, 26, y - 1,
                                     selected ? sTextColors_Normal : (item == ITEM_CODES ? sTextColors_Gold : sTextColors_Dim),
                                     TEXT_SKIP_DRAW, GetMenuItemName(item));
    }
    CopyWindowToVram(WIN_MENU, COPYWIN_FULL);
}

// ---------------------------------------------------------------- the message box

static void ShowMessage(const u8 *text, bool32 instant)
{
    if (!sMenu->msgOpen)
    {
        PutWindowTilemap(WIN_MSG);
        sMenu->msgOpen = TRUE;
    }
    FillWindowPixelBuffer(WIN_MSG, PIXEL_FILL(C_BAR_BG));
    FillWindowPixelRect(WIN_MSG, PIXEL_FILL(C_PINK), 0, 0, 224, 1);
    FillWindowPixelRect(WIN_MSG, PIXEL_FILL(C_GREEN), 0, 39, 224, 1);
    StringExpandPlaceholders(gStringVar4, text);
    AddTextPrinterParameterized4(WIN_MSG, FONT_NORMAL, 6, 4, 0, 2, sTextColors_Msg,
                                 instant ? TEXT_SKIP_DRAW : GetPlayerTextSpeedDelay(), gStringVar4);
    CopyWindowToVram(WIN_MSG, COPYWIN_FULL);
    ScheduleBgCopyTilemapToVram(0);
}

static void HideMessage(void)
{
    if (!sMenu->msgOpen)
        return;
    ClearWindowTilemap(WIN_MSG);
    PutWindowTilemap(WIN_PARTY);
    PutWindowTilemap(WIN_MENU);
    PutWindowTilemap(WIN_INFO);
    ScheduleBgCopyTilemapToVram(0);
    sMenu->msgOpen = FALSE;
}

// ---------------------------------------------------------------- set up and tear down

static void VBlankCB_TourmalineStartMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void FreeMenu(void)
{
    u32 i;

    if (sMenu == NULL)
        return;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (sMenu->iconSprites[i] != MAX_SPRITES)
            FreeAndDestroyMonIconSprite(&gSprites[sMenu->iconSprites[i]]);
    }
    FreeMonIconPalettes();
    FreeAllWindowBuffers();
    TRY_FREE_AND_SET_NULL(sMenu);
}

static void CB2_SetUp(void)
{
    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
    CpuFill16(0, gPlttBufferUnfaded, PLTT_SIZE);
    CpuFill16(0, gPlttBufferFaded, PLTT_SIZE);
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetPaletteFade();
    gReservedSpritePaletteCount = 0;

    sReturnToMenu = FALSE;
    sMenu = AllocZeroed(sizeof(*sMenu));
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();

    DecompressDataWithHeaderVram(sBg_Gfx, (void *)BG_CHAR_ADDR(2));
    DecompressDataWithHeaderVram(sBg_Tilemap, (void *)BG_SCREEN_ADDR(30));
    LoadPalette(sBg_Pal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    LoadPalette(sText_Pal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);

    BuildItems();
    PutWindowTilemap(WIN_TOP);
    PutWindowTilemap(WIN_PARTY);
    PutWindowTilemap(WIN_INFO);
    PutWindowTilemap(WIN_MENU);
    DrawTop();
    DrawParty();
    DrawInfo();
    DrawMenu();
    CopyBgTilemapBufferToVram(0);
    CreatePartyIcons();

    ShowBg(0);
    ShowBg(1);
    SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    SetGpuReg(REG_OFFSET_BG1HOFS, 0);
    SetGpuReg(REG_OFFSET_BG1VOFS, 0);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_ON);

    // a code typed in on the naming screen: show what came of it
    if (Tourmaline_GetSecretCodeMessage() != NULL)
    {
        ShowMessage(Tourmaline_GetSecretCodeMessage(), FALSE);
        Tourmaline_ClearSecretCodeMessage();
        sMenu->state = STATE_MSG_WAIT;
    }
    else
    {
        sMenu->state = STATE_INPUT;
    }

    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_TourmalineStartMenu);
    SetMainCallback2(CB2_TourmalineStartMenu);
}

// ---------------------------------------------------------------- input

static void MoveCursor(s32 delta)
{
    s32 pos = sMenu->cursor + delta;

    if (pos < 0)
        pos = sMenu->count - 1;
    else if (pos >= sMenu->count)
        pos = 0;
    sMenu->cursor = pos;
    sCursorPos = pos;
    PlaySE(SE_TM_CURSOR);
    DrawMenu();
}

static void SelectItem(void)
{
    u32 item = sMenu->items[sMenu->cursor];

    switch (item)
    {
    case ITEM_POKEDEX:
        if (GetNationalPokedexCount(FLAG_GET_SEEN) == 0)
            return;
        break;
    case ITEM_DEXNAV:
        if (MapHasNoEncounterData())
        {
            PlaySE(SE_FAILURE);
            return;
        }
        break;
    case ITEM_SAVE:
        PlaySE(SE_SELECT);
        ShowMessage(TM_TEXT(sText_SaveAsk_EN, sText_SaveAsk_DE), FALSE);
        sMenu->state = STATE_SAVE_ASK;
        return;
    }
    PlaySE(SE_SELECT);
    CloseAndGo(item);
}

static void CloseAndGo(u8 action)
{
    sMenu->action = action;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    sMenu->state = STATE_FADE_OUT;
}

static void Task_OpenDebugMenu(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    FreezeObjectEvents();
    LockPlayerFieldControls();
    Debug_ShowMainMenu();
    DestroyTask(taskId);
}

static void FieldCB_OpenDebugMenu(void)
{
    LockPlayerFieldControls();
    FadeInFromBlack();
    CreateTask(Task_OpenDebugMenu, 10);
}

static void GoToAction(u8 action)
{
    FreeMenu();
    SetVBlankCallback(NULL);
    sReturnToMenu = TRUE;
    switch (action)
    {
    case ITEM_POKEDEX:
        IncrementGameStat(GAME_STAT_CHECKED_POKEDEX);
        SetMainCallback2(CB2_OpenPokedex);
        break;
    case ITEM_DEXNAV:
        CreateTask(Task_OpenDexNavFromStartMenu, 0);
        break;
    case ITEM_POKEMON:
        SetMainCallback2(CB2_PartyMenuFromStartMenu);
        break;
    case ITEM_BAG:
        SetMainCallback2(CB2_BagMenuFromStartMenu);
        break;
    case ITEM_POKENAV:
        SetMainCallback2(CB2_InitPokeNav);
        break;
    case ITEM_PLAYER:
        if (FlagGet(FLAG_SYS_FRONTIER_PASS))
            ShowFrontierPass(CB2_ReturnToFieldWithOpenMenu);
        else
            ShowPlayerTrainerCard(CB2_ReturnToFieldWithOpenMenu);
        break;
    case ITEM_OPTIONS:
        SetMainCallback2(CB2_InitOptionMenu);
        gMain.savedCallback = CB2_ReturnToFieldWithOpenMenu;
        break;
    case ITEM_CODES:
        SetMainCallback2(CB2_Tourmaline_StartSecretCodeEntryFromField);
        break;
    case ITEM_QUESTS:
        Tourmaline_ShowQuestLog(CB2_ReturnToFieldWithOpenMenu);
        break;
    case ITEM_DEBUG:
        sReturnToMenu = FALSE;
        gFieldCallback = FieldCB_OpenDebugMenu;
        SetMainCallback2(CB2_ReturnToField);
        break;
    default: // close the menu
        sReturnToMenu = FALSE;
        gFieldCallback = FieldCB_ReturnToFieldNoScript;
        SetMainCallback2(CB2_ReturnToField);
        break;
    }
}

static void HandleInput(void)
{
    switch (sMenu->state)
    {
    case STATE_FADE_IN:
    case STATE_INPUT:
        if (gPaletteFade.active)
            return;
        if (JOY_REPEAT(DPAD_UP))
            MoveCursor(-1);
        else if (JOY_REPEAT(DPAD_DOWN))
            MoveCursor(1);
        else if (JOY_NEW(A_BUTTON))
            SelectItem();
        else if (JOY_NEW(B_BUTTON | START_BUTTON))
        {
            PlaySE(SE_WIN_OPEN);
            CloseAndGo(ITEM_COUNT);
        }
        else if (sMenu->lastMinute != gLocalTime.minutes)
            DrawTop();
        break;
    case STATE_SAVE_ASK:
        if (IsTextPrinterActiveOnWindow(WIN_MSG))
            return;
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            ShowMessage(TM_TEXT(sText_Saving_EN, sText_Saving_DE), TRUE);
            sMenu->state = STATE_SAVE_DO;
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            HideMessage();
            sMenu->state = STATE_INPUT;
        }
        break;
    case STATE_SAVE_DO:
    {
        u8 status;

        IncrementGameStat(GAME_STAT_SAVED_GAME);
        if (gDifferentSaveFile == TRUE)
        {
            status = TrySavingData(SAVE_OVERWRITE_DIFFERENT_FILE);
            gDifferentSaveFile = FALSE;
        }
        else
        {
            status = TrySavingData(SAVE_NORMAL);
        }
        if (status == SAVE_STATUS_OK)
        {
            PlaySE(SE_SAVE);
            ShowMessage(TM_TEXT(sText_Saved_EN, sText_Saved_DE), FALSE);
        }
        else
        {
            PlaySE(SE_BOO);
            ShowMessage(TM_TEXT(sText_SaveError_EN, sText_SaveError_DE), FALSE);
        }
        sMenu->state = STATE_MSG_WAIT;
        break;
    }
    case STATE_MSG_WAIT:
        if (IsTextPrinterActiveOnWindow(WIN_MSG) || gPaletteFade.active)
            return;
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PlaySE(SE_SELECT);
            HideMessage();
            DrawParty();
            DrawInfo();
            sMenu->state = STATE_INPUT;
        }
        break;
    case STATE_FADE_OUT:
        if (!gPaletteFade.active)
            GoToAction(sMenu->action);
        break;
    }
}

static void CB2_TourmalineStartMenu(void)
{
    RunTasks();
    if (sMenu != NULL)
        HandleInput();
    RunTextPrinters();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

// ---------------------------------------------------------------- the way in

void CB2_Tourmaline_OpenStartMenu(void)
{
    CB2_SetUp();
}

static void Task_OpenFromField(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    PlayRainStoppingSoundEffect();
    CleanupOverworldWindowsAndTilemaps();
    SetMainCallback2(CB2_Tourmaline_OpenStartMenu);
    DestroyTask(taskId);
}

void Tourmaline_OpenStartMenu(void)
{
    FreezeObjectEvents();
    PlayerFreeze();
    StopPlayerAvatar();
    LockPlayerFieldControls();
    PlaySE(SE_WIN_OPEN);
    FadeScreen(FADE_TO_BLACK, 0);
    CreateTask(Task_OpenFromField, 0x50);
}

// CB2_ReturnToFieldWithOpenMenu: back to this menu instead of the field?
bool32 Tourmaline_ReturnToStartMenu(void)
{
    if (!sReturnToMenu)
        return FALSE;
    sReturnToMenu = FALSE;
    SetMainCallback2(CB2_Tourmaline_OpenStartMenu);
    return TRUE;
}

void Tourmaline_ForgetStartMenu(void)
{
    sReturnToMenu = FALSE;
}
