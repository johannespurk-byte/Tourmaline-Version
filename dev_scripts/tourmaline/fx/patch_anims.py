"""Tourmaline: registers the sprites and scripts of Phoenix Ash and the totem animations (already applied).
usage: patch_anims.py SCRIPTS.s   (the animation scripts to append)"""
import sys


def edit(p, *reps):
    s = open(p).read()
    for a, b in reps:
        assert s.count(a) == 1, (p, a, s.count(a))
        s = s.replace(a, b)
    open(p, 'w').write(s)


TAGS = [('PHOENIX_WING', 'PhoenixWing', 0x800), ('PHOENIX_FEATHER', 'PhoenixFeather', 0x200), ('PHOENIX_EMBER', 'PhoenixEmber', 0x80),
        ('PHOENIX_PILLAR', 'PhoenixPillar', 0x800), ('PHOENIX_RING', 'PhoenixRing', 0x800), ('TOTEM_FACE', 'TotemFace', 0x1000),
        ('TOTEM_RUNE', 'TotemRune', 0x200), ('TOTEM_RING', 'TotemRing', 0x800), ('TOTEM_PILLAR', 'TotemPillar', 0x800), ('TOTEM_SHARD', 'TotemShard', 0x200)]
ANIMS = [('PHOENIX_ASH', 'TmPhoenixAsh', 'Phoenix Ash: burns to ashes and rises again'), ('TOTEM_AWAKEN', 'TmTotemAwaken', 'the totem battle begins'),
         ('TOTEM_ARRIVE', 'TmTotemArrive', 'a helper has arrived'), ('TOTEM_RAGE', 'TmTotemRage', 'a helper was beaten'),
         ('TOTEM_STAGE', 'TmTotemStage', 'a turning point'), ('TOTEM_SHIELD', 'TmTotemShield', 'its shield rises (arg 0) or shatters (arg 1)'),
         ('TOTEM_PULSE', 'TmTotemPulse', "its aura hits the player's Pokémon"), ('TOTEM_VICTORY', 'TmTotemVictory', 'the totem is beaten')]
EMIT = ['ASH', 'SPARKS', 'GATHER', 'FEATHER_BURST', 'FEATHER_FALL', 'RUNE_RISE', 'RUNE_GATHER', 'RUNE_ORBIT', 'RUNE_BURST', 'SHARDS', 'RUBBLE']

edit('include/constants/battle_anim.h',
     ('#define ANIM_TAG_COUNT                      GET_TRUE_SPRITE_INDEX(ANIM_TAG_SAFARI_BAIT + 1)',
      ''.join('#define %-35s (ANIM_SPRITES_START + %d)\n' % ('ANIM_TAG_TM_' + t, 413 + i) for i, (t, _, _) in enumerate(TAGS)) +
      '#define ANIM_TAG_COUNT                      GET_TRUE_SPRITE_INDEX(ANIM_TAG_TM_TOTEM_SHARD + 1)'),
     ('#define NUM_B_ANIMS_GENERAL             72',
      ''.join('#define %-31s %d // Tourmaline: %s\n' % ('B_ANIM_TM_' + a, 72 + i, c) for i, (a, _, c) in enumerate(ANIMS)) +
      '#define NUM_B_ANIMS_GENERAL             %d\n\n// Tourmaline: particle streams for AnimTask_TmEmit (src/battle_anim_tourmaline.c)\n' % (72 + len(ANIMS)) +
      ''.join('#define %-31s %d\n' % ('TM_EMIT_' + e, i) for i, e in enumerate(EMIT))))
k = '    [B_ANIM_TM_TOTEM_CALL]          = gBattleAnimGeneral_TourmalineTotemCall,\n'
edit('src/battle_anim.c', (k, k + ''.join('    %-31s = gBattleAnimGeneral_%s,\n' % ('[B_ANIM_TM_%s]' % a, n) for a, n, _ in ANIMS)),
     ('        case B_ANIM_TERA_CHARGE:\n            sAnimHideHpBoxes = TRUE;',
      '        case B_ANIM_TERA_CHARGE:\n        case B_ANIM_TM_PHOENIX_ASH:\n        case B_ANIM_TM_TOTEM_AWAKEN:\n        case B_ANIM_TM_TOTEM_STAGE:\n            sAnimHideHpBoxes = TRUE;'))
k = 'extern const u8 gBattleAnimGeneral_TourmalineTotemCall[];\n'
edit('include/battle_anim_scripts.h', (k, k + ''.join('extern const u8 gBattleAnimGeneral_%s[];\n' % n for _, n, _ in ANIMS)))
s = open('src/data/battle_anim.h').read()
i = s.index('\n};\n\nconst struct BattleAnimBackground gBattleAnimBackgroundTable') + 1
s = s[:i] + ''.join('    BATTLE_ANIMATION(ANIM_TAG_TM_%s, gBattleAnimSpriteGfx_Tm%s, 0x%04X, gBattleAnimSpritePal_Tm%s),\n' % (t, n, z, n) for t, n, z in TAGS) + s[i:]
open('src/data/battle_anim.h', 'w').write(s)
k = 'const u16 gBattleAnimSpritePal_TeraSymbol[] = INCGFX_U16("graphics/battle_anims/sprites/tera_symbol.png", ".gbapal");\n'
edit('src/graphics.c', (k, k + ''.join(
    'const u32 gBattleAnimSpriteGfx_Tm%s[] = INCGFX_U32("graphics/battle_anims/sprites/tm_%s.png", ".4bpp.smol");\n'
    'const u16 gBattleAnimSpritePal_Tm%s[] = INCGFX_U16("graphics/battle_anims/sprites/tm_%s.png", ".gbapal");\n' % (n, t.lower(), n, t.lower()) for t, n, _ in TAGS)))
k = 'extern const u16 gBattleAnimSpritePal_TeraSymbol[];\n'
edit('include/graphics.h', (k, k + ''.join('extern const u32 gBattleAnimSpriteGfx_Tm%s[];\nextern const u16 gBattleAnimSpritePal_Tm%s[];\n' % (n, n) for _, n, _ in TAGS)))
s = open('data/battle_anim_scripts.s').read()
a = s.index('gBattleAnimGeneral_TourmalineTotemCall::')
b = s.index('\tend\n', a) + 5
print(repr(s[a - 200:a]), repr(s[b:b + 200]))
s = s[:a].rstrip('\n') + '\n' + s[b:].rstrip('\n') + open(sys.argv[1]).read()
open('data/battle_anim_scripts.s', 'w').write(s)
s = open('data/battle_scripts_1.s').read()
a = s.index('BattleScript_TourmalinePhoenixAsh::')
b = s.index('\treturn', a)
s = s[:a] + s[a:b].replace('B_ANIM_TM_RAID_PHASE', 'B_ANIM_TM_PHOENIX_ASH') + s[b:]
open('data/battle_scripts_1.s', 'w').write(s)
