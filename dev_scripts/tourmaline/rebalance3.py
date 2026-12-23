#!/usr/bin/env python3
"""Tourmaline: third pass over every Pokemon. Run from the repository root.

 - types: more type changes (Groudon Fire/Ground, Kyogre Water/Electric, Sound-type singers ...)
 - base stats: flat stat spreads get a clear profile (the stronger stats rise, the weaker attack
   falls), earlier stages take over the profile of their final stage, the total stays the same
 - abilities: every empty second or hidden ability slot gets a fitting Tourmaline ability
 - level-up learnsets: every type of a Pokemon gets an early, a middle and a strong attack of
   the matching category, plus one coverage attack, and the list is sorted again
 - TM learnsets: every Pokemon can learn the TMs of its types and the common TMs
 - egg moves: every egg move list gets an attack for each type of its Pokemon
"""
import ast, collections, hashlib, json, re, sys
sys.path.insert(0, 'dev_scripts/tourmaline')
from species_lib import Data, LEVELUP

d = Data()
log = {k: [] for k in ('types', 'stats', 'abilities', 'levelup', 'tm', 'egg')}


def h(s, n):
    return int(hashlib.md5(s.encode()).hexdigest(), 16) % max(n, 1)


# ------------------------------------------------------------ helpers from rebalance2
def depth(name):
    n, seen = 0, set()
    while name in d.prevo and name not in seen:
        seen.add(name)
        name = d.prevo[name]
        n += 1
    return n


LEGEND = ('isLegendary', 'isMythical', 'isRestrictedLegendary', 'isSubLegendary')
NO_TOUCH = {'SHEDINJA', 'DITTO', 'WISHIWASHI_SOLO', 'WISHIWASHI_SCHOOL', 'SLAKING', 'REGIGIGAS', 'ARCEUS',
            'PALAFIN_ZERO', 'PALAFIN_HERO', 'ZYGARDE_10', 'ZYGARDE_50', 'ZYGARDE_COMPLETE', 'SMEARGLE', 'UNOWN',
            'MAGIKARP', 'FEEBAS', 'WOBBUFFET', 'WYNAUT', 'CHANSEY', 'BLISSEY', 'HAPPINY', 'SHUCKLE', 'DEOXYS_NORMAL'}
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


# ------------------------------------------------------------ types
TYPES = {
    'GROUDON': ('FIRE', 'GROUND'), 'KYOGRE': ('WATER', 'ELECTRIC'),
    'BUTTERFREE': ('BUG', 'PSYCHIC'), 'NINETALES': ('FIRE', 'GHOST'), 'ARCANINE': ('FIRE', 'FIGHTING'),
    'KINGLER': ('WATER', 'STEEL'), 'KANGASKHAN': ('NORMAL', 'FIGHTING'), 'PINSIR': ('BUG', 'FIGHTING'),
    'MEWTWO': ('PSYCHIC', 'FIGHTING'), 'AMPHAROS': ('ELECTRIC', 'DRAGON'),
    'BONSLY': ('ROCK', 'GRASS'), 'SUDOWOODO': ('ROCK', 'GRASS'), 'POLITOED': ('WATER', 'SOUND'),
    'DONPHAN': ('GROUND', 'STEEL'), 'ALTARIA': ('DRAGON', 'FAIRY'), 'LUXRAY': ('ELECTRIC', 'DARK'),
    'LOPUNNY': ('NORMAL', 'FIGHTING'), 'CHATOT': ('SOUND', 'FLYING'), 'NOCTOWL': ('PSYCHIC', 'FLYING'),
    'SERPERIOR': ('GRASS', 'DRAGON'), 'CINCCINO': ('NORMAL', 'FAIRY'), 'GOTHITELLE': ('PSYCHIC', 'DARK'),
    'EELEKTROSS': ('ELECTRIC', 'WATER'), 'BEARTIC': ('ICE', 'FIGHTING'),
    'NOIBAT': ('SOUND', 'DRAGON'), 'NOIVERN': ('SOUND', 'DRAGON'),
    'THWACKEY': ('GRASS', 'SOUND'), 'RILLABOOM': ('GRASS', 'SOUND'),
    'IGGLYBUFF': ('FAIRY', 'SOUND'), 'JIGGLYPUFF': ('FAIRY', 'SOUND'), 'WIGGLYTUFF': ('FAIRY', 'SOUND'),
    'MELOETTA_ARIA': ('SOUND', 'PSYCHIC'), 'DUNSPARCE': ('NORMAL', 'DRAGON'),
    'DUDUNSPARCE_TWO_SEGMENT': ('NORMAL', 'DRAGON'), 'DUDUNSPARCE_THREE_SEGMENT': ('NORMAL', 'DRAGON'),
    'FARFETCHD': ('FIGHTING', 'FLYING'), 'PERSIAN': ('NORMAL', 'DARK'), 'LEDIAN': ('BUG', 'FIGHTING'),
    'SUICUNE': ('WATER', 'ICE'), 'DELCATTY': ('NORMAL', 'FAIRY'),
    'CHINGLING': ('PSYCHIC', 'SOUND'), 'CHIMECHO': ('PSYCHIC', 'SOUND'), 'LUVDISC': ('WATER', 'FAIRY'),
    'WOOBAT': ('PSYCHIC', 'SOUND'), 'SWOOBAT': ('PSYCHIC', 'SOUND'),
    'CINDERACE': ('FIRE', 'FIGHTING'), 'INTELEON': ('WATER', 'DARK'), 'TORKOAL': ('FIRE', 'ROCK'),
    'LAPRAS': ('WATER', 'ICE'), 'ABSOL': ('DARK', 'FAIRY'), 'GRANBULL': ('FAIRY', 'FIGHTING'),
    'MAGMORTAR': ('FIRE', 'STEEL'), 'HARIYAMA': ('FIGHTING', 'STEEL'), 'URSARING': ('NORMAL', 'GROUND'),
    'STOUTLAND': ('NORMAL', 'DARK'), 'ZEBSTRIKA': ('ELECTRIC', 'FIGHTING'), 'COFAGRIGUS': ('GHOST', 'STEEL'),
    'GOGOAT': ('GRASS', 'GROUND'), 'WAILORD': ('WATER', 'GROUND'), 'SEAKING': ('WATER', 'STEEL'),
    'MACHAMP': ('FIGHTING', 'ROCK'), 'MILTANK': ('NORMAL', 'FAIRY'), 'BOUFFALANT': ('NORMAL', 'FIGHTING'),
    'TAUROS': ('NORMAL', 'GROUND'), 'DRUDDIGON': ('DRAGON', 'FIRE'), 'OCTILLERY': ('WATER', 'FIRE'),
    'HEATMOR': ('FIRE', 'BUG'), 'AMBIPOM': ('NORMAL', 'FIGHTING'), 'PURUGLY': ('NORMAL', 'DARK'),
    'SAMUROTT': ('WATER', 'FIGHTING'), 'EMPOLEON': ('WATER', 'STEEL'), 'GUMSHOOS': ('NORMAL', 'DARK'),
    'WATCHOG': ('NORMAL', 'DARK'), 'FURRET': ('NORMAL', 'FAIRY'), 'LINOONE': ('NORMAL', 'GROUND'),
    'RATICATE': ('NORMAL', 'DARK'), 'SPINDA': ('NORMAL', 'SOUND'), 'EXPLOUD': ('SOUND', 'NORMAL'),
    'KECLEON': ('NORMAL', 'GHOST'), 'PRIMARINA': ('WATER', 'FAIRY'),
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

# ------------------------------------------------------------ base stats
CAP = 170


def cv(st):
    m = sum(st) / 6
    return (sum((v - m) ** 2 for v in st) / 6) ** 0.5 / m


def shape(st):
    """A sharper stat profile for flat stat spreads: ratios to the mean, total 6."""
    m = sum(st) / 6
    c = cv(st)
    k = 1.6 if c < 0.12 else 1.4 if c < 0.2 else 1.2 if c < 0.27 else 1.0
    r = [(v / m) ** k for v in st]
    if k > 1.0:
        hp, atk, de, spe, spa, spd = st
        if atk < spa * 0.9:
            r[1] *= 0.85
        elif spa < atk * 0.9:
            r[4] *= 0.85
    t = sum(r)
    return [x * 6 / t for x in r]


def scale(prof, total, floor=20):
    new = [max(floor, int(round(p * total / 6))) for p in prof]
    for _ in range(4):
        new = [min(CAP, v) for v in new]
        diff = total - sum(new)
        if diff == 0:
            break
        order = sorted(range(6), key=lambda i: -prof[i] if diff > 0 else prof[i])
        for i in order:
            if diff == 0:
                break
            step = 1 if diff > 0 else -1
            if floor < new[i] + step <= CAP:
                new[i] += step
                diff -= step
    return new


def set_stats(name, sp, new, why):
    old = sp.stats
    if new != old and sum(new) == sum(old):
        sp.set_stats(new)
        log['stats'].append((name, old, new, why))


profiles = {}
for name in sorted(d.species, key=lambda n: -depth(n)):
    sp = d.species[name]
    st = sp.stats
    k = kind(name, sp)
    if None in st or k not in ('normal', 'beast'):
        continue
    evos = [t for _, _, t in sp.evolutions if t in d.species]
    if evos:
        continue
    prof = shape(st)
    profiles[name] = prof
    if prof != [v * 6 / sum(st) for v in st]:
        set_stats(name, sp, scale(prof, sum(st)), 'Endstufe: klareres Profil')

for name in sorted(d.species, key=lambda n: depth(n), reverse=True):
    sp = d.species[name]
    st = sp.stats
    if None in st or kind(name, sp) != 'normal':
        continue
    evos = [t for _, _, t in sp.evolutions if t in d.species]
    if not evos:
        continue
    fin = d.final(name)
    if fin not in profiles:
        continue
    own = [v * 6 / sum(st) for v in st]
    prof = [0.35 * a + 0.65 * b for a, b in zip(own, profiles[fin])]
    set_stats(name, sp, scale(prof, sum(st), 15), 'Vorstufe: Profil der Endstufe')

# ------------------------------------------------------------ abilities
src = open('dev_scripts/tourmaline/rebalance_species.py', encoding='utf-8').read()
a = src.index('POOL = {')
b = src.index('\n}\n', a) + 2
POOL = ast.literal_eval(src[a + len('POOL = '):b])
existing = set(re.findall(r'ABILITY_(\w+)', open('include/constants/abilities.h').read()))
FORM_ABILITIES = {'STANCE_CHANGE', 'SCHOOLING', 'POWER_CONSTRUCT', 'SHIELDS_DOWN', 'DISGUISE', 'BATTLE_BOND',
                  'ZEN_MODE', 'ICE_FACE', 'HUNGER_SWITCH', 'ZERO_TO_HERO', 'MULTITYPE', 'RKS_SYSTEM', 'FORECAST',
                  'FLOWER_GIFT', 'GULP_MISSILE', 'TERA_SHIFT', 'WONDER_GUARD', 'COMATOSE', 'TRUANT', 'IMPOSTER',
                  'PRIMORDIAL_SEA', 'DESOLATE_LAND', 'DELTA_STREAM', 'POWER_OF_ALCHEMY', 'RECEIVER'}


def role(stats):
    hp, atk, de, spe, spa, spd = stats
    if (hp + de + spd) / 3 > max(atk, spa) * 1.15:
        return 2
    return 0 if atk >= spa else 1


for name, sp in d.species.items():
    ab = sp.abilities
    k = kind(name, sp)
    if not ab or len(ab) != 3 or k not in ('normal', 'legend', 'beast') or None in sp.stats or not sp.types:
        continue
    if 'ABILITY_NONE' not in ab[1:] or ab[0] == 'ABILITY_NONE' or ab[0][8:] in FORM_ABILITIES or name.startswith('ROTOM_'):
        continue
    fin = d.species.get(d.final(name), sp)
    r = role(fin.stats) if None not in fin.stats else 0
    cands = []
    for t in dict.fromkeys(fin.types or sp.types):
        pools = POOL.get(t[5:], ((), (), ()))
        for i in (r, (r + 1) % 3, (r + 2) % 3):
            for x in pools[i]:
                if x in existing and 'ABILITY_' + x not in ab and x not in cands:
                    cands.append(x)
    new = list(ab)
    for slot in (1, 2):
        if new[slot] != 'ABILITY_NONE':
            continue
        free = [c for c in cands if 'ABILITY_' + c not in new]
        if not free:
            break
        new[slot] = 'ABILITY_' + free[h(fin.name + str(slot), min(len(free), 3))]
    if new != ab:
        sp.set_abilities(new)
        log['abilities'].append((name, ab, new))

# ------------------------------------------------------------ moves
NEW_MOVES = set('MOVE_' + x for x in re.findall(r"^M\('(\w+)'", open('dev_scripts/tourmaline/moves_v2_data.py', encoding='utf-8').read(), re.M))
use = collections.Counter()
for lst in d.levelup.values():
    for _, m in lst:
        use[m] += 1
for ms in d.teach.values():
    for m in ms:
        use[m] += 1
BAD_EFFECTS = {'EFFECT_OHKO', 'EFFECT_RECHARGE', 'EFFECT_FIXED_HP_DAMAGE', 'EFFECT_LEVEL_DAMAGE', 'EFFECT_SUPER_FANG',
               'EFFECT_EXPLOSION', 'EFFECT_SNORE', 'EFFECT_BELCH', 'EFFECT_FIRST_TURN_ONLY', 'EFFECT_FOCUS_PUNCH',
               'EFFECT_SKY_DROP', 'EFFECT_SYNCHRONOISE', 'EFFECT_LAST_RESORT', 'EFFECT_FUTURE_SIGHT', 'EFFECT_DREAM_EATER',
               'EFFECT_FLING', 'EFFECT_NATURAL_GIFT', 'EFFECT_SPIT_UP', 'EFFECT_POLTERGEIST', 'EFFECT_UPROAR',
               'EFFECT_FIXED_PERCENT_DAMAGE', 'EFFECT_PSYWAVE', 'EFFECT_COUNTER', 'EFFECT_MIRROR_COAT', 'EFFECT_BIDE',
               'EFFECT_ENDEAVOR', 'EFFECT_FINAL_GAMBIT', 'EFFECT_SEMI_INVULNERABLE', 'EFFECT_TWO_TURNS_ATTACK',
               'EFFECT_SOLAR_BEAM', 'EFFECT_STEEL_ROLLER', 'EFFECT_DOUBLE_SHOCK', 'EFFECT_BURN_UP', 'EFFECT_MIND_BLOWN',
               'EFFECT_STEEL_BEAM', 'EFFECT_DYNAMAX_DOUBLE_DMG', 'EFFECT_MAX_MOVE', 'EFFECT_ROUND', 'EFFECT_ECHOED_VOICE',
               'EFFECT_FAKE_OUT', 'EFFECT_RAGE', 'EFFECT_PRESENT', 'EFFECT_MAGNITUDE', 'EFFECT_TRIPLE_KICK',
               'EFFECT_BEAT_UP', 'EFFECT_RAGE_FIST', 'EFFECT_RAGING_BULL', 'EFFECT_REVELATION_DANCE', 'EFFECT_PURSUIT'}
SIGNATURE_WORDS = ('MAX_', 'G_MAX', 'TORQUE', 'Z_MOVE')


def eligible(m, info):
    if info['power'] < 20 or info['power'] > 120 or info['effect'] in BAD_EFFECTS:
        return False
    if info['acc'] and info['acc'] < 85:
        return False
    if not info['acc'] and m not in ('MOVE_AERIAL_ACE', 'MOVE_SHOCK_WAVE', 'MOVE_MAGICAL_LEAF', 'MOVE_SWIFT', 'MOVE_SHADOW_PUNCH',
                                     'MOVE_MAGNET_BOMB', 'MOVE_AURA_SPHERE', 'MOVE_DISARMING_VOICE', 'MOVE_SMART_STRIKE',
                                     'MOVE_FEINT_ATTACK', 'MOVE_VITAL_THROW', 'MOVE_SHADOW_PUNCH', 'MOVE_CLEAR_SMOG'):
        return False
    if any(w in m for w in SIGNATURE_WORDS):
        return False
    # signature moves of single Pokemon stay theirs; new Tourmaline moves are free
    return m in NEW_MOVES or use[m] >= 6


TIERS = {'weak': (35, 55), 'mid': (60, 80), 'strong': (85, 120)}
pool = collections.defaultdict(list)
for m, info in d.moves.items():
    if info['cat'] not in ('DAMAGE_CATEGORY_PHYSICAL', 'DAMAGE_CATEGORY_SPECIAL') or not eligible(m, info):
        continue
    for tier, (lo, hi) in TIERS.items():
        if lo <= info['power'] <= hi:
            pool[(info['type'], info['cat'], tier)].append(m)
for key in pool:
    # common moves first, the new Tourmaline moves right after the classics
    pool[key].sort(key=lambda m: (-min(use[m], 40) - (25 if m in NEW_MOVES else 0), m))


def pick(typ, cat, tier, who, avoid):
    for c in (cat, 'DAMAGE_CATEGORY_SPECIAL' if cat == 'DAMAGE_CATEGORY_PHYSICAL' else 'DAMAGE_CATEGORY_PHYSICAL'):
        cands = [m for m in pool.get((typ, c, tier), []) if m not in avoid][:4]
        if cands:
            return cands[h(who + typ + tier, len(cands))]
    return None


def offense(stats):
    hp, atk, de, spe, spa, spd = stats
    return 'DAMAGE_CATEGORY_PHYSICAL' if atk >= spa else 'DAMAGE_CATEGORY_SPECIAL'


COVER = {
    'NORMAL': ('FIGHTING', 'GROUND', 'DARK'), 'FIRE': ('GROUND', 'FIGHTING', 'DRAGON'), 'WATER': ('ICE', 'GROUND', 'DARK'),
    'GRASS': ('GROUND', 'POISON', 'DARK'), 'ELECTRIC': ('STEEL', 'ICE', 'FLYING'), 'ICE': ('WATER', 'GROUND', 'FIGHTING'),
    'FIGHTING': ('ROCK', 'DARK', 'GROUND'), 'POISON': ('DARK', 'GROUND', 'GHOST'), 'GROUND': ('ROCK', 'DARK', 'STEEL'),
    'FLYING': ('STEEL', 'DARK', 'NORMAL'), 'PSYCHIC': ('FAIRY', 'GHOST', 'ELECTRIC'), 'BUG': ('ROCK', 'STEEL', 'DARK'),
    'ROCK': ('GROUND', 'STEEL', 'FIGHTING'), 'GHOST': ('DARK', 'FIGHTING', 'POISON'), 'DRAGON': ('FIRE', 'GROUND', 'STEEL'),
    'DARK': ('FIGHTING', 'POISON', 'GHOST'), 'STEEL': ('GROUND', 'FIGHTING', 'ELECTRIC'), 'FAIRY': ('FIRE', 'PSYCHIC', 'STEEL'),
    'SOUND': ('ELECTRIC', 'DARK', 'FAIRY'),
}

# one representative Pokemon for every level-up list
rep = {}
for name, sp in d.species.items():
    lst = sp.levelup
    if not lst or lst not in d.levelup or None in sp.stats or not sp.types:
        continue
    k = kind(name, sp)
    if k in (None, 'mega'):
        continue
    if lst not in rep or len(name) < len(rep[lst]):
        rep[lst] = name

changed = {}
for lst, name in sorted(rep.items()):
    sp = d.species[name]
    entries = list(d.levelup[lst])
    have = set(m for _, m in entries)
    fin = d.species.get(d.final(name), sp)
    cat = offense(fin.stats if None not in fin.stats else sp.stats)
    added = []
    types = list(dict.fromkeys(sp.types))
    for ti, t in enumerate(types):
        dmg = [(lv, m) for lv, m in entries if d.moves.get(m, {}).get('type') == t and d.moves[m]['power'] >= 20]
        for tier, (lo, hi), need_by, at in (('weak', TIERS['weak'], 14, (4, 10)), ('mid', TIERS['mid'], 32, (21, 26)),
                                             ('strong', TIERS['strong'], 50, (40, 45))):
            if any(lv <= need_by and d.moves[m]['power'] >= lo for lv, m in dmg):
                continue
            m = pick(t, cat, tier, d.final(name), have)
            if not m:
                continue
            lv = at[min(ti, 1)]
            entries.append((lv, m))
            have.add(m)
            added.append((lv, m))
    # one coverage attack, if the list has no strong attack of another type yet
    if not any(d.moves.get(m, {}).get('type') not in sp.types and d.moves.get(m, {}).get('power', 0) >= 60 for _, m in entries):
        opts = [c for c in COVER.get(types[0][5:], ()) if 'TYPE_' + c not in sp.types]
        if opts:
            c = opts[h(d.final(name), len(opts))]
            m = pick('TYPE_' + c, cat, 'mid', d.final(name), have)
            if m:
                entries.append((33, m))
                have.add(m)
                added.append((33, m))
    # at least two moves at level 1
    if sum(1 for lv, _ in entries if lv <= 1) < 2 and entries:
        first = sorted(entries)[1] if len(entries) > 1 else None
        if first and first[0] > 1:
            entries.remove(first)
            entries.append((1, first[1]))
    entries = sorted(entries, key=lambda e: e[0])
    if entries != d.levelup[lst]:
        changed[lst] = entries
        if added:
            log['levelup'].append((name, added))

# ------------------------------------------------------------ TM learnsets
TM_BY_TYPE = {
    'FIGHTING': ['BRICK_BREAK', 'BULK_UP', 'FOCUS_PUNCH', 'ROCK_SMASH'], 'DRAGON': ['DRAGON_CLAW'],
    'WATER': ['WATER_PULSE', 'SURF', 'WATERFALL', 'DIVE', 'RAIN_DANCE'], 'PSYCHIC': ['PSYCHIC', 'CALM_MIND', 'LIGHT_SCREEN', 'REFLECT', 'SKILL_SWAP'],
    'ICE': ['ICE_BEAM', 'BLIZZARD', 'HAIL'], 'GRASS': ['BULLET_SEED', 'GIGA_DRAIN', 'SOLAR_BEAM', 'SUNNY_DAY'],
    'ELECTRIC': ['THUNDERBOLT', 'THUNDER', 'SHOCK_WAVE'], 'GROUND': ['EARTHQUAKE', 'DIG', 'SANDSTORM'],
    'GHOST': ['SHADOW_BALL'], 'FIRE': ['FLAMETHROWER', 'FIRE_BLAST', 'OVERHEAT', 'SUNNY_DAY'], 'POISON': ['SLUDGE_BOMB', 'TOXIC'],
    'ROCK': ['ROCK_TOMB', 'SANDSTORM'], 'FLYING': ['AERIAL_ACE', 'FLY'], 'STEEL': ['STEEL_WING', 'IRON_TAIL'],
    'DARK': ['TAUNT', 'TORMENT', 'THIEF', 'SNATCH'], 'NORMAL': ['RETURN', 'FACADE', 'SECRET_POWER'],
    'FAIRY': ['CALM_MIND', 'LIGHT_SCREEN'], 'BUG': ['SECRET_POWER'], 'SOUND': ['ROAR', 'TAUNT'],
}
COMMON_TM = ['PROTECT', 'REST', 'ATTRACT', 'DOUBLE_TEAM', 'HIDDEN_POWER', 'TOXIC', 'FACADE', 'RETURN', 'FRUSTRATION',
             'SECRET_POWER', 'HYPER_BEAM']
tms = set(re.findall(r'F\((\w+)\)', open('include/constants/tms_hms.h').read()))
LEARN = 'src/data/pokemon/all_learnables.json'
learn = json.load(open(LEARN, encoding='utf-8'))
for name, sp in d.species.items():
    if name not in learn or kind(name, sp) in (None, 'mega') or not sp.types:
        continue
    want = list(COMMON_TM)
    for t in dict.fromkeys(sp.types):
        want += TM_BY_TYPE.get(t[5:], [])
    st = sp.stats
    if None not in st and max(st[1], st[4]) >= 70:
        want.append('EARTHQUAKE' if st[1] >= st[4] and 'TYPE_FLYING' not in sp.types and name not in ('SHEDINJA',) and st[1] >= 85 else
                    'SHADOW_BALL' if st[4] > st[1] and st[4] >= 85 else 'AERIAL_ACE')
    cur = set(learn[name])
    add = sorted(set('MOVE_' + w for w in want if w in tms) - cur)
    if add:
        learn[name] = sorted(cur | set(add))
        log['tm'].append((name, add))
json.dump(learn, open(LEARN, 'w', encoding='utf-8'), indent=2)
open(LEARN, 'a').write('\n')

# ------------------------------------------------------------ egg moves
EGG = 'src/data/pokemon/egg_moves.h'
egg = open(EGG, encoding='utf-8').read()
for name, sp in d.species.items():
    m = re.search(r'\.eggMoveLearnset = (s\w+EggMoveLearnset)', sp.text)
    if not m or name in d.prevo or kind(name, sp) != 'normal' or not sp.types:
        continue
    lst = m.group(1)
    mm = re.search(r'static const u16 %s\[\] = \{\n(.*?)    MOVE_UNAVAILABLE,\n\};' % lst, egg, re.S)
    if not mm:
        continue
    moves = re.findall(r'MOVE_\w+', mm.group(1))
    fin = d.species.get(d.final(name), sp)
    cat = offense(fin.stats if None not in fin.stats else sp.stats)
    lvl = set(x for _, x in changed.get(sp.levelup, d.levelup.get(sp.levelup, [])))
    add = []
    for t in dict.fromkeys(fin.types or sp.types):
        if any(d.moves.get(x, {}).get('type') == t and d.moves[x]['power'] >= 20 for x in moves + add):
            continue
        x = pick(t, cat, 'mid', fin.name + 'egg', set(moves) | lvl | set(add))
        if x:
            add.append(x)
    if add:
        body = mm.group(1) + ''.join('    %s,\n' % x for x in add)
        egg = egg[:mm.start(1)] + body + egg[mm.end(1):]
        log['egg'].append((name, add))
open(EGG, 'w', encoding='utf-8').write(egg)

# ------------------------------------------------------------ write
d.save()
s = open(LEVELUP, encoding='utf-8').read()
for lst, entries in changed.items():
    m = re.search(r'(static const struct LevelUpMove %s\[\] = \{\n)(.*?)(\n?LEVEL_UP_END\n\};)' % lst, s, re.S)
    assert m, lst
    body = '\n'.join('    LEVEL_UP_MOVE(%2d, %s),' % e for e in entries)
    s = s[:m.start(2)] + body + '\n' + s[m.start(3):].lstrip('\n')
open(LEVELUP, 'w', encoding='utf-8').write(s)

for k, v in log.items():
    print(k, len(v))
json.dump(log, open(sys.argv[1] if len(sys.argv) > 1 else '/tmp/rebalance3_log.json', 'w'), ensure_ascii=False, indent=0)
