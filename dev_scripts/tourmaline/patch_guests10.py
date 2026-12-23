#!/usr/bin/env python3
"""Tourmaline: second round of guests: overworld sprites for Courtney, Mars, Saturn, Barry, Cynthia and Hugh; trainer pictures for them and for Lucian, Flint, Shauntal, Marshal, Caitlin, a scientist and Wally (ORAS). Run from the repository root."""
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


PICS = [('COURTNEY', 'Courtney', 'courtney'), ('MARS', 'Mars', 'mars'), ('SATURN', 'Saturn', 'saturn'), ('BARRY', 'Barry', 'barry'), ('CYNTHIA', 'Cynthia', 'cynthia'), ('HUGH', 'Hugh', 'hugh'), ('LUCIAN', 'Lucian', 'lucian'), ('FLINT', 'Flint', 'flint'), ('SHAUNTAL', 'Shauntal', 'shauntal'), ('MARSHAL', 'Marshal', 'marshal'), ('CAITLIN', 'Caitlin', 'caitlin'), ('SCIENTIST_COAT', 'ScientistCoat', 'grey_coat'), ('WALLY_ORAS', 'WallyOras', 'wally_oras')]
OW = [('COURTNEY', 'Courtney', 'courtney', 0x1233), ('MARS', 'Mars', 'mars', 0x1234), ('SATURN', 'Saturn', 'saturn', 0x1235), ('BARRY', 'Barry', 'barry', 0x1236), ('CYNTHIA', 'Cynthia', 'cynthia', 0x1237), ('HUGH', 'Hugh', 'hugh', 0x1238)]
e = 'include/constants/event_objects.h'
if 'OBJ_EVENT_GFX_COURTNEY' in load(e):
    sys.exit('already patched')
for _, _, _, tag in OW:
    if f'0x{tag:04X}' in load(e):
        sys.exit(f'palette tag 0x{tag:04X} is taken')

sub('include/constants/trainers.h', '    TRAINER_PIC_FABA,\n',
    '    TRAINER_PIC_FABA,\n' + ''.join(f'    TRAINER_PIC_{c},\n' for c, _, _ in PICS))
g = 'src/data/graphics/trainers.h'
old = 'const u16 gTrainerPalette_Faba[] = INCGFX_U16("graphics/trainers/front_pics/faba.png", ".gbapal");\n'
sub(g, old, old + ''.join(
    f'const u32 gTrainerFrontPic_{s}[] = INCGFX_U32("graphics/trainers/front_pics/{f}.png", ".4bpp.smol");\n'
    f'const u16 gTrainerPalette_{s}[] = INCGFX_U16("graphics/trainers/front_pics/{f}.png", ".gbapal");\n'
    for _, s, f in PICS))
old = '        .frontPic = TRAINER_FRONT_PIC(gTrainerFrontPic_Faba, gTrainerPalette_Faba),\n    },\n'
sub(g, old, old + ''.join(f'''    [TRAINER_PIC_{c}] =
    {{
        .frontPic = TRAINER_FRONT_PIC(gTrainerFrontPic_{s}, gTrainerPalette_{s}),
    }},
''' for c, s, _ in PICS))

sub(e, '    OBJ_EVENT_GFX_FABA,\n', '    OBJ_EVENT_GFX_FABA,\n' + ''.join(f'    OBJ_EVENT_GFX_{c},\n' for c, _, _, _ in OW))
old = next(l for l in load(e).splitlines(True) if l.startswith('#define OBJ_EVENT_PAL_TAG_FABA '))
sub(e, old, old + ''.join(f'#define OBJ_EVENT_PAL_TAG_{c:<20} 0x{tag:04X}\n' for c, _, _, tag in OW))
old = 'const u16 gObjectEventPal_Faba[] = INCGFX_U16("graphics/object_events/pics/people/guests/faba.png", ".gbapal");\n'
sub('src/data/object_events/object_event_graphics.h', old, old + ''.join(
    f'const u32 gObjectEventPic_{s}[] = INCGFX_U32("graphics/object_events/pics/people/guests/{f}.png", ".4bpp", "-mwidth 4 -mheight 4");\n'
    f'const u16 gObjectEventPal_{s}[] = INCGFX_U16("graphics/object_events/pics/people/guests/{f}.png", ".gbapal");\n'
    for _, s, f, _ in OW))
old = 'static const struct SpriteFrameImage sPicTable_Faba[] = {\n    overworld_ascending_frames(gObjectEventPic_Faba, 4, 4),\n};\n'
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
old = 'extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Faba;\n'
sub(pp, old, old + ''.join(f'extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_{s};\n' for _, s, _, _ in OW))
old = '    [OBJ_EVENT_GFX_FABA] = &gObjectEventGraphicsInfo_Faba,\n'
sub(pp, old, old + ''.join(f'    [OBJ_EVENT_GFX_{c}] = &gObjectEventGraphicsInfo_{s},\n' for c, s, _, _ in OW))
old = '    {gObjectEventPal_Faba, OBJ_EVENT_PAL_TAG_FABA},\n'
sub('src/event_object_movement.c', old, old + ''.join(f'    {{gObjectEventPal_{s}, OBJ_EVENT_PAL_TAG_{c}}},\n' for c, s, _, _ in OW))
for path, text in files.items():
    open(path, 'w', encoding='utf-8').write(text)
print('patched', len(files), 'files')
