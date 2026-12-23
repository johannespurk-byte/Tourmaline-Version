#!/usr/bin/env python3
"""Tourmaline: the option BATTLE TEXT (fast / normal / press A). Run from the repository root."""


def patch(path, old, new, count=1):
    s = open(path, encoding='utf-8').read()
    assert old in s, (path, old[:70])
    s = s.replace(old, new, count)
    open(path, 'w', encoding='utf-8').write(s)


def done(path, marker):
    return marker in open(path, encoding='utf-8').read()


# ------------------------------------------------ the save field and its values
p = 'include/global.h'
if not done(p, 'optionsBattleText'):
    patch(p, '''             u16 tourmalineDifficulty:2; // Tourmaline: TM_DIFFICULTY_NORMAL/HARD/EXTREME
             //u16 padding2;''', '''             u16 tourmalineDifficulty:2; // Tourmaline: TM_DIFFICULTY_NORMAL/HARD/EXTREME
    /*0x16*/ u16 optionsBattleText:2; // Tourmaline: OPTIONS_BATTLE_TEXT_[NORMAL/FAST/BUTTON]
             u16 padding2:14;''')
p = 'include/constants/global.h'
if not done(p, 'OPTIONS_BATTLE_TEXT_NORMAL'):
    patch(p, '#define OPTIONS_BATTLE_STYLE_SET 1\n', '''#define OPTIONS_BATTLE_STYLE_SET 1

// Tourmaline: how battle text moves on (gSaveBlock2Ptr->optionsBattleText)
#define OPTIONS_BATTLE_TEXT_NORMAL 0 // like the original game: about one second, or A
#define OPTIONS_BATTLE_TEXT_FAST   1 // half as long
#define OPTIONS_BATTLE_TEXT_BUTTON 2 // every message waits for A or B
''')
p = 'src/new_game.c'
if not done(p, 'optionsBattleText'):
    patch(p, '    gSaveBlock2Ptr->optionsBattleSceneOff = FALSE;\n',
          '    gSaveBlock2Ptr->optionsBattleSceneOff = FALSE;\n    gSaveBlock2Ptr->optionsBattleText = OPTIONS_BATTLE_TEXT_NORMAL;\n')

# ------------------------------------------------ text.c: the waits in battles
p = 'src/text.c'
if not done(p, 'Tourmaline_GetBattleTextMode'):
    patch(p, 'u32 GetPlayerTextSpeed(void)\n{', '''// Tourmaline: the option BATTLE TEXT
u32 Tourmaline_GetBattleTextMode(void)
{
    if (gSaveBlock2Ptr->optionsBattleText > OPTIONS_BATTLE_TEXT_BUTTON)
        gSaveBlock2Ptr->optionsBattleText = OPTIONS_BATTLE_TEXT_NORMAL;
    return gSaveBlock2Ptr->optionsBattleText;
}

// Tourmaline: TRUE while battle text moves on by itself (not with BATTLE TEXT = PRESS A)
static bool32 BattleTextMovesOn(void)
{
    return gMain.inBattle && Tourmaline_GetBattleTextMode() != OPTIONS_BATTLE_TEXT_BUTTON;
}

u32 GetPlayerTextSpeed(void)
{''')
    patch(p, '''    // Tourmaline: battle text scrolls on a little sooner
    if (textPrinter->autoScrollDelay >= (gMain.inBattle ? 30 : NUM_FRAMES_AUTO_SCROLL_DELAY))''',
          '''    // Tourmaline: battle text scrolls on after the time of the option BATTLE TEXT
    u32 delay = NUM_FRAMES_AUTO_SCROLL_DELAY;
    if (gMain.inBattle)
        delay = (Tourmaline_GetBattleTextMode() == OPTIONS_BATTLE_TEXT_FAST) ? 30 : 60;
    if (textPrinter->autoScrollDelay >= delay)''')
    patch(p, '''bool32 TextPrinterWaitWithDownArrow(struct TextPrinter *textPrinter)
{
    bool32 result = FALSE;
    // Tourmaline: in battles, text that runs past the box scrolls on by itself
    if (gTextFlags.autoScroll != 0 || AUTO_SCROLL_TEXT || gMain.inBattle)
    {
        result = TextPrinterWaitAutoMode(textPrinter);

        if (AUTO_SCROLL_TEXT || gMain.inBattle)''', '''bool32 TextPrinterWaitWithDownArrow(struct TextPrinter *textPrinter)
{
    bool32 result = FALSE;
    // Tourmaline: in battles, text that runs past the box scrolls on by itself
    // (unless the option BATTLE TEXT is PRESS A)
    if (gTextFlags.autoScroll != 0 || AUTO_SCROLL_TEXT || BattleTextMovesOn())
    {
        result = TextPrinterWaitAutoMode(textPrinter);

        if (AUTO_SCROLL_TEXT || BattleTextMovesOn())''')
    patch(p, '''bool32 TextPrinterWait(struct TextPrinter *textPrinter)
{
    bool32 result = FALSE;
    // Tourmaline: in battles, text that runs past the box scrolls on by itself
    if (gTextFlags.autoScroll != 0 || AUTO_SCROLL_TEXT || gMain.inBattle)
    {
        result = TextPrinterWaitAutoMode(textPrinter);

        if (AUTO_SCROLL_TEXT || gMain.inBattle)
            SetResultWithButtonPress(&result);
    }
    else
    {
        SetResultWithButtonPress(&result);
    }
    return result;
}''', '''bool32 TextPrinterWait(struct TextPrinter *textPrinter)
{
    bool32 result = FALSE;
    // Tourmaline: in battles, text that runs past the box scrolls on by itself
    if (gTextFlags.autoScroll != 0 || AUTO_SCROLL_TEXT || BattleTextMovesOn())
    {
        result = TextPrinterWaitAutoMode(textPrinter);

        if (AUTO_SCROLL_TEXT || BattleTextMovesOn())
            SetResultWithButtonPress(&result);
    }
    else if (gMain.inBattle && textPrinter->printerTemplate.type == WINDOW_TEXT_PRINTER)
    {
        // Tourmaline: BATTLE TEXT = PRESS A: the message stays with a down arrow until A or B
        TextPrinterDrawDownArrow(textPrinter);
        SetResultWithButtonPress(&result);
        if (result)
            TextPrinterClearDownArrow(textPrinter);
    }
    else
    {
        SetResultWithButtonPress(&result);
    }
    return result;
}''')
p = 'include/text.h'
if not done(p, 'Tourmaline_GetBattleTextMode'):
    patch(p, 'u32 GetPlayerTextSpeed(void);', 'u32 GetPlayerTextSpeed(void);\nu32 Tourmaline_GetBattleTextMode(void);')

# ------------------------------------------------ battle_message.c: every message waits for A
p = 'src/battle_message.c'
if not done(p, 'sTourmalineWaitText'):
    patch(p, 'void BattlePutTextOnWindow(const u8 *text, u8 windowId)\n{', '''// Tourmaline: BATTLE TEXT = PRESS A: a battle message gets a wait for A or B at its end, unless it
// already waits (\\\\p) or asks a question (then a Yes/No box follows)
static EWRAM_DATA u8 sTourmalineWaitText[400] = {0};

static const u8 *Tourmaline_AddBattleTextWait(const u8 *text)
{
    u32 len = StringLength(text);

    if (len == 0 || len + 3 > sizeof(sTourmalineWaitText))
        return text;
    if (text[len - 1] == CHAR_PROMPT_CLEAR || text[len - 1] == CHAR_PROMPT_SCROLL || text[len - 1] == CHAR_QUESTION_MARK)
        return text;
    memcpy(sTourmalineWaitText, text, len);
    sTourmalineWaitText[len] = EXT_CTRL_CODE_BEGIN;
    sTourmalineWaitText[len + 1] = EXT_CTRL_CODE_PAUSE_UNTIL_PRESS;
    sTourmalineWaitText[len + 2] = EOS;
    return sTourmalineWaitText;
}

void BattlePutTextOnWindow(const u8 *text, u8 windowId)
{''')
    patch(p, '''    if (HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED) || gTestRunnerEnabled || (HasAnyBattleFlags(BATTLE_TYPE_POKEDUDE) && windowId != B_WIN_OAK_OLD_MAN))
        gTextFlags.autoScroll = TRUE;
    else
        gTextFlags.autoScroll = FALSE;
''', '''    if (HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED) || gTestRunnerEnabled || (HasAnyBattleFlags(BATTLE_TYPE_POKEDUDE) && windowId != B_WIN_OAK_OLD_MAN))
        gTextFlags.autoScroll = TRUE;
    else
        gTextFlags.autoScroll = FALSE;

    if (windowId == B_WIN_MSG && !gTextFlags.autoScroll && Tourmaline_GetBattleTextMode() == OPTIONS_BATTLE_TEXT_BUTTON)
        printerTemplate.currentChar = Tourmaline_AddBattleTextWait(printerTemplate.currentChar);
''')

# ------------------------------------------------ battle_script_commands.c: the pauses after messages
p = 'src/battle_script_commands.c'
if not done(p, 'OPTIONS_BATTLE_TEXT_NORMAL'):
    patch(p, '''            u16 toWait = cmd->time;
            if (gTestRunnerHeadless)''', '''            u16 toWait = cmd->time;
            // Tourmaline: BATTLE TEXT = NORMAL waits as long as the original game
            if (Tourmaline_GetBattleTextMode() == OPTIONS_BATTLE_TEXT_NORMAL && !HasAnyBattleFlags(BATTLE_TYPE_LINK))
                toWait *= 2;
            if (gTestRunnerHeadless)''')

# ------------------------------------------------ option_menu.c: the new row
p = 'src/option_menu.c'
if not done(p, 'MENUITEM_BATTLETEXT'):
    patch(p, '#define tLanguage data[7]\n', '#define tLanguage data[7]\n#define tBattleText data[8]\n')
    patch(p, '    MENUITEM_BATTLESCENE,\n    MENUITEM_SOUND,', '    MENUITEM_BATTLESCENE,\n    MENUITEM_BATTLETEXT,\n    MENUITEM_SOUND,')
    patch(p, '''// Tourmaline: eight rows share the 112 px list window, so a row is 14 px high.
#define ROW_HEIGHT 14''', '''// Tourmaline: nine rows share the 120 px list window, so a row is 13 px high.
#define ROW_HEIGHT 13''')
    patch(p, '#define YPOS_BATTLESCENE  (MENUITEM_BATTLESCENE * ROW_HEIGHT)\n',
          '#define YPOS_BATTLESCENE  (MENUITEM_BATTLESCENE * ROW_HEIGHT)\n#define YPOS_BATTLETEXT   (MENUITEM_BATTLETEXT * ROW_HEIGHT)\n')
    patch(p, 'static void Followers_DrawChoices(u8 selection);\n',
          'static void Followers_DrawChoices(u8 selection);\nstatic u8 BattleText_ProcessInput(u8 selection);\nstatic void BattleText_DrawChoices(u8 selection);\n')
    patch(p, 'static const u8 gText_LanguageGerman[]', '''static const u8 sText_BattleTextFast_EN[]   = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}FAST");
static const u8 sText_BattleTextFast_DE[]   = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}SCHNELL");
static const u8 sText_BattleTextNormal_EN[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}NORMAL");
static const u8 sText_BattleTextNormal_DE[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}NORMAL");
static const u8 sText_BattleTextButton_EN[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}PRESS A");
static const u8 sText_BattleTextButton_DE[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}MIT A");
static const u8 gText_LanguageGerman[]''')
    patch(p, '    [MENUITEM_BATTLESCENE] = COMPOUND_STRING("BATTLE SCENE"),\n',
          '    [MENUITEM_BATTLESCENE] = COMPOUND_STRING("BATTLE SCENE"),\n    [MENUITEM_BATTLETEXT]  = COMPOUND_STRING("BATTLE TEXT"),\n')
    patch(p, '    [MENUITEM_BATTLESCENE] = COMPOUND_STRING("ANIMATION"),\n',
          '    [MENUITEM_BATTLESCENE] = COMPOUND_STRING("ANIMATION"),\n    [MENUITEM_BATTLETEXT]  = COMPOUND_STRING("KAMPFTEXT"),\n')
    # the list window grows by one tile row upwards; the frame tiles move behind it
    patch(p, '''        .tilemapTop = 5,
        .width = 26,
        .height = 14,''', '''        .tilemapTop = 4,
        .width = 26,
        .height = 15,''')
    s = open(p, encoding='utf-8').read()
    s = s.replace('0x120, 0x1A2)', '0x120, 0x1C0)')
    for old, new in (('0x1A2\n', '0x1C0\n'), ('0x1A3\n', '0x1C1\n'), ('0x1A4\n', '0x1C2\n'), ('0x1A5\n', '0x1C3\n'),
                     ('0x1A7\n', '0x1C5\n'), ('0x1A8\n', '0x1C6\n'), ('0x1A9\n', '0x1C7\n'), ('0x1AA\n', '0x1C8\n')):
        s = s.replace('#define TILE_' + {'0x1A2\n': 'TOP_CORNER_L ', '0x1A3\n': 'TOP_EDGE     ', '0x1A4\n': 'TOP_CORNER_R ',
                                       '0x1A5\n': 'LEFT_EDGE    ', '0x1A7\n': 'RIGHT_EDGE   ', '0x1A8\n': 'BOT_CORNER_L ',
                                       '0x1A9\n': 'BOT_EDGE     ', '0x1AA\n': 'BOT_CORNER_R '}[old] + old,
                      '#define TILE_' + {'0x1A2\n': 'TOP_CORNER_L ', '0x1A3\n': 'TOP_EDGE     ', '0x1A4\n': 'TOP_CORNER_R ',
                                       '0x1A5\n': 'LEFT_EDGE    ', '0x1A7\n': 'RIGHT_EDGE   ', '0x1A8\n': 'BOT_CORNER_L ',
                                       '0x1A9\n': 'BOT_EDGE     ', '0x1AA\n': 'BOT_CORNER_R '}[old] + new)
    open(p, 'w', encoding='utf-8').write(s)
    patch(p, '''    FillBgTilemapBufferRect(1, TILE_BOT_CORNER_L,  1,  3,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_EDGE,      2,  3, 27,  1,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_CORNER_R, 28,  3,  1,  1,  7);

    // Draw options list window frame
    FillBgTilemapBufferRect(1, TILE_TOP_CORNER_L,  1,  4,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_TOP_EDGE,      2,  4, 26,  1,  7);
    FillBgTilemapBufferRect(1, TILE_TOP_CORNER_R, 28,  4,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_LEFT_EDGE,     1,  5,  1, 18,  7);
    FillBgTilemapBufferRect(1, TILE_RIGHT_EDGE,   28,  5,  1, 18,  7);''', '''    // Tourmaline: one line divides the title from the list below it
    FillBgTilemapBufferRect(1, TILE_LEFT_EDGE,     1,  3,  1,  1,  7);
    FillBgTilemapBufferRect(1, TILE_BOT_EDGE,      2,  3, 26,  1,  7);
    FillBgTilemapBufferRect(1, TILE_RIGHT_EDGE,   28,  3,  1,  1,  7);

    // Draw options list window frame
    FillBgTilemapBufferRect(1, TILE_LEFT_EDGE,     1,  4,  1, 15,  7);
    FillBgTilemapBufferRect(1, TILE_RIGHT_EDGE,   28,  4,  1, 15,  7);''')
    patch(p, 'index * ROW_HEIGHT + 40, index * ROW_HEIGHT + 40 + ROW_HEIGHT', 'index * ROW_HEIGHT + 32, index * ROW_HEIGHT + 32 + ROW_HEIGHT')
    patch(p, '        gTasks[taskId].tLanguage = gSaveBlock2Ptr->optionsLanguage;\n',
          '        gTasks[taskId].tLanguage = gSaveBlock2Ptr->optionsLanguage;\n        gTasks[taskId].tBattleText = Tourmaline_GetBattleTextMode();\n')
    patch(p, '''        case MENUITEM_SOUND:
            previousOption = gTasks[taskId].tSound;''', '''        case MENUITEM_BATTLETEXT:
            previousOption = gTasks[taskId].tBattleText;
            gTasks[taskId].tBattleText = BattleText_ProcessInput(gTasks[taskId].tBattleText);

            if (previousOption != gTasks[taskId].tBattleText)
                BattleText_DrawChoices(gTasks[taskId].tBattleText);
            break;
        case MENUITEM_SOUND:
            previousOption = gTasks[taskId].tSound;''')
    patch(p, '    gSaveBlock2Ptr->optionsLanguage = gTasks[taskId].tLanguage;\n\n',
          '    gSaveBlock2Ptr->optionsLanguage = gTasks[taskId].tLanguage;\n    gSaveBlock2Ptr->optionsBattleText = gTasks[taskId].tBattleText;\n\n')
    patch(p, 'static void Followers_DrawChoices(u8 selection)\n{', '''// Tourmaline: BATTLE TEXT, from left to right FAST, NORMAL, PRESS A
static const u8 sBattleTextOrder[] = { OPTIONS_BATTLE_TEXT_FAST, OPTIONS_BATTLE_TEXT_NORMAL, OPTIONS_BATTLE_TEXT_BUTTON };

static u8 BattleText_ProcessInput(u8 selection)
{
    u32 i, pos = 1;

    for (i = 0; i < ARRAY_COUNT(sBattleTextOrder); i++)
    {
        if (sBattleTextOrder[i] == selection)
            pos = i;
    }
    if (JOY_NEW(DPAD_RIGHT))
    {
        pos = (pos + 1) % ARRAY_COUNT(sBattleTextOrder);
        sArrowPressed = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        pos = (pos + ARRAY_COUNT(sBattleTextOrder) - 1) % ARRAY_COUNT(sBattleTextOrder);
        sArrowPressed = TRUE;
    }
    return sBattleTextOrder[pos];
}

static void BattleText_DrawChoices(u8 selection)
{
    const u8 *text;
    s32 width;

    switch (selection)
    {
    case OPTIONS_BATTLE_TEXT_FAST:
        text = TM_TEXT(sText_BattleTextFast_EN, sText_BattleTextFast_DE);
        break;
    case OPTIONS_BATTLE_TEXT_BUTTON:
        text = TM_TEXT(sText_BattleTextButton_EN, sText_BattleTextButton_DE);
        break;
    default:
        text = TM_TEXT(sText_BattleTextNormal_EN, sText_BattleTextNormal_DE);
        break;
    }

    // one choice at a time, between two arrows (like TEXT SPEED)
    FillWindowPixelRect(WIN_OPTIONS, PIXEL_FILL(1), CHOICES_LEFT, YPOS_BATTLETEXT, CHOICES_RIGHT + 8 - CHOICES_LEFT, ROW_HEIGHT);
    width = GetStringWidth(FONT_NORMAL, text, 0);
    DrawOptionMenuChoice(sText_ArrowLeft, CHOICES_LEFT, YPOS_BATTLETEXT, 0);
    DrawOptionMenuChoice(text, (CHOICES_LEFT + CHOICES_RIGHT - width) / 2, YPOS_BATTLETEXT, 1);
    DrawOptionMenuChoice(sText_ArrowRight, GetStringRightAlignXOffset(FONT_NORMAL, sText_ArrowRight, CHOICES_RIGHT), YPOS_BATTLETEXT, 0);
}

static void Followers_DrawChoices(u8 selection)
{''')
    patch(p, '    BattleScene_DrawChoices(gTasks[taskId].tBattleSceneOff);\n    Sound_DrawChoices',
          '    BattleScene_DrawChoices(gTasks[taskId].tBattleSceneOff);\n    BattleText_DrawChoices(gTasks[taskId].tBattleText);\n    Sound_DrawChoices')
print('battle text ok')
