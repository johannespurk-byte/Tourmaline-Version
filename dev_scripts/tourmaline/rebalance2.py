#!/usr/bin/env python3
"""Tourmaline: second balancing pass over every Pokemon. Run from the repository root.

 - types: more sensible type changes (Charizard Fire/Dragon, Gyarados Water/Dragon, Exploud Sound ...)
 - base stats: fully evolved Pokemon reach a floor that depends on the length of the family,
   earlier stages keep in step with their final form, Megas are 100 above their base form,
   legendary Pokemon reach 580, non-legendary ones stay at 600 or below
 - abilities: an empty hidden ability gets a fitting one from the Tourmaline pool
 - wild held items: Pokemon without any get a type-themed common item and rare item
 - experience yield: from the base stats and the evolution stage (also used for catch experience)
 - evolutions: level evolutions above level 55 come down to 55
"""
import ast, hashlib, json, os, re, sys
sys.path.insert(0, 'dev_scripts/tourmaline')
from species_lib import Data, STATS

d = Data()
log = {k: [] for k in ('types', 'stats', 'abilities', 'items', 'exp', 'evos')}

# ------------------------------------------------------------ types
TYPES = {
    'CHARMELEON': ('FIRE', 'DRAGON'), 'CHARIZARD': ('FIRE', 'DRAGON'),
    'GOLDUCK': ('WATER', 'PSYCHIC'), 'MAROWAK': ('GROUND', 'GHOST'), 'ARBOK': ('POISON', 'DARK'),
    'GYARADOS': ('WATER', 'DRAGON'), 'MEGANIUM': ('GRASS', 'FAIRY'), 'TYPHLOSION': ('FIRE', 'GROUND'),
    'CROCONAW': ('WATER', 'DARK'), 'FERALIGATR': ('WATER', 'DARK'), 'SCEPTILE': ('GRASS', 'DRAGON'),
    'WHISMUR': ('SOUND',), 'LOUDRED': ('SOUND',), 'EXPLOUD': ('SOUND',),
    'ZANGOOSE': ('NORMAL', 'FIGHTING'), 'SEVIPER': ('POISON', 'DARK'), 'MILOTIC': ('WATER', 'FAIRY'),
    'HUNTAIL': ('WATER', 'DARK'), 'GOREBYSS': ('WATER', 'FAIRY'),
    'KRICKETOT': ('BUG', 'SOUND'), 'KRICKETUNE': ('BUG', 'SOUND'),
    'MISMAGIUS': ('GHOST', 'FAIRY'), 'ELECTIVIRE': ('ELECTRIC', 'FIGHTING'), 'AUDINO': ('NORMAL', 'FAIRY'),
}
for name, types in TYPES.items():
    sp = d.species.get(name)
    if not sp or not sp.types:
        print('type skip', name)
        continue
    old = sp.types
    new = ['TYPE_' + t for t in types]
    if len(new) == 1:
        new = new * 2
    if old != new:
        sp.set_types(new)
        log['types'].append((name, '/'.join(dict.fromkeys(t[5:] for t in old)), '/'.join(types)))

# ------------------------------------------------------------ helpers
def depth(name):
    n, seen = 0, set()
    while name in d.prevo and name not in seen:
        seen.add(name)
        name = d.prevo[name]
        n += 1
    return n

def chain_len(name):
    return depth(d.final(name)) + 1

CAP = 160
def buff(stats, target):
    total = sum(stats)
    if total >= target:
        return list(stats)
    deficit = target - total
    w = [max(v, 20) ** 1.3 for v in stats]
    if stats[1] >= stats[4]:
        w[4] *= 0.3
    else:
        w[1] *= 0.3
    new = list(stats)
    for _ in range(8):
        room = [i for i in range(6) if new[i] < CAP]
        if deficit <= 0 or not room:
            break
        ws = sum(w[i] for i in room)
        add = [min(CAP - new[i], int(deficit * w[i] / ws)) if i in room else 0 for i in range(6)]
        for i in room:
            new[i] += add[i]
        deficit = target - sum(new)
        if deficit > 0 and all(a == 0 for a in add):
            new[max(room, key=lambda i: w[i])] += deficit
            deficit = 0
    return new

def nerf(stats, target):
    total = sum(stats)
    if total <= target:
        return list(stats)
    f = target / total
    new = [max(1, int(round(v * f))) for v in stats]
    new[0] += target - sum(new)
    return new

LEGEND = ('isLegendary', 'isMythical', 'isRestrictedLegendary', 'isSubLegendary')
NO_TOUCH = {'SHEDINJA', 'DITTO', 'WISHIWASHI_SOLO', 'WISHIWASHI_SCHOOL', 'SLAKING', 'REGIGIGAS', 'ARCEUS',
            'PALAFIN_ZERO', 'PALAFIN_HERO', 'ZYGARDE_10', 'ZYGARDE_50', 'ZYGARDE_COMPLETE', 'SMEARGLE', 'UNOWN'}
SKIP_FORMS = ('_GMAX', '_TOTEM', '_PRIMAL', '_ETERNAMAX', '_BATTLE_BOND', '_ASH', '_STARTER', '_CAP', '_TERA')

def kind(name, sp):
    if name in NO_TOUCH or any(s in name for s in SKIP_FORMS) or name.startswith(('ARCEUS_', 'SILVALLY_', 'CASTFORM', 'UNOWN')):
        return None
    if sp.flag('isMegaEvolution') or '_MEGA' in name:
        return 'mega'
    if any(sp.flag(f) for f in LEGEND):
        return 'legend'
    if sp.flag('isUltraBeast') or sp.flag('isParadox'):
        return 'beast'
    if sp.special:
        return None
    return 'normal'

def base_of_mega(name):
    b = re.sub(r'_MEGA(_[XYZ])?$', '', name)
    for cand in (b, b + '_NORMAL', b + '_M', b + '_ORDINARY'):
        if cand in d.species and cand != name:
            return cand
    return None

# ------------------------------------------------------------ stats
def set_stats(name, sp, new, why):
    old = sp.stats
    if new != old:
        sp.set_stats(new)
        log['stats'].append((name, sum(old), sum(new), why))

# finals first, then earlier stages (they look at their final), then Megas
order = sorted(d.species, key=lambda n: -depth(n))
for name in order:
    sp = d.species[name]
    st = sp.stats
    k = kind(name, sp)
    if None in st or k is None or k == 'mega':
        continue
    bst = sum(st)
    if k == 'legend':
        if bst < 580 and not sp.flag('isSubLegendary'):
            set_stats(name, sp, buff(st, 580), 'Legendäres auf 580')
        elif bst < 570 and sp.flag('isSubLegendary'):
            set_stats(name, sp, buff(st, 570), 'Sub-Legendäres auf 570')
        continue
    if k == 'beast':
        if bst < 570:
            set_stats(name, sp, buff(st, 570), 'Ultrabestie/Paradox auf 570')
        continue
    evos = [t for _, _, t in sp.evolutions if t in d.species]
    L = chain_len(name)
    dep = depth(name)
    if not evos:  # fully evolved
        floor = {1: 480, 2: 490}.get(L, 505)
        if bst < floor:
            set_stats(name, sp, buff(st, floor), 'Endstufe auf %d' % floor)
        elif bst > 600:
            set_stats(name, sp, nerf(st, 600), 'Endstufe auf 600 begrenzt')
        continue
    fin = d.species.get(d.final(name))
    if not fin or None in fin.stats:
        continue
    fbst = sum(fin.stats)
    ratio = (0.60 if dep == 0 else 0.78) if L >= 3 else 0.64
    target = int(round(fbst * ratio))
    if bst < target:
        set_stats(name, sp, buff(st, target), 'Vorstufe im Verhältnis zur Endstufe')

for name, sp in d.species.items():
    st = sp.stats
    if None in st or kind(name, sp) != 'mega':
        continue
    b = base_of_mega(name)
    if not b or None in d.species[b].stats:
        continue
    target = sum(d.species[b].stats) + 100
    if sum(st) < target:
        set_stats(name, sp, buff(st, target), 'Mega = Basis + 100')

# ------------------------------------------------------------ hidden abilities
src = open('dev_scripts/tourmaline/rebalance_species.py', encoding='utf-8').read()
a = src.index('POOL = {')
b = src.index('\n}\n', a) + 2
POOL = ast.literal_eval(src[a + len('POOL = '):b])
existing = set(re.findall(r'ABILITY_(\w+)', open('include/constants/abilities.h').read()))

def role(stats):
    hp, atk, de, spe, spa, spd = stats
    if (hp + de + spd) / 3 > max(atk, spa) * 1.15:
        return 2
    return 0 if atk >= spa else 1

for name, sp in d.species.items():
    ab = sp.abilities
    if not ab or len(ab) != 3 or ab[2] != 'ABILITY_NONE' or sp.special or kind(name, sp) != 'normal':
        continue
    if ab[0] in ('ABILITY_NONE',) or None in sp.stats or not sp.types:
        continue
    fin = d.species.get(d.final(name), sp)
    r = role(fin.stats) if None not in fin.stats else 0
    cands = []
    for t in dict.fromkeys(sp.types):
        pools = POOL.get(t[5:], ((), (), ()))
        for i in (r, (r + 1) % 3, (r + 2) % 3):
            for x in pools[i]:
                if x in existing and 'ABILITY_' + x not in ab and x not in cands:
                    cands.append(x)
    if not cands:
        continue
    pick = cands[int(hashlib.md5(fin.name.encode()).hexdigest(), 16) % min(len(cands), 4)]
    sp.set_abilities([ab[0], ab[1], 'ABILITY_' + pick])
    log['abilities'].append((name, 'ABILITY_' + pick))

# ------------------------------------------------------------ wild held items
items = set(re.findall(r'ITEM_(\w+)', open('include/constants/items.h').read()))
ITEMS = {
    'NORMAL': ('ORAN_BERRY', 'SILK_SCARF'), 'FIRE': ('RAWST_BERRY', 'CHARCOAL'),
    'WATER': ('PERSIM_BERRY', 'MYSTIC_WATER'), 'GRASS': ('TINY_MUSHROOM', 'MIRACLE_SEED'),
    'ELECTRIC': ('CHERI_BERRY', 'MAGNET'), 'ICE': ('ASPEAR_BERRY', 'NEVER_MELT_ICE'),
    'FIGHTING': ('ORAN_BERRY', 'BLACK_BELT'), 'POISON': ('PECHA_BERRY', 'POISON_BARB'),
    'GROUND': ('STARDUST', 'SOFT_SAND'), 'FLYING': ('PRETTY_FEATHER', 'SHARP_BEAK'),
    'PSYCHIC': ('CHESTO_BERRY', 'TWISTED_SPOON'), 'BUG': ('TINY_MUSHROOM', 'SILVER_POWDER'),
    'ROCK': ('EVERSTONE', 'HARD_STONE'), 'GHOST': ('SMOKE_BALL', 'SPELL_TAG'),
    'DRAGON': ('SITRUS_BERRY', 'DRAGON_FANG'), 'DARK': ('ORAN_BERRY', 'BLACK_GLASSES'),
    'STEEL': ('ORAN_BERRY', 'METAL_COAT'), 'FAIRY': ('PECHA_BERRY', 'FAIRY_FEATHER'),
    'SOUND': ('CHESTO_BERRY', 'THROAT_SPRAY'),
}
for name, sp in d.species.items():
    if '.itemCommon' in sp.text or '.itemRare' in sp.text or kind(name, sp) not in ('normal', 'beast'):
        continue
    if not sp.types or '.genderRatio' not in sp.text:
        continue
    common, rare = ITEMS.get(sp.types[0][5:], (None, None))
    if not common or common not in items or rare not in items:
        continue
    sp.text = sp.text.replace('        .genderRatio', f'        .itemCommon = ITEM_{common},\n        .itemRare = ITEM_{rare},\n        .genderRatio', 1)
    log['items'].append((name, common, rare))

# ------------------------------------------------------------ experience yield
for name, sp in d.species.items():
    k = kind(name, sp)
    st = sp.stats
    if k is None or None in st:
        continue
    m = re.search(r'\.expYield = ([^\n]+),\n', sp.text)
    if not m or not re.fullmatch(r'[\d\s()?:<>=A-Z_]+', m.group(1)) or re.search(r'\b(?!P_UPDATED_EXP_YIELDS|GEN_\d)[A-Z][A-Z_]+\b', m.group(1)):
        continue
    bst = sum(st)
    if k in ('legend', 'beast', 'mega'):
        f = 0.5
    else:
        evos = [t for _, _, t in sp.evolutions if t in d.species]
        L, dep = chain_len(name), depth(name)
        if evos:
            f = 0.2 if dep == 0 else 0.35
        else:
            f = 0.36 if L == 1 else 0.5
    y = max(36, min(390, int(round(bst * f))))
    old = m.group(1)
    sp.text = sp.text[:m.start(1)] + str(y) + sp.text[m.end(1):]
    log['exp'].append((name, old, y))

# ------------------------------------------------------------ evolutions
for name, sp in d.species.items():
    span = sp.evo_text()
    if not span:
        continue
    a, b = span
    evo = sp.text[a:b]
    new = re.sub(r'\{EVO_LEVEL, (\d+), ', lambda m: '{EVO_LEVEL, %d, ' % min(int(m.group(1)), 55), evo)
    if new != evo:
        sp.text = sp.text[:a] + new + sp.text[b:]
        log['evos'].append((name, re.sub(r'\s+', ' ', new)[24:]))

d.save()
for k, v in log.items():
    print(k, len(v))
json.dump(log, open(sys.argv[1] if len(sys.argv) > 1 else '/tmp/rebalance2_log.json', 'w'), ensure_ascii=False, indent=0)
