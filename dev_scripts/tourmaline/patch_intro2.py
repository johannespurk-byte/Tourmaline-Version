# Tourmaline intro, second version (run from repo root, after make_cute_gfx.py):
# - the story tells of Calyrex (Coronospa), the King of Bountiful Harvest, who guards the
#   TOURMALINE and gives the heroes its power, and explains what the halves of the crystal mean
# - sound effects and more effects (lightning, rising light when the heroes are crowned)
# - the story cannot be skipped the first time it plays
# - before the story, on a game without a save file, the language is asked (no longer in Birch's scene)
# - once a save file exists, a short intro without text plays instead: cute Pokémon gather around
#   the crystal to their own little theme (can be skipped)


def sub(path, old, new, count=1):
    s = open(path, encoding='utf-8').read()
    n = s.count(old)
    if n != count:
        raise SystemExit('%s: expected %d match(es), found %d for:\n%s' % (path, count, n, old[:300]))
    open(path, 'w', encoding='utf-8').write(s.replace(old, new))


TI = 'src/tourmaline_intro.c'

# ---------------------------------------------------------------- includes, comment
sub(TI, '#include "window.h"\n', '#include "window.h"\n#include "menu.h"\n#include "save.h"\n')
sub(TI, '''      bars 9-12   the golden age: the sky glows, motes of light rise from the land''',
'''      bars 9-12   the golden age: CALYREX guards the crystal, motes of light rise from the land''')
sub(TI, '''      bars 36-40  the heroes falter, the crystal answers, they take their Crowned forms''',
'''      bars 36-40  the heroes falter, CALYREX gives them the crystal's power: their Crowned forms''')
sub(TI, '''      bars 43-46  epilogue: Eternatus sleeps, the crystal breaks''',
'''      bars 43-46  epilogue: Eternatus sleeps, Calyrex's power is spent, the crystal breaks''')
sub(TI, '''    Any button skips to the title screen (handled by MainCB2_Intro in intro.c).
*/''', '''    The story cannot be skipped the first time; after that any button skips to the title screen
    (MainCB2_Intro in intro.c asks TourmalineIntro_CanSkip).

    Before the story the language is asked, on a game without a save file. Once a save file exists,
    a short intro without text plays instead (Task_TourmalineCuteIntro, theme MUS_TM_INTRO_CUTE).
*/''')
sub(TI, '#define T_FADE          BEAT(55, 2)', '#define T_FADE          BEAT(56, 2)')

# ---------------------------------------------------------------- Calyrex joins the heroes' sprites
sub(TI, '''    HERO_ZAMAZENTA_CROWNED,
    HERO_COUNT,
};''', '''    HERO_ZAMAZENTA_CROWNED,
    HERO_CALYREX,
    HERO_COUNT,
};''')
sub(TI, '''    [HERO_ZAMAZENTA_CROWNED] = SPECIES_ZAMAZENTA_CROWNED,
};''', '''    [HERO_ZAMAZENTA_CROWNED] = SPECIES_ZAMAZENTA_CROWNED,
    [HERO_CALYREX] = SPECIES_CALYREX,
};''')

# ---------------------------------------------------------------- the story texts
def story(old_en1, new):
    s = open(TI, encoding='utf-8').read()
    i = s.index(old_en1)
    a = s.rindex('    {BEAT(', 0, i)
    b = s.index('\n', s.index('COMPOUND_STRING', s.index('\n', i) + 1)) + 1
    open(TI, 'w', encoding='utf-8').write(s[:a] + new + s[b:])


def entry(start, end, win, en1, en2, de1, de2):
    return ('    {%s, %s, %s, COMPOUND_STRING("%s"), COMPOUND_STRING("%s"),\n'
            '     COMPOUND_STRING("%s"), COMPOUND_STRING("%s")},\n' % (start, end, win, en1, en2, de1, de2))


story('"Its light gave life to the land."',
      entry('BEAT(9, 1)', 'BEAT(11, 0)', 'WIN_TOP', 'CALYREX, King of Bountiful Harvest,', "became the crystal's guardian.",
            'CORONOSPA, der König der Fülle,', 'wurde der Hüter des Kristalls.'))
story('"People and POKéMON lived"',
      entry('BEAT(11, 1)', 'BEAT(13, 0)', 'WIN_TOP', 'Under its light the land bloomed.', 'People and POKéMON lived in peace.',
            'In seinem Licht erblühte das Land.', 'Mensch und POKéMON lebten in Frieden.'))
story('"…until the TOURMALINE"',
      entry('BEAT(37, 2)', 'BEAT(39, 1)', 'WIN_TOP', '…until CALYREX gave the heroes', 'the power of the TOURMALINE!',
            '…bis CORONOSPA den Helden', 'die Kraft des TURMALINS schenkte!'))
story('"ETERNATUS fell into"',
      entry('BEAT(43, 2)', 'BEAT(45, 1)', 'WIN_TOP', 'ETERNATUS fell into a deep sleep,', "and CALYREX's power was spent.",
            'ENDYNALOS fiel in tiefen Schlaf,', 'und CORONOSPAs Kraft war erschöpft.'))
story('"Ages have passed since then."',
      entry('BEAT(51, 1)', 'BEAT(52, 3)', 'WIN_TOP', 'Ages have passed since then.', 'Now the shadow stirs again…',
            'Seither sind Zeitalter vergangen.', 'Nun regt sich der Schatten erneut…') +
      entry('BEAT(53, 0)', 'BEAT(54, 2)', 'WIN_TOP', 'Whoever unites the two halves', 'can wake ETERNATUS… or seal it.',
            'Wer die beiden Hälften vereint,', 'kann ENDYNALOS wecken… oder bannen.'))
story('"…and a new legend is waiting"',
      entry('BEAT(54, 3)', 'BEAT(57, 3)', 'WIN_BOTTOM', 'A new legend is waiting', 'for its hero: you.',
            'Eine neue Legende wartet', 'auf ihren Helden: dich.'))

# ---------------------------------------------------------------- Calyrex on screen
sub(TI, '''    for (i = 0; i < HERO_COUNT; i++)
    {
        struct Sprite *sprite = &gSprites[sIntro.heroSprite[i]];''',
'''    for (i = 0; i < HERO_CALYREX; i++)
    {
        struct Sprite *sprite = &gSprites[sIntro.heroSprite[i]];''')

sub(TI, '''static void UpdateCrystal(u32 t)
{''', '''// Calyrex guards the crystal in the golden age, gives the heroes its power and is left without
// strength in the epilogue
#define T_CALYREX_IN    (T_GOLDEN + 20)
#define T_CALYREX_OUT   T_GEM_FADES
#define T_CALYREX_GIVE  (T_CRYSTAL + 20)
#define T_CALYREX_WEAK  BEAT(43, 2)
#define T_CALYREX_GONE  BEAT(45, 2)

static void CalyrexBurst(s16 x, s16 y)
{
    u32 i;
    for (i = 0; i < 12; i++)
        CreateSparkle(x - 28 + (Random() % 57), y - 30 + (Random() % 61));
}

static void UpdateCalyrex(u32 t)
{
    struct Sprite *sprite = &gSprites[sIntro.heroSprite[HERO_CALYREX]];
    bool32 shown = (t >= T_CALYREX_IN && t < T_CALYREX_OUT)
                || (t >= T_CALYREX_GIVE && t < T_SHATTER)
                || (t >= T_CALYREX_WEAK && t < T_CALYREX_GONE);

    sprite->x = 120;
    sprite->y = (t >= T_CALYREX_GIVE && t < T_SHATTER) ? 66 : 112;
    sprite->y2 = Sin((t * 3) & 0xFF, 3);
    sprite->hFlip = FALSE;
    if (t == T_CALYREX_IN || t == T_CALYREX_OUT || t == T_CALYREX_GIVE || t == T_SHATTER
     || t == T_CALYREX_WEAK || t == T_CALYREX_GONE)
        CalyrexBurst(sprite->x, (t == T_SHATTER) ? 66 : sprite->y);
    if (t == T_CALYREX_IN + 12 || t == T_CALYREX_GIVE + 12)
        PlayCry_NormalNoDucking(SPECIES_CALYREX, 0, CRY_VOLUME, CRY_PRIORITY_NORMAL);
    // its psychic power glows around it; in the epilogue it barely glows
    if (shown && (t % (t >= T_CALYREX_WEAK ? 14 : 5)) == 0)
        CreateSparkle(sprite->x - 26 + (Random() % 53), sprite->y - 30 + (Random() % 61));
    // the power flows from Calyrex down into the crystal
    if (t >= T_CALYREX_GIVE && t < T_SHATTER && (t % 4) == 0)
    {
        u8 spriteId = CreateSprite(&sSpriteTemplate_Sparkle, 120 - 6 + (Random() % 13), 80, 1);
        if (spriteId != MAX_SPRITES)
            gSprites[spriteId].data[1] = 3; // drifts down
    }
    sprite->invisible = !shown;
}

static void UpdateCrystal(u32 t)
{''')

sub(TI, '''        // the heroes weaken after Eternatus' counter
        if (t >= T_COUNTER + 10 && t < T_SHATTER)''', '''        // Calyrex has given all its power
        if (t >= T_CALYREX_WEAK && t < T_CALYREX_GONE)
            BlendPalettes(1 << (16 + IndexOfSpritePaletteTag(TAG_HERO + HERO_CALYREX)), 6, RGB(4, 0, 6));
        // the heroes weaken after Eternatus' counter
        if (t >= T_COUNTER + 10 && t < T_SHATTER)''')

# ---------------------------------------------------------------- sound effects and more effects
sub(TI, '''static void UpdateScene(void)
{
    u32 t = sIntro.timer;''', '''static void CreateRisingSparkle(s16 x, s16 y)
{
    u8 spriteId = CreateSprite(&sSpriteTemplate_Sparkle, x, y, 1);
    if (spriteId != MAX_SPRITES)
        gSprites[spriteId].data[1] = -3; // drifts up
}

// Tourmaline: sound effects for the story, timed like everything else to the bars of the theme
static void PlayStorySounds(u32 t)
{
    if (t == T_STAR_FALLS)
        PlaySE(SE_M_RAZOR_WIND);
    if (t == T_GEM_APPEARS)
        PlaySE(SE_SHINY);
    if (t == T_GOLDEN)
        PlaySE(SE_M_HEAL_BELL);
    if (t == T_RISE_START)
        PlaySE(SE_M_EARTHQUAKE);
    if (t == T_HITS || t == T_HITS + 30 || t == T_HITS + 60)
        PlaySE(SE_THUNDER);
    if (t >= T_WRATH && t < T_WRATH_END && (t % 40) == 10)
        PlaySE(SE_M_EXPLOSION);
    if (t == T_ZACIAN + 2)
        PlaySE(SE_M_SWORDS_DANCE);
    if (t == T_ZAMAZENTA + 2)
        PlaySE(SE_M_HARDEN);
    if (t == T_BEAM_1 || t == T_BEAM_2)
        PlaySE(SE_M_HYPER_BEAM);
    if (t == T_SHIELD)
        PlaySE(SE_M_REFLECT);
    if (t == BAR(29) || t == BEAT(29, 2))
        PlaySE(SE_M_CUT);
    if (t == BAR(33))
        PlaySE(SE_M_TAKE_DOWN);
    if (t == BAR(34))
        PlaySE(SE_M_MEGA_KICK);
    if (t == T_COUNTER - 2)
        PlaySE(SE_M_EXPLOSION);
    if (t == T_CRYSTAL)
        PlaySE(SE_M_COSMIC_POWER);
    if (t == T_SHATTER)
        PlaySE(SE_M_BRICK_BREAK);
    if (t == T_SHATTER + 16)
        PlaySE(SE_SHINY);
    if (t == T_FINAL_STRIKE + 36)
        PlaySE(SE_M_SELF_DESTRUCT);
    if (t == T_DAWN + 20)
        PlaySE(SE_M_MORNING_SUN);
    if (t == T_EYES)
        PlaySE(SE_M_DETECT);
}

static void UpdateScene(void)
{
    u32 t = sIntro.timer;''')

sub(TI, '''    UpdateCrystal(t);

    // --- the golden age: motes of light rise from the land''', '''    UpdateCrystal(t);
    PlayStorySounds(t);

    // --- the golden age: motes of light rise from the land''')

sub(TI, '''    if (t == T_HITS || t == T_HITS + 30 || t == T_HITS + 60)
        Flash(12, RGB_WHITE, 16);''', '''    if (t == T_HITS || t == T_HITS + 30 || t == T_HITS + 60)
        Flash(12, RGB_WHITE, 16);
    // lightning through the Darkest Day
    if (t == BEAT(20, 2) || t == BEAT(21, 1) || t == BEAT(22, 3))
    {
        Flash(7, RGB(31, 28, 31), 6);
        PlaySE(SE_THUNDER);
    }''')

sub(TI, '''    UpdateHeroes(t);

    // --- the battle''', '''    UpdateHeroes(t);
    UpdateCalyrex(t);

    // --- the battle''')

sub(TI, '''    if (t == T_CROWNED_CRY)
        PlayCry_NormalNoDucking(SPECIES_ZACIAN_CROWNED, 0, CRY_VOLUME, CRY_PRIORITY_NORMAL);''',
'''    // light rises around the heroes as they take their Crowned forms
    if (t >= T_SHATTER && t < T_CROWNED_CRY + 60 && (t % 3) == 0)
    {
        struct Sprite *zacian = &gSprites[sIntro.heroSprite[HERO_ZACIAN_CROWNED]];
        struct Sprite *zamazenta = &gSprites[sIntro.heroSprite[HERO_ZAMAZENTA_CROWNED]];
        CreateRisingSparkle(zacian->x - 20 + (Random() % 41), zacian->y + 24);
        CreateRisingSparkle(zamazenta->x - 20 + (Random() % 41), zamazenta->y + 24);
    }
    if (t == T_CROWNED_CRY)
        PlayCry_NormalNoDucking(SPECIES_ZACIAN_CROWNED, 0, CRY_VOLUME, CRY_PRIORITY_NORMAL);''')

# the story was seen to the end: from now on it can be skipped
sub(TI, '''    UpdateScene();
    if (sIntro.timer > T_FADE && !gPaletteFade.active)
    {
        DestroyTask(taskId);''', '''    UpdateScene();
    if (sIntro.timer > T_FADE && !gPaletteFade.active)
    {
        sStorySeen = TRUE;
        DestroyTask(taskId);''')

# ---------------------------------------------------------------- intro modes, language, cute intro
sub(TI, '''static EWRAM_DATA struct
{
    u16 timer;''', '''// Tourmaline: which intro is on screen
enum
{
    INTRO_MODE_NONE,
    INTRO_MODE_LANGUAGE,
    INTRO_MODE_STORY,
    INTRO_MODE_CUTE,
};

static EWRAM_DATA u8 sIntroMode = INTRO_MODE_NONE;
static EWRAM_DATA bool8 sLanguageChosen = FALSE; // asked once per power-on
static EWRAM_DATA bool8 sStorySeen = FALSE;      // watched to the end once since power-on

static EWRAM_DATA struct
{
    u16 timer;''')

LANG_AND_CUTE = r'''

// ================================================================ which intro plays

bool32 TourmalineIntro_CanSkip(void)
{
    return sIntroMode == INTRO_MODE_CUTE || (sIntroMode == INTRO_MODE_STORY && sStorySeen);
}

static bool32 HasSaveFile(void)
{
    return gSaveFileStatus != SAVE_STATUS_EMPTY && gSaveFileStatus != SAVE_STATUS_CORRUPT
        && gSaveFileStatus != SAVE_STATUS_NO_FLASH;
}

static void Task_TourmalineLanguage(u8 taskId);
static void Task_TourmalineCuteIntro(u8 taskId);

// Started by the copyright screen. The save file is loaded in the same frame, so the choice is
// made here, one frame later.
void Task_TourmalineIntroStart(u8 taskId)
{
    gTasks[taskId].data[0] = 0;
    if (HasSaveFile())
    {
        sIntroMode = INTRO_MODE_CUTE;
        gTasks[taskId].func = Task_TourmalineCuteIntro;
    }
    else if (!sLanguageChosen)
    {
        sIntroMode = INTRO_MODE_LANGUAGE;
        gTasks[taskId].func = Task_TourmalineLanguage;
    }
    else
    {
        sIntroMode = INTRO_MODE_STORY;
        gTasks[taskId].func = Task_TourmalineIntro;
    }
}

// ================================================================ language choice

enum { WIN_LANG_PROMPT, WIN_LANG_MENU, WIN_LANG_COUNT };

static const struct BgTemplate sLanguageBgTemplates[] =
{
    {.bg = 0, .charBaseIndex = 2, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 0, .baseTile = 0},
};

static const struct WindowTemplate sLanguageWindowTemplates[] =
{
    [WIN_LANG_PROMPT] = {.bg = 0, .tilemapLeft = 2, .tilemapTop = 12, .width = 26, .height = 4, .paletteNum = 15, .baseBlock = 1},
    [WIN_LANG_MENU]   = {.bg = 0, .tilemapLeft = 11, .tilemapTop = 16, .width = 9, .height = 4, .paletteNum = 15, .baseBlock = 1 + 26 * 4},
    DUMMY_WIN_TEMPLATE,
};

static const u8 sText_LanguagePrompt1[] = _("Bitte wähle eine Sprache.");
static const u8 sText_LanguagePrompt2[] = _("Please choose a language.");
static const u8 sText_LanguageItems[] = _("DEUTSCH\nENGLISH");

// 1 = background (the same as the screen), 2 = text, 3 = shadow
static const u16 sLanguagePal[] = {RGB(2, 1, 6), RGB(2, 1, 6), RGB(31, 31, 30), RGB(10, 8, 16)};

static void SetUpLanguageScreen(void)
{
    static const u8 sColors[3] = {1, 2, 3};
    u32 width = sLanguageWindowTemplates[WIN_LANG_PROMPT].width * 8;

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
    ResetSpriteData();
    FreeAllSpritePalettes();
    gReservedSpritePaletteCount = 0;

    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sLanguageBgTemplates, ARRAY_COUNT(sLanguageBgTemplates));
    InitWindows(sLanguageWindowTemplates);
    DeactivateAllTextPrinters();
    sIntro.windowsReady = TRUE;
    LoadPalette(sLanguagePal, BG_PLTT_ID(0), sizeof(sLanguagePal));
    LoadPalette(sLanguagePal, BG_PLTT_ID(15), sizeof(sLanguagePal));

    FillWindowPixelBuffer(WIN_LANG_PROMPT, PIXEL_FILL(1));
    AddTextPrinterParameterized3(WIN_LANG_PROMPT, FONT_NORMAL, GetStringCenterAlignXOffset(FONT_NORMAL, sText_LanguagePrompt1, width), 1, sColors, TEXT_SKIP_DRAW, sText_LanguagePrompt1);
    AddTextPrinterParameterized3(WIN_LANG_PROMPT, FONT_NORMAL, GetStringCenterAlignXOffset(FONT_NORMAL, sText_LanguagePrompt2, width), 16, sColors, TEXT_SKIP_DRAW, sText_LanguagePrompt2);
    PutWindowTilemap(WIN_LANG_PROMPT);
    CopyWindowToVram(WIN_LANG_PROMPT, COPYWIN_FULL);
    FillWindowPixelBuffer(WIN_LANG_MENU, PIXEL_FILL(1));
    AddTextPrinterParameterized(WIN_LANG_MENU, FONT_NORMAL, sText_LanguageItems, 8, 1, 0, NULL);
    PutWindowTilemap(WIN_LANG_MENU);
    InitMenuInUpperLeftCornerNormal(WIN_LANG_MENU, 2, gSaveBlock2Ptr->optionsLanguage == TOURMALINE_LANG_EN);
    CopyWindowToVram(WIN_LANG_MENU, COPYWIN_FULL);

    // the TOURMALINE floats above the question
    LoadSpriteSheets(sSpriteSheets);
    LoadSpritePalette(&sSpritePalette);
    sIntro.crystalSprite = CreateSprite(&sSpriteTemplate_Crystal, 120, 52, 0);
    SetOamMatrix(gSprites[sIntro.crystalSprite].oam.matrixNum, 0x80, 0, 0, 0x80);
    sIntro.timer = 0;

    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_TourmalineIntro);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
    ShowBg(0);
}

static void Task_TourmalineLanguage(u8 taskId)
{
    s16 *state = &gTasks[taskId].data[0];

    switch (*state)
    {
    case 0:
        SetUpLanguageScreen();
        (*state)++;
        return;
    case 1:
        if (!gPaletteFade.active)
        {
            s8 choice = Menu_ProcessInputNoWrap();
            if (choice == 0 || choice == 1)
            {
                gSaveBlock2Ptr->optionsLanguage = (choice == 0) ? TOURMALINE_LANG_DE : TOURMALINE_LANG_EN;
                sLanguageChosen = TRUE;
                PlaySE(SE_SHINY);
                BeginNormalPaletteFade(PALETTES_ALL, 2, 0, 16, RGB_BLACK);
                (*state)++;
            }
        }
        break;
    case 2:
        if (!gPaletteFade.active)
        {
            TourmalineIntro_Free();
            sIntroMode = INTRO_MODE_STORY;
            gTasks[taskId].data[0] = 0;
            gTasks[taskId].func = Task_TourmalineIntro;
            return;
        }
        break;
    }

    // the crystal bobs and sparkles
    gSprites[sIntro.crystalSprite].y2 = Sin((sIntro.timer * 2) & 0xFF, 4);
    SetOamMatrix(gSprites[sIntro.crystalSprite].oam.matrixNum, 0x80, 0, 0, 0x80);
    if ((sIntro.timer % 9) == 0)
        CreateSparkle(120 - 20 + (Random() % 41), 52 - 20 + (Random() % 41));
    sIntro.timer++;
}

// ================================================================ the short intro (save file exists)

#define TAG_CUTE 0x7A20

enum { CUTE_PICHU, CUTE_TOGEPI, CUTE_EEVEE, CUTE_SWABLU, CUTE_COUNT };

struct CuteMon
{
    u16 species;
    u8 arriveBar;   // walks / flies in during this bar
    bool8 fromLeft;
    bool8 flies;
    s16 startX, startY;
    s16 x, y;       // where it stays
};

static const struct CuteMon sCuteMons[CUTE_COUNT] =
{
    [CUTE_PICHU]  = {SPECIES_PICHU,  2, TRUE,  FALSE, -36, 124, 46, 124},
    [CUTE_TOGEPI] = {SPECIES_TOGEPI, 3, FALSE, FALSE, 276, 124, 196, 124},
    [CUTE_EEVEE]  = {SPECIES_EEVEE,  4, TRUE,  FALSE, -36, 130, 94, 130},
    [CUTE_SWABLU] = {SPECIES_SWABLU, 5, FALSE, TRUE,  276, 30, 150, 104},
};

#define CUTE_T_SHINE   BAR(9)
#define CUTE_T_FADE    BEAT(9, 2)

static const u32 sMeadow_Gfx[] = INCGFX_U32("graphics/tourmaline_intro/meadow.png", ".4bpp.smol");
static const u32 sMeadow_Tilemap[] = INCGFX_U32("graphics/tourmaline_intro/meadow.bin", ".smolTM");
static const u16 sMeadow_Pal[] = INCBIN_U16("graphics/tourmaline_intro/meadow.gbapal");
static const u16 sSkyMorning_Pal[] = INCBIN_U16("graphics/tourmaline_intro/sky_morning.gbapal");

static EWRAM_DATA u8 sCuteSprites[CUTE_COUNT] = {0};

static void SetUpCuteScene(void)
{
    u32 i;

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
    ResetSpriteData();
    FreeAllSpritePalettes();
    gReservedSpritePaletteCount = 0;

    DecompressDataWithHeaderVram(sSky_Gfx, (void *)BG_CHAR_ADDR(0));
    DecompressDataWithHeaderVram(sSky_Tilemap, (void *)BG_SCREEN_ADDR(30));
    DecompressDataWithHeaderVram(sClouds_Gfx, (void *)BG_CHAR_ADDR(1));
    DecompressDataWithHeaderVram(sClouds_Tilemap, (void *)BG_SCREEN_ADDR(29));
    DecompressDataWithHeaderVram(sMeadow_Gfx, (void *)BG_CHAR_ADDR(2));
    DecompressDataWithHeaderVram(sMeadow_Tilemap, (void *)BG_SCREEN_ADDR(28));
    LoadPalette(sSkyMorning_Pal, BG_PLTT_ID(BG_PAL_SKY), PLTT_SIZE_4BPP);
    LoadPalette(sClouds_Pal, BG_PLTT_ID(BG_PAL_CLOUDS), PLTT_SIZE_4BPP);
    LoadPalette(sMeadow_Pal, BG_PLTT_ID(2), PLTT_SIZE_4BPP);

    SetGpuReg(REG_OFFSET_BG1CNT, BGCNT_PRIORITY(1) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(28) | BGCNT_16COLOR | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_BG2CNT, BGCNT_PRIORITY(2) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(29) | BGCNT_16COLOR | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_BG3CNT, BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(30) | BGCNT_16COLOR | BGCNT_TXT256x256);
    SetGpuReg(REG_OFFSET_BG1HOFS, 0);
    SetGpuReg(REG_OFFSET_BG1VOFS, 0);
    SetGpuReg(REG_OFFSET_BG2HOFS, 0);
    SetGpuReg(REG_OFFSET_BG2VOFS, 24);
    SetGpuReg(REG_OFFSET_BG3HOFS, 0);
    SetGpuReg(REG_OFFSET_BG3VOFS, 0);
    // light clouds drift over the morning sky
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG3);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(6, 12));

    LoadSpriteSheets(sSpriteSheets);
    LoadSpritePalette(&sSpritePalette);
    sIntro.crystalSprite = CreateSprite(&sSpriteTemplate_Crystal, 120, -24, 0);
    SetOamMatrix(gSprites[sIntro.crystalSprite].oam.matrixNum, 0x80, 0, 0, 0x80);
    for (i = 0; i < CUTE_COUNT; i++)
    {
        const struct CuteMon *mon = &sCuteMons[i];
        struct CompressedSpriteSheet sheet = {gSpeciesInfo[mon->species].frontPic, 64 * 64 / 2, TAG_CUTE + i};
        struct SpriteTemplate template = {.tileTag = TAG_CUTE + i, .paletteTag = TAG_CUTE + i, .oam = &sOam_64x64,
                                          .anims = gDummySpriteAnimTable, .images = NULL,
                                          .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy};
        LoadCompressedSpriteSheet(&sheet);
        LoadSpritePaletteWithTag(gSpeciesInfo[mon->species].palette, TAG_CUTE + i);
        sCuteSprites[i] = CreateSprite(&template, mon->startX, mon->startY, 2);
        // front sprites look to the left: the ones coming from the left look the way they walk
        gSprites[sCuteSprites[i]].hFlip = mon->fromLeft;
        gSprites[sCuteSprites[i]].invisible = TRUE;
    }
    sIntro.timer = 0;

    BeginNormalPaletteFade(PALETTES_ALL, 1, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_TourmalineIntro);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
    m4aSongNumStart(MUS_TM_INTRO_CUTE);
}

static void UpdateCuteMon(u32 i, u32 t)
{
    const struct CuteMon *mon = &sCuteMons[i];
    struct Sprite *sprite = &gSprites[sCuteSprites[i]];
    u32 start = BAR(mon->arriveBar);
    s32 hop = 0;

    if (t < start)
        return;
    sprite->invisible = FALSE;
    if (t < start + BAR(2))
    {
        // walks or flies in, one hop per beat
        s32 p = Ease((t - start) * 256 / BAR(2));
        sprite->x = mon->startX + (mon->x - mon->startX) * p / 256;
        sprite->y = mon->startY + (mon->y - mon->startY) * p / 256;
        hop = mon->flies ? 3 : 12;
    }
    else
    {
        sprite->x = mon->x;
        sprite->y = mon->y;
        if (t == start + BAR(2))
        {
            PlayCry_NormalNoDucking(mon->species, 0, CRY_VOLUME * 3 / 4, CRY_PRIORITY_NORMAL);
            CreateSparkle(mon->x - 10 + (Random() % 21), mon->y - 24);
            CreateSparkle(mon->x - 10 + (Random() % 21), mon->y - 30);
            // it turns to look at the crystal
            sprite->hFlip = (mon->x < 120);
        }
        // bars 6-8: everyone hops to the music, two on the beat and two off it
        if (t >= BAR(6) && t < CUTE_T_SHINE && ((t / 30) % 2) == (i % 2))
            hop = 10;
        if (t >= CUTE_T_SHINE)
            hop = 18;
    }
    if (mon->flies)
        sprite->y2 = Sin((t * 12) & 0xFF, 3) - (hop > 3 ? hop / 2 : 0);
    else if (hop)
        sprite->y2 = -Sin(((t % 30) * 128 / 30) & 0xFF, hop);
    else
        sprite->y2 = 0;
    if (t >= CUTE_T_SHINE)
        sprite->y2 = -Sin(((t - CUTE_T_SHINE) * 128 / 40) & 0xFF, hop);
}

static void Task_TourmalineCuteIntro(u8 taskId)
{
    u32 t, i;
    struct Sprite *gem;

    if (gTasks[taskId].data[0] == 0)
    {
        SetUpCuteScene();
        gTasks[taskId].data[0] = 1;
        return;
    }

    t = sIntro.timer;
    gem = &gSprites[sIntro.crystalSprite];
    // the crystal floats down and hovers over the meadow
    if (t < 100)
        gem->y = -24 + 84 * Ease(t * 256 / 100) / 256;
    else
        gem->y = 60;
    gem->y2 = Sin((t * 2) & 0xFF, 4);
    {
        // the crystal is shown twice its size and pulses on every beat in bars 6-8
        s32 scale = 0x80;
        if (t >= BAR(6) && t < CUTE_T_SHINE)
            scale -= Sin(((t % 30) * 128 / 30) & 0xFF, 16);
        else if (t >= CUTE_T_SHINE)
            scale = max(0x40, 0x80 - (s32)(t - CUTE_T_SHINE));
        SetOamMatrix(gem->oam.matrixNum, scale, 0, 0, scale);
    }
    if ((t % 7) == 0)
        CreateSparkle(gem->x - 24 + (Random() % 49), gem->y - 24 + (Random() % 49));
    for (i = 0; i < CUTE_COUNT; i++)
        UpdateCuteMon(i, t);
    SetGpuReg(REG_OFFSET_BG2HOFS, t / 3);

    // the end: the crystal shines and everyone jumps for joy
    if (t == CUTE_T_SHINE)
    {
        for (i = 0; i < 24; i++)
            CreateSparkle(120 - 60 + (Random() % 121), 60 - 30 + (Random() % 61));
        PlaySE(SE_SHINY);
    }
    if (t >= CUTE_T_SHINE && t < CUTE_T_FADE && (t % 2) == 0)
        CreateRisingSparkle(Random() % DISPLAY_WIDTH, 150);
    if (t == CUTE_T_FADE)
        BeginNormalPaletteFade(PALETTES_ALL, 2, 0, 16, RGB_WHITEALPHA);
    if (t > CUTE_T_FADE && !gPaletteFade.active)
    {
        DestroyTask(taskId);
        SetMainCallback2(CB2_InitTitleScreen);
        return;
    }
    sIntro.timer++;
}
'''

s = open(TI, encoding='utf-8').read()
s = s.rstrip('\n') + '\n' + LANG_AND_CUTE
open(TI, 'w', encoding='utf-8').write(s)

# ---------------------------------------------------------------- intro.c / intro.h
sub('include/intro.h', 'void TourmalineIntro_Free(void);',
    'void TourmalineIntro_Free(void);\nvoid Task_TourmalineIntroStart(u8 taskId);\nbool32 TourmalineIntro_CanSkip(void);')
sub('src/intro.c', '''    if (gMain.newKeys != 0 && !gPaletteFade.active)
        SetMainCallback2(MainCB2_EndIntro);''', '''    // Tourmaline: the story cannot be skipped the first time, nor the language choice
    if (gMain.newKeys != 0 && !gPaletteFade.active && TourmalineIntro_CanSkip())
        SetMainCallback2(MainCB2_EndIntro);''')
sub('src/intro.c', '''        CreateTask(Task_TourmalineIntro, 0);
        SetMainCallback2(MainCB2_Intro);''', '''        CreateTask(Task_TourmalineIntroStart, 0);
        SetMainCallback2(MainCB2_Intro);''')

# ---------------------------------------------------------------- Birch no longer asks for the language
MM = 'src/main_menu.c'
s = open(MM, encoding='utf-8').read()
a = s.index('static const u8 sText_ChooseLanguage[]')
b = s.index('\n', s.index('static const u8 sText_LanguageItems[]')) + 1
s = s[:a] + s[b:]
a = s.index('static EWRAM_DATA u8 sLanguageWindowId = 0;')
b = s.index('static void Task_Tourmaline_WaitToShowLanguageMenu(u8 taskId)')
s = s[:a] + '''// Tourmaline: the language is chosen before the intro now (src/tourmaline_intro.c)
static void Task_Tourmaline_LanguageMenuDone(u8 taskId);

''' + s[b:]
old = s[s.index('    AddTextPrinterParameterized(0, FONT_NORMAL, sText_ChooseLanguage, 0, 1, 0, NULL);'):
        s.index('// Birch\'s scene keeps the windows set up here and redraws its dialogue frame')]
s = s.replace(old, '''    FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, 32, 32);
    CopyBgTilemapBufferToVram(0);
    gTasks[taskId].func = Task_Tourmaline_LanguageMenuDone;
}

''')
open(MM, 'w', encoding='utf-8').write(s)
print('intro patched')
