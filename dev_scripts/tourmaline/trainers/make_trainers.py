#!/usr/bin/env python3
"""Tourmaline: works over the teams of ALL trainers in trainers.party and trainers_tourmaline.party.
     python3 dev_scripts/tourmaline/trainers/make_trainers.py --force
   Everybody: four moves, all IVs 31, a fitting ability.
   Normal trainers: one team for all three modes, POKeMON that fit to their class.
   Important trainers (is_boss): three teams.
     NORMAL   four POKeMON before the first GYM, five after it, six from the second GYM LEADER on
     HARD     always six (but not in the laboratory) with full EVs and an item; from the third GYM on one that Mega Evolves
     EXTREME  the same with better POKeMON, tournament sets and one level more; Mega Evolution from the first GYM LEADER on
     The strongest one gets raised stats when it enters the battle ("Stat Boosts:"), from NORMAL to EXTREME more of them.
   POKeMON that only become strong with a status ("GUTS", "POISON HEAL" ...) start with it ("Pre Status:").
   Teams that are chosen by hand, the Mega Evolutions and which POKeMON come first: own.py. Lists for the classes: pools.py.
   What the teams were before stands in original.json; the script always starts from there. It OVERWRITES both files:
   whoever has changed teams by hand must not run it again (therefore --force)."""
import collections
import json
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from teams import *
import pools
from own import NEW, GONE, MEGA, COOL, DULL
for _d in (pools.CLASS, pools.BOSS):
    for _k in _d:
        _d[_k] = ' '.join(real(p) for p in _d[_k].split())

FILES = ['src/data/trainers.party', 'src/data/trainers_tourmaline.party']
ORIGINAL = os.path.join(HERE, 'original.json')
STAT = ('HP', 'Atk', 'Def', 'SpA', 'SpD', 'Spe')
BOSS_CLASS = {'Leader', 'Elite Four', 'Champion', 'Rival', 'Aqua Admin', 'Magma Admin', 'Magma Leader', 'Aqua Leader', 'Salon Maiden', 'Dome Ace', 'Palace Maven', 'Arena Tycoon', 'Factory Head', 'Pike Queen',
              'Pyramid King', 'Licht Admin', 'Licht Leader', 'Eternity Admin', 'Eternity Leader', 'Grove Warden', 'Pkmn Trainer 1'}
STONES = {i for s in SPECIES.values() for _, i in s['mega']}
PRE_STATUS = dict(GUTS='Burn', FLARE_BOOST='Burn', POISON_HEAL='Toxic', TOXIC_BOOST='Toxic', QUICK_FEET='Paralysis', MARVEL_SCALE='Burn')
KEEP = ('ISLE_SERICA', 'ISLE_SILVAN')       # their moves were written by hand and only get completed
NEVER = set('MAGIKARP DITTO WOBBUFFET WYNAUT UNOWN SMEARGLE BELDUM METAPOD KAKUNA SILCOON CASCOON SHEDINJA ABRA COSMOG FEEBAS_ BURMY KRICKETOT_'.split())
ISLE_SIZE = 3


def const(name):
    name = name.replace('é', 'e').replace('♀', '_F').replace('♂', '_M').replace("'", '').replace('’', '').replace('.', ' ').replace(':', ' ')
    return re.sub(r'[^A-Z0-9]+', '_', name.upper().replace('SPECIES_', '')).strip('_')


def nice(c, prefix):
    """GOOD_ROD -> Good Rod; names that the tool would not read back stay constants"""
    return ' '.join(w.capitalize() for w in c.split('_')) if re.match(r'[A-Z]', c) else prefix + '_' + c


def split(path):
    """[(text before the block, name, header lines, mons)] of a party file, plus what follows"""
    t = open(path).read()
    parts = re.split(r'(?m)^=== TRAINER_(\w+) ===\n', t)
    out = []
    for i in range(1, len(parts), 2):
        body, tail = parts[i + 1], ''
        m = re.search(r'(?m)^/\*', body)
        if m:
            body, tail = body[:m.start()], body[m.start():]
        head, *mons = [x for x in body.strip().split('\n\n') if x.strip()]
        out.append((parts[i], head.splitlines(), [parse(m) for m in mons], tail))
    return parts[0], out


def parse(text):
    l = text.strip().splitlines()
    first, _, item = l[0].partition('@')
    m = re.match(r'(.*?) \((.+)\)(?: \([MF]\))?\s*$', first.strip())
    name = first.strip()
    gender = re.search(r'\(([MF])\)\s*$', name)
    name = re.sub(r'\s*\([MF]\)\s*$', '', name)
    m = re.match(r'(.*?)\s*\((.+)\)$', name)
    nick, sp = (m.group(1), m.group(2)) if m else (None, name)
    f = dict(x.split(': ', 1) for x in l[1:] if ': ' in x)
    return dict(species=real(const(sp)), ability=const(f['Ability']) if 'Ability' in f else None, nature=(re.search(r'(\w+) Nature', text) or [0, None])[1], nick=nick, gender=gender and gender.group(1), item=const(item) if item.strip() else None, level=int(f.get('Level', 100)), moves=[const(x[2:]) for x in l if x.startswith('- ')],
                ball=f.get('Ball'), shiny=f.get('Shiny'), iv=[int(x.split()[0]) for x in f.get('IVs', '').split(' / ') if x], evs=[int(x.split()[0]) for x in f.get('EVs', '').split(' / ') if x])


def is_boss(name, head):
    return field(head, 'Class') in BOSS_CLASS and name != 'NONE'


def field(head, key, default=''):
    return next((l.split(': ', 1)[1] for l in head if l.startswith(key + ': ')), default)


def enough(n, level):
    """POKeMON that cannot even learn four moves are not used"""
    return n not in NEVER and len(select(n, level, 'Normal', ability(n))) == 4


def bst(n):
    return sum(SPECIES[n]['stats'])


def limit(level):
    return 335 if level < 10 else 390 if level < 16 else 440 if level < 22 else 490 if level < 30 else 520 if level < 38 else 545


def size(level, cls):
    n = 2 if level < 16 else 3 if level < 33 else 4
    if cls in ('Cooltrainer', 'Cooltrainer 2', 'Expert', 'Dragon Tamer', 'Pkmn Ranger'):
        n += level >= 20
    if cls.startswith('Team '):
        n = 2 if level < 25 else 3
    return n


# ------------------------------------------------------------------ who else is in the team
# how often each line was used by the trainers of HOENN; they are gone, but the teams of ETERNIA were chosen with these numbers and shall stay
used = collections.Counter(json.load(open(os.path.join(HERE, 'used_before.json'))))
MAPS = collections.defaultdict(list)
import glob
for f in glob.glob('data/maps/*/scripts.inc'):
    for n in set(re.findall(r'\bTRAINER_([A-Z0-9_]+)\b', open(f).read())):
        MAPS[n].append(os.path.basename(os.path.dirname(f)))
maps = collections.defaultdict(collections.Counter)
wishes = {}


def fillers(base, cls, name, level, core):
    """an order of lines for this trainer: fitting to the class, varied in type, rare on this map"""
    if base in wishes:
        return wishes[base]
    pool = [p for p in pools.CLASS.get(cls, pools.CLASS['Cooltrainer']).split() if p in SPECIES and line(p) not in core and enough(evolve(p, level, base), level)]
    gym = [t for t in GYM_TYPE if any(g in m for m in MAPS[name] for g in GYM_TYPE[t])]
    if gym:                                        # in a GYM everybody uses its type
        pool = [n for n in SPECIES if n not in PRE and line(n) not in core and n not in NEVER and gym[0] in SPECIES[evolve(n, max(level, 16), base)]['types'] and plain(n)] or pool
    out, types = [], collections.Counter(t for c in core for t in SPECIES[c]['types'])
    while pool and len(out) < 6:
        def value(p):
            e = evolve(p, level, base)
            v = sum(types[t] for t in SPECIES[e]['types']) * (0 if gym else 1.2) + sum(maps[m][line(p)] for m in MAPS[name]) * 2.5 + used[line(p)] * .12
            v += max(0, bst(e) - limit(level)) * .1 + max(0, .72 * limit(level) - bst(e)) * .03 + pick(base + p, 100) * .015
            if p.endswith('_ETERNIA'):
                v += .3
            v += 3 if line(p) in DULL else -.6 if line(p) in COOL else .6
            return v
        p = min(pool, key=value)
        pool = [q for q in pool if line(q) != line(p)]
        out.append(p)
        types.update(SPECIES[evolve(p, level, base)]['types'])
    wishes[base] = out
    return out


GYM_TYPE = {'BUG': ['Mossgrove_Gym']}
RARE = {'isMythical', 'isRestrictedLegendary', 'isSubLegendary', 'isParadox', 'isUltraBeast', 'isMegaEvolution', 'isPrimalReversion', 'isTeraForm', 'isTotem', 'isUltraBurst'}
STARTERS = set('BULBASAUR CHARMANDER SQUIRTLE CHIKORITA CYNDAQUIL TOTODILE TREECKO TORCHIC MUDKIP TURTWIG CHIMCHAR PIPLUP SNIVY TEPIG OSHAWOTT CHESPIN FENNEKIN FROAKIE ROWLET LITTEN POPPLIO GROOKEY SCORBUNNY SOBBLE SPRIGATITO FUECOCO QUAXLY FERNAWN KINDLUP GILLKIN'.split())


def plain(n):
    """no legend, no odd form"""
    return not RARE & set(SPECIES[n]['flags']) and line(n) not in STARTERS and '_' not in n.replace('_ETERNIA', '').replace('MR_MIME', '').replace('MIME_JR', '').replace('NIDORAN_', '') and n != 'EGG'


def team_boss(base, cls, mons, level, n, seed):
    """fills a team of an important trainer up to n: first from the list of the trainer, else strong POKeMON of the types the team already has"""
    have = {line(m) for m in mons}
    pool = next((v.split() for k, v in pools.BOSS.items() if base.startswith(k)), None)
    if pool is None:
        kinds = collections.Counter(t for m in mons for t in SPECIES[m]['types'])
        top = kinds.most_common(1)[0]
        theme = {top[0]} if top[1] >= max(2, len(mons) - 1) else set(kinds)
        lo, hi = (470, 600) if level >= 40 else (380, 500) if level >= 24 else (290, 420)
        pool = sorted((s for s in SPECIES if plain(s) and theme & set(SPECIES[s]['types']) and lo <= bst(s) <= hi and (not SPECIES[s]['evo'] or level < 36) and evolve(line(s), level, base) == s and SETS.get(s)), key=lambda s: pick(base + s, 10007))
        pool = pool[:40]
    out = list(mons)
    while len(out) < n:
        cand = [p for p in pool if p in SPECIES and line(p) not in have and line(p) not in NEVER | {'SHEDINJA'}]
        if not cand:
            break
        def weak(p):
            e = evolve(p, level, seed)
            return sum(1 for t in TYPES if t not in ('NONE', 'MYSTERY', 'STELLAR') and effect(t, SPECIES[e]['types']) > 1 and sum(effect(t, SPECIES[o]['types']) > 1 for o in out) >= 2)
        p = min(cand[:6], key=lambda p: (weak(p) + cand.index(p) * .8))
        have.add(line(p))
        out.insert(max(len(out) - 1, 0), evolve(p, level, seed))
    return out


def unique(mons):
    """every line only once, the last (strongest) one stays"""
    out, seen = [], set()
    for m in reversed(mons):
        if line(m['species']) not in seen:
            seen.add(line(m['species']))
            out.insert(0, m)
    return out


# ------------------------------------------------------------------ writing
def write_mon(m):
    name = nice(m['species'], 'SPECIES')
    if m.get('nick'):
        name = '%s (%s)' % (m['nick'], name)
    if m.get('gender'):
        name += ' (%s)' % m['gender']
    if m.get('item'):
        name += ' @ ' + nice(m['item'], 'ITEM')
    out = [name]
    if m.get('ability'):
        out.append('Ability: ' + nice(m['ability'], 'ABILITY'))
    out += ['Level: %d' % m['level'], 'IVs: ' + ' / '.join('31 ' + s for s in STAT)]
    if m.get('evs'):
        out.append('EVs: ' + ' / '.join('%d %s' % (v, s) for v, s in zip(m['evs'], STAT) if v))
    if m.get('ball'):
        out.append('Ball: ' + m['ball'])
    if m.get('shiny'):
        out.append('Shiny: ' + m['shiny'])
    if m.get('status'):
        out.append('Pre Status: ' + m['status'])
    if m.get('boosts'):
        out.append('Stat Boosts: ' + ' / '.join('+%d %s' % (v, k) for k, v in m['boosts']))
        if m.get('once'):
            out.append('Boost Once: Yes')
    out.append(m['nature'] + ' Nature')
    return '\n'.join(out + ['- ' + nice(x, 'MOVE') for x in m['moves']])


def write(name, head, mons):
    return '=== TRAINER_%s ===\n%s\n\n%s' % (name, '\n'.join(head), ''.join(write_mon(m) + '\n\n' for m in mons))


def equip(species, levels, mode, doubles, given={}, items='none', mega=None, status=False):
    """complete POKeMON for a team. mega: this one Mega Evolves; status: some may start with a status"""
    out, taken, used_items = [], set(), set()
    for i, (n, l) in enumerate(zip(species, levels)):
        g = given.get(n, {})
        a = g.get('ability') if g.get('ability') in SPECIES[n]['abilities'] and RATING.get(g['ability'], 3) > 1 else ability(n, doubles)
        own = [x for x in g.get('moves', []) if x in MOVES and (g['keep'] == 'all' or x not in ('EXPLOSION', 'SELF_DESTRUCT', 'TRICK_ROOM', 'BATON_PASS', 'REST', 'DOUBLE_TEAM', 'MEMENTO', 'SLEEP_TALK', 'HYPER_BEAM'))] if g.get('keep') else []
        if g.get('keep') != 'all':
            learns = {x for k in lineage(n) for x in [y for _, y in SPECIES[k]['level']] + SPECIES[k]['teach'] + SPECIES[k]['egg']}
            own = [x for x in own if x in learns]
        m = dict(species=n, level=l)
        if g.get('item') in STONES:
            g = dict(g, item=None)
        if mode == 'Extreme':
            t = None if len(own) >= 3 else tournament(n, l)
            if t:
                a, moves = t[0]['ability'], [x for x in t[1] if not (x in SLEEP and 'sleep' in taken)]
                moves = select(n, l, mode, a, taken, moves)
                m['nature'] = t[0]['nature'] if moves[:3] == t[1][:3] else nature(n, moves, a)
                m['evs'] = list(t[0]['evs']) if sum(t[0]['evs']) >= 500 and m['nature'] == t[0]['nature'] else evs(n, moves, a)
                wish = t[0]['item']
            else:
                moves = select(n, l, mode, a, taken, own)
                m['nature'], m['evs'], wish = own and g.get('nature') or nature(n, moves, a), evs(n, moves, a), None
            m['item'] = best_item(n, moves, a, used_items, wish, l, g.get('item'))
        else:
            moves = select(n, l, mode, a, taken, own, doubles)
            m['nature'] = own and g.get('nature') or nature(n, moves, a)
            last = i == len(species) - 1
            if mode == 'Hard':
                m['evs'] = evs(n, moves, a)
                m['item'] = best_item(n, moves, a, used_items, None, l, g.get('item'))
            elif items == 'ace' and last:
                m['item'] = g.get('item') or ('SITRUS_BERRY' if l >= 20 else 'ORAN_BERRY')
        if mode != 'Normal' and l < 8:            # the very first battle
            m['item'] = 'ORAN_BERRY'
        if n == mega:
            m['item'] = stone(n, moves, a)
        if status and l >= 14 and a in PRE_STATUS and m.get('item') not in STONES:
            m['status'] = PRE_STATUS[a]
            if m.get('item') in ('FLAME_ORB', 'TOXIC_ORB'):
                m['item'] = next(x for x in ('LIFE_ORB', 'LEFTOVERS', 'EXPERT_BELT', 'LUM_BERRY', 'SITRUS_BERRY') if x not in used_items and x != 'LUM_BERRY')
        used_items.add(m.get('item'))
        if SLEEP & set(moves):
            taken.add('sleep')
        m['ability'], m['moves'] = a, moves
        for k in ('nick', 'gender', 'ball', 'shiny'):
            if g.get(k):
                m[k] = g[k]
        out.append(m)
    return out


def stone(n, moves, a):
    """the Mega Stone of this POKeMON that fits to its moves"""
    kind = role(n, moves, a)[0]
    return max(SPECIES[n]['mega'], key=lambda f: SPECIES[f[0]]['stats'][1 if kind == 'PHYSICAL' else 3] - 50 * f[0].endswith('_Z') if f[0] in SPECIES else 0)[1]


def raised(m, mode, first):
    """"Stat Boosts:" for the strongest POKeMON of an important trainer"""
    n, moves = m['species'], m['moves']
    hit = 'Atk' if role(n, moves, m['ability'])[0] == 'PHYSICAL' else 'SpA'
    _, _, d, _, sd, sp = SPECIES[n]['stats']
    guard = 'Def' if d <= sd else 'SpD'
    if first:
        return
    m['boosts'] = dict(Normal=[(guard, 1)], Hard=[(hit, 1), (guard, 1)], Extreme=[(hit, 1), ('Def', 1), ('SpD', 1), ('Spe', 1)])[mode]
    m['once'] = mode != 'Extreme'


def set_head(head, key, value):
    out = [l for l in head if not l.startswith(key + ':')]
    return out + ['%s: %s' % (key, value)]


def main():
    if '--force' not in sys.argv:
        sys.exit(__doc__)
    data = {f: split(f) for f in FILES}
    if not os.path.exists(ORIGINAL):
        json.dump({f: [d[0], [list(b) for b in d[1]]] for f, d in data.items()}, open(ORIGINAL, 'w'), indent=0)
    now, data = data, json.load(open(ORIGINAL))
    for f in FILES:                                  # trainers that were written later: their first teams are kept as well
        old = {b[0] for b in data[f][1]} | set(NEW) | set(GONE)
        for i, b in enumerate(now[f][1]):
            if b[0] not in old:
                k = max([j for j, o in enumerate(data[f][1]) if o[0] == now[f][1][i - 1][0]], default=len(data[f][1]) - 1)
                data[f][1].insert(k + 1, list(b))
                data[f][1][k][3] = now[f][1][i - 1][3]
    json.dump(data, open(ORIGINAL, 'w'), indent=0)
    by_hand(data)
    count = collections.Counter()
    for path in FILES:
        intro, blocks = data[path]
        given = collections.defaultdict(dict)
        for name, head, mons, tail in blocks:
            given[name][field(head, 'Difficulty', 'Normal')] = mons
        out, done = [intro], set()
        for name, head, mons, tail in blocks:
            if name in done or not mons:
                if name not in done:
                    out.append('=== TRAINER_%s ===\n%s\n\n' % (name, '\n'.join(head)))
                if tail:
                    out.append(tail)
                continue
            done.add(name)
            cls = field(head, 'Class')
            base = name if 'GRUNT' in name else re.sub(r'_\d+$', '', name)
            double = field(head, 'Double Battle') == 'Yes' or field(head, 'Battle Type') == 'Doubles'
            if is_boss(name, head):
                for mode, team, h in boss(name, base, cls, head, given[name], double):
                    out.append(write(name, h, team)); count[mode] += 1
            else:
                out.append(write(name, *normal(name, base, cls, head, mons, double))); count['trainer'] += 1
            if tail:
                out.append(tail)
        text = ''.join(out).rstrip('\n') + '\n'
        open(path, 'w').write(text if blocks[-1][2] else text + '\n') # a TRAINER without POKéMON needs an empty line at the end
    print(dict(count))


def by_hand(data):
    """puts the trainers of own.py into the list and takes out those that are gone"""
    blocks = data[FILES[1]][1]
    for name, (head, mons, top) in NEW.items():
        mons = [m.partition('@') for m in mons.split()]
        mons = [dict(species=real(m), item=i or None, ability=None, nature=None, nick=None, gender=None, level=top if k == len(mons) - 1 else top - 1, moves=[], ball=None, shiny=None, iv=[], evs=[]) for k, (m, _, i) in enumerate(mons)]
        at = [i for i, b in enumerate(blocks) if b[0] == name]
        where = at[0] if at else 1 + max(i for i, b in enumerate(blocks) if b[0].startswith('ISLE_CORVIN' if 'CORVIN' in name else 'ISLE_' if name.startswith('ISLE') else ('ISLE_', 'PALMERA_')))
        tail = ''.join(blocks[i][3] for i in at)
        if not at:                                   # the comment behind the last one stays behind the new one
            tail, blocks[where - 1][3] = blocks[where - 1][3], ''
        blocks[:] = [b for b in blocks if b[0] != name]
        blocks.insert(where, [name, list(head), mons, tail])
    for i in range(len(blocks) - 1, -1, -1):
        if blocks[i][0] in GONE:
            if blocks[i][3]:
                blocks[i - 1][3] += blocks[i][3]
            del blocks[i]


def normal(name, base, cls, head, mons, double):
    top = max(m['level'] for m in mons)
    own = sorted(mons, key=lambda m: m['level'])
    isle = name.startswith(('ISLE_', 'PALMERA_'))
    if not isle:                                     # on the isle the people talk about their POKeMON: all of them stay
        own = unique(own)
        mine = {line(p) for p in pools.CLASS.get(cls, '').split() if p in SPECIES}
        fits = [m for m in own if line(m['species']) not in DULL and (line(m['species']) in mine or not mine)]
        own = fits[-2:] or own[-1:]                  # the best two of their old team, the others come from the lists
    own = [m for m in own if enough(evolve(m['species'], top, base), top)]
    team = [evolve(m['species'], m['level'] if m['level'] > top - 6 else top - 1, base) for m in own]
    n = max(size(top, cls), len(team), 2)
    if isle:
        n = max(len(team), 2 if top < 13 else 3)
    team = [m for i, m in enumerate(team) if m not in team[i + 1:]]
    fill = fillers(base, cls, name, top, {line(m) for m in team})
    for p in fill:
        e = evolve(p, top, base)
        if len(team) < min(n, 6) and line(e) not in {line(x) for x in team}:
            team.insert(max(len(team) - 1, 0), e)
    team.sort(key=lambda m: 0 if not own or m != evolve(own[-1]['species'], top, base) else 1)
    for m in team:
        used[line(m)] += 1
        for k in MAPS[name]:
            maps[k][line(m)] += 1
    levels = [top if i == len(team) - 1 else max(top - 1 - (i == 0 and len(team) > 3), 2) for i in range(len(team))]
    good = cls in ('Cooltrainer', 'Cooltrainer 2', 'Expert', 'Dragon Tamer', 'Winstrate')
    head = [l if not l.startswith('AI:') else 'AI: ' + ('Smart Trainer' if good or 'Smart' in l else 'Check Bad Move / Try To Faint' if top < 10 else 'Basic Trainer') for l in head]
    info = {}
    for m in own:
        info[evolve(m['species'], top, base)] = dict(nick=m['nick'], ball=m['ball'], shiny=m['shiny'])
    return head, equip(team, levels, 'Normal', double, info, 'ace' if top >= 25 or good else 'none', status=good)


def boss(name, base, cls, head, modes, double):
    """the three teams of an important trainer"""
    head = [('AI: Smart Trainer' + ''.join(' / ' + x for x in l[4:].split(' / ') if x in ('Force Setup First Turn', 'Double Battle', 'Risky')) if l.startswith('AI:') else l) for l in head if not l.startswith('Difficulty')]
    if not any(l.startswith('AI:') for l in head):
        head.append('AI: Smart Trainer')
    keep = name.startswith(KEEP)
    top = max(m['level'] for m in modes['Normal'])
    raw = 'Hard' in modes or keep or name.startswith('ISLE_') and name not in NEW   # their species were chosen for this level
    first = top < 8                                  # the battles in the laboratory: one against one in every mode
    prev = None
    for mode in ('Normal', 'Hard', 'Extreme'):
        src = modes.get(mode)
        info = {}
        if src:
            l = [m['level'] for m in src]
            own = unique(src) if not keep else src
            team = [evolve(m['species'], m['level'], base) if not raw else m['species'] for m in own]
            order = {m: i for i, m in enumerate(team)}
            team = [m for i, m in enumerate(team) if line(m) not in {line(x) for x in team[i + 1:]}]
            info = {t: dict(moves=m['moves'], item=m['item'], keep='all' if keep else 'good' if mode != 'Normal' else '', ability=m['ability'], nature=m['nature'], nick=m['nick'], gender=m['gender'], ball=m['ball'], shiny=m['shiny']) for t, m in zip([evolve(m['species'], m['level'], base) if not raw else m['species'] for m in own], own)}
            hi = max(l)
            n = len(src)
        else:
            hi = min(top + dict(Hard=1, Extreme=2)[mode], 100)
            team = [evolve(m, hi, base) for m in prev]
            n = len(prev) + (0 if first else 1)
            info = {evolve(m['species'], hi, base): dict(item=m['item'] if (m['item'] or '').endswith('ITE') else None, keep='', nick=m['nick'], gender=m['gender'], ball=m['ball'], shiny=m['shiny']) for m in modes['Normal']}
        n = 1 if first else 6 if mode != 'Normal' else count_normal(name, top)
        if len(team) > n:                            # the strongest ones stay
            team = team[-n:]
        better = hi + (4 if mode == 'Extreme' and not first and not keep else 0)
        team = [evolve(m, better, base) if not keep else m for m in team]
        info = {**{evolve(k, better, base) if not keep else k: v for k, v in info.items()}, **info}
        team = team_boss(base, cls, team, better, n, base)
        mega = None
        if mode == 'Hard' and third_gym(name, top) or mode == 'Extreme' and first_gym(name, top):
            team, mega = with_mega(name, team, better)
        prev = team
        k = len(team)
        levels = sorted(l)[-k:] if src and len(src) == k else [hi if i == k - 1 else max(hi - 1 - (i < k - 3 and hi > 30 and mode == 'Normal'), 2) for i in range(k)]
        h = [l for l in head if not l.startswith('Text ')] + ['Difficulty: ' + mode] if mode != 'Normal' else head
        out = equip(team, levels, mode, double, info, 'ace' if mode == 'Normal' and top >= 14 else 'none', mega, True)
        raised(out[-1], mode, first or mode == 'Normal' and top < 14)
        yield mode, out, h


def count_normal(name, top):
    """how many POKeMON an important trainer has in NORMAL"""
    if name.startswith('ISLE_'):
        return 5 if first_gym(name, top) else 4
    return 4 if top < 14 else 6


def first_gym(name, top):
    """from the first GYM LEADER on: SERICA and everybody after her"""
    return top >= (17 if name.startswith('ISLE_') else 14)


def third_gym(name, top):
    """from the third GYM on (BRAWLY); the isle comes before it"""
    return top >= 19 and not name.startswith('ISLE_')


def with_mega(name, team, level):
    """a team in which exactly one POKeMON can Mega Evolve: the one of own.py, else one of the team, else one of its types"""
    can = lambda n: SPECIES[n]['mega'] and '_MEGA' not in n
    wish = next((MEGA[k] for k in sorted(MEGA, key=len, reverse=True) if name.startswith(k)), None)
    if wish in team:
        return team, wish
    mine = [n for n in team if can(n)]
    if mine and not wish:
        return team, mine[-1]
    reach = lambda n: evolve(line(n), level, n) == n or n in [t for k, p, t in SPECIES[PRE.get(n, n)]['evo'] if k != 'EVO_LEVEL'] or n not in PRE
    if wish and not reach(wish):
        if mine:
            return team, mine[-1]
        wish = None
    if not wish:
        kinds = collections.Counter(t for m in team for t in SPECIES[m]['types'])
        pool = [n for n in SPECIES if can(n) and plain(n) and reach(n) and line(n) not in {line(m) for m in team}]
        wish = max(pool, key=lambda n: (sum(min(kinds[t], 3) for t in SPECIES[n]['types']) / len(SPECIES[n]['types']), pick(name + n, 1000)))
    same = [i for i, m in enumerate(team) if line(m) == line(wish)]
    i = same[0] if same else min(range(len(team) - 1), key=lambda i: bst(team[i])) if len(team) > 1 else 0
    team = team[:i] + team[i + 1:]
    team.insert(len(team) - 1, wish)
    return team, wish


if __name__ == '__main__':
    main()
