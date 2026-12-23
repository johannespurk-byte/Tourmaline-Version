#!/usr/bin/env python3
"""Tourmaline: add the 80 new moves of new_moves_data.py.

- constants after the Gen 9 moves (include/constants/moves.h), entries in src/data/moves_info.h
- German names (german_hand_names.py) and descriptions (german_move_descs.py); run
  make_german_names.py and make_german_descs.py afterwards
- level-up learnsets: a Pokémon of the move's type that learns one of the move's theme moves by
  level-up learns the new move too, at a level that fits its power
Run from the repository root with --dry to only print what it would do. Refuses to run twice.
"""
import glob
import os
import re
import sys
from collections import Counter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from new_moves_data import NEW_MOVES  # noqa: E402

DRY = '--dry' in sys.argv
MOVES_H = 'include/constants/moves.h'
INFO = 'src/data/moves_info.h'
NAMES_PY = 'dev_scripts/tourmaline/german_hand_names.py'
DESCS_PY = 'dev_scripts/tourmaline/german_move_descs.py'
ANIMS = 'data/battle_anim_scripts.s'

moves_h = open(MOVES_H, encoding='utf-8').read()
info = open(INFO, encoding='utf-8').read()
if 'MOVES_COUNT_TOURMALINE' in moves_h:
    sys.exit('already added')

# ------------------------------------------------------------------ checks
assert len(NEW_MOVES) == 80, len(NEW_MOVES)
consts = [m[0] for m in NEW_MOVES]
assert len(set(consts)) == 80, [c for c, n in Counter(consts).items() if n > 1]
existing_en = {n.lower() for n in re.findall(r'\.name = COMPOUND_STRING\("([^"]*)"\)', info)}
de_file = open('src/tourmaline_names_de.c', encoding='utf-8').read()
existing_de = {n.lower() for n in re.findall(r'\[MOVE_\w+\] = COMPOUND_STRING\("([^"]*)"\)', de_file)}
anims = set(re.findall(r'^gBattleAnimMove_(\w+)::', open(ANIMS, encoding='utf-8').read(), re.M))
known_moves = set(re.findall(r'^\s*(MOVE_\w+)\s*[=,]', moves_h, re.M))
errors = []
types = Counter()
for (c, en, de, t, cat, power, acc, pp, opt, anim, desc, desc_de, theme) in NEW_MOVES:
    types[t] += 1
    if 'MOVE_' + c in known_moves:
        errors.append(f'{c}: constant exists')
    if en.lower() in existing_en:
        errors.append(f'{c}: English name {en} exists')
    if de.lower() in existing_de:
        errors.append(f'{c}: German name {de} exists')
    if len(en) > 16 or len(de) > 16:
        errors.append(f'{c}: name too long')
    if any(len(l) > 28 for l in desc):
        errors.append(f'{c}: English description too long {desc}')
    if anim not in anims:
        errors.append(f'{c}: no animation {anim}')
    for th in theme:
        if 'MOVE_' + th not in known_moves:
            errors.append(f'{c}: theme move {th} unknown')
if errors:
    sys.exit('\n'.join(errors))
print('types:', dict(types))

# ------------------------------------------------------------------ moves.h
old = ('    MOVES_COUNT_GEN9,\n\n    // Add any custom moves here, not further down!\n\n'
       '    MOVES_COUNT = MOVES_COUNT_GEN9,\n')
assert moves_h.count(old) == 1
new = ('    MOVES_COUNT_GEN9,\n\n    // Add any custom moves here, not further down!\n'
       '    // Tourmaline: new moves (dev_scripts/tourmaline/add_new_moves.py)\n'
       '    MOVE_%s = MOVES_COUNT_GEN9,\n' % consts[0] +
       ''.join('    MOVE_%s,\n' % c for c in consts[1:]) +
       '    MOVES_COUNT_TOURMALINE,\n\n    MOVES_COUNT = MOVES_COUNT_TOURMALINE,\n')
moves_h = moves_h.replace(old, new)

# ------------------------------------------------------------------ moves_info.h
CONTEST = {'NORMAL': 'CUTE', 'FIGHTING': 'TOUGH', 'FLYING': 'COOL', 'POISON': 'SMART', 'GROUND': 'TOUGH',
           'ROCK': 'TOUGH', 'BUG': 'SMART', 'GHOST': 'SMART', 'STEEL': 'COOL', 'FIRE': 'BEAUTY',
           'WATER': 'BEAUTY', 'GRASS': 'SMART', 'ELECTRIC': 'COOL', 'PSYCHIC': 'SMART', 'ICE': 'BEAUTY',
           'DRAGON': 'COOL', 'DARK': 'COOL', 'FAIRY': 'CUTE'}
FLAG = {'contact': 'makesContact', 'punch': 'punchingMove', 'bite': 'bitingMove', 'slice': 'slicingMove',
        'wind': 'windMove', 'pulse': 'pulseMove', 'ball': 'ballisticMove', 'sound': 'soundMove'}
STATUS = {'flinch': 'FLINCH', 'burn': 'BURN', 'para': 'PARALYSIS', 'poison': 'POISON', 'toxic': 'TOXIC',
          'conf': 'CONFUSION', 'sleep': 'SLEEP', 'frost': 'FREEZE_OR_FROSTBITE'}


def effects(opt):
    out = []
    for fx in opt.get('fx', []):
        kind = fx[0]
        if kind in STATUS:
            out.append(['.moveEffect = MOVE_EFFECT_%s' % STATUS[kind], '.chance = %d' % fx[1]])
        elif kind in ('drop', 'up'):
            e = ['.moveEffect = MOVE_EFFECT_STAT_%s' % ('MINUS' if kind == 'drop' else 'PLUS'), '.%s = 1' % fx[1]]
            if kind == 'up':
                e.append('.self = TRUE')
            if fx[2]:
                e.append('.chance = %d' % fx[2])
            out.append(e)
        elif kind == 'selfdrop':
            out.append(['.moveEffect = MOVE_EFFECT_STAT_MINUS'] + ['.%s = 1' % s for s in fx[1]] + ['.self = TRUE'])
        else:
            raise ValueError(fx)
    if opt.get('drain'):
        out.append(['.moveEffect = MOVE_EFFECT_ABSORB', '.argument.absorbPercentage = %d' % opt['drain']])
    if not out:
        return ''
    body = '\n        },\n        {\n'.join(''.join('            %s,\n' % f for f in e).rstrip('\n') for e in out)
    return '        .additionalEffects = ADDITIONAL_EFFECTS({\n%s\n        }),\n' % body


entries = ''
for (c, en, de, t, cat, power, acc, pp, opt, anim, desc, desc_de, theme) in NEW_MOVES:
    lines = ['    [MOVE_%s] =' % c, '    {',
             '        .name = COMPOUND_STRING("%s"),' % en,
             '        .description = COMPOUND_STRING(',
             '            "%s\\n"' % desc[0].replace('"', '\\"'),
             '            "%s"),' % desc[1].replace('"', '\\"'),
             '        .effect = %s,' % ('EFFECT_RECOIL' if opt.get('recoil') else 'EFFECT_HIT'),
             '        .power = %d,' % power,
             '        .type = TYPE_%s,' % t,
             '        .accuracy = %d,' % acc,
             '        .pp = %d,' % pp,
             '        .target = %s,' % ('TARGET_BOTH' if opt.get('both') else 'TARGET_SELECTED'),
             '        .priority = %d,' % opt.get('prio', 0),
             '        .category = DAMAGE_CATEGORY_%s,' % ('PHYSICAL' if cat == 'P' else 'SPECIAL')]
    if opt.get('recoil'):
        lines.append('        .argument = { .recoilPercentage = %d },' % opt['recoil'])
    if opt.get('crit') == 'always':
        lines.append('        .alwaysCriticalHit = TRUE,')
    elif opt.get('crit'):
        lines.append('        .criticalHitStage = %d,' % opt['crit'])
    if opt.get('strikes'):
        lines.append('        .strikeCount = %d,' % opt['strikes'])
    if opt.get('multi'):
        lines.append('        .multiHit = TRUE,')
    for f in opt.get('flags', ()):
        lines.append('        .%s = TRUE,' % FLAG[f])
    if opt.get('drain'):
        lines.append('        .healingMove = B_HEAL_BLOCKING >= GEN_6,')
    lines += ['        .contestEffect = CONTEST_EFFECT_HIGHLY_APPEALING,',
              '        .contestCategory = CONTEST_CATEGORY_%s,' % CONTEST[t],
              '        .contestComboStarterId = 0,',
              '        .contestComboMoves = {0},',
              '        .battleAnimScript = gBattleAnimMove_%s,' % anim]
    entries += '\n'.join(lines) + '\n' + effects(opt) + '    },\n\n'
anchor = '    [MOVE_BREAKNECK_BLITZ] =\n'
assert info.count(anchor) == 1
info = info.replace(anchor, entries + anchor)

# ------------------------------------------------------------------ learnsets
def type_macros(text):
    out = {}
    for m in re.finditer(r'#define (\w+)\s+\{\s*(TYPE_\w+)\s*,\s*(TYPE_\w+)\s*\}', text):
        out.setdefault(m.group(1), (m.group(2), m.group(3)))
    return out


learnset_types = {}   # learnset name -> set of types of the species that use it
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


def level_for(power, opt):
    if opt.get('prio'):
        return 15
    eff = power * (opt.get('strikes') or (3 if opt.get('multi') else 1))
    return max(8, min(60, int(round((eff - 40) * 0.6 + 10))))


MAX_PER_SET = 3
# every gen_N.h holds the same learnsets (as of that generation); all are changed, one is counted
ACTIVE = 'gen_9.h'
per_move = Counter()
per_set = Counter()
changed_files = {}
for path in sorted(glob.glob('src/data/pokemon/level_up_learnsets/gen_*.h')):
    text = open(path, encoding='utf-8').read()
    parts = re.split(r'(static const struct LevelUpMove (s\w+LevelUpLearnset)\[\] = \{\n)', text)
    out = parts[0]
    for i in range(1, len(parts), 3):
        head, name, body = parts[i], parts[i + 1], parts[i + 2]
        end = body.index('LEVEL_UP_END')
        arr, rest = body[:end], body[end:]
        learned = set(re.findall(r'MOVE_\w+', arr))
        ts = learnset_types.get(name, set())
        # candidates: moves of the learnset's types whose theme it learns; the best-matching
        # (earliest theme move) MAX_PER_SET of them are added
        cands = []
        for order, mv in enumerate(NEW_MOVES):
            (c, en, de, t, cat, power, acc, pp, opt, anim, desc, desc_de, theme) = mv
            if t not in ts or 'MOVE_' + c in learned:
                continue
            hits = [k for k, th in enumerate(theme) if 'MOVE_' + th in learned]
            if hits:
                cands.append((hits[0], order, mv))
        for _, _, mv in sorted(cands)[:MAX_PER_SET]:
            (c, en, de, t, cat, power, acc, pp, opt, anim, desc, desc_de, theme) = mv
            lvl = level_for(power, opt)
            line = '    LEVEL_UP_MOVE(%2d, MOVE_%s),\n' % (lvl, c)
            rows = arr.split('\n')
            # sorted position, only outside #if blocks
            pos, depth = None, 0
            for k, r in enumerate(rows):
                s = r.strip()
                if s.startswith('#if'):
                    depth += 1
                elif s.startswith('#endif'):
                    depth -= 1
                m = re.match(r'LEVEL_UP_MOVE\(\s*(\d+)', s)
                if m and depth == 0 and int(m.group(1)) > lvl:
                    pos = k
                    break
            if pos is None:
                arr = arr + line
            else:
                rows.insert(pos, line.rstrip('\n'))
                arr = '\n'.join(rows)
            learned.add('MOVE_' + c)
            if path.endswith(ACTIVE):
                per_move[c] += 1
                per_set[name] += 1
        out += head + arr + rest
    if out != text:
        changed_files[path] = out

print('learnsets changed:', len(per_set), ' new level-up entries:', sum(per_move.values()))
print('most new moves in one learnset:', per_set.most_common(5))
few = [(c, per_move[c]) for c in consts if per_move[c] < 4]
print('moves learned by fewer than 4 learnsets:', few)
if DRY:
    for c in consts:
        print('  %-16s %d' % (c, per_move[c]))
    sys.exit(0)

# ------------------------------------------------------------------ German texts
names = open(NAMES_PY, encoding='utf-8').read()
names += ('\n# add_new_moves.py\nHAND_NAMES.update({\n' +
          ''.join("    'MOVE_%s': '%s',\n" % (m[0], m[2]) for m in NEW_MOVES) + '})\n')
descs = open(DESCS_PY, encoding='utf-8').read()
descs += ('\n# add_new_moves.py\nREWORKED_MOVES_DE.update({\n' +
          ''.join("    'MOVE_%s': '%s',\n" % (m[0], m[11].replace("'", "\\'")) for m in NEW_MOVES) + '})\n')

open(MOVES_H, 'w', encoding='utf-8').write(moves_h)
open(INFO, 'w', encoding='utf-8').write(info)
open(NAMES_PY, 'w', encoding='utf-8').write(names)
open(DESCS_PY, 'w', encoding='utf-8').write(descs)
for path, text in changed_files.items():
    open(path, 'w', encoding='utf-8').write(text)
print('added', len(NEW_MOVES), 'moves')
