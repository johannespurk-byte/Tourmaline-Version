#!/usr/bin/env python3
"""Tourmaline mugshots, version 2 (run from the repository root after make_mugshot_gfx_v2.py).

- a completely new mugshot screen: letterbox, a band for each side, a steel divider with a VS
  emblem that pops in, and a name plate on each side (the opponent's class and name, the player's
  name); the screen stays a moment before it fades, so the names can be read
- every trainer picture sits better: the picture is moved up until the head is at the top of the
  cut-out, and it is centred on the head (worked out from the picture itself, also for the
  player's own picture from the character builder)
- 10 more colours (26): Crimson, Navy, Teal, Lime, Magenta, Violet, Indigo, Cyan, Rose, Sand
- the battle transition shows a team logo for eight more teams (Rocket, Galactic, Plasma, Flare,
  Skull, Yell, Aether, Macro Cosmos), like Aqua, Magma, Licht and Eternity
- the admins and bosses of every villain team (and Colress) get a mugshot in the team's colour
Refuses to run twice.
"""
import re

files = {}


def read(path):
    if path not in files:
        files[path] = open(path, encoding='utf-8').read()
    return files[path]


def sub(path, old, new):
    text = read(path)
    if text.count(old) != 1:
        raise SystemExit('%s: expected one match for %r, found %d' % (path, old[:80], text.count(old)))
    files[path] = text.replace(old, new)


H = 'include/battle_transition.h'
C = 'src/battle_transition.c'
if 'MUGSHOT_COLOR_CRIMSON' in read(H):
    raise SystemExit('already patched')

NEW_COLORS = ['CRIMSON', 'NAVY', 'TEAL', 'LIME', 'MAGENTA', 'VIOLET', 'INDIGO', 'CYAN', 'ROSE', 'SAND']
TEAMS = ['ROCKET', 'GALACTIC', 'PLASMA', 'FLARE', 'SKULL', 'YELL', 'AETHER', 'COSMOS']


def camel(s):
    return ''.join(w.title() for w in s.split('_'))


# ------------------------------------------------------------------ header
sub(H, '    MUGSHOT_COLOR_PLATINUM,\n    MUGSHOT_COLOR_COUNT',
    '    MUGSHOT_COLOR_PLATINUM,\n' + ''.join('    MUGSHOT_COLOR_%s,\n' % c for c in NEW_COLORS)
    + '    MUGSHOT_COLOR_COUNT')
sub(H, '    B_TRANSITION_ETERNITY,  // Tourmaline\n',
    '    B_TRANSITION_ETERNITY,  // Tourmaline\n' + ''.join('    B_TRANSITION_%s,  // Tourmaline\n' % t for t in TEAMS))

# ------------------------------------------------------------------ includes
text = read(C)
inc = ''.join('#include "%s"\n' % h for h in ('malloc.h', 'menu.h', 'string_util.h', 'text.h', 'window.h')
              if '#include "%s"' % h not in text)
sub(C, '#include "global.h"\n', '#include "global.h"\n' + inc)

# ------------------------------------------------------------------ team logos
sub(C, 'static void Task_Eternity(u8);\n',
    'static void Task_Eternity(u8);\n' + ''.join('static void Task_%s(u8);\n' % t.title() for t in TEAMS))
sub(C, 'static bool8 Eternity_SetGfx(struct Task *);\n',
    'static bool8 Eternity_SetGfx(struct Task *);\nstatic bool8 TeamLogo_Init(struct Task *);\n'
    'static bool8 TeamLogo_SetGfx(struct Task *);\n')
logo_data = ''.join(
    'static const u32 sTeam%s_Tileset[] = INCGFX_U32("graphics/battle_transitions/team_%s.png", ".4bpp.smol");\n'
    'static const u32 sTeam%s_Tilemap[] = INCGFX_U32("graphics/battle_transitions/team_%s.bin", ".smolTM");\n'
    'static const u16 sTeam%s_Palette[] = INCGFX_U16("graphics/battle_transitions/team_%s.pal", ".gbapal");\n'
    % (t.title(), t.lower(), t.title(), t.lower(), t.title(), t.lower()) for t in TEAMS)
logo_data += '''
// Tourmaline: the logos of eight more teams (make_mugshot_gfx_v2.py), shown like the Aqua and Magma logos
static const struct
{
    const u32 *tileset;
    const u32 *tilemap;
    const u16 *palette;
} sTeamLogos[] =
{
%s};

static EWRAM_DATA u8 sTeamLogoId = 0;
''' % ''.join('    {sTeam%s_Tileset, sTeam%s_Tilemap, sTeam%s_Palette},\n' % (t.title(), t.title(), t.title()) for t in TEAMS)
sub(C, 'static const u16 sTeamEternity_Palette[] = INCGFX_U16("graphics/battle_transitions/team_eternity.pal", ".gbapal");\n',
    'static const u16 sTeamEternity_Palette[] = INCGFX_U16("graphics/battle_transitions/team_eternity.pal", ".gbapal");\n'
    + logo_data)
sub(C, '    [B_TRANSITION_ETERNITY] = Task_Eternity,\n',
    '    [B_TRANSITION_ETERNITY] = Task_Eternity,\n'
    + ''.join('    [B_TRANSITION_%s] = Task_%s,\n' % (t, t.title()) for t in TEAMS))
sub(C, '''static const TransitionStateFunc sEternity_Funcs[] =
{
    Eternity_Init,
    Eternity_SetGfx,
    PatternWeave_Blend1,
    PatternWeave_Blend2,
    PatternWeave_FinishAppear,
    FramesCountdown,
    PatternWeave_CircularMask
};
''', '''static const TransitionStateFunc sEternity_Funcs[] =
{
    Eternity_Init,
    Eternity_SetGfx,
    PatternWeave_Blend1,
    PatternWeave_Blend2,
    PatternWeave_FinishAppear,
    FramesCountdown,
    PatternWeave_CircularMask
};

static const TransitionStateFunc sTeamLogo_Funcs[] =
{
    TeamLogo_Init,
    TeamLogo_SetGfx,
    PatternWeave_Blend1,
    PatternWeave_Blend2,
    PatternWeave_FinishAppear,
    FramesCountdown,
    PatternWeave_CircularMask
};
''')
sub(C, '''static void Task_Eternity(u8 taskId)
{
    while (sEternity_Funcs[gTasks[taskId].tState](&gTasks[taskId]));
}
''', '''static void Task_Eternity(u8 taskId)
{
    while (sEternity_Funcs[gTasks[taskId].tState](&gTasks[taskId]));
}

static void Task_TeamLogo(u8 taskId)
{
    while (sTeamLogo_Funcs[gTasks[taskId].tState](&gTasks[taskId]));
}
''' + ''.join('''
static void Task_%s(u8 taskId)
{
    sTeamLogoId = %d;
    Task_TeamLogo(taskId);
}
''' % (t.title(), i) for i, t in enumerate(TEAMS)))
sub(C, 'static bool8 Regi_Init(struct Task *task)\n{', '''static bool8 TeamLogo_Init(struct Task *task)
{
    u16 *tilemap, *tileset;

    task->tEndDelay = 60;
    InitPatternWeaveTransition(task);
    GetBg0TilesDst(&tilemap, &tileset);
    CpuFill16(0, tilemap, BG_SCREEN_SIZE);
    DecompressDataWithHeaderVram(sTeamLogos[sTeamLogoId].tileset, tileset);
    LoadPalette(sTeamLogos[sTeamLogoId].palette, BG_PLTT_ID(15), PLTT_SIZE_4BPP);

    task->tState++;
    return FALSE;
}

static bool8 TeamLogo_SetGfx(struct Task *task)
{
    u16 *tilemap, *tileset;

    GetBg0TilesDst(&tilemap, &tileset);
    DecompressDataWithHeaderVram(sTeamLogos[sTeamLogoId].tilemap, tilemap);
    SetSinWave((s16*)gScanlineEffectRegBuffers[0], 0, task->tSinIndex, 132, task->tAmplitude, DISPLAY_HEIGHT);

    task->tState++;
    return FALSE;
}

static bool8 Regi_Init(struct Task *task)
{''')

# ------------------------------------------------------------------ the colours
sub(C, 'static const u16 sMugshotPal_Brendan[]',
    ''.join('static const u16 sMugshotPal_%s[] = INCGFX_U16("graphics/battle_transitions/%s_bg.pal", ".gbapal");\n'
            % (camel(c), c.lower()) for c in NEW_COLORS) + 'static const u16 sMugshotPal_Brendan[]')
sub(C, '    [MUGSHOT_COLOR_PLATINUM] = sMugshotPal_Platinum,\n',
    '    [MUGSHOT_COLOR_PLATINUM] = sMugshotPal_Platinum,\n'
    + ''.join('    [MUGSHOT_COLOR_%s] = sMugshotPal_%s,\n' % (c, camel(c)) for c in NEW_COLORS))

# ------------------------------------------------------------------ the mugshot screen
sub(C, '#define tPartnerSpriteId    data[13]\n', '''#define tPartnerSpriteId    data[13]
#define tHoldTimer          data[5]

// Tourmaline: the new mugshot screen (patch_mugshots_v2.py)
#define MUGSHOT_OPPONENT_X      176
#define MUGSHOT_OPPONENT_B_X     92
#define MUGSHOT_OPPONENT_Y       44
#define MUGSHOT_PLAYER_X         64
#define MUGSHOT_PARTNER_X       152
#define MUGSHOT_PLAYER_Y        114
#define MUGSHOT_HOLD_FRAMES      44   // the finished screen stays this long before the fade

#define TAG_MUGSHOT_EXTRA       0x6E40
#define PALTAG_MUGSHOT_EXTRA    0x6E40

enum
{
    MUGSHOT_PLATE_OPP_L,
    MUGSHOT_PLATE_OPP_R,
    MUGSHOT_PLATE_PLY_L,
    MUGSHOT_PLATE_PLY_R,
    MUGSHOT_VS,
    MUGSHOT_EXTRA_COUNT
};

static EWRAM_DATA u8 sMugshotExtraSpriteIds[MUGSHOT_EXTRA_COUNT] = {0};

static const u32 sMugshotPlateOpponent_Gfx[] = INCGFX_U32("graphics/battle_transitions/mugshot_plate_opponent.png", ".4bpp");
static const u32 sMugshotPlatePlayer_Gfx[] = INCGFX_U32("graphics/battle_transitions/mugshot_plate_player.png", ".4bpp");
static const u32 sMugshotVs_Gfx[] = INCGFX_U32("graphics/battle_transitions/mugshot_vs.png", ".4bpp");
static const u16 sMugshotPlate_Pal[] = INCGFX_U16("graphics/battle_transitions/mugshot_plate.pal", ".gbapal");

static const struct OamData sOam_MugshotExtra =
{
    .affineMode = ST_OAM_AFFINE_OFF,
    .shape = SPRITE_SHAPE(64x32),
    .size = SPRITE_SIZE(64x32),
    .priority = 0,
};

static void SpriteCB_MugshotVs(struct Sprite *);

static const struct SpriteTemplate sSpriteTemplate_MugshotPlate =
{
    .tileTag = TAG_MUGSHOT_EXTRA,
    .paletteTag = PALTAG_MUGSHOT_EXTRA,
    .oam = &sOam_MugshotExtra,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_MugshotTrainerPic,
};

static const struct SpriteTemplate sSpriteTemplate_MugshotVs =
{
    .tileTag = TAG_MUGSHOT_EXTRA + MUGSHOT_VS,
    .paletteTag = PALTAG_MUGSHOT_EXTRA,
    .oam = &sOam_MugshotExtra,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_MugshotVs,
};

static void StartMugshotExtra(u32 id)
{
    if (sMugshotExtraSpriteIds[id] < MAX_SPRITES)
        gSprites[sMugshotExtraSpriteIds[id]].data[0]++;
}
''')

# Start the plates with the trainer pictures, then pop in the VS emblem.
sub(C, '''    // Start opponent slide
    IncrementTrainerPicState(task->tOpponentSpriteAId);
''', '''    // Start opponent slide
    IncrementTrainerPicState(task->tOpponentSpriteAId);
    StartMugshotExtra(MUGSHOT_PLATE_OPP_L);
    StartMugshotExtra(MUGSHOT_PLATE_OPP_R);
''')
sub(C, '''            IncrementTrainerPicState(task->tPartnerSpriteId);
        }
        IncrementTrainerPicState(task->tPlayerSpriteId);
''', '''            IncrementTrainerPicState(task->tPartnerSpriteId);
        }
        IncrementTrainerPicState(task->tPlayerSpriteId);
        StartMugshotExtra(MUGSHOT_PLATE_PLY_L);
        StartMugshotExtra(MUGSHOT_PLATE_PLY_R);
        if (sMugshotExtraSpriteIds[MUGSHOT_VS] < MAX_SPRITES)
            gSprites[sMugshotExtraSpriteIds[MUGSHOT_VS]].data[1] = TRUE;
''')
# Hold the finished screen a moment.
sub(C, '        if (IsTrainerPicSlideDone(task->tPartnerSpriteId))\n',
    '        if (IsTrainerPicSlideDone(task->tPartnerSpriteId) && ++task->tHoldTimer > MUGSHOT_HOLD_FRAMES)\n')
sub(C, '        if (IsTrainerPicSlideDone(task->tPlayerSpriteId))\n',
    '        if (IsTrainerPicSlideDone(task->tPlayerSpriteId) && ++task->tHoldTimer > MUGSHOT_HOLD_FRAMES)\n')

# The trainer pictures, the plates and the VS emblem.
text = read(C)
start = text.index('static void Mugshots_CreateTrainerPics(struct Task *task)\n{')
end = text.index('static void SpriteCB_MugshotTrainerPic(struct Sprite *sprite)\n{')
NEW_CREATE = r'''#define sTargetX     data[3]

// The pixel at (x, y) of a 64x64 trainer picture (4bpp tiles, eight in a row)
#define PIC_PIXEL(buf, px, py) (((buf)[((((py) / 8) * 8 + (px) / 8) * TILE_SIZE_4BPP) + ((py) % 8) * 4 + ((px) % 8) / 2] >> (((px) & 1) * 4)) & 0xF)

// Moves the picture up so that the head is near the top of the cut-out (the upper half of the
// picture, shown twice as big), and returns how far the head is from the middle, in screen pixels.
static s16 Mugshot_FitTrainerPic(u8 spriteId, const u8 *buffer)
{
    s32 x, y, top = -1, minX = 64, maxX = -1, shift;
    u32 *vram;

    for (y = 0; y < 64 && top < 0; y++)
    {
        for (x = 0; x < 64; x++)
        {
            if (PIC_PIXEL(buffer, x, y))
            {
                top = y;
                break;
            }
        }
    }
    if (top < 0)
        return 0;
    for (y = top; y < top + 14 && y < 64; y++)
    {
        for (x = 0; x < 64; x++)
        {
            if (PIC_PIXEL(buffer, x, y))
            {
                if (x < minX)
                    minX = x;
                if (x > maxX)
                    maxX = x;
            }
        }
    }
    shift = top - 3;
    if (shift > 24)
        shift = 24;
    if (shift > 0)
    {
        vram = (u32 *)(OBJ_VRAM0 + gSprites[spriteId].oam.tileNum * TILE_SIZE_4BPP);
        for (y = 0; y < 64; y++)
        {
            for (x = 0; x < 8; x++)
            {
                u32 *dst = vram + (((y / 8) * 8 + x) * TILE_SIZE_4BPP + (y % 8) * 4) / 4;
                if (y + shift < 64)
                    *dst = *(const u32 *)(buffer + (((y + shift) / 8) * 8 + x) * TILE_SIZE_4BPP + ((y + shift) % 8) * 4);
                else
                    *dst = 0;
            }
        }
    }
    if (maxX < 0)
        return 0;
    return (32 - (minX + maxX + 1) / 2) * 2;
}

static u8 CreateMugshotTrainerPic(enum TrainerPicID picId, s16 targetX, s16 y, bool32 fromRight)
{
    u8 *buffer = Alloc(TRAINER_PIC_SIZE);
    s16 offset = 0;
    u8 spriteId = CreateTrainerSprite(picId, fromRight ? DISPLAY_WIDTH + 64 : -64, y, 0, buffer);
    struct Sprite *sprite = &gSprites[spriteId];

    if (buffer != NULL)
    {
        offset = Mugshot_FitTrainerPic(spriteId, buffer);
        Free(buffer);
    }
    sprite->callback = SpriteCB_MugshotTrainerPic;
    sprite->subpriority = 2;
    sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
    sprite->oam.matrixNum = AllocOamMatrix();
    sprite->oam.shape = SPRITE_SHAPE(64x32);
    sprite->oam.size = SPRITE_SIZE(64x32);
    CalcCenterToCornerVec(sprite, SPRITE_SHAPE(64x32), SPRITE_SIZE(64x32), ST_OAM_AFFINE_DOUBLE);
    // the player's side looks to the right: mirrored
    SetOamMatrixRotationScaling(sprite->oam.matrixNum, fromRight ? -512 : 512, 512, 0);
    sprite->sTargetX = targetX + (fromRight ? -offset : offset);
    sprite->sSlideDir = fromRight;
    return spriteId;
}

// The plate graphic is 16x4 tiles (like a window); a sprite half is 8x4 tiles.
static inline u32 MugshotPlateTile(u32 i)
{
    return ((i % 16) / 8) * 32 + (i / 16) * 8 + i % 8;
}

static void Mugshot_PrintPlate(u8 *sheet, const u32 *plateGfx, const u8 *line1, const u8 *line2, bool32 player)
{
    static const u8 sOpponentColors[2][3] = {{0, 5, 1}, {0, 5, 7}};
    static const u8 sPlayerColors[2][3] = {{0, 5, 1}, {0, 5, 12}};
    const u8 (*colors)[3] = player ? sPlayerColors : sOpponentColors;
    struct WindowTemplate template = {.bg = 0, .tilemapLeft = 0, .tilemapTop = 0, .width = 16, .height = 4, .paletteNum = 15, .baseBlock = 1};
    const u8 *src = (const u8 *)plateGfx;
    s32 x1, x2;
    u32 windowId, i, j;
    u8 *text, *dst;

    for (i = 0; i < 64; i++)
        CpuCopy32(src + i * TILE_SIZE_4BPP, sheet + MugshotPlateTile(i) * TILE_SIZE_4BPP, TILE_SIZE_4BPP);
    windowId = AddWindow(&template);
    if (windowId == WINDOW_NONE)
        return;
    FillWindowPixelBuffer(windowId, PIXEL_FILL(0));
    if (player)
    {
        x1 = 120 - GetStringWidth(FONT_SMALL, line1, 0);
        x2 = 120 - GetStringWidth(FONT_NORMAL, line2, 0);
        if (x1 < 26)
            x1 = 26;
        if (x2 < 26)
            x2 = 26;
    }
    else
    {
        x1 = 8;
        x2 = 12;
    }
    AddTextPrinterParameterized3(windowId, FONT_SMALL, x1, 1, colors[0], TEXT_SKIP_DRAW, line1);
    AddTextPrinterParameterized3(windowId, FONT_NORMAL, x2, 14, colors[1], TEXT_SKIP_DRAW, line2);
    text = (u8 *)gWindows[windowId].tileData;
    for (i = 0; i < 64; i++)
    {
        dst = sheet + MugshotPlateTile(i) * TILE_SIZE_4BPP;
        for (j = 0; j < TILE_SIZE_4BPP; j++)
        {
            u8 t = text[i * TILE_SIZE_4BPP + j];
            if (t & 0x0F)
                dst[j] = (dst[j] & 0xF0) | (t & 0x0F);
            if (t & 0xF0)
                dst[j] = (dst[j] & 0x0F) | (t & 0xF0);
        }
    }
    RemoveWindow(windowId);
}

static u8 CreateMugshotPlateHalf(const u8 *gfx, u32 id, s16 targetX, s16 y, bool32 fromRight)
{
    struct SpriteSheet sheet = {gfx, 32 * TILE_SIZE_4BPP, TAG_MUGSHOT_EXTRA + id};
    struct SpriteTemplate template = sSpriteTemplate_MugshotPlate;
    u8 spriteId;

    template.tileTag = TAG_MUGSHOT_EXTRA + id;
    LoadSpriteSheet(&sheet);
    spriteId = CreateSprite(&template, targetX + (fromRight ? 160 : -160), y, 1);
    if (spriteId < MAX_SPRITES)
    {
        gSprites[spriteId].sTargetX = targetX;
        gSprites[spriteId].sSlideDir = fromRight;
    }
    return spriteId;
}

static void Mugshot_CreateExtras(bool32 twoOpponents, bool32 partner)
{
    u16 pal[16];
    u8 names[2 * TRAINER_NAME_LENGTH + 8];
    u8 *sheet, *end;
    const u8 *line2;
    enum MugshotColor color = GetTrainerMugshotColorFromId(TRAINER_BATTLE_PARAM.opponentA);
    struct SpritePalette spritePal = {pal, PALTAG_MUGSHOT_EXTRA};
    struct SpriteSheet vs = {sMugshotVs_Gfx, 32 * TILE_SIZE_4BPP, TAG_MUGSHOT_EXTRA + MUGSHOT_VS};
    u32 i;

    for (i = 0; i < MUGSHOT_EXTRA_COUNT; i++)
        sMugshotExtraSpriteIds[i] = MAX_SPRITES;
    if (color == MUGSHOT_COLOR_NONE || color >= ARRAY_COUNT(sOpponentMugshotsPals))
        color = MUGSHOT_COLOR_PURPLE;

    // the plates' palette: fixed colours, then the opponent's and the player's colour
    CpuCopy16(sMugshotPlate_Pal, pal, 6 * sizeof(u16));
    CpuCopy16(sOpponentMugshotsPals[color] + 5, pal + 6, 5 * sizeof(u16));
    CpuCopy16(sPlayerMugshotsPals[gSaveBlock2Ptr->playerGender], pal + 11, 5 * sizeof(u16));
    gReservedSpritePaletteCount = 12;
    if (LoadSpritePalette(&spritePal) == 0xFF)
        return;
    sheet = Alloc(64 * TILE_SIZE_4BPP);
    if (sheet == NULL)
        return;

    // the opponent's plate: class and name
    line2 = GetTrainerNameFromId(TRAINER_BATTLE_PARAM.opponentA);
    if (twoOpponents)
    {
        end = StringCopy(names, line2);
        end = StringCopy(end, COMPOUND_STRING(" & "));
        StringCopy(end, GetTrainerNameFromId(TRAINER_BATTLE_PARAM.opponentB));
        line2 = names;
    }
    Mugshot_PrintPlate(sheet, sMugshotPlateOpponent_Gfx, GetTrainerClassNameFromId(TRAINER_BATTLE_PARAM.opponentA), line2, FALSE);
    sMugshotExtraSpriteIds[MUGSHOT_PLATE_OPP_L] = CreateMugshotPlateHalf(sheet, MUGSHOT_PLATE_OPP_L, 32, 60, FALSE);
    sMugshotExtraSpriteIds[MUGSHOT_PLATE_OPP_R] = CreateMugshotPlateHalf(sheet + 32 * TILE_SIZE_4BPP, MUGSHOT_PLATE_OPP_R, 96, 60, FALSE);

    // the player's plate (not with a partner, whose picture stands there)
    if (!partner)
    {
        Mugshot_PrintPlate(sheet, sMugshotPlatePlayer_Gfx,
                           gSaveBlock2Ptr->playerGender == MALE ? COMPOUND_STRING("TRAINER") : COMPOUND_STRING("TRAINERIN"),
                           gSaveBlock2Ptr->playerName, TRUE);
        sMugshotExtraSpriteIds[MUGSHOT_PLATE_PLY_L] = CreateMugshotPlateHalf(sheet, MUGSHOT_PLATE_PLY_L, 144, 130, TRUE);
        sMugshotExtraSpriteIds[MUGSHOT_PLATE_PLY_R] = CreateMugshotPlateHalf(sheet + 32 * TILE_SIZE_4BPP, MUGSHOT_PLATE_PLY_R, 208, 130, TRUE);
    }
    Free(sheet);

    // the VS emblem in the middle, it pops in when the player slides in
    LoadSpriteSheet(&vs);
    i = CreateSprite(&sSpriteTemplate_MugshotVs, DISPLAY_WIDTH / 2, DISPLAY_HEIGHT / 2, 0);
    if (i < MAX_SPRITES)
    {
        struct Sprite *sprite = &gSprites[i];
        sprite->invisible = TRUE;
        sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
        sprite->oam.matrixNum = AllocOamMatrix();
        CalcCenterToCornerVec(sprite, SPRITE_SHAPE(64x32), SPRITE_SIZE(64x32), ST_OAM_AFFINE_DOUBLE);
        SetOamMatrixRotationScaling(sprite->oam.matrixNum, 0x100, 0x100, 0);
        sMugshotExtraSpriteIds[MUGSHOT_VS] = i;
    }
}

static void SpriteCB_MugshotVs(struct Sprite *sprite)
{
    static const s16 sScales[] = {0x30, 0x60, 0xA0, 0xE0, 0x130, 0x150, 0x138, 0x118, 0x100};

    if (!sprite->data[1])
        return;
    if (sprite->data[0] < (s16)ARRAY_COUNT(sScales) - 1)
        sprite->data[0]++;
    sprite->invisible = FALSE;
    SetOamMatrixRotationScaling(sprite->oam.matrixNum, sScales[sprite->data[0]], sScales[sprite->data[0]], 0);
}

static void Mugshots_CreateTrainerPics(struct Task *task)
{
    bool32 twoOpponents = TRAINER_BATTLE_PARAM.opponentB != TRAINER_NONE && HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS);
    bool32 partner = gPartnerTrainerId != TRAINER_PARTNER(PARTNER_NONE) && HasAnyBattleFlags(BATTLE_TYPE_INGAME_PARTNER);

    gReservedSpritePaletteCount = 10;
    if (twoOpponents)
        task->tOpponentSpriteBId = CreateMugshotTrainerPic(GetTrainerPicFromId(TRAINER_BATTLE_PARAM.opponentB),
                                                           MUGSHOT_OPPONENT_B_X, MUGSHOT_OPPONENT_Y, FALSE);
    task->tOpponentSpriteAId = CreateMugshotTrainerPic(GetTrainerPicFromId(TRAINER_BATTLE_PARAM.opponentA),
                                                       twoOpponents ? MUGSHOT_OPPONENT_X + 12 : MUGSHOT_OPPONENT_X,
                                                       MUGSHOT_OPPONENT_Y, FALSE);
    if (twoOpponents)
        gSprites[task->tOpponentSpriteBId].callback = SpriteCB_MugshotTrainerPicPartner;
    gReservedSpritePaletteCount = 12;
    if (partner)
    {
        task->tPartnerSpriteId = CreateMugshotTrainerPic(GetTrainerPicFromId(gPartnerTrainerId),
                                                         MUGSHOT_PARTNER_X, MUGSHOT_PLAYER_Y, TRUE);
        gSprites[task->tPartnerSpriteId].callback = SpriteCB_MugshotTrainerPicPartner;
    }
    task->tPlayerSpriteId = CreateMugshotTrainerPic(PlayerGenderToFrontTrainerPicId(gSaveBlock2Ptr->playerGender),
                                                    partner ? MUGSHOT_PLAYER_X - 8 : MUGSHOT_PLAYER_X, MUGSHOT_PLAYER_Y, TRUE);
    Mugshot_CreateExtras(twoOpponents, partner);
}

'''
files[C] = text[:start] + NEW_CREATE + text[end:]

# the slides: fast, then ease into the target
sub(C, '''static bool8 MugshotTrainerPic_Slide(struct Sprite *sprite)
{
    sprite->x += sprite->sSlideSpeed;

    // Advance state when pic passes ~40% of screen
    if (sprite->sSlideDir && sprite->x < DISPLAY_WIDTH - 107)
        sprite->sState++;
    else if (!sprite->sSlideDir && sprite->x > 103)
        sprite->sState++;
    return FALSE;
}

static bool8 MugshotTrainerPic_SlidePartner(struct Sprite *sprite)
{
    sprite->x += sprite->sSlideSpeed;

    // Advance state when pic passes ~40% of screen
    if (sprite->sSlideDir && sprite->x < DISPLAY_WIDTH - 60)
        sprite->sState++;
    else if (!sprite->sSlideDir && sprite->x > 60)
        sprite->sState++;
    return FALSE;
}

static bool8 MugshotTrainerPic_SlideSlow(struct Sprite *sprite)
{
    // Add acceleration value to speed, then add speed.
    // For both sides acceleration is opposite speed, so slide slows down.
    sprite->sSlideSpeed += sprite->sSlideAccel;
    sprite->x += sprite->sSlideSpeed;

    // Advance state when slide comes to a stop
    if (sprite->sSlideSpeed == 0)
    {
        sprite->sState++;
        sprite->sSlideAccel = -sprite->sSlideAccel;
        sprite->sDone = TRUE;
    }
    return FALSE;
}''', '''// Tourmaline: slide fast until close to the target, then ease into it
static bool8 MugshotTrainerPic_Slide(struct Sprite *sprite)
{
    sprite->x += sprite->sSlideSpeed;

    if ((sprite->sSlideDir && sprite->x <= sprite->sTargetX + 40)
     || (!sprite->sSlideDir && sprite->x >= sprite->sTargetX - 40))
        sprite->sState++;
    return FALSE;
}

static bool8 MugshotTrainerPic_SlidePartner(struct Sprite *sprite)
{
    return MugshotTrainerPic_Slide(sprite);
}

static bool8 MugshotTrainerPic_SlideSlow(struct Sprite *sprite)
{
    s16 distance = sprite->sTargetX - sprite->x;
    s16 step = distance / 3;

    if (step == 0)
        step = (distance > 0) - (distance < 0);
    sprite->x += step;

    if (sprite->x == sprite->sTargetX)
    {
        sprite->sState++;
        sprite->sSlideSpeed = 0;
        sprite->sSlideAccel = sprite->sSlideDir ? 1 : -1;
        sprite->sDone = TRUE;
    }
    return FALSE;
}''')

# ------------------------------------------------------------------ battle_setup.c: the team logos
TEAM_PICS = {
    'ROCKET': ['ROCKET_GRUNT_M_FRLG', 'ROCKET_GRUNT_F_FRLG', 'ARCHER', 'LEADER_GIOVANNI_FRLG'],
    'GALACTIC': ['GALACTIC_GRUNT_M', 'GALACTIC_GRUNT_F', 'MARS', 'SATURN', 'CYRUS'],
    'PLASMA': ['PLASMA_GRUNT_M_BW2', 'PLASMA_GRUNT_F_BW2', 'PLASMA_SAGE', 'ZINZOLIN', 'SHADOW_TRIAD', 'GHETSIS_BW2',
               'COLRESS'],
    'FLARE': ['FLARE_GRUNT_M', 'FLARE_ADMIN_F', 'FLARE_ADMIN_M', 'XEROSIC', 'BRYONY', 'CELOSIA', 'ALIANA', 'MABLE',
              'LYSANDRE'],
    'SKULL': ['SKULL_GRUNT_M', 'SKULL_GRUNT_F', 'PLUMERIA', 'GUZMA'],
    'YELL': ['YELL_GRUNT_M', 'YELL_GRUNT_F', 'PIERS'],
    'AETHER': ['FABA', 'LUSAMINE'],
}
known = set(re.findall(r'TRAINER_PIC_(\w+)', read('include/constants/trainers.h')))
cases = ''
for team, pics in TEAM_PICS.items():
    pics = [p for p in pics if p in known]
    cases += ''.join('    case TRAINER_PIC_%s:\n' % p for p in pics) + '        return B_TRANSITION_%s;\n' % team
sub('src/battle_setup.c', '''    switch (GetTrainerBattleType(trainerId))
    {
    case TRAINER_BATTLE_TYPE_SINGLES:
        minPartyCount = 1;''', '''    // Tourmaline: the logos of the other teams (patch_mugshots_v2.py)
    if (trainerClass == TRAINER_CLASS_TEAM_ROCKET_FRLG || trainerClass == TRAINER_CLASS_BOSS_FRLG)
        return B_TRANSITION_ROCKET;
    switch (GetTrainerPicFromId(TRAINER_BATTLE_PARAM.opponentA))
    {
%s    default:
        break;
    }
    if (GetTrainerEncounterMusicId(TRAINER_BATTLE_PARAM.opponentA) == TRAINER_ENCOUNTER_MUSIC_COSMOS)
        return B_TRANSITION_COSMOS;

    switch (GetTrainerBattleType(trainerId))
    {
    case TRAINER_BATTLE_TYPE_SINGLES:
        minPartyCount = 1;''' % cases)

# ------------------------------------------------------------------ trainers.party: team mugshots
MUGSHOTS = {
    'Navy': ['AQUA_ADMIN_M', 'AQUA_ADMIN_F', 'SHELLY', 'AQUA_LEADER_ARCHIE'],
    'Crimson': ['MAGMA_ADMIN', 'TABITHA', 'COURTNEY', 'MAGMA_LEADER_MAXIE'],
    'Black': ['ARCHER', 'LEADER_GIOVANNI_FRLG'],
    'Teal': ['MARS', 'SATURN', 'CYRUS'],
    'Indigo': ['PLASMA_SAGE', 'ZINZOLIN', 'SHADOW_TRIAD', 'GHETSIS_BW2'],
    'Cyan': ['COLRESS'],
    'Orange': ['FLARE_ADMIN_F', 'FLARE_ADMIN_M', 'XEROSIC', 'BRYONY', 'CELOSIA', 'ALIANA', 'MABLE', 'LYSANDRE'],
    'Silver': ['PLUMERIA', 'GUZMA'],
    'Magenta': ['PIERS'],
    'White': ['FABA', 'LUSAMINE'],
    'Sand': ['LICHT_ADMIN_M', 'LICHT_ADMIN_F', 'LICHT_LEADER'],
    'Violet': ['ETERNITY_ADMIN', 'ETERNITY_LEADER'],
}
by_pic = {p: col for col, pics in MUGSHOTS.items() for p in pics}
P = 'src/data/trainers.party'
blocks = re.split(r'(?m)^(?==== )', read(P))
count = {}
for i, b in enumerate(blocks):
    m = re.search(r'(?m)^Pic: (.+)$', b)
    if not m or not b.startswith('=== TRAINER_'):
        continue
    pic = re.sub(r'[^A-Z0-9]+', '_', m.group(1).strip().upper()).strip('_')
    color = by_pic.get(pic)
    if color is None:
        continue
    head, sep, rest = b.partition('\n\n')
    head = '\n'.join(l for l in head.split('\n') if not l.startswith('Mugshot:'))
    blocks[i] = head + '\nMugshot: ' + color + sep + rest
    count[pic] = count.get(pic, 0) + 1
files[P] = ''.join(blocks)
print('team mugshots:', sum(count.values()), count)

for path, t in files.items():
    open(path, 'w', encoding='utf-8').write(t)
print('patched', len(files), 'files')
