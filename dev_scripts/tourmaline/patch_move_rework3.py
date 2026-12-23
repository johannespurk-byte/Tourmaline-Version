#!/usr/bin/env python3
"""Tourmaline: every move should be worth using (third pass, after patch_move_rework2.py).

Moves the user named and moves that were still too weak for the late game:
- Comet Punch: a single Steel punch with a high critical-hit ratio and the Meteor Mash animation
  (it was a Normal multi-hit move)
- Double Slap: hits exactly twice
- Rock Climb: Rock type
- the stat-lowering attacks that were status moves (Growl, Leer, Tail Whip, ...): 50 power,
  Growl is a Sound move now
- Triple Kick, Water Shuriken, Scale Shot, Echoed Voice, Pursuit: more power or accuracy
- trapping attacks (Bind, Wrap, Fire Spin, ...): 95 % accuracy
- Razor Wind: Flying type
Run from the repository root. Refuses to run twice.
"""
import re
import sys

P = 'src/data/moves_info.h'
s = open(P, encoding='utf-8').read()
if 'Tourmaline move rework 3' in s:
    sys.exit('already patched')

GENS = {'GEN_1': 0, 'GEN_2': 1, 'GEN_3': 2, 'GEN_4': 3, 'GEN_5': 4, 'GEN_6': 5, 'GEN_7': 6,
        'GEN_8': 7, 'GEN_9': 8, 'GEN_CHAMPIONS': 9, 'GEN_LATEST': 8}
CONF = {'B_UPDATED_MOVE_DATA': 8, 'B_UPDATED_MOVE_TYPES': 8, 'B_HIDDEN_POWER_DMG': 8,
        'B_UPDATED_MOVE_FLAGS': 8, 'B_PREFERRED_ICE_WEATHER': 0}


def value(expr):
    """the value of a moves_info.h field for this config, or None"""
    e = expr.strip()
    if re.fullmatch(r'-?\d+', e):
        return int(e)
    py = e
    for k, v in list(GENS.items()) + list(CONF.items()):
        py = re.sub(r'\b%s\b' % k, str(v), py)
    py = py.replace('||', ' or ').replace('&&', ' and ')
    # C ternary a ? b : c  ->  (b if a else c), one level
    m = re.fullmatch(r'\(?(.+?)\)?\s*\?\s*(\S+)\s*:\s*(\S+)', py)
    if m:
        py = '(%s if (%s) else %s)' % (m.group(2), m.group(1), m.group(3))
    try:
        v = eval(py, {})
        return int(v) if isinstance(v, (int, bool)) else None
    except Exception:
        return None


def block_span(move):
    a = s.index('    [%s] =\n    {\n' % move)
    b = s.index('\n    },\n', a) + len('\n    },\n')
    return a, b


def getfield(b, key):
    m = re.search(r'\n        \.%s = ([^\n]*),\n' % key, b)
    return m.group(1) if m else None


def setfield(b, key, val):
    pat = re.compile(r'(\n        \.%s = )[^\n]*,\n' % key)
    if pat.search(b):
        return pat.sub(lambda m: m.group(1) + val + ',\n', b, count=1)
    i = b.index('\n        .category = ')
    j = b.index('\n', i + 1)
    return b[:j] + '\n        .%s = %s,' % (key, val) + b[j:]


def drop(b, key):
    return re.sub(r'\n        \.%s = [^\n]*,(?=\n)' % key, '', b)


def setdesc(b, l1, l2):
    assert len(l1) <= 28 and len(l2) <= 28, (l1, l2)
    a = b.index('        .description = COMPOUND_STRING(\n')
    e = b.index('\n        .', a + 10)
    new = '        .description = COMPOUND_STRING(\n            "%s\\n"\n            "%s"),' % (l1, l2)
    return b[:a] + new + b[e:]


def seteffects(b, text):
    if '        .additionalEffects = ADDITIONAL_EFFECTS(' in b:
        a = b.index('        .additionalEffects = ADDITIONAL_EFFECTS(')
        e = b.index('}),\n', a) + len('}),\n')
        b = b[:a] + b[e:]
    if text is None:
        return b
    new = '        .additionalEffects = ADDITIONAL_EFFECTS({\n' + text + '        }),\n'
    end = b.rindex('    },\n')
    return b[:end] + new + b[end:]


def stat_fx(stats, plus, self_=False, chance=100, status_move=False):
    if status_move:
        t = '            .moveEffect = %s,\n' % ('STAT_CHANGE_EFFECT_PLUS' if plus else 'STAT_CHANGE_EFFECT_MINUS')
    else:
        t = '            .moveEffect = %s,\n' % ('MOVE_EFFECT_STAT_PLUS' if plus else 'MOVE_EFFECT_STAT_MINUS')
    for k, v in stats.items():
        t += '            .%s = %d,\n' % (k, v)
    if self_:
        t += '            .self = TRUE,\n'
    if not status_move and chance:
        t += '            .chance = %d,\n' % chance
    return t


def status_fx(effect, chance):
    return '            .moveEffect = MOVE_EFFECT_%s,\n            .chance = %d,\n' % (effect, chance)


def set_chance(b, chance):
    """change the chance of the (first) additional effect"""
    return re.sub(r'(\n            \.chance = )\d+,', lambda m: m.group(1) + str(chance) + ',', b, count=1)


touched = set()


def edit(move, power=None, type_=None, acc=None, pri=None, pp=None, cat=None, target=None,
         effect=None, crit=None, flags=(), unflags=(), fx=False, chance=None, desc=None):
    global s
    a, e = block_span(move)
    b = s[a:e]
    if power is not None:
        b = setfield(b, 'power', str(power))
    if type_ is not None:
        b = setfield(b, 'type', 'TYPE_' + type_)
    if acc is not None:
        b = setfield(b, 'accuracy', str(acc))
    if pri is not None:
        b = setfield(b, 'priority', str(pri))
    if pp is not None:
        b = setfield(b, 'pp', str(pp))
    if cat is not None:
        b = setfield(b, 'category', 'DAMAGE_CATEGORY_' + cat)
    if target is not None:
        b = setfield(b, 'target', 'TARGET_' + target)
    if effect is not None:
        b = setfield(b, 'effect', 'EFFECT_' + effect)
        if effect == 'HIT':
            for k in ('zMove', 'magicCoatAffected', 'snatchAffected', 'ignoresProtect', 'mirrorMoveBanned', 'argument'):
                b = drop(b, k)
    if crit == 'always':
        b = drop(b, 'criticalHitStage')
        b = setfield(b, 'alwaysCriticalHit', 'TRUE')
    elif crit is not None:
        b = setfield(b, 'criticalHitStage', str(crit))
    for f in flags:
        b = setfield(b, f, 'TRUE')
    for f in unflags:
        b = drop(b, f)
    if fx is not False:
        b = seteffects(b, fx)
    if chance is not None:
        b = set_chance(b, chance)
    if desc is not None:
        b = setdesc(b, desc[0], desc[1])
    s = s[:a] + b + s[e:]
    touched.add(move)



# ======================================================================= changes
edit('MOVE_COMET_PUNCH', type_='STEEL', power=80, acc=100, crit=1, unflags=('multiHit',),
     desc=('A comet-fast steel punch.', 'High critical-hit ratio.'))
a, e = block_span('MOVE_COMET_PUNCH')
s = s[:a] + setfield(s[a:e], 'battleAnimScript', 'gBattleAnimMove_MeteorMash') + s[e:]
edit('MOVE_DOUBLE_SLAP', power=40, unflags=('multiHit',), desc=('Slaps the foe twice in a', 'row with both hands.'))
a, e = block_span('MOVE_DOUBLE_SLAP')
s = s[:a] + setfield(s[a:e], 'strikeCount', '2') + s[e:]
edit('MOVE_ROCK_CLIMB', type_='ROCK', acc=95, desc=('Climbs and crashes into the', 'foe. May confuse it.'))
edit('MOVE_RAZOR_WIND', type_='FLYING')

edit('MOVE_GROWL', type_='SOUND', power=50)
for m in ('LEER', 'TAIL_WHIP', 'STRING_SHOT', 'SAND_ATTACK', 'PLAY_NICE', 'CONFIDE', 'HARDEN', 'SHARPEN'):
    edit('MOVE_' + m, power=50)
edit('MOVE_BABY_DOLL_EYES', power=40)
edit('MOVE_MUD_SLAP', power=55)

edit('MOVE_TRIPLE_KICK', power=20, acc=95)
edit('MOVE_WATER_SHURIKEN', power=20)
edit('MOVE_SCALE_SHOT', acc=100)
edit('MOVE_ECHOED_VOICE', power=50)
edit('MOVE_PURSUIT', power=50)
edit('MOVE_ASTONISH', power=55)
for m in ('BIND', 'WRAP', 'FIRE_SPIN', 'CLAMP', 'WHIRLPOOL', 'SAND_TOMB', 'INFESTATION', 'SNAP_TRAP'):
    edit('MOVE_' + m, acc=95)

s = s.replace('const struct MoveInfo gMovesInfo[MOVES_COUNT_ALL] =\n',
              '// Tourmaline move rework 3: see dev_scripts/tourmaline/patch_move_rework3.py\n'
              'const struct MoveInfo gMovesInfo[MOVES_COUNT_ALL] =\n', 1)
assert 'Tourmaline move rework 3' in s
open(P, 'w', encoding='utf-8').write(s)
print('changed', len(touched), 'moves')
