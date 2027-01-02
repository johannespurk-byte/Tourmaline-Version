#!/usr/bin/env python3
"""Tourmaline: writes src/data/trainers_tourmaline.party from the list of trainers in own.py.
     python3 dev_scripts/tourmaline/trainers/make_trainers.py --force
   own.py says who has which POKeMON; moves, abilities, natures, EVs and items are chosen here. The rules:
   Everybody: four moves, all IVs 31, a fitting ability.
   Normal trainers (normal() in own.py): three teams as well, but without raised stats, tactics and Mega Evolution.
     NORMAL   two or three POKeMON without EVs, but every move and ability is chosen by hand (MOVES in own.py)
     HARD     one more, one level higher, half of the EVs, the last one holds an item
     EXTREME  four or five, some of them evolved, two levels higher, all EVs, everybody holds an item, tournament moves, the best AI
   Important trainers (boss() in own.py): three teams.
     NORMAL   four POKeMON before the first GYM, five after it, six from the second GYM LEADER on; moves by hand, one or two items
     HARD     always six (but not in the laboratory) with full EVs and an item; from the third GYM on the signature Mega Evolves
     EXTREME  the same with better POKeMON, tournament sets and one level more; the signature Mega Evolves from the first GYM LEADER on
     The signature is the last POKeMON. It gets raised stats when it enters the battle ("Stat Boosts:"), from NORMAL to EXTREME more of them.
   POKeMON that only become strong with a status ("GUTS", "POISON HEAL" ...) start with it ("Pre Status:").
   It OVERWRITES the file: whoever has changed teams by hand must not run it again (therefore --force)."""
import collections
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from teams import *
from own import BATTLE, MOVES as BY_HAND, STORY

PARTY = 'src/data/trainers_tourmaline.party'
STAT = ('HP', 'Atk', 'Def', 'SpA', 'SpD', 'Spe')
BOSS_CLASS = {'Leader', 'Elite Four', 'Champion', 'Rival', 'Licht Admin', 'Licht Leader', 'Eternity Admin', 'Eternity Leader', 'Grove Warden', 'Totem Keeper', 'Bath Master'}
STONES = {i for s in SPECIES.values() for _, i in s['mega']}
PRE_STATUS = dict(GUTS='Burn', FLARE_BOOST='Burn', POISON_HEAL='Toxic', TOXIC_BOOST='Toxic', QUICK_FEET='Paralysis', MARVEL_SCALE='Burn')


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
                ball=f.get('Ball'), shiny=f.get('Shiny'), iv=[int(x.split()[0]) for x in f.get('IVs', '').split(' / ') if x] or [31] * 6, evs=[int(x.split()[0]) for x in f.get('EVs', '').split(' / ') if x])


def is_boss(name, head):
    return field(head, 'Class') in BOSS_CLASS and name != 'NONE'


def field(head, key, default=''):
    return next((l.split(': ', 1)[1] for l in head if l.startswith(key + ': ')), default)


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
    out.append('Level: %d' % m['level'])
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
    out += m.get('lines', [])
    out.append(m['nature'] + ' Nature')
    return '\n'.join(out + ['- ' + nice(x, 'MOVE') for x in m['moves']])


def write(name, head, mons):
    return '=== TRAINER_%s ===\n%s\n\n%s' % (name, '\n'.join(head), ''.join(write_mon(m) + '\n\n' for m in mons))


def equip(species, levels, mode, doubles, given={}, items='none', mega=None, status=False):
    """complete POKeMON for a team. mega: this one Mega Evolves; status: some may start with a status"""
    out, taken, used_items = [], set(), {g['item'] for g in given.values() if g.get('item')}      # what is chosen by hand is not for the others
    for i, (n, l) in enumerate(zip(species, levels)):
        g = given.get(n, {})
        used_items.discard(g.get('item'))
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
                weak = dict(PHYSICAL=('Timid', 'Modest', 'Calm', 'Bold'), SPECIAL=('Jolly', 'Adamant', 'Careful', 'Impish'))[role(n, moves, a)[0]]
                m['nature'] = t[0]['nature'] if moves[:3] == t[1][:3] and t[0]['nature'] not in weak else nature(n, moves, a)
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
            else:                                 # NORMAL: a berry for the last one and what is chosen by hand
                m['item'] = g.get('item') or ('SITRUS_BERRY' if l >= 20 else 'ORAN_BERRY') if items == 'ace' and last else g.get('item')
                m['nature'] = plain_nature(n, moves, a)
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


def plain_nature(n, moves, a):
    """NORMAL: one that helps what the POKeMON does, and never at the cost of its defence"""
    kind, _, none = role(n, moves, a)
    fast = SPECIES[n]['stats'][5] >= 80
    if none:
        return 'Bold'
    both = {MOVES[m]['cat'] for m in moves} >= {'PHYSICAL', 'SPECIAL'} and abs(SPECIES[n]['stats'][1] - SPECIES[n]['stats'][3]) <= 15
    if both:
        return 'Hardy'
    return {'PHYSICAL': ('Adamant', 'Jolly'), 'SPECIAL': ('Modest', 'Timid')}[kind][fast]


def stone(n, moves, a):
    """the Mega Stone of this POKeMON that fits to its moves"""
    kind = role(n, moves, a)[0]
    return max(SPECIES[n]['mega'], key=lambda f: SPECIES[f[0]]['stats'][1 if kind == 'PHYSICAL' else 3] - 50 * f[0].endswith('_Z') if f[0] in SPECIES else 0)[1]


def raised(m, mode, mega):
    """"Stat Boosts:" for the signature of an important trainer. What Mega Evolves hits hard enough already"""
    n, moves = m['species'], m['moves']
    hit = 'Atk' if role(n, moves, m['ability'])[0] == 'PHYSICAL' else 'SpA'
    guard = 'Def' if SPECIES[n]['stats'][2] <= SPECIES[n]['stats'][4] else 'SpD'
    m['boosts'] = [('Def', 1), ('SpD', 1), ('Spe', 1)] if mega else dict(Normal=[(guard, 1)], Hard=[(hit, 1), (guard, 1)], Extreme=[(hit, 1), ('Def', 1), ('SpD', 1), ('Spe', 1)])[mode]
    m['once'] = mode != 'Extreme'


def read_team(text):
    """'HERACROSS@HERACRONITE ...' -> the species and the one that Mega Evolves"""
    names = [x.partition('@') for x in text.split()]
    team, mega = [real(n) for n, _, _ in names], [real(n) for n, _, i in names if i]
    for n, _, i in names:
        if real(n) not in SPECIES or i and i not in [s for _, s in SPECIES[real(n)]['mega']]:
            sys.exit('own.py: no POKeMON or no Mega Stone of it: %s %s' % (n, i))
    if len(mega) > 1 or mega and mega[0] != team[-1]:
        sys.exit('own.py: only the last POKeMON may Mega Evolve: ' + text)
    return team, mega[0] if mega else None, {real(n): i for n, _, i in names if i}


def by_hand(text):
    """'MOXIE@LIFE_ORB: four moves' or only the moves"""
    first, _, moves = text.rpartition(':')
    ability, _, item = first.partition('@')
    return dict(moves=moves.split(), keep='all', ability=ability or None, item=item or None)


def travellers(team, mode, top):
    """HARD and EXTREME of the normal trainers: less than an important trainer has"""
    if mode == 'Hard':
        for m in team[:-1]:
            m['item'] = None
        for m in team:
            m['evs'] = [v // 2 // 4 * 4 for v in m['evs']] if top >= 10 else None
    if top < 14:                                  # nobody buys a LIFE ORB on the first path
        used = set()
        for m in team:
            if m.get('item') or mode == 'Extreme':
                want = [boost(m['species'], m['moves'], m['ability']), 'ORAN_BERRY', 'PECHA_BERRY', 'CHERI_BERRY', 'QUICK_CLAW']
                m['item'] = next(x for x in (want if m is not team[-1] else want[1:]) if x and x not in used)
                used.add(m['item'])


def make(t):
    """[(head, POKeMON)] for every mode of a trainer"""
    name, top, is_big = t['name'], t['level'], t['boss']
    good = field(t['head'], 'Class') == 'Cooltrainer'
    for i, (mode, text) in enumerate(t['teams'].items()):
        team, mega, stones = read_team(text)
        hi = top + i
        levels = [hi if k == len(team) - 1 else hi - 1 for k in range(len(team))]
        hand = {real(n): by_hand(m) for (who, how), mons in BY_HAND.items() if name.startswith(who) and how == mode for n, m in mons.items()}
        out = equip(team, levels, mode, False, hand, 'ace' if is_big and top >= 14 or good else 'none', mega, is_big or good)
        for m in out:
            if m['species'] in stones:
                m['item'] = stones[m['species']]
        if not is_big and i:
            travellers(out, mode, top)
        if is_big and top >= 8 and (mode != 'Normal' or top >= 14):
            raised(out[-1], mode, mega)
        lines = {n: l for (who, how), mons in BATTLE.items() if re.fullmatch(who + '(_FIRE|_WATER)?', name) and how == mode for n, l in mons.items()}
        for m in out:
            m['lines'] = lines.get('SIGNATURE' if m is out[-1] else m['species'], [])
        top_lines = lines.get('', [])
        # the texts stand only in the first block: the game takes them from there for the other modes as well
        top_ = [l for l in t['head'] if not l.startswith('Text ')]
        if not is_big and i:
            top_ = [('AI: ' + ('Smart Trainer' if i == 2 or 'Smart' in l else 'Basic Trainer')) if l.startswith('AI: ') else l for l in top_]
        yield top_ + top_lines + ['Difficulty: ' + mode] if i else t['head'] + top_lines, out


def main():
    if '--force' not in sys.argv:
        sys.exit(__doc__)
    out, n = [open(os.path.join(HERE, 'party_header.txt'), encoding='utf-8').read().rstrip().replace('%CONTENTS%', '\n'.join('  ' + s[0] for s in STORY)) + '\n\n'], 0
    for title, note, trainers in STORY:
        out.append('\n/* %s\n   %s\n%s   %s */\n\n' % ('=' * 100, title, '   %s\n' % note if note else '', '=' * 100))
        for t in trainers:
            out.append('/* %s */\n' % t['note'])
            for head, mons in make(t):
                out.append(write(t['name'], head, mons))
            n += 1
    open(PARTY, 'w', encoding='utf-8').write(''.join(out).rstrip('\n') + '\n')
    print(n, 'trainers')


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


if __name__ == '__main__':
    main()
