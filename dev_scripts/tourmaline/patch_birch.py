"""Turn the Emerald Birch speech in src/main_menu.c into the Tourmaline professor speech.

Run from the repository root: python3 dev_scripts/tourmaline/patch_birch.py
- new backgrounds (graphics/tourmaline_birch, see make_birch_gfx.py): dusk while the professor talks,
  night while the player builds their character
- the professor's own theme (MUS_TOURMALINE_PROF)
- Fletchling instead of Lotad
- the Gangster Outbreak character builder instead of "Are you a boy or a girl?"
"""
import re
import sys

PATH = 'src/main_menu.c'
s = open(PATH, encoding='utf-8').read()

if 'Tourmaline_LoadBirchScene' in s:
    sys.exit('already patched')


def rep(old, new, count=1):
    global s
    n = s.count(old)
    if n != count:
        raise SystemExit('expected %d x %r, found %d' % (count, old[:80], n))
    s = s.replace(old, new)


def remove_function(signature):
    """Delete a function definition that starts with 'signature' and ends at the next '}' in column 0."""
    global s
    start = s.index(signature + '\n{')
    end = s.index('\n}\n', start) + 3
    while s[end:end + 1] == '\n' and s[end + 1:end + 2] == '\n':
        end += 1
    s = s[:start] + s[end:]


# ------------------------------------------------------------------ includes
rep('#include "main_menu.h"\n', '#include "main_menu.h"\n#include "malloc.h"\n#include "player_custom.h"\n#include "trainer.h"\n')

# ------------------------------------------------------------------ graphics
rep('''static const u16 sBirchSpeechBgPals[][16] = {
    INCGFX_U16("graphics/birch_speech/bg0.pal", ".gbapal"),
    INCGFX_U16("graphics/birch_speech/bg1.pal", ".gbapal")
};

static const u32 sBirchSpeechShadowGfx[] = INCGFX_U32("graphics/birch_speech/shadow.png", ".4bpp.smol");
static const u32 sBirchSpeechBgMap[] = INCGFX_U32("graphics/birch_speech/map.bin", ".smolTM");
static const u16 sBirchSpeechBgGradientPal[] = INCGFX_U16("graphics/birch_speech/bg2.pal", ".gbapal");
''', '''// Tourmaline: the professor speech takes place on a terrace at dusk (dev_scripts/tourmaline/make_birch_gfx.py)
static const u32 sTourmalineScene_Gfx[] = INCGFX_U32("graphics/tourmaline_birch/scene.png", ".4bpp.smol");
static const u32 sTourmalineScene_Tilemap[] = INCGFX_U32("graphics/tourmaline_birch/scene.bin", ".smolTM");
static const u16 sTourmalineSceneDusk_Pal[] = INCBIN_U16("graphics/tourmaline_birch/scene_dusk.gbapal");
static const u16 sTourmalineSceneNight_Pal[] = INCBIN_U16("graphics/tourmaline_birch/scene_night.gbapal");
static const u32 sTourmalinePlatform_Gfx[] = INCGFX_U32("graphics/tourmaline_birch/platform.png", ".4bpp.smol");
static const u32 sTourmalinePlatform_Tilemap[] = INCGFX_U32("graphics/tourmaline_birch/platform.bin", ".smolTM");
static const u16 sTourmalinePlatform_Pal[] = INCBIN_U16("graphics/tourmaline_birch/platform.gbapal");
''')

# BG0 (text) moves to screen block 31 so the builder window fits into its tiles
rep('''static const struct BgTemplate sBirchBgTemplate = {
    .bg = 0,
    .charBaseIndex = 3,
    .mapBaseIndex = 30,''', '''static const struct BgTemplate sBirchBgTemplate = {
    .bg = 0,
    .charBaseIndex = 3,
    .mapBaseIndex = 31,''')

# ------------------------------------------------------------------ the gender menu goes
for proto in ('static void Task_NewGameBirchSpeech_ChooseGender(u8);\n',
              'static void NewGameBirchSpeech_ShowGenderMenu(void);\n',
              'static s8 NewGameBirchSpeech_ProcessGenderMenuInput(void);\n',
              'static void Task_NewGameBirchSpeech_SlideOutOldGenderSprite(u8);\n',
              'static void Task_NewGameBirchSpeech_SlideInNewGenderSprite(u8);\n'):
    rep(proto, '')
remove_function('static void Task_NewGameBirchSpeech_ChooseGender(u8 taskId)')
remove_function('static void Task_NewGameBirchSpeech_SlideOutOldGenderSprite(u8 taskId)')
remove_function('static void Task_NewGameBirchSpeech_SlideInNewGenderSprite(u8 taskId)')
remove_function('static void NewGameBirchSpeech_ShowGenderMenu(void)')
remove_function('static s8 NewGameBirchSpeech_ProcessGenderMenuInput(void)')
m = re.search(r'static const struct MenuAction sMenuActions_Gender\[\] = \{.*?\};\n\n?', s, re.S)
s = s[:m.start()] + s[m.end():]

# ------------------------------------------------------------------ scene helpers (before the speech tasks)
HELPERS = r'''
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
}

'''
rep('static void Task_NewGameBirchSpeech_Init(u8 taskId)\n{', HELPERS + 'static void Task_NewGameBirchSpeech_Init(u8 taskId)\n{')

# ------------------------------------------------------------------ init + return from the naming screen
rep('''    DecompressDataWithHeaderVram(sBirchSpeechShadowGfx, (void *)VRAM);
    DecompressDataWithHeaderVram(sBirchSpeechBgMap, (void *)(BG_SCREEN_ADDR(7)));
    LoadPalette(sBirchSpeechBgPals, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
    LoadPalette(&sBirchSpeechBgGradientPal[8], BG_PLTT_ID(0) + 1, PLTT_SIZEOF(8));
''', '''    Tourmaline_LoadBirchScene(MOOD_DUSK, 8);
''')
rep('''    PlayBGM(MUS_ROUTE122);
    ShowBg(0);
    ShowBg(1);
}''', '''    PlayBGM(MUS_TOURMALINE_PROF);
    Tourmaline_ShowBirchScene();
}''')
rep('''    DecompressDataWithHeaderVram(sBirchSpeechShadowGfx, (u8 *)VRAM);
    DecompressDataWithHeaderVram(sBirchSpeechBgMap, (u8 *)(BG_SCREEN_ADDR(7)));
    LoadPalette(sBirchSpeechBgPals, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
    LoadPalette(&sBirchSpeechBgGradientPal[1], BG_PLTT_ID(0) + 1, PLTT_SIZEOF(8));
''', '''    Tourmaline_LoadBirchScene(MOOD_NIGHT, 0);
''')
rep('''    SetGpuReg(REG_OFFSET_BLDY, 0);
    ShowBg(0);
    ShowBg(1);
    IntrEnable(INTR_FLAG_VBLANK);''', '''    SetGpuReg(REG_OFFSET_BLDY, 0);
    Tourmaline_ShowBirchScene();
    IntrEnable(INTR_FLAG_VBLANK);''')

# platform fades blend into the floor colour instead of shifting a gradient palette
rep('''        LoadPalette(&sBirchSpeechBgGradientPal[gTasks[taskId].tPalIndex], BG_PLTT_ID(0) + 1, PLTT_SIZEOF(8));''',
    '''        Tourmaline_SetPlatformHidden(gTasks[taskId].tPalIndex);''', 2)
# sprites fade against the platform and the scene
rep('SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_BG1 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT1_OBJ);',
    'SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT1_OBJ);', 2)

# night falls while the player steps forward, dusk returns with the professor
rep('''        NewGameBirchSpeech_StartFadeOutTarget1InTarget2(taskId, 2);
        NewGameBirchSpeech_StartFadePlatformIn(taskId, 1);
        gTasks[taskId].tTimer = 64;
        gTasks[taskId].func = Task_NewGameBirchSpeech_SlidePlatformAway;''', '''        NewGameBirchSpeech_StartFadeOutTarget1InTarget2(taskId, 2);
        NewGameBirchSpeech_StartFadePlatformIn(taskId, 1);
        Tourmaline_StartSceneMood(MOOD_NIGHT);
        gTasks[taskId].tTimer = 64;
        gTasks[taskId].func = Task_NewGameBirchSpeech_SlidePlatformAway;''')
rep('''        NewGameBirchSpeech_ClearWindow(0);
        StringExpandPlaceholders(gStringVar4, gText_Birch_YourePlayer);''', '''        Tourmaline_StartSceneMood(MOOD_DUSK);
        NewGameBirchSpeech_ClearWindow(0);
        StringExpandPlaceholders(gStringVar4, gText_Birch_YourePlayer);''')

# ------------------------------------------------------------------ Fletchling instead of Lotad
rep('PALETTES_BG, SPECIES_LOTAD);', 'PALETTES_BG, SPECIES_FLETCHLING);')
rep('CreateMonPicSprite_Affine(SPECIES_LOTAD,', 'CreateMonPicSprite_Affine(SPECIES_FLETCHLING,')

# ------------------------------------------------------------------ the player is the builder's character
rep('''    brendanSpriteId = CreateTrainerSprite(FacilityClassToPicIndex(FACILITY_CLASS_BRENDAN), 120, 60, 0, NULL);
    gSprites[brendanSpriteId].callback = SpriteCB_Null;
    gSprites[brendanSpriteId].invisible = TRUE;
    gSprites[brendanSpriteId].oam.priority = 0;
    gTasks[taskId].tBrendanSpriteId = brendanSpriteId;
    maySpriteId = CreateTrainerSprite(FacilityClassToPicIndex(FACILITY_CLASS_MAY), 120, 60, 0, NULL);
    gSprites[maySpriteId].callback = SpriteCB_Null;
    gSprites[maySpriteId].invisible = TRUE;
    gSprites[maySpriteId].oam.priority = 0;
    gTasks[taskId].tMaySpriteId = maySpriteId;''', '''    // Tourmaline: one picture of the player, built from the character builder's look
    brendanSpriteId = maySpriteId = Tourmaline_CreatePlayerPic(120, 60);
    gSprites[brendanSpriteId].invisible = TRUE;
    gTasks[taskId].tBrendanSpriteId = brendanSpriteId;
    gTasks[taskId].tMaySpriteId = maySpriteId;''')

PLAYER_PIC = r'''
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
{'''
rep('\nstatic void AddBirchSpeechObjects(u8 taskId)\n{', PLAYER_PIC)
rep('static void AddBirchSpeechObjects(u8);\n',
    'static void AddBirchSpeechObjects(u8);\nstatic u8 Tourmaline_CreatePlayerPic(s16, s16);\nstatic void Tourmaline_DestroyPlayerPic(u8);\nstatic void Task_NewGameBirchSpeech_Builder(u8);\n')

# ------------------------------------------------------------------ the builder
BUILDER = r'''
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
    BUILDER_ROW_DONE,
    BUILDER_ROW_COUNT,
};

#define BUILDER_PAL_TAG      0x7A10
#define BUILDER_ROW_HEIGHT   12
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
    [BUILDER_ROW_DONE]   = COMPOUND_STRING("DONE"),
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
    static const u8 sColors[3] = {1, 2, 3};
    u8 *str;
    u32 row;

    FillWindowPixelBuffer(sBuilder->windowId, PIXEL_FILL(1));
    for (row = 0; row < BUILDER_ROW_COUNT; row++)
    {
        u32 y = 1 + row * BUILDER_ROW_HEIGHT;
        if (row == sBuilder->cursor)
            AddTextPrinterParameterized3(sBuilder->windowId, FONT_SMALL, 0, y, sColors, TEXT_SKIP_DRAW, COMPOUND_STRING("{RIGHT_ARROW}"));
        AddTextPrinterParameterized3(sBuilder->windowId, FONT_SMALL, 8, y, sColors, TEXT_SKIP_DRAW, sBuilderRowLabels[row]);
        if (row != BUILDER_ROW_DONE)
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

static void Builder_Start(u8 taskId)
{
    struct SpritePalette palette;

    sBuilder = AllocZeroed(sizeof(*sBuilder));
    PlayerCustom_GetLook(&sBuilder->look);
    PlayerCustom_BuildPreview(&sBuilder->look, sBuilder->gfx, sBuilder->pal);

    sBuilder->windowId = AddWindow(&sBuilderWindowTemplate);
    DrawMainMenuWindowBorder(&sBuilderWindowTemplate, 0xF3);
    PutWindowTilemap(sBuilder->windowId);
    Builder_DrawRows();
    CopyWindowToVram(sBuilder->windowId, COPYWIN_FULL);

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

    if (++sBuilder->timer >= BUILDER_TURN_FRAMES)
    {
        sBuilder->timer = 0;
        Builder_SetFacing((sBuilder->facing + 1) % 4);
    }

    if (JOY_NEW(DPAD_UP))
    {
        sBuilder->cursor = (row == 0) ? BUILDER_ROW_COUNT - 1 : row - 1;
        PlaySE(SE_SELECT);
        Builder_DrawRows();
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        sBuilder->cursor = (row + 1) % BUILDER_ROW_COUNT;
        PlaySE(SE_SELECT);
        Builder_DrawRows();
    }
    else if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT) && count != 0)
    {
        value = Builder_GetValuePtr(row);
        if (JOY_NEW(DPAD_RIGHT))
            *value = (*value + 1) % count;
        else
            *value = (*value == 0) ? count - 1 : *value - 1;
        PlaySE(SE_SELECT);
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
        NewGameBirchSpeech_ClearGenderWindow(sBuilder->windowId, TRUE);
        RemoveWindow(sBuilder->windowId);
        Builder_Destroy();
        gSprites[gTasks[taskId].tPlayerSpriteId].x = 180;
        gTasks[taskId].func = Task_NewGameBirchSpeech_WhatsYourName;
    }
}

static void Task_NewGameBirchSpeech_BoyOrGirl(u8 taskId)
{'''
rep('\nstatic void Task_NewGameBirchSpeech_BoyOrGirl(u8 taskId)\n{', BUILDER)

rep('''    if (!RunTextPrintersAndIsPrinter0Active())
    {
        NewGameBirchSpeech_ShowGenderMenu();
        gTasks[taskId].func = Task_NewGameBirchSpeech_ChooseGender;
    }''', '''    if (!RunTextPrintersAndIsPrinter0Active())
    {
        Builder_Start(taskId);
        gTasks[taskId].func = Task_NewGameBirchSpeech_Builder;
    }''')

# prototypes for helpers used before their definition
rep('static void Task_NewGameBirchSpeech_Init(u8);\n',
    'static void Task_NewGameBirchSpeech_Init(u8);\nstatic void DrawMainMenuWindowBorder(const struct WindowTemplate *, u16);\n'
    if 'static void DrawMainMenuWindowBorder(const struct WindowTemplate *, u16);' not in s else
    'static void Task_NewGameBirchSpeech_Init(u8);\n')

open(PATH, 'w', encoding='utf-8').write(s)
print('patched', PATH)
