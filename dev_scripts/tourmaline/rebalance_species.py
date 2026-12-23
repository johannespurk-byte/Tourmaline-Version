# Tourmaline: rebalance every Pokémon. Run from the repository root.
#  - weak fully evolved Pokémon get more base stats (BST below 525 moves 3/4 of the way to 525)
#  - new types where they make sense (Noivern Sound/Flying, Luvdisc Water/Fairy, Absol Dark/Fairy ...)
#  - empty second ability slots get a fitting new Tourmaline ability
#  - every fully evolved Pokémon gets a strong STAB move of each of its types plus themed moves
#  - trade evolutions become level evolutions, very late evolution levels come down
import hashlib
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from species_lib import Data, STATS

d = Data()
log = {'stats': [], 'types': [], 'abilities': [], 'moves': [], 'evos': []}

# ---------------------------------------------------------------- types
TYPES = {
    'NOIBAT': ('SOUND', 'FLYING'), 'NOIVERN': ('SOUND', 'FLYING'),
    'LUVDISC': ('WATER', 'FAIRY'),
    'ABSOL': ('DARK', 'FAIRY'), 'ABSOL_MEGA': ('DARK', 'FAIRY'),
    'BEAUTIFLY': ('BUG', 'FAIRY'),
    'VOLBEAT': ('BUG', 'ELECTRIC'), 'ILLUMISE': ('BUG', 'FAIRY'),
    'LUXIO': ('ELECTRIC', 'DARK'), 'LUXRAY': ('ELECTRIC', 'DARK'),
    'HOOTHOOT': ('PSYCHIC', 'FLYING'), 'NOCTOWL': ('PSYCHIC', 'FLYING'),
    'PINSIR': ('BUG', 'FIGHTING'),
    'GLALIE': ('ICE', 'DARK'),
    'LOPUNNY': ('NORMAL', 'FIGHTING'),
    'DELCATTY': ('NORMAL', 'FAIRY'),
    'CHINGLING': ('PSYCHIC', 'SOUND'), 'CHIMECHO': ('PSYCHIC', 'SOUND'),
    'SPINDA': ('NORMAL', 'FIGHTING'),
    'LEDYBA': ('BUG', 'FIGHTING'), 'LEDIAN': ('BUG', 'FIGHTING'),
    'SUNKERN': ('GRASS', 'FIRE'), 'SUNFLORA': ('GRASS', 'FIRE'),
    'BONSLY': ('ROCK', 'GRASS'), 'SUDOWOODO': ('ROCK', 'GRASS'),
    'WOOBAT': ('PSYCHIC', 'SOUND'), 'SWOOBAT': ('PSYCHIC', 'SOUND'),
    'DUNSPARCE': ('NORMAL', 'DRAGON'), 'DUDUNSPARCE_TWO_SEGMENT': ('NORMAL', 'DRAGON'),
    'DUDUNSPARCE_THREE_SEGMENT': ('NORMAL', 'DRAGON'),
    'FARFETCHD': ('GRASS', 'FLYING'),
    'DELIBIRD': ('ICE', 'FAIRY'),
    'CASTFORM_NORMAL': ('NORMAL', 'FLYING'),
    'SEAKING': ('WATER', 'FAIRY'),
    'MASQUERAIN': ('BUG', 'WATER'),
    'KECLEON': ('NORMAL', 'DARK'),
    'FURRET': ('NORMAL', 'FIGHTING'),
    'WHISCASH': ('WATER', 'ELECTRIC'),
    'MIGHTYENA': ('DARK', 'FIGHTING'),
    'LINOONE': ('NORMAL', 'DARK'),
    'GRUMPIG': ('PSYCHIC', 'FAIRY'),
    'TORKOAL': ('FIRE', 'ROCK'),
    'BANETTE': ('GHOST', 'DARK'),
    'CHATOT': ('SOUND', 'FLYING'),
    'MILTANK': ('NORMAL', 'FAIRY'),
    'KANGASKHAN': ('NORMAL', 'FIGHTING'),
    'PURUGLY': ('NORMAL', 'DARK'),
    'PACHIRISU': ('ELECTRIC', 'FAIRY'),
    'BIBAREL': ('NORMAL', 'WATER'),
}

# ---------------------------------------------------------------- stats
SKIP_STATS = {'WISHIWASHI_SOLO', 'SHEDINJA', 'DITTO', 'PALAFIN_ZERO', 'ZYGARDE_10', 'ZYGARDE_50'}
STAT_OVERRIDE = {
    #               HP  Atk  Def  Spe  SpA  SpD
    'LUVDISC':    (80,  45,  80, 110, 100,  95),
    'DELIBIRD':   (75, 100,  70, 110,  85,  70),
    'SPINDA':     (80, 100,  80,  85,  80,  75),
    'BEEDRILL':   (75, 125,  50, 115,  45,  85),
    'BUTTERFREE': (75,  45,  60, 100, 110,  95),
    'BEAUTIFLY':  (70,  50,  60,  95, 115,  95),
    'DUSTOX':     (75,  50,  85,  80,  80, 115),
    'FARFETCHD':  (70, 115,  70,  95,  60,  70),
    'NOIVERN':    (85,  70,  80, 123, 107,  85),
    'ABSOL':      (70, 130,  60,  85,  80,  60),
    'CHIMECHO':   (85,  50,  80,  70, 110, 105),
    'CASTFORM_NORMAL': (80, 70, 70, 90, 95, 70),
}
CAP = 150


def buff(stats, target):
    total = sum(stats)
    if total >= target:
        return list(stats)
    deficit = target - total
    hp, atk, de, spe, spa, spd = stats
    w = [max(v, 20) ** 1.3 for v in stats]
    if atk >= spa:
        w[4] *= 0.3
    else:
        w[1] *= 0.3
    new = list(stats)
    for _ in range(6):
        room = [i for i in range(6) if new[i] < CAP]
        if deficit <= 0 or not room:
            break
        ws = sum(w[i] for i in room)
        add = [0] * 6
        for i in room:
            add[i] = min(CAP - new[i], int(deficit * w[i] / ws))
        for i in room:
            new[i] += add[i]
        deficit = target - sum(new)
        if deficit and all(a == 0 for a in add):
            best = max(room, key=lambda i: w[i])
            new[best] += deficit
            deficit = 0
    return new


for name, sp in d.species.items():
    st = sp.stats
    if None in st:
        continue
    if name in STAT_OVERRIDE:
        new = list(STAT_OVERRIDE[name])
        # keep forms in step: Castform forms share the stats
    elif sp.special or sp.evolutions or name in SKIP_STATS or name.startswith('CASTFORM'):
        continue
    else:
        bst = sum(st)
        if bst >= 525:
            continue
        new = buff(st, int(round(525 - (525 - bst) * 0.25)))
    if new != st:
        sp.set_stats(new)
        log['stats'].append((name, sum(st), sum(new)))
for form in ('CASTFORM_RAINY', 'CASTFORM_SNOWY', 'CASTFORM_SUNNY'):
    if form in d.species:
        d.species[form].set_stats(STAT_OVERRIDE['CASTFORM_NORMAL'])

for name, types in TYPES.items():
    sp = d.species.get(name)
    if not sp or sp.types is None:
        print('type skip', name)
        continue
    old = sp.types
    sp.set_types(['TYPE_' + t for t in types])
    log['types'].append((name, '/'.join(t[5:] for t in old), '/'.join(types)))

# ---------------------------------------------------------------- abilities
P, S, D = 0, 1, 2
POOL = {
    'NORMAL':   (['PURE_FORCE', 'FULL_VIGOR', 'BRAWN', 'LAST_STAND'], ['PURE_FORCE', 'CLEAR_MIND', 'MYSTIC_AURA'], ['THICK_HIDE', 'REGROWTH', 'STUBBORN']),
    'FIRE':     (['KINDLING', 'EMBER_TOUCH', 'SEARING_BLADE', 'SUN_STRENGTH'], ['KINDLING', 'SOLAR_CHARGE', 'FIERY_WILL'], ['THERMAL_SKIN', 'STEAM_HIDE', 'FIRE_CATCHER']),
    'WATER':    (['TIDAL_HEART', 'RIPTIDE', 'STORM_RAGE'], ['TIDAL_HEART', 'STORM_MIND', 'RIPTIDE'], ['RAIN_VEIL', 'SWAMP_HIDE', 'STEAM_HIDE']),
    'GRASS':    (['VERDANT_HEART', 'MEADOW_RUSH', 'LEAF_CATCHER'], ['VERDANT_HEART', 'LEAF_CATCHER', 'SOLAR_CHARGE'], ['REGROWTH', 'SUN_BATHER', 'SWAMP_HIDE']),
    'ELECTRIC': (['OVERCHARGE', 'SHOCK_TOUCH', 'LIVE_WIRE', 'THUNDER_FIST'], ['OVERCHARGE', 'CONDUCTOR', 'LIVE_WIRE'], ['GROUNDING', 'STEADY_NERVES']),
    'ICE':      (['FROST_HEART', 'FROST_FURY', 'COLD_SNAP', 'FROST_TOUCH'], ['FROST_HEART', 'PERMAFROST', 'ICE_CATCHER'], ['WINTER_COAT', 'SNOW_MANTLE', 'FROST_BODY', 'FROST_ARMOR']),
    'FIGHTING': (['MARTIAL_SPIRIT', 'IRON_WILL', 'FIRST_STRIKE', 'THUNDER_FIST', 'COUNTERFORCE'], ['MARTIAL_SPIRIT', 'IRON_WILL'], ['ROCK_HIDE', 'IRON_HIDE', 'STUBBORN']),
    'POISON':   (['VENOM_GLAND', 'VENOM_JAWS', 'VENOM_TIP', 'TOXIC_RAGE'], ['VENOM_GLAND', 'VENOM_SIPHON', 'TOXIC_RAGE'], ['ANTIDOTE', 'TOXIN_SPINES', 'CORROSIVE_SKIN', 'ANTIBODIES']),
    'GROUND':   (['BEDROCK_POWER', 'LANDSLIDE', 'TERRALATE'], ['BEDROCK_POWER', 'SAND_SAGE'], ['SAND_FORTRESS', 'SAND_ARMOR', 'SHOCK_ABSORBER', 'SAND_BATHER']),
    'FLYING':   (['SKY_LORD', 'UPDRAFT', 'MOMENTUM'], ['SKY_LORD', 'GALE_FORCE', 'WIND_CATCHER'], ['HARD_SHELL', 'WIND_CATCHER']),
    'PSYCHIC':  (['PSI_FOCUS', 'MIND_SURGE'], ['PSI_FOCUS', 'MIND_SURGE', 'MIND_MENACE', 'MIND_RUSH'], ['MIND_WARD', 'MIND_SHIELD', 'INNER_CALM', 'DEEP_CALM']),
    'BUG':      (['HIVE_MIND', 'SKITTER', 'BARRAGE'], ['HIVE_MIND', 'DANCE_FEVER'], ['HARD_SHELL', 'STICKY_SLIME']),
    'ROCK':     (['BEDROCK', 'PETRILATE', 'ROCK_CATCHER'], ['BEDROCK', 'SAND_SAGE'], ['ROCK_HIDE', 'RUBBLE_ARMOR', 'STURDY_SHELL', 'SAND_FORTRESS']),
    'GHOST':    (['SPECTRAL_HEART', 'PHANTOM_STEP', 'PHANTOM_RAGE'], ['SPECTRAL_HEART', 'HAUNTED', 'PHANTOM_RAGE', 'HEX_GLARE'], ['SOUL_EATER', 'MIND_WARD', 'DIZZY_BODY']),
    'DRAGON':   (['WYRM_FURY', 'RAGE_MODE'], ['WYRM_FURY', 'DESPERATION'], ['MYTHIC_HIDE', 'DRAGON_EATER']),
    'DARK':     (['SHADOW_HEART', 'NIGHT_FURY', 'AMBUSHER', 'CRUSHING_GLARE'], ['SHADOW_HEART', 'NIGHT_FURY', 'DREAD_AURA'], ['SHADOW_EATER', 'HEX_GLARE']),
    'STEEL':    (['FORGE_HEART', 'METALLIZE', 'BRAWN'], ['FORGE_HEART', 'ARCANE_POWER'], ['STURDY_SHELL', 'METAL_EATER', 'CONQUEROR']),
    'FAIRY':    (['FAE_HEART', 'FAE_SPITE', 'FAE_STEP'], ['FAE_HEART', 'FAE_FURY', 'FAE_STEP'], ['MYTHIC_HIDE', 'MIST_BLOOM', 'HOLY_LIGHT']),
    'SOUND':    (['RESONANCE', 'DAZE_TOUCH', 'CRESCENDO'], ['RESONANCE', 'CRESCENDO', 'DEAFENING', 'OVERTURE'], ['EARMUFFS', 'RINGING_BODY', 'ECHO_EATER']),
}
ABILITY_OVERRIDE = {
    'BEEDRILL': ('SWARM', 'SPEARHEAD', 'VENOM_TIP'),
    'LUVDISC': ('SWIFT_SWIM', 'FAE_HEART', 'HYDRATION'),
    'ABSOL': ('SUPER_LUCK', 'WEAK_SPOT', 'JUSTIFIED'),
    'NOIBAT': ('RESONANCE', 'INFILTRATOR', 'DEAFENING'),
    'NOIVERN': ('RESONANCE', 'INFILTRATOR', 'DEAFENING'),
    'BUTTERFREE': ('COMPOUND_EYES', 'DANCE_FEVER', 'TINTED_LENS'),
    'BEAUTIFLY': ('SWARM', 'FAE_HEART', 'RIVALRY'),
    'DELIBIRD': ('VITAL_SPIRIT', 'FROST_TOUCH', 'INSOMNIA'),
    'CHIMECHO': ('LEVITATE', 'RESONANCE', 'OVERTURE'),
    'CHINGLING': ('LEVITATE', 'RESONANCE', 'OVERTURE'),
    'SPINDA': ('OWN_TEMPO', 'DIZZY_TOUCH', 'CONTRARY'),
    'FARFETCHD': ('KEEN_EYE', 'SEARING_BLADE', 'DEFIANT'),
    'LEDIAN': ('SWARM', 'THUNDER_FIST', 'IRON_FIST'),
    'SUNFLORA': ('CHLOROPHYLL', 'SOLAR_POWER', 'SOLAR_CHARGE'),
    'SUDOWOODO': ('STURDY', 'ROCK_HIDE', 'RATTLED'),
    'VOLBEAT': ('ILLUMINATE', 'LIVE_WIRE', 'PRANKSTER'),
    'ILLUMISE': ('OBLIVIOUS', 'FAE_HEART', 'PRANKSTER'),
    'LOPUNNY': ('CUTE_CHARM', 'FIRST_STRIKE', 'LIMBER'),
    'GLALIE': ('INNER_FOCUS', 'FROST_FURY', 'MOODY'),
    'PINSIR': ('MOLD_BREAKER', 'MARTIAL_SPIRIT', 'MOXIE'),
    'NOCTOWL': ('INSOMNIA', 'PSI_FOCUS', 'TINTED_LENS'),
    'LUXRAY': ('RIVALRY', 'INTIMIDATE', 'NIGHT_FURY'),
    'SWOOBAT': ('UNAWARE', 'RESONANCE', 'SIMPLE'),
    'KECLEON': ('COLOR_CHANGE', 'AMBUSHER', 'PROTEAN'),
    'CASTFORM_NORMAL': ('FORECAST', 'WEATHER_RIDER', 'CLOUD_NINE'),
    'WOBBUFFET': ('SHADOW_TAG', 'STUBBORN', 'TELEPATHY'),
    'DUSTOX': ('SHIELD_DUST', 'TOXIN_SPINES', 'COMPOUND_EYES'),
    'MASQUERAIN': ('INTIMIDATE', 'STORM_MIND', 'UNNERVE'),
}
existing = set(re.findall(r'ABILITY_(\w+)', open('include/constants/abilities.h').read()))


def role(stats):
    hp, atk, de, spe, spa, spd = stats
    if (hp + de + spd) / 3 > max(atk, spa) * 1.15:
        return D
    return P if atk >= spa else S


for name, sp in d.species.items():
    ab = sp.abilities
    if ab is None or len(ab) != 3:
        continue
    if name in ABILITY_OVERRIDE:
        new = ['ABILITY_' + a for a in ABILITY_OVERRIDE[name]]
        assert all(a[8:] in existing for a in new), name
        sp.set_abilities(new)
        log['abilities'].append((name, ab[1], new[1]))
        continue
    if sp.special or ab[1] != 'ABILITY_NONE':
        continue
    final = d.species.get(d.final(name), sp)
    if final.name in ABILITY_OVERRIDE:
        new = ['ABILITY_' + a for a in ABILITY_OVERRIDE[final.name]]
        sp.set_abilities(new)
        log['abilities'].append((name, ab[1], new[1]))
        continue
    st, types = final.stats, final.types
    if None in st or not types:
        continue
    r = role(st)
    cands = []
    for t in types:
        for a in POOL.get(t[5:], ((), (), ()))[r]:
            if a not in cands and a in existing:
                cands.append(a)
    if not cands:
        continue
    pick = cands[int(hashlib.md5(final.name.encode()).hexdigest(), 16) % len(cands)]
    sp.set_abilities([ab[0], 'ABILITY_' + pick, ab[2]])
    log['abilities'].append((name, ab[1], 'ABILITY_' + pick))

# ---------------------------------------------------------------- moves
STAB = {
    'NORMAL':   ('MOVE_BODY_SLAM', 'MOVE_HYPER_VOICE'),
    'FIRE':     ('MOVE_FLARE_BLITZ', 'MOVE_FLAMETHROWER'),
    'WATER':    ('MOVE_LIQUIDATION', 'MOVE_SURF'),
    'GRASS':    ('MOVE_LEAF_BLADE', 'MOVE_ENERGY_BALL'),
    'ELECTRIC': ('MOVE_WILD_CHARGE', 'MOVE_THUNDERBOLT'),
    'ICE':      ('MOVE_ICICLE_CRASH', 'MOVE_ICE_BEAM'),
    'FIGHTING': ('MOVE_CLOSE_COMBAT', 'MOVE_AURA_SPHERE'),
    'POISON':   ('MOVE_POISON_JAB', 'MOVE_SLUDGE_BOMB'),
    'GROUND':   ('MOVE_HIGH_HORSEPOWER', 'MOVE_EARTH_POWER'),
    'FLYING':   ('MOVE_DRILL_PECK', 'MOVE_AIR_SLASH'),
    'PSYCHIC':  ('MOVE_ZEN_HEADBUTT', 'MOVE_PSYCHIC'),
    'BUG':      ('MOVE_X_SCISSOR', 'MOVE_BUG_BUZZ'),
    'ROCK':     ('MOVE_STONE_EDGE', 'MOVE_POWER_GEM'),
    'GHOST':    ('MOVE_SHADOW_CLAW', 'MOVE_SHADOW_BALL'),
    'DRAGON':   ('MOVE_DRAGON_CLAW', 'MOVE_DRAGON_PULSE'),
    'DARK':     ('MOVE_CRUNCH', 'MOVE_DARK_PULSE'),
    'STEEL':    ('MOVE_IRON_HEAD', 'MOVE_FLASH_CANNON'),
    'FAIRY':    ('MOVE_PLAY_ROUGH', 'MOVE_MOONBLAST'),
}


def best_auto(typ, cat):
    best = None
    for m, info in d.moves.items():
        if info['type'] != typ or info['cat'] != cat or info['effect'] != 'EFFECT_HIT':
            continue
        if not (75 <= info['power'] <= 100) or info['acc'] < 90:
            continue
        if best is None or info['power'] > d.moves[best]['power']:
            best = m
    return best


STAB['SOUND'] = (best_auto('TYPE_SOUND', 'DAMAGE_CATEGORY_PHYSICAL') or 'MOVE_BODY_SLAM',
                 best_auto('TYPE_SOUND', 'DAMAGE_CATEGORY_SPECIAL') or 'MOVE_HYPER_VOICE')
print('Sound STAB:', STAB['SOUND'])

THEMED = {
    'BEEDRILL': [(30, 'ATTACK_ORDER'), (45, 'U_TURN')],
    'BUTTERFREE': [(36, 'QUIVER_DANCE'), (42, 'HURRICANE')],
    'BEAUTIFLY': [(34, 'QUIVER_DANCE'), (40, 'MOONBLAST'), (44, 'DRAINING_KISS')],
    'DUSTOX': [(34, 'QUIVER_DANCE'), (40, 'SLUDGE_BOMB')],
    'VIVILLON_MEADOW': [(40, 'MOONBLAST')],
    'LUVDISC': [(25, 'DRAINING_KISS'), (35, 'MOONBLAST'), (40, 'CALM_MIND'), (45, 'SCALD')],
    'ABSOL': [(35, 'PLAY_ROUGH'), (42, 'SPIRIT_BREAK'), (48, 'SUCKER_PUNCH')],
    'NOIVERN': [(1, 'BOOMBURST'), (48, 'HURRICANE')],
    'NOIBAT': [(32, 'BOOMBURST')],
    'DELIBIRD': [(25, 'ICE_SHARD'), (35, 'PLAY_ROUGH'), (40, 'BRAVE_BIRD'), (45, 'ICICLE_CRASH')],
    'FARFETCHD': [(30, 'LEAF_BLADE'), (38, 'SWORDS_DANCE'), (45, 'BRAVE_BIRD')],
    'LEDIAN': [(30, 'DRAIN_PUNCH'), (36, 'MACH_PUNCH'), (42, 'LUNGE')],
    'ARIADOS': [(35, 'STICKY_WEB'), (40, 'POISON_JAB'), (45, 'FIRST_IMPRESSION')],
    'SUNFLORA': [(30, 'FLAMETHROWER'), (40, 'EARTH_POWER'), (45, 'SOLAR_BEAM')],
    'CHATOT': [(40, 'BOOMBURST'), (45, 'HURRICANE')],
    'KRICKETUNE': [(36, 'LUNGE'), (42, 'FIRST_IMPRESSION'), (46, 'SWORDS_DANCE')],
    'MASQUERAIN': [(32, 'QUIVER_DANCE'), (40, 'HYDRO_PUMP'), (44, 'HURRICANE')],
    'VOLBEAT': [(30, 'LUNGE'), (36, 'WILD_CHARGE')],
    'ILLUMISE': [(30, 'MOONBLAST'), (36, 'QUIVER_DANCE')],
    'GLALIE': [(35, 'ICICLE_CRASH'), (40, 'CRUNCH'), (45, 'SUCKER_PUNCH')],
    'PINSIR': [(35, 'CLOSE_COMBAT'), (40, 'X_SCISSOR')],
    'PARASECT': [(30, 'LEECH_LIFE'), (40, 'SEED_BOMB')],
    'LUXRAY': [(35, 'CRUNCH'), (40, 'PLAY_ROUGH')],
    'NOCTOWL': [(30, 'PSYCHIC'), (40, 'CALM_MIND'), (45, 'HURRICANE')],
    'SEAKING': [(30, 'PLAY_ROUGH'), (40, 'WAVE_CRASH')],
    'LOPUNNY': [(35, 'HIGH_JUMP_KICK'), (40, 'CLOSE_COMBAT')],
    'DELCATTY': [(30, 'PLAY_ROUGH'), (40, 'MOONBLAST')],
    'CHIMECHO': [(30, 'BOOMBURST'), (40, 'CALM_MIND')],
    'SPINDA': [(30, 'DRAIN_PUNCH'), (40, 'CLOSE_COMBAT')],
    'SUDOWOODO': [(30, 'WOOD_HAMMER'), (40, 'HORN_LEECH')],
    'CORSOLA': [(30, 'POWER_GEM'), (40, 'RECOVER')],
    'WAILORD': [(40, 'WAVE_CRASH')],
    'RELICANTH': [(40, 'WAVE_CRASH')],
    'SWALOT': [(40, 'SLUDGE_BOMB')],
    'DUNSPARCE': [(30, 'DRAGON_TAIL'), (36, 'COIL')],
    'FURRET': [(30, 'DRAIN_PUNCH'), (40, 'U_TURN')],
    'LINOONE': [(30, 'KNOCK_OFF'), (40, 'CRUNCH')],
    'MIGHTYENA': [(35, 'CLOSE_COMBAT'), (40, 'PLAY_ROUGH')],
    'WHISCASH': [(35, 'WILD_CHARGE'), (40, 'DRAGON_DANCE')],
    'GRUMPIG': [(35, 'MOONBLAST')],
    'TORKOAL': [(35, 'POWER_GEM'), (40, 'STEALTH_ROCK')],
    'BANETTE': [(35, 'KNOCK_OFF'), (40, 'POLTERGEIST')],
    'MILTANK': [(35, 'PLAY_ROUGH')],
    'KANGASKHAN': [(35, 'DRAIN_PUNCH')],
    'PURUGLY': [(35, 'KNOCK_OFF'), (40, 'CRUNCH')],
    'PACHIRISU': [(35, 'PLAY_ROUGH'), (40, 'VOLT_SWITCH')],
    'KECLEON': [(35, 'KNOCK_OFF'), (40, 'SUCKER_PUNCH')],
    'SWOOBAT': [(35, 'BOOMBURST'), (40, 'CALM_MIND')],
    'CASTFORM_NORMAL': [(30, 'HURRICANE'), (40, 'CALM_MIND')],
    'WOBBUFFET': [(30, 'RECOVER')],
    'MAWILE': [(35, 'PLAY_ROUGH'), (40, 'SUCKER_PUNCH')],
    'SABLEYE': [(35, 'KNOCK_OFF'), (40, 'RECOVER')],
    'MEDICHAM': [(36, 'BULLET_PUNCH')],
    'RATICATE': [(30, 'KNOCK_OFF'), (40, 'U_TURN')],
    'PERSIAN': [(35, 'KNOCK_OFF'), (40, 'U_TURN')],
    'CASCOON': [], 'SILCOON': [],
}


def lvl_for(sp):
    return max(30, min(48, sum(sp.stats) // 12))


for name, sp in d.species.items():
    if not sp.levelup or sp.levelup not in d.levelup:
        continue
    for lvl, mv in THEMED.get(name, []):
        if d.add_levelup(sp, lvl, 'MOVE_' + mv):
            log['moves'].append((name, mv, lvl))
        elif 'MOVE_' + mv not in d.moves:
            print('missing move', mv)
    if sp.evolutions or sp.special or name.endswith('_GMAX') or None in sp.stats or not sp.types:
        continue
    hp, atk, de, spe, spa, spd = sp.stats
    cats = []
    if atk >= spa * 0.9:
        cats.append(('DAMAGE_CATEGORY_PHYSICAL', 0))
    if spa >= atk * 0.9:
        cats.append(('DAMAGE_CATEGORY_SPECIAL', 1))
    knows = d.learns(sp)
    for t in dict.fromkeys(sp.types):
        tname = t[5:]
        if tname not in STAB:
            continue
        for cat, idx in cats:
            has = any(d.moves.get(m, {}).get('type') == t and d.moves[m]['cat'] == cat and d.moves[m]['power'] >= 70
                      for m in knows)
            if not has:
                mv = STAB[tname][idx]
                if d.add_levelup(sp, lvl_for(sp), mv):
                    log['moves'].append((name, mv[5:], lvl_for(sp)))

# ---------------------------------------------------------------- evolutions
TRADE_LEVEL = {'ALAKAZAM': 36, 'MACHAMP': 38, 'GOLEM': 38, 'GOLEM_ALOLA': 38, 'GENGAR': 38, 'GIGALITH': 38,
               'CONKELDURR': 38, 'TREVENANT': 36, 'GOURGEIST_AVERAGE': 36, 'GOURGEIST_SMALL': 36,
               'GOURGEIST_LARGE': 36, 'GOURGEIST_SUPER': 36}
LATE = {'DRAGONITE': 50, 'TYRANITAR': 50, 'SALAMENCE': 45, 'HYDREIGON': 54, 'DRAGAPULT': 54, 'BAXCALIBUR': 50,
        'ZWEILOUS': 45, 'DRAKLOAK': 45, 'GARCHOMP': 45, 'GOODRA': 45, 'KOMMO_O': 42, 'VOLCARONA': 50,
        'HAXORUS': 45, 'METAGROSS': 42, 'ARCHALUDON': 45}
for name, sp in d.species.items():
    span = sp.evo_text()
    if not span:
        continue
    a, b = span
    evo = sp.text[a:b]
    new = evo
    for target, lvl in TRADE_LEVEL.items():
        new = new.replace('{EVO_TRADE, 0, SPECIES_%s}' % target, '{EVO_LEVEL, %d, SPECIES_%s}' % (lvl, target))
    # trades with a held item: level up while holding the item instead
    new = re.sub(r'\{EVO_TRADE, 0, (SPECIES_\w+), CONDITIONS\(\{IF_HOLD_ITEM, (ITEM_\w+)\}\)\}',
                 r'{EVO_LEVEL, 0, \1, CONDITIONS({IF_HOLD_ITEM, \2})}', new)
    new = new.replace('{EVO_TRADE, 0, SPECIES_ESCAVALIER, CONDITIONS({IF_TRADE_PARTNER_SPECIES, SPECIES_SHELMET})}',
                      '{EVO_LEVEL, 0, SPECIES_ESCAVALIER, CONDITIONS({IF_SPECIES_IN_PARTY, SPECIES_SHELMET})}, {EVO_ITEM, ITEM_LINKING_CORD, SPECIES_ESCAVALIER}')
    new = new.replace('{EVO_TRADE, 0, SPECIES_ACCELGOR, CONDITIONS({IF_TRADE_PARTNER_SPECIES, SPECIES_KARRABLAST})}',
                      '{EVO_LEVEL, 0, SPECIES_ACCELGOR, CONDITIONS({IF_SPECIES_IN_PARTY, SPECIES_KARRABLAST})}, {EVO_ITEM, ITEM_LINKING_CORD, SPECIES_ACCELGOR}')
    for target, lvl in LATE.items():
        new = re.sub(r'\{EVO_LEVEL, (\d+), SPECIES_%s\}' % target,
                     lambda m: '{EVO_LEVEL, %d, SPECIES_%s}' % (min(int(m.group(1)), lvl), target), new)
    if new != evo:
        sp.text = sp.text[:a] + new + sp.text[b:]
        log['evos'].append((name, re.sub(r'\s+', ' ', new)[24:]))

d.save()
for k, v in log.items():
    print(k, len(v))
import json
json.dump(log, open(sys.argv[1] if len(sys.argv) > 1 else '/tmp/rebalance_log.json', 'w'), ensure_ascii=False, indent=0)
