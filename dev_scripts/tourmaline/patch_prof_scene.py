#!/usr/bin/env python3
"""Tourmaline: the new scene with PROF. ZEDER (src/main_menu.c).

 - a name box with "PROF. ZEDER" above the text box while he speaks
 - a new part in the middle: the legend of the Tourmaline, while night falls
 - the scene stays at night after the naming screen (the crystal glows)
 - the character builder: a title, a RANDOM row, its own music, and the question
   "Do you want to look like this?" before it closes
 - autopilot scenarios 14 (German) and 15 (English) play the scene and dump the screen
Run from the repository root after make_prof_texts.py. Writes nothing if a step fails.
"""
import sys

files = {}
def load(p):
    if p not in files:
        files[p] = open(p, encoding='utf-8').read()
    return files[p]
def sub(p, old, new, count=1):
    n = load(p).count(old)
    if n != count:
        sys.exit(f'{p}: expected {count} match, found {n}:\n{old[:300]}')
    files[p] = files[p].replace(old, new)

MM = 'src/main_menu.c'
if 'Tourmaline_ShowNameBox' in load(MM):
    sys.exit('already patched')

# ---------------------------------------------------------------- declarations
sub('include/strings.h', 'extern const u8 gText_Birch_MainSpeech_DE[];\n', '''extern const u8 gText_Birch_MainSpeech_DE[];
extern const u8 gText_Birch_Legend[];
extern const u8 gText_Birch_Legend_DE[];
extern const u8 gText_Birch_LookOk[];
extern const u8 gText_Birch_LookOk_DE[];
extern const u8 gText_Birch_LookAgain[];
extern const u8 gText_Birch_LookAgain_DE[];
''')
sub(MM, 'static void Task_NewGameBirchSpeech_ReturnFromNamingScreenShowTextbox(u8);\n',
    '''static void Task_NewGameBirchSpeech_ReturnFromNamingScreenShowTextbox(u8);
static void Task_Tourmaline_Legend(u8);
static void Task_Tourmaline_BuilderAskLook(u8);
static void Task_Tourmaline_BuilderLookYesNo(u8);
static void Tourmaline_ShowNameBox(void);
static void Tourmaline_HideNameBox(void);
''')

# ---------------------------------------------------------------- the name box
sub(MM, '// ---------------------------------------------------------------- Tourmaline: language menu\n', '''// ---------------------------------------------------------------- Tourmaline: name box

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
''')
sub(MM, '''    AddBirchSpeechObjects(taskId);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    gTasks[taskId].tBG1HOFS = 0;''', '''    AddBirchSpeechObjects(taskId);
    sNameBoxWindowId = WINDOW_NONE;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    gTasks[taskId].tBG1HOFS = 0;''')
sub(MM, '            StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_Welcome, gText_Birch_Welcome_DE));\n',
    '            Tourmaline_ShowNameBox();\n            StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_Welcome, gText_Birch_Welcome_DE));\n')

# ---------------------------------------------------------------- the legend
sub(MM, '''        StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_MainSpeech, gText_Birch_MainSpeech_DE));
        AddTextPrinterForMessage(TRUE);
        gTasks[taskId].func = Task_NewGameBirchSpeech_AndYouAre;''', '''        StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_MainSpeech, gText_Birch_MainSpeech_DE));
        AddTextPrinterForMessage(TRUE);
        gTasks[taskId].func = Task_Tourmaline_Legend;''')
sub(MM, '#define tState data[0]\n\nstatic void Task_NewGameBirchSpeechSub_InitPokeBall', '''// Tourmaline: the sun goes down while PROF. ZEDER tells the legend of the Tourmaline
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

static void Task_NewGameBirchSpeechSub_InitPokeBall''')
sub(MM, '''        NewGameBirchSpeech_StartFadeOutTarget1InTarget2(taskId, 2);
        NewGameBirchSpeech_StartFadePlatformIn(taskId, 1);
        Tourmaline_StartSceneMood(MOOD_NIGHT);
''', '''        NewGameBirchSpeech_StartFadeOutTarget1InTarget2(taskId, 2);
        NewGameBirchSpeech_StartFadePlatformIn(taskId, 1);
        Tourmaline_StartSceneMood(MOOD_NIGHT);
        Tourmaline_HideNameBox();
''')

# ---------------------------------------------------------------- the character builder
sub(MM, '    BUILDER_ROW_BOTTOM,\n    BUILDER_ROW_DONE,\n', '    BUILDER_ROW_BOTTOM,\n    BUILDER_ROW_RANDOM,\n    BUILDER_ROW_DONE,\n')
sub(MM, '#define BUILDER_ROW_HEIGHT   12\n', '#define BUILDER_ROW_HEIGHT   9\n#define BUILDER_ROWS_Y       13  // below the title\n')
sub(MM, '    [BUILDER_ROW_BOTTOM] = COMPOUND_STRING("BOTTOM"),\n', '    [BUILDER_ROW_BOTTOM] = COMPOUND_STRING("BOTTOM"),\n    [BUILDER_ROW_RANDOM] = COMPOUND_STRING("RANDOM"),\n')
sub(MM, '    [BUILDER_ROW_BOTTOM] = COMPOUND_STRING("HOSE"),\n', '    [BUILDER_ROW_BOTTOM] = COMPOUND_STRING("HOSE"),\n    [BUILDER_ROW_RANDOM] = COMPOUND_STRING("ZUFALL"),\n')
sub(MM, '''    case BUILDER_ROW_DONE:
        return 0;''', '''    case BUILDER_ROW_RANDOM:
    case BUILDER_ROW_DONE:
        return 0;''')
sub(MM, '''static void Builder_DrawRows(void)
{
    static const u8 sColors[3] = {1, 2, 3};
    u8 *str;
    u32 row;

    FillWindowPixelBuffer(sBuilder->windowId, PIXEL_FILL(1));
    for (row = 0; row < BUILDER_ROW_COUNT; row++)
    {
        u32 y = 1 + row * BUILDER_ROW_HEIGHT;''', '''static void Builder_DrawRows(void)
{
    static const u8 sColors[3] = {TEXT_COLOR_TRANSPARENT, 2, 3};
    const u8 *title = TM_TEXT(COMPOUND_STRING("YOUR LOOK"), COMPOUND_STRING("DEIN AUSSEHEN"));
    u8 *str;
    u32 row;

    FillWindowPixelBuffer(sBuilder->windowId, PIXEL_FILL(1));
    AddTextPrinterParameterized3(sBuilder->windowId, FONT_SMALL, (13 * 8 - GetStringWidth(FONT_SMALL, title, 0)) / 2, 1,
                                 sColors, TEXT_SKIP_DRAW, title);
    FillWindowPixelRect(sBuilder->windowId, PIXEL_FILL(3), 4, 13, 13 * 8 - 8, 1);
    for (row = 0; row < BUILDER_ROW_COUNT; row++)
    {
        u32 y = BUILDER_ROWS_Y + row * BUILDER_ROW_HEIGHT;''')
sub(MM, '''        if (row != BUILDER_ROW_DONE)
        {
            str = StringCopy(gStringVar4, COMPOUND_STRING("{LEFT_ARROW}"));''', '''        if (Builder_GetValueCount(row) != 0)
        {
            str = StringCopy(gStringVar4, COMPOUND_STRING("{LEFT_ARROW}"));''')
sub(MM, '''    sBuilder->windowId = AddWindow(&sBuilderWindowTemplate);
    DrawMainMenuWindowBorder(&sBuilderWindowTemplate, 0xF3);
    PutWindowTilemap(sBuilder->windowId);
    Builder_DrawRows();
    CopyWindowToVram(sBuilder->windowId, COPYWIN_FULL);
''', '    Builder_OpenPanel();\n')
sub(MM, '''static void Builder_Start(u8 taskId)
{''', '''// a new look from every row: head, outfit and all colours
static void Builder_Randomize(void)
{
    u32 row;

    for (row = 0; row < BUILDER_ROW_RANDOM; row++)
        *Builder_GetValuePtr(row) = Random() % Builder_GetValueCount(row);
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
{''')
sub(MM, '''    u8 *value;

    if (++sBuilder->timer >= BUILDER_TURN_FRAMES)
    {
        sBuilder->timer = 0;
        Builder_SetFacing((sBuilder->facing + 1) % 4);
    }
''', '''    u8 *value;

    RunTextPrinters(); // PROF. ZEDER may still be talking
    Builder_Turn();
''')
sub(MM, '''    else if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT) && count != 0)
    {
        value = Builder_GetValuePtr(row);''', '''    else if (row == BUILDER_ROW_RANDOM && JOY_NEW(A_BUTTON | DPAD_LEFT | DPAD_RIGHT))
    {
        Builder_Randomize();
        PlaySE(SE_BALL_OPEN);
        Builder_DrawRows();
        Builder_UpdatePreview(taskId);
    }
    else if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT) && count != 0)
    {
        value = Builder_GetValuePtr(row);''')
sub(MM, '''        PlayerCustom_SetLook(&sBuilder->look); // also sets the player's gender from the chosen head
        NewGameBirchSpeech_ClearGenderWindow(sBuilder->windowId, TRUE);
        RemoveWindow(sBuilder->windowId);
        Builder_Destroy();
        gSprites[gTasks[taskId].tPlayerSpriteId].x = 180;
        gTasks[taskId].func = Task_NewGameBirchSpeech_WhatsYourName;
    }
}
''', '''        PlayerCustom_SetLook(&sBuilder->look); // also sets the player's gender from the chosen head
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
''')
sub(MM, '''    if (!RunTextPrintersAndIsPrinter0Active())
    {
        Builder_Start(taskId);
        gTasks[taskId].func = Task_NewGameBirchSpeech_Builder;''', '''    if (!RunTextPrintersAndIsPrinter0Active())
    {
        Builder_Start(taskId);
        PlayBGM(MUS_TM_BUILDER);
        gTasks[taskId].func = Task_NewGameBirchSpeech_Builder;''')

# ---------------------------------------------------------------- naming screen and the end
sub(MM, '''        FreeAllWindowBuffers();
        FreeAndDestroyMonPicSprite(gTasks[taskId].tLotadSpriteId);
        NewGameBirchSpeech_SetDefaultPlayerName''', '''        FreeAllWindowBuffers();
        sNameBoxWindowId = WINDOW_NONE;
        FreeAndDestroyMonPicSprite(gTasks[taskId].tLotadSpriteId);
        NewGameBirchSpeech_SetDefaultPlayerName''')
sub(MM, '''    InitWindows(sNewGameBirchSpeechTextWindows);
    LoadMainMenuWindowFrameTiles(0, 0xF3);
    LoadMessageBoxGfx(0, BIRCH_DLG_BASE_TILE_NUM, BG_PLTT_ID(15));
    PutWindowTilemap(0);
    CopyWindowToVram(0, COPYWIN_FULL);
}''', '''    InitWindows(sNewGameBirchSpeechTextWindows);
    sNameBoxWindowId = WINDOW_NONE;
    LoadMainMenuWindowFrameTiles(0, 0xF3);
    LoadMessageBoxGfx(0, BIRCH_DLG_BASE_TILE_NUM, BG_PLTT_ID(15));
    PutWindowTilemap(0);
    CopyWindowToVram(0, COPYWIN_FULL);
}''')
sub(MM, '''        DrawDialogFrameWithCustomTile(0, TRUE, BIRCH_DLG_BASE_TILE_NUM);
        gTasks[taskId].func = Task_NewGameBirchSpeech_SoItsPlayerName;''', '''        DrawDialogFrameWithCustomTile(0, TRUE, BIRCH_DLG_BASE_TILE_NUM);
        Tourmaline_ShowNameBox();
        gTasks[taskId].func = Task_NewGameBirchSpeech_SoItsPlayerName;''')
sub(MM, '''        NewGameBirchSpeech_StartFadePlatformOut(taskId, 1);
        Tourmaline_StartSceneMood(MOOD_DUSK);
        NewGameBirchSpeech_ClearWindow(0);''', '''        NewGameBirchSpeech_StartFadePlatformOut(taskId, 1);
        NewGameBirchSpeech_ClearWindow(0);''')
sub(MM, '''            spriteId = gTasks[taskId].tPlayerSpriteId;
            gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_NORMAL;''', '''            Tourmaline_HideNameBox();
            spriteId = gTasks[taskId].tPlayerSpriteId;
            gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_NORMAL;''')

# ---------------------------------------------------------------- autopilot: the scene on its own
files[MM] = load(MM).rstrip('\n') + '''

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
'''

# ---------------------------------------------------------------- the autopilot scenario
AH = 'include/tourmaline_autopilot.h'
sub(AH, 'void Autopilot_NewGame(void);\n', '''void Autopilot_NewGame(void);
void Autopilot_StartProfessorScene(void);
bool32 Autopilot_InMainMenu(void);
bool32 Autopilot_InBuilder(void);
u32 Autopilot_ProfStep(void);
''')
AP = 'src/tourmaline_autopilot.c'
sub(AP, 'enum { AP_BOOT, AP_WAIT_OW, AP_RAID, AP_WARP, AP_DOOR, AP_FUZZ, AP_OPTIONS, AP_DONE };',
    'enum { AP_BOOT, AP_WAIT_OW, AP_RAID, AP_WARP, AP_DOOR, AP_FUZZ, AP_OPTIONS, AP_DONE, AP_PROF };')
sub(AP, '''#else
            SetMainCallback2(CB2_NewGame);
#endif
            sState = AP_WAIT_OW;
            sTimer = 0;''', '''#elif TOURMALINE_AUTOPILOT == 14 || TOURMALINE_AUTOPILOT == 15
            gSaveBlock2Ptr->optionsLanguage = (TOURMALINE_AUTOPILOT == 15); // 0 = German, 1 = English
            Autopilot_StartProfessorScene();
#else
            SetMainCallback2(CB2_NewGame);
#endif
            sState = (TOURMALINE_AUTOPILOT == 14 || TOURMALINE_AUTOPILOT == 15) ? AP_PROF : AP_WAIT_OW;
            sTimer = 0;''')
sub(AP, '''static void LogBattleState(void)''', '''#if TOURMALINE_AUTOPILOT == 14 || TOURMALINE_AUTOPILOT == 15
// Writes the screen to the log ("AP scr ..." lines): the GPU registers, the palette, OAM and VRAM
// as hex. dev_scripts/tourmaline/ap_screens.py turns them into pictures.
static void ApDumpBytes(const char *label, const u8 *src, u32 size)
{
    u32 off, i;

    for (off = 0; off < size; off += 100)
    {
        char *p = REG_DEBUG_STRING;
        p = PutStr(p, "AP scr ");
        p = PutStr(p, label);
        *p++ = ' ';
        for (i = 16; i <= 16; i -= 4)
            *p++ = "0123456789abcdef"[(off >> i) & 0xF];
        *p++ = ' ';
        for (i = 0; i < 100 && off + i < size; i++)
        {
            *p++ = "0123456789abcdef"[src[off + i] >> 4];
            *p++ = "0123456789abcdef"[src[off + i] & 0xF];
        }
        *p = '\\0';
        REG_DEBUG_FLAGS = 3 | 0x100;
    }
}

static void ApDumpScreen(u32 step)
{
    u16 regs[0x30];
    u32 i, v[2] = { sFrame, step };

    for (i = 0; i < 0x30; i++)
        regs[i] = GetGpuReg(i * 2);
    ApLog("shot", 2, v);
    ApDumpBytes("io", (const u8 *)regs, sizeof(regs));
    ApDumpBytes("pal", (const u8 *)PLTT, PLTT_SIZE);
    ApDumpBytes("oam", (const u8 *)OAM, OAM_SIZE);
    ApDumpBytes("vram", (const u8 *)VRAM, 0x18000);
}

static void ApPress(u16 keys)
{
    gMain.newKeys |= keys;
    gMain.newAndRepeatedKeys |= keys;
    gMain.heldKeys |= keys;
}

// plays the scene with button presses; a picture 50 frames after each new step
static void ApProfFrame(void)
{
    u32 step = Autopilot_ProfStep();

    if (step != sMark)
    {
        sMark = step;
        sTimer = 0;
        sSeenBattle = FALSE; // here: "picture taken"
    }
    sTimer++;
    if (!sSeenBattle && sTimer == 50 && sWarps < 40)
    {
        ApDumpScreen(step);
        sSeenBattle = TRUE;
        sWarps++;
    }
    if (Autopilot_InBuilder())
    {
        // change the head, roll the dice, take a picture of each, then DONE
        switch (sTimer)
        {
        case 70:  ApPress(DPAD_RIGHT); break;
        case 90:  ApPress(DPAD_DOWN); break;
        case 100: ApPress(DPAD_RIGHT); break;
        case 130: ApDumpScreen(step); break;
        case 140: case 148: case 156: case 164: case 172: case 180: ApPress(DPAD_DOWN); break;
        case 190: ApPress(A_BUTTON); break;
        case 230: ApDumpScreen(step); break;
        case 240: ApPress(DPAD_DOWN); break;
        case 250: ApPress(A_BUTTON); break;
        }
    }
    else if (!Autopilot_InMainMenu())
    {
        // the naming screen: START jumps to OK, then A
        if (gMain.callback2 == CB2_NewGame)
            ApExit(0);
        if (sFrame % 60 == 20)
            ApPress(START_BUTTON);
        else if (sFrame % 60 == 50)
            ApPress(A_BUTTON);
    }
    else if (sTimer > 60 && sTimer % 20 == 0)
    {
        ApPress(A_BUTTON);
    }
}
#endif

static void LogBattleState(void)''')
sub(AP, '''    case AP_WAIT_OW:
        if (gMain.callback2 == CB2_Overworld''', '''#if TOURMALINE_AUTOPILOT == 14 || TOURMALINE_AUTOPILOT == 15
    case AP_PROF:
        ApProfFrame();
        break;
#endif
    case AP_WAIT_OW:
        if (gMain.callback2 == CB2_Overworld''')
sub(AP, '#include "battle_main.h"\n#ifdef TOURMALINE_AUTOPILOT\n', '#include "battle_main.h"\n#ifdef TOURMALINE_AUTOPILOT\n#include "gpu_regs.h"\n#include "new_game.h"\n')

for p, t in files.items():
    open(p, 'w', encoding='utf-8').write(t)
print('patched', len(files), 'files')
