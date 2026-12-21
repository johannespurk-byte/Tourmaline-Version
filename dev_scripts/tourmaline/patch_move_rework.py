# Tourmaline: every move should have a point.
#  - weak one-stat status moves (Growl, Leer, Harden, ...) become weak attacks whose
#    stat change always happens
#  - moves that lower accuracy or raise evasion get other effects
import re

P = 'src/data/moves_info.h'
s = open(P, encoding='utf-8').read()

def block_span(move):
    a = s.index('    [%s] =\n    {\n' % move)
    b = s.index('\n    },\n', a) + len('\n    },\n')
    return a, b

def setfield(b, key, value):
    pat = re.compile(r'(\n        \.%s = )[^\n]*,\n' % key)
    if pat.search(b):
        return pat.sub(lambda m: m.group(1) + value + ',\n', b, count=1)
    # add it after .category
    i = b.index('\n        .category = ')
    j = b.index('\n', i + 1)
    return b[:j] + '\n        .%s = %s,' % (key, value) + b[j:]

def drop(b, key):
    return re.sub(r'\n        \.%s = [^\n]*,(?=\n)' % key, '', b)

def desc(b, line1, line2):
    a = b.index('        .description = COMPOUND_STRING(\n')
    e = b.index('\n        .effect = ', a)
    new = '        .description = COMPOUND_STRING(\n            "%s\\n"\n            "%s"),' % (line1, line2)
    assert len(line1) <= 28 and len(line2) <= 28, (line1, line2)
    return b[:a] + new + b[e:]

def effects(b, text):
    a = b.index('        .additionalEffects = ADDITIONAL_EFFECTS(')
    e = b.index('}),\n', a) + len('}),')
    return \
           b[:a] + '        .additionalEffects = ADDITIONAL_EFFECTS({\n' + text + '        }),' + b[e:]

def fx(*pairs, **kw):
    t = ''.join('            .%s = %s,\n' % (k, v) for k, v in pairs)
    return t

STAT_NAMES = {'attack', 'defense', 'speed', 'spAtk', 'spDef'}

def attack(move, type_, power, cat, target, stats, self_=False, l1='', l2='',
           contact=False, priority=None, chance=100):
    """turn a move into a weak attack whose stat change always happens"""
    global s
    a, e = block_span(move)
    b = s[a:e]
    b = desc(b, l1, l2)
    b = setfield(b, 'effect', 'EFFECT_HIT')
    b = setfield(b, 'power', str(power))
    b = setfield(b, 'type', 'TYPE_' + type_)
    b = setfield(b, 'accuracy', '100')
    b = setfield(b, 'target', 'TARGET_' + target)
    b = setfield(b, 'category', 'DAMAGE_CATEGORY_' + cat)
    if priority is not None:
        b = setfield(b, 'priority', str(priority))
    for k in ('zMove', 'magicCoatAffected', 'snatchAffected', 'ignoresProtect', 'mirrorMoveBanned'):
        b = drop(b, k)
    if contact and '.makesContact' not in b:
        b = setfield(b, 'makesContact', 'TRUE')
    t = '            .moveEffect = %s,\n' % ('MOVE_EFFECT_STAT_PLUS' if self_ else 'MOVE_EFFECT_STAT_MINUS')
    for k, v in stats.items():
        assert k in STAT_NAMES
        t += '            .%s = %d,\n' % (k, v)
    if self_:
        t += '            .self = TRUE,\n'
    t += '            .chance = %d,\n' % chance
    b = effects(b, t)
    s = s[:a] + b + s[e:]

def status(move, stats, plus, l1, l2, target=None):
    """keep a status move, but change what it does"""
    global s
    a, e = block_span(move)
    b = s[a:e]
    b = desc(b, l1, l2)
    if target:
        b = setfield(b, 'target', 'TARGET_' + target)
    t = '            .moveEffect = %s,\n' % ('STAT_CHANGE_EFFECT_PLUS' if plus else 'STAT_CHANGE_EFFECT_MINUS')
    for k, v in stats.items():
        assert k in STAT_NAMES
        t += '            .%s = %d,\n' % (k, v)
    b = effects(b, t)
    s = s[:a] + b + s[e:]

def secondary(move, stats, chance, l1, l2, self_=False):
    """an attack whose accuracy/evasion side effect becomes another stat change"""
    global s
    a, e = block_span(move)
    b = s[a:e]
    b = desc(b, l1, l2)
    t = '            .moveEffect = %s,\n' % ('MOVE_EFFECT_STAT_PLUS' if self_ else 'MOVE_EFFECT_STAT_MINUS')
    for k, v in stats.items():
        t += '            .%s = %d,\n' % (k, v)
    if self_:
        t += '            .self = TRUE,\n'
    if chance:
        t += '            .chance = %d,\n' % chance
    b = effects(b, t)
    s = s[:a] + b + s[e:]

# ---- weak stat-lowering status moves -> weak attacks with a sure effect
attack('MOVE_GROWL', 'FAIRY', 20, 'SPECIAL', 'BOTH', {'attack': 1},
       l1='A cute cry hits both foes', l2='and lowers their Attack.')
attack('MOVE_TAIL_WHIP', 'NORMAL', 20, 'PHYSICAL', 'BOTH', {'defense': 1},
       l1='Whips both foes with its', l2='tail to lower Defense.')
attack('MOVE_LEER', 'DARK', 20, 'SPECIAL', 'BOTH', {'defense': 1},
       l1='A piercing glare hurts', l2='foes and lowers Defense.')
attack('MOVE_STRING_SHOT', 'BUG', 20, 'SPECIAL', 'BOTH', {'speed': 1},
       l1='Sticky silk hits both foes', l2='and lowers their Speed.')
attack('MOVE_PLAY_NICE', 'NORMAL', 40, 'SPECIAL', 'SELECTED', {'attack': 1},
       l1='A friendly bump that hurts', l2='and lowers foe\'s Attack.')
attack('MOVE_CONFIDE', 'NORMAL', 40, 'SPECIAL', 'SELECTED', {'spAtk': 1},
       l1='A shocking secret hurts', l2='and lowers the Sp. Atk.')
attack('MOVE_BABY_DOLL_EYES', 'FAIRY', 30, 'SPECIAL', 'SELECTED', {'attack': 1}, priority=1,
       l1='Strikes first with a cute', l2='look. Lowers Attack.')

# ---- weak self-raising status moves -> weak attacks that raise the stat
attack('MOVE_SHARPEN', 'NORMAL', 40, 'PHYSICAL', 'SELECTED', {'attack': 1}, self_=True, contact=True,
       l1='Slashes with sharp edges', l2='and raises the user\'s Atk.')
attack('MOVE_HARDEN', 'NORMAL', 40, 'PHYSICAL', 'SELECTED', {'defense': 1}, self_=True, contact=True,
       l1='Slams with a hard body and', l2='raises the user\'s Defense.')

# ---- one-stat status moves that stay status moves, but do more
status('MOVE_MEDITATE', {'attack': 1, 'spDef': 1}, True,
       'Calms the mind to raise', 'Attack and Sp. Def.')
status('MOVE_WITHDRAW', {'defense': 1, 'spDef': 1}, True,
       'Withdraws into its shell to', 'raise Defense and Sp. Def.')
status('MOVE_DEFENSE_CURL', {'defense': 1, 'spDef': 1}, True,
       'Curls up to raise Defense', 'and Sp. Def. Helps Rollout.')
status('MOVE_HOWL', {'attack': 1, 'defense': 1}, True,
       'Howls to raise its and its', 'ally\'s Attack and Defense.')
status('MOVE_AROMATIC_MIST', {'spAtk': 1, 'spDef': 1}, True,
       'Sweet mist raises Sp. Atk', 'and Sp. Def of it and ally.',
       target='USER_AND_ALLY')

# ---- accuracy lowering / evasion raising moves get other effects
attack('MOVE_SAND_ATTACK', 'GROUND', 25, 'PHYSICAL', 'SELECTED', {'speed': 1},
       l1='Kicks sand at the foe to', l2='hurt it and lower Speed.')
status('MOVE_SMOKESCREEN', {'spAtk': 1, 'speed': 1}, False,
       'Thick smoke lowers both', 'foes\' Sp. Atk and Speed.', target='BOTH')
status('MOVE_FLASH', {'attack': 1, 'spAtk': 1}, False,
       'A blinding light lowers the', 'foe\'s Attack and Sp. Atk.')
status('MOVE_KINESIS', {'attack': 1, 'defense': 1}, False,
       'Bends a spoon to lower the', 'foe\'s Attack and Defense.')
status('MOVE_SWEET_SCENT', {'defense': 1, 'spDef': 1}, False,
       'A sweet scent lowers both', 'foes\' Defense and Sp. Def.')
status('MOVE_DOUBLE_TEAM', {'defense': 1, 'speed': 1}, True,
       'Quick copies of itself', 'raise Defense and Speed.')
status('MOVE_MINIMIZE', {'speed': 2}, True,
       'Shrinks to sharply raise', 'Speed. Weak to Stomp.')

secondary('MOVE_MUD_SLAP', {'speed': 1}, 100,
          'Hurls mud in the foe\'s face', 'to lower its Speed.')
secondary('MOVE_OCTAZOOKA', {'speed': 1}, 50,
          'Fires sticky ink. May lower', 'the foe\'s Speed.')
secondary('MOVE_MUDDY_WATER', {'speed': 1}, 30,
          'Attacks with muddy water.', 'May lower Speed.')
secondary('MOVE_MUD_BOMB', {'speed': 1}, 30,
          'Throws a blob of mud.', 'May lower Speed.')
secondary('MOVE_MIRROR_SHOT', {'spDef': 1}, 30,
          'Emits a flash of energy.', 'May lower Sp. Def.')
secondary('MOVE_LEAF_TORNADO', {'defense': 1}, 50,
          'Circles the foe with leaves.', 'May lower Defense.')
secondary('MOVE_NIGHT_DAZE', {'spDef': 1}, 40,
          'Looses a dark shockwave.', 'May lower Sp. Def.')
secondary('MOVE_ZIPPY_ZAP', {'speed': 1}, 0,
          'Strikes first, always a', 'critical hit. Raises Speed.', self_=True)

open(P, 'w', encoding='utf-8').write(s)
print('moves reworked')
