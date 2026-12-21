#!/usr/bin/env python3
"""Tourmaline: every move should be worth using (second pass, after patch_move_rework.py).

1. Hand-picked changes (the table MOVES below): weak or pointless moves get more power, a
   better type, priority, sure critical hits, flags (pulse, slicing, ...) or a new effect.
2. Rules for every other move (Z-Moves and Max Moves excluded):
   - a damaging move below 70 % accuracy (not a one-hit KO move) gets +10 % accuracy
   - a move that hits 2-5 times gets at least 25 power per hit and 100 % accuracy
   - a plain attack (no side effect, no priority, one hit) has at least 60 power
   - an attack with a side effect has at least 50 power
   - a +1 priority attack has at least 55 power
Run from the repository root. Refuses to run twice.
"""
import re
import sys

P = 'src/data/moves_info.h'
s = open(P, encoding='utf-8').read()
if 'Tourmaline move rework 2' in s:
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


# ======================================================================= hand-picked changes
# --- asked for by name
edit('MOVE_POUND', power=75, desc=('Pounds the foe with a', 'strong, heavy blow.'))
edit('MOVE_KARATE_CHOP', power=60, crit='always',
     desc=('A chopping attack that', 'always lands a critical hit.'))
edit('MOVE_CUT', type_='STEEL', power=60, acc=100, crit='always', flags=('slicingMove',),
     desc=('Cuts with a steel edge.', 'Always a critical hit.'))
edit('MOVE_WATER_PULSE', power=80)
edit('MOVE_WATER_GUN', power=60, pri=1, flags=('pulseMove',),
     desc=('Squirts water to strike', 'first. A pulse move.'))

# --- basic moves of the first routes
edit('MOVE_SCRATCH', power=70)
edit('MOVE_TACKLE', power=70, acc=100)
edit('MOVE_VISE_GRIP', power=75, crit=1, desc=('Grips the foe hard. High', 'critical-hit ratio.'))
edit('MOVE_HORN_ATTACK', power=80)
edit('MOVE_PECK', power=60)
edit('MOVE_GUST', power=60)
edit('MOVE_VINE_WHIP', power=65)
edit('MOVE_EMBER', power=60)
edit('MOVE_THUNDER_SHOCK', power=60, chance=20)
edit('MOVE_POWDER_SNOW', power=60)
edit('MOVE_CONFUSION', power=65)
edit('MOVE_ACID', power=60, chance=30)
edit('MOVE_ABSORB', power=50)
edit('MOVE_MEGA_DRAIN', power=65)
edit('MOVE_GIGA_DRAIN', power=80)
edit('MOVE_BUBBLE', power=60, chance=30)
edit('MOVE_BUBBLE_BEAM', power=75)
edit('MOVE_AURORA_BEAM', power=75)
edit('MOVE_PSYBEAM', power=75)
edit('MOVE_SLUDGE', power=80)
edit('MOVE_ROCK_THROW', power=65, acc=95)
edit('MOVE_LICK', power=60)
edit('MOVE_SMOG', power=60, acc=90)
edit('MOVE_POISON_STING', power=50, chance=30)
edit('MOVE_PAY_DAY', power=60)
edit('MOVE_LEAFAGE', power=60)
edit('MOVE_FAIRY_WIND', power=60)
edit('MOVE_DISARMING_VOICE', power=60)
edit('MOVE_DRAINING_KISS', power=60)
edit('MOVE_BRANCH_POKE', power=60)
edit('MOVE_TWISTER', power=60)
edit('MOVE_ASTONISH', power=50)
edit('MOVE_NUZZLE', power=40)
edit('MOVE_MUD_SLAP', power=40)
edit('MOVE_RAZOR_LEAF', power=65, acc=100)
edit('MOVE_WING_ATTACK', power=70)

# --- priority moves
for m in ('MOVE_QUICK_ATTACK', 'MOVE_MACH_PUNCH', 'MOVE_BULLET_PUNCH', 'MOVE_AQUA_JET',
          'MOVE_ICE_SHARD', 'MOVE_SHADOW_SNEAK', 'MOVE_ACCELEROCK', 'MOVE_VACUUM_WAVE'):
    edit(m, power=55)

# --- multi-hit moves
for m in ('MOVE_DOUBLE_SLAP', 'MOVE_COMET_PUNCH', 'MOVE_FURY_ATTACK', 'MOVE_FURY_SWIPES',
          'MOVE_SPIKE_CANNON', 'MOVE_BARRAGE', 'MOVE_ARM_THRUST', 'MOVE_TAIL_SLAP', 'MOVE_PIN_MISSILE'):
    edit(m, power=25, acc=100)
edit('MOVE_ROCK_BLAST', acc=100)
edit('MOVE_BONE_RUSH', acc=100)
edit('MOVE_BONEMERANG', acc=100)
edit('MOVE_DOUBLE_HIT', acc=100)
edit('MOVE_DUAL_CHOP', acc=100)
edit('MOVE_GEAR_GRIND', acc=95)
edit('MOVE_DOUBLE_KICK', power=40)
edit('MOVE_TWINEEDLE', power=40)

# --- trapping moves: worth it on their own
for m in ('MOVE_BIND', 'MOVE_WRAP', 'MOVE_CLAMP', 'MOVE_FIRE_SPIN', 'MOVE_WHIRLPOOL',
          'MOVE_SAND_TOMB', 'MOVE_INFESTATION', 'MOVE_SNAP_TRAP'):
    edit(m, power=50, acc=90)
edit('MOVE_MAGMA_STORM', acc=85)
edit('MOVE_CONSTRICT', power=50, chance=100,
     desc=('Squeezes the foe to hurt', 'it and lower its Speed.'))

# --- fixed-damage moves that fall off later
edit('MOVE_SONIC_BOOM', effect='HIT', power=70, acc=0, flags=('soundMove',),
     desc=('A sonic boom hits the foe.', 'It never misses.'))
edit('MOVE_DRAGON_RAGE', effect='HIT', power=80, acc=100,
     fx=status_fx('FLINCH', 20),
     desc=('Unleashes rage in a blast.', 'May make the foe flinch.'))

# --- other weak attacks
edit('MOVE_RAGE', power=60)
edit('MOVE_SNORE', power=80)
edit('MOVE_STOMP', power=75)
edit('MOVE_HEADBUTT', power=80)
edit('MOVE_ROLLING_KICK', power=70, acc=95)
edit('MOVE_BITE', power=70)
edit('MOVE_BONE_CLUB', power=80, acc=90, chance=20)
edit('MOVE_THIEF', power=70)
edit('MOVE_COVET', power=70)
edit('MOVE_FLAME_WHEEL', power=70, chance=20)
edit('MOVE_ICY_WIND', power=60)
edit('MOVE_MUD_SHOT', power=60)
edit('MOVE_ELECTROWEB', power=60)
edit('MOVE_ROCK_TOMB', acc=100)
edit('MOVE_SPARK', power=75)
edit('MOVE_FURY_CUTTER', power=50)
edit('MOVE_METAL_CLAW', power=65, chance=20)
edit('MOVE_STEEL_WING', power=75, acc=95, chance=20)
edit('MOVE_ROCK_SMASH', power=60)
edit('MOVE_NEEDLE_ARM', power=70)
edit('MOVE_POISON_FANG', power=65)
edit('MOVE_AIR_CUTTER', power=65)
for m in ('MOVE_SHADOW_PUNCH', 'MOVE_AERIAL_ACE', 'MOVE_MAGICAL_LEAF', 'MOVE_SHOCK_WAVE',
          'MOVE_SWIFT', 'MOVE_FEINT_ATTACK', 'MOVE_MAGNET_BOMB'):
    edit(m, power=65)
edit('MOVE_POISON_TAIL', power=70)
edit('MOVE_PLUCK', power=65)
edit('MOVE_BUG_BITE', power=65)
edit('MOVE_FORCE_PALM', power=70)
edit('MOVE_DRAGON_BREATH', power=70)
edit('MOVE_CHARGE_BEAM', power=60, acc=100)
edit('MOVE_CHIP_AWAY', power=80)
edit('MOVE_CLEAR_SMOG', power=60)
edit('MOVE_STRUGGLE_BUG', power=60)
edit('MOVE_FROST_BREATH', acc=100)
edit('MOVE_HEART_STAMP', power=70)
edit('MOVE_STEAMROLLER', power=75)
edit('MOVE_SNARL', power=60)
edit('MOVE_GLACIATE', power=70)
edit('MOVE_POWER_UP_PUNCH', power=50)
edit('MOVE_BRUTAL_SWING', power=70)
edit('MOVE_POUNCE', power=60)
edit('MOVE_TRAILBLAZE', power=60)
edit('MOVE_CHILLING_WATER', power=60)
edit('MOVE_FLAME_CHARGE', power=60)
edit('MOVE_ACID_SPRAY', power=50)
edit('MOVE_SMACK_DOWN', power=65)
edit('MOVE_MORTAL_SPIN', power=50)
edit('MOVE_OCTAZOOKA', power=70, acc=90)
edit('MOVE_MUD_BOMB', power=70, acc=90)
edit('MOVE_MIRROR_SHOT', power=70, acc=90)

# --- inaccurate big attacks
edit('MOVE_BLIZZARD', acc=80)
edit('MOVE_THUNDER', acc=80)
edit('MOVE_HURRICANE', acc=80)
edit('MOVE_FOCUS_BLAST', acc=80)
edit('MOVE_ZAP_CANNON', acc=60)
edit('MOVE_DYNAMIC_PUNCH', acc=60)
edit('MOVE_INFERNO', acc=60)
edit('MOVE_MEGA_KICK', acc=85)

# --- moves that did nothing (or almost nothing)
edit('MOVE_SPLASH', effect='HIT', type_='WATER', power=50, acc=100, cat='PHYSICAL', target='SELECTED',
     flags=('makesContact',), fx=stat_fx({'speed': 1}, True, self_=True),
     desc=('Splashes wildly to hit and', 'raise the user\'s Speed.'))
edit('MOVE_CELEBRATE', effect='STAT_CHANGE', target='USER',
     fx=stat_fx({'attack': 1, 'spAtk': 1}, True, status_move=True),
     desc=('Celebrates to raise Attack', 'and Sp. Atk.'))
edit('MOVE_HOLD_HANDS', effect='STAT_CHANGE', target='USER_AND_ALLY',
     fx=stat_fx({'defense': 1, 'spDef': 1}, True, status_move=True),
     desc=('Holding hands raises Def', 'and Sp. Def of both.'))
edit('MOVE_HAPPY_HOUR', effect='STAT_CHANGE', target='USER',
     fx=stat_fx({'spAtk': 1, 'speed': 1}, True, status_move=True),
     desc=('A happy mood raises', 'Sp. Atk and Speed.'))
edit('MOVE_FORESIGHT', effect='HIT', type_='NORMAL', power=60, acc=0, cat='SPECIAL', target='SELECTED',
     fx=None, desc=('Sees through the foe and', 'hits. It never misses.'))
edit('MOVE_ODOR_SLEUTH', effect='HIT', type_='NORMAL', power=60, acc=0, cat='PHYSICAL', target='SELECTED',
     flags=('makesContact',), fx=None, desc=('Sniffs out the foe and hits.', 'It never misses.'))
edit('MOVE_MIRACLE_EYE', effect='HIT', type_='PSYCHIC', power=70, acc=0, cat='SPECIAL', target='SELECTED',
     fx=None, desc=('A psychic gaze that hurts.', 'It never misses.'))

# ======================================================================= rules for the rest
names = re.findall(r'\n    \[(MOVE_\w+)\] =\n    \{\n', s)
ruled = 0
# balanced on purpose (patch_move_rework.py and others): the rules leave them alone
KEEP = {'MOVE_NONE', 'MOVE_STRUGGLE', 'MOVE_GROWL', 'MOVE_TAIL_WHIP', 'MOVE_LEER', 'MOVE_STRING_SHOT',
        'MOVE_PLAY_NICE', 'MOVE_CONFIDE', 'MOVE_BABY_DOLL_EYES', 'MOVE_SHARPEN', 'MOVE_HARDEN',
        'MOVE_SAND_ATTACK', 'MOVE_SALT_CURE', 'MOVE_FEINT'}
for move in names:
    if move in touched or move in KEEP:
        continue
    if re.match(r'MOVE_(MAX_|G_MAX_)', move):
        continue
    a, e = block_span(move)
    b = s[a:e]
    cat = getfield(b, 'category') or ''
    if 'STATUS' in cat or cat == '':
        continue
    effect = getfield(b, 'effect') or ''
    power = value(getfield(b, 'power') or '0')
    acc = value(getfield(b, 'accuracy') or '0')
    pri = value(getfield(b, 'priority') or '0') or 0
    if power is None or acc is None or power <= 1:
        continue
    if effect.startswith('EFFECT_') and effect not in ('EFFECT_HIT',) and power < 20:
        continue   # special-case attacks (Stored Power, Flail, ...) keep their numbers
    changes = {}
    if 0 < acc < 70 and effect != 'EFFECT_OHKO':
        changes['acc'] = acc + 10
    multi = '.strikeCount' in b or re.search(r'MULTI_HIT|multiHit', b)
    has_fx = '.additionalEffects' in b
    if multi:
        pass
    elif effect != 'EFFECT_HIT':
        pass
    elif pri >= 1:
        if power < 55:
            changes['power'] = 55
    elif not has_fx:
        if power < 60:
            changes['power'] = 60
    else:
        if power < 50:
            changes['power'] = 50
    if changes:
        edit(move, **changes)
        ruled += 1

s = s.replace('const struct MoveInfo gMovesInfo[MOVES_COUNT_ALL] =\n',
              '// Tourmaline move rework 2: see dev_scripts/tourmaline/patch_move_rework2.py\n'
              'const struct MoveInfo gMovesInfo[MOVES_COUNT_ALL] =\n', 1)
assert 'Tourmaline move rework 2' in s
open(P, 'w', encoding='utf-8').write(s)
print('hand-picked', len(touched) - ruled, 'moves, rules changed', ruled)
