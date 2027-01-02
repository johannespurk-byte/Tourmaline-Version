#!/usr/bin/env python3
"""Tourmaline: fourth pass over every Pokemon (data in rebalance4_data.py). Run once from the repository root.

 - 16 new moves (Frost Wisp, priority moves ...); senseless moves leave every learnset
 - frostbite instead of freezing
 - 22 new abilities, a second effect for dull official ones, clear sets for whole lines,
   new abilities nobody has any more are deleted
 - types, base stats (every fully evolved Pokemon reaches MIN_FINAL), no Mega slower than its base
 - evolutions: plain levels instead of hidden counters, regional forms at night
 - level-up, egg and TM learnsets, TM01-TM100
"""
import collections, glob, json, os, re, sys
sys.path.insert(0, 'dev_scripts/tourmaline')
import rebalance4_data as D
from species_lib import Data, LEVELUP, NEW_LISTS

if 'ABILITY_FLOWER_CROWN' in open('include/constants/abilities.h').read():
    sys.exit('already done')
log = collections.defaultdict(list)


def rd(p):
    return open(p, encoding='utf-8').read()


def wr(p, s):
    open(p, 'w', encoding='utf-8').write(s)


def cstr(s):
    return s.replace('"', '\\"')


# ================================================================ moves
src = rd('dev_scripts/tourmaline/rework_new_moves.py')
info = rd('src/data/moves_info.h')
MOVES = D.NEW
exec(src[src.index('CONTEST = {'):src.index("entries = ''.join(")])
anims = set(re.findall(r'^gBattleAnimMove_(\w+)::', rd('data/battle_anim_scripts.s'), re.M))
for m in MOVES:
    assert m['anim'] in anims, m['anim']
    assert '[MOVE_%s]' % m['const'] not in info, m['const']
    assert '"%s"' % m['en'] not in info, m['en']
    assert '"%s"' % m['de'] not in rd('src/tourmaline_names_de.c'), m['de']
anchor = '    [MOVE_BREAKNECK_BLITZ] =\n'
info = info.replace(anchor, ''.join(entry(m) for m in MOVES) + anchor)
known_moves = set(re.findall(r'\[MOVE_(\w+)\] =', info))
BAD = [b for b in D.BAD_MOVES if b in known_moves]
print('unknown bad moves:', set(D.BAD_MOVES) - known_moves)
for b in BAD:
    mm = re.search(r'    \[MOVE_%s\] =\n    \{\n.*?\n    \},\n' % b, info, re.S)
    if '.metronomeBanned' not in mm.group(0):
        new = mm.group(0).replace('        .contestEffect', '        .metronomeBanned = TRUE,\n        .contestEffect', 1)
        assert new != mm.group(0), b
        info = info.replace(mm.group(0), new)
wr('src/data/moves_info.h', info)
p = 'include/constants/moves.h'
s = rd(p)
s = s.replace('    MOVES_COUNT_TOURMALINE,\n', ''.join('    MOVE_%s,\n' % m['const'] for m in MOVES) + '    MOVES_COUNT_TOURMALINE,\n', 1)
wr(p, s)
BADS = {'MOVE_' + b for b in BAD}
p = 'include/config/battle.h'
s = rd(p)
s, n = re.subn(r'(#define B_USE_FROSTBITE\s+)FALSE', r'\1TRUE ', s)
assert n == 1
wr(p, s)

# ================================================================ types, stats
d = Data(new=True)
LEGEND = ('isLegendary', 'isMythical', 'isRestrictedLegendary', 'isSubLegendary')
SKIP_FORMS = ('_GMAX', '_TOTEM', '_PRIMAL', '_ETERNAMAX', '_BATTLE_BOND', '_ASH', '_STARTER', '_CAP', '_TERA', '_RAID')
for name, t in D.TYPES.items():
    sp = d.species.get(name)
    if not sp:
        print('no species', name)
        continue
    new = ['TYPE_' + x for x in t.split()]
    if sp.types != new:
        log['types'].append((name, '/'.join(dict.fromkeys(x[5:] for x in sp.types)), t.replace(' ', '/')))
        sp.set_types(new)
is_mega = lambda n, sp: sp.flag('isMegaEvolution') or '_MEGA' in n
order = lambda v: [v[0], v[1], v[2], v[5], v[3], v[4]]      # HP Atk Def SpA SpD Spe -> file order
for name, v in D.STATS4.items():
    sp = d.species.get(name)
    if not sp:
        print('no species', name)
        continue
    new = order([int(x) for x in v.split()])
    if sp.stats != new:
        log['stats'].append((name, sp.stats, new))
        sp.set_stats(new)
SLOW_MEGA = {'CAMERUPT', 'ABOMASNOW', 'SABLEYE', 'CRABOMINABLE', 'AUDINO', 'SLOWBRO', 'AGGRON', 'STEELIX', 'AMPHAROS', 'GOLURK'}
for name, sp in d.species.items():
    st = sp.stats
    if None in st or any(x in name for x in SKIP_FORMS) or name in D.STAT_SKIP or name.startswith(('UNOWN', 'CASTFORM')):
        continue
    if is_mega(name, sp):
        base = re.sub(r'_MEGA.*', '', name)
        b = d.species.get(base) or d.species.get(base + '_NORMAL') or d.species.get(base + '_ALTERED')
        if b and None not in b.stats and st[3] < b.stats[3] and base not in SLOW_MEGA:
            new = list(st)
            need = b.stats[3] + 2 - st[3]
            new[3] += need
            lo = 4 if st[1] >= st[4] else 1          # the attack it does not use pays first
            for i in (lo, 2, 5, 2, 5):
                floor = b.stats[i] if i != lo else max(20, b.stats[i] - 15)
                take = max(0, min(need, new[i] - floor))
                new[i] -= take
                need -= take
            log['stats'].append((name, st, new))
            sp.set_stats(new)
        continue
    evos = [t for _, _, t in sp.evolutions if t in d.species]
    if evos or sp.special or sum(st) >= D.MIN_FINAL:
        continue
    new, left = list(st), D.MIN_FINAL - sum(st)
    att = 1 if st[1] >= st[4] else 4
    rank = [att, 3] if st[3] >= 60 else [att, 0]
    rank += [i for i in (0, 2, 5, 3) if i not in rank][:2]
    while left > 0:
        for i, share in zip(rank, (4, 3, 2, 2)):
            add = min(left, share, max(0, 130 - new[i]))
            new[i] += add
            left -= add
        if all(new[i] >= 130 for i in rank):
            break
    log['stats'].append((name, st, new))
    sp.set_stats(new)

# ================================================================ evolutions
done_evo = set()
for name, sp in d.species.items():
    span = sp.evo_text()
    if not span:
        continue
    i, j = span
    old = sp.text[i:j]
    txt = re.sub(r'\{IF_NOT_REGION, REGION_\w+\}', '{IF_NOT_TIME, TIME_NIGHT}', old)
    txt = re.sub(r'\{IF_REGION, REGION_\w+\}', '{IF_TIME, TIME_NIGHT}', txt)
    # split into single evolutions
    if txt == old and not any(k[0] == name for k in list(D.EVO_NEW) + list(D.EVO_LEVELS)):
        continue
    txt = re.sub(r'\n\s*#(if|endif)[^\n]*', '', txt)   # every form is in the game
    body = txt[txt.index('(') + 1:-1]
    parts, depth, cur = [], 0, ''
    for c in body:
        if c in '{(':
            depth += 1
        if c in '})':
            depth -= 1
        if c == ',' and depth == 0:
            parts.append(cur.strip())
            cur = ''
        else:
            cur += c
    if cur.strip():
        parts.append(cur.strip())
    out, seen = [], set()
    for q in parts:
        mm = re.match(r'\{(EVO_\w+),\s*([^,]+),\s*SPECIES_(\w+)', q)
        if not mm:
            out.append(q)
            continue
        t = mm.group(3)
        key = (name, t)
        if key in D.EVO_NEW:
            if key in done_evo:
                continue
            kind_, val, cond = D.EVO_NEW[key]
            q = '{%s, %s, SPECIES_%s%s}' % (kind_, val, t, ', CONDITIONS(%s)' % cond if cond else '')
            done_evo.add(key)
        elif key in D.EVO_LEVELS and mm.group(1) == 'EVO_LEVEL':
            q = re.sub(r'(\{EVO_LEVEL,\s*)\d+', r'\g<1>%d' % D.EVO_LEVELS[key], q, count=1)
            done_evo.add(key)
        out.append(q)
    for key, (kind_, val, cond) in D.EVO_NEW.items():
        if key[0] == name and key not in done_evo:
            out.append('{%s, %s, SPECIES_%s%s}' % (kind_, val, key[1], ', CONDITIONS(%s)' % cond if cond else ''))
            done_evo.add(key)
    if out != parts or txt != old:
        new = '.evolutions = EVOLUTION(' + ',\n                                '.join(out) + ')'
        log['evos'].append((name, re.sub(r'\s+', ' ', old), re.sub(r'\s+', ' ', new)))
        sp.text = sp.text[:i] + new + sp.text[j:]
print('evolutions not found:', (set(D.EVO_NEW) | set(D.EVO_LEVELS)) - done_evo)

# ================================================================ abilities
have = set(re.findall(r'\[ABILITY_(\w+)\] =', rd('src/data/abilities.h'))) | set(D.NEW_ABILITIES)
for name, ab in D.ABIL.items():
    assert not set(ab) - have and len(ab) == 3, (name, set(ab) - have)
    if name not in d.species:
        print('no species', name)
        continue
    line, cur = [name], name
    while cur in d.prevo:
        cur = d.prevo[cur]
        if cur in D.ABIL or d.final(cur) != name or cur in ('WURMPLE', 'SILCOON', 'EEVEE'):
            break
        line.append(cur)
    for n in line:
        sp = d.species[n]
        new = ['ABILITY_' + a for a in ab]
        if sp.abilities != new:
            log['abilities'].append((n, [a[8:] for a in sp.abilities], ab))
            sp.set_abilities(new)

# ================================================================ learnsets
def final_stats(name, sp):
    f = d.species.get(d.final(name), sp)
    s_ = f.stats if None not in f.stats else sp.stats
    return [s_[0], s_[1], s_[2], s_[4], s_[5], s_[3]]


NEWM = {'MOVE_' + m['const']: m for m in MOVES}
for c, m in NEWM.items():
    d.moves[c] = dict(power=m['power'], acc=m['acc'], cat={'P': 'DAMAGE_CATEGORY_PHYSICAL', 'S': 'DAMAGE_CATEGORY_SPECIAL', 'X': 'DAMAGE_CATEGORY_STATUS'}[m['cat']],
                      type='TYPE_' + m['type'], effect='')
r3 = rd('dev_scripts/tourmaline/rebalance3.py')
ns = dict(d=d, re=re, collections=collections, hashlib=__import__('hashlib'), BADS=BADS)
exec(r3[r3.index('def h(s, n):'):r3.index('# ------------------------------------------------------------ helpers')], ns)
exec(r3[r3.index("NEW_MOVES = set('MOVE_'"):r3.index('# one representative')].replace(
    "def eligible(m, info):\n", "def eligible(m, info):\n    if m in BADS:\n        return False\n"), ns)
pick, offense, TIERS, h = ns['pick'], ns['offense'], ns['TIERS'], ns['h']
rep = {}
for name, sp in d.species.items():
    lst = sp.levelup
    if not lst or lst not in d.levelup or None in sp.stats or not sp.types or is_mega(name, sp) or any(x in name for x in SKIP_FORMS):
        continue
    if lst not in rep or len(name) < len(rep[lst]):
        rep[lst] = name
PLAIN = {'MAGIKARP', 'DITTO', 'UNOWN', 'SMEARGLE', 'WOBBUFFET', 'WYNAUT', 'CATERPIE', 'METAPOD', 'WEEDLE', 'KAKUNA', 'WURMPLE', 'SILCOON',
         'CASCOON', 'SCATTERBUG', 'SPEWPA', 'COSMOG', 'COSMOEM', 'KRICKETOT', 'BURMY', 'BELDUM', 'FEEBAS', 'ABRA', 'TYNAMO', 'COMBEE', 'BLIPBUG', 'APPLIN', 'MELTAN'}
count = collections.Counter()
changed = {}
for lst, entries0 in d.levelup.items():
    name = rep.get(lst)
    sp = d.species.get(name) if name else None
    types = [t[5:] for t in dict.fromkeys(sp.types)] if sp else ['NORMAL']
    st = final_stats(name, sp) if sp else [70] * 6
    cat = 'DAMAGE_CATEGORY_PHYSICAL' if st[1] >= st[3] else 'DAMAGE_CATEGORY_SPECIAL'
    entries = list(entries0)
    known = {m for _, m in entries if m not in BADS}
    out = []
    for lv, m in entries:
        if m not in BADS:
            out.append((lv, m))
            continue
        new = None
        if d.moves[m]['power'] and name:
            tier = 'weak' if lv < 18 else 'mid' if lv < 38 else 'strong'
            new = pick(d.moves[m]['type'], cat, tier, name + m, known) or pick('TYPE_' + types[0], cat, tier, name + m, known)
        elif lv >= 8 or lv <= 1:
            for t in types:
                for u in D.UTILITY[t].split():
                    if 'MOVE_' + u not in known:
                        new = 'MOVE_' + u
                        break
                if new:
                    break
        count['removed'] += 1
        if new and (lv > 1 or len(out) < 2):
            known.add(new)
            out.append((lv, new))
    if name and name not in PLAIN:
        for mv, (t, ok, lv, nth) in D.SPREAD.items():
            c = 'MOVE_' + mv
            if t in types and ok(st) and c not in known and (nth == 1 or h(d.final(name) + mv, nth) == 0):
                out.append((lv, c))
                known.add(c)
                count[mv] += 1
        for ti, t in enumerate(types):
            for tier, need_by, at in (('weak', 14, (4, 10)), ('mid', 32, (21, 26)), ('strong', 50, (40, 45))):
                if any(lv <= need_by and d.moves.get(m, {}).get('type') == 'TYPE_' + t and d.moves[m]['power'] >= TIERS[tier][0] for lv, m in out):
                    continue
                m = pick('TYPE_' + t, cat, tier, d.final(name), known)
                if m:
                    out.append((at[min(ti, 1)], m))
                    known.add(m)
                    count['stab'] += 1
    out.sort(key=lambda e: e[0])
    if not out:
        out = [(1, 'MOVE_TACKLE')]
    if out != entries0:
        changed[lst] = out
print(dict(count), 'longest list', max(len(v) for v in {**d.levelup, **changed}.values()))
texts = {}
for lst, entries in changed.items():
    path = d.list_file[lst]
    s = texts.setdefault(path, rd(path))
    m = re.search(r'(static const struct LevelUpMove %s\[\] = \{\n)(.*?)(\n\s*LEVEL_UP_END\n\};)' % lst, s, re.S)
    texts[path] = s[:m.start(2)] + '\n'.join('    LEVEL_UP_MOVE(%2d, %s),' % e for e in entries) + s[m.start(3):]
for path, s in texts.items():
    wr(path, s)

# TMs
tmset = {'MOVE_' + t for t in D.TMS}


def tm_moves(name, sp):
    st = final_stats(name, sp)
    fin = d.species.get(d.final(name), sp)
    want = list(D.TM_ALL)
    for t in dict.fromkeys((sp.types or []) + (fin.types or [])):
        if t not in (sp.types or []) and len(sp.evolutions) > 1:
            continue
        for x in D.TM_TYPE[t[5:]].split():
            x, _, c = x.partition(':')
            if c == 'P' and st[1] < st[3] - 10 or c == 'S' and st[3] < st[1] - 10:
                continue
            want.append(x)
    if not sp.evolutions and sum(st) >= 450:
        want += ['HYPER_BEAM', 'GIGA_IMPACT']
    return {'MOVE_' + w for w in want}


LEARN = 'src/data/pokemon/all_learnables.json'
learn = json.load(open(LEARN, encoding='utf-8'))
for name in learn:
    sp = d.species.get(name)
    cur = set(learn[name]) - BADS
    if sp and sp.types and None not in sp.stats and name not in PLAIN:
        cur |= tm_moves(name, sp)
    learn[name] = sorted(cur)
wr(LEARN, json.dumps(learn, indent=2) + '\n')
p = 'src/data/pokemon/special_movesets.json'
s = json.load(open(p))
s['universalMoves'] = D.UNIVERSAL
s['extraTutors'] = [m for m in s['extraTutors'] if m not in BADS]
wr(p, json.dumps(s, indent=2) + '\n')
new_teach = {}
for name, sp in d.species.items():
    if '/tourmaline_' in sp.path and sp.teachable and not is_mega(name, sp):
        new_teach[sp.teachable] = (d.teach[sp.teachable] - BADS - {'MOVE_UNAVAILABLE'}) | tm_moves(name, sp)
for path in NEW_LISTS:
    s = rd(path)
    for lst, ms in new_teach.items():
        s = re.sub(r'(static const u16 %s\[\] = \{\n).*?(    MOVE_UNAVAILABLE)' % lst,
                   lambda m: m.group(1) + ''.join('    %s,\n' % x for x in sorted(ms)) + m.group(2), s, flags=re.S)
    wr(path, s)
# every other list that names a removed move (egg moves, hand-made lists)
egg = rd('src/data/pokemon/egg_moves.h')
egg, n = re.subn(r'^ *(%s),\n' % '|'.join(sorted(BADS)), '', egg, flags=re.M)
print('egg moves removed', n)
wr('src/data/pokemon/egg_moves.h', egg)
for path in NEW_LISTS:
    s = rd(path)
    s = re.sub(r'(static const u16 \w+Egg\w*\[\] = \{\n)(.*?)(\};)', lambda m: m.group(1) + re.sub(r'^ *(%s),\n' % '|'.join(sorted(BADS)), '', m.group(2), flags=re.M) + m.group(3), s, flags=re.S)
    wr(path, s)
d.levelup_text = rd(LEVELUP)
d.save()

p = 'include/constants/tms_hms.h'
s = rd(p)
i, j = s.index('#define FOREACH_TM(F)'), s.index('#define FOREACH_HM(F)')
s = s[:i] + '#define FOREACH_TM(F) \\\n' + ' \\\n'.join('    F(%s)' % t for t in D.TMS) + '\n\n' + s[j:]
wr(p, s)
p = 'src/data/items.h'
s = rd(p)
desc = {}
for m in re.finditer(r'\[MOVE_(\w+)\] =\n    \{\n(.*?)\n    \},\n', info, re.S):
    f = re.search(r'\.description = COMPOUND_STRING\(((?:\s*"(?:[^"\\]|\\.)*")+)\s*\)', m.group(2))
    if not f:    # text with a macro or an #if inside
        f = re.search(r'\.description = COMPOUND_STRING\((.*?)(?=\n\s*\.\w+\s*=)', m.group(2), re.S)
    desc[m.group(1)] = ' '.join(re.findall(r'"((?:[^"\\]|\\.)*)"', f.group(1))).replace('\\n', ' ') if f else ''
desc.update(SNOWSCAPE='Summons snow for five turns. It ups the Defense of Ice types.', TAUNT='The foe can use only attack moves for a few turns.',
            HYPER_BEAM='Powerful, but leaves the user immobile the next turn.', GIGA_IMPACT='Powerful, but leaves the user immobile the next turn.',
            KNOCK_OFF='Deals more damage to a foe with an item and removes it.', AURORA_VEIL='Weakens all attacks, but only usable in snow.')
from desc_common import text_width


def wrap(t, width, lines, fonts):
    for f in fonts:
        out, cur = [], ''
        for w in t.split():
            n_ = (cur + ' ' + w).strip()
            if text_width(n_.replace('\\', ''), f) > width:
                out.append(cur)
                n_ = w
            cur = n_
        out.append(cur)
        if len(out) <= lines:
            return {'normal': '', 'narrow': '{FONT_NARROW}', 'narrower': '{FONT_NARROWER}'}[f] + '\\n'.join(out)
    print('too long:', t)
    return None


def tm_price(t, power):
    return (6000 if t in ('SWORDS_DANCE', 'NASTY_PLOT', 'DRAGON_DANCE', 'CALM_MIND', 'BULK_UP') else 8000 if power >= 110 else
            5000 if power >= 85 else 3500 if power >= 75 else 2000)


old_tm = re.findall(r'    \[ITEM_TM(?!_CASE)_?\w+\] =\n    \{\n.*?\n    \},\n\n', s, re.S)
assert len(old_tm) == 100, len(old_tm)
i = s.index(old_tm[0])
j = s.index(old_tm[-1]) + len(old_tm[-1])
block = ''
for k, t in enumerate(D.TMS, 1):
    assert desc[t], t
    w = wrap(re.sub(r'\s+', ' ', desc[t]), 109, 3, ('normal', 'narrow', 'narrower')) or '?????'
    body = '\n'.join('            "%s%s"' % (l, '\\n' if x < w.count('\\n') else '') for x, l in enumerate(w.split('\\n')))
    price = tm_price(t, d.moves['MOVE_' + t]['power'])
    block += '''    [ITEM_TM_%s] =
    {
        .name = ITEM_NAME("TM%02d"),
        .price = %d,
        .description = COMPOUND_STRING(
%s),
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    },

''' % (t, k, price, body)
s = s[:i] + block + s[j:]
wr(p, s)

# ================================================================ ability files
p = 'src/data/abilities.h'
ab = rd(p)
p2 = 'src/data/tourmaline_ability_effects.h'
fx = rd(p2)
rows = ''
entries = ''
for c, (en, de, den, dde, eff) in D.NEW_ABILITIES.items():
    assert '"%s"' % en not in ab, en
    entries += '''
    [ABILITY_%s] =
    {
        .name = _("%s"),
        .description = COMPOUND_STRING("%s"),
        .aiRating = 7,%s
    },
''' % (c, en, cstr(den), '\n        .breakable = TRUE,' if 'RESIST' in eff or 'IMMUNE' in eff else '')
    rows += '    [ABILITY_%s] = {%s},\n' % (c, ', '.join('{%s}' % e for e in eff.split('|')))
k = ab.rindex('\n};')
ab = ab[:k] + '\n' + entries.rstrip('\n') + ab[k:]
for c, (den, dde, eff) in D.UPGRADES.items():
    mm = re.search(r'    \[ABILITY_%s\] =\n    \{\n.*?\n    \},\n' % c, ab, re.S)
    b = re.sub(r'(\.description = COMPOUND_STRING\()\s*(?:"(?:[^"\\]|\\.)*"\s*)+\)', lambda m: m.group(1) + '"%s")' % cstr(den.replace('’', "'")), mm.group(0))
    b = re.sub(r'\.aiRating = (-?\d+)', lambda m: '.aiRating = %d' % max(5, int(m.group(1))), b)
    assert b != mm.group(0), c
    ab = ab.replace(mm.group(0), b)
    assert '[ABILITY_%s]' % c not in fx, c
    rows += '    [ABILITY_%s] = {%s},\n' % (c, ', '.join('{%s}' % e for e in eff.split('|')))
k = fx.rindex('};')
fx = fx[:k] + rows + fx[k:]
en_h = rd('include/constants/abilities.h')
en_h = en_h.replace('    ABILITIES_COUNT_GEN9,\n', ''.join('    ABILITY_%s,\n' % c for c in D.NEW_ABILITIES) + '    ABILITIES_COUNT_GEN9,\n', 1)

# new abilities without a Pokemon go
custom = re.findall(r'^    ABILITY_(\w+)', en_h[en_h.index('// Tourmaline: new abilities'):], re.M)
text = ''
for f in glob.glob('src/**/*.[ch]', recursive=True) + glob.glob('data/**/*.inc', recursive=True) + glob.glob('test/**/*.c', recursive=True) + glob.glob('src/data/*.party'):
    if os.path.basename(f) in ('abilities.h', 'tourmaline_ability_effects.h', 'tourmaline_names_de.c', 'tourmaline_descs_de.c') or 'species_info' in f and False:
        continue
    text += rd(f)
used = set(re.findall(r'ABILITY_(\w+)', text))
enname = dict(re.findall(r'\[ABILITY_(\w+)\] =\n    \{\n        \.name = _\("([^"]*)"\)', ab))
dead = [c for c in custom if c not in used and c not in D.KEEP_ABILITIES and 'Ability: %s\n' % enname.get(c) not in text]
print('deleted abilities:', len(dead), ' '.join(dead))
for c in dead:
    ab, n = re.subn(r'\n    \[ABILITY_%s\] =\n    \{\n.*?\n    \},\n' % c, '', ab, flags=re.S)
    assert n == 1, c
    fx = re.sub(r'    \[ABILITY_%s\] = [^\n]*\n' % c, '', fx)
    en_h = re.sub(r'    ABILITY_%s,[^\n]*\n' % c, '', en_h)
assert 'ABILITY_SPEARHEAD = 320' in en_h
wr(p, ab)
wr(p2, fx)
wr('include/constants/abilities.h', en_h)

# ================================================================ German texts
names = rd('src/tourmaline_names_de.c')
descs = rd('src/tourmaline_descs_de.c')
hand_a = rd('dev_scripts/tourmaline/german_hand_abilities.py')
hand_n = rd('dev_scripts/tourmaline/german_hand_names.py')
hand_m = rd('dev_scripts/tourmaline/german_move_descs.py')
FONTS = ('normal', 'narrow', 'narrower')


def put(text, array, const, value):
    """set [const] in a German table"""
    a = text.index('const u8 *const %s[' % array) if 'const u8 *const %s[' % array in text else text.index(array + '[')
    e = text.index('\n};', a)
    part = text[a:e]
    part = re.sub(r'\n    \[%s\] = COMPOUND_STRING\((?:\s*"(?:[^"\\]|\\.)*")+\),' % const, '', part)
    if value is not None:
        part += '\n    [%s] = COMPOUND_STRING("%s"),' % (const, value)
    return text[:a] + part + text[e:]


def hand(text, key, value):
    text = re.sub(r"^    '%s': .*\n" % key, '', text, flags=re.M)
    k = text.rindex('}')
    return text[:k] + "    '%s': %r,\n" % (key, value) + text[k:]


arrs = re.findall(r'const u8 \*const (\w+)\[', names)
NM = [a for a in arrs if 'Move' in a][0]
NA = [a for a in arrs if 'Abilit' in a][0]
for m in MOVES:
    assert len(m['de']) <= 16, m['de']
    names = put(names, NM, 'MOVE_' + m['const'], m['de'])
    w = wrap(m['desc_de'], 144, 2, FONTS)
    descs = put(descs, 'gTourmalineMoveDescsDe', 'MOVE_' + m['const'], w)
    hand_n = hand(hand_n, 'MOVE_' + m['const'], m['de'])
    hand_m = hand(hand_m, 'MOVE_' + m['const'], m['desc_de'])
for c, (en, de, den, dde, eff) in D.NEW_ABILITIES.items():
    assert len(de) <= 16
    names = put(names, NA, 'ABILITY_' + c, de)
    descs = put(descs, 'gTourmalineAbilityDescsDe', 'ABILITY_' + c, wrap(dde, 145, 1, FONTS))
    hand_n = hand(hand_n, 'ABILITY_' + c, de)
    hand_a = hand(hand_a, c, dde)
for c, (den, dde, eff) in D.UPGRADES.items():
    descs = put(descs, 'gTourmalineAbilityDescsDe', 'ABILITY_' + c, wrap(dde, 145, 1, FONTS))
    hand_a = hand(hand_a, c, dde)
for c in dead:
    names = put(names, NA, 'ABILITY_' + c, None)
    descs = put(descs, 'gTourmalineAbilityDescsDe', 'ABILITY_' + c, None)
mdesc = dict((a, ' '.join(re.findall(r'"((?:[^"\\]|\\.)*)"', b)).replace('\\n', ' ')) for a, b in
             re.findall(r'\[MOVE_(\w+)\] = COMPOUND_STRING\(((?:\s*"(?:[^"\\]|\\.)*")+)\)', descs))
for t in re.findall(r'\[(ITEM_TM(?!_CASE)\w+)\]', descs):
    descs = put(descs, 'gTourmalineItemDescsDe', t, None)
for t in D.TMS:
    g = re.sub(r'\{FONT\w+\}', '', re.sub(r'\s+', ' ', mdesc.get(t, '')))
    g = 'Lichtwand: fünf Runden weniger Spezial-Schaden.' if t == 'LIGHT_SCREEN' else g
    w = wrap(g, 109, 3, FONTS) if g else None
    if w:
        descs = put(descs, 'gTourmalineItemDescsDe', 'ITEM_TM_' + t, w)
    else:
        print('no German TM text', t)
wr('src/tourmaline_names_de.c', names)
wr('src/tourmaline_descs_de.c', descs)
wr('dev_scripts/tourmaline/german_hand_abilities.py', hand_a)
wr('dev_scripts/tourmaline/german_hand_names.py', hand_n)
wr('dev_scripts/tourmaline/german_move_descs.py', hand_m)

# ================================================================ bag size: 44 more TM slots, paid by unused Pokeblocks
p = 'include/constants/global.h'
s = rd(p)
s = s.replace('together 186, like in older saves', 'together 230 (186 in older saves)').replace('BAG_TMHM_COUNT = 64', 'BAG_TMHM_COUNT = 108').replace('#define POKEBLOCKS_COUNT 40', '#define POKEBLOCKS_COUNT 18 // 22 less: their space holds 44 more TMs (same save layout)')
wr(p, s)
p = 'src/trainer_hill.c'
s = rd(p)
for a, b in (('TORMENT', 'KNOCK_OFF'), ('SKILL_SWAP', 'PSYSHOCK'), ('ATTRACT', 'PLAY_ROUGH')):
    s = s.replace('ITEM_TM_' + a, 'ITEM_TM_' + b)
wr(p, s)
for k, v in log.items():
    print(k, len(v))
json.dump(log, open(sys.argv[1] if len(sys.argv) > 1 else '/tmp/rebalance4_log.json', 'w'), ensure_ascii=False, indent=0)
