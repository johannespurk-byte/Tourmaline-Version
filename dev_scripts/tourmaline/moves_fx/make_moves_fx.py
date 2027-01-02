#!/usr/bin/env python3
"""Tourmaline: turns choreo.py (the new moves) and classic1-4.txt (the old ones) into the animations. Run from the repository root after every change:

    python3 dev_scripts/tourmaline/moves_fx/make_moves_fx.py [--setup]

Writes data/battle_anim_tourmaline_moves.inc and src/data/tourmaline_move_fx.h. --setup also draws the pictures
(art.py) and registers pictures, scripts and moves (needed once, and again after adding a picture); --moves only registers (after adding a move)."""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import art, fxlib

exec(compile(open(HERE + '/choreo.py').read(), 'choreo.py', 'exec'), {})
import ops
for part in '1234':
    for line in open(HERE + '/classic%s.txt' % part):
        if line.strip() and line[0] != '#': ops.perform(line)
fxlib.finish()
# the hit of the animations that kept their old script (TmHit_OnShake)
hits = []
for t, pal in ops.PAL.items():
    if t == 'mystery': continue
    fxlib.cur = fxlib.Move('HIT_' + t.upper(), pal)
    fxlib.fx('impact', s=(30, 130), life=18, ease='out', p='WHITE'); fxlib.burst(ops.PART[pal], n=8, r=52, g=14)
    hits.append((t, [int(re.search(r'5, (\d+) @', l)[1]) for l in fxlib.cur.lines if 'TmFx' in l]))
fxlib.cur = None
camel = lambda n: ''.join(w.capitalize() for w in n.split('_'))
label = lambda n: 'gBattleAnimMove_Tm' + camel(n)
names = [n for n, _ in fxlib.moves]
assert len(set(names)) == len(names), [n for n in names if names.count(n) > 1]

with open('data/battle_anim_tourmaline_moves.inc', 'w') as f:
    f.write('@ Tourmaline: the animations of the new moves.\n@ Made by dev_scripts/tourmaline/moves_fx/make_moves_fx.py from choreo.py and classic*.txt; do not edit.\n')
    for n, lines in fxlib.moves:
        f.write('\n%s::\n' % label(n) + ''.join(('%s\n' if l.endswith(':') else '\t%s\n') % l for l in lines))
size = lambda pic: 'BIG' if pic in fxlib.BIG else ('TINY' if pic == 'dots' else 'SMALL')
with open('src/data/tourmaline_move_fx.h', 'w') as f:
    f.write('// Made by dev_scripts/tourmaline/moves_fx/make_moves_fx.py from choreo.py and classic*.txt; do not edit.\n\nstatic const struct SpriteTemplate sTmFxTemplates[] =\n{\n')
    for (pic, pal), i in fxlib.templates.items():
        f.write('    [%d] = %s(ANIM_TAG_TMFX_%s, ANIM_TAG_TMFX_PAL_%s),\n' % (i, size(pic), pic.upper(), pal))
    f.write('};\n\n// template, path, ease, from, to, x0, y0, x1, y1, x of the middle, varX, varY, count, interval, life, arc, wave,\n// width 0, 1, height 0, 1, rot, spin, layer, flags\nstatic const struct TmFx sTmFx[] =\n{\n')
    for i, (row, pic, pal, n) in enumerate(fxlib.effects):
        f.write('    [%d] = %s, // %s\n' % (i, row, n))
    f.write('};\n\nstatic const struct TmHit sTmHits[NUMBER_OF_MON_TYPES] =\n{\n')
    for t, (a, b) in hits: f.write('    [TYPE_%s] = { { %d, %d }, SE_TM_HIT_%s, SE_TM_CAST_%s },\n' % (t.upper(), a, b, t.upper(), t.upper()))
    f.write('};\n')
print(len(names), 'moves,', len(fxlib.effects), 'effects,', len(fxlib.templates), 'templates')
print('\n'.join(fxlib.warnings))

if '--setup' in sys.argv or '--moves' in sys.argv:
    if '--setup' in sys.argv:
      for g in art.BIG + art.SMALL: art.paint(g(), 'WHITE').save(art.OUT % g.__name__, bits=4)
      from PIL import Image
      for p in art.PALETTES: art.paint(Image.new('L', (8, 8), 1), p).save(art.OUT % ('pal_' + p.lower()), bits=4)
    pics = [(g.__name__, 0x800) for g in art.BIG] + [(g.__name__, 0x80 if g.__name__ == 'dots' else 0x200) for g in art.SMALL] + [('pal_' + p.lower(), 0x20) for p in art.PALETTES]

    def block(path, begin, end, text, before):
        """puts text between the two marks; the first time in front of (or, with '+', after) 'before'"""
        s = open(path).read()
        text = begin + '\n' + text + end + '\n'
        if begin in s:
            s = s[:s.index(begin)] + text + s[s.index(end) + len(end) + 1:]
        else:
            after = before.startswith('+'); k = before.lstrip('+')
            assert s.count(k) == 1, (path, k, s.count(k))
            i = s.index(k) + (len(k) if after else 0)
            s = s[:i] + text + s[i:]
        open(path, 'w').write(s)

    B, E = '// Tourmaline: move effects (moves_fx/make_moves_fx.py)', '// Tourmaline: end of the move effects'
    s = open('include/constants/battle_anim.h').read()
    if B not in s:
        s = re.sub(r'(#define ANIM_TAG_COUNT\s+GET_TRUE_SPRITE_INDEX\()\w+( \+ 1\))', r'\1ANIM_TAG_TM_RAID_STAR\2', s)
        open('include/constants/battle_anim.h', 'w').write(s)
    first = 423
    k = re.search(r'#define ANIM_TAG_COUNT[^\n]*\n', s)[0]
    motions = 'LUNGE HOP SHAKE SPIN GROW SQUASH TILT DASH DIVE VANISH KNOCK SINK SWAY STOMP'.split()
    block('include/constants/battle_anim.h', B, E, ''.join('#define %-35s (ANIM_SPRITES_START + %d)\n' % ('ANIM_TAG_TMFX_' + n.upper(), first + i) for i, (n, _) in enumerate(pics))
          + '#define ANIM_TAG_TMFX_LAST %s\n' % ('ANIM_TAG_TMFX_' + pics[-1][0].upper()) + '// how AnimTask_TmMon moves a Pokémon\n'
          + ''.join('#define %-20s %d\n' % ('TM_MON_' + m, i) for i, m in enumerate(motions)), k)
    c = lambda n: camel(n)
    G = lambda n: 'gBattleAnimSpriteGfx_TmFx%s' % c(n)
    P = lambda n: 'gBattleAnimSpritePal_TmFx%s' % c(n[4:] if n.startswith('pal_') else 'white')
    block('src/data/battle_anim.h', '    ' + B, '    ' + E, ''.join('    BATTLE_ANIMATION(ANIM_TAG_TMFX_%s, %s, 0x%04X, %s),\n' % (n.upper(), G('dots' if n.startswith('pal_') else n), z, P(n)) for n, z in pics),
          '+    BATTLE_ANIMATION(ANIM_TAG_TM_TOTEM_SHARD, gBattleAnimSpriteGfx_TmTotemShard, 0x0200, gBattleAnimSpritePal_TmTotemShard),\n')
    real = [n for n, _ in pics if not n.startswith('pal_')]; pals = [n for n, _ in pics if n.startswith('pal_')]
    block('src/graphics.c', B, E, ''.join('const u32 %s[] = INCGFX_U32("graphics/battle_anims/sprites/tmfx_%s.png", ".4bpp.smol");\n' % (G(n), n) for n in real)
          + ''.join('const u16 %s[] = INCGFX_U16("graphics/battle_anims/sprites/tmfx_%s.png", ".gbapal");\n' % (P(n), n) for n in pals),
          '+const u16 gBattleAnimSpritePal_TeraSymbol[] = INCGFX_U16("graphics/battle_anims/sprites/tera_symbol.png", ".gbapal");\n')
    block('include/graphics.h', B, E, ''.join('extern const u32 %s[];\n' % G(n) for n in real) + ''.join('extern const u16 %s[];\n' % P(n) for n in pals), '+extern const u16 gBattleAnimSpritePal_TeraSymbol[];\n')
    block('include/battle_anim_scripts.h', B, E, ''.join('extern const u8 %s[];\n' % label(n) for n in names), 'extern const u8 gBattleAnimMove_TmStormCall[];\n')
    s = open('data/battle_anim_scripts.s').read()
    if 'battle_anim_tourmaline_moves.inc' not in s:
        open('data/battle_anim_scripts.s', 'w').write(s.rstrip('\n') + '\n\n\t.include "data/battle_anim_tourmaline_moves.inc"\n')
    s = open('src/data/moves_info.h').read()
    for n in names:
        i = s.index('\n    [MOVE_%s] =' % n); j = s.index('.battleAnimScript = ', i); e = s.index(',', j)
        assert s.find('\n    [MOVE_', i + 5, j) < 0, n
        s = s[:j] + '.battleAnimScript = ' + label(n) + s[e:]
    open('src/data/moves_info.h', 'w').write(s)
    # other scripts that go on with one of these animations (G-Max moves, Secret Power ...)
    done = {'gBattleAnimMove_' + camel(n) for n in names}
    for f in ('data/battle_anim_scripts.s', 'src/battle_util.c', 'src/battle_move_resolution.c', 'src/data/battle_environment.h'):
        t = open(f).read()
        u = re.sub(r'(?<![\w])gBattleAnimMove_(\w+)(?!\w|::)', lambda m: 'gBattleAnimMove_Tm' + m[1] if m[0] in done else m[0], t)
        if u != t: open(f, 'w').write(u); print('retargeted', f)
