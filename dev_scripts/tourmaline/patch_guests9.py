#!/usr/bin/env python3
"""Tourmaline: trainer pictures for the four members of the Ultra Recon Squad. Run from the repository root."""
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


PICS = [('DULSE', 'Dulse', 'dulse'), ('ZOSSIE', 'Zossie', 'zossie'), ('SOLIERA', 'Soliera', 'soliera'), ('PHYCO', 'Phyco', 'phyco')]
if 'TRAINER_PIC_DULSE' in load('include/constants/trainers.h'):
    sys.exit('already patched')
sub('include/constants/trainers.h', '    TRAINER_PIC_GLADION,\n',
    '    TRAINER_PIC_GLADION,\n' + ''.join(f'    TRAINER_PIC_{c},\n' for c, _, _ in PICS))
g = 'src/data/graphics/trainers.h'
old = 'const u16 gTrainerPalette_Gladion[] = INCGFX_U16("graphics/trainers/front_pics/gladion.png", ".gbapal");\n'
sub(g, old, old + ''.join(
    f'const u32 gTrainerFrontPic_{s}[] = INCGFX_U32("graphics/trainers/front_pics/{f}.png", ".4bpp.smol");\n'
    f'const u16 gTrainerPalette_{s}[] = INCGFX_U16("graphics/trainers/front_pics/{f}.png", ".gbapal");\n'
    for _, s, f in PICS))
old = '        .frontPic = TRAINER_FRONT_PIC(gTrainerFrontPic_Gladion, gTrainerPalette_Gladion),\n    },\n'
sub(g, old, old + ''.join(f'''    [TRAINER_PIC_{c}] =
    {{
        .frontPic = TRAINER_FRONT_PIC(gTrainerFrontPic_{s}, gTrainerPalette_{s}),
    }},
''' for c, s, _ in PICS))
for path, text in files.items():
    open(path, 'w', encoding='utf-8').write(text)
print('patched', len(files), 'files')
