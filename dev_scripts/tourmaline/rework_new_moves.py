#!/usr/bin/env python3
"""Tourmaline: replace the 80 moves of add_new_moves.py by the 224 moves of moves_v2_data.py
(140 of the 18 old types, 84 of the Sound type).

- removes the old constants, entries, level-up entries and German texts
- constants after the Gen 9 moves, entries in src/data/moves_info.h, German names and descriptions
  (run make_german_names.py and make_german_descs.py afterwards)
- level-up learnsets: a Pokémon of the move's type that learns one of its theme moves by level-up
  learns it too (at most 3 new moves per learnset); Sound moves go to Sound types (up to 12) and to
  Pokémon of other types that learn sound moves (at most 2)
Run from the repository root; --dry only prints. Refuses to run twice.
"""
import glob
import os
import re
import sys
from collections import Counter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from moves_v2_data import MOVES  # noqa: E402
from new_moves_data import NEW_MOVES as OLD_MOVES  # noqa: E402

DRY = '--dry' in sys.argv
MOVES_H = 'include/constants/moves.h'
INFO = 'src/data/moves_info.h'
NAMES_PY = 'dev_scripts/tourmaline/german_hand_names.py'
DESCS_PY = 'dev_scripts/tourmaline/german_move_descs.py'
ANIMS = 'data/battle_anim_scripts.s'

moves_h = open(MOVES_H, encoding='utf-8').read()
info = open(INFO, encoding='utf-8').read()
if 'rework_new_moves.py' in moves_h:
    sys.exit('already done')
old_consts = ['MOVE_' + m[0] for m in OLD_MOVES]

# ------------------------------------------------------------------ remove the old moves
start = moves_h.index('    // Tourmaline: new moves (dev_scripts/tourmaline/add_new_moves.py)\n')
end = moves_h.index('    MOVES_COUNT_TOURMALINE,\n')
moves_h_base = moves_h[:start] + moves_h[end:]
removed = 0
for c in old_consts:
    info, n = re.subn(r'    \[%s\] =\n    \{\n.*?\n    \},\n\n' % c, '', info, count=1, flags=re.S)
    removed += n
assert removed == 80, removed

# ------------------------------------------------------------------ checks
consts = ['MOVE_' + m['const'] for m in MOVES]
errors = [c + ': twice' for c, n in Counter(consts).items() if n > 1]
existing_en = {n.lower() for n in re.findall(r'\.name = COMPOUND_STRING\("([^"]*)"\)', info)}
de_file = open('src/tourmaline_names_de.c', encoding='utf-8').read()
old_de = {m[2].lower() for m in OLD_MOVES}
existing_de = {n.lower() for n in re.findall(r'\[MOVE_\w+\] = COMPOUND_STRING\("([^"]*)"\)', de_file)} - old_de
anims = set(re.findall(r'^gBattleAnimMove_(\w+)::', open(ANIMS, encoding='utf-8').read(), re.M))
known = set(re.findall(r'^\s*(MOVE_\w+)\s*[=,]', moves_h_base, re.M)) - set(old_consts)
seen_en, seen_de = Counter(m['en'].lower() for m in MOVES), Counter(m['de'].lower() for m in MOVES)
for m in MOVES:
    c = m['const']
    if 'MOVE_' + c in known:
        errors.append(f'{c}: constant exists')
    if m['en'].lower() in existing_en or seen_en[m['en'].lower()] > 1:
        errors.append(f'{c}: English name {m["en"]} exists')
    if m['de'].lower() in existing_de or seen_de[m['de'].lower()] > 1:
        errors.append(f'{c}: German name {m["de"]} exists')
    if len(m['en']) > 16 or len(m['de']) > 16:
        errors.append(f'{c}: name too long')
    if any(len(l) > 28 for l in m['desc']):
        errors.append(f'{c}: English description too long {m["desc"]}')
    if m['anim'] not in anims:
        errors.append(f'{c}: no animation {m["anim"]}')
    base = m['opt'].get('base')
    if base and not re.search(r'    \[%s\] =\n' % base, info):
        errors.append(f'{c}: base move {base} unknown')
    for th in m['theme']:
        if 'MOVE_' + th not in known:
            errors.append(f'{c}: theme move {th} unknown')
if errors:
    sys.exit('\n'.join(errors))

# ------------------------------------------------------------------ moves.h
moves_h = moves_h_base.replace('    MOVES_COUNT_TOURMALINE,\n',
    '    // Tourmaline: new moves (dev_scripts/tourmaline/rework_new_moves.py)\n'
    '    %s = MOVES_COUNT_GEN9,\n' % consts[0] + ''.join('    %s,\n' % c for c in consts[1:]) +
    '    MOVES_COUNT_TOURMALINE,\n', 1)

# ------------------------------------------------------------------ moves_info.h
CONTEST = {'NORMAL': 'CUTE', 'FIGHTING': 'TOUGH', 'FLYING': 'COOL', 'POISON': 'SMART', 'GROUND': 'TOUGH',
           'ROCK': 'TOUGH', 'BUG': 'SMART', 'GHOST': 'SMART', 'STEEL': 'COOL', 'FIRE': 'BEAUTY',
           'WATER': 'BEAUTY', 'GRASS': 'SMART', 'ELECTRIC': 'COOL', 'PSYCHIC': 'SMART', 'ICE': 'BEAUTY',
           'DRAGON': 'COOL', 'DARK': 'COOL', 'FAIRY': 'CUTE', 'SOUND': 'BEAUTY'}
FLAG = {'contact': 'makesContact', 'punch': 'punchingMove', 'bite': 'bitingMove', 'slice': 'slicingMove',
        'wind': 'windMove', 'pulse': 'pulseMove', 'ball': 'ballisticMove', 'sound': 'soundMove',
        'stab': 'stabbingMove', 'dance': 'danceMove'}
STATUS = {'flinch': 'FLINCH', 'burn': 'BURN', 'para': 'PARALYSIS', 'poison': 'POISON', 'toxic': 'TOXIC',
          'conf': 'CONFUSION', 'sleep': 'SLEEP', 'frost': 'FREEZE_OR_FROSTBITE', 'daze': 'DAZE'}
EFF = {'escape': 'EFFECT_HIT_ESCAPE', 'press': 'EFFECT_BODY_PRESS', 'psyshock': 'EFFECT_PSYSHOCK',
       'sucker': 'EFFECT_SUCKER_PUNCH', 'spin': 'EFFECT_RAPID_SPIN', 'drag': 'EFFECT_HIT_SWITCH_TARGET',
       'revenge': 'EFFECT_REVENGE', 'facade': 'EFFECT_FACADE', 'hp': 'EFFECT_POWER_BASED_ON_USER_HP',
       'beak': 'EFFECT_BOLT_BEAK', 'smack': 'EFFECT_SMACK_DOWN'}


def effect_block(effs):
    if not effs:
        return ''
    body = '\n        },\n        {\n'.join(''.join('            %s,\n' % f for f in e).rstrip('\n') for e in effs)
    return '        .additionalEffects = ADDITIONAL_EFFECTS({\n%s\n        }),\n' % body


def secondary(opt):
    out = []
    for fx in opt.get('fx', []):
        kind = fx[0]
        if kind in STATUS:
            out.append(['.moveEffect = MOVE_EFFECT_%s' % STATUS[kind], '.chance = %d' % fx[1]])
        elif kind in ('drop', 'up'):
            e = ['.moveEffect = MOVE_EFFECT_STAT_%s' % ('MINUS' if kind == 'drop' else 'PLUS'), '.%s = 1' % fx[1]]
            if kind == 'up':
                e.append('.self = TRUE')
            e.append('.chance = %d' % fx[2])
            out.append(e)
        elif kind == 'selfdrop':
            out.append(['.moveEffect = MOVE_EFFECT_STAT_MINUS'] + ['.%s = %d' % kv for kv in fx[1].items()] +
                       ['.self = TRUE'])
        elif kind == 'trap':
            out.append(['.moveEffect = MOVE_EFFECT_PREVENT_ESCAPE', '.chance = 100'])
        elif kind == 'throat':
            out.append(['.moveEffect = MOVE_EFFECT_THROAT_CHOP', '.chance = 100'])
        else:
            raise ValueError(fx)
    if opt.get('drain'):
        out.append(['.moveEffect = MOVE_EFFECT_ABSORB', '.argument.absorbPercentage = %d' % opt['drain']])
    return out


def head(m):
    return ['    [MOVE_%s] =' % m['const'], '    {',
            '        .name = COMPOUND_STRING("%s"),' % m['en'],
            '        .description = COMPOUND_STRING(',
            '            "%s\\n"' % m['desc'][0].replace('"', '\\"'),
            '            "%s"),' % m['desc'][1].replace('"', '\\"')]


def tail(m):
    return ['        .contestEffect = CONTEST_EFFECT_HIGHLY_APPEALING',
            '        .contestCategory = CONTEST_CATEGORY_%s' % CONTEST[m['type']],
            '        .contestComboStarterId = 0',
            '        .contestComboMoves = {0}',
            '        .battleAnimScript = gBattleAnimMove_%s' % m['anim']]


def flag_lines(m, have=''):
    out = []
    for f in m['opt'].get('flags', '').split():
        if '.%s = ' % FLAG[f] not in have:
            out.append('        .%s = TRUE,' % FLAG[f])
    if 'sound' in m['opt'].get('flags', '') and '.ignoresSubstitute' not in have:
        out.append('        .ignoresSubstitute = TRUE,')
    return out


def clone(m):
    """a status move with the effect of another move (opt base)"""
    blk = re.search(r'    \[%s\] =\n    \{\n(.*?)\n    \},\n' % m['opt']['base'], info, re.S).group(1)
    keep = []
    skip = False
    for line in blk.split('\n'):
        s = line.strip()
        if skip:
            skip = not s.endswith('),')
            continue
        if s.startswith('.description'):
            skip = s.endswith('(') or ('COMPOUND_STRING(' in s and not s.endswith('),'))
            continue
        if re.match(r'\.(name|type|battleAnimScript|contest\w+|validApprenticeMove|pp) =', s):
            continue
        keep.append(line)
    body = '\n'.join(keep)
    lines = head(m) + ['        .type = TYPE_%s,' % m['type'], '        .pp = %d,' % m['pp'], body]
    lines += flag_lines(m, body)
    return '\n'.join(lines) + '\n' + ''.join(l + ',\n' for l in tail(m)) + '    },\n\n'


def entry(m):
    opt = m['opt']
    if opt.get('base'):
        return clone(m)
    cat = m['cat']
    effs = secondary(opt)
    target = 'TARGET_BOTH' if opt.get('spread') == 'both' else 'TARGET_SELECTED'
    extra = []
    if cat == 'X':
        if opt.get('stat'):
            who, stats = opt['stat']
            effect = 'EFFECT_STAT_CHANGE'
            effs = [['.moveEffect = STAT_CHANGE_EFFECT_%s' % ('PLUS' if who == 'self' else 'MINUS')] +
                    ['.%s = %d' % kv for kv in stats.items()]]
            if who == 'self':
                target = 'TARGET_USER'
        elif opt.get('inflict'):
            effect = 'EFFECT_NON_VOLATILE_STATUS'
            extra.append('        .argument = { .nonVolatileStatus = MOVE_EFFECT_%s },' % opt['inflict'])
            effs = [['.moveEffect = MOVE_EFFECT_%s' % opt['inflict']]]
        elif opt.get('heal'):
            effect = 'EFFECT_RESTORE_HP'
            target = 'TARGET_USER'
            extra.append('        .healingMove = TRUE,')
            effs = [['.moveEffect = MOVE_EFFECT_RESTORE_HP', '.argument.maxHpFraction = %d' % opt['heal']]]
        else:
            raise ValueError(m['const'])
        if target == 'TARGET_USER':
            extra += ['        .ignoresProtect = TRUE,', '        .mirrorMoveBanned = TRUE,',
                      '        .snatchAffected = TRUE,']
        else:
            extra.append('        .magicCoatAffected = TRUE,')
    else:
        eff = opt.get('eff')
        if opt.get('recoil'):
            effect = 'EFFECT_RECOIL'
            extra.append('        .argument = { .recoilPercentage = %d },' % opt['recoil'])
        elif isinstance(eff, tuple):
            kind, arg = eff
            if kind == 'status':
                effect = 'EFFECT_DOUBLE_POWER_ON_ARG_STATUS'
                extra.append('        .argument = { .status = %s },' % arg)
            elif kind == 'se':
                effect = 'EFFECT_SUPER_EFFECTIVE_ON_ARG'
                extra.append('        .argument = { .type = TYPE_%s },' % arg)
            elif kind == 'dual':
                effect = 'EFFECT_TWO_TYPED_MOVE'
                extra.append('        .argument = { .type = TYPE_%s },' % arg)
            else:
                raise ValueError(eff)
        elif eff:
            effect = EFF[eff]
            if eff == 'smack':
                extra.append('        .damagesAirborne = TRUE,')
        else:
            effect = 'EFFECT_HIT'
        if opt.get('crit') == 'always':
            extra.append('        .alwaysCriticalHit = TRUE,')
        elif opt.get('crit'):
            extra.append('        .criticalHitStage = %d,' % opt['crit'])
        if opt.get('strikes'):
            extra.append('        .strikeCount = %d,' % opt['strikes'])
        if opt.get('multi'):
            extra.append('        .multiHit = TRUE,')
        if opt.get('drain'):
            extra.append('        .healingMove = B_HEAL_BLOCKING >= GEN_6,')
    category = {'P': 'PHYSICAL', 'S': 'SPECIAL', 'X': 'STATUS'}[cat]
    lines = head(m) + [
        '        .effect = %s,' % effect,
        '        .power = %d,' % m['power'],
        '        .type = TYPE_%s,' % m['type'],
        '        .accuracy = %d,' % m['acc'],
        '        .pp = %d,' % m['pp'],
        '        .target = %s,' % target,
        '        .priority = %d,' % opt.get('prio', 0),
        '        .category = DAMAGE_CATEGORY_%s,' % category] + extra + flag_lines(m)
    lines += [l + ',' for l in tail(m)]
    return '\n'.join(lines) + '\n' + effect_block(effs) + '    },\n\n'


entries = ''.join(entry(m) for m in MOVES)
anchor = '    [MOVE_BREAKNECK_BLITZ] =\n'
assert info.count(anchor) == 1
info = info.replace(anchor, entries + anchor)

# ------------------------------------------------------------------ learnsets
def type_macros(text):
    out = {}
    for mm in re.finditer(r'#define (\w+)\s+\{\s*(TYPE_\w+)\s*,\s*(TYPE_\w+)\s*\}', text):
        out.setdefault(mm.group(1), (mm.group(2), mm.group(3)))
    return out


learnset_types = {}
for path in sorted(glob.glob('src/data/pokemon/species_info/gen_*_families.h')):
    text = open(path, encoding='utf-8').read()
    macros = type_macros(text)
    for blk in re.split(r'\n    \[SPECIES_', text)[1:]:
        tm = re.search(r'\.types = ([^\n]+),\n', blk)
        lm = re.search(r'\.levelUpLearnset = (s\w+LevelUpLearnset)', blk)
        if not tm or not lm:
            continue
        expr = tm.group(1).strip()
        ts = set(re.findall(r'TYPE_(\w+)', expr)) or set(t[5:] for t in macros.get(expr, ()))
        learnset_types.setdefault(lm.group(1), set()).update(ts)


def level_for(m):
    opt = m['opt']
    if opt.get('lvl'):
        return opt['lvl']
    if opt.get('prio', 0) > 0:
        return 12
    eff = m['power'] * (opt.get('strikes') or (3 if opt.get('multi') else 1))
    if opt.get('eff') in ('hp',):
        eff = 100
    return max(6, min(60, int(round((eff - 40) * 0.6 + 10))))


MAX_TYPE, MAX_SOUND_OWN, MAX_SOUND_OTHER = 3, 16, 2
ACTIVE = 'gen_9.h'
per_move = Counter()
per_set = Counter()
changed = {}
OLD_LINE = re.compile(r'^[ \t]*LEVEL_UP_MOVE\(\s*\d+\s*,\s*(%s)\),\n' % '|'.join(old_consts), re.M)


def insert(arr, lvl, c):
    line = '    LEVEL_UP_MOVE(%2d, %s),' % (lvl, c)
    rows = arr.split('\n')
    depth = 0
    for k, r in enumerate(rows):
        s = r.strip()
        if s.startswith('#if'):
            depth += 1
        elif s.startswith('#endif'):
            depth -= 1
        mm = re.match(r'LEVEL_UP_MOVE\(\s*(\d+)', s)
        if mm and depth == 0 and int(mm.group(1)) > lvl:
            rows.insert(k, line)
            return '\n'.join(rows)
    return arr + line + '\n'


for path in sorted(glob.glob('src/data/pokemon/level_up_learnsets/gen_*.h')):
    text = open(path, encoding='utf-8').read()
    text0 = text
    text = OLD_LINE.sub('', text)
    parts = re.split(r'(static const struct LevelUpMove (s\w+LevelUpLearnset)\[\] = \{\n)', text)
    out = parts[0]
    for i in range(1, len(parts), 3):
        hd, name, body = parts[i], parts[i + 1], parts[i + 2]
        end = body.index('LEVEL_UP_END')
        arr, rest = body[:end], body[end:]
        learned = set(re.findall(r'MOVE_\w+', arr))
        ts = learnset_types.get(name, set())
        own, sound = [], []
        # a fixed per-learnset rotation spreads the moves over the learnsets (no randomness)
        h = sum(ord(ch) * (k + 1) for k, ch in enumerate(name))
        for order, m in enumerate(MOVES):
            if 'MOVE_' + m['const'] in learned:
                continue
            hits = [k for k, th in enumerate(m['theme']) if 'MOVE_' + th in learned]
            if m['type'] == 'SOUND':
                spin = (order * 37 + h) % 997
                if 'SOUND' in ts:
                    sound.append((spin, 0, order, m))
                elif hits:
                    sound.append((hits[0], spin, order, m))
            elif m['type'] in ts and hits:
                own.append((hits[0], order, m))
        chosen = [x[-1] for x in sorted(own)[:MAX_TYPE]]
        chosen += [x[-1] for x in sorted(sound)[:MAX_SOUND_OWN if 'SOUND' in ts else MAX_SOUND_OTHER]]
        for m in chosen:
            arr = insert(arr, level_for(m), 'MOVE_' + m['const'])
            if path.endswith(ACTIVE):
                per_move[m['const']] += 1
                per_set[name] += 1
        out += hd + arr + rest
    if out != text0:
        changed[path] = out

print('learnsets changed:', len(per_set), ' new level-up entries:', sum(per_move.values()))
print('most new moves in one learnset:', per_set.most_common(5))
print('not learned by level-up:', [m['const'] for m in MOVES if per_move[m['const']] == 0])
if DRY:
    for m in MOVES:
        print('  %-18s %-8s %d' % (m['const'], m['type'], per_move[m['const']]))
    sys.exit(0)

# ------------------------------------------------------------------ German texts
names = open(NAMES_PY, encoding='utf-8').read()
names = re.sub(r'\n# add_new_moves\.py\nHAND_NAMES\.update\(\{\n.*?\n\}\)\n', '\n', names, flags=re.S)
names += ('\n# rework_new_moves.py\nHAND_NAMES.update({\n' +
          ''.join("    'MOVE_%s': '%s',\n" % (m['const'], m['de']) for m in MOVES) + '})\n')
descs = open(DESCS_PY, encoding='utf-8').read()
descs = re.sub(r'\n# add_new_moves\.py\nREWORKED_MOVES_DE\.update\(\{\n.*?\n\}\)\n', '\n', descs, flags=re.S)
descs += ('\n# rework_new_moves.py\nREWORKED_MOVES_DE.update({\n' +
          ''.join("    'MOVE_%s': '%s',\n" % (m['const'], m['desc_de'].replace("'", "\\'")) for m in MOVES) + '})\n')
assert 'add_new_moves.py' not in names and 'add_new_moves.py' not in descs

open(MOVES_H, 'w', encoding='utf-8').write(moves_h)
open(INFO, 'w', encoding='utf-8').write(info)
open(NAMES_PY, 'w', encoding='utf-8').write(names)
open(DESCS_PY, 'w', encoding='utf-8').write(descs)
for path, text in changed.items():
    open(path, 'w', encoding='utf-8').write(text)
print('replaced 80 moves by', len(MOVES))
