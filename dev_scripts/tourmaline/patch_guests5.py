#!/usr/bin/env python3
"""Tourmaline: trainer pictures for Xerosic, Bryony and Celosia and Xerosic's overworld sprite. Run from the repository root."""
import sys

files = {}


def load(path):
    if path not in files:
        files[path] = open(path, encoding='utf-8').read()
    return files[path]


def sub(path, old, new):
    n = load(path).count(old)
    if n != 1:
        sys.exit(f'{path}: expected 1 match, found {n}:\n{old}')
    files[path] = files[path].replace(old, new)


PICS = [('XEROSIC', 'Xerosic', 'xerosic'), ('BRYONY', 'Bryony', 'bryony'), ('CELOSIA', 'Celosia', 'celosia')]
OW = [('XEROSIC', 'Xerosic', 'xerosic', 0x122E)]
e = 'include/constants/event_objects.h'
if 'TRAINER_PIC_XEROSIC,' in load('include/constants/trainers.h'):
    sys.exit('already patched')
if '0x122E' in load(e):
    sys.exit('palette tag 0x122E is taken')

sub('include/constants/trainers.h', '    TRAINER_PIC_N,\n',
    '    TRAINER_PIC_N,\n' + ''.join(f'    TRAINER_PIC_{c},\n' for c, _, _ in PICS))
g = 'src/data/graphics/trainers.h'
old = 'const u16 gTrainerPalette_N[] = INCGFX_U16("graphics/trainers/front_pics/n.png", ".gbapal");\n'
sub(g, old, old + ''.join(
    f'const u32 gTrainerFrontPic_{s}[] = INCGFX_U32("graphics/trainers/front_pics/{f}.png", ".4bpp.smol");\n'
    f'const u16 gTrainerPalette_{s}[] = INCGFX_U16("graphics/trainers/front_pics/{f}.png", ".gbapal");\n'
    for _, s, f in PICS))
old = '        .frontPic = TRAINER_FRONT_PIC(gTrainerFrontPic_N, gTrainerPalette_N),\n    },\n'
sub(g, old, old + ''.join(f'''    [TRAINER_PIC_{c}] =
    {{
        .frontPic = TRAINER_FRONT_PIC(gTrainerFrontPic_{s}, gTrainerPalette_{s}),
    }},
''' for c, s, _ in PICS))

sub(e, '    OBJ_EVENT_GFX_N,\n', '    OBJ_EVENT_GFX_N,\n' + ''.join(f'    OBJ_EVENT_GFX_{c},\n' for c, _, _, _ in OW))
old = next(l for l in load(e).splitlines(True) if l.startswith('#define OBJ_EVENT_PAL_TAG_N '))
sub(e, old, old + ''.join(f'#define OBJ_EVENT_PAL_TAG_{c:<20} 0x{tag:04X}\n' for c, _, _, tag in OW))
old = 'const u16 gObjectEventPal_N[] = INCGFX_U16("graphics/object_events/pics/people/guests/n.png", ".gbapal");\n'
sub('src/data/object_events/object_event_graphics.h', old, old + ''.join(
    f'const u32 gObjectEventPic_{s}[] = INCGFX_U32("graphics/object_events/pics/people/guests/{f}.png", ".4bpp", "-mwidth 4 -mheight 4");\n'
    f'const u16 gObjectEventPal_{s}[] = INCGFX_U16("graphics/object_events/pics/people/guests/{f}.png", ".gbapal");\n'
    for _, s, f, _ in OW))
old = 'static const struct SpriteFrameImage sPicTable_N[] = {\n    overworld_ascending_frames(gObjectEventPic_N, 4, 4),\n};\n'
sub('src/data/object_events/object_event_pic_tables.h', old, old + ''.join(
    f'\nstatic const struct SpriteFrameImage sPicTable_{s}[] = {{\n    overworld_ascending_frames(gObjectEventPic_{s}, 4, 4),\n}};\n'
    for _, s, _, _ in OW))
gi = 'src/data/object_events/object_event_graphics_info.h'
files[gi] = load(gi).rstrip('\n') + '\n' + ''.join(f'''
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_{s} = {{
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_{c},
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 512,
    .width = 32,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_1,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .tracks = TRACKS_FOOT,
    .compressionMode = OBJECT_EVENT_COMPRESSION_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_Standard,
    .images = sPicTable_{s},
    .affineAnims = gDummySpriteAffineAnimTable,
}};
''' for c, s, _, _ in OW)
pp = 'src/data/object_events/object_event_graphics_info_pointers.h'
old = 'extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_N;\n'
sub(pp, old, old + ''.join(f'extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_{s};\n' for _, s, _, _ in OW))
old = '    [OBJ_EVENT_GFX_N] = &gObjectEventGraphicsInfo_N,\n'
sub(pp, old, old + ''.join(f'    [OBJ_EVENT_GFX_{c}] = &gObjectEventGraphicsInfo_{s},\n' for c, s, _, _ in OW))
old = '    {gObjectEventPal_N, OBJ_EVENT_PAL_TAG_N},\n'
sub('src/event_object_movement.c', old, old + ''.join(f'    {{gObjectEventPal_{s}, OBJ_EVENT_PAL_TAG_{c}}},\n' for c, s, _, _ in OW))

for path, text in files.items():
    open(path, 'w', encoding='utf-8').write(text)
print('patched', len(files), 'files')
