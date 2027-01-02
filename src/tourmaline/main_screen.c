#include "ui_kit.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "main.h"
#include "main_menu.h"
#include "malloc.h"
#include "mystery_gift_menu.h"
#include "link.h"
#include "menu.h"
#include "option_menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "region_map.h"
#include "rtc.h"
#include "save.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "text.h"
#include "title_screen.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Tourmaline: the main menu. The isle at night with its lighthouse (make_ui_art.py, harbour), the sea
// sways; a large card with the saved adventure and the team, below it the other choices.

enum { ITEM_CONTINUE, ITEM_NEW, ITEM_GIFT, ITEM_OPTIONS, ITEM_COUNT };
enum { STATE_FADE_IN, STATE_INPUT, STATE_MESSAGE, STATE_LEAVE, STATE_BACK };

#define SEA_Y 107

struct MainScreen
{
    u8 state;
    u8 cursor;
    u8 count;
    u8 items[ITEM_COUNT];
    u8 icons[PARTY_SIZE];           // sprite + 1
    bool8 hasSave;
    bool8 clockChecked;
    bool8 reopen;                   // after the message
    const u8 *message;
};

static EWRAM_DATA struct MainScreen *sScreen = NULL;
static EWRAM_DATA u8 sLastItem = ITEM_CONTINUE;
static EWRAM_DATA bool8 sSeenErrors = FALSE;

TEXT2(sText_Continue, "CONTINUE", "FORTSETZEN");
TEXT2(sText_New, "NEW GAME", "NEUES SPIEL");
TEXT2(sText_Gift, "MYSTERY GIFT", "GESCHENK");
TEXT2(sText_Options, "OPTIONS", "OPTIONEN");
TEXT2(sText_HelpContinue, "Back to your adventure", "Zurück in dein Abenteuer");
TEXT2(sText_HelpNew, "A new story begins on CORALIA ISLE.", "Eine neue Geschichte beginnt auf der INSEL CORALIA.");
TEXT2(sText_HelpNewSaved, "The old game stays until you save the new one.", "Der alte Stand bleibt, bis du den neuen speicherst.");
TEXT2(sText_HelpGift, "For gifts from afar", "Für Geschenke aus der Ferne");
TEXT2(sText_HelpOptions, "Set up the game your way", "Das Spiel nach deinem Geschmack");
TEXT2(sText_Badges, "Badges ", "Orden ");
TEXT2(sText_Corrupted, "The save file is corrupted. The previous save file will be loaded.", "Der Spielstand ist beschädigt. Der vorherige Spielstand wird geladen.");
TEXT2(sText_Erased, "The save file has been erased due to corruption or damage.", "Der Spielstand wurde wegen eines Fehlers gelöscht.");
TEXT2(sText_NoFlash, "The game cannot be saved here.", "Hier kann nicht gespeichert werden.");
TEXT2(sText_Battery, "The internal battery has run dry. You can play on, but there will be no events that need the clock.", "Die interne Batterie ist leer. Du kannst weiterspielen, aber ohne Ereignisse, die die Uhr brauchen.");
TEXT2(sText_NoAdapter, "The Wireless Adapter is not connected.", "Der Wireless Adapter ist nicht angeschlossen.");

// ---------------------------------------------------------------- drawing

static void DrawButton(s32 x, s32 y, s32 width, s32 height, bool32 chosen)
{
    UiKit_Card(x, y, width, height, chosen ? UC_ACCENT2 : UC_DEEP, chosen ? UC_WHITE : UC_BORDER);
}

static void DrawSaved(bool32 chosen)
{
    const struct MapHeader *map = Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);
    u32 i, badges = 0;
    u8 str[32], *end;

    DrawButton(8, 72, 224, 54, chosen);
    UiKit_Gem(15, 77, 9, chosen ? UC_WHITE : UC_ACCENT, UC_DEEP);
    UiKit_Text(28, 74, FONT_NORMAL, gUiWhite, T2(sText_Continue));
    GetMapNameGeneric(str, map->regionMapSectionId);
    UiKit_TextRight(224, 74, FONT_NORMAL, gUiGold, str);
    UiKit_Rect(15, 89, 210, 1, chosen ? UC_ACCENT : UC_CARD2);
    UiKit_TextFit(15, 91, FONT_NORMAL, gUiWhite, gSaveBlock2Ptr->playerName, 62);
    end = ConvertIntToDecimalStringN(str, gSaveBlock2Ptr->playTimeHours, STR_CONV_MODE_LEFT_ALIGN, 3);
    *end++ = CHAR_COLON;
    ConvertIntToDecimalStringN(end, gSaveBlock2Ptr->playTimeMinutes, STR_CONV_MODE_LEADING_ZEROS, 2);
    UiKit_TextCenter(118, 75, FONT_SMALL, chosen ? gUiWhite : gUiGrey, str, 40);
    for (i = 0; i < NUM_BADGES; i++)
        badges += FlagGet(FLAG_BADGE01_GET + i);
    ConvertIntToDecimalStringN(StringCopy(str, T2(sText_Badges)), badges, STR_CONV_MODE_LEFT_ALIGN, 2);
    UiKit_Text(15, 108, FONT_SMALL, gUiWhite, str);
}

static const u8 *ItemName(u32 item)
{
    return item == ITEM_CONTINUE ? T2(sText_Continue) : item == ITEM_NEW ? T2(sText_New) : item == ITEM_GIFT ? T2(sText_Gift) : T2(sText_Options);
}

static void Draw(void)
{
    u32 i, item = sScreen->items[sScreen->cursor], first = sScreen->hasSave ? 1 : 0, row = sScreen->count - first;
    s32 width = (224 + 4) / row;

    UiKit_Clear();
    if (sScreen->hasSave)
        DrawSaved(sScreen->cursor == 0);
    for (i = 0; i < row; i++)
    {
        bool32 chosen = sScreen->cursor == i + first;

        DrawButton(8 + i * width, 129, width - 4, 17, chosen);
        UiKit_TextCenter(8 + i * width + width / 2 - 2, 130, FONT_NORMAL, chosen ? gUiWhite : gUiGrey, ItemName(sScreen->items[i + first]), width - 10);
    }
    UiKit_Rect(0, 149, DISPLAY_WIDTH, 11, UC_DEEP);
    UiKit_TextCenter(120, 147, FONT_SMALL, gUiWhite, item == ITEM_CONTINUE ? T2(sText_HelpContinue) : item == ITEM_NEW ? (sScreen->hasSave ? T2(sText_HelpNewSaved) : T2(sText_HelpNew))
                     : item == ITEM_GIFT ? T2(sText_HelpGift) : T2(sText_HelpOptions), 236);
    UiKit_Copy();
}

static void CreateIcons(void)
{
    u32 i;

    LoadMonIconPalettes();
    for (i = 0; i < PARTY_SIZE && sScreen->hasSave; i++)
    {
        struct Pokemon *mon = &gSaveBlock1Ptr->playerParty[i];

        if (i >= gSaveBlock1Ptr->playerPartyCount || GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
            break;
        sScreen->icons[i] = CreateMonIcon(GetMonData(mon, MON_DATA_SPECIES_OR_EGG), SpriteCB_MonIcon, 95 + i * 24, 105, 2, GetMonData(mon, MON_DATA_PERSONALITY)) + 1;
    }
}

static void HideIcons(bool32 hide)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (sScreen->icons[i] != 0)
            gSprites[sScreen->icons[i] - 1].invisible = hide;
    }
}

static void ShowMessage(const u8 *text)
{
    sScreen->message = text;
    HideIcons(TRUE);
    UiKit_Clear();
    UiKit_Card(14, 82, 212, 60, UC_DEEP, UC_ACCENT);
    UiKit_TextBlock(26, 88, FONT_NORMAL, gUiWhite, text, 190, 3, 15);
    UiKit_Copy();
    sScreen->state = STATE_MESSAGE;
}

// ---------------------------------------------------------------- what is wrong with the save or the clock

static const u8 *NextError(void)
{
    if (!sSeenErrors)
    {
        sSeenErrors = TRUE;
        if (gSaveFileStatus == SAVE_STATUS_CORRUPT)
            return T2(sText_Erased);
        if (gSaveFileStatus == SAVE_STATUS_ERROR)
            return T2(sText_Corrupted);
        if (gSaveFileStatus == SAVE_STATUS_NO_FLASH)
            return T2(sText_NoFlash);
    }
    if (!sScreen->clockChecked)
    {
        sScreen->clockChecked = TRUE;
        if (RtcGetErrorStatus() & RTC_ERR_FLAG_MASK)
            return T2(sText_Battery);
    }
    return NULL;
}

static void Continue(void)
{
    const u8 *error = NextError();

    if (error != NULL)
    {
        ShowMessage(error);
        return;
    }
    HideIcons(FALSE);
    Draw();
    sScreen->state = STATE_INPUT;
}

// ---------------------------------------------------------------- the buttons

static void MoveCursor(u32 to)
{
    if (to == sScreen->cursor)
        return;
    PlaySE(SE_TM_CURSOR);
    sScreen->cursor = to;
    Draw();
}

static void HandleInput(void)
{
    u32 first = sScreen->hasSave ? 1 : 0, last = sScreen->count - 1, cursor = sScreen->cursor;

    if (JOY_NEW(A_BUTTON | START_BUTTON))
    {
        sLastItem = sScreen->items[cursor];
        if (sLastItem == ITEM_GIFT && !IsWirelessAdapterConnected())
        {
            PlaySE(SE_FAILURE);
            ShowMessage(T2(sText_NoAdapter));
            return;
        }
        PlaySE(SE_TM_ACCEPT);
        UiKit_FadeOut();
        sScreen->state = STATE_LEAVE;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_TM_BACK);
        sLastItem = ITEM_CONTINUE;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_WHITEALPHA);
        sScreen->state = STATE_BACK;
    }
    else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN) && sScreen->hasSave)
        MoveCursor(cursor == 0 ? 1 : 0);
    else if (JOY_REPEAT(DPAD_LEFT) && cursor >= first)
        MoveCursor(cursor == first ? last : cursor - 1);
    else if (JOY_REPEAT(DPAD_RIGHT) && cursor >= first)
        MoveCursor(cursor == last ? first : cursor + 1);
}

static void Leave(void)
{
    bool32 back = sScreen->state == STATE_BACK;

    gScanlineEffect.state = 3;
    ScanlineEffect_Stop();
    UiKit_Close();
    TRY_FREE_AND_SET_NULL(sScreen);
    sSeenErrors = !back;
    if (back)
    {
        SetMainCallback2(CB2_InitTitleScreen);
        return;
    }
    switch (sLastItem)
    {
    case ITEM_CONTINUE:
        SetMainCallback2(CB2_ContinueSavedGame);
        break;
    case ITEM_GIFT:
        SetMainCallback2(CB2_InitMysteryGift);
        break;
    case ITEM_OPTIONS:
        gMain.savedCallback = CB2_ReinitMainMenu;
        SetMainCallback2(CB2_InitOptionMenu);
        break;
    default:
        SetMainCallback2(CB2_Tourmaline_NewGame);
        break;
    }
}

static void VBlankCB_MainScreen(void)
{
    UiKit_VBlank();
    ScanlineEffect_InitHBlankDmaTransfer();
}

static void CB2_MainScreen(void)
{
    UiKit_Frame();
    if (gPaletteFade.active)
        return;
    switch (sScreen->state)
    {
    case STATE_FADE_IN:
        Continue();
        break;
    case STATE_INPUT:
        HandleInput();
        break;
    case STATE_MESSAGE:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PlaySE(SE_SELECT);
            Continue();
        }
        break;
    default:
        Leave();
        break;
    }
}

static void OpenScreen(bool32 fromTitle)
{
    u32 i, n = 0;

    sScreen = AllocZeroed(sizeof(*sScreen));
    sScreen->hasSave = gSaveFileStatus == SAVE_STATUS_OK || gSaveFileStatus == SAVE_STATUS_ERROR;
    if (sScreen->hasSave)
        sScreen->items[n++] = ITEM_CONTINUE;
    sScreen->items[n++] = ITEM_NEW;
    if (sScreen->hasSave && IsMysteryGiftEnabled())
        sScreen->items[n++] = ITEM_GIFT;
    sScreen->items[n++] = ITEM_OPTIONS;
    sScreen->count = n;
    for (i = 0; i < n; i++)
    {
        if (sScreen->items[i] == sLastItem)
            sScreen->cursor = i;
    }

    EnableInterrupts(INTR_FLAG_VBLANK);
    UiKit_SetArt(&gUiArt_Harbour);
    UiKit_Open(&gUiTheme_Mint);
    CreateIcons();
    Draw();
    if (!sSeenErrors && gSaveFileStatus != SAVE_STATUS_OK && gSaveFileStatus != SAVE_STATUS_EMPTY)
    {
        HideIcons(TRUE); // the message comes first
        UiKit_Clear();
        UiKit_Copy();
    }
    UiKit_Show();
    if (fromTitle) // the title screen has gone white
    {
        ResetPaletteFade();
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_WHITEALPHA);
    }
    ScanlineEffect_Clear();
    ScanlineEffect_InitWave(SEA_Y, DISPLAY_HEIGHT, 9, 2, 3, SCANLINE_EFFECT_REG_BG3HOFS, FALSE);
    SetVBlankCallback(VBlankCB_MainScreen);
    SetMainCallback2(CB2_MainScreen);
}

void CB2_InitMainMenu(void)
{
    OpenScreen(TRUE);
}

void CB2_ReinitMainMenu(void)
{
    OpenScreen(FALSE);
}

#ifdef TOURMALINE_AUTOPILOT
bool32 Tourmaline_InMainScreen(void)
{
    return gMain.callback2 == CB2_MainScreen;
}
#endif
