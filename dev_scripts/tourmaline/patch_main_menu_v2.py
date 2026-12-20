#!/usr/bin/env python3
"""Tourmaline: a new main menu.

The menu is a dark list on the right over the night scene of the professor's terrace (the
crystal breathes, the stars twinkle), with a card of the save at the bottom. A new entry,
SECRET CODES (GEHEIMCODES), opens the code keyboard; the codes and their rewards are listed
in src/data/tourmaline_secret_codes.h.

Run from the repository root. Rewrites src/main_menu.c in place; fails without writing
anything if a piece of the file is not found.
"""
import re
import sys

PATH = 'src/main_menu.c'
src = open(PATH, encoding='utf-8').read()


def sub_once(pattern, repl, text, flags=0):
    found = re.findall(pattern, text, flags)
    if len(found) != 1:
        sys.exit(f'expected 1 match, found {len(found)}: {pattern[:70]}')
    return re.sub(pattern, lambda m: repl, text, count=1, flags=flags)


def replace_once(old, new, text):
    n = text.count(old)
    if n != 1:
        sys.exit(f'expected 1 match, found {n}: {old[:70]}')
    return text.replace(old, new)


if 'Tourmaline: main menu' in src:
    sys.exit('already patched')

# ------------------------------------------------------------------ includes and prototypes
src = replace_once('#include "mystery_gift_menu.h"',
                   '#include "mystery_gift_menu.h"\n#include "region_map.h"\n#include "tourmaline_secret_codes.h"', src)

for proto in ['static void MainMenu_FormatSavegameText(void);\n',
              'static void HighlightSelectedMainMenuItem(enum PartyMenuType, u8, s16);\n',
              'static void Task_HighlightSelectedMainMenuItem(u8);\n',
              'static void MainMenu_FormatSavegamePlayer(void);\n',
              'static void MainMenu_FormatSavegamePokedex(void);\n',
              'static void MainMenu_FormatSavegameTime(void);\n',
              'static void MainMenu_FormatSavegameBadges(void);\n',
              'static void ClearMainMenuWindowTilemap(const struct WindowTemplate *);\n']:
    src = replace_once(proto, '', src)

src = replace_once('static void Task_HandleMainMenuBPressed(u8);\n',
                   'static void Task_HandleMainMenuBPressed(u8);\n'
                   'static void Task_MainMenuPulse(u8);\n'
                   'static void Task_MainMenuShowCodeMessage(u8);\n'
                   'static void Tourmaline_StartMainMenuScene(void);\n', src)

# texts that the new menu no longer uses
for line in ['static const u8 gText_MainMenuMysteryGift2[] = _("MYSTERY GIFT");\n',
             'static const u8 gText_MainMenuMysteryEvents[] = _("MYSTERY EVENTS");\n',
             'static const u8 gText_MysteryGiftCantUse[] = _("MYSTERY GIFT can\'t be used while\\nthe Wireless Adapter is attached.");\n',
             'static const u8 gText_MysteryEventsCantUse[] = _("MYSTERY EVENTS can\'t be used while\\nthe Wireless Adapter is attached.");\n',
             'static const u8 gText_ContinueMenuPlayer[] = _("PLAYER");\n',
             'static const u8 gText_ContinueMenuTime[] = _("TIME");\n',
             'static const u8 gText_ContinueMenuPokedex[] = _("POKéDEX");\n',
             'static const u8 gText_ContinueMenuBadges[] = _("BADGES");\n',
             'static const u8 sTextColor_Headers[] = {TEXT_DYNAMIC_COLOR_1, TEXT_DYNAMIC_COLOR_2, TEXT_DYNAMIC_COLOR_3};\n',
             'static const u8 sTextColor_MenuInfo[] = {TEXT_DYNAMIC_COLOR_1, TEXT_COLOR_WHITE, TEXT_DYNAMIC_COLOR_3};\n',
             'static const struct ScrollArrowsTemplate sScrollArrowsTemplate_MainMenu = {2, 0x78, 8, 3, 0x78, 0x98, 3, 4, 1, 1, 0};\n',
             'static const u16 sMainMenuTextPal[] = INCGFX_U16("graphics/interface/main_menu_text.pal", ".gbapal");\n']:
    src = replace_once(line, '', src)

# ------------------------------------------------------------------ windows
WINDOWS = r'''// Tourmaline: the list on the right, the save card at the bottom, and a message box in the
// place of the card (errors, the result of a secret code).
#define MM_WIN_LIST    0
#define MM_WIN_CARD    1
#define MM_WIN_MESSAGE 2
#define MM_LIST_WIDTH  12

static const struct WindowTemplate sWindowTemplates_MainMenu[] =
{
    [MM_WIN_LIST] = {
        .bg = 0,
        .tilemapLeft = 17,
        .tilemapTop = 2,
        .width = MM_LIST_WIDTH,
        .height = 10,
        .paletteNum = 15,
        .baseBlock = 1
    },
    [MM_WIN_CARD] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 15,
        .width = 26,
        .height = 4,
        .paletteNum = 15,
        .baseBlock = 0x79
    },
    [MM_WIN_MESSAGE] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 15,
        .width = 26,
        .height = 4,
        .paletteNum = 15,
        .baseBlock = 0xE1
    },
    DUMMY_WIN_TEMPLATE
};
'''
src = sub_once(r'static const struct WindowTemplate sWindowTemplates_MainMenu\[\] =\n\{.*?\n\};\n', WINDOWS, src, re.S)

# ------------------------------------------------------------------ init: palette and scene
src = replace_once('    LoadPalette(sMainMenuTextPal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);\n',
                   '    LoadPalette(sMainMenuDarkPal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);\n', src)
src = replace_once('    CreateTask(Task_MainMenuCheckSaveFile, 0);\n\n    return 0;\n',
                   '    CreateTask(Task_MainMenuCheckSaveFile, 0);\n    Tourmaline_StartMainMenuScene();\n\n    return 0;\n', src)
src = replace_once('static const u16 sMainMenuBgPal[] = INCGFX_U16("graphics/interface/main_menu_bg.pal", ".gbapal");\n',
                   'static const u16 sMainMenuBgPal[] = INCGFX_U16("graphics/interface/main_menu_bg.pal", ".gbapal");\n'
                   '''
// Tourmaline: the colours of the menu (palette 15). 1 is set to the colour of the player's gender,
// 13 (the bar of the chosen entry) pulses.
static const u16 sMainMenuDarkPal[16] =
{
    [1]  = RGB(10, 20, 31),
    [2]  = RGB(30, 30, 31),
    [3]  = RGB(3, 2, 7),
    [4]  = RGB(18, 16, 24),
    [5]  = RGB(5, 4, 10),
    [6]  = RGB(10, 27, 24),
    [7]  = RGB(2, 8, 9),
    [10] = RGB(4, 3, 9),
    [13] = RGB(20, 7, 19),
};
''', src)

# ------------------------------------------------------------------ old helpers that are gone
src = sub_once(r'static void CreateMainMenuErrorWindow\(const u8 \*str\)\n\{.*?\n\}\n\n'
               r'static void MainMenu_FormatSavegameText\(void\)\n\{.*?\n\}\n\n'
               r'static void MainMenu_FormatSavegamePlayer\(void\)\n\{.*?\n\}\n\n'
               r'static void MainMenu_FormatSavegameTime\(void\)\n\{.*?\n\}\n\n'
               r'static void MainMenu_FormatSavegamePokedex\(void\)\n\{.*?\n\}\n\n'
               r'static void MainMenu_FormatSavegameBadges\(void\)\n\{.*?\n\}\n\n', '', src, re.S)

src = sub_once(r'static void ClearMainMenuWindowTilemap\(const struct WindowTemplate \*template\)\n\{.*?\n\}\n\n?', '', src, re.S)

# ------------------------------------------------------------------ the menu itself
MENU = r'''// ---------------------------------------------------------------- Tourmaline: main menu
// The entries are built from what the save allows. sCurrItemAndOptionMenuCheck keeps the last
// chosen entry (an MM_* value), so the cursor is still there after the options or a code.

enum
{
    MM_CONTINUE,
    MM_NEW_GAME,
    MM_SECRET_CODES,
    MM_MYSTERY_GIFT,
    MM_OPTION,
};

#define tItems(i) data[2 + (i)]
#define tMsgState data[7]

static const u8 sText_MM_Continue_DE[]    = _("FORTSETZEN");
static const u8 sText_MM_NewGame_DE[]     = _("NEUES SPIEL");
static const u8 sText_MM_Codes_EN[]       = _("SECRET CODES");
static const u8 sText_MM_Codes_DE[]       = _("GEHEIMCODES");
static const u8 sText_MM_MysteryGift_DE[] = _("GEHEIMGESCHENK");
static const u8 sText_MM_Option_DE[]      = _("OPTIONEN");
static const u8 sText_MM_Pokedex[]        = _("POKéDEX");
static const u8 sText_MM_Badges_EN[]      = _("BADGES");
static const u8 sText_MM_Badges_DE[]      = _("ORDEN");
static const u8 sText_MM_Time_EN[]        = _("TIME");
static const u8 sText_MM_Time_DE[]        = _("ZEIT");
static const u8 sText_MM_Arrow[]          = _("▶");

static const u8 sMMColor_Item[]    = {10, 4, 5};
static const u8 sMMColor_ItemSel[] = {13, 2, 3};
static const u8 sMMColor_Label[]   = {10, 6, 7};
static const u8 sMMColor_Value[]   = {10, 2, 3};
static const u8 sMMColor_Name[]    = {10, 1, 3};

static const u8 *MainMenu_ItemName(u32 item)
{
    switch (item)
    {
    case MM_CONTINUE:
        return TM_TEXT(gText_MainMenuContinue, sText_MM_Continue_DE);
    case MM_NEW_GAME:
        return TM_TEXT(gText_MainMenuNewGame, sText_MM_NewGame_DE);
    case MM_SECRET_CODES:
        return TM_TEXT(sText_MM_Codes_EN, sText_MM_Codes_DE);
    case MM_MYSTERY_GIFT:
        return TM_TEXT(gText_MainMenuMysteryGift, sText_MM_MysteryGift_DE);
    default:
        return TM_TEXT(gText_MainMenuOption, sText_MM_Option_DE);
    }
}

static void MainMenu_SetupGpu(void)
{
    ClearGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON);
    SetGpuReg(REG_OFFSET_WIN0H, 0);
    SetGpuReg(REG_OFFSET_WIN0V, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    // the scene is dimmed a little, so the menu stands out
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_DARKEN);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 4);
}

static void MainMenu_ClearFramedWindow(u32 windowId)
{
    const struct WindowTemplate *template = &sWindowTemplates_MainMenu[windowId];

    FillBgTilemapBufferRect(0, 0, template->tilemapLeft - 1, template->tilemapTop - 1, template->width + 2, template->height + 2, 15);
    CopyBgTilemapBufferToVram(0);
}

static void CreateMainMenuErrorWindow(const u8 *str)
{
    FillWindowPixelBuffer(MM_WIN_MESSAGE, PIXEL_FILL(10));
    PutWindowTilemap(MM_WIN_MESSAGE);
    DrawMainMenuWindowBorder(&sWindowTemplates_MainMenu[MM_WIN_MESSAGE], MAIN_MENU_BORDER_TILE);
    AddTextPrinterParameterized2(MM_WIN_MESSAGE, FONT_NORMAL, str, GetPlayerTextSpeedDelay(), NULL, 2, 10, 3);
    CopyWindowToVram(MM_WIN_MESSAGE, COPYWIN_FULL);
}

static void MainMenu_BuildItems(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 i, n = 0;

    if (tMenuType)
        tItems(n++) = MM_CONTINUE;
    tItems(n++) = MM_NEW_GAME;
    if (tMenuType)
        tItems(n++) = MM_SECRET_CODES;
    if (tMenuType && IsMysteryGiftEnabled())
        tItems(n++) = MM_MYSTERY_GIFT;
    tItems(n++) = MM_OPTION;
    tItemCount = n;

    tCurrItem = 0;
    for (i = 0; i < n; i++)
    {
        if (tItems(i) == sCurrItemAndOptionMenuCheck)
            tCurrItem = i;
    }
}

static void MainMenu_DrawList(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 i;

    FillWindowPixelBuffer(MM_WIN_LIST, PIXEL_FILL(10));
    for (i = 0; i < tItemCount; i++)
    {
        if (i == tCurrItem)
        {
            FillWindowPixelRect(MM_WIN_LIST, PIXEL_FILL(13), 0, i * 16, MM_LIST_WIDTH * 8, 16);
            AddTextPrinterParameterized3(MM_WIN_LIST, FONT_NORMAL, 2, i * 16 + 1, sMMColor_ItemSel, TEXT_SKIP_DRAW, sText_MM_Arrow);
            AddTextPrinterParameterized3(MM_WIN_LIST, FONT_NORMAL, 11, i * 16 + 1, sMMColor_ItemSel, TEXT_SKIP_DRAW, MainMenu_ItemName(tItems(i)));
        }
        else
        {
            AddTextPrinterParameterized3(MM_WIN_LIST, FONT_NORMAL, 11, i * 16 + 1, sMMColor_Item, TEXT_SKIP_DRAW, MainMenu_ItemName(tItems(i)));
        }
    }
    CopyWindowToVram(MM_WIN_LIST, COPYWIN_GFX);
}

static void MainMenu_DrawSaveCard(void)
{
    u8 str[32];
    u8 *ptr;
    u32 i, badges = 0, x;
    const struct MapHeader *map = Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);

    FillWindowPixelBuffer(MM_WIN_CARD, PIXEL_FILL(10));

    // name and the place of the save
    AddTextPrinterParameterized3(MM_WIN_CARD, FONT_NORMAL, 2, 1, sMMColor_Name, TEXT_SKIP_DRAW, gSaveBlock2Ptr->playerName);
    GetMapNameGeneric(str, map->regionMapSectionId);
    AddTextPrinterParameterized3(MM_WIN_CARD, FONT_NORMAL, GetStringRightAlignXOffset(FONT_NORMAL, str, 206), 1, sMMColor_Value, TEXT_SKIP_DRAW, str);

    // Pokédex, badges, play time
    if (FlagGet(FLAG_SYS_POKEDEX_GET) == TRUE)
    {
        AddTextPrinterParameterized3(MM_WIN_CARD, FONT_NORMAL, 2, 17, sMMColor_Label, TEXT_SKIP_DRAW, sText_MM_Pokedex);
        ConvertIntToDecimalStringN(str, IsNationalPokedexEnabled() ? GetNationalPokedexCount(FLAG_GET_CAUGHT) : GetRegionalPokedexCount(FLAG_GET_CAUGHT), STR_CONV_MODE_LEFT_ALIGN, 4);
        AddTextPrinterParameterized3(MM_WIN_CARD, FONT_NORMAL, 2 + GetStringWidth(FONT_NORMAL, sText_MM_Pokedex, 0) + 5, 17, sMMColor_Value, TEXT_SKIP_DRAW, str);
    }

    for (i = FLAG_BADGE01_GET; i < FLAG_BADGE01_GET + NUM_BADGES; i++)
    {
        if (FlagGet(i))
            badges++;
    }
    x = 88;
    AddTextPrinterParameterized3(MM_WIN_CARD, FONT_NORMAL, x, 17, sMMColor_Label, TEXT_SKIP_DRAW, TM_TEXT(sText_MM_Badges_EN, sText_MM_Badges_DE));
    ConvertIntToDecimalStringN(str, badges, STR_CONV_MODE_LEFT_ALIGN, 2);
    AddTextPrinterParameterized3(MM_WIN_CARD, FONT_NORMAL, x + GetStringWidth(FONT_NORMAL, TM_TEXT(sText_MM_Badges_EN, sText_MM_Badges_DE), 0) + 5, 17, sMMColor_Value, TEXT_SKIP_DRAW, str);

    ptr = ConvertIntToDecimalStringN(str, gSaveBlock2Ptr->playTimeHours, STR_CONV_MODE_LEFT_ALIGN, 3);
    *ptr = CHAR_COLON;
    ConvertIntToDecimalStringN(ptr + 1, gSaveBlock2Ptr->playTimeMinutes, STR_CONV_MODE_LEADING_ZEROS, 2);
    x = GetStringRightAlignXOffset(FONT_NORMAL, str, 206);
    AddTextPrinterParameterized3(MM_WIN_CARD, FONT_NORMAL, x, 17, sMMColor_Value, TEXT_SKIP_DRAW, str);
    x -= GetStringWidth(FONT_NORMAL, TM_TEXT(sText_MM_Time_EN, sText_MM_Time_DE), 0) + 5;
    AddTextPrinterParameterized3(MM_WIN_CARD, FONT_NORMAL, x, 17, sMMColor_Label, TEXT_SKIP_DRAW, TM_TEXT(sText_MM_Time_EN, sText_MM_Time_DE));

    PutWindowTilemap(MM_WIN_CARD);
    CopyWindowToVram(MM_WIN_CARD, COPYWIN_GFX);
    DrawMainMenuWindowBorder(&sWindowTemplates_MainMenu[MM_WIN_CARD], MAIN_MENU_BORDER_TILE);
}

// the bar of the chosen entry glows softly
static void Task_MainMenuPulse(u8 taskId)
{
    u16 color;

    if (gMain.callback2 != CB2_MainMenu)
    {
        DestroyTask(taskId);
        return;
    }
    gTasks[taskId].data[0]++;
    color = LerpColor16(RGB(16, 5, 17), RGB(26, 9, 23), 8 + Sin((gTasks[taskId].data[0] * 3) & 0xFF, 8), 16);
    gPlttBufferUnfaded[BG_PLTT_ID(15) + 13] = color;
    if (!gPaletteFade.active)
        gPlttBufferFaded[BG_PLTT_ID(15) + 13] = color;
}

static void MainMenu_StopPulse(void)
{
    u8 taskId = FindTaskIdByFunc(Task_MainMenuPulse);

    if (taskId != TASK_NONE)
        DestroyTask(taskId);
}

static void Task_MainMenuCheckSaveFile(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (gPaletteFade.active)
        return;

    MainMenu_SetupGpu();
    switch (gSaveFileStatus)
    {
    case SAVE_STATUS_OK:
        tMenuType = TRUE;
        gTasks[taskId].func = Task_MainMenuCheckBattery;
        break;
    case SAVE_STATUS_CORRUPT:
        CreateMainMenuErrorWindow(gText_SaveFileErased);
        tMenuType = FALSE;
        gTasks[taskId].func = Task_WaitForSaveFileErrorWindow;
        break;
    case SAVE_STATUS_ERROR:
        CreateMainMenuErrorWindow(gText_SaveFileCorrupted);
        tMenuType = TRUE;
        gTasks[taskId].func = Task_WaitForSaveFileErrorWindow;
        break;
    case SAVE_STATUS_EMPTY:
    default:
        tMenuType = FALSE;
        gTasks[taskId].func = Task_MainMenuCheckBattery;
        break;
    case SAVE_STATUS_NO_FLASH:
        CreateMainMenuErrorWindow(gJPText_No1MSubCircuit);
        tMenuType = FALSE;
        gTasks[taskId].func = Task_WaitForSaveFileErrorWindow;
        break;
    }
    MainMenu_BuildItems(taskId);
}

static void Task_WaitForSaveFileErrorWindow(u8 taskId)
{
    RunTextPrinters();
    if (!IsTextPrinterActiveOnWindow(MM_WIN_MESSAGE) && (JOY_NEW(A_BUTTON)))
    {
        MainMenu_ClearFramedWindow(MM_WIN_MESSAGE);
        gTasks[taskId].func = Task_MainMenuCheckBattery;
    }
}

static void Task_MainMenuCheckBattery(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    MainMenu_SetupGpu();
    if (!(RtcGetErrorStatus() & RTC_ERR_FLAG_MASK))
    {
        gTasks[taskId].func = Task_DisplayMainMenu;
    }
    else
    {
        CreateMainMenuErrorWindow(gText_BatteryRunDry);
        gTasks[taskId].func = Task_WaitForBatteryDryErrorWindow;
    }
}

static void Task_WaitForBatteryDryErrorWindow(u8 taskId)
{
    RunTextPrinters();
    if (!IsTextPrinterActiveOnWindow(MM_WIN_MESSAGE) && (JOY_NEW(A_BUTTON)))
    {
        MainMenu_ClearFramedWindow(MM_WIN_MESSAGE);
        gTasks[taskId].func = Task_DisplayMainMenu;
    }
}

static void Task_DisplayMainMenu(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct WindowTemplate listFrame = sWindowTemplates_MainMenu[MM_WIN_LIST];
    u16 palette;

    if (gPaletteFade.active)
        return;

    MainMenu_SetupGpu();

    // Note: If there is no save file, the save block is zeroed out,
    // so the default gender is MALE.
    palette = (gSaveBlock2Ptr->playerGender == MALE) ? RGB(10, 20, 31) : RGB(31, 12, 24);
    LoadPalette(&palette, BG_PLTT_ID(15) + 1, PLTT_SIZEOF(1));

    MainMenu_DrawList(taskId);
    PutWindowRectTilemap(MM_WIN_LIST, 0, 0, MM_LIST_WIDTH, tItemCount * 2);
    listFrame.height = tItemCount * 2;
    DrawMainMenuWindowBorder(&listFrame, MAIN_MENU_BORDER_TILE);

    if (FindTaskIdByFunc(Task_MainMenuPulse) == TASK_NONE)
        CreateTask(Task_MainMenuPulse, 2);

    if (Tourmaline_GetSecretCodeMessage() != NULL)
    {
        tMsgState = 0;
        gTasks[taskId].func = Task_MainMenuShowCodeMessage;
    }
    else
    {
        if (tMenuType)
            MainMenu_DrawSaveCard();
        gTasks[taskId].func = Task_HandleMainMenuInput;
    }
}

// what came of the code just entered, in the place of the save card
static void Task_MainMenuShowCodeMessage(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (tMsgState)
    {
    case 0:
        gTextFlags.canABSpeedUpPrint = TRUE;
        CreateMainMenuErrorWindow(Tourmaline_GetSecretCodeMessage());
        tMsgState++;
        break;
    case 1:
        RunTextPrinters();
        if (!IsTextPrinterActiveOnWindow(MM_WIN_MESSAGE))
            tMsgState++;
        break;
    case 2:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PlaySE(SE_SELECT);
            Tourmaline_ClearSecretCodeMessage();
            MainMenu_ClearFramedWindow(MM_WIN_MESSAGE);
            if (tMenuType)
                MainMenu_DrawSaveCard();
            gTasks[taskId].func = Task_HandleMainMenuInput;
        }
        break;
    }
}

static void Task_HandleMainMenuInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        sCurrItemAndOptionMenuCheck = tItems(tCurrItem);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_HandleMainMenuAPressed;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_WHITEALPHA);
        gTasks[taskId].func = Task_HandleMainMenuBPressed;
    }
    else if (JOY_REPEAT(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        tCurrItem = (tCurrItem == 0) ? tItemCount - 1 : tCurrItem - 1;
        MainMenu_DrawList(taskId);
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        tCurrItem = (tCurrItem == tItemCount - 1) ? 0 : tCurrItem + 1;
        MainMenu_DrawList(taskId);
    }
}

static void Task_HandleMainMenuAPressed(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 action;

    if (gPaletteFade.active)
        return;

    action = tItems(tCurrItem);
    MainMenu_StopPulse();
    ChangeBgY(0, 0, BG_COORD_SET);
    ChangeBgY(1, 0, BG_COORD_SET);

    if (action == MM_MYSTERY_GIFT && !IsWirelessAdapterConnected())
    {
        FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, DISPLAY_TILE_WIDTH, DISPLAY_TILE_HEIGHT);
        CopyBgTilemapBufferToVram(0);
        tMsgState = 0;
        gTasks[taskId].func = Task_DisplayMainMenuInvalidActionError;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        return;
    }

    switch (action)
    {
    case MM_NEW_GAME:
    default:
        sCurrItemAndOptionMenuCheck = MM_CONTINUE;
        if (IS_FRLG)
        {
            DestroyTask(taskId);
            FreeAllWindowBuffers();
            StartNewGameSceneFrlg();
            return;
        }
        // the professor's scene runs in this task and expects clean data
        memset(gTasks[taskId].data, 0, sizeof(gTasks[taskId].data));
        gPlttBufferUnfaded[0] = RGB_BLACK;
        gPlttBufferFaded[0] = RGB_BLACK;
        gTasks[taskId].func = Task_NewGameBirchSpeech_Init;
        break;
    case MM_CONTINUE:
        gPlttBufferUnfaded[0] = RGB_BLACK;
        gPlttBufferFaded[0] = RGB_BLACK;
        SetMainCallback2(CB2_ContinueSavedGame);
        DestroyTask(taskId);
        break;
    case MM_SECRET_CODES:
        SetMainCallback2(CB2_Tourmaline_StartSecretCodeEntry);
        DestroyTask(taskId);
        break;
    case MM_MYSTERY_GIFT:
        SetMainCallback2(CB2_InitMysteryGift);
        DestroyTask(taskId);
        break;
    case MM_OPTION:
        gMain.savedCallback = CB2_ReinitMainMenu;
        SetMainCallback2(CB2_InitOptionMenu);
        DestroyTask(taskId);
        break;
    }
    FreeAllWindowBuffers();
}

static void Task_HandleMainMenuBPressed(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        MainMenu_StopPulse();
        sCurrItemAndOptionMenuCheck = MM_CONTINUE;
        FreeAllWindowBuffers();
        SetMainCallback2(CB2_InitTitleScreen);
        DestroyTask(taskId);
    }
}

static void Task_MainMenuReturnAfterError(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        FreeAllWindowBuffers();
        SetMainCallback2(CB2_ReinitMainMenu);
        DestroyTask(taskId);
    }
}

// MYSTERY GIFT needs the wireless adapter
static void Task_DisplayMainMenuInvalidActionError(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (tMsgState)
    {
    case 0:
        CreateMainMenuErrorWindow(gText_WirelessNotConnected);
        tMsgState++;
        break;
    case 1:
        if (!gPaletteFade.active)
            tMsgState++;
        break;
    case 2:
        RunTextPrinters();
        if (!IsTextPrinterActiveOnWindow(MM_WIN_MESSAGE))
            tMsgState++;
        break;
    case 3:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PlaySE(SE_SELECT);
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            gTasks[taskId].func = Task_MainMenuReturnAfterError;
        }
        break;
    }
}

#undef tItems
#undef tMsgState
#undef tMenuType
#undef tCurrItem
#undef tItemCount
#undef tScrollArrowTaskId
#undef tIsScrolled
#undef tWirelessAdapterConnected
#undef tArrowTaskIsScrolled
'''

start = src.index('static void Task_MainMenuCheckSaveFile(u8 taskId)\n{')
hl = src.index('static void HighlightSelectedMainMenuItem(enum PartyMenuType menuType, u8 selectedMenuItem, s16 isScrolled)\n{')
end = src.index('\n}\n', hl) + 3
src = src[:start] + MENU + src[end:]

# LerpColor16 and Sin are used above their definition / include
src = replace_once('static void Task_MainMenuPulse(u8);\n',
                   'static void Task_MainMenuPulse(u8);\nstatic u16 LerpColor16(u16 a, u16 b, s32 num, s32 den);\n', src)

# ------------------------------------------------------------------ the scene behind the menu
SCENE = r'''
// Tourmaline: the main menu shows the terrace at night (no platform), alive as in the professor's scene
static void Tourmaline_StartMainMenuScene(void)
{
    DecompressDataWithHeaderVram(sTourmalineScene_Gfx, (void *)BG_CHAR_ADDR(1));
    DecompressDataWithHeaderVram(sTourmalineScene_Tilemap, (void *)BG_SCREEN_ADDR(6));
    sPlatformHidden = 8;
    Tourmaline_SetSceneMood(MOOD_NIGHT);
    SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(3) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(6) | BGCNT_16COLOR | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_BG2HOFS, 0);
    SetGpuReg(REG_OFFSET_BG2VOFS, 0);
    SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG2_ON);
    if (FindTaskIdByFunc(Task_Tourmaline_SceneLife) == TASK_NONE)
        CreateTask(Task_Tourmaline_SceneLife, 3);
}
'''
anchor = src.index('static void Tourmaline_ShowBirchScene(void)\n{')
anchor = src.index('\n}\n', anchor) + 3
src = src[:anchor] + SCENE + src[anchor:]

open(PATH, 'w', encoding='utf-8').write(src)
print('main menu patched')
