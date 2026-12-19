#!/usr/bin/env python3
# Tourmaline: adds a LANGUAGE entry to the option menu and shows the whole
# option menu in German or English. Run once from the repo root.
import sys

PATH = "src/option_menu.c"
src = open(PATH, encoding="utf-8").read()
if "MENUITEM_LANGUAGE" in src:
    sys.exit("option_menu.c is already patched")


def rep(old, new, count=1):
    global src
    n = src.count(old)
    if n != count:
        sys.exit(f"expected {count} match(es), found {n}: {old[:60]!r}")
    src = src.replace(old, new)


rep('#include "text_window.h"\n', '#include "text_window.h"\n#include "tourmaline_lang.h"\n')

rep("#define tWindowFrameType data[6]\n",
    "#define tWindowFrameType data[6]\n#define tLanguage data[7]\n")

rep("    MENUITEM_FRAMETYPE,\n    MENUITEM_CANCEL,",
    "    MENUITEM_FRAMETYPE,\n    MENUITEM_LANGUAGE,\n    MENUITEM_CANCEL,")

# Eight rows must fit into the 112 px high list window: rows are 14 px apart.
rep("#define YPOS_TEXTSPEED    (MENUITEM_TEXTSPEED * 16)\n"
    "#define YPOS_BATTLESCENE  (MENUITEM_BATTLESCENE * 16)\n"
    "#define YPOS_BATTLESTYLE  (MENUITEM_BATTLESTYLE * 16)\n"
    "#define YPOS_SOUND        (MENUITEM_SOUND * 16)\n"
    "#define YPOS_BUTTONMODE   (MENUITEM_BUTTONMODE * 16)\n"
    "#define YPOS_FRAMETYPE    (MENUITEM_FRAMETYPE * 16)\n",
    "// Tourmaline: eight rows share the 112 px list window, so a row is 14 px high.\n"
    "#define ROW_HEIGHT 14\n"
    "#define YPOS_TEXTSPEED    (MENUITEM_TEXTSPEED * ROW_HEIGHT)\n"
    "#define YPOS_BATTLESCENE  (MENUITEM_BATTLESCENE * ROW_HEIGHT)\n"
    "#define YPOS_BATTLESTYLE  (MENUITEM_BATTLESTYLE * ROW_HEIGHT)\n"
    "#define YPOS_SOUND        (MENUITEM_SOUND * ROW_HEIGHT)\n"
    "#define YPOS_BUTTONMODE   (MENUITEM_BUTTONMODE * ROW_HEIGHT)\n"
    "#define YPOS_FRAMETYPE    (MENUITEM_FRAMETYPE * ROW_HEIGHT)\n"
    "#define YPOS_LANGUAGE     (MENUITEM_LANGUAGE * ROW_HEIGHT)\n"
    "\n"
    "// The German labels are shorter, so the choices start further left there.\n"
    "#define CHOICES_LEFT  (Tourmaline_IsGerman() ? 72 : 104)\n"
    "#define CHOICES_RIGHT 198\n")

rep("static void ButtonMode_DrawChoices(u8 selection);\n",
    "static void ButtonMode_DrawChoices(u8 selection);\n"
    "static u8 Language_ProcessInput(u8 selection);\n"
    "static void Language_DrawChoices(u8 selection);\n"
    "static void DrawAllChoices(u8 taskId);\n")

# --- strings -----------------------------------------------------------------
G = "{COLOR GREEN}{SHADOW LIGHT_GREEN}"
OLD_STRINGS = src[src.index('static const u8 gText_Option[]'):src.index('static const u16 sOptionMenuText_Pal[]')]
pairs = [
    ("Option", "OPTION", "OPTIONEN", False),
    ("TextSpeedSlow", "SLOW", "LANGSAM", True),
    ("TextSpeedMid", "MID", "MITTEL", True),
    ("TextSpeedFast", "FAST", "SCHNELL", True),
    ("BattleSceneOn", "ON", "AN", True),
    ("BattleSceneOff", "OFF", "AUS", True),
    ("BattleStyleShift", "SHIFT", "WECHSEL", True),
    ("BattleStyleSet", "SET", "FOLGE", True),
    ("SoundMono", "MONO", "MONO", True),
    ("SoundStereo", "STEREO", "STEREO", True),
    ("FrameType", "TYPE", "TYP", True),
]
lines = []
for name, en, de, green in pairs:
    p = G if green else ""
    lines.append(f'static const u8 sText_{name}_EN[] = _("{p}{en}");\n')
    lines.append(f'static const u8 sText_{name}_DE[] = _("{p}{de}");\n')
    lines.append(f'#define gText_{name} TM_TEXT(sText_{name}_EN, sText_{name}_DE)\n')
lines += [
    f'static const u8 gText_FrameTypeNumber[]    = _("{G}");\n',
    f'static const u8 gText_ButtonTypeNormal[]   = _("{G}NORMAL");\n',
    f'static const u8 gText_ButtonTypeLR[]       = _("{G}LR");\n',
    f'static const u8 gText_ButtonTypeLEqualsA[] = _("{G}L=A");\n',
    f'static const u8 gText_LanguageGerman[]     = _("{G}DEUTSCH");\n',
    f'static const u8 gText_LanguageEnglish[]    = _("{G}ENGLISH");\n',
    "\n",
]
rep(OLD_STRINGS, "".join(lines))

rep('''static const u8 *const sOptionMenuItemsNames[MENUITEM_COUNT] =
{
    [MENUITEM_TEXTSPEED]   = COMPOUND_STRING("TEXT SPEED"),
    [MENUITEM_BATTLESCENE] = COMPOUND_STRING("BATTLE SCENE"),
    [MENUITEM_BATTLESTYLE] = COMPOUND_STRING("BATTLE STYLE"),
    [MENUITEM_SOUND]       = COMPOUND_STRING("SOUND"),
    [MENUITEM_BUTTONMODE]  = COMPOUND_STRING("BUTTON MODE"),
    [MENUITEM_FRAMETYPE]   = COMPOUND_STRING("FRAME"),
    [MENUITEM_CANCEL]      = COMPOUND_STRING("CANCEL"),
};
''', '''static const u8 *const sOptionMenuItemsNames[MENUITEM_COUNT] =
{
    [MENUITEM_TEXTSPEED]   = COMPOUND_STRING("TEXT SPEED"),
    [MENUITEM_BATTLESCENE] = COMPOUND_STRING("BATTLE SCENE"),
    [MENUITEM_BATTLESTYLE] = COMPOUND_STRING("BATTLE STYLE"),
    [MENUITEM_SOUND]       = COMPOUND_STRING("SOUND"),
    [MENUITEM_BUTTONMODE]  = COMPOUND_STRING("BUTTON MODE"),
    [MENUITEM_FRAMETYPE]   = COMPOUND_STRING("FRAME"),
    [MENUITEM_LANGUAGE]    = COMPOUND_STRING("LANGUAGE"),
    [MENUITEM_CANCEL]      = COMPOUND_STRING("CANCEL"),
};

static const u8 *const sOptionMenuItemsNames_DE[MENUITEM_COUNT] =
{
    [MENUITEM_TEXTSPEED]   = COMPOUND_STRING("TEXTTEMPO"),
    [MENUITEM_BATTLESCENE] = COMPOUND_STRING("ANIMATION"),
    [MENUITEM_BATTLESTYLE] = COMPOUND_STRING("KAMPFSTIL"),
    [MENUITEM_SOUND]       = COMPOUND_STRING("TON"),
    [MENUITEM_BUTTONMODE]  = COMPOUND_STRING("TASTEN"),
    [MENUITEM_FRAMETYPE]   = COMPOUND_STRING("RAHMEN"),
    [MENUITEM_LANGUAGE]    = COMPOUND_STRING("SPRACHE"),
    [MENUITEM_CANCEL]      = COMPOUND_STRING("ZURÜCK"),
};
''')

# --- setup -------------------------------------------------------------------
rep('''        gTasks[taskId].tWindowFrameType = gSaveBlock2Ptr->optionsWindowFrameType;

        TextSpeed_DrawChoices(gTasks[taskId].tTextSpeed);
        BattleScene_DrawChoices(gTasks[taskId].tBattleSceneOff);
        BattleStyle_DrawChoices(gTasks[taskId].tBattleStyle);
        Sound_DrawChoices(gTasks[taskId].tSound);
        ButtonMode_DrawChoices(gTasks[taskId].tButtonMode);
        FrameType_DrawChoices(gTasks[taskId].tWindowFrameType);
        HighlightOptionMenuItem(gTasks[taskId].tMenuSelection);
''', '''        gTasks[taskId].tWindowFrameType = gSaveBlock2Ptr->optionsWindowFrameType;
        gTasks[taskId].tLanguage = gSaveBlock2Ptr->optionsLanguage;

        DrawAllChoices(taskId);
        HighlightOptionMenuItem(gTasks[taskId].tMenuSelection);
''')

# --- input -------------------------------------------------------------------
rep('''            if (previousOption != gTasks[taskId].tWindowFrameType)
                FrameType_DrawChoices(gTasks[taskId].tWindowFrameType);
            break;
''', '''            if (previousOption != gTasks[taskId].tWindowFrameType)
                FrameType_DrawChoices(gTasks[taskId].tWindowFrameType);
            break;
        case MENUITEM_LANGUAGE:
            previousOption = gTasks[taskId].tLanguage;
            gTasks[taskId].tLanguage = Language_ProcessInput(gTasks[taskId].tLanguage);

            if (previousOption != gTasks[taskId].tLanguage)
            {
                // The menu switches language at once, so every text is drawn again.
                gSaveBlock2Ptr->optionsLanguage = gTasks[taskId].tLanguage;
                DrawHeaderText();
                DrawOptionMenuTexts();
                DrawAllChoices(taskId);
            }
            break;
''')

rep('''    gSaveBlock2Ptr->optionsWindowFrameType = gTasks[taskId].tWindowFrameType;

    BeginNormalPaletteFade''', '''    gSaveBlock2Ptr->optionsWindowFrameType = gTasks[taskId].tWindowFrameType;
    gSaveBlock2Ptr->optionsLanguage = gTasks[taskId].tLanguage;

    BeginNormalPaletteFade''')

rep('''    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(index * 16 + 40, index * 16 + 56));''',
    '''    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(index * ROW_HEIGHT + 40, index * ROW_HEIGHT + 40 + ROW_HEIGHT));''')

# --- choice positions --------------------------------------------------------
rep('''    DrawOptionMenuChoice(gText_TextSpeedSlow, 104, YPOS_TEXTSPEED, styles[0]);

    widthSlow = GetStringWidth(FONT_NORMAL, gText_TextSpeedSlow, 0);
    widthMid = GetStringWidth(FONT_NORMAL, gText_TextSpeedMid, 0);
    widthFast = GetStringWidth(FONT_NORMAL, gText_TextSpeedFast, 0);

    widthMid -= 94;
    xMid = (widthSlow - widthMid - widthFast) / 2 + 104;
    DrawOptionMenuChoice(gText_TextSpeedMid, xMid, YPOS_TEXTSPEED, styles[1]);

    DrawOptionMenuChoice(gText_TextSpeedFast, GetStringRightAlignXOffset(FONT_NORMAL, gText_TextSpeedFast, 198), YPOS_TEXTSPEED, styles[2]);''',
    '''    DrawOptionMenuChoice(gText_TextSpeedSlow, CHOICES_LEFT, YPOS_TEXTSPEED, styles[0]);

    widthSlow = GetStringWidth(FONT_NORMAL, gText_TextSpeedSlow, 0);
    widthMid = GetStringWidth(FONT_NORMAL, gText_TextSpeedMid, 0);
    widthFast = GetStringWidth(FONT_NORMAL, gText_TextSpeedFast, 0);

    // centre the middle choice in the gap between the outer two
    xMid = (CHOICES_LEFT + widthSlow + CHOICES_RIGHT - widthFast - widthMid) / 2;
    DrawOptionMenuChoice(gText_TextSpeedMid, xMid, YPOS_TEXTSPEED, styles[1]);

    DrawOptionMenuChoice(gText_TextSpeedFast, GetStringRightAlignXOffset(FONT_NORMAL, gText_TextSpeedFast, CHOICES_RIGHT), YPOS_TEXTSPEED, styles[2]);''')

for a, b, y in [("gText_BattleSceneOn", "gText_BattleSceneOff", "YPOS_BATTLESCENE"),
                ("gText_BattleStyleShift", "gText_BattleStyleSet", "YPOS_BATTLESTYLE"),
                ("gText_SoundMono", "gText_SoundStereo", "YPOS_SOUND")]:
    rep(f"    DrawOptionMenuChoice({a}, 104, {y}, styles[0]);\n"
        f"    DrawOptionMenuChoice({b}, GetStringRightAlignXOffset(FONT_NORMAL, {b}, 198), {y}, styles[1]);",
        f"    DrawOptionMenuChoice({a}, CHOICES_LEFT, {y}, styles[0]);\n"
        f"    DrawOptionMenuChoice({b}, GetStringRightAlignXOffset(FONT_NORMAL, {b}, CHOICES_RIGHT), {y}, styles[1]);")

rep('''    DrawOptionMenuChoice(gText_FrameType, 104, YPOS_FRAMETYPE, 0);
    DrawOptionMenuChoice(text, 128, YPOS_FRAMETYPE, 1);''',
    '''    DrawOptionMenuChoice(gText_FrameType, CHOICES_LEFT, YPOS_FRAMETYPE, 0);
    DrawOptionMenuChoice(text, CHOICES_LEFT + 24, YPOS_FRAMETYPE, 1);''')

rep('''    DrawOptionMenuChoice(gText_ButtonTypeNormal, 104, YPOS_BUTTONMODE, styles[0]);

    widthNormal = GetStringWidth(FONT_NORMAL, gText_ButtonTypeNormal, 0);
    widthLR = GetStringWidth(FONT_NORMAL, gText_ButtonTypeLR, 0);
    widthLA = GetStringWidth(FONT_NORMAL, gText_ButtonTypeLEqualsA, 0);

    widthLR -= 94;
    xLR = (widthNormal - widthLR - widthLA) / 2 + 104;
    DrawOptionMenuChoice(gText_ButtonTypeLR, xLR, YPOS_BUTTONMODE, styles[1]);

    DrawOptionMenuChoice(gText_ButtonTypeLEqualsA, GetStringRightAlignXOffset(FONT_NORMAL, gText_ButtonTypeLEqualsA, 198), YPOS_BUTTONMODE, styles[2]);
}
''', '''    DrawOptionMenuChoice(gText_ButtonTypeNormal, CHOICES_LEFT, YPOS_BUTTONMODE, styles[0]);

    widthNormal = GetStringWidth(FONT_NORMAL, gText_ButtonTypeNormal, 0);
    widthLR = GetStringWidth(FONT_NORMAL, gText_ButtonTypeLR, 0);
    widthLA = GetStringWidth(FONT_NORMAL, gText_ButtonTypeLEqualsA, 0);

    xLR = (CHOICES_LEFT + widthNormal + CHOICES_RIGHT - widthLA - widthLR) / 2;
    DrawOptionMenuChoice(gText_ButtonTypeLR, xLR, YPOS_BUTTONMODE, styles[1]);

    DrawOptionMenuChoice(gText_ButtonTypeLEqualsA, GetStringRightAlignXOffset(FONT_NORMAL, gText_ButtonTypeLEqualsA, CHOICES_RIGHT), YPOS_BUTTONMODE, styles[2]);
}

static u8 Language_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        selection ^= 1;
        sArrowPressed = TRUE;
    }

    return selection;
}

static void Language_DrawChoices(u8 selection)
{
    u8 styles[2];

    styles[TOURMALINE_LANG_DE] = 0;
    styles[TOURMALINE_LANG_EN] = 0;
    styles[selection] = 1;

    DrawOptionMenuChoice(gText_LanguageGerman, CHOICES_LEFT, YPOS_LANGUAGE, styles[TOURMALINE_LANG_DE]);
    DrawOptionMenuChoice(gText_LanguageEnglish, GetStringRightAlignXOffset(FONT_NORMAL, gText_LanguageEnglish, CHOICES_RIGHT), YPOS_LANGUAGE, styles[TOURMALINE_LANG_EN]);
}

static void DrawAllChoices(u8 taskId)
{
    TextSpeed_DrawChoices(gTasks[taskId].tTextSpeed);
    BattleScene_DrawChoices(gTasks[taskId].tBattleSceneOff);
    BattleStyle_DrawChoices(gTasks[taskId].tBattleStyle);
    Sound_DrawChoices(gTasks[taskId].tSound);
    ButtonMode_DrawChoices(gTasks[taskId].tButtonMode);
    FrameType_DrawChoices(gTasks[taskId].tWindowFrameType);
    Language_DrawChoices(gTasks[taskId].tLanguage);
}
''')

rep('''    for (i = 0; i < MENUITEM_COUNT; i++)
        AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, sOptionMenuItemsNames[i], 8, (i * 16) + 1, TEXT_SKIP_DRAW, NULL);''',
    '''    for (i = 0; i < MENUITEM_COUNT; i++)
        AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, TM_TEXT(sOptionMenuItemsNames[i], sOptionMenuItemsNames_DE[i]), 8, (i * ROW_HEIGHT) + 1, TEXT_SKIP_DRAW, NULL);''')

open(PATH, "w", encoding="utf-8").write(src)
print("option_menu.c patched")
