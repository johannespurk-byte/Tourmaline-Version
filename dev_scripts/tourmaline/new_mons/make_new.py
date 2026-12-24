#!/usr/bin/env python3
"""Tourmaline: writes the graphics and the data files of the Pokemon in new_data.py.

Graphics: graphics/pokemon/<folder>/ from art_*.py (battle) and walk_*.py (followers).
Data: species_info/tourmaline_new_mons.h and tourmaline_new_mons_data.h. Can be run again after
every change. From the repository root:  python3 dev_scripts/tourmaline/new_mons/make_new.py
New entries in new_data.py also have to be registered once: register.py.
"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(os.path.dirname(HERE), 'eternia_mons')]
from pix import render, fbox, blank, paste, to_image, bbox
from make_mons import write_pal, icon_image, FIELDS
import walk_eon
from new_data import *

FORMS = walk_eon.FORMS
PAW = ['.....##..##.....', '.....##..##.....', '..##........##..', '..##.##..##.##..', '.....######.....', '....########....', '....########....', '.....######.....']
WEB = ['..#....##....#..', '..##...##...##..', '...##..##..##...', '....##.##.##....', '.....######.....', '......####......', '......####......']


def wrap(text, width=38):
    out, cur = [], ''
    for w in text.split():
        if cur and len(cur) + 1 + len(w) > width:
            out.append(cur); cur = w
        else:
            cur = (cur + ' ' + w).strip()
    out.append(cur)
    assert len(out) <= 4, (len(out), text)
    return out


def icon(key):
    fn, pal, sh, mats = FORMS[key]
    x0, y0, x1, y1 = fbox(fn(0))
    s = min((31 if key.endswith('_MEGA') else 29) / (y1 - y0), 31.5 / (x1 - x0))
    return [render(fn(0), mats, 32, 32, s=s, ox=16 - (x0 + x1) / 2 * s, oy=31 - y1 * s - f) for f in (0, 1)]


def graphics(m, mega=False):
    from PIL import Image
    key = m['key']
    fn, pal, shiny, mats = FORMS[key]
    d = 'graphics/pokemon/' + m['folder']
    os.makedirs(d, exist_ok=True)
    f0, f1 = render(fn(0), mats), render(fn(1), mats)
    x0, y0, x1, y1 = fbox(fn(0))
    s = max(1.0, min(1.35, 62 / (x1 - x0), 76 / (y1 - y0)))
    back = render(fn(0), mats, s=s, ox=32 - (64 - (x0 + x1) / 2) * s, oy=2 - max(y0, 0) * s, flip=True, skip=('front', 'face', 'eye'))
    anim = blank(64, 128)
    paste(anim, f0, 0, 0); paste(anim, f1, 0, 64)
    to_image(anim, pal).save(d + '/anim_front.png')
    to_image(back, pal).save(d + '/back.png')
    write_pal(d + '/normal.pal', pal); write_pal(d + '/shiny.pal', shiny)
    ic, ipal = icon_image(icon(key), pal)
    ic.save(d + '/icon.png')
    if not mega:
        ow = blank(192, 32)
        for k, fr in enumerate(walk_eon.frames(key)):
            paste(ow, fr, 32 * k, 0)
        to_image(ow, pal).save(d + '/overworld.png')
        write_pal(d + '/overworld_normal.pal', pal); write_pal(d + '/overworld_shiny.pal', shiny)
        rows = WEB if key == 'PLAGUIN' else PAW
        rows = ['.' * 16] * ((16 - len(rows)) // 2) + rows
        rows += ['.' * 16] * (16 - len(rows))
        fp = Image.new('P', (16, 16))
        fp.putdata([1 if ch == '#' else 0 for r in rows for ch in r])
        fp.putpalette([255, 255, 255, 98, 98, 98])
        fp.save(d + '/footprint.png', bits=1)
    a, b = bbox(f0), bbox(back)
    size = lambda q: tuple(min(64, ((q[i + 2] - q[i]) // 8 + 1) * 8) for i in (0, 1))
    return dict(icon=ipal, fs=size(a), fy=63 - max(a[3], bbox(f1)[3]), bs=size(b), by=63 - b[3])


SCALE = {0: (541, 19, 256, 0), 1: (320, 7, 256, 0), 2: (256, 0, 290, 1)}


def entry(b, info, m=None):
    q = m or b
    key, camel = q['key'], q['camel']
    ab = (m['ab'],) * 3 if m else b['ab']
    size = 2 if m else b['size']
    t = q.get('types', b['types'])
    e = '    [SPECIES_%s] =\n    {\n' % key
    e += ''.join('        .%-13s = %d,\n' % (f, v) for f, v in zip(FIELDS, q['stats']))
    e += '        .types = MON_TYPES(%s),\n        .catchRate = %d,\n        .expYield = %d,\n' % (', '.join('TYPE_' + x for x in t), b['catch'], b['exp'] + (100 if m else 0))
    e += '        .evYield_%s = %d,\n' % b['ev']
    if b.get('items'):
        e += '        .itemCommon = %s,\n        .itemRare = %s,\n' % b['items']
    e += '        .genderRatio = %s,\n        .eggCycles = %d,\n' % ('PERCENT_FEMALE(%s)' % b['gender'] if b['gender'] else 'MON_GENDERLESS', b['cycles'])
    e += '        .friendship = STANDARD_FRIENDSHIP,\n        .growthRate = GROWTH_%s,\n' % b['growth']
    e += '        .eggGroups = MON_EGG_GROUPS(%s),\n' % ('EGG_GROUP_NO_EGGS_DISCOVERED' if m else b['eggs'])
    e += '        .abilities = { ABILITY_%s, ABILITY_%s, ABILITY_%s },\n' % ab
    e += '        .bodyColor = BODY_COLOR_%s,\n        .speciesName = _("%s"),\n        .cryId = CRY_%s,\n' % (b['color'], b.get('name', b['camel']), key)
    e += '        .natDexNum = NATIONAL_DEX_%s,\n        .categoryName = _("%s"),\n        .height = %d,\n        .weight = %d,\n' % (b.get('dexkey', b['key']), b['cat'], q['h'], q['w'])
    dx = wrap(q['dex'])
    e += '        .description = COMPOUND_STRING(\n' + '\n'.join('            "%s%s"' % (l, '\\n' if i < len(dx) - 1 else '') for i, l in enumerate(dx)) + '),\n'
    e += '        .pokemonScale = %d,\n        .pokemonOffset = %d,\n        .trainerScale = %d,\n        .trainerOffset = %d,\n' % SCALE[size]
    e += '        .frontPic = gMonFrontPic_%s,\n        .frontPicSize = MON_COORDS_SIZE(%d, %d),\n        .frontPicYOffset = %d,\n' % ((camel,) + info['fs'] + (info['fy'],))
    e += ('        .frontAnimFrames = ANIM_FRAMES(\n            ANIMCMD_FRAME(0, 8),\n            ANIMCMD_FRAME(1, 18),\n'
          '            ANIMCMD_FRAME(0, 8),\n            ANIMCMD_FRAME(1, 18),\n            ANIMCMD_FRAME(0, 4),\n        ),\n')
    e += '        .frontAnimId = %s,\n' % b.get('anim', ('ANIM_V_SQUISH_AND_BOUNCE', 'ANIM_H_SHAKE', 'ANIM_GROW_VIBRATE')[size])
    e += '        .backPic = gMonBackPic_%s,\n        .backPicSize = MON_COORDS_SIZE(%d, %d),\n        .backPicYOffset = %d,\n' % ((camel,) + info['bs'] + (info['by'],))
    e += '        .backAnimId = BACK_ANIM_CONCAVE_ARC_%s,\n' % ('LARGE' if size == 2 else 'SMALL')
    e += '        .palette = gMonPalette_%s,\n        .shinyPalette = gMonShinyPalette_%s,\n        .iconSprite = gMonIcon_%s,\n        .iconPalIndex = %d,\n' % (camel, camel, camel, info['icon'])
    e += '        SHADOW(0, %d, SHADOW_SIZE_%s)\n' % ((6, 'S') if size == 0 else (10, 'M') if size == 1 else (10, 'L'))
    if not m:
        e += '        FOOTPRINT(%s)\n' % camel
        e += ('        OVERWORLD(\n            sPicTable_%s,\n            SIZE_32x32,\n            SHADOW_SIZE_M,\n            TRACKS_FOOT,\n'
              '            sAnimTable_Following,\n            gOverworldPalette_%s,\n            gShinyOverworldPalette_%s\n        )\n') % (camel, camel, camel)
    e += '        .levelUpLearnset = s%sLevelUpLearnset,\n        .teachableLearnset = s%sTeachableLearnset,\n' % (b['camel'], b['camel'])
    if m:
        e += '        .isMegaEvolution = TRUE,\n'
    if b.get('mega'):
        e += '        .formSpeciesIdTable = %s,\n        .formChangeTable = s%sFormChangeTable,\n' % (b.get('forms', 's%sFormSpeciesIdTable' % b['camel']), b['camel'])
    elif b.get('forms'): # a regional form: the table of the original Pokemon (form_species_tables.h)
        e += '        .formSpeciesIdTable = %s,\n' % b['forms']
    if b.get('evo') and not m:
        e += '        .evolutions = EVOLUTION(%s),\n' % b['evo']
    return e + '    },\n\n'


def main():
    moves = set(re.findall(r'\n    \[MOVE_(\w+)\]', open('src/data/moves_info.h', encoding='utf-8').read()))
    abil = open('src/data/abilities.h', encoding='utf-8').read()
    assert len({a for m in MONS for a in m['ab']} - set(re.findall(r'\[ABILITY_(\w+)\]', abil))) == 0
    for m in MONS:
        bad = [q[1] for q in m['learn'] if q[1] not in moves] + [q for q in m['teach'] if q not in moves]
        assert not bad, (m['key'], bad)
    src = '(dev_scripts/tourmaline/new_mons/make_new.py)'
    t = '// Tourmaline: more Pokemon of Eternia, written by a script ' + src + '\n\n'
    d = '// Tourmaline: learnsets, forms and follower pictures of more Pokemon of Eternia, written by a script\n// ' + src + '\n\n'
    for m in MONS:
        t += entry(m, graphics(m))
        n = m['camel']
        d += 'static const struct LevelUpMove s%sLevelUpLearnset[] = {\n' % n + ''.join('    LEVEL_UP_MOVE(%2d, MOVE_%s),\n' % q for q in m['learn']) + '    LEVEL_UP_END\n};\n\n'
        d += 'static const u16 s%sTeachableLearnset[] = {\n' % n + ''.join('    MOVE_%s,\n' % q for q in sorted(m['teach'])) + '    MOVE_UNAVAILABLE,\n};\n\n'
        if m.get('mega'):
            g = [x for x in MEGAS if x['key'] == m['mega']][0]
            t += '#if P_MEGA_EVOLUTIONS\n' + entry(m, graphics(g, True), g) + '#endif //P_MEGA_EVOLUTIONS\n\n'
            if not m.get('forms'):
                d += 'static const u16 s%sFormSpeciesIdTable[] = {\n    SPECIES_%s,\n    SPECIES_%s,\n    FORM_SPECIES_END,\n};\n\n' % (n, m['key'], g['key'])
            d += ('static const struct FormChange s%sFormChangeTable[] =\n{\n    {FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM, SPECIES_%s, ITEM_%s},\n'
                  '#if B_FAINTING_KEEPS_FORM >= GEN_CHAMPIONS\n    {FORM_CHANGE_FAINT,                      SPECIES_%s, DONT_REVERT_FORM_AFTER_FAINTING_IN_BATTLE},\n#else\n'
                  '    {FORM_CHANGE_FAINT,                      SPECIES_%s},\n#endif\n    {FORM_CHANGE_END_BATTLE,                 SPECIES_%s},\n    {FORM_CHANGE_TERMINATOR},\n};\n\n') % (n, g['key'], g['stone'], m['key'], m['key'], m['key'])
    d += '#if OW_POKEMON_OBJECT_EVENTS\n' + ''.join('static const struct SpriteFrameImage sPicTable_%s[] = {\n    overworld_ascending_frames(gObjectEventPic_%s, 4, 4),\n};\n' % (m['camel'], m['camel']) for m in MONS) + '#endif //OW_POKEMON_OBJECT_EVENTS\n'
    open('src/data/pokemon/species_info/tourmaline_new_mons.h', 'w', encoding='utf-8').write(t)
    open('src/data/pokemon/tourmaline_new_mons_data.h', 'w', encoding='utf-8').write(d)
    print('written:', len(MONS), 'Pokemon,', len(MEGAS), 'Megas')


if __name__ == '__main__':
    main()
