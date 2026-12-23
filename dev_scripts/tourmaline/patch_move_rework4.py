#!/usr/bin/env python3
"""Tourmaline move rework 4.

- the new move category stabbingMove (horn and jab moves), next to punching, biting, slicing and pulse
- the ability Spearhead (Speerspitze): stabbing moves are 50 % stronger; Nidoran lines, Goldeen,
  Seaking, Weedle line, Karrablast and Escavalier get it
- a balance pass: moves that miss too often, weak horn and jab moves, Boomburst and Hyper Drill
Run from the repository root. Refuses to run twice.
"""
import re
import sys

INFO = 'src/data/moves_info.h'
info = open(INFO, encoding='utf-8').read()
if 'ABILITY_SPEARHEAD' in open('include/constants/abilities.h', encoding='utf-8').read():
    sys.exit('already patched')


def block(move):
    m = re.search(r'    \[%s\] =\n    \{\n.*?\n    \},\n' % move, info, re.S)
    if not m:
        sys.exit('no move ' + move)
    return m


def set_field(move, field, value):
    global info
    m = block(move)
    b = m.group(0)
    nb, n = re.subn(r'\n        \.%s = [^\n]*,\n' % field, '\n        .%s = %s,\n' % (field, value), b, count=1)
    if n != 1:
        sys.exit('%s: no single .%s line' % (move, field))
    old = re.search(r'\n        \.%s = ([^\n]*),\n' % field, b).group(1)
    print('  %-16s %-9s %s -> %s' % (move[5:], field, old, value))
    info = info[:m.start()] + nb + info[m.end():]


def add_flag(move, flag):
    global info
    m = block(move)
    b = m.group(0)
    if '.%s = TRUE' % flag in b:
        return
    nb = b.replace('\n        .battleAnimScript', '\n        .%s = TRUE,\n        .battleAnimScript' % flag, 1)
    assert nb != b, move
    info = info[:m.start()] + nb + info[m.end():]


# ------------------------------------------------------------------ stabbing moves
STABBING = ['HORN_ATTACK', 'FURY_ATTACK', 'HORN_DRILL', 'MEGAHORN', 'POISON_JAB', 'DRILL_PECK', 'DRILL_RUN',
            'PECK', 'POISON_STING', 'TWINEEDLE', 'PIN_MISSILE', 'SMART_STRIKE', 'HORN_LEECH', 'FELL_STINGER',
            'NEEDLE_ARM', 'SPIKE_CANNON', 'HYPER_DRILL', 'GLACIAL_LANCE', 'SPIRIT_SHACKLE', 'TRIPLE_ARROWS',
            'ICICLE_SPEAR', 'BARB_BARRAGE', 'DRAGON_DARTS', 'BEAK_BLAST', 'PLUCK', 'BRANCH_POKE']
for mv in STABBING:
    add_flag('MOVE_' + mv, 'stabbingMove')
print('stabbing moves:', len(STABBING))

# ------------------------------------------------------------------ balance
BALANCE = {
    'BOOMBURST': {'power': 120},          # Sound STAB now; 140 on both foes was too much
    'HYPER_DRILL': {'power': 100},        # ignores Protect
    'MEGA_KICK': {'accuracy': 85},
    'HYDRO_PUMP': {'accuracy': 85},
    'STONE_EDGE': {'accuracy': 85},
    'ZAP_CANNON': {'accuracy': 60},
    'DYNAMIC_PUNCH': {'accuracy': 60},
    'INFERNO': {'accuracy': 60},
    'MEGAHORN': {'accuracy': 90},
    'CROSS_CHOP': {'accuracy': 85},
    'DRAGON_RUSH': {'accuracy': 80},
    'SKY_UPPERCUT': {'power': 90, 'accuracy': 95},
    'LEAF_TORNADO': {'power': 75, 'accuracy': 95},
    'MIRROR_SHOT': {'power': 75, 'accuracy': 90},
    'MUD_BOMB': {'power': 75, 'accuracy': 90},
    'OCTAZOOKA': {'power': 75, 'accuracy': 90},
    'TWINEEDLE': {'power': 40},
    'NEEDLE_ARM': {'power': 75},
    'SPIKE_CANNON': {'power': 25},
}
print('balance:')
for mv, fields in BALANCE.items():
    for f, v in fields.items():
        set_field('MOVE_' + mv, f, v)
open(INFO, 'w', encoding='utf-8').write(info)


# ------------------------------------------------------------------ the ability Spearhead
def patch(path, old, new):
    t = open(path, encoding='utf-8').read()
    if t.count(old) != 1:
        sys.exit('%s: %d matches for %r' % (path, t.count(old), old[:80]))
    open(path, 'w', encoding='utf-8').write(t.replace(old, new))


patch('include/constants/abilities.h', '    ABILITY_AURA_GUARD = 319,\n',
      '    ABILITY_AURA_GUARD = 319,\n    ABILITY_SPEARHEAD = 320, // Tourmaline\n')
patch('src/data/abilities.h', '''    [ABILITY_AURA_GUARD] =
    {
        .name = _("Aura Guard"),
        .description = COMPOUND_STRING("Halves damage from contact."),
    },
''', '''    [ABILITY_AURA_GUARD] =
    {
        .name = _("Aura Guard"),
        .description = COMPOUND_STRING("Halves damage from contact."),
    },

    // Tourmaline
    [ABILITY_SPEARHEAD] =
    {
        .name = _("Spearhead"),
        .description = COMPOUND_STRING("Ups horn and jab moves."),
        .aiRating = 7,
    },
''')
patch('src/battle_util.c', '''    case ABILITY_SHARPNESS:
        if (IsSlicingMove(move))
           modifier = uq4_12_multiply(modifier, UQ_4_12(1.5));
        break;
''', '''    case ABILITY_SHARPNESS:
        if (IsSlicingMove(move))
           modifier = uq4_12_multiply(modifier, UQ_4_12(1.5));
        break;
    case ABILITY_SPEARHEAD: // Tourmaline
        if (IsStabbingMove(move))
           modifier = uq4_12_multiply(modifier, UQ_4_12(1.5));
        break;
''')
t = open('dev_scripts/tourmaline/german_hand_names.py', encoding='utf-8').read()
t += "\n# patch_move_rework4.py\nHAND_NAMES.update({\n    'ABILITY_SPEARHEAD': 'Speerspitze',\n})\n"
open('dev_scripts/tourmaline/german_hand_names.py', 'w', encoding='utf-8').write(t)
patch('dev_scripts/tourmaline/german_hand_abilities.py', "    'AURA_GUARD': 'Halbiert Schaden durch Kontakt.',\n",
      "    'AURA_GUARD': 'Halbiert Schaden durch Kontakt.',\n    'SPEARHEAD': 'Stärkt Horn- und Stich-Attacken.',\n")

GIVE = {  # species: ability replaced by Spearhead
    'NIDORAN_F': 'RIVALRY', 'NIDORINA': 'RIVALRY', 'NIDOQUEEN': 'RIVALRY',
    'NIDORAN_M': 'RIVALRY', 'NIDORINO': 'RIVALRY', 'NIDOKING': 'RIVALRY',
    'GOLDEEN': 'WATER_VEIL', 'SEAKING': 'WATER_VEIL',
    'WEEDLE': 'NONE', 'KAKUNA': 'NONE', 'BEEDRILL': 'NONE',
    'KARRABLAST': 'NO_GUARD', 'ESCAVALIER': 'OVERCOAT',
}
import glob
done = set()
for path in sorted(glob.glob('src/data/pokemon/species_info/gen_*_families.h')):
    t = open(path, encoding='utf-8').read()
    for sp, old in GIVE.items():
        m = re.search(r'\n    \[SPECIES_%s\] =\n    \{\n.*?\.abilities = \{([^}]*)\},' % sp, t, re.S)
        if not m:
            continue
        abil = [a.strip() for a in m.group(1).split(',')]
        assert 'ABILITY_' + old in abil, (sp, abil)
        abil[abil.index('ABILITY_' + old)] = 'ABILITY_SPEARHEAD'
        t = t[:m.start(1)] + ' ' + ', '.join(abil) + ' ' + t[m.end(1):]
        done.add(sp)
    open(path, 'w', encoding='utf-8').write(t)
missing = set(GIVE) - done
assert not missing, missing
print('Spearhead for', len(done), 'species')
