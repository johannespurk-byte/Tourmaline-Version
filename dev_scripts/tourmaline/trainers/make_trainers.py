#!/usr/bin/env python3
"""Tourmaline: works over the teams of ALL trainers in trainers.party and trainers_tourmaline.party.
     python3 dev_scripts/tourmaline/trainers/make_trainers.py --force
   Normal trainers: one team for all three modes, POKeMON that fit to their class, always four moves.
   Important trainers (is_boss): three teams. NORMAL: four moves; HARD: all IVs 31, four moves, the best ability;
   EXTREME: tournament sets with the best item, all IVs 31 and full EVs.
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
for _d in (pools.CLASS, pools.BOSS):
    for _k in _d:
        _d[_k] = ' '.join(real(p) for p in _d[_k].split())

FILES = ['src/data/trainers.party', 'src/data/trainers_tourmaline.party']
ORIGINAL = os.path.join(HERE, 'original.json')
STAT = ('HP', 'Atk', 'Def', 'SpA', 'SpD', 'Spe')
BOSS_CLASS = {'Leader', 'Elite Four', 'Champion', 'Rival', 'Aqua Admin', 'Magma Admin', 'Magma Leader', 'Aqua Leader', 'Salon Maiden', 'Dome Ace', 'Palace Maven', 'Arena Tycoon', 'Factory Head', 'Pike Queen',
              'Pyramid King', 'Licht Admin', 'Licht Leader', 'Eternity Admin', 'Eternity Leader', 'Grove Warden', 'Pkmn Trainer 1'}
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
used = collections.Counter()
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
            return v
        p = min(pool, key=value)
        pool = [q for q in pool if line(q) != line(p)]
        out.append(p)
        types.update(SPECIES[evolve(p, level, base)]['types'])
    wishes[base] = out
    return out


GYM_TYPE = {'ROCK': ['RustboroCity_Gym'], 'FIGHTING': ['DewfordTown_Gym'], 'ELECTRIC': ['MauvilleCity_Gym'], 'FIRE': ['LavaridgeTown_Gym'], 'NORMAL': ['PetalburgCity_Gym'], 'FLYING': ['FortreeCity_Gym'],
            'PSYCHIC': ['MossdeepCity_Gym'], 'WATER': ['SootopolisCity_Gym'], 'BUG': ['Mossgrove_Gym']}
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
    out += ['Level: %d' % m['level'], 'IVs: ' + ' / '.join('%d %s' % (m['iv'], s) for s in STAT)]
    if m.get('evs'):
        out.append('EVs: ' + ' / '.join('%d %s' % (v, s) for v, s in zip(m['evs'], STAT) if v))
    if m.get('ball'):
        out.append('Ball: ' + m['ball'])
    if m.get('shiny'):
        out.append('Shiny: ' + m['shiny'])
    out.append(m['nature'] + ' Nature')
    return '\n'.join(out + ['- ' + nice(x, 'MOVE') for x in m['moves']])


def write(name, head, mons):
    return '=== TRAINER_%s ===\n%s\n\n%s' % (name, '\n'.join(head), ''.join(write_mon(m) + '\n\n' for m in mons))


def equip(species, levels, mode, iv, doubles, given={}, items='none'):
    """complete POKeMON for a team"""
    out, taken, used_items = [], set(), set()
    for i, (n, l) in enumerate(zip(species, levels)):
        g = given.get(n, {})
        a = g.get('ability') if g.get('ability') in SPECIES[n]['abilities'] and RATING.get(g['ability'], 3) > 1 else ability(n, doubles)
        own = [x for x in g.get('moves', []) if x in MOVES and (g['keep'] == 'all' or x not in ('EXPLOSION', 'SELF_DESTRUCT', 'TRICK_ROOM', 'BATON_PASS', 'REST', 'DOUBLE_TEAM', 'MEMENTO', 'SLEEP_TALK', 'HYPER_BEAM'))] if g.get('keep') else []
        if g.get('keep') != 'all':
            learns = {x for k in lineage(n) for x in [y for _, y in SPECIES[k]['level']] + SPECIES[k]['teach'] + SPECIES[k]['egg']}
            own = [x for x in own if x in learns]
        m = dict(species=n, level=l, iv=iv)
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
            if l < 8:                             # the very first battle
                m['item'] = 'ORAN_BERRY'
            used_items.add(m['item'])
        else:
            moves = select(n, l, mode, a, taken, own, doubles)
            m['nature'] = own and g.get('nature') or nature(n, moves, a)
            last = i == len(species) - 1
            if items == 'hard':
                w = g.get('item') or ('SITRUS_BERRY' if last else boost(n, moves, a) or 'ORAN_BERRY')
                m['item'] = next(x for x in (w, boost(n, moves, a), 'LUM_BERRY', 'ORAN_BERRY', 'LEFTOVERS', None) if x not in used_items)
                used_items.add(m['item'])
            elif items == 'ace' and last:
                m['item'] = g.get('item') or ('SITRUS_BERRY' if l >= 20 else 'ORAN_BERRY')
        if SLEEP & set(moves):
            taken.add('sleep')
        m['ability'], m['moves'] = a, moves
        for k in ('nick', 'gender', 'ball', 'shiny'):
            if g.get(k):
                m[k] = g[k]
        out.append(m)
    return out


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
        old = {b[0] for b in data[f][1]}
        for i, b in enumerate(now[f][1]):
            if b[0] not in old:
                k = max([j for j, o in enumerate(data[f][1]) if o[0] == now[f][1][i - 1][0]], default=len(data[f][1]) - 1)
                data[f][1].insert(k + 1, list(b))
                data[f][1][k][3] = now[f][1][i - 1][3]
    json.dump(data, open(ORIGINAL, 'w'), indent=0)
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
        open(path, 'w').write(''.join(out).rstrip('\n') + '\n')
    print(dict(count))


def normal(name, base, cls, head, mons, double):
    top = max(m['level'] for m in mons)
    own = sorted(mons, key=lambda m: m['level'])
    if not name.startswith('ISLE_'):                 # on the isle the people talk about their POKeMON: all of them stay
        own = unique(own)
    own = [m for m in own if enough(evolve(m['species'], top, base), top)]
    team = [evolve(m['species'], m['level'] if m['level'] > top - 6 else top - 1, base) for m in own]
    n = max(size(top, cls), len(team), 2)
    if name.startswith('ISLE_'):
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
    iv = (8 if top < 10 else 12 if top < 20 else 16 if top < 30 else 20) + 4 * good
    head = [l if not l.startswith('AI:') else 'AI: ' + ('Smart Trainer' if good or 'Smart' in l else 'Check Bad Move / Try To Faint' if top < 10 else 'Basic Trainer') for l in head]
    info = {}
    for m in own:
        info[evolve(m['species'], top, base)] = dict(nick=m['nick'], ball=m['ball'], shiny=m['shiny'])
    return head, equip(team, levels, 'Normal', iv, double, info, 'ace' if top >= 25 or good else 'none')


def boss(name, base, cls, head, modes, double):
    """the three teams of an important trainer"""
    head = [('AI: Smart Trainer' + ''.join(' / ' + x for x in l[4:].split(' / ') if x in ('Force Setup First Turn', 'Double Battle', 'Risky')) if l.startswith('AI:') else l) for l in head if not l.startswith('Difficulty')]
    if not any(l.startswith('AI:') for l in head):
        head.append('AI: Smart Trainer')
    keep = name.startswith(KEEP)
    top = max(m['level'] for m in modes['Normal'])
    written = 'Hard' in modes
    first = top < 8                                  # the battles in the laboratory: one against one in every mode
    prev = None
    for mode in ('Normal', 'Hard', 'Extreme'):
        src = modes.get(mode)
        info = {}
        if src:
            l = [m['level'] for m in src]
            own = unique(src) if not keep else src
            team = [evolve(m['species'], m['level'], base) if not (written or keep or name.startswith('ISLE')) else m['species'] for m in own]
            order = {m: i for i, m in enumerate(team)}
            team = [m for i, m in enumerate(team) if line(m) not in {line(x) for x in team[i + 1:]}]
            info = {t: dict(moves=m['moves'], item=m['item'], keep='all' if keep else 'good' if mode != 'Normal' else '', ability=m['ability'], nature=m['nature'], nick=m['nick'], gender=m['gender'], ball=m['ball'], shiny=m['shiny']) for t, m in zip([evolve(m['species'], m['level'], base) if not (written or keep or name.startswith('ISLE')) else m['species'] for m in own], own)}
            hi = max(l)
            n = len(src)
        else:
            hi = min(top + dict(Hard=1, Extreme=2)[mode], 100)
            team = [evolve(m, hi, base) for m in prev]
            n = len(prev) + (0 if first else 1)
            info = {evolve(m['species'], hi, base): dict(item=m['item'] if (m['item'] or '').endswith('ITE') else None, keep='', nick=m['nick'], gender=m['gender'], ball=m['ball'], shiny=m['shiny']) for m in modes['Normal']}
        if mode == 'Extreme' and not first:
            n = max(n, 4 if hi < 15 else 5 if hi < 25 else 6)
        n = min(n, 6)
        team = team_boss(base, cls, team, hi, n, base)
        prev = team
        k = len(team)
        levels = sorted(l)[-k:] if src and len(src) == k else [hi if i == k - 1 else max(hi - 1 - (i < k - 3 and hi > 30 and mode == 'Normal'), 2) for i in range(k)]
        iv = dict(Normal=6 if top < 8 else 12 if top < 14 else 20, Hard=31, Extreme=31)[mode]
        h = head + ([] if mode == 'Normal' else ['Difficulty: ' + mode])
        yield mode, equip(team, levels, mode, iv, double, info, 'ace' if mode == 'Normal' and top >= 14 else 'hard' if mode == 'Hard' and not first else 'none'), h


if __name__ == '__main__':
    main()
