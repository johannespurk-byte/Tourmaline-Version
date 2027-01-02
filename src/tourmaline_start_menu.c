#include "tourmaline/ui_kit.h"
#include "bg.h"
#include "debug.h"
#include "decompress.h"
#include "dexnav.h"
#include "difficulty.h"
#include "event_data.h"
#include "fieldmap.h"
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

// Tourmaline: the full-screen start menu: a tile with a picture for everything that can be opened,
// below it the party. It is its own screen (like the bag): the screens it opens come back to it
// through CB2_ReturnToFieldWithOpenMenu.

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
    STATE_FADE_IN,
    STATE_INPUT,
    STATE_SAVE_ASK,
    STATE_SAVE_WAIT,
    STATE_SAVE_DO,
    STATE_CODE_SAVE, // what a secret code has given
    STATE_MSG_WAIT,
    STATE_FADE_OUT,
};

#define TAG_ICONS   0x6B20
#define TILES_Y     22
#define CARD_HEIGHT 43

struct TourmalineStartMenu
{
    u8 state;
    u8 cursor;
    u8 count;
    u8 columns;
    u8 width;                       // of a tile
    u8 items[ITEM_COUNT];
    u8 sprites[ITEM_COUNT];
    u8 iconSprites[PARTY_SIZE];
    u8 action;
    u8 lastMinute;
    u8 hop;                         // the picture of the chosen tile hops
    bool8 no;                       // the cursor of the question is on NO
    const u8 *message;
    const u8 *page; // the rest of a message with several pages
};

static EWRAM_DATA struct TourmalineStartMenu *sMenu = NULL;
static EWRAM_DATA u8 sCursorPos = 0;
static EWRAM_DATA bool8 sReturnToMenu = FALSE;

static const u32 sIcons_Gfx[] = INCGFX_U32("graphics/tourmaline_ui/icons.png", ".4bpp.smol");
static const u16 sIcons_Pal[] = INCGFX_U16("graphics/tourmaline_ui/icons.png", ".gbapal");
static const struct CompressedSpriteSheet sIcons_Sheet = {sIcons_Gfx, ITEM_COUNT * 0x200, TAG_ICONS};
static const struct SpritePalette sIcons_SpritePal = {sIcons_Pal, TAG_ICONS};
static const struct OamData sIcons_Oam = {.shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 1};
static const struct SpriteTemplate sIcons_Template =
{
    .tileTag = TAG_ICONS,
    .paletteTag = TAG_ICONS,
    .oam = &sIcons_Oam,
    .anims = gDummySpriteAnimTable,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

// the colours to choose from in the options
const struct UiTheme gTourmalineMenuColors[TOURMALINE_MENU_COLORS] =
{
    {RGB(6, 30, 20), RGB(0, 17, 17)},
    {RGB(31, 14, 24), RGB(17, 5, 18)},
    {RGB(13, 23, 31), RGB(4, 10, 25)},
    {RGB(31, 24, 8), RGB(18, 9, 6)},
    {RGB(31, 13, 12), RGB(18, 3, 8)},
    {RGB(22, 17, 31), RGB(11, 6, 24)},
    {RGB(18, 29, 10), RGB(5, 14, 8)},
    {RGB(25, 26, 29), RGB(9, 10, 15)},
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
static const u8 sText_Codes_EN[]   = _("CODES");
static const u8 sText_Codes_DE[]   = _("CODES");
static const u8 sText_Quests_EN[]  = _("QUESTS");
static const u8 sText_Quests_DE[]  = _("AUFGABEN");
static const u8 sText_Debug[]      = _("DEBUG");
static const u8 sText_Normal[]     = _("NORMAL");
static const u8 sText_Hard[]       = _("HARD");
static const u8 sText_Extreme[]    = _("EXTREME");
static const u8 sText_SaveAsk_EN[] = _("Do you want to save the game?");
static const u8 sText_SaveAsk_DE[] = _("Möchtest du das Spiel speichern?");
static const u8 sText_Saving_EN[]  = _("Saving…\nDon't turn off the power.");
static const u8 sText_Saving_DE[]  = _("Speichere…\nBitte nicht ausschalten.");
static const u8 sText_Saved_EN[]   = _("{PLAYER} saved the game.");
static const u8 sText_Saved_DE[]   = _("{PLAYER} hat das Spiel gespeichert.");
static const u8 sText_SaveError_EN[] = _("Save error.\nPlease try again.");
static const u8 sText_SaveError_DE[] = _("Speicherfehler.\nBitte versuch es noch einmal.");

static const u8 *const sHelp[ITEM_COUNT][2] =
{
    [ITEM_POKEDEX] = {COMPOUND_STRING("Look up every Pokémon"), COMPOUND_STRING("Jedes Pokémon nachschlagen")},
    [ITEM_DEXNAV]  = {COMPOUND_STRING("Find Pokémon near you"), COMPOUND_STRING("Pokémon in der Nähe finden")},
    [ITEM_POKEMON] = {COMPOUND_STRING("Look after your team"), COMPOUND_STRING("Dich um dein Team kümmern")},
    [ITEM_BAG]     = {COMPOUND_STRING("Use and sort your items"), COMPOUND_STRING("Items benutzen und ordnen")},
    [ITEM_POKENAV] = {COMPOUND_STRING("Maps and contacts"), COMPOUND_STRING("Karten und Kontakte")},
    [ITEM_PLAYER]  = {COMPOUND_STRING("Your TRAINER PASS"), COMPOUND_STRING("Dein TRAINERPASS")},
    [ITEM_SAVE]    = {COMPOUND_STRING("Write down your adventure"), COMPOUND_STRING("Dein Abenteuer festhalten")},
    [ITEM_OPTIONS] = {COMPOUND_STRING("Set up the game your way"), COMPOUND_STRING("Das Spiel nach deinem Geschmack")},
    [ITEM_CODES]   = {COMPOUND_STRING("Type in a secret code"), COMPOUND_STRING("Einen Geheimcode eingeben")},
    [ITEM_DEBUG]   = {COMPOUND_STRING("For builders only"), COMPOUND_STRING("Nur für Bastler")},
    [ITEM_QUESTS]  = {COMPOUND_STRING("What there is to do"), COMPOUND_STRING("Was es zu tun gibt")},
};
TEXT2(sText_Yes, "YES", "JA");
TEXT2(sText_No, "NO", "NEIN");
TEXT2(sText_Quick, "{SELECT_BUTTON} Save", "{SELECT_BUTTON} Speichern");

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
    sMenu->columns = n > 10 ? 6 : n > 8 ? 5 : 4;
    sMenu->width = 232 / sMenu->columns;
}

// ---------------------------------------------------------------- drawing

static void DrawTop(void)
{
    u8 time[12], buf[32];
    const u8 *mode;
    u32 level = GetCurrentDifficultyLevel();

    RtcCalcLocalTime();
    ConvertIntToDecimalStringN(time, gLocalTime.hours, STR_CONV_MODE_LEADING_ZEROS, 2);
    StringAppend(time, gText_Colon2);
    ConvertIntToDecimalStringN(buf, gLocalTime.minutes, STR_CONV_MODE_LEADING_ZEROS, 2);
    StringAppend(time, buf);
    sMenu->lastMinute = gLocalTime.minutes;
    GetMapName(buf, gMapHeader.regionMapSectionId, 0);
    UiKit_Header(buf, NULL);
    UiKit_TextRight(235, 1, FONT_NORMAL, gUiGold, time);
    mode = level == DIFFICULTY_HARD ? sText_Hard : level == DIFFICULTY_EXTREME ? sText_Extreme : sText_Normal;
    UiKit_Chip(155, 3, 46, 12, level == DIFFICULTY_HARD ? UC_GOLD : level == DIFFICULTY_EXTREME ? UC_RED : UC_ACCENT2);
    UiKit_TextCenter(178, 2, FONT_SMALL, level == DIFFICULTY_HARD ? gUiChip : gUiWhite, mode, 42);
}

static void DrawFooter(void)
{
    u32 item = sMenu->items[sMenu->cursor];
    u8 buf[12];

    UiKit_Footer(TM_TEXT(sHelp[item][0], sHelp[item][1]));
    buf[0] = CHAR_CURRENCY;
    ConvertIntToDecimalStringN(buf + 1, GetMoney(&gSaveBlock1Ptr->money), STR_CONV_MODE_LEFT_ALIGN, 7);
    UiKit_TextRight(235, 147, FONT_SMALL, gUiGold, buf);
}

static s32 TileX(u32 i)
{
    return 4 + (232 - sMenu->columns * sMenu->width) / 2 + i % sMenu->columns * sMenu->width;
}

static s32 TileY(u32 i)
{
    return TILES_Y + i / sMenu->columns * (CARD_HEIGHT + 1);
}

static void DrawMenu(void)
{
    u32 i;

    for (i = 0; i < sMenu->count; i++)
    {
        s32 x = TileX(i), y = TileY(i);
        bool32 chosen = i == sMenu->cursor;

        UiKit_Card(x, y, sMenu->width - 2, CARD_HEIGHT, chosen ? UC_ACCENT2 : UC_CARD, chosen ? UC_WHITE : UC_BORDER);
        UiKit_TextCenter(x + sMenu->width / 2 - 1, y + 29, FONT_SMALL, chosen ? gUiWhite : sMenu->items[i] == ITEM_CODES ? gUiGold : gUiGrey,
                         GetMenuItemName(sMenu->items[i]), sMenu->width - 5);
    }
}

static void DrawParty(void)
{
    u32 i;
    u8 buf[8];

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        s32 x = 4 + i * 39;
        u32 hp = GetMonData(mon, MON_DATA_HP), maxHp = GetMonData(mon, MON_DATA_MAX_HP);

        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE)
        {
            UiKit_Card(x, 111, 37, 35, UC_CLEAR, UC_CARD);
            continue;
        }
        UiKit_Card(x, 111, 37, 35, UC_CARD, hp == 0 && !GetMonData(mon, MON_DATA_IS_EGG) ? UC_RED : UC_BORDER);
        if (GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        UiKit_Bar(x + 3, 140, 31, 4, hp, maxHp, hp * 2 > maxHp ? UC_GREEN : hp * 5 > maxHp ? UC_GOLD : UC_RED);
        ConvertIntToDecimalStringN(buf, GetMonData(mon, MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 3);
        UiKit_TextRight(x + 35, 110, FONT_SMALL_NARROW, gUiWhite, buf);
    }
}

static void Draw(void)
{
    UiKit_Clear();
    DrawTop();
    DrawMenu();
    DrawParty();
    DrawFooter();
    UiKit_Copy();
}

static void CreateTileIcons(void)
{
    u32 i;

    LoadCompressedSpriteSheet(&sIcons_Sheet);
    LoadSpritePalette(&sIcons_SpritePal);
    for (i = 0; i < sMenu->count; i++)
    {
        sMenu->sprites[i] = CreateSprite(&sIcons_Template, TileX(i) + sMenu->width / 2 - 1, TileY(i) + 17, 2);
        gSprites[sMenu->sprites[i]].oam.tileNum += sMenu->items[i] * 16;
    }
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
        sMenu->iconSprites[i] = CreateMonIcon(species, SpriteCB_MonIcon, 18 + i * 39, 123, 1,
                                              GetMonData(mon, MON_DATA_PERSONALITY));
        gSprites[sMenu->iconSprites[i]].oam.priority = 1;
        if (GetMonData(mon, MON_DATA_HP) == 0 && !GetMonData(mon, MON_DATA_IS_EGG))
            gSprites[sMenu->iconSprites[i]].callback = SpriteCallbackDummy; // a fainted Pokémon does not move
    }
}

// ---------------------------------------------------------------- the message box

// the sprites lie above the canvas: those below the box have to go for the moment
static void HideSprites(bool32 hide)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (sMenu->iconSprites[i] != MAX_SPRITES)
            gSprites[sMenu->iconSprites[i]].invisible = hide;
    }
    for (i = sMenu->columns; i < sMenu->count; i++)
        gSprites[sMenu->sprites[i]].invisible = hide;
}

static void ShowMessage(const u8 *text, bool32 question)
{
    sMenu->message = text;
    HideSprites(TRUE);
    Draw();
    UiKit_Rect(0, 64, 240, 84, UC_DEEP);
    UiKit_Card(14, 70, 212, 72, UC_CARD, UC_ACCENT);
    StringExpandPlaceholders(gStringVar4, text);
    UiKit_TextBlock(26, 76, FONT_NORMAL, gUiWhite, gStringVar4, 190, 3, 15);
    if (question)
    {
        UiKit_Card(46, 112, 70, 22, sMenu->no ? UC_CARD2 : UC_ACCENT2, sMenu->no ? UC_BORDER : UC_WHITE);
        UiKit_Card(124, 112, 70, 22, sMenu->no ? UC_ACCENT2 : UC_CARD2, sMenu->no ? UC_WHITE : UC_BORDER);
        UiKit_TextCenter(81, 115, FONT_NORMAL, sMenu->no ? gUiGrey : gUiWhite, T2(sText_Yes), 60);
        UiKit_TextCenter(159, 115, FONT_NORMAL, sMenu->no ? gUiWhite : gUiGrey, T2(sText_No), 60);
    }
    UiKit_Copy();
}

// The next page of a message that has its own lines and pages (up to four lines each)
static void ShowNextPage(void)
{
    u8 line[80];
    u32 i, y;
    const u8 *text = sMenu->page;

    sMenu->message = text;
    HideSprites(TRUE);
    Draw();
    UiKit_Rect(0, 64, 240, 84, UC_DEEP);
    UiKit_Card(14, 70, 212, 72, UC_CARD, UC_ACCENT);
    for (y = 75; *text != EOS && *text != CHAR_PROMPT_CLEAR; y += 15)
    {
        for (i = 0; *text != EOS && *text != CHAR_PROMPT_CLEAR && *text != CHAR_NEWLINE; text++)
        {
            if (i < ARRAY_COUNT(line) - 1)
                line[i++] = *text;
        }
        line[i] = EOS;
        UiKit_TextFit(26, y, FONT_NORMAL, gUiWhite, line, 184);
        if (*text == CHAR_NEWLINE)
            text++;
    }
    if (*text == CHAR_PROMPT_CLEAR)
    {
        for (i = 0; i < 4; i++)
            UiKit_Rect(210 + i, 131 + i, 8 - 2 * i, 1, UC_ACCENT); // there is more
        text++;
    }
    sMenu->page = *text != EOS ? text : NULL;
    UiKit_Copy();
}

static void HideMessage(void)
{
    sMenu->message = NULL;
    HideSprites(FALSE);
    Draw();
}

// ---------------------------------------------------------------- set up and tear down

static void FreeMenu(void)
{
    if (sMenu == NULL)
        return;
    UiKit_Close();
    TRY_FREE_AND_SET_NULL(sMenu);
}

static void CB2_SetUp(void)
{
    sReturnToMenu = FALSE;
    sMenu = AllocZeroed(sizeof(*sMenu));
    BuildItems();
    UiKit_Open(&gTourmalineMenuColors[gSaveBlock2Ptr->optionsMenuColor % TOURMALINE_MENU_COLORS]);
    CreateTileIcons();
    CreatePartyIcons();
    sMenu->state = STATE_INPUT;
    // a code typed in on the naming screen: show what came of it
    if (Tourmaline_GetSecretCodeMessage() != NULL)
    {
        sMenu->page = Tourmaline_GetSecretCodeMessage();
        Tourmaline_ClearSecretCodeMessage();
        if (Tourmaline_IsSecretCodeUnsaved())
        {
            ShowMessage(TM_TEXT(sText_Saving_EN, sText_Saving_DE), FALSE);
            sMenu->state = STATE_CODE_SAVE;
        }
        else
        {
            ShowNextPage();
            sMenu->state = STATE_MSG_WAIT;
        }
    }
    else
    {
        Draw();
    }
    UiKit_Show();
    SetMainCallback2(CB2_TourmalineStartMenu);
}

// ---------------------------------------------------------------- input

static void MoveCursor(s32 x, s32 y)
{
    s32 columns = sMenu->columns, pos = sMenu->cursor + x;

    if (pos < 0)
        pos = sMenu->count - 1;
    else if (pos >= sMenu->count)
        pos = 0;
    if (y != 0 && sMenu->count > columns)
        pos = pos >= columns ? pos - columns : min(pos + columns, sMenu->count - 1);
    if (pos == sMenu->cursor)
        return;
    gSprites[sMenu->sprites[sMenu->cursor]].y2 = 0;
    sMenu->cursor = pos;
    sMenu->hop = 0;
    sCursorPos = pos;
    PlaySE(SE_TM_CURSOR);
    Draw();
}

static void AskForSave(void)
{
    PlaySE(SE_TM_OPEN);
    sMenu->no = FALSE;
    ShowMessage(TM_TEXT(sText_SaveAsk_EN, sText_SaveAsk_DE), TRUE);
    sMenu->state = STATE_SAVE_ASK;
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
        AskForSave();
        return;
    }
    PlaySE(SE_SELECT);
    CloseAndGo(item);
}

static void CloseAndGo(u8 action)
{
    sMenu->action = action;
    UiKit_FadeOut();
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
        if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
            MoveCursor(0, 1);
        else if (JOY_REPEAT(DPAD_LEFT))
            MoveCursor(-1, 0);
        else if (JOY_REPEAT(DPAD_RIGHT))
            MoveCursor(1, 0);
        else if (JOY_NEW(SELECT_BUTTON))
            AskForSave();
        else if (JOY_NEW(A_BUTTON))
            SelectItem();
        else if (JOY_NEW(B_BUTTON | START_BUTTON))
        {
            PlaySE(SE_TM_BACK);
            CloseAndGo(ITEM_COUNT);
        }
        else if (sMenu->lastMinute != gLocalTime.minutes)
            Draw();
        break;
    case STATE_SAVE_ASK:
        if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
        {
            PlaySE(SE_TM_CURSOR);
            sMenu->no ^= TRUE;
            ShowMessage(sMenu->message, TRUE);
        }
        else if (JOY_NEW(A_BUTTON) && !sMenu->no)
        {
            PlaySE(SE_SELECT);
            ShowMessage(TM_TEXT(sText_Saving_EN, sText_Saving_DE), FALSE);
            sMenu->state = STATE_SAVE_WAIT; // one frame, so that the text can be seen
        }
        else if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PlaySE(SE_TM_BACK);
            HideMessage();
            sMenu->state = STATE_INPUT;
        }
        break;
    case STATE_CODE_SAVE:
        if (gPaletteFade.active)
            return;
        Tourmaline_SaveAfterSecretCode();
        PlaySE(SE_SUCCESS);
        ShowNextPage();
        sMenu->state = STATE_MSG_WAIT;
        break;
    case STATE_SAVE_WAIT:
        sMenu->state = STATE_SAVE_DO;
        break;
    case STATE_SAVE_DO:
    {
        u8 status;

        SaveMapView();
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
        if (gPaletteFade.active)
            return;
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PlaySE(SE_SELECT);
            if (sMenu->page != NULL)
            {
                ShowNextPage();
                return;
            }
            HideMessage();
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
    static const s8 sHop[16] = {-1, -2, -3, -4, -4, -4, -3, -2, -1, 0, 0, -1, -1, -1, 0, 0};

    if (sMenu->state == STATE_INPUT)
    {
        gSprites[sMenu->sprites[sMenu->cursor]].y2 = sMenu->hop < 16 ? sHop[sMenu->hop] : 0;
        if (sMenu->hop < 16)
            sMenu->hop++;
    }
    UiKit_Frame();
    HandleInput();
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
    PlaySE(SE_TM_OPEN);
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
