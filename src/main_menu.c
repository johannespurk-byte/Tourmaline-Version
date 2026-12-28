#include "global.h"
#include "tourmaline_nightmare.h"
#include "trainer_pokemon_sprites.h"
#include "bg.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/trainers.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "field_effect.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "international_string_util.h"
#include "link.h"
#include "main.h"
#include "main_menu.h"
#include "malloc.h"
#include "tourmaline_lang.h"
#include "player_custom.h"
#include "trainer.h"
#include "menu.h"
#include "list_menu.h"
#include "mystery_event_menu.h"
#include "naming_screen.h"
#include "oak_speech.h"
#include "option_menu.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "pokeball.h"
#include "pokedex.h"
#include "pokemon.h"
#include "random.h"
#include "trig.h"
#include "rtc.h"
#include "save.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "strings.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "title_screen.h"
#include "window.h"
#include "mystery_gift_menu.h"
#include "region_map.h"
#include "tourmaline_secret_codes.h"
#include "tourmaline_difficulty.h"

/*
 * Main menu state machine
 * -----------------------
 *
 * Entry point: CB2_InitMainMenu
 *
 * Note: States advance sequentially unless otherwise stated.
 *
 * CB2_InitMainMenu / CB2_ReinitMainMenu
 *  - Both of these states call InitMainMenu, which does all the work.
 *  - In the Reinit case, the init code will check if the user came from
 *    the options screen. If they did, then the options menu item is
 *    pre-selected.
 *
 * Task_MainMenuCheckSaveFile
 *  - Determines how many menu options to show based on whether
 *    the save file is Ok, empty, corrupted, etc.
 *  - If there was an error loading the save file, advance to
 *    Task_WaitForSaveFileErrorWindow.
 *  - If there were no errors, advance to Task_MainMenuCheckBattery.
 *  - Note that the check to enable Mystery Events would normally happen
 *    here, but this version of Emerald has them disabled.
 *
 * Task_WaitForSaveFileErrorWindow
 *  - Wait for the text to finish printing and then for the A button
 *    to be pressed.
 *
 * Task_MainMenuCheckBattery
 *  - If the battery is OK, advance to Task_DisplayMainMenu.
 *  - If the battery is dry, advance to Task_WaitForBatteryDryErrorWindow.
 *
 * Task_WaitForBatteryDryErrorWindow
 *  - Wait for the text to finish printing and then for the A button
 *    to be pressed.
 *
 * Task_DisplayMainWindow
 *  - Display the buttons to the user. If the menu is in HAS_MYSTERY_EVENTS
 *    mode, there are too many buttons for one screen and a scrollbar is added,
 *    and the scrollbar task is spawned (Task_ScrollIndicatorArrowPairOnMainMenu).
 *
 * Task_HighlightSelectedMainMenuItem
 *  - Update the UI to match the currently selected item.
 *
 * Task_HandleMainMenuInput
 *  - If A is pressed, advance to Task_HandleMainMenuAPressed.
 *  - If B is pressed, return to the title screen via CB2_InitTitleScreen.
 *  - If Up or Down is pressed, handle scrolling if there is a scroll bar, change
 *    the selection, then go back to Task_HighlightSelectedMainMenuItem.
 *
 * Task_HandleMainMenuAPressed
 *  - If the user selected New Game, advance to Task_NewGameBirchSpeech_Init.
 *  - If the user selected Continue, advance to CB2_ContinueSavedGame.
 *  - If the user selected the Options menu, advance to CB2_InitOptionMenu.
 *  - If the user selected Mystery Gift, advance to CB2_InitMysteryGift. However,
 *    if the wireless adapter was removed, instead advance to
 *    Task_DisplayMainMenuInvalidActionError.
 *  - Code to start a Mystery Event is present here, but is unreachable in this
 *    version.
 *
 * Task_HandleMainMenuBPressed
 *  - Clean up the main menu and go back to CB2_InitTitleScreen.
 *
 * Task_DisplayMainMenuInvalidActionError
 *  - Print one of three different error messages, wait for the text to stop
 *    printing, and then wait for A or B to be pressed.
 * - Then advance to Task_HandleMainMenuBPressed.
 *
 * Task_NewGameBirchSpeech_Init
 *  - Load the sprites for the intro speech, start playing music
 * Task_NewGameBirchSpeech_WaitToShowBirch
 *  - Spawn Task_NewGameBirchSpeech_FadeInTarget1OutTarget2
 *  - Spawn Task_NewGameBirchSpeech_FadePlatformOut
 *  - Both of these tasks destroy themselves when done.
 * Task_NewGameBirchSpeech_WaitForSpriteFadeInWelcome
 * Task_NewGameBirchSpeech_ThisIsAPokemon
 *  - When the text is done printing, spawns Task_NewGameBirchSpeechSub_InitPokeball
 * Task_NewGameBirchSpeech_MainSpeech
 * Task_NewGameBirchSpeech_AndYouAre
 * Task_NewGameBirchSpeech_StartBirchLotadPlatformFade
 * Task_NewGameBirchSpeech_StartBirchLotadPlatformFade
 * Task_NewGameBirchSpeech_SlidePlatformAway
 * Task_NewGameBirchSpeech_StartPlayerFadeIn
 * Task_NewGameBirchSpeech_WaitForPlayerFadeIn
 * Task_NewGameBirchSpeech_BoyOrGirl
 * Task_NewGameBirchSpeech_WaitToShowGenderMenu
 * Task_NewGameBirchSpeech_ChooseGender
 *  - Animates by advancing to Task_NewGameBirchSpeech_SlideOutOldGenderSprite
 *    whenever the player's selection changes.
 *  - Advances to Task_NewGameBirchSpeech_WhatsYourName when done.
 *
 * Task_NewGameBirchSpeech_SlideOutOldGenderSprite
 * Task_NewGameBirchSpeech_SlideInNewGenderSprite
 *  - Returns back to Task_NewGameBirchSpeech_ChooseGender.
 *
 * Task_NewGameBirchSpeech_WhatsYourName
 * Task_NewGameBirchSpeech_WaitForWhatsYourNameToPrint
 * Task_NewGameBirchSpeech_WaitPressBeforeNameChoice
 * Task_NewGameBirchSpeech_StartNamingScreen
 * C2_NamingScreen
 *  - Returns to CB2_NewGameBirchSpeech_ReturnFromNamingScreen when done
 * CB2_NewGameBirchSpeech_ReturnFromNamingScreen
 * Task_NewGameBirchSpeech_ReturnFromNamingScreenShowTextbox
 * Task_NewGameBirchSpeech_SoItsPlayerName
 * Task_NewGameBirchSpeech_CreateNameYesNo
 * Task_NewGameBirchSpeech_ProcessNameYesNoMenu
 *  - If confirmed, advance to Task_NewGameBirchSpeech_SlidePlatformAway2.
 *  - Otherwise, return to Task_NewGameBirchSpeech_BoyOrGirl.
 *
 * Task_NewGameBirchSpeech_SlidePlatformAway2
 * Task_NewGameBirchSpeech_ReshowBirchLotad
 * Task_NewGameBirchSpeech_WaitForSpriteFadeInAndTextPrinter
 * Task_NewGameBirchSpeech_AreYouReady
 * Task_NewGameBirchSpeech_ShrinkPlayer
 * Task_NewGameBirchSpeech_WaitForPlayerShrink
 * Task_NewGameBirchSpeech_FadePlayerToWhite
 * Task_NewGameBirchSpeech_Cleanup
 *  - Advances to CB2_NewGame.
 *
 * Task_NewGameBirchSpeechSub_InitPokeball
 *  - Advances to Task_NewGameBirchSpeechSub_WaitForLotad
 * Task_NewGameBirchSpeechSub_WaitForLotad
 *  - Destroys itself when done.
 */

#define PROF_SCENE_MON SPECIES_MAREEP_ETERNIA // Tourmaline: the Pokemon that Prof. Zeder sends out
#define OPTION_MENU_FLAG (1 << 15)

// Static type declarations

// Static RAM declarations

static EWRAM_DATA bool8 sStartedPokeBallTask = 0;
static EWRAM_DATA u16 sCurrItemAndOptionMenuCheck = 0;

static u8 sBirchSpeechMainTaskId;

// Static ROM declarations

static u32 InitMainMenu(bool8);
static void Task_MainMenuCheckSaveFile(u8);
static void Task_MainMenuCheckBattery(u8);
static void Task_WaitForSaveFileErrorWindow(u8);
static void CreateMainMenuErrorWindow(const u8 *);
static void Task_DisplayMainMenu(u8);
static void Task_WaitForBatteryDryErrorWindow(u8);
static void Task_HandleMainMenuInput(u8);
static void Task_HandleMainMenuAPressed(u8);
static void Task_HandleMainMenuBPressed(u8);
static void Task_MainMenuPulse(u8);
static u16 LerpColor16(u16 a, u16 b, s32 num, s32 den);
static void Task_MainMenuShowCodeMessage(u8);
static void Tourmaline_StartMainMenuScene(void);
static void Task_NewGameBirchSpeech_Init(u8);
static void Task_DisplayMainMenuInvalidActionError(u8);
static void AddBirchSpeechObjects(u8);
static u8 Tourmaline_CreatePlayerPic(s16, s16);
static void Tourmaline_DestroyPlayerPic(u8);
static void Task_NewGameBirchSpeech_Builder(u8);
static void Task_NewGameBirchSpeech_WaitToShowBirch(u8);
static void NewGameBirchSpeech_StartFadeInTarget1OutTarget2(u8, u8);
static void NewGameBirchSpeech_StartFadePlatformOut(u8, u8);
static void Task_NewGameBirchSpeech_WaitForSpriteFadeInWelcome(u8);
static void NewGameBirchSpeech_ClearWindow(u8);
static void Task_NewGameBirchSpeech_ThisIsAPokemon(u8);
static void Task_NewGameBirchSpeech_MainSpeech(u8);
static void NewGameBirchSpeech_WaitForThisIsPokemonText(struct TextPrinterTemplate *, u16);
static void Task_NewGameBirchSpeech_AndYouAre(u8);
static void Task_NewGameBirchSpeechSub_WaitForLotad(u8);
static void Task_NewGameBirchSpeech_StartBirchLotadPlatformFade(u8);
static void NewGameBirchSpeech_StartFadeOutTarget1InTarget2(u8, u8);
static void NewGameBirchSpeech_StartFadePlatformIn(u8, u8);
static void Task_NewGameBirchSpeech_SlidePlatformAway(u8);
static void Task_NewGameBirchSpeech_StartPlayerFadeIn(u8);
static void Task_NewGameBirchSpeech_WaitForPlayerFadeIn(u8);
static void Task_NewGameBirchSpeech_BoyOrGirl(u8);
static void LoadMainMenuWindowFrameTiles(u8, u16);
static void DrawMainMenuWindowBorder(const struct WindowTemplate *, u16);
static void Task_NewGameBirchSpeech_WaitToShowGenderMenu(u8);
static void NewGameBirchSpeech_ClearGenderWindow(u8, u8);
static void Task_NewGameBirchSpeech_WhatsYourName(u8);
static void Task_NewGameBirchSpeech_WaitForWhatsYourNameToPrint(u8);
static void Task_NewGameBirchSpeech_WaitPressBeforeNameChoice(u8);
static void Task_NewGameBirchSpeech_StartNamingScreen(u8);
static void CB2_NewGameBirchSpeech_ReturnFromNamingScreen(void);
static void Task_NewGameBirchSpeech_CreateNameYesNo(u8);
static void Task_NewGameBirchSpeech_ProcessNameYesNoMenu(u8);
void CreateYesNoMenuParameterized(u8, u8, u16, u16, u8, u8);
static void Task_NewGameBirchSpeech_SlidePlatformAway2(u8);
static void Task_NewGameBirchSpeech_ReshowBirchLotad(u8);
static void Task_NewGameBirchSpeech_WaitForSpriteFadeInAndTextPrinter(u8);
static void Task_NewGameBirchSpeech_AreYouReady(u8);
static void Task_NewGameBirchSpeech_ShrinkPlayer(u8);
static void SpriteCB_MovePlayerDownWhileShrinking(struct Sprite *);
static void Task_NewGameBirchSpeech_WaitForPlayerShrink(u8);
static void Task_NewGameBirchSpeech_FadePlayerToWhite(u8);
static void Task_NewGameBirchSpeech_Cleanup(u8);
static void SpriteCB_Null(struct Sprite *);
static void Task_NewGameBirchSpeech_ReturnFromNamingScreenShowTextbox(u8);
static void Task_Tourmaline_Legend(u8);
static void Task_Tourmaline_BuilderAskLook(u8);
static void Task_Tourmaline_BuilderLookYesNo(u8);
static void Tourmaline_ShowNameBox(void);
static void Tourmaline_HideNameBox(void);

// .rodata

// Tourmaline: the professor speech takes place on a terrace at dusk (dev_scripts/tourmaline/make_birch_gfx.py)
static const u32 sTourmalineScene_Gfx[] = INCGFX_U32("graphics/tourmaline_birch/scene.png", ".4bpp.smol");
static const u32 sTourmalineScene_Tilemap[] = INCGFX_U32("graphics/tourmaline_birch/scene.bin", ".smolTM");
static const u16 sTourmalineSceneDusk_Pal[] = INCBIN_U16("graphics/tourmaline_birch/scene_dusk.gbapal");
static const u16 sTourmalineSceneNight_Pal[] = INCBIN_U16("graphics/tourmaline_birch/scene_night.gbapal");
static const u32 sTourmalinePlatform_Gfx[] = INCGFX_U32("graphics/tourmaline_birch/platform.png", ".4bpp.smol");
static const u32 sTourmalinePlatform_Tilemap[] = INCGFX_U32("graphics/tourmaline_birch/platform.bin", ".smolTM");
static const u16 sTourmalinePlatform_Pal[] = INCBIN_U16("graphics/tourmaline_birch/platform.gbapal");

static const u8 gText_SaveFileCorrupted[] = _("{TM_DE}The save file is corrupted. The\nprevious save file will be loaded.$Der Spielstand ist beschädigt. Der\nvorherige Spielstand wird geladen.");
static const u8 gText_SaveFileErased[] = _("{TM_DE}The save file has been erased\ndue to corruption or damage.$Der Spielstand wurde wegen eines\nFehlers gelöscht.");
static const u8 gJPText_No1MSubCircuit[] = _("1Mサブきばんが ささっていません！");
static const u8 gText_BatteryRunDry[] = _("{TM_DE}The internal battery has run dry.\nThe game can be played.\pHowever, clock-based events will\nno longer occur.$Die interne Batterie ist leer.\nDu kannst weiterspielen.\pZeitabhängige Ereignisse finden aber\nnicht mehr statt.");

static const u8 gText_MainMenuNewGame[] = _("{TM_DE}NEW GAME$NEUES SPIEL");
static const u8 gText_MainMenuContinue[] = _("{TM_DE}CONTINUE$WEITER");
static const u8 gText_MainMenuOption[] = _("{TM_DE}OPTION$OPTIONEN");
static const u8 gText_MainMenuMysteryGift[] = _("{TM_DE}MYSTERY GIFT$GEHEIMGESCHENK");
static const u8 gText_WirelessNotConnected[] = _("{TM_DE}The Wireless Adapter is not\nconnected.$Der Wireless Adapter ist nicht\nangeschlossen.");


// Tourmaline: language choice at the start of a new game, and the German texts of the scene
static const u8 sText_ThisIsAPokemon_DE[] = _("Das nennen wir ein “POKéMON”.{PAUSE 96}\p");
static const u8 sText_YesNo_DE[] = _("JA\nNEIN");

#define MENU_LEFT 2
#define MENU_TOP_WIN0 1
#define MENU_TOP_WIN1 5
#define MENU_TOP_WIN2 1
#define MENU_TOP_WIN3 9
#define MENU_TOP_WIN4 13
#define MENU_TOP_WIN5 17
#define MENU_TOP_WIN6 21
#define MENU_WIDTH 26
#define MENU_HEIGHT_WIN0 2
#define MENU_HEIGHT_WIN1 2
#define MENU_HEIGHT_WIN2 6
#define MENU_HEIGHT_WIN3 2
#define MENU_HEIGHT_WIN4 2
#define MENU_HEIGHT_WIN5 2
#define MENU_HEIGHT_WIN6 2

#define MENU_LEFT_ERROR 2
#define MENU_TOP_ERROR 15
#define MENU_WIDTH_ERROR 26
#define MENU_HEIGHT_ERROR 4

#define MENU_SHADOW_PADDING 1

#define MENU_WIN_HCOORDS WIN_RANGE(((MENU_LEFT - 1) * 8) + MENU_SHADOW_PADDING, (MENU_LEFT + MENU_WIDTH + 1) * 8 - MENU_SHADOW_PADDING)
#define MENU_WIN_VCOORDS(n) WIN_RANGE(((MENU_TOP_WIN##n - 1) * 8) + MENU_SHADOW_PADDING, (MENU_TOP_WIN##n + MENU_HEIGHT_WIN##n + 1) * 8 - MENU_SHADOW_PADDING)
#define MENU_SCROLL_SHIFT WIN_RANGE(32, 32)

// Tourmaline: the list on the right, the save card at the bottom, and a message box in the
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

static const struct WindowTemplate sNewGameBirchSpeechTextWindows[] =
{
    {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 15,
        .width = 27,
        .height = 4,
        .paletteNum = 15,
        .baseBlock = 1
    },
    {
        .bg = 0,
        .tilemapLeft = 3,
        .tilemapTop = 5,
        .width = 6,
        .height = 4,
        .paletteNum = 15,
        .baseBlock = 0x6D
    },
    {
        .bg = 0,
        .tilemapLeft = 3,
        .tilemapTop = 2,
        .width = 9,
        .height = 10,
        .paletteNum = 15,
        .baseBlock = 0x85
    },
    DUMMY_WIN_TEMPLATE
};

static const u16 sMainMenuBgPal[] = INCGFX_U16("graphics/interface/main_menu_bg.pal", ".gbapal");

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


static const struct BgTemplate sMainMenuBgTemplates[] = {
    {
        .bg = 0,
        .charBaseIndex = 2,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 0,
        .mapBaseIndex = 7,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    }
};

static const struct BgTemplate sBirchBgTemplate = {
    .bg = 0,
    .charBaseIndex = 3,
    .mapBaseIndex = 31,
    .screenSize = 0,
    .paletteMode = 0,
    .priority = 0,
    .baseTile = 0
};


static const union AffineAnimCmd sSpriteAffineAnim_PlayerShrink[] = {
    AFFINEANIMCMD_FRAME(-2, -2, 0, 0x30),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd *const sSpriteAffineAnimTable_PlayerShrink[] =
{
    sSpriteAffineAnim_PlayerShrink
};

static const u8 *const sMalePresetNames[] = {
    COMPOUND_STRING("STU"),
    COMPOUND_STRING("MILTON"),
    COMPOUND_STRING("TOM"),
    COMPOUND_STRING("KENNY"),
    COMPOUND_STRING("REID"),
    COMPOUND_STRING("JUDE"),
    COMPOUND_STRING("JAXSON"),
    COMPOUND_STRING("EASTON"),
    COMPOUND_STRING("WALKER"),
    COMPOUND_STRING("TERU"),
    COMPOUND_STRING("JOHNNY"),
    COMPOUND_STRING("BRETT"),
    COMPOUND_STRING("SETH"),
    COMPOUND_STRING("TERRY"),
    COMPOUND_STRING("CASEY"),
    COMPOUND_STRING("DARREN"),
    COMPOUND_STRING("LANDON"),
    COMPOUND_STRING("COLLIN"),
    COMPOUND_STRING("STANLEY"),
    COMPOUND_STRING("QUINCY")
};

static const u8 *const sFemalePresetNames[] = {
    COMPOUND_STRING("KIMMY"),
    COMPOUND_STRING("TIARA"),
    COMPOUND_STRING("BELLA"),
    COMPOUND_STRING("JAYLA"),
    COMPOUND_STRING("ALLIE"),
    COMPOUND_STRING("LIANNA"),
    COMPOUND_STRING("SARA"),
    COMPOUND_STRING("MONICA"),
    COMPOUND_STRING("CAMILA"),
    COMPOUND_STRING("AUBREE"),
    COMPOUND_STRING("RUTHIE"),
    COMPOUND_STRING("HAZEL"),
    COMPOUND_STRING("NADINE"),
    COMPOUND_STRING("TANJA"),
    COMPOUND_STRING("YASMIN"),
    COMPOUND_STRING("NICOLA"),
    COMPOUND_STRING("LILLIE"),
    COMPOUND_STRING("TERRA"),
    COMPOUND_STRING("LUCY"),
    COMPOUND_STRING("HALIE")
};

// The number of male vs. female names is assumed to be the same.
// If they aren't, the smaller of the two sizes will be used and any extra names will be ignored.
#define NUM_PRESET_NAMES min(ARRAY_COUNT(sMalePresetNames), ARRAY_COUNT(sFemalePresetNames))

enum
{
    HAS_NO_SAVED_GAME,  //NEW GAME, OPTION
    HAS_SAVED_GAME,     //CONTINUE, NEW GAME, OPTION
    HAS_MYSTERY_GIFT,   //CONTINUE, NEW GAME, MYSTERY GIFT, OPTION
    HAS_MYSTERY_EVENTS, //CONTINUE, NEW GAME, MYSTERY GIFT, MYSTERY EVENTS, OPTION
};

enum
{
    ACTION_NEW_GAME,
    ACTION_CONTINUE,
    ACTION_OPTION,
    ACTION_MYSTERY_GIFT,
    ACTION_MYSTERY_EVENTS,
    ACTION_EREADER,
    ACTION_INVALID
};

#define MAIN_MENU_BORDER_TILE   0x1D5
#define BIRCH_DLG_BASE_TILE_NUM 0xFC

static void CB2_MainMenu(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_MainMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void CB2_InitMainMenu(void)
{
    InitMainMenu(FALSE);
}

void CB2_ReinitMainMenu(void)
{
    InitMainMenu(TRUE);
}

static u32 InitMainMenu(bool8 returningFromOptionsMenu)
{
    SetVBlankCallback(NULL);

    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BG2CNT, 0);
    SetGpuReg(REG_OFFSET_BG1CNT, 0);
    SetGpuReg(REG_OFFSET_BG0CNT, 0);
    SetGpuReg(REG_OFFSET_BG2HOFS, 0);
    SetGpuReg(REG_OFFSET_BG2VOFS, 0);
    SetGpuReg(REG_OFFSET_BG1HOFS, 0);
    SetGpuReg(REG_OFFSET_BG1VOFS, 0);
    SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);

    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
    DmaFill16(3, 0, (void *)(PLTT + 2), PLTT_SIZE - 2);

    ResetPaletteFade();
    LoadPalette(sMainMenuBgPal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    LoadPalette(sMainMenuDarkPal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    FreeAllSpritePalettes();
    if (returningFromOptionsMenu)
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK); // fade to black
    else
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_WHITEALPHA); // fade to white
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sMainMenuBgTemplates, ARRAY_COUNT(sMainMenuBgTemplates));
    ChangeBgX(0, 0, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    ChangeBgX(1, 0, BG_COORD_SET);
    ChangeBgY(1, 0, BG_COORD_SET);
    InitWindows(sWindowTemplates_MainMenu);
    DeactivateAllTextPrinters();
    LoadMainMenuWindowFrameTiles(0, MAIN_MENU_BORDER_TILE);

    SetGpuReg(REG_OFFSET_WIN0H, 0);
    SetGpuReg(REG_OFFSET_WIN0V, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);

    EnableInterrupts(1);
    SetVBlankCallback(VBlankCB_MainMenu);
    SetMainCallback2(CB2_MainMenu);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(0);
    HideBg(1);
    CreateTask(Task_MainMenuCheckSaveFile, 0);
    Tourmaline_StartMainMenuScene();

    return 0;
}

#define tMenuType data[0]
#define tCurrItem data[1]
#define tItemCount data[12]
#define tScrollArrowTaskId data[13]
#define tIsScrolled data[14]
#define tWirelessAdapterConnected data[15]

#define tArrowTaskIsScrolled data[15]   // For scroll indicator arrow task

// ---------------------------------------------------------------- Tourmaline: main menu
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
        PlaySE(SE_TM_CURSOR);
        tCurrItem = (tCurrItem == 0) ? tItemCount - 1 : tCurrItem - 1;
        MainMenu_DrawList(taskId);
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        PlaySE(SE_TM_CURSOR);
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

#define tPlayerSpriteId data[2]
#define tBG1HOFS data[4]
#define tIsDoneFadingSprites data[5]
#define tPlayerGender data[6]
#define tTimer data[7]
#define tBirchSpriteId data[8]
#define tLotadSpriteId data[9]
#define tBrendanSpriteId data[10]
#define tMaySpriteId data[11]


// ---------------------------------------------------------------------------- Tourmaline scene
#define SCENE_PAL       3
#define SCENE_FLOOR     12  // colour of the floor under the platform
#define MOOD_DUSK       0
#define MOOD_NIGHT      16

static u8 sSceneMood;      // 0 = dusk ... 16 = night
static u8 sPlatformHidden; // 0 = shown ... 8 = faded into the floor

#define COL_R(c) ((c) & 0x1F)
#define COL_G(c) (((c) >> 5) & 0x1F)
#define COL_B(c) (((c) >> 10) & 0x1F)

static u16 LerpColor16(u16 a, u16 b, s32 num, s32 den)
{
    s32 r = COL_R(a) + (COL_R(b) - COL_R(a)) * num / den;
    s32 g = COL_G(a) + (COL_G(b) - COL_G(a)) * num / den;
    s32 bl = COL_B(a) + (COL_B(b) - COL_B(a)) * num / den;
    return RGB2(r, g, bl);
}

static void Tourmaline_SetPlatformHidden(u32 hidden)
{
    u32 i;
    u16 floor = gPlttBufferUnfaded[BG_PLTT_ID(SCENE_PAL) + SCENE_FLOOR];

    sPlatformHidden = hidden;
    for (i = 1; i <= 8; i++)
    {
        u16 color = LerpColor16(sTourmalinePlatform_Pal[i], floor, hidden, 8);
        LoadPalette(&color, BG_PLTT_ID(0) + i, PLTT_SIZEOF(1));
    }
}

static void Tourmaline_SetSceneMood(u32 mood)
{
    u32 i;

    sSceneMood = mood;
    for (i = 1; i < 16; i++)
    {
        u16 color = LerpColor16(sTourmalineSceneDusk_Pal[i], sTourmalineSceneNight_Pal[i], mood, MOOD_NIGHT);
        LoadPalette(&color, BG_PLTT_ID(SCENE_PAL) + i, PLTT_SIZEOF(1));
    }
    Tourmaline_SetPlatformHidden(sPlatformHidden);
}

static void Task_Tourmaline_SceneMood(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (sSceneMood == data[0])
    {
        DestroyTask(taskId);
        return;
    }
    if (++data[1] < 3)
        return;
    data[1] = 0;
    Tourmaline_SetSceneMood(sSceneMood + (data[0] > sSceneMood ? 1 : -1));
}

static void Tourmaline_StartSceneMood(u32 mood)
{
    u8 taskId = FindTaskIdByFunc(Task_Tourmaline_SceneMood);

    if (taskId == TASK_NONE)
        taskId = CreateTask(Task_Tourmaline_SceneMood, 1);
    gTasks[taskId].data[0] = mood;
    gTasks[taskId].data[1] = 0;
}

// The scene lives: the crystal breathes (and flickers now and then, more often at night),
// the stars twinkle. Runs on top of the dusk/night mood, for the colours of the crystal and the stars.
#define SCENE_CRYSTAL_PINK  9
#define SCENE_CRYSTAL_GREEN 10
#define SCENE_STAR_DIM      11
#define SCENE_STAR          15
#define SCENE_SKY           2

static u16 Tourmaline_SceneBaseColor(u32 index)
{
    return LerpColor16(sTourmalineSceneDusk_Pal[index], sTourmalineSceneNight_Pal[index], sSceneMood, MOOD_NIGHT);
}

static void Tourmaline_SetSceneColor(u32 index, u16 color)
{
    gPlttBufferUnfaded[BG_PLTT_ID(SCENE_PAL) + index] = color;
    if (!gPaletteFade.active)
        gPlttBufferFaded[BG_PLTT_ID(SCENE_PAL) + index] = color;
}

#define tLifeTimer   data[0]
#define tFlicker     data[1]

static void Task_Tourmaline_SceneLife(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 t = (u16)(++tLifeTimer);
    u16 sky = Tourmaline_SceneBaseColor(SCENE_SKY);
    s32 glow;
    bool32 dark;

    if (gMain.callback2 != CB2_MainMenu)
    {
        DestroyTask(taskId);
        return;
    }

    glow = 6 + Sin((t * 2) & 0xFF, 6); // 0..12 of 32 towards white
    if (tFlicker > 0)
        tFlicker--;
    else if (Random() % (sSceneMood >= MOOD_NIGHT / 2 ? 100 : 300) == 0)
        tFlicker = 12;
    dark = (tFlicker & 2) != 0;

    Tourmaline_SetSceneColor(SCENE_CRYSTAL_PINK, dark ? LerpColor16(Tourmaline_SceneBaseColor(SCENE_CRYSTAL_PINK), sky, 2, 3)
                                                      : LerpColor16(Tourmaline_SceneBaseColor(SCENE_CRYSTAL_PINK), RGB_WHITE, glow, 32));
    Tourmaline_SetSceneColor(SCENE_CRYSTAL_GREEN, dark ? LerpColor16(Tourmaline_SceneBaseColor(SCENE_CRYSTAL_GREEN), sky, 2, 3)
                                                        : LerpColor16(Tourmaline_SceneBaseColor(SCENE_CRYSTAL_GREEN), RGB_WHITE, glow, 32));
    // the two star colours twinkle out of step
    Tourmaline_SetSceneColor(SCENE_STAR, LerpColor16(sky, Tourmaline_SceneBaseColor(SCENE_STAR), 22 + Sin((t * 3) & 0xFF, 10), 32));
    Tourmaline_SetSceneColor(SCENE_STAR_DIM, LerpColor16(sky, Tourmaline_SceneBaseColor(SCENE_STAR_DIM), 22 + Sin((t * 5 + 128) & 0xFF, 10), 32));
}

#undef tLifeTimer
#undef tFlicker

// BG1: the platform (scrolls), BG2: the scene
static void Tourmaline_LoadBirchScene(u32 mood, u32 platformHidden)
{
    DecompressDataWithHeaderVram(sTourmalinePlatform_Gfx, (void *)VRAM);
    DecompressDataWithHeaderVram(sTourmalinePlatform_Tilemap, (void *)BG_SCREEN_ADDR(7));
    DecompressDataWithHeaderVram(sTourmalineScene_Gfx, (void *)BG_CHAR_ADDR(1));
    DecompressDataWithHeaderVram(sTourmalineScene_Tilemap, (void *)BG_SCREEN_ADDR(6));
    LoadPalette(sTourmalinePlatform_Pal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    sPlatformHidden = platformHidden;
    Tourmaline_SetSceneMood(mood);
    SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(3) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(6) | BGCNT_16COLOR | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_BG2HOFS, 0);
    SetGpuReg(REG_OFFSET_BG2VOFS, 0);
}

static void Tourmaline_ShowBirchScene(void)
{
    ShowBg(0);
    ShowBg(1);
    SetGpuRegBits(REG_OFFSET_DISPCNT, DISPCNT_BG2_ON);
    if (FindTaskIdByFunc(Task_Tourmaline_SceneLife) == TASK_NONE)
        CreateTask(Task_Tourmaline_SceneLife, 3);
}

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

// ---------------------------------------------------------------- Tourmaline: name box

// The professor's name above the text box while he speaks. Its tiles are those of the old
// language window (window 1), which the scene does not use any more.
static EWRAM_DATA u8 sNameBoxWindowId = 0;

static const struct WindowTemplate sNameBoxWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 3,
    .tilemapTop = 11,
    .width = 8,
    .height = 2,
    .paletteNum = 15,
    .baseBlock = 0x6D,
};

static void Tourmaline_ShowNameBox(void)
{
    static const u8 sColors[3] = {1, 2, 3};
    const u8 *name = TM_TEXT(COMPOUND_STRING("PROF. CEDAR"), COMPOUND_STRING("PROF. ZEDER"));

    if (sNameBoxWindowId == WINDOW_NONE)
        sNameBoxWindowId = AddWindow(&sNameBoxWindowTemplate);
    DrawMainMenuWindowBorder(&sNameBoxWindowTemplate, 0xF3);
    FillWindowPixelBuffer(sNameBoxWindowId, PIXEL_FILL(1));
    AddTextPrinterParameterized3(sNameBoxWindowId, FONT_NORMAL, (8 * 8 - GetStringWidth(FONT_NORMAL, name, 0)) / 2, 0,
                                 sColors, TEXT_SKIP_DRAW, name);
    PutWindowTilemap(sNameBoxWindowId);
    CopyWindowToVram(sNameBoxWindowId, COPYWIN_FULL);
}

static void Tourmaline_HideNameBox(void)
{
    if (sNameBoxWindowId == WINDOW_NONE)
        return;
    NewGameBirchSpeech_ClearGenderWindow(sNameBoxWindowId, TRUE);
    RemoveWindow(sNameBoxWindowId);
    sNameBoxWindowId = WINDOW_NONE;
}

// ---------------------------------------------------------------- Tourmaline: language menu

// Tourmaline: the language is chosen before the intro now (src/tourmaline_intro.c)
static void Task_Tourmaline_LanguageMenuDone(u8 taskId);

static void Task_Tourmaline_WaitToShowLanguageMenu(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    InitWindows(sNewGameBirchSpeechTextWindows);
    LoadMainMenuWindowFrameTiles(0, 0xF3);
    LoadMessageBoxGfx(0, BIRCH_DLG_BASE_TILE_NUM, BG_PLTT_ID(15));
    DrawDialogFrameWithCustomTile(0, TRUE, BIRCH_DLG_BASE_TILE_NUM);
    PutWindowTilemap(0);
    NewGameBirchSpeech_ClearWindow(0);
    FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, 32, 32);
    CopyBgTilemapBufferToVram(0);
    gTasks[taskId].func = Task_Tourmaline_LanguageMenuDone;
}

// Birch's scene keeps the windows set up here and redraws its dialogue frame
static void Task_Tourmaline_LanguageMenuDone(u8 taskId)
{
    gTasks[taskId].tTimer = 0x30;
    gTasks[taskId].func = Task_NewGameBirchSpeech_WaitToShowBirch;
}

static void Task_NewGameBirchSpeech_Init(u8 taskId)
{
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    InitBgFromTemplate(&sBirchBgTemplate);
    SetGpuReg(REG_OFFSET_WIN0H, 0);
    SetGpuReg(REG_OFFSET_WIN0V, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);

    Tourmaline_LoadBirchScene(MOOD_DUSK, 8);
    ScanlineEffect_Stop();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetAllPicSprites();
    AddBirchSpeechObjects(taskId);
    sNameBoxWindowId = WINDOW_NONE;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    gTasks[taskId].tBG1HOFS = 0;
    gTasks[taskId].func = Task_Tourmaline_WaitToShowLanguageMenu;
    gTasks[taskId].tPlayerSpriteId = SPRITE_NONE;
    gTasks[taskId].data[3] = 0xFF;
    gTasks[taskId].tTimer = 0xD8;
    PlayBGM(MUS_TOURMALINE_PROF);
    Tourmaline_ShowBirchScene();
}

static void Task_NewGameBirchSpeech_WaitToShowBirch(u8 taskId)
{
    u8 spriteId;

    if (gTasks[taskId].tTimer)
    {
        gTasks[taskId].tTimer--;
    }
    else
    {
        spriteId = gTasks[taskId].tBirchSpriteId;
        gSprites[spriteId].x = 136;
        gSprites[spriteId].y = 60;
        gSprites[spriteId].invisible = FALSE;
        gSprites[spriteId].oam.objMode = ST_OAM_OBJ_BLEND;
        NewGameBirchSpeech_StartFadeInTarget1OutTarget2(taskId, 10);
        NewGameBirchSpeech_StartFadePlatformOut(taskId, 20);
        gTasks[taskId].tTimer = 80;
        gTasks[taskId].func = Task_NewGameBirchSpeech_WaitForSpriteFadeInWelcome;
    }
}

static void Task_NewGameBirchSpeech_WaitForSpriteFadeInWelcome(u8 taskId)
{
    if (gTasks[taskId].tIsDoneFadingSprites)
    {
        gSprites[gTasks[taskId].tBirchSpriteId].oam.objMode = ST_OAM_OBJ_NORMAL;
        if (gTasks[taskId].tTimer)
        {
            gTasks[taskId].tTimer--;
        }
        else
        {
            // the windows were set up by the language menu
            LoadMainMenuWindowFrameTiles(0, 0xF3);
            LoadMessageBoxGfx(0, BIRCH_DLG_BASE_TILE_NUM, BG_PLTT_ID(15));
            DrawDialogFrameWithCustomTile(0, TRUE, BIRCH_DLG_BASE_TILE_NUM);
            PutWindowTilemap(0);
            CopyWindowToVram(0, COPYWIN_GFX);
            NewGameBirchSpeech_ClearWindow(0);
            Tourmaline_ShowNameBox();
            StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_Welcome, gText_Birch_Welcome_DE));
            AddTextPrinterForMessage(TRUE);
            gTasks[taskId].func = Task_NewGameBirchSpeech_ThisIsAPokemon;
        }
    }
}

static void Task_NewGameBirchSpeech_ThisIsAPokemon(u8 taskId)
{
    if (!gPaletteFade.active && !RunTextPrintersAndIsPrinter0Active())
    {
        gTasks[taskId].func = Task_NewGameBirchSpeech_MainSpeech;
        StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_ThisIsAPokemon, sText_ThisIsAPokemon_DE));
        AddTextPrinterWithCallbackForMessage(TRUE, NewGameBirchSpeech_WaitForThisIsPokemonText);
        sBirchSpeechMainTaskId = taskId;
    }
}

static void Task_NewGameBirchSpeech_MainSpeech(u8 taskId)
{
    if (!RunTextPrintersAndIsPrinter0Active())
    {
        StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_MainSpeech, gText_Birch_MainSpeech_DE));
        AddTextPrinterForMessage(TRUE);
        gTasks[taskId].func = Task_Tourmaline_Legend;
    }
}

// Tourmaline: the sun goes down while PROF. ZEDER tells the legend of the Tourmaline
static void Task_Tourmaline_Legend(u8 taskId)
{
    if (!RunTextPrintersAndIsPrinter0Active())
    {
        Tourmaline_StartSceneMood(MOOD_NIGHT);
        PlaySE(SE_M_MOONLIGHT);
        StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_Legend, gText_Birch_Legend_DE));
        AddTextPrinterForMessage(TRUE);
        gTasks[taskId].func = Task_NewGameBirchSpeech_AndYouAre;
    }
}

#define tState data[0]

static void Task_NewGameBirchSpeechSub_InitPokeBall(u8 taskId)
{
    u8 spriteId = gTasks[sBirchSpeechMainTaskId].tLotadSpriteId;

    gSprites[spriteId].x = 108;
    gSprites[spriteId].y = 72;
    gSprites[spriteId].invisible = FALSE;
    gSprites[spriteId].data[0] = 0;

    CreatePokeballSpriteToReleaseMon(spriteId, gSprites[spriteId].oam.paletteNum, 112, 58, 0, 0, 32, PALETTES_BG, PROF_SCENE_MON);
    gTasks[taskId].func = Task_NewGameBirchSpeechSub_WaitForLotad;
    gTasks[sBirchSpeechMainTaskId].tTimer = 0;
}

static void Task_NewGameBirchSpeechSub_WaitForLotad(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    struct Sprite *sprite = &gSprites[gTasks[sBirchSpeechMainTaskId].tLotadSpriteId];

    switch (tState)
    {
    case 0:
        if (sprite->callback != SpriteCallbackDummy)
            return;
        sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
        PlayCry_Normal(PROF_SCENE_MON, 0);
        break;
    case 1:
        if (gTasks[sBirchSpeechMainTaskId].tTimer >= 96)
        {
            DestroyTask(taskId);
            if (gTasks[sBirchSpeechMainTaskId].tTimer < 0x4000)
                gTasks[sBirchSpeechMainTaskId].tTimer++;
        }
        return;
    }
    tState++;
    if (gTasks[sBirchSpeechMainTaskId].tTimer < 0x4000)
        gTasks[sBirchSpeechMainTaskId].tTimer++;
}

#undef tState

static void Task_NewGameBirchSpeech_AndYouAre(u8 taskId)
{
    if (!RunTextPrintersAndIsPrinter0Active())
    {
        sStartedPokeBallTask = FALSE;
        StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_AndYouAre, gText_Birch_AndYouAre_DE));
        AddTextPrinterForMessage(TRUE);
        gTasks[taskId].func = Task_NewGameBirchSpeech_StartBirchLotadPlatformFade;
    }
}

static void Task_NewGameBirchSpeech_StartBirchLotadPlatformFade(u8 taskId)
{
    if (!RunTextPrintersAndIsPrinter0Active())
    {
        gSprites[gTasks[taskId].tBirchSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;
        gSprites[gTasks[taskId].tLotadSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;
        NewGameBirchSpeech_StartFadeOutTarget1InTarget2(taskId, 2);
        NewGameBirchSpeech_StartFadePlatformIn(taskId, 1);
        Tourmaline_StartSceneMood(MOOD_NIGHT);
        Tourmaline_HideNameBox();
        gTasks[taskId].tTimer = 64;
        gTasks[taskId].func = Task_NewGameBirchSpeech_SlidePlatformAway;
    }
}

static void Task_NewGameBirchSpeech_SlidePlatformAway(u8 taskId)
{
    if (gTasks[taskId].tBG1HOFS != -60)
    {
        gTasks[taskId].tBG1HOFS -= 2;
        SetGpuReg(REG_OFFSET_BG1HOFS, gTasks[taskId].tBG1HOFS);
    }
    else
    {
        gTasks[taskId].tBG1HOFS = -60;
        gTasks[taskId].func = Task_NewGameBirchSpeech_StartPlayerFadeIn;
    }
}

static void Task_NewGameBirchSpeech_StartPlayerFadeIn(u8 taskId)
{
    if (gTasks[taskId].tIsDoneFadingSprites)
    {
        gSprites[gTasks[taskId].tBirchSpriteId].invisible = TRUE;
        gSprites[gTasks[taskId].tLotadSpriteId].invisible = TRUE;
        if (gTasks[taskId].tTimer)
        {
            gTasks[taskId].tTimer--;
        }
        else
        {
            u8 spriteId = gTasks[taskId].tBrendanSpriteId;

            gSprites[spriteId].x = 180;
            gSprites[spriteId].y = 60;
            gSprites[spriteId].invisible = FALSE;
            gSprites[spriteId].oam.objMode = ST_OAM_OBJ_BLEND;
            gTasks[taskId].tPlayerSpriteId = spriteId;
            gTasks[taskId].tPlayerGender = MALE;
            NewGameBirchSpeech_StartFadeInTarget1OutTarget2(taskId, 2);
            NewGameBirchSpeech_StartFadePlatformOut(taskId, 1);
            gTasks[taskId].func = Task_NewGameBirchSpeech_WaitForPlayerFadeIn;
        }
    }
}

static void Task_NewGameBirchSpeech_WaitForPlayerFadeIn(u8 taskId)
{
    if (gTasks[taskId].tIsDoneFadingSprites)
    {
        gSprites[gTasks[taskId].tPlayerSpriteId].oam.objMode = ST_OAM_OBJ_NORMAL;
        gTasks[taskId].func = Task_NewGameBirchSpeech_BoyOrGirl;
    }
}

//------------------------------------------------------------------------------
// Character builder from Gangster Outbreak (replaces "Are you a boy or a girl?")
//------------------------------------------------------------------------------
enum
{
    BUILDER_ROW_HEAD,
    BUILDER_ROW_OUTFIT,
    BUILDER_ROW_HAIR,
    BUILDER_ROW_SKIN,
    BUILDER_ROW_HAT,
    BUILDER_ROW_TOP,
    BUILDER_ROW_BOTTOM,
    BUILDER_ROW_RANDOM,
    BUILDER_ROW_DONE,
    BUILDER_ROW_COUNT,
};

#define BUILDER_PAL_TAG      0x7A10
#define BUILDER_ROW_HEIGHT   9
#define BUILDER_ROWS_Y       13  // below the title
#define BUILDER_TURN_FRAMES  72
#define BUILDER_PIC_X        198
#define BUILDER_WALKER_X     142
#define BUILDER_Y            60

struct CharacterBuilder
{
    struct PlayerLook look;
    u8 cursor;
    u8 windowId;
    u8 spriteId;
    u8 facing;
    u16 timer;
    u16 pal[16];
    struct SpriteFrameImage images[1];
    struct SpriteTemplate spriteTemplate;
    u8 gfx[18 * 2 * 4 * TILE_SIZE_4BPP] ALIGNED(4);
};

static EWRAM_DATA struct CharacterBuilder *sBuilder = NULL;

static const struct WindowTemplate sBuilderWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = 13,
    .height = 12,
    .paletteNum = 15,
    .baseBlock = 0x120, // after the dialogue frame tiles, ends before BG0's tilemap
};

static const u8 *const sBuilderRowLabels[BUILDER_ROW_COUNT] =
{
    [BUILDER_ROW_HEAD]   = COMPOUND_STRING("HEAD"),
    [BUILDER_ROW_OUTFIT] = COMPOUND_STRING("OUTFIT"),
    [BUILDER_ROW_HAIR]   = COMPOUND_STRING("HAIR"),
    [BUILDER_ROW_SKIN]   = COMPOUND_STRING("SKIN"),
    [BUILDER_ROW_HAT]    = COMPOUND_STRING("HAT"),
    [BUILDER_ROW_TOP]    = COMPOUND_STRING("TOP"),
    [BUILDER_ROW_BOTTOM] = COMPOUND_STRING("BOTTOM"),
    [BUILDER_ROW_RANDOM] = COMPOUND_STRING("RANDOM"),
    [BUILDER_ROW_DONE]   = COMPOUND_STRING("DONE"),
};

static const u8 *const sBuilderRowLabels_DE[BUILDER_ROW_COUNT] =
{
    [BUILDER_ROW_HEAD]   = COMPOUND_STRING("KOPF"),
    [BUILDER_ROW_OUTFIT] = COMPOUND_STRING("OUTFIT"),
    [BUILDER_ROW_HAIR]   = COMPOUND_STRING("HAARE"),
    [BUILDER_ROW_SKIN]   = COMPOUND_STRING("HAUT"),
    [BUILDER_ROW_HAT]    = COMPOUND_STRING("MÜTZE"),
    [BUILDER_ROW_TOP]    = COMPOUND_STRING("SHIRT"),
    [BUILDER_ROW_BOTTOM] = COMPOUND_STRING("HOSE"),
    [BUILDER_ROW_RANDOM] = COMPOUND_STRING("ZUFALL"),
    [BUILDER_ROW_DONE]   = COMPOUND_STRING("FERTIG"),
};

static const struct OamData sOam_BuilderPreview =
{
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .shape = SPRITE_SHAPE(16x32),
    .size = SPRITE_SIZE(16x32),
    .priority = 0,
};

// Frame order of the walking sheets: 0 S, 1 N, 2 W, 3-4 S steps, 5-6 N steps, 7-8 W steps
static const union AnimCmd sAnim_BuilderSouth[] = {ANIMCMD_FRAME(3, 10), ANIMCMD_FRAME(0, 10), ANIMCMD_FRAME(4, 10), ANIMCMD_FRAME(0, 10), ANIMCMD_JUMP(0)};
static const union AnimCmd sAnim_BuilderWest[]  = {ANIMCMD_FRAME(7, 10), ANIMCMD_FRAME(2, 10), ANIMCMD_FRAME(8, 10), ANIMCMD_FRAME(2, 10), ANIMCMD_JUMP(0)};
static const union AnimCmd sAnim_BuilderNorth[] = {ANIMCMD_FRAME(5, 10), ANIMCMD_FRAME(1, 10), ANIMCMD_FRAME(6, 10), ANIMCMD_FRAME(1, 10), ANIMCMD_JUMP(0)};
static const union AnimCmd *const sAnims_BuilderPreview[] = {sAnim_BuilderSouth, sAnim_BuilderWest, sAnim_BuilderNorth, sAnim_BuilderWest};

static u32 Builder_GetValueCount(u32 row)
{
    switch (row)
    {
    case BUILDER_ROW_HEAD:
    case BUILDER_ROW_OUTFIT:
        return PLAYER_PART_COUNT;
    case BUILDER_ROW_RANDOM:
    case BUILDER_ROW_DONE:
        return 0;
    default:
        return PlayerCustom_GetColorPresetCount(row - BUILDER_ROW_HAIR);
    }
}

static u8 *Builder_GetValuePtr(u32 row)
{
    if (row == BUILDER_ROW_HEAD)
        return &sBuilder->look.head;
    if (row == BUILDER_ROW_OUTFIT)
        return &sBuilder->look.outfit;
    return &sBuilder->look.colors[row - BUILDER_ROW_HAIR];
}

static const u8 *Builder_GetValueName(u32 row)
{
    u8 value = *Builder_GetValuePtr(row);
    if (row == BUILDER_ROW_HEAD || row == BUILDER_ROW_OUTFIT)
        return PlayerCustom_GetPartName(value);
    return PlayerCustom_GetColorPresetName(row - BUILDER_ROW_HAIR, value);
}

static void Builder_DrawRows(void)
{
    static const u8 sColors[3] = {TEXT_COLOR_TRANSPARENT, 2, 3};
    const u8 *title = TM_TEXT(COMPOUND_STRING("YOUR LOOK"), COMPOUND_STRING("DEIN AUSSEHEN"));
    u8 *str;
    u32 row;

    FillWindowPixelBuffer(sBuilder->windowId, PIXEL_FILL(1));
    AddTextPrinterParameterized3(sBuilder->windowId, FONT_SMALL, (13 * 8 - GetStringWidth(FONT_SMALL, title, 0)) / 2, 0,
                                 sColors, TEXT_SKIP_DRAW, title);
    FillWindowPixelRect(sBuilder->windowId, PIXEL_FILL(3), 4, 11, 13 * 8 - 8, 1);
    for (row = 0; row < BUILDER_ROW_COUNT; row++)
    {
        u32 y = BUILDER_ROWS_Y + row * BUILDER_ROW_HEIGHT;
        if (row == sBuilder->cursor)
            AddTextPrinterParameterized3(sBuilder->windowId, FONT_SMALL, 0, y, sColors, TEXT_SKIP_DRAW, COMPOUND_STRING("{RIGHT_ARROW}"));
        AddTextPrinterParameterized3(sBuilder->windowId, FONT_SMALL, 8, y, sColors, TEXT_SKIP_DRAW, TM_TEXT(sBuilderRowLabels[row], sBuilderRowLabels_DE[row]));
        if (Builder_GetValueCount(row) != 0)
        {
            str = StringCopy(gStringVar4, COMPOUND_STRING("{LEFT_ARROW}"));
            str = StringCopy(str, Builder_GetValueName(row));
            StringCopy(str, COMPOUND_STRING("{RIGHT_ARROW}"));
            AddTextPrinterParameterized3(sBuilder->windowId, FONT_SMALL_NARROW, 44, y, sColors, TEXT_SKIP_DRAW, gStringVar4);
        }
    }
    CopyWindowToVram(sBuilder->windowId, COPYWIN_GFX);
}

static void Builder_SetFacing(u32 facing)
{
    struct Sprite *sprite = &gSprites[sBuilder->spriteId];

    sBuilder->facing = facing;
    StartSpriteAnim(sprite, facing);
    // OAM matrix: 0x80 = 2x zoom, negative = mirrored (east is the mirrored west animation)
    SetOamMatrix(sprite->oam.matrixNum, facing == 3 ? -0x80 : 0x80, 0, 0, 0x80);
}

// the trainer picture next to the walking preview shows the same look
static void Builder_RefreshPlayerPic(u8 taskId)
{
    u8 spriteId;

    PlayerCustom_SetLook(&sBuilder->look);
    Tourmaline_DestroyPlayerPic(gTasks[taskId].tPlayerSpriteId);
    spriteId = Tourmaline_CreatePlayerPic(BUILDER_PIC_X, BUILDER_Y);
    gTasks[taskId].tPlayerSpriteId = spriteId;
    gTasks[taskId].tBrendanSpriteId = spriteId;
    gTasks[taskId].tMaySpriteId = spriteId;
}

static void Builder_UpdatePreview(u8 taskId)
{
    PlayerCustom_BuildPreview(&sBuilder->look, sBuilder->gfx, sBuilder->pal);
    LoadPalette(sBuilder->pal, OBJ_PLTT_ID(IndexOfSpritePaletteTag(BUILDER_PAL_TAG)), PLTT_SIZE_4BPP);
    StartSpriteAnim(&gSprites[sBuilder->spriteId], sBuilder->facing); // restart so the new frames are copied
    Builder_RefreshPlayerPic(taskId);
}

// a new look: one character for head and outfit (those fit together best), and each colour
// is either the original one or a new one
static void Builder_Randomize(void)
{
    u32 row;

    *Builder_GetValuePtr(BUILDER_ROW_HEAD) = Random() % Builder_GetValueCount(BUILDER_ROW_HEAD);
    *Builder_GetValuePtr(BUILDER_ROW_OUTFIT) = *Builder_GetValuePtr(BUILDER_ROW_HEAD);
    for (row = BUILDER_ROW_OUTFIT + 1; row < BUILDER_ROW_RANDOM; row++)
        *Builder_GetValuePtr(row) = (Random() & 1) ? 0 : Random() % Builder_GetValueCount(row);
}

// the walking preview turns around slowly
static void Builder_Turn(void)
{
    if (++sBuilder->timer >= BUILDER_TURN_FRAMES)
    {
        sBuilder->timer = 0;
        Builder_SetFacing((sBuilder->facing + 1) % 4);
    }
}

static void Builder_OpenPanel(void)
{
    sBuilder->windowId = AddWindow(&sBuilderWindowTemplate);
    DrawMainMenuWindowBorder(&sBuilderWindowTemplate, 0xF3);
    PutWindowTilemap(sBuilder->windowId);
    Builder_DrawRows();
    CopyWindowToVram(sBuilder->windowId, COPYWIN_FULL);
}

static void Builder_ClosePanel(void)
{
    NewGameBirchSpeech_ClearGenderWindow(sBuilder->windowId, TRUE);
    RemoveWindow(sBuilder->windowId);
}

static void Builder_Start(u8 taskId)
{
    struct SpritePalette palette;

    sBuilder = AllocZeroed(sizeof(*sBuilder));
    PlayerCustom_GetLook(&sBuilder->look);
    PlayerCustom_BuildPreview(&sBuilder->look, sBuilder->gfx, sBuilder->pal);

    Builder_OpenPanel();

    palette.data = sBuilder->pal;
    palette.tag = BUILDER_PAL_TAG;
    LoadSpritePalette(&palette);
    sBuilder->images[0].data = sBuilder->gfx;
    sBuilder->images[0].size = 2 * 4 * TILE_SIZE_4BPP;
    sBuilder->images[0].relativeFrames = TRUE;
    sBuilder->spriteTemplate.tileTag = TAG_NONE;
    sBuilder->spriteTemplate.paletteTag = BUILDER_PAL_TAG;
    sBuilder->spriteTemplate.oam = &sOam_BuilderPreview;
    sBuilder->spriteTemplate.anims = sAnims_BuilderPreview;
    sBuilder->spriteTemplate.images = sBuilder->images;
    sBuilder->spriteTemplate.affineAnims = gDummySpriteAffineAnimTable;
    sBuilder->spriteTemplate.callback = SpriteCallbackDummy;
    sBuilder->spriteId = CreateSprite(&sBuilder->spriteTemplate, BUILDER_WALKER_X, BUILDER_Y, 0);
    Builder_SetFacing(0);
    gSprites[gTasks[taskId].tPlayerSpriteId].x = BUILDER_PIC_X;
}

static void Builder_Destroy(void)
{
    struct Sprite *sprite = &gSprites[sBuilder->spriteId];

    FreeOamMatrix(sprite->oam.matrixNum);
    DestroySprite(sprite);
    FreeSpritePaletteByTag(BUILDER_PAL_TAG);
    TRY_FREE_AND_SET_NULL(sBuilder);
}

static void Task_NewGameBirchSpeech_Builder(u8 taskId)
{
    u32 row = sBuilder->cursor;
    u32 count = Builder_GetValueCount(row);
    u8 *value;

    RunTextPrinters(); // PROF. ZEDER may still be talking
    Builder_Turn();

    if (JOY_NEW(DPAD_UP))
    {
        sBuilder->cursor = (row == 0) ? BUILDER_ROW_COUNT - 1 : row - 1;
        PlaySE(SE_TM_CURSOR);
        Builder_DrawRows();
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        sBuilder->cursor = (row + 1) % BUILDER_ROW_COUNT;
        PlaySE(SE_TM_CURSOR);
        Builder_DrawRows();
    }
    else if (row == BUILDER_ROW_RANDOM && JOY_NEW(A_BUTTON | DPAD_LEFT | DPAD_RIGHT))
    {
        Builder_Randomize();
        PlaySE(SE_BALL_OPEN);
        Builder_DrawRows();
        Builder_UpdatePreview(taskId);
    }
    else if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT) && count != 0)
    {
        value = Builder_GetValuePtr(row);
        if (JOY_NEW(DPAD_RIGHT))
            *value = (*value + 1) % count;
        else
            *value = (*value == 0) ? count - 1 : *value - 1;
        PlaySE(SE_TM_CURSOR);
        Builder_DrawRows();
        Builder_UpdatePreview(taskId);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (row != BUILDER_ROW_DONE)
        {
            sBuilder->cursor = BUILDER_ROW_DONE;
            Builder_DrawRows();
            return;
        }
        PlayerCustom_SetLook(&sBuilder->look); // also sets the player's gender from the chosen head
        Builder_ClosePanel();
        Tourmaline_ShowNameBox();
        NewGameBirchSpeech_ClearWindow(0);
        StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_LookOk, gText_Birch_LookOk_DE));
        AddTextPrinterForMessage(TRUE);
        gTasks[taskId].func = Task_Tourmaline_BuilderAskLook;
    }
}

// Tourmaline: "Do you want to look like this?" - No goes back to the builder
static void Task_Tourmaline_BuilderAskLook(u8 taskId)
{
    Builder_Turn();
    if (!RunTextPrintersAndIsPrinter0Active())
    {
        struct WindowTemplate template = CreateWindowTemplate(0, 3, 2, 5, 4, 15, 0xDF);
        CreateYesNoMenuWithText(&template, 0xF3, 2, 0, TM_TEXT(gText_YesNo, sText_YesNo_DE));
        gTasks[taskId].func = Task_Tourmaline_BuilderLookYesNo;
    }
}

static void Task_Tourmaline_BuilderLookYesNo(u8 taskId)
{
    Builder_Turn();
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0:
        PlaySE(SE_SELECT);
        Builder_Destroy();
        gSprites[gTasks[taskId].tPlayerSpriteId].x = 180;
        PlayBGM(MUS_TOURMALINE_PROF);
        gTasks[taskId].func = Task_NewGameBirchSpeech_WhatsYourName;
        break;
    case MENU_B_PRESSED:
    case 1:
        PlaySE(SE_SELECT);
        Tourmaline_HideNameBox();
        NewGameBirchSpeech_ClearWindow(0);
        StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_LookAgain, gText_Birch_LookAgain_DE));
        AddTextPrinterForMessage(TRUE);
        Builder_OpenPanel();
        gTasks[taskId].func = Task_NewGameBirchSpeech_Builder;
        break;
    }
}

static void Task_NewGameBirchSpeech_BoyOrGirl(u8 taskId)
{
    NewGameBirchSpeech_ClearWindow(0);
    StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_BoyOrGirl, gText_Birch_BoyOrGirl_DE));
    AddTextPrinterForMessage(TRUE);
    gTasks[taskId].func = Task_NewGameBirchSpeech_WaitToShowGenderMenu;
}

static void Task_NewGameBirchSpeech_WaitToShowGenderMenu(u8 taskId)
{
    if (!RunTextPrintersAndIsPrinter0Active())
    {
        Builder_Start(taskId);
        PlayBGM(MUS_TM_BUILDER);
        gTasks[taskId].func = Task_NewGameBirchSpeech_Builder;
    }
}




static void Task_NewGameBirchSpeech_WhatsYourName(u8 taskId)
{
    NewGameBirchSpeech_ClearWindow(0);
    StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_WhatsYourName, gText_Birch_WhatsYourName_DE));
    AddTextPrinterForMessage(TRUE);
    gTasks[taskId].func = Task_NewGameBirchSpeech_WaitForWhatsYourNameToPrint;
}

static void Task_NewGameBirchSpeech_WaitForWhatsYourNameToPrint(u8 taskId)
{
    if (!RunTextPrintersAndIsPrinter0Active())
        gTasks[taskId].func = Task_NewGameBirchSpeech_WaitPressBeforeNameChoice;
}

static void Task_NewGameBirchSpeech_WaitPressBeforeNameChoice(u8 taskId)
{
    if ((JOY_NEW(A_BUTTON)) || (JOY_NEW(B_BUTTON)))
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_NewGameBirchSpeech_StartNamingScreen;
    }
}

static void Task_NewGameBirchSpeech_StartNamingScreen(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        FreeAllWindowBuffers();
        sNameBoxWindowId = WINDOW_NONE;
        FreeAndDestroyMonPicSprite(gTasks[taskId].tLotadSpriteId);
        NewGameBirchSpeech_SetDefaultPlayerName(Random() % NUM_PRESET_NAMES);
        DestroyTask(taskId);
        DoNamingScreen(NAMING_SCREEN_PLAYER, gSaveBlock2Ptr->playerName, gSaveBlock2Ptr->playerGender, 0, 0, CB2_NewGameBirchSpeech_ReturnFromNamingScreen);
    }
}

static void Task_NewGameBirchSpeech_SoItsPlayerName(u8 taskId)
{
    NewGameBirchSpeech_ClearWindow(0);
    StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_SoItsPlayer, gText_Birch_SoItsPlayer_DE));
    AddTextPrinterForMessage(TRUE);
    gTasks[taskId].func = Task_NewGameBirchSpeech_CreateNameYesNo;
}

static void Task_NewGameBirchSpeech_CreateNameYesNo(u8 taskId)
{
    if (!RunTextPrintersAndIsPrinter0Active())
    {
        {
            struct WindowTemplate template = CreateWindowTemplate(0, 3, 2, 5, 4, 15, 0xDF);
            CreateYesNoMenuWithText(&template, 0xF3, 2, 0, TM_TEXT(gText_YesNo, sText_YesNo_DE));
        }
        gTasks[taskId].func = Task_NewGameBirchSpeech_ProcessNameYesNoMenu;
    }
}

static void Task_NewGameBirchSpeech_ProcessNameYesNoMenu(u8 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0:
        PlaySE(SE_SELECT);
        gSprites[gTasks[taskId].tPlayerSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;
        NewGameBirchSpeech_StartFadeOutTarget1InTarget2(taskId, 2);
        NewGameBirchSpeech_StartFadePlatformIn(taskId, 1);
        gTasks[taskId].func = Task_NewGameBirchSpeech_SlidePlatformAway2;
        break;
    case MENU_B_PRESSED:
    case 1:
        PlaySE(SE_SELECT);
        gTasks[taskId].func = Task_NewGameBirchSpeech_BoyOrGirl;
    }
}

static void Task_NewGameBirchSpeech_SlidePlatformAway2(u8 taskId)
{
    if (gTasks[taskId].tBG1HOFS)
    {
        gTasks[taskId].tBG1HOFS += 2;
        SetGpuReg(REG_OFFSET_BG1HOFS, gTasks[taskId].tBG1HOFS);
    }
    else
    {
        gTasks[taskId].func = Task_NewGameBirchSpeech_ReshowBirchLotad;
    }
}

static void Task_NewGameBirchSpeech_ReshowBirchLotad(u8 taskId)
{
    u8 spriteId;

    if (gTasks[taskId].tIsDoneFadingSprites)
    {
        gSprites[gTasks[taskId].tBrendanSpriteId].invisible = TRUE;
        gSprites[gTasks[taskId].tMaySpriteId].invisible = TRUE;
        spriteId = gTasks[taskId].tBirchSpriteId;
        gSprites[spriteId].x = 136;
        gSprites[spriteId].y = 60;
        gSprites[spriteId].invisible = FALSE;
        gSprites[spriteId].oam.objMode = ST_OAM_OBJ_BLEND;
        spriteId = gTasks[taskId].tLotadSpriteId;
        gSprites[spriteId].x = 108;
        gSprites[spriteId].y = 72;
        gSprites[spriteId].invisible = FALSE;
        gSprites[spriteId].oam.objMode = ST_OAM_OBJ_BLEND;
        NewGameBirchSpeech_StartFadeInTarget1OutTarget2(taskId, 2);
        NewGameBirchSpeech_StartFadePlatformOut(taskId, 1);
        NewGameBirchSpeech_ClearWindow(0);
        StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_YourePlayer, gText_Birch_YourePlayer_DE));
        AddTextPrinterForMessage(TRUE);
        gTasks[taskId].func = Task_NewGameBirchSpeech_WaitForSpriteFadeInAndTextPrinter;
    }
}

// ---------------------------------------------------------------- Tourmaline: difficulty

static EWRAM_DATA u8 sDifficultyWindowId = 0;

static const struct WindowTemplate sDifficultyWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 3,
    .tilemapTop = 2,
    .width = 8,
    .height = 6,
    .paletteNum = 15,
    .baseBlock = 0x120, // the language and builder windows are gone by now
};

static const u8 sText_AskDifficulty_EN[] = _("One more thing, {PLAYER}{KUN}.\pHow tough should your journey be?$");
static const u8 sText_AskDifficulty_DE[] = _("Noch etwas, {PLAYER}{KUN}.\pWie schwer soll deine Reise sein?$");
static const u8 sText_DifficultyItems[] = _("NORMAL\nHARD\nEXTREME");

static const u8 sText_DescNormal_EN[] = _("NORMAL\nThe classic journey.\pLevel caps hold your team back\nuntil the next milestone.\pIs that your choice?$");
static const u8 sText_DescNormal_DE[] = _("NORMAL\nDie klassische Reise.\pLevel-Caps bremsen dein Team\nbis zum nächsten Meilenstein.\pBist du sicher?$");
static const u8 sText_DescHard_EN[]   = _("HARD\nFoes match your level, and there\lis no BAG in trainer battles.\pWeather moves and weather\nabilities are banned for you.\pIs that your choice?$");
static const u8 sText_DescHard_DE[]   = _("HARD\nGegner haben dein Level, und\lgegen Trainer gibt es keinen BEUTEL.\pWetter-Attacken und Wetter-\nFähigkeiten sind für dich tabu.\pBist du sicher?$");
static const u8 sText_DescExtreme_EN[] = _("EXTREME\nAll HARD rules, and foes are\lalways one level above you.\pStat-boosting moves like\nSWORDS DANCE are banned too.\pIs that your choice?$");
static const u8 sText_DescExtreme_DE[] = _("EXTREME\nAlle HARD-Regeln, und Gegner\lsind immer ein Level höher.\pAuch Attacken wie SCHWERTTANZ,\ndie Werte steigern, sind tabu.\pBist du sicher?$");

static void Task_Tourmaline_AskDifficulty(u8 taskId);
static void Task_Tourmaline_ShowDifficultyMenu(u8 taskId);
static void Task_Tourmaline_DifficultyMenu(u8 taskId);
static void Task_Tourmaline_DifficultyYesNo(u8 taskId);
static void Task_Tourmaline_ProcessDifficultyYesNo(u8 taskId);
static void Task_Tourmaline_DifficultyDone(u8 taskId);

static void Task_Tourmaline_AskDifficulty(u8 taskId)
{
    NewGameBirchSpeech_ClearWindow(0);
    StringExpandPlaceholders(gStringVar4, TM_TEXT(sText_AskDifficulty_EN, sText_AskDifficulty_DE));
    AddTextPrinterForMessage(TRUE);
    gTasks[taskId].func = Task_Tourmaline_ShowDifficultyMenu;
}

static void Task_Tourmaline_ShowDifficultyMenu(u8 taskId)
{
    if (RunTextPrintersAndIsPrinter0Active())
        return;

    sDifficultyWindowId = AddWindow(&sDifficultyWindowTemplate);
    DrawMainMenuWindowBorder(&sDifficultyWindowTemplate, 0xF3);
    FillWindowPixelBuffer(sDifficultyWindowId, PIXEL_FILL(1));
    PutWindowTilemap(sDifficultyWindowId);
    AddTextPrinterParameterized(sDifficultyWindowId, FONT_NORMAL, sText_DifficultyItems, 8, 1, 0, NULL);
    InitMenuInUpperLeftCornerNormal(sDifficultyWindowId, 3, gSaveBlock2Ptr->tourmalineDifficulty);
    CopyWindowToVram(sDifficultyWindowId, COPYWIN_FULL);
    gTasks[taskId].func = Task_Tourmaline_DifficultyMenu;
}

static void Task_Tourmaline_DifficultyMenu(u8 taskId)
{
    s8 choice = Menu_ProcessInputNoWrap();
    const u8 *desc;

    if (choice < 0 || choice > TM_DIFFICULTY_EXTREME)
        return;

    gSaveBlock2Ptr->tourmalineDifficulty = choice;
    NewGameBirchSpeech_ClearGenderWindow(sDifficultyWindowId, TRUE);
    RemoveWindow(sDifficultyWindowId);

    if (choice == TM_DIFFICULTY_EXTREME)
        desc = TM_TEXT(sText_DescExtreme_EN, sText_DescExtreme_DE);
    else if (choice == TM_DIFFICULTY_HARD)
        desc = TM_TEXT(sText_DescHard_EN, sText_DescHard_DE);
    else
        desc = TM_TEXT(sText_DescNormal_EN, sText_DescNormal_DE);
    NewGameBirchSpeech_ClearWindow(0);
    StringExpandPlaceholders(gStringVar4, desc);
    AddTextPrinterForMessage(TRUE);
    gTasks[taskId].func = Task_Tourmaline_DifficultyYesNo;
}

static void Task_Tourmaline_DifficultyYesNo(u8 taskId)
{
    if (RunTextPrintersAndIsPrinter0Active())
        return;

    {
        struct WindowTemplate template = CreateWindowTemplate(0, 3, 2, 5, 4, 15, 0xDF);
        CreateYesNoMenuWithText(&template, 0xF3, 2, 0, TM_TEXT(gText_YesNo, sText_YesNo_DE));
    }
    gTasks[taskId].func = Task_Tourmaline_ProcessDifficultyYesNo;
}

static void Task_Tourmaline_ProcessDifficultyYesNo(u8 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0:
        PlaySE(SE_SELECT);
        gTasks[taskId].func = Task_Tourmaline_DifficultyDone;
        break;
    case MENU_B_PRESSED:
    case 1:
        PlaySE(SE_SELECT);
        gTasks[taskId].func = Task_Tourmaline_AskDifficulty;
        break;
    }
}

static void Task_Tourmaline_DifficultyDone(u8 taskId)
{
    gSprites[gTasks[taskId].tBirchSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;
    gSprites[gTasks[taskId].tLotadSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;
    NewGameBirchSpeech_StartFadeOutTarget1InTarget2(taskId, 2);
    NewGameBirchSpeech_StartFadePlatformIn(taskId, 1);
    gTasks[taskId].tTimer = 64;
    gTasks[taskId].func = Task_NewGameBirchSpeech_AreYouReady;
}

static void Task_NewGameBirchSpeech_WaitForSpriteFadeInAndTextPrinter(u8 taskId)
{
    if (gTasks[taskId].tIsDoneFadingSprites)
    {
        gSprites[gTasks[taskId].tBirchSpriteId].oam.objMode = ST_OAM_OBJ_NORMAL;
        gSprites[gTasks[taskId].tLotadSpriteId].oam.objMode = ST_OAM_OBJ_NORMAL;
        if (!RunTextPrintersAndIsPrinter0Active())
            gTasks[taskId].func = Task_Tourmaline_AskDifficulty; // Tourmaline: the fade follows
    }
}

static void Task_NewGameBirchSpeech_AreYouReady(u8 taskId)
{
    u8 spriteId;

    if (gTasks[taskId].tIsDoneFadingSprites)
    {
        gSprites[gTasks[taskId].tBirchSpriteId].invisible = TRUE;
        gSprites[gTasks[taskId].tLotadSpriteId].invisible = TRUE;
        if (gTasks[taskId].tTimer)
        {
            gTasks[taskId].tTimer--;
            return;
        }
        if (gSaveBlock2Ptr->playerGender != MALE)
            spriteId = gTasks[taskId].tMaySpriteId;
        else
            spriteId = gTasks[taskId].tBrendanSpriteId;
        gSprites[spriteId].x = 120;
        gSprites[spriteId].y = 60;
        gSprites[spriteId].invisible = FALSE;
        gSprites[spriteId].oam.objMode = ST_OAM_OBJ_BLEND;
        gTasks[taskId].tPlayerSpriteId = spriteId;
        NewGameBirchSpeech_StartFadeInTarget1OutTarget2(taskId, 2);
        NewGameBirchSpeech_StartFadePlatformOut(taskId, 1);
        NewGameBirchSpeech_ClearWindow(0);
        StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_AreYouReady, gText_Birch_AreYouReady_DE));
        AddTextPrinterForMessage(TRUE);
        gTasks[taskId].func = Task_NewGameBirchSpeech_ShrinkPlayer;
    }
}

static void Task_NewGameBirchSpeech_ShrinkPlayer(u8 taskId)
{
    u8 spriteId;

    if (gTasks[taskId].tIsDoneFadingSprites)
    {
        gSprites[gTasks[taskId].tPlayerSpriteId].oam.objMode = ST_OAM_OBJ_NORMAL;
        if (!RunTextPrintersAndIsPrinter0Active())
        {
            Tourmaline_HideNameBox();
            spriteId = gTasks[taskId].tPlayerSpriteId;
            gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_NORMAL;
            gSprites[spriteId].affineAnims = sSpriteAffineAnimTable_PlayerShrink;
            InitSpriteAffineAnim(&gSprites[spriteId]);
            StartSpriteAffineAnim(&gSprites[spriteId], 0);
            gSprites[spriteId].callback = SpriteCB_MovePlayerDownWhileShrinking;
            BeginNormalPaletteFade(PALETTES_BG, 0, 0, 16, RGB_BLACK);
            FadeOutBGM(4);
            gTasks[taskId].func = Task_NewGameBirchSpeech_WaitForPlayerShrink;
        }
    }
}

static void Task_NewGameBirchSpeech_WaitForPlayerShrink(u8 taskId)
{
    u8 spriteId = gTasks[taskId].tPlayerSpriteId;

    if (gSprites[spriteId].affineAnimEnded)
        gTasks[taskId].func = Task_NewGameBirchSpeech_FadePlayerToWhite;
}

static void Task_NewGameBirchSpeech_FadePlayerToWhite(u8 taskId)
{
    u8 spriteId;

    if (!gPaletteFade.active)
    {
        spriteId = gTasks[taskId].tPlayerSpriteId;
        gSprites[spriteId].callback = SpriteCB_Null;
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        BeginNormalPaletteFade(PALETTES_OBJECTS, 0, 0, 16, RGB_WHITEALPHA);
        gTasks[taskId].func = Task_NewGameBirchSpeech_Cleanup;
    }
}

static void Task_NewGameBirchSpeech_Cleanup(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        FreeAllWindowBuffers();
        FreeAndDestroyMonPicSprite(gTasks[taskId].tLotadSpriteId);
        ResetAllPicSprites();
        SetMainCallback2(CB2_Tourmaline_Nightmare); // then CB2_NewGame
        DestroyTask(taskId);
    }
}

static void CB2_NewGameBirchSpeech_ReturnFromNamingScreen(void)
{
    u8 taskId;
    u8 spriteId;

    ResetBgsAndClearDma3BusyFlags(0);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    InitBgsFromTemplates(0, sMainMenuBgTemplates, ARRAY_COUNT(sMainMenuBgTemplates));
    InitBgFromTemplate(&sBirchBgTemplate);
    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_BG2CNT, 0);
    SetGpuReg(REG_OFFSET_BG1CNT, 0);
    SetGpuReg(REG_OFFSET_BG0CNT, 0);
    SetGpuReg(REG_OFFSET_BG2HOFS, 0);
    SetGpuReg(REG_OFFSET_BG2VOFS, 0);
    SetGpuReg(REG_OFFSET_BG1HOFS, 0);
    SetGpuReg(REG_OFFSET_BG1VOFS, 0);
    SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    DmaFill16(3, 0, VRAM, VRAM_SIZE);
    DmaFill32(3, 0, OAM, OAM_SIZE);
    DmaFill16(3, 0, PLTT, PLTT_SIZE);
    ResetPaletteFade();
    Tourmaline_LoadBirchScene(MOOD_NIGHT, 0);
    ResetTasks();
    taskId = CreateTask(Task_NewGameBirchSpeech_ReturnFromNamingScreenShowTextbox, 0);
    gTasks[taskId].tTimer = 5;
    gTasks[taskId].tBG1HOFS = -60;
    ScanlineEffect_Stop();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetAllPicSprites();
    AddBirchSpeechObjects(taskId);
    if (gSaveBlock2Ptr->playerGender != MALE)
    {
        gTasks[taskId].tPlayerGender = FEMALE;
        spriteId = gTasks[taskId].tMaySpriteId;
    }
    else
    {
        gTasks[taskId].tPlayerGender = MALE;
        spriteId = gTasks[taskId].tBrendanSpriteId;
    }
    gSprites[spriteId].x = 180;
    gSprites[spriteId].y = 60;
    gSprites[spriteId].invisible = FALSE;
    gTasks[taskId].tPlayerSpriteId = spriteId;
    SetGpuReg(REG_OFFSET_BG1HOFS, -60);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    SetGpuReg(REG_OFFSET_WIN0H, 0);
    SetGpuReg(REG_OFFSET_WIN0V, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    Tourmaline_ShowBirchScene();
    IntrEnable(INTR_FLAG_VBLANK);
    SetVBlankCallback(VBlankCB_MainMenu);
    SetMainCallback2(CB2_MainMenu);
    InitWindows(sNewGameBirchSpeechTextWindows);
    sNameBoxWindowId = WINDOW_NONE;
    LoadMainMenuWindowFrameTiles(0, 0xF3);
    LoadMessageBoxGfx(0, BIRCH_DLG_BASE_TILE_NUM, BG_PLTT_ID(15));
    PutWindowTilemap(0);
    CopyWindowToVram(0, COPYWIN_FULL);
}

static void SpriteCB_Null(struct Sprite *sprite)
{
}

static void SpriteCB_MovePlayerDownWhileShrinking(struct Sprite *sprite)
{
    u32 y;

    y = (sprite->y << 16) + sprite->data[0] + 0xC000;
    sprite->y = y >> 16;
    sprite->data[0] = y;
}

static u8 NewGameBirchSpeech_CreateLotadSprite(u8 x, u8 y)
{
    return CreateMonPicSprite_Affine(PROF_SCENE_MON, FALSE, 0, MON_PIC_AFFINE_FRONT, x, y, 14, TAG_NONE);
}

static u8 Tourmaline_CreatePlayerPic(s16 x, s16 y)
{
    u8 spriteId;

    if (!PlayerCustom_IsEnabled())
    {
        struct PlayerLook look = {.head = PLAYER_PART_BRENDAN, .outfit = PLAYER_PART_BRENDAN};
        PlayerCustom_SetLook(&look);
    }
    PlayerCustom_EnsureComposed();
    spriteId = CreateTrainerSprite(TRAINER_PIC_PLAYER_CUSTOM, x, y, 0, NULL);
    gSprites[spriteId].callback = SpriteCB_Null;
    gSprites[spriteId].oam.priority = 0;
    return spriteId;
}

static void Tourmaline_DestroyPlayerPic(u8 spriteId)
{
    u16 tag = GetTrainerPicTag(TRAINER_PIC_PLAYER_CUSTOM, TRUE);

    DestroySprite(&gSprites[spriteId]);
    FreeSpriteTilesByTag(tag);
    FreeSpritePaletteByTag(tag);
}

static void AddBirchSpeechObjects(u8 taskId)
{
    u8 birchSpriteId;
    u8 lotadSpriteId;
    u8 brendanSpriteId;
    u8 maySpriteId;

    birchSpriteId = AddNewGameBirchObject(0x88, 0x3C, 1);
    gSprites[birchSpriteId].callback = SpriteCB_Null;
    gSprites[birchSpriteId].oam.priority = 0;
    gSprites[birchSpriteId].invisible = TRUE;
    gTasks[taskId].tBirchSpriteId = birchSpriteId;
    lotadSpriteId = NewGameBirchSpeech_CreateLotadSprite(100, 0x4B);
    gSprites[lotadSpriteId].callback = SpriteCB_Null;
    gSprites[lotadSpriteId].oam.priority = 0;
    gSprites[lotadSpriteId].invisible = TRUE;
    gTasks[taskId].tLotadSpriteId = lotadSpriteId;
    // Tourmaline: one picture of the player, built from the character builder's look
    brendanSpriteId = maySpriteId = Tourmaline_CreatePlayerPic(120, 60);
    gSprites[brendanSpriteId].invisible = TRUE;
    gTasks[taskId].tBrendanSpriteId = brendanSpriteId;
    gTasks[taskId].tMaySpriteId = maySpriteId;
}

#undef tPlayerSpriteId
#undef tBG1HOFS
#undef tPlayerGender
#undef tBirchSpriteId
#undef tLotadSpriteId
#undef tBrendanSpriteId
#undef tMaySpriteId

#define tMainTask data[0]
#define tAlphaCoeff1 data[1]
#define tAlphaCoeff2 data[2]
#define tDelay data[3]
#define tDelayTimer data[4]

static void Task_NewGameBirchSpeech_FadeOutTarget1InTarget2(u8 taskId)
{
    int alphaCoeff2;

    if (gTasks[taskId].tAlphaCoeff1 == 0)
    {
        gTasks[gTasks[taskId].tMainTask].tIsDoneFadingSprites = TRUE;
        DestroyTask(taskId);
    }
    else if (gTasks[taskId].tDelayTimer)
    {
        gTasks[taskId].tDelayTimer--;
    }
    else
    {
        gTasks[taskId].tDelayTimer = gTasks[taskId].tDelay;
        gTasks[taskId].tAlphaCoeff1--;
        gTasks[taskId].tAlphaCoeff2++;
        alphaCoeff2 = gTasks[taskId].tAlphaCoeff2 << 8;
        SetGpuReg(REG_OFFSET_BLDALPHA, gTasks[taskId].tAlphaCoeff1 + alphaCoeff2);
    }
}

static void NewGameBirchSpeech_StartFadeOutTarget1InTarget2(u8 taskId, u8 delay)
{
    u8 taskId2;

    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT1_OBJ);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(16, 0));
    SetGpuReg(REG_OFFSET_BLDY, 0);
    gTasks[taskId].tIsDoneFadingSprites = 0;
    taskId2 = CreateTask(Task_NewGameBirchSpeech_FadeOutTarget1InTarget2, 0);
    gTasks[taskId2].tMainTask = taskId;
    gTasks[taskId2].tAlphaCoeff1 = 16;
    gTasks[taskId2].tAlphaCoeff2 = 0;
    gTasks[taskId2].tDelay = delay;
    gTasks[taskId2].tDelayTimer = delay;
}

static void Task_NewGameBirchSpeech_FadeInTarget1OutTarget2(u8 taskId)
{
    int alphaCoeff2;

    if (gTasks[taskId].tAlphaCoeff1 == 16)
    {
        gTasks[gTasks[taskId].tMainTask].tIsDoneFadingSprites = TRUE;
        DestroyTask(taskId);
    }
    else if (gTasks[taskId].tDelayTimer)
    {
        gTasks[taskId].tDelayTimer--;
    }
    else
    {
        gTasks[taskId].tDelayTimer = gTasks[taskId].tDelay;
        gTasks[taskId].tAlphaCoeff1++;
        gTasks[taskId].tAlphaCoeff2--;
        alphaCoeff2 = gTasks[taskId].tAlphaCoeff2 << 8;
        SetGpuReg(REG_OFFSET_BLDALPHA, gTasks[taskId].tAlphaCoeff1 + alphaCoeff2);
    }
}

static void NewGameBirchSpeech_StartFadeInTarget1OutTarget2(u8 taskId, u8 delay)
{
    u8 taskId2;

    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT1_OBJ);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(0, 16));
    SetGpuReg(REG_OFFSET_BLDY, 0);
    gTasks[taskId].tIsDoneFadingSprites = 0;
    taskId2 = CreateTask(Task_NewGameBirchSpeech_FadeInTarget1OutTarget2, 0);
    gTasks[taskId2].tMainTask = taskId;
    gTasks[taskId2].tAlphaCoeff1 = 0;
    gTasks[taskId2].tAlphaCoeff2 = 16;
    gTasks[taskId2].tDelay = delay;
    gTasks[taskId2].tDelayTimer = delay;
}

#undef tMainTask
#undef tAlphaCoeff1
#undef tAlphaCoeff2
#undef tDelay
#undef tDelayTimer

#undef tIsDoneFadingSprites

#define tMainTask data[0]
#define tPalIndex data[1]
#define tDelayBefore data[2]
#define tDelay data[3]
#define tDelayTimer data[4]

static void Task_NewGameBirchSpeech_FadePlatformIn(u8 taskId)
{
    if (gTasks[taskId].tDelayBefore)
    {
        gTasks[taskId].tDelayBefore--;
    }
    else if (gTasks[taskId].tPalIndex == 8)
    {
        DestroyTask(taskId);
    }
    else if (gTasks[taskId].tDelayTimer)
    {
        gTasks[taskId].tDelayTimer--;
    }
    else
    {
        gTasks[taskId].tDelayTimer = gTasks[taskId].tDelay;
        gTasks[taskId].tPalIndex++;
        Tourmaline_SetPlatformHidden(gTasks[taskId].tPalIndex);
    }
}

static void NewGameBirchSpeech_StartFadePlatformIn(u8 taskId, u8 delay)
{
    u8 taskId2;

    taskId2 = CreateTask(Task_NewGameBirchSpeech_FadePlatformIn, 0);
    gTasks[taskId2].tMainTask = taskId;
    gTasks[taskId2].tPalIndex = 0;
    gTasks[taskId2].tDelayBefore = 8;
    gTasks[taskId2].tDelay = delay;
    gTasks[taskId2].tDelayTimer = delay;
}

static void Task_NewGameBirchSpeech_FadePlatformOut(u8 taskId)
{
    if (gTasks[taskId].tDelayBefore)
    {
        gTasks[taskId].tDelayBefore--;
    }
    else if (gTasks[taskId].tPalIndex == 0)
    {
        DestroyTask(taskId);
    }
    else if (gTasks[taskId].tDelayTimer)
    {
        gTasks[taskId].tDelayTimer--;
    }
    else
    {
        gTasks[taskId].tDelayTimer = gTasks[taskId].tDelay;
        gTasks[taskId].tPalIndex--;
        Tourmaline_SetPlatformHidden(gTasks[taskId].tPalIndex);
    }
}

static void NewGameBirchSpeech_StartFadePlatformOut(u8 taskId, u8 delay)
{
    u8 taskId2;

    taskId2 = CreateTask(Task_NewGameBirchSpeech_FadePlatformOut, 0);
    gTasks[taskId2].tMainTask = taskId;
    gTasks[taskId2].tPalIndex = 8;
    gTasks[taskId2].tDelayBefore = 8;
    gTasks[taskId2].tDelay = delay;
    gTasks[taskId2].tDelayTimer = delay;
}

#undef tMainTask
#undef tPalIndex
#undef tDelayBefore
#undef tDelay
#undef tDelayTimer



void NewGameBirchSpeech_SetDefaultPlayerName(u8 nameId)
{
    const u8 *name;
    u8 i;

    if (gSaveBlock2Ptr->playerGender == MALE)
        name = sMalePresetNames[nameId];
    else
        name = sFemalePresetNames[nameId];
    for (i = 0; i < PLAYER_NAME_LENGTH; i++)
        gSaveBlock2Ptr->playerName[i] = name[i];
    gSaveBlock2Ptr->playerName[PLAYER_NAME_LENGTH] = EOS;
}

static void LoadMainMenuWindowFrameTiles(u8 bgId, u16 tileOffset)
{
    LoadBgTiles(bgId, GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->tiles, 0x120, tileOffset);
    LoadPalette(GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->pal, BG_PLTT_ID(2), PLTT_SIZE_4BPP);
}

static void DrawMainMenuWindowBorder(const struct WindowTemplate *template, u16 baseTileNum)
{
    u16 r9 = 1 + baseTileNum;
    u16 r10 = 2 + baseTileNum;
    u16 sp18 = 3 + baseTileNum;
    u16 spC = 5 + baseTileNum;
    u16 sp10 = 6 + baseTileNum;
    u16 sp14 = 7 + baseTileNum;
    u16 r6 = 8 + baseTileNum;

    FillBgTilemapBufferRect(template->bg, baseTileNum, template->tilemapLeft - 1, template->tilemapTop - 1, 1, 1, 2);
    FillBgTilemapBufferRect(template->bg, r9, template->tilemapLeft, template->tilemapTop - 1, template->width, 1, 2);
    FillBgTilemapBufferRect(template->bg, r10, template->tilemapLeft + template->width, template->tilemapTop - 1, 1, 1, 2);
    FillBgTilemapBufferRect(template->bg, sp18, template->tilemapLeft - 1, template->tilemapTop, 1, template->height, 2);
    FillBgTilemapBufferRect(template->bg, spC, template->tilemapLeft + template->width, template->tilemapTop, 1, template->height, 2);
    FillBgTilemapBufferRect(template->bg, sp10, template->tilemapLeft - 1, template->tilemapTop + template->height, 1, 1, 2);
    FillBgTilemapBufferRect(template->bg, sp14, template->tilemapLeft, template->tilemapTop + template->height, template->width, 1, 2);
    FillBgTilemapBufferRect(template->bg, r6, template->tilemapLeft + template->width, template->tilemapTop + template->height, 1, 1, 2);
    CopyBgTilemapBufferToVram(template->bg);
}

static void NewGameBirchSpeech_ClearGenderWindowTilemap(u8 bg, u8 x, u8 y, u8 width, u8 height, u8 unused)
{
    FillBgTilemapBufferRect(bg, 0, x + 255, y + 255, width + 2, height + 2, 2);
}

static void NewGameBirchSpeech_ClearGenderWindow(u8 windowId, bool8 copyToVram)
{
    CallWindowFunction(windowId, NewGameBirchSpeech_ClearGenderWindowTilemap);
    FillWindowPixelBuffer(windowId, PIXEL_FILL(1));
    ClearWindowTilemap(windowId);
    if (copyToVram == TRUE)
        CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void NewGameBirchSpeech_ClearWindow(u8 windowId)
{
    u8 bgColor = GetFontAttribute(FONT_NORMAL, FONTATTR_COLOR_BACKGROUND);
    u8 maxCharWidth = GetFontAttribute(FONT_NORMAL, FONTATTR_MAX_LETTER_WIDTH);
    u8 maxCharHeight = GetFontAttribute(FONT_NORMAL, FONTATTR_MAX_LETTER_HEIGHT);
    u8 winWidth = GetWindowAttribute(windowId, WINDOW_WIDTH);
    u8 winHeight = GetWindowAttribute(windowId, WINDOW_HEIGHT);

    // Tourmaline: clear the whole window; the font's letter size left the end of long lines standing
    (void)maxCharWidth;
    (void)maxCharHeight;
    FillWindowPixelRect(windowId, bgColor, 0, 0, winWidth * 8, winHeight * 8);
    CopyWindowToVram(windowId, COPYWIN_GFX);
}

static void NewGameBirchSpeech_WaitForThisIsPokemonText(struct TextPrinterTemplate *printer, u16 renderCmd)
{
    // Wait for Birch's "This is a Pokémon" text to reach the pause
    // Then start the PokéBall release (if it hasn't been started already)
    if (*(printer->currentChar - 2) == EXT_CTRL_CODE_PAUSE && !sStartedPokeBallTask)
    {
        sStartedPokeBallTask = TRUE;
        CreateTask(Task_NewGameBirchSpeechSub_InitPokeBall, 0);
    }
}

void CreateYesNoMenuParameterized(u8 x, u8 y, u16 baseTileNum, u16 baseBlock, u8 yesNoPalNum, u8 winPalNum)
{
    struct WindowTemplate template = CreateWindowTemplate(0, x + 1, y + 1, 5, 4, winPalNum, baseBlock);
    CreateYesNoMenu(&template, baseTileNum, yesNoPalNum, 0);
}

static void Task_NewGameBirchSpeech_ReturnFromNamingScreenShowTextbox(u8 taskId)
{
    if (gTasks[taskId].tTimer-- <= 0)
    {
        DrawDialogFrameWithCustomTile(0, TRUE, BIRCH_DLG_BASE_TILE_NUM);
        Tourmaline_ShowNameBox();
        gTasks[taskId].func = Task_NewGameBirchSpeech_SoItsPlayerName;
    }
}

#undef tTimer

#ifdef TOURMALINE_AUTOPILOT
// dev_scripts/tourmaline/autopilot.sh 14 (German) and 15 (English): the professor scene on its own
void Autopilot_StartProfessorScene(void)
{
    u8 taskId;

    InitMainMenu(FALSE);
    taskId = FindTaskIdByFunc(Task_MainMenuCheckSaveFile);
    gTasks[taskId].func = Task_NewGameBirchSpeech_Init;
}

bool32 Autopilot_InMainMenu(void)
{
    return gMain.callback2 == CB2_MainMenu;
}

bool32 Autopilot_InBuilder(void)
{
    return FindTaskIdByFunc(Task_NewGameBirchSpeech_Builder) != TASK_NONE;
}

// the function of the scene's task (the only task with priority 0), to see when a new step begins
u32 Autopilot_ProfStep(void)
{
    u32 i;

    for (i = 0; i < NUM_TASKS; i++)
    {
        if (gTasks[i].isActive && gTasks[i].priority == 0)
            return (u32)gTasks[i].func;
    }
    return 0;
}
#endif // TOURMALINE_AUTOPILOT
