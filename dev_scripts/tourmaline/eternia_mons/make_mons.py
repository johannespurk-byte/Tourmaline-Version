#!/usr/bin/env python3
"""Tourmaline: writes the graphics and the data files of the new Eternia Pokemon.

Graphics: graphics/pokemon/<name>/ from the designs in art_*.py (battle sprites) and art_walk.py
(followers). Data: species_info/tourmaline_starters.h and tourmaline_starters_data.h from
mon_data.py. Can be run again after every change. From the repository root:
    python3 dev_scripts/tourmaline/eternia_mons/make_mons.py [--sheet FILE]
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image
from pix import render, fbox, blank, paste, to_image, bbox
from art_walk import FORMS, LINES, frames, icon
from mon_data import *


def folder(key):
    return key.replace('_MEGA', '/mega').lower()


PRINTS = {
 GRASS: ['....##....##....', '...###....###...', '..####....####..', '..####....####..', '..####....####..', '...###....###...', '....##....##....'],
 FIRE: ['.....##..##.....', '.....##..##.....', '..##........##..', '..##.##..##.##..', '.....######.....', '....########....', '....########....', '.....######.....'],
 WATER: ['..#....##....#..', '..##...##...##..', '...##..##..##...', '....##.##.##....', '.....######.....', '......####......', '......####......'],
 BIRD: ['.......##.......', '.......##.......', '..#....##....#..', '...##..##..##...', '.....######.....', '.......##.......', '.......##.......', '.......##.......'],
 DRAGON: ['...#...##...#...', '...##..##..##...', '...##..##..##...', '....########....', '....########....', '.....######.....', '......####......'],
}
PRINTS[CAT] = PRINTS[FIRE]


def write_pal(path, pal):
    with open(path, 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % tuple(c) for c in pal))


def read_pal(path):
    v = open(path).read().split()[3:]
    return [tuple(map(int, v[i * 3:i * 3 + 3])) for i in range(16)]


def icon_image(fr, pal):
    pals = [read_pal('graphics/pokemon/icon_palettes/pal%d.pal' % i) for i in range(6)]
    count = {}
    for g in fr:
        for r in g:
            for c in r:
                if c:
                    count[c] = count.get(c, 0) + 1

    def dist(a, b):
        rm = (a[0] + b[0]) / 2
        return (2 + rm / 256) * (a[0] - b[0]) ** 2 + 4 * (a[1] - b[1]) ** 2 + (2 + (255 - rm) / 256) * (a[2] - b[2]) ** 2
    best = min(range(6), key=lambda i: sum(n * min(dist(pal[c], pals[i][j]) for j in range(1, 16)) for c, n in count.items()))
    ip = pals[best]
    remap = {c: min(range(1, 16), key=lambda j: dist(pal[c], ip[j])) for c in count}
    remap[0] = 0
    g = blank(32, 64)
    for k, f in enumerate(fr):
        paste(g, [[remap[c] for c in r] for r in f], 0, 32 * k)
    return to_image(g, ip), best


def graphics(key):
    fn, pal, shiny, mats = FORMS[key]
    base = key.replace('_MEGA', '')
    d = os.path.join('graphics/pokemon', folder(key))
    os.makedirs(d, exist_ok=True)
    f0, f1 = render(fn(0), mats), render(fn(1), mats)
    x0, y0, x1, y1 = fbox(fn(0))
    s = max(1.0, min(1.35, 62 / (x1 - x0), 76 / (y1 - y0)))
    back = render(fn(0), mats, s=s, ox=32 - (64 - (x0 + x1) / 2) * s, oy=2 - y0 * s, flip=True, skip=('front', 'face', 'eye'))
    anim = blank(64, 128)
    paste(anim, f0, 0, 0); paste(anim, f1, 0, 64)
    to_image(anim, pal).save(d + '/anim_front.png')
    to_image(back, pal).save(d + '/back.png')
    write_pal(d + '/normal.pal', pal); write_pal(d + '/shiny.pal', shiny)
    ic, ipal = icon_image(icon(key), pal)
    ic.save(d + '/icon.png')
    if key in LINES:
        ow = blank(192, 32)
        for k, fr in enumerate(frames(key)):
            paste(ow, fr, 32 * k, 0)
        to_image(ow, pal).save(d + '/overworld.png')
        write_pal(d + '/overworld_normal.pal', pal); write_pal(d + '/overworld_shiny.pal', shiny)
        rows = PRINTS[BY[key]['fam']]
        rows = ['.' * 16] * ((16 - len(rows)) // 2) + rows
        rows += ['.' * 16] * (16 - len(rows))
        fp = Image.new('P', (16, 16))
        fp.putdata([1 if ch == '#' else 0 for r in rows for ch in r])
        fp.putpalette([255, 255, 255, 98, 98, 98])
        fp.save(d + '/footprint.png', bits=1)
    a, b = bbox(f0), bbox(back)
    size = lambda q: tuple(min(64, ((q[i + 2] - q[i]) // 8 + 1) * 8) for i in (0, 1))
    return dict(icon=ipal, fs=size(a), fy=63 - max(a[3], bbox(f1)[3]), bs=size(b), by=63 - b[3], back=back)


SCALE = {0: (541, 19, 256, 0), 1: (366, 7, 256, 0), 2: (256, 0, 290, 1)}
ANIM = {0: 'ANIM_V_SQUISH_AND_BOUNCE', 1: 'ANIM_H_SHAKE', 2: 'ANIM_GROW_VIBRATE'}
FIELDS = ['baseHP', 'baseAttack', 'baseDefense', 'baseSpeed', 'baseSpAttack', 'baseSpDefense']


def entry(b, info, m=None):
    key, camel, stats = (m or b)['key'], (m or b)['camel'], (m or b)['stats']
    st = b['stage'] + (1 if b['fam'] == BIRD and b['stage'] else 0)
    starter = b['fam'] in (GRASS, FIRE, WATER)
    ab = (m['ability'],) * 3 if m else ABIL[b['fam']]
    e = '    [SPECIES_%s] =\n    {\n' % key
    e += ''.join('        .%-13s = %d,\n' % (f, v) for f, v in zip(FIELDS, stats))
    e += '        .types = MON_TYPES(%s),\n        .catchRate = %d,\n        .expYield = %d,\n' % (b['types'], b.get('catch', 45), 315 if m else b['exp'])
    e += '        .evYield_%s = %d,\n' % b['ev']
    e += '        .genderRatio = PERCENT_FEMALE(%s),\n        .eggCycles = %d,\n' % (('12.5', 20) if starter else ('50', 40) if b['fam'] == DRAGON else ('50', 15))
    e += '        .friendship = STANDARD_FRIENDSHIP,\n        .growthRate = %s,\n' % ('GROWTH_SLOW' if b['fam'] == DRAGON else 'GROWTH_MEDIUM_SLOW')
    e += '        .eggGroups = MON_EGG_GROUPS(%s),\n' % ('EGG_GROUP_NO_EGGS_DISCOVERED' if m else EGGS[b['fam']])
    e += '        .abilities = { ABILITY_%s, ABILITY_%s, ABILITY_%s },\n' % ab
    e += '        .bodyColor = BODY_COLOR_%s,\n        .speciesName = _("%s"),\n        .cryId = CRY_%s,\n' % (b['color'], b['camel'], key)
    e += '        .natDexNum = NATIONAL_DEX_%s,\n        .categoryName = _("%s"),\n' % (b['key'], b['cat'])
    e += '        .height = %d,\n        .weight = %d,\n' % ((m or b)['h'], (m or b)['w'])
    dx = (m or b)['dex']
    e += '        .description = COMPOUND_STRING(\n' + '\n'.join('            "%s%s"' % (l, '\\n' if i < len(dx) - 1 else '') for i, l in enumerate(dx)) + '),\n'
    e += '        .pokemonScale = %d,\n        .pokemonOffset = %d,\n        .trainerScale = %d,\n        .trainerOffset = %d,\n' % SCALE[st]
    e += '        .frontPic = gMonFrontPic_%s,\n        .frontPicSize = MON_COORDS_SIZE(%d, %d),\n        .frontPicYOffset = %d,\n' % ((camel,) + info['fs'] + (info['fy'],))
    e += ('        .frontAnimFrames = ANIM_FRAMES(\n            ANIMCMD_FRAME(0, 8),\n            ANIMCMD_FRAME(1, 18),\n'
          '            ANIMCMD_FRAME(0, 8),\n            ANIMCMD_FRAME(1, 18),\n            ANIMCMD_FRAME(0, 4),\n        ),\n')
    e += '        .frontAnimId = %s,\n' % ANIM[st]
    e += '        .backPic = gMonBackPic_%s,\n        .backPicSize = MON_COORDS_SIZE(%d, %d),\n        .backPicYOffset = %d,\n' % ((camel,) + info['bs'] + (info['by'],))
    e += '        .backAnimId = BACK_ANIM_CONCAVE_ARC_%s,\n' % ('LARGE' if st == 2 else 'SMALL')
    e += '        .palette = gMonPalette_%s,\n        .shinyPalette = gMonShinyPalette_%s,\n        .iconSprite = gMonIcon_%s,\n        .iconPalIndex = %d,\n' % (camel, camel, camel, info['icon'])
    e += '        SHADOW(0, %d, SHADOW_SIZE_%s)\n' % ((6, 'S') if st == 0 else (10, 'M') if st == 1 else (10, 'L'))
    if not m:
        e += '        FOOTPRINT(%s)\n' % camel
        e += ('        OVERWORLD(\n            sPicTable_%s,\n            SIZE_32x32,\n            SHADOW_SIZE_M,\n            TRACKS_FOOT,\n'
              '            sAnimTable_Following,\n            gOverworldPalette_%s,\n            gShinyOverworldPalette_%s\n        )\n') % (camel, camel, camel)
    e += '        .levelUpLearnset = s%sLevelUpLearnset,\n        .teachableLearnset = s%sTeachableLearnset,\n' % (b['camel'], b['camel'])
    if m:
        e += '        .isMegaEvolution = TRUE,\n'
    if b.get('mega'):
        e += '        .formSpeciesIdTable = s%sFormSpeciesIdTable,\n        .formChangeTable = s%sFormChangeTable,\n' % (b['camel'], b['camel'])
    if b['evo'] and not m:
        e += '        .evolutions = EVOLUTION({EVO_LEVEL, %d, SPECIES_%s}),\n' % b['evo']
    return e + '    },\n\n'


def main():
    info = {k: graphics(k) for k in FORMS}
    src = '(dev_scripts/tourmaline/eternia_mons/make_mons.py)'
    t = '// Tourmaline: the new Pokemon of Eternia, written by a script ' + src + '\n\n'
    for m in MONS:
        t += entry(m, info[m['key']])
        if m.get('mega'):
            g = [x for x in MEGAS if x['key'] == m['mega']][0]
            t += '#if P_MEGA_EVOLUTIONS\n' + entry(m, info[g['key']], g) + '#endif //P_MEGA_EVOLUTIONS\n\n'
    open('src/data/pokemon/species_info/tourmaline_starters.h', 'w', encoding='utf-8').write(t)
    t = '// Tourmaline: learnsets and follower pictures of the new Pokemon of Eternia, written by a script\n// ' + src + '\n\n'
    for m in MONS:
        t += 'static const struct LevelUpMove s%sLevelUpLearnset[] = {\n' % m['camel'] + ''.join('    LEVEL_UP_MOVE(%2d, MOVE_%s),\n' % q for q in levelup(m)) + '    LEVEL_UP_END\n};\n\n'
        t += 'static const u16 s%sTeachableLearnset[] = {\n' % m['camel'] + ''.join('    MOVE_%s,\n' % q for q in teach(m)) + '    MOVE_UNAVAILABLE,\n};\n\n'
    t += '#if OW_POKEMON_OBJECT_EVENTS\n' + ''.join('static const struct SpriteFrameImage sPicTable_%s[] = {\n    overworld_ascending_frames(gObjectEventPic_%s, 4, 4),\n};\n' % (m['camel'],) * 1 if False else
        'static const struct SpriteFrameImage sPicTable_%s[] = {\n    overworld_ascending_frames(gObjectEventPic_%s, 4, 4),\n};\n' % (m['camel'], m['camel']) for m in MONS) + '#endif //OW_POKEMON_OBJECT_EVENTS\n'
    open('src/data/pokemon/tourmaline_starters_data.h', 'w', encoding='utf-8').write(t)
    print('written:', len(info), 'forms')
    if '--sheet' in sys.argv:
        Z = 2
        ks = list(FORMS)
        im = Image.new('RGB', (2 * 460 * Z, 64 * Z * ((len(ks) + 1) // 2)), (255, 255, 255))
        for i, k in enumerate(ks):
            fn, pal, sh, mats = FORMS[k]
            x, y = (i % 2) * 460 * Z, (i // 2) * 64 * Z
            up = lambda g, w, h: g.convert('RGB').resize((w * Z, h * Z), Image.NEAREST)
            f = render(fn(0), mats)
            for g, p in ((f, pal), (f, sh), (info[k]['back'], pal)):
                im.paste(up(to_image(g, p), 64, 64), (x, y)); x += 66 * Z
            d = 'graphics/pokemon/' + folder(k)
            if k in LINES:
                im.paste(up(Image.open(d + '/overworld.png'), 192, 32), (x, y + 16 * Z))
            im.paste(up(Image.open(d + '/icon.png'), 32, 64), (x + 200 * Z, y))
        im.save(sys.argv[sys.argv.index('--sheet') + 1])


if __name__ == '__main__':
    main()
