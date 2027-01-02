#include "tourmaline/ui_kit.h"
#include "bg.h"
#include "gpu_regs.h"
#include "m4a.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "option_menu.h"
#include "palette.h"
#include "gba/m4a_internal.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Tourmaline: the options, in four groups. The box at the bottom is drawn with the chosen frame, and
// its text is printed with the chosen speed, so both can be seen at once. To add an option: a line in
// sOptions (its texts and choices), its place in Get() and Set(), and its group in sGroups.

enum
{
    OPT_TEXT_SPEED,
    OPT_BUTTONS,
    OPT_AUTO_RUN,
    OPT_FOLLOWERS,
    OPT_LANGUAGE,
    OPT_ANIMATIONS,
    OPT_NICKNAMES,
    OPT_MENU_COLOR,
    OPT_FRAME,
    OPT_SOUND,
    OPT_ANIM_SPEED,
    OPT_EFFECT,
    OPT_HP_ALARM,
    OPT_MOTION,
    OPT_MAP_NAMES,
    OPT_CLOCK,
    OPT_MUSIC,
    OPT_NONE = 0xFF,
};

enum { KIND_CHOICE, KIND_SWITCH, KIND_COLOR, KIND_NUMBER };
enum { STATE_FADE_IN, STATE_INPUT, STATE_LEAVE };

#define GROUP_ROWS      5
#define ROW_Y           39
#define ROW_HEIGHT      16
#define TILE_FRAME      704     // behind the gems of ui_kit.c
#define FRAME_PALETTE   13

struct Option
{
    const u8 *name[2];
    const u8 *help[2];
    const u8 *choices[4][2];
    u8 count;
    u8 kind;
};

struct Options
{
    MainCallback back;
    u8 state;
    u8 group;
    u8 row;
};

static EWRAM_DATA struct Options *sMenu = NULL;

#define TEXTS(en, de) {COMPOUND_STRING(en), COMPOUND_STRING(de)}

static const struct Option sOptions[] =
{
    [OPT_TEXT_SPEED] =
    {
        TEXTS("Text speed", "Texttempo"),
        TEXTS("This is how fast people will talk to you.", "So schnell sprechen die Leute mit dir."),
        {TEXTS("Slow", "Langsam"), TEXTS("Medium", "Mittel"), TEXTS("Fast", "Schnell"), TEXTS("Instant", "Sofort")}, 4, KIND_CHOICE,
    },
    [OPT_BUTTONS] =
    {
        TEXTS("Buttons", "Tasten"),
        TEXTS("LR: L and R help, too. L=A: L does the same as A.", "LR: L und R helfen mit. L=A: L macht dasselbe wie A."),
        {TEXTS("Normal", "Normal"), TEXTS("LR", "LR"), TEXTS("L=A", "L=A")}, 3, KIND_CHOICE,
    },
    [OPT_AUTO_RUN] =
    {
        TEXTS("Auto run", "Dauerlauf"),
        TEXTS("You always run. Hold B to walk.", "Du rennst immer. Halte B, um zu gehen."),
        {}, 2, KIND_SWITCH,
    },
    [OPT_FOLLOWERS] =
    {
        TEXTS("Follower", "Begleiter"),
        TEXTS("The first Pokémon of your team walks behind you.", "Das erste Pokémon im Team läuft hinter dir her."),
        {}, 2, KIND_SWITCH,
    },
    [OPT_LANGUAGE] =
    {
        TEXTS("Language", "Sprache"),
        TEXTS("The whole game changes its language at once.", "Das ganze Spiel wechselt sofort die Sprache."),
        {TEXTS("Deutsch", "Deutsch"), TEXTS("English", "English")}, 2, KIND_CHOICE,
    },
    [OPT_ANIMATIONS] =
    {
        TEXTS("Move animations", "Attacken-Animation"),
        TEXTS("Without them, battles are over faster.", "Ohne sie gehen Kämpfe schneller vorbei."),
        {}, 2, KIND_SWITCH,
    },
    [OPT_NICKNAMES] =
    {
        TEXTS("Nicknames", "Spitznamen"),
        TEXTS("Asks for a nickname after every catch.", "Fragt nach jedem Fang nach einem Spitznamen."),
        {}, 2, KIND_SWITCH,
    },
    [OPT_MENU_COLOR] =
    {
        TEXTS("Menu colour", "Menüfarbe"),
        TEXTS("The colour of the start menu and of this one.", "Die Farbe des Startmenüs und dieser Seite."),
        {}, TOURMALINE_MENU_COLORS, KIND_COLOR,
    },
    [OPT_FRAME] =
    {
        TEXTS("Frame", "Rahmen"),
        TEXTS("The frame around this text.", "Der Rahmen um diesen Text."),
        {}, WINDOW_FRAMES_COUNT, KIND_NUMBER,
    },
    [OPT_SOUND] =
    {
        TEXTS("Sound", "Ton"),
        TEXTS("Stereo is best with headphones.", "Stereo klingt am besten mit Kopfhörern."),
        {TEXTS("Mono", "Mono"), TEXTS("Stereo", "Stereo")}, 2, KIND_CHOICE,
    },
    [OPT_ANIM_SPEED] =
    {
        TEXTS("Animation speed", "Animationstempo"),
        TEXTS("How fast the moves play.", "So schnell laufen die Attacken ab."),
        {TEXTS("Fast", "Schnell"), TEXTS("Medium", "Mittel"), TEXTS("Normal", "Normal")}, 3, KIND_CHOICE,
    },
    [OPT_EFFECT] =
    {
        TEXTS("Effect hint", "Wirkung anzeigen"),
        TEXTS("Every move tells how well it works.", "Jede Attacke zeigt, wie gut sie wirkt."),
        {}, 2, KIND_SWITCH,
    },
    [OPT_HP_ALARM] =
    {
        TEXTS("HP alarm", "KP-Alarm"),
        TEXTS("It beeps when your Pokémon is almost out of HP.", "Es piept, wenn dein Pokémon kaum noch KP hat."),
        {}, 2, KIND_SWITCH,
    },
    [OPT_MOTION] =
    {
        TEXTS("Menu motion", "Menü-Bewegung"),
        TEXTS("The menus fly in when they open.", "Die Menüs fliegen beim Öffnen herein."),
        {}, 2, KIND_SWITCH,
    },
    [OPT_MAP_NAMES] =
    {
        TEXTS("Place signs", "Ortsschilder"),
        TEXTS("A sign shows the name of every new place.", "Ein Schild zeigt den Namen jedes neuen Ortes."),
        {}, 2, KIND_SWITCH,
    },
    [OPT_CLOCK] =
    {
        TEXTS("Clock", "Uhrzeit"),
        TEXTS("The clock of the start menu.", "Die Uhr im Startmenü."),
        {TEXTS("24 h", "24 h"), TEXTS("12 h", "12 h")}, 2, KIND_CHOICE,
    },
    [OPT_MUSIC] =
    {
        TEXTS("Music", "Musik"),
        TEXTS("How loud the music plays. Sounds stay as they are.", "So laut spielt die Musik. Geräusche bleiben gleich."),
        {TEXTS("Full", "Voll"), TEXTS("Softer", "Leiser"), TEXTS("Quiet", "Leise"), TEXTS("Off", "Aus")}, 4, KIND_CHOICE,
    },
};

static const struct { const u8 *name[2]; u8 options[GROUP_ROWS]; } sGroups[] =
{
    {TEXTS("GAME", "SPIEL"), {OPT_TEXT_SPEED, OPT_AUTO_RUN, OPT_FOLLOWERS, OPT_BUTTONS, OPT_LANGUAGE}},
    {TEXTS("BATTLE", "KAMPF"), {OPT_ANIMATIONS, OPT_ANIM_SPEED, OPT_EFFECT, OPT_HP_ALARM, OPT_NICKNAMES}},
    {TEXTS("MENU", "MENÜ"), {OPT_MENU_COLOR, OPT_FRAME, OPT_MOTION, OPT_MAP_NAMES, OPT_CLOCK}},
    {TEXTS("SOUND", "TON"), {OPT_MUSIC, OPT_SOUND, OPT_NONE, OPT_NONE, OPT_NONE}},
};

TEXT2(sText_Title, "OPTIONS", "OPTIONEN");
TEXT2(sText_On, "On", "An");
TEXT2(sText_Off, "Off", "Aus");
static const u8 sText_ArrowL[] = _("{LEFT_ARROW}");
static const u8 sText_ArrowR[] = _("{RIGHT_ARROW}");
static const u8 sText_L[] = _("{L_BUTTON}");
static const u8 sText_R[] = _("{R_BUTTON}");
static const u8 sText_Slash[] = _(" / ");

static u32 Get(u32 option)
{
    switch (option)
    {
    case OPT_TEXT_SPEED:  return gSaveBlock2Ptr->optionsTextSpeed;
    case OPT_BUTTONS:     return gSaveBlock2Ptr->optionsButtonMode;
    case OPT_AUTO_RUN:    return gSaveBlock2Ptr->optionsAutoRun;
    case OPT_FOLLOWERS:   return !gSaveBlock2Ptr->optionsFollowersOff;
    case OPT_LANGUAGE:    return gSaveBlock2Ptr->optionsLanguage == TOURMALINE_LANG_EN;
    case OPT_ANIMATIONS:  return !gSaveBlock2Ptr->optionsBattleSceneOff;
    case OPT_NICKNAMES:   return !gSaveBlock2Ptr->optionsNoNicknames;
    case OPT_MENU_COLOR:  return gSaveBlock2Ptr->optionsMenuColor;
    case OPT_FRAME:       return gSaveBlock2Ptr->optionsWindowFrameType;
    case OPT_SOUND:       return gSaveBlock2Ptr->optionsSound;
    case OPT_ANIM_SPEED:  return gSaveBlock2Ptr->optionsAnimSpeed;
    case OPT_EFFECT:      return !gSaveBlock2Ptr->optionsNoEffectHint;
    case OPT_HP_ALARM:    return !gSaveBlock2Ptr->optionsNoHpAlarm;
    case OPT_MOTION:      return !gSaveBlock2Ptr->optionsNoMenuMotion;
    case OPT_MAP_NAMES:   return !gSaveBlock2Ptr->optionsNoMapNames;
    case OPT_CLOCK:       return gSaveBlock2Ptr->options12Hours;
    case OPT_MUSIC:       return gSaveBlock2Ptr->optionsMusicVolume;
    }
    return 0;
}

static void LoadFrame(void)
{
    const struct TilesPal *frame = GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType);

    LoadBgTiles(1, frame->tiles, 9 * TILE_SIZE_4BPP, TILE_FRAME);
    LoadPalette(frame->pal, BG_PLTT_ID(FRAME_PALETTE), PLTT_SIZE_4BPP);
}

static void Set(u32 option, u32 value)
{
    switch (option)
    {
    case OPT_TEXT_SPEED:  gSaveBlock2Ptr->optionsTextSpeed = value; break;
    case OPT_BUTTONS:     gSaveBlock2Ptr->optionsButtonMode = value; break;
    case OPT_AUTO_RUN:    gSaveBlock2Ptr->optionsAutoRun = value; break;
    case OPT_FOLLOWERS:   gSaveBlock2Ptr->optionsFollowersOff = !value; break;
    case OPT_LANGUAGE:    gSaveBlock2Ptr->optionsLanguage = value ? TOURMALINE_LANG_EN : TOURMALINE_LANG_DE; break;
    case OPT_ANIMATIONS:  gSaveBlock2Ptr->optionsBattleSceneOff = !value; break;
    case OPT_NICKNAMES:   gSaveBlock2Ptr->optionsNoNicknames = !value; break;
    case OPT_ANIM_SPEED:  gSaveBlock2Ptr->optionsAnimSpeed = value; break;
    case OPT_EFFECT:      gSaveBlock2Ptr->optionsNoEffectHint = !value; break;
    case OPT_HP_ALARM:    gSaveBlock2Ptr->optionsNoHpAlarm = !value; break;
    case OPT_MOTION:      gSaveBlock2Ptr->optionsNoMenuMotion = !value; break;
    case OPT_MAP_NAMES:   gSaveBlock2Ptr->optionsNoMapNames = !value; break;
    case OPT_CLOCK:       gSaveBlock2Ptr->options12Hours = value; break;
    case OPT_MUSIC:
        gSaveBlock2Ptr->optionsMusicVolume = value;
        m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 0x100); // every track works out its volume anew
        break;
    case OPT_MENU_COLOR:
        gSaveBlock2Ptr->optionsMenuColor = value;
        UiKit_SetTheme(&gTourmalineMenuColors[value]);
        break;
    case OPT_FRAME:
        gSaveBlock2Ptr->optionsWindowFrameType = value;
        LoadFrame();
        break;
    case OPT_SOUND:
        gSaveBlock2Ptr->optionsSound = value;
        SetPokemonCryStereo(value);
        break;
    }
}

// ---------------------------------------------------------------- drawing

static void DrawSwitch(s32 y, bool32 on, bool32 chosen)
{
    UiKit_Text(163, y + 1, FONT_SMALL, on ? gUiWhite : gUiGrey, on ? T2(sText_On) : T2(sText_Off));
    UiKit_Chip(188, y + 3, 28, 11, on ? UC_GREEN : UC_DEEP);
    UiKit_Chip(on ? 204 : 189, y + 4, 11, 9, chosen || on ? UC_WHITE : UC_GREY);
}

static void DrawRow(u32 row)
{
    u32 id = sGroups[sMenu->group].options[row], value, i;
    const struct Option *option = &sOptions[id];
    bool32 chosen = row == sMenu->row;
    s32 y = ROW_Y + row * ROW_HEIGHT;
    u8 str[16];

    if (id == OPT_NONE)
        return;
    value = Get(id);
    UiKit_Card(10, y, 220, ROW_HEIGHT - 1, chosen ? UC_ACCENT2 : UC_CARD, chosen ? UC_ACCENT : UC_CARD2);
    UiKit_TextFit(18, y, FONT_NORMAL, chosen ? gUiWhite : gUiGrey, TM_TEXT(option->name[0], option->name[1]), 104);
    switch (option->kind)
    {
    case KIND_SWITCH:
        DrawSwitch(y, value, chosen);
        return;
    case KIND_COLOR:
        UiKit_SetColor(UC_FREE, gTourmalineMenuColors[value].accent);
        for (i = 0; i < option->count; i++)
            UiKit_Gem(138 + i * 10, y + 4, 7, i == value ? UC_FREE : UC_DEEP, i == value ? UC_WHITE : UC_BORDER);
        break;
    case KIND_NUMBER:
        StringCopy(ConvertIntToDecimalStringN(str, value + 1, STR_CONV_MODE_LEFT_ALIGN, 2), sText_Slash);
        ConvertIntToDecimalStringN(str + StringLength(str), option->count, STR_CONV_MODE_LEFT_ALIGN, 2);
        UiKit_TextCenter(176, y + 1, FONT_SMALL, chosen ? gUiWhite : gUiGrey, str, 70);
        break;
    default:
        UiKit_TextCenter(176, y, FONT_NORMAL, chosen ? gUiWhite : gUiGrey, TM_TEXT(option->choices[value][0], option->choices[value][1]), 70);
        break;
    }
    if (chosen)
    {
        UiKit_Text(126, y + 1, FONT_SMALL, gUiGold, sText_ArrowL);
        UiKit_TextRight(226, y + 1, FONT_SMALL, gUiGold, sText_ArrowR);
    }
}

static void Draw(void)
{
    u32 i;
    const struct Option *option = &sOptions[sGroups[sMenu->group].options[sMenu->row]];

    DeactivateAllTextPrinters();
    UiKit_Clear();
    UiKit_Header(T2(sText_Title), NULL);
    UiKit_Text(84, 8, FONT_SMALL, gUiWhite, sText_L);
    UiKit_TextRight(232, 8, FONT_SMALL, gUiWhite, sText_R);
    for (i = 0; i < ARRAY_COUNT(sGroups); i++)
    {
        UiKit_Chip(99 + i * 30, 9, 29, 13, i == sMenu->group ? UC_ACCENT : UC_CARD);
        UiKit_TextCenter(113 + i * 30, 9, FONT_SMALL_NARROW, i == sMenu->group ? gUiDark : gUiGrey, TM_TEXT(sGroups[i].name[0], sGroups[i].name[1]), 28);
    }
    for (i = 0; i < GROUP_ROWS; i++)
        DrawRow(i);
    UiKit_Rect(8, 128, 224, 24, UC_DEEP);
    UiKit_Copy();
    // the sample: with the chosen speed
    AddTextPrinterParameterized4(UI_WIN, FONT_SMALL, 13, 133, 0, 0, gUiWhite, gSaveBlock2Ptr->optionsTextSpeed == OPTIONS_TEXT_SPEED_INSTANT ? TEXT_SKIP_DRAW : GetPlayerTextSpeedDelay(),
                                 TM_TEXT(option->help[0], option->help[1]));
    if (gSaveBlock2Ptr->optionsTextSpeed == OPTIONS_TEXT_SPEED_INSTANT)
        UiKit_Copy();
}

static void DrawFrame(void)
{
    u16 *map = (u16 *)BG_SCREEN_ADDR(28);
    u32 x, y;

    for (y = 0; y < 5; y++)
    {
        for (x = 0; x < 30; x++)
        {
            u32 tile = (y == 0 ? 0 : y == 4 ? 6 : 3) + (x == 0 ? 0 : x == 29 ? 2 : 1);

            map[(15 + y) * 32 + x] = tile == 4 ? TILE_FRAME + 9 : (TILE_FRAME + tile) | (FRAME_PALETTE << 12);
        }
    }
    // everywhere else: an empty tile
    for (y = 0; y < 15; y++)
    {
        for (x = 0; x < 32; x++)
            map[y * 32 + x] = TILE_FRAME + 9;
    }
}

// ---------------------------------------------------------------- the buttons

static u32 CountRows(void)
{
    u32 i;

    for (i = 0; i < GROUP_ROWS && sGroups[sMenu->group].options[i] != OPT_NONE; i++)
        ;
    return i;
}

static void HandleInput(void)
{
    u32 id = sGroups[sMenu->group].options[sMenu->row], rows = CountRows();

    if (JOY_NEW(B_BUTTON | START_BUTTON))
    {
        PlaySE(SE_TM_BACK);
        gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SET;
        UiKit_FadeOut();
        sMenu->state = STATE_LEAVE;
    }
    else if (JOY_NEW(L_BUTTON | R_BUTTON | SELECT_BUTTON))
    {
        PlaySE(SE_TM_TAB);
        sMenu->group = (sMenu->group + (JOY_NEW(L_BUTTON) ? ARRAY_COUNT(sGroups) - 1 : 1)) % ARRAY_COUNT(sGroups);
        sMenu->row = 0;
        Draw();
    }
    else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
    {
        PlaySE(SE_TM_CURSOR);
        sMenu->row = (sMenu->row + (JOY_REPEAT(DPAD_UP) ? rows - 1 : 1)) % rows;
        Draw();
    }
    else if (JOY_REPEAT(DPAD_LEFT | DPAD_RIGHT) || JOY_NEW(A_BUTTON))
    {
        u32 count = sOptions[id].count;
        bool32 back = JOY_REPEAT(DPAD_LEFT) != 0;

        Set(id, (Get(id) + (back ? count - 1 : 1)) % count);
        PlaySE(sOptions[id].kind == KIND_SWITCH ? (Get(id) ? SE_TM_PLUS : SE_TM_MINUS) : back ? SE_TM_MINUS : SE_TM_PLUS);
        Draw();
    }
}

static void CB2_Options(void)
{
    UiKit_Frame();
    if (gPaletteFade.active)
        return;
    switch (sMenu->state)
    {
    case STATE_FADE_IN:
        sMenu->state = STATE_INPUT;
        break;
    case STATE_INPUT:
        HandleInput();
        break;
    case STATE_LEAVE:
        {
            MainCallback back = sMenu->back;

            DeactivateAllTextPrinters();
            UiKit_Close();
            TRY_FREE_AND_SET_NULL(sMenu);
            SetMainCallback2(back);
        }
        break;
    }
}

// gMain.savedCallback: where to go afterwards
void CB2_InitOptionMenu(void)
{
    sMenu = AllocZeroed(sizeof(*sMenu));
    sMenu->back = gMain.savedCallback;
    UiKit_SetArt(&gUiArt_Options);
    UiKit_Open(&gTourmalineMenuColors[gSaveBlock2Ptr->optionsMenuColor]);
    LoadFrame();
    DrawFrame();
    Draw();
    UiKit_Show();
    ShowBg(1);
    SetMainCallback2(CB2_Options);
}
