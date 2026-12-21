#!/usr/bin/env python3
"""Tourmaline: Team Licht and Team Eternity.

Adds the trainer classes, trainer pictures, overworld sprites, their battle transitions (the
logos of make_teams_gfx.py), their battle music, and nine trainers: grunts, admins and the two
leaders. Run from the repository root after make_teams_gfx.py. Writes nothing if any patch
does not apply.
"""
import sys

files = {}


def load(path):
    if path not in files:
        files[path] = open(path, encoding='utf-8').read()
    return files[path]


def sub(path, old, new):
    text = load(path)
    n = text.count(old)
    if n != 1:
        sys.exit(f'{path}: expected 1 match, found {n}:\n{old}')
    files[path] = text.replace(old, new)


if 'TRAINER_CLASS_TEAM_LICHT' in load('include/constants/trainers.h'):
    sys.exit('the teams are already there')

# ---------------------------------------------------------------- trainer pictures
PICS = [  # constant suffix, symbol, file
    ('LICHT_GRUNT_M', 'LichtGruntM', 'licht_grunt_m'),
    ('LICHT_GRUNT_F', 'LichtGruntF', 'licht_grunt_f'),
    ('LICHT_ADMIN_M', 'LichtAdminM', 'licht_admin_m'),
    ('LICHT_ADMIN_F', 'LichtAdminF', 'licht_admin_f'),
    ('LICHT_LEADER', 'LichtLeader', 'licht_leader'),
    ('ETERNITY_GRUNT_M', 'EternityGruntM', 'eternity_grunt_m'),
    ('ETERNITY_GRUNT_F', 'EternityGruntF', 'eternity_grunt_f'),
    ('ETERNITY_ADMIN', 'EternityAdmin', 'eternity_admin'),
    ('ETERNITY_LEADER', 'EternityLeader', 'eternity_leader'),
]
sub('include/constants/trainers.h', '    TRAINER_PIC_ARCHER,\n\n    TRAINER_PIC_COUNT,',
    '    TRAINER_PIC_ARCHER,\n    // Tourmaline: Team Licht and Team Eternity\n'
    + ''.join(f'    TRAINER_PIC_{c},\n' for c, _, _ in PICS) + '\n    TRAINER_PIC_COUNT,')
g = 'src/data/graphics/trainers.h'
sub(g, 'const u16 gTrainerPalette_Archer[] = INCGFX_U16("graphics/trainers/front_pics/archer.png", ".gbapal");\n',
    'const u16 gTrainerPalette_Archer[] = INCGFX_U16("graphics/trainers/front_pics/archer.png", ".gbapal");\n'
    + ''.join(f'const u32 gTrainerFrontPic_{s}[] = INCGFX_U32("graphics/trainers/front_pics/{f}.png", ".4bpp.smol");\n'
              f'const u16 gTrainerPalette_{s}[] = INCGFX_U16("graphics/trainers/front_pics/{f}.png", ".gbapal");\n'
              for _, s, f in PICS))
sub(g, '''        .frontPic = TRAINER_FRONT_PIC(gTrainerFrontPic_Archer, gTrainerPalette_Archer),
    },
''', '''        .frontPic = TRAINER_FRONT_PIC(gTrainerFrontPic_Archer, gTrainerPalette_Archer),
    },
''' + ''.join(f'''    [TRAINER_PIC_{c}] =
    {{
        .frontPic = TRAINER_FRONT_PIC(gTrainerFrontPic_{s}, gTrainerPalette_{s}),
    }},
''' for c, s, _ in PICS))

# ---------------------------------------------------------------- trainer classes
CLASSES = [('TEAM_LICHT', 'TEAM LICHT'), ('LICHT_ADMIN', 'LICHT ADMIN'), ('LICHT_LEADER', 'LICHT BOSS'),
           ('TEAM_ETERNITY', 'ETERNITY'), ('ETERNITY_ADMIN', 'ETERN. ADMIN'), ('ETERNITY_LEADER', 'ETERN. BOSS')]
sub('include/constants/trainers.h', '    TRAINER_CLASS_PAINTER_FRLG,\n\n    TRAINER_CLASS_COUNT,',
    '    TRAINER_CLASS_PAINTER_FRLG,\n    // Tourmaline\n'
    + ''.join(f'    TRAINER_CLASS_{c},\n' for c, _ in CLASSES) + '\n    TRAINER_CLASS_COUNT,')
b = 'src/battle_main.c'
sub(b, '    [TRAINER_CLASS_TEAM_AQUA] = { _("TEAM AQUA") },\n',
    '    [TRAINER_CLASS_TEAM_AQUA] = { _("TEAM AQUA") },\n'
    + ''.join(f'    [TRAINER_CLASS_{c}] = {{ _("{n}"), {12 if "LEADER" in c else 8 if "ADMIN" in c else 5} }},\n' for c, n in CLASSES))
sub(b, '''        case TRAINER_CLASS_MAGMA_LEADER:
            PlayBGM(MUS_VICTORY_AQUA_MAGMA);''', '''        case TRAINER_CLASS_MAGMA_LEADER:
''' + ''.join(f'        case TRAINER_CLASS_{c}:\n' for c, _ in CLASSES) + '''            PlayBGM(MUS_VICTORY_AQUA_MAGMA);''')

# ---------------------------------------------------------------- music
sub('src/pokemon.c', '''        case TRAINER_CLASS_LEADER:
            return MUS_TM_VS_GYM_LEADER;''', '''        case TRAINER_CLASS_TEAM_LICHT:
            return MUS_TM_VS_LICHT;
        case TRAINER_CLASS_LICHT_ADMIN:
        case TRAINER_CLASS_LICHT_LEADER:
            return MUS_TM_VS_LICHT_BOSS;
        case TRAINER_CLASS_TEAM_ETERNITY:
            return MUS_TM_VS_ETERNITY;
        case TRAINER_CLASS_ETERNITY_ADMIN:
        case TRAINER_CLASS_ETERNITY_LEADER:
            return MUS_TM_VS_ETERNITY_BOSS;
        case TRAINER_CLASS_LEADER:
            return MUS_TM_VS_GYM_LEADER;''')

# ---------------------------------------------------------------- battle transitions with the logos
sub('include/battle_transition.h', '    B_TRANSITION_FRONTIER_CIRCLES_SYMMETRIC_SPIRAL_IN_SEQ,\n    B_TRANSITION_COUNT',
    '    B_TRANSITION_FRONTIER_CIRCLES_SYMMETRIC_SPIRAL_IN_SEQ,\n    B_TRANSITION_LICHT,     // Tourmaline\n'
    '    B_TRANSITION_ETERNITY,  // Tourmaline\n    B_TRANSITION_COUNT')
t = 'src/battle_transition.c'
sub(t, 'static void Task_Magma(u8);\n', 'static void Task_Magma(u8);\nstatic void Task_Licht(u8);\nstatic void Task_Eternity(u8);\n')
sub(t, 'static bool8 Magma_SetGfx(struct Task *);\n',
    'static bool8 Magma_SetGfx(struct Task *);\nstatic bool8 Licht_Init(struct Task *);\nstatic bool8 Licht_SetGfx(struct Task *);\n'
    'static bool8 Eternity_Init(struct Task *);\nstatic bool8 Eternity_SetGfx(struct Task *);\n')
sub(t, 'static const u32 sTeamMagma_Tilemap[] = INCGFX_U32("graphics/battle_transitions/team_magma.bin", ".smolTM");\n',
    'static const u32 sTeamMagma_Tilemap[] = INCGFX_U32("graphics/battle_transitions/team_magma.bin", ".smolTM");\n'
    'static const u32 sTeamLicht_Tileset[] = INCGFX_U32("graphics/battle_transitions/team_licht.png", ".4bpp.smol");\n'
    'static const u32 sTeamLicht_Tilemap[] = INCGFX_U32("graphics/battle_transitions/team_licht.bin", ".smolTM");\n'
    'static const u16 sTeamLicht_Palette[] = INCGFX_U16("graphics/battle_transitions/team_licht.pal", ".gbapal");\n'
    'static const u32 sTeamEternity_Tileset[] = INCGFX_U32("graphics/battle_transitions/team_eternity.png", ".4bpp.smol");\n'
    'static const u32 sTeamEternity_Tilemap[] = INCGFX_U32("graphics/battle_transitions/team_eternity.bin", ".smolTM");\n'
    'static const u16 sTeamEternity_Palette[] = INCGFX_U16("graphics/battle_transitions/team_eternity.pal", ".gbapal");\n')
sub(t, '    [B_TRANSITION_FRONTIER_CIRCLES_SYMMETRIC_SPIRAL_IN_SEQ] = Task_FrontierCirclesSymmetricSpiralInSeq,\n',
    '    [B_TRANSITION_FRONTIER_CIRCLES_SYMMETRIC_SPIRAL_IN_SEQ] = Task_FrontierCirclesSymmetricSpiralInSeq,\n'
    '    [B_TRANSITION_LICHT] = Task_Licht,\n    [B_TRANSITION_ETERNITY] = Task_Eternity,\n')
sub(t, '''static const TransitionStateFunc sBigPokeball_Funcs[] =''', '''static const TransitionStateFunc sLicht_Funcs[] =
{
    Licht_Init,
    Licht_SetGfx,
    PatternWeave_Blend1,
    PatternWeave_Blend2,
    PatternWeave_FinishAppear,
    FramesCountdown,
    PatternWeave_CircularMask
};

static const TransitionStateFunc sEternity_Funcs[] =
{
    Eternity_Init,
    Eternity_SetGfx,
    PatternWeave_Blend1,
    PatternWeave_Blend2,
    PatternWeave_FinishAppear,
    FramesCountdown,
    PatternWeave_CircularMask
};

static const TransitionStateFunc sBigPokeball_Funcs[] =''')
sub(t, '''static void Task_Magma(u8 taskId)
{
    while (sMagma_Funcs[gTasks[taskId].tState](&gTasks[taskId]));
}
''', '''static void Task_Magma(u8 taskId)
{
    while (sMagma_Funcs[gTasks[taskId].tState](&gTasks[taskId]));
}

static void Task_Licht(u8 taskId)
{
    while (sLicht_Funcs[gTasks[taskId].tState](&gTasks[taskId]));
}

static void Task_Eternity(u8 taskId)
{
    while (sEternity_Funcs[gTasks[taskId].tState](&gTasks[taskId]));
}
''')
sub(t, '''static bool8 Regi_Init(struct Task *task)''', '''// Tourmaline: the logos of Team Licht and Team Eternity, shown like the Aqua and Magma logos
static bool8 Licht_Init(struct Task *task)
{
    u16 *tilemap, *tileset;

    task->tEndDelay = 60;
    InitPatternWeaveTransition(task);
    GetBg0TilesDst(&tilemap, &tileset);
    CpuFill16(0, tilemap, BG_SCREEN_SIZE);
    DecompressDataWithHeaderVram(sTeamLicht_Tileset, tileset);
    LoadPalette(sTeamLicht_Palette, BG_PLTT_ID(15), sizeof(sTeamLicht_Palette));

    task->tState++;
    return FALSE;
}

static bool8 Eternity_Init(struct Task *task)
{
    u16 *tilemap, *tileset;

    task->tEndDelay = 60;
    InitPatternWeaveTransition(task);
    GetBg0TilesDst(&tilemap, &tileset);
    CpuFill16(0, tilemap, BG_SCREEN_SIZE);
    DecompressDataWithHeaderVram(sTeamEternity_Tileset, tileset);
    LoadPalette(sTeamEternity_Palette, BG_PLTT_ID(15), sizeof(sTeamEternity_Palette));

    task->tState++;
    return FALSE;
}

static bool8 Regi_Init(struct Task *task)''')
sub(t, '''static bool8 Regice_SetGfx(struct Task *task)''', '''static bool8 Licht_SetGfx(struct Task *task)
{
    u16 *tilemap, *tileset;

    GetBg0TilesDst(&tilemap, &tileset);
    DecompressDataWithHeaderVram(sTeamLicht_Tilemap, tilemap);
    SetSinWave((s16*)gScanlineEffectRegBuffers[0], 0, task->tSinIndex, 132, task->tAmplitude, DISPLAY_HEIGHT);

    task->tState++;
    return FALSE;
}

static bool8 Eternity_SetGfx(struct Task *task)
{
    u16 *tilemap, *tileset;

    GetBg0TilesDst(&tilemap, &tileset);
    DecompressDataWithHeaderVram(sTeamEternity_Tilemap, tilemap);
    SetSinWave((s16*)gScanlineEffectRegBuffers[0], 0, task->tSinIndex, 132, task->tAmplitude, DISPLAY_HEIGHT);

    task->tState++;
    return FALSE;
}

static bool8 Regice_SetGfx(struct Task *task)''')
sub('src/battle_setup.c', '''    if (trainerClass == TRAINER_CLASS_TEAM_MAGMA
        || trainerClass == TRAINER_CLASS_MAGMA_LEADER''', '''    if (trainerClass == TRAINER_CLASS_TEAM_LICHT
        || trainerClass == TRAINER_CLASS_LICHT_ADMIN
        || trainerClass == TRAINER_CLASS_LICHT_LEADER)
        return B_TRANSITION_LICHT;

    if (trainerClass == TRAINER_CLASS_TEAM_ETERNITY
        || trainerClass == TRAINER_CLASS_ETERNITY_ADMIN
        || trainerClass == TRAINER_CLASS_ETERNITY_LEADER)
        return B_TRANSITION_ETERNITY;

    if (trainerClass == TRAINER_CLASS_TEAM_MAGMA
        || trainerClass == TRAINER_CLASS_MAGMA_LEADER''')

# ---------------------------------------------------------------- overworld sprites
OW = [  # constant suffix, symbol, file, palette tag
    ('LICHT_GRUNT_M', 'LichtGruntM', 'team_licht/grunt_m', 0x1220),
    ('LICHT_GRUNT_F', 'LichtGruntF', 'team_licht/grunt_f', 0x1221),
    ('LICHT_LEADER', 'LichtLeader', 'team_licht/leader', 0x1222),
    ('ETERNITY_GRUNT_M', 'EternityGruntM', 'team_eternity/grunt_m', 0x1223),
    ('ETERNITY_GRUNT_F', 'EternityGruntF', 'team_eternity/grunt_f', 0x1224),
    ('ETERNITY_LEADER', 'EternityLeader', 'team_eternity/leader', 0x1225),
]
e = 'include/constants/event_objects.h'
sub(e, '    OBJ_EVENT_GFX_PIERS,\n', '    OBJ_EVENT_GFX_PIERS,\n    // Tourmaline: Team Licht and Team Eternity\n'
    + ''.join(f'    OBJ_EVENT_GFX_{c},\n' for c, _, _, _ in OW))
sub(e, '#define OBJ_EVENT_PAL_TAG_PIERS 0x1203\n', '#define OBJ_EVENT_PAL_TAG_PIERS 0x1203\n'
    + ''.join(f'#define OBJ_EVENT_PAL_TAG_{c:<20} 0x{tag:04X}\n' for c, _, _, tag in OW))
sub('src/data/object_events/object_event_graphics.h',
    'const u16 gObjectEventPal_Piers[] = INCGFX_U16("graphics/object_events/pics/people/piers.png", ".gbapal");\n',
    'const u16 gObjectEventPal_Piers[] = INCGFX_U16("graphics/object_events/pics/people/piers.png", ".gbapal");\n'
    + ''.join(f'const u32 gObjectEventPic_{s}[] = INCGFX_U32("graphics/object_events/pics/people/{f}.png", ".4bpp", "-mwidth 2 -mheight 4");\n'
              f'const u16 gObjectEventPal_{s}[] = INCGFX_U16("graphics/object_events/pics/people/{f}.png", ".gbapal");\n'
              for _, s, f, _ in OW))
sub('src/data/object_events/object_event_pic_tables.h',
    'static const struct SpriteFrameImage sPicTable_Piers[] = {\n    overworld_ascending_frames(gObjectEventPic_Piers, 4, 4),\n};\n',
    'static const struct SpriteFrameImage sPicTable_Piers[] = {\n    overworld_ascending_frames(gObjectEventPic_Piers, 4, 4),\n};\n'
    + ''.join(f'\nstatic const struct SpriteFrameImage sPicTable_{s}[] = {{\n    overworld_ascending_frames(gObjectEventPic_{s}, 2, 4),\n}};\n'
              for _, s, _, _ in OW))
gi = 'src/data/object_events/object_event_graphics_info.h'
text = load(gi)
files[gi] = text.rstrip('\n') + '\n' + ''.join(f'''
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_{s} = {{
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_{c},
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 256,
    .width = 16,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_1,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .tracks = TRACKS_FOOT,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_16x32,
    .subspriteTables = sOamTables_16x32,
    .anims = sAnimTable_Standard,
    .images = sPicTable_{s},
    .affineAnims = gDummySpriteAffineAnimTable,
}};
''' for c, s, _, _ in OW)
pp = 'src/data/object_events/object_event_graphics_info_pointers.h'
sub(pp, 'extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Piers;\n',
    'extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Piers;\n'
    + ''.join(f'extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_{s};\n' for _, s, _, _ in OW))
sub(pp, '    [OBJ_EVENT_GFX_PIERS] = &gObjectEventGraphicsInfo_Piers,\n',
    '    [OBJ_EVENT_GFX_PIERS] = &gObjectEventGraphicsInfo_Piers,\n'
    + ''.join(f'    [OBJ_EVENT_GFX_{c}] = &gObjectEventGraphicsInfo_{s},\n' for c, s, _, _ in OW))
sub('src/event_object_movement.c', '    {gObjectEventPal_Piers, OBJ_EVENT_PAL_TAG_PIERS},\n',
    '    {gObjectEventPal_Piers, OBJ_EVENT_PAL_TAG_PIERS},\n'
    + ''.join(f'    {{gObjectEventPal_{s}, OBJ_EVENT_PAL_TAG_{c}}},\n' for c, s, _, _ in OW))

# ---------------------------------------------------------------- trainers
TRAINERS = ['LICHT_GRUNT_1', 'LICHT_GRUNT_2', 'LICHT_ADMIN_SOLARA', 'LICHT_ADMIN_HELIO', 'LICHT_LEADER_LUMEN',
            'ETERNITY_GRUNT_1', 'ETERNITY_GRUNT_2', 'ETERNITY_ADMIN_NYX', 'ETERNITY_LEADER_AEON']
o = 'include/constants/opponents.h'
sub(o, '#define TRAINER_MAY_PLACEHOLDER             854\n', '#define TRAINER_MAY_PLACEHOLDER             854\n'
    '// Tourmaline: Team Licht and Team Eternity\n'
    + ''.join(f'#define TRAINER_{n:<32}{855 + i}\n' for i, n in enumerate(TRAINERS)))
sub(o, '#define TRAINERS_COUNT_EMERALD     855', '#define TRAINERS_COUNT_EMERALD     864')

PARTY = '''
=== TRAINER_LICHT_GRUNT_1 ===
Name: GRUNT
Class: Team Licht
Pic: Licht Grunt M
Gender: Male
Music: Aqua
Double Battle: No
AI: Basic Trainer

Morelull
Level: 14

Fletchling
Level: 15

=== TRAINER_LICHT_GRUNT_2 ===
Name: GRUNT
Class: Team Licht
Pic: Licht Grunt F
Gender: Female
Music: Aqua
Double Battle: No
AI: Basic Trainer

Hatenna
Level: 15

Flabébé
Level: 15

=== TRAINER_LICHT_ADMIN_SOLARA ===
Name: SOLARA
Class: Licht Admin
Pic: Licht Admin F
Gender: Female
Music: Aqua
Items: Super Potion / Super Potion
Double Battle: No
AI: Basic Trainer
Mugshot: Orange

Litleo
Level: 24

Morgrem
Level: 25

Ponyta-Galar
Level: 26

=== TRAINER_LICHT_ADMIN_HELIO ===
Name: HELIO
Class: Licht Admin
Pic: Licht Admin M
Gender: Male
Music: Aqua
Items: Super Potion / Super Potion
Double Battle: No
AI: Basic Trainer
Mugshot: Yellow

Solrock
Level: 25

Helioptile
Level: 25

Staravia
Level: 26

=== TRAINER_LICHT_LEADER_LUMEN ===
Name: LUMEN
Class: Licht Leader
Pic: Licht Leader
Gender: Male
Music: Aqua
Items: Hyper Potion / Hyper Potion / Full Heal
Double Battle: No
AI: Smart Trainer
Mugshot: Gold

Heliolisk
Level: 40

Volcarona
Level: 41

Hatterene
Level: 41

Talonflame
Level: 42

=== TRAINER_ETERNITY_GRUNT_1 ===
Name: GRUNT
Class: Team Eternity
Pic: Eternity Grunt M
Gender: Male
Music: Magma
Double Battle: No
AI: Basic Trainer

Zubat
Level: 14

Nickit
Level: 15

=== TRAINER_ETERNITY_GRUNT_2 ===
Name: GRUNT
Class: Team Eternity
Pic: Eternity Grunt F
Gender: Female
Music: Magma
Double Battle: No
AI: Basic Trainer

Gastly
Level: 15

Impidimp
Level: 15

=== TRAINER_ETERNITY_ADMIN_NYX ===
Name: NYX
Class: Eternity Admin
Pic: Eternity Admin
Gender: Female
Music: Magma
Items: Super Potion / Super Potion
Double Battle: No
AI: Basic Trainer
Mugshot: Purple

Haunter
Level: 25

Thievul
Level: 25

Golbat
Level: 26

=== TRAINER_ETERNITY_LEADER_AEON ===
Name: AEON
Class: Eternity Leader
Pic: Eternity Leader
Gender: Male
Music: Magma
Items: Hyper Potion / Hyper Potion / Full Heal
Double Battle: No
AI: Smart Trainer
Mugshot: Black

Dragapult
Level: 41

Gengar
Level: 41

Grimmsnarl
Level: 41

Hydreigon
Level: 43
'''
t = 'src/data/trainers.party'
files[t] = load(t).rstrip('\n') + '\n' + PARTY

for path, text in files.items():
    open(path, 'w', encoding='utf-8').write(text)
print('patched', len(files), 'files')
