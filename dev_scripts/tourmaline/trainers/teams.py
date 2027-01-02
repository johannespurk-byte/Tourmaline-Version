"""Tourmaline: chooses moves, abilities, natures and items for the POKeMON of the trainers (used by make_trainers.py)."""
import json
import os
import re
import zlib
from gamedata import load

SPECIES, MOVES, ALIAS = load()
HERE = os.path.dirname(os.path.abspath(__file__))
SETS = json.load(open(os.path.join(HERE, 'sets.json')))
for _a, _b in ALIAS.items():                   # MIMIKYU is MIMIKYU_DISGUISED in the game
    if _a in SETS:
        SETS.setdefault(_b, SETS[_a])
PRE = {}
for _n, _s in SPECIES.items():
    for _k, _p, _t in _s['evo']:
        if _t in SPECIES and _t != _n and not (_n == 'MILCERY'):
            PRE.setdefault(_t, _n)
ITEMS = set(re.findall(r'\bITEM_(\w+)', open('include/constants/items.h').read()))

# ------------------------------------------------------------------ the type chart
CHART = {}
_t = open('src/data/types_info.h').read()
_t = _t[_t.index('const uq4_12_t gTypeEffectivenessTable'):]
_rows = re.findall(r'\[TYPE_(\w+)\]\s*= \{(.*?)\},\n', _t[:_t.index('\n};') + 1])
TYPES = [r[0] for r in _rows]
for _a, _r in _rows:
    for _d, _v in zip(TYPES, _r.split(',')):
        _m = re.search(r'X\((.*?)\)', _v)
        CHART[_a, _d] = float(_m.group(1)) if _m else dict(PSY_RS=2., STL_RS=1., BUG_RS=1., FIR_RS=.5).get(_v.strip(), 1.)


def effect(attack, types):
    r = 1.
    for t in types:
        r *= CHART[attack, t]
    return r


def real(n):
    return ALIAS.get(n, n)


def pick(seed, n):
    """the same choice every time"""
    return zlib.crc32(seed.encode()) % max(n, 1)


# ------------------------------------------------------------------ evolutions
def region(n):
    return n.split('_')[-1] if n.split('_')[-1] in ('ALOLA', 'GALAR', 'HISUI', 'PALDEA', 'ETERNIA') else ''


BABIES = set('PICHU CLEFFA IGGLYBUFF TOGEPI TYROGUE SMOOCHUM ELEKID MAGBY AZURILL WYNAUT BUDEW CHINGLING BONSLY MIME_JR HAPPINY MUNCHLAX RIOLU MANTYKE TOXEL'.split())


def evolve(n, level, seed):
    """what this POKeMON would be at this level; stones and trades count as levels, too"""
    for _ in range(3):
        opts = []
        for kind, par, to in SPECIES[n]['evo']:
            if to not in SPECIES or region(to) != region(n) or to in ('SHEDINJA',) or {'isMegaEvolution', 'isTeraForm'} & set(SPECIES[to]['flags']):
                continue
            if kind == 'EVO_LEVEL' and par.isdigit() and int(par) > 0:
                need = int(par)
            elif kind == 'EVO_LEVEL':
                need = 18 if n in BABIES else 28
            elif 'LINKING_CORD' in par or 'COAT' in par or kind == 'EVO_TRADE':
                need = 38
            else:
                need = 30
            if need <= level and (need, to) not in opts:
                opts.append((need, to))
        if not opts:
            return n
        n = opts[pick(seed + n, len(opts))][1]
    return n


def line(n):
    while n in PRE:
        n = PRE[n]
    return n


# ------------------------------------------------------------------ moves
BAD = set('''MAX_MOVE OHKO SNORE DREAM_EATER FOCUS_PUNCH LAST_RESORT HIDDEN_POWER PSYWAVE BIDE PRESENT FUTURE_SIGHT BEAT_UP SPIT_UP BELCH FLING NATURAL_GIFT SYNCHRONOISE FINAL_GAMBIT PLEDGE
 SKY_DROP SHELL_TRAP STEEL_ROLLER ENDEAVOR TRUMP_CARD PUNISHMENT FALSE_SWIPE FRUSTRATION RETURN SECRET_POWER ROUND ECHOED_VOICE REFLECT_DAMAGE STRUGGLE FAIL_IF_NOT_ARG_TYPE MAX_HP_50_RECOIL HYPERSPACE_FURY
 AURA_WHEEL TERRAIN_PULSE FIXED_PERCENT_DAMAGE UPPER_HAND STORED_POWER REVERSAL FLAIL LASH_OUT RETALIATE ASSURANCE DYNAMAX_DOUBLE_DMG POLTERGEIST BRINE LAST_RESPECTS STEAL_ITEM SMACK_DOWN BEAK_BLAST SPECIES_POWER_OVERRIDE'''.split())
WEAK = dict(TWO_TURNS_ATTACK=.3, SOLAR_BEAM=.3, SEMI_INVULNERABLE=.6, ROLLOUT=.6, FURY_CUTTER=.8, FIRST_TURN_ONLY=.7, SUCKER_PUNCH=.85, RECOIL=.92, RECOIL_IF_MISS=.85, REVENGE=.8, FELL_STINGER=.8,
            POWER_BASED_ON_USER_HP=.7, CHLOROBLAST=.6, DOUBLE_POWER_ON_ARG_STATUS=1.02, HIT_ESCAPE=1.02, KNOCK_OFF=1.25, FOUL_PLAY=1., RAGING_BULL=1., FACADE=.9, HIT_SWITCH_TARGET=.8)
POWER = dict(LOW_KICK=65, GYRO_BALL=65, ELECTRO_BALL=65, HEAT_CRASH=75, FLAIL=40, MAGNITUDE=70, LEVEL_DAMAGE=45, ACROBATICS=80, STORED_POWER=35, RAGE_FIST=60, TRIPLE_KICK=60, WEATHER_BALL=50,
             POWER_BASED_ON_TARGET_HP=70, NATURE_POWER=60, POPULATION_BOMB=90)
NOT = set('''STEEL_BEAM MIND_BLOWN PRISMATIC_LASER ETERNABEAM ROAR_OF_TIME SYNCHRONOISE UPROAR THRASH OUTRAGE PETAL_DANCE RAGING_FURY RAGE CONSTRICT GRASS_PLEDGE FIRE_PLEDGE WATER_PLEDGE TERA_BLAST TERA_STARSTORM
 INFESTATION BIND WRAP CLAMP FURY_ATTACK FURY_SWIPES COMET_PUNCH DOUBLE_SLAP SMELLING_SALTS STRUGGLE_BUG INCINERATE DOOM_DESIRE SECRET_SWORD NIGHTMARE BELLY_DRUM_ SMOG PAY_DAY MUD_SLAP SNORE FALSE_SWIPE HOLD_BACK
 ROCK_SMASH CUT CONFIDE SPLASH HOLD_HANDS CELEBRATE CAPTIVATE ATTRACT STRING_SHOT MIMIC SKETCH TELEPORT BLOCK FLASH DOUBLE_TEAM SWAGGER ENDURE REST SAFEGUARD MIST IMPRISON SPITE CAMOUFLAGE FORESIGHT ODOR_SLEUTH AMNESIA_ STEALTH_ROCK_ SAND_TOMB_ WHIRLPOOL_ MAGMA_STORM_ REVERB'''.split())
# status moves by worth; what the POKeMON can learn first from its list is taken
SETUP = {'PHYSICAL': 'SHELL_SMASH DRAGON_DANCE SHIFT_GEAR VICTORY_DANCE TIDY_UP SWORDS_DANCE COIL BULK_UP HONE_CLAWS HOWL WORK_UP CURSE AGILITY ROCK_POLISH',
         'SPECIAL': 'SHELL_SMASH QUIVER_DANCE TAIL_GLOW NASTY_PLOT CALM_MIND GROWTH WORK_UP CHARGE AGILITY'}
STATUS = 'SPORE SLEEP_POWDER YAWN WILL_O_WISP THUNDER_WAVE STUN_SPORE LEECH_SEED HYPNOSIS SING GRASS_WHISTLE LOVELY_KISS GLARE TOXIC'
HEAL = 'ROOST RECOVER SLACK_OFF SOFT_BOILED MILK_DRINK STRENGTH_SAP SHORE_UP SYNTHESIS MOONLIGHT MORNING_SUN HEAL_ORDER WISH'
EXTRA = 'REFLECT LIGHT_SCREEN TAILWIND_ PROTECT TAUNT ENCORE CONFUSE_RAY CHARM SCREECH FAKE_TEARS SCARY_FACE SUPERSONIC SWEET_KISS LEER GROWL TAIL_WHIP DEFENSE_CURL HARDEN DISABLE SAND_ATTACK SMOKESCREEN STRING_SHOT'
USEFUL = 'ENCORE TAUNT CONFUSE_RAY REFLECT LIGHT_SCREEN CHARM SCREECH FAKE_TEARS METAL_SOUND SCARY_FACE SWEET_KISS SUPERSONIC'
SLEEP = set('SPORE SLEEP_POWDER YAWN HYPNOSIS SING GRASS_WHISTLE LOVELY_KISS DARK_VOID'.split())
SET_NOT = set('''BATON_PASS SLEEP_TALK REST TRICK SWITCHEROO HEALING_WISH MEMENTO EXPLOSION SELF_DESTRUCT PERISH_SONG TELEPORT HEAL_BELL AROMATHERAPY HIDDEN_POWER NATURAL_GIFT DESTINY_BOND ENDURE COUNTER MIRROR_COAT
 HEALING_WISH LUNAR_DANCE WISH FINAL_GAMBIT COPYCAT TRICK_ROOM METRONOME FOCUS_PUNCH FUTURE_SIGHT STEEL_BEAM PURSUIT RAIN_DANCE SUNNY_DAY HAIL SANDSTORM GRAVITY MAGIC_COAT PSYCH_UP SKILL_SWAP HELPING_HAND ALLY_SWITCH AFTER_YOU
 OUTRAGE BIND POLTERGEIST SOLAR_BEAM BELLY_DRUM TAILWIND ENDEAVOR BUG_BITE_ DEFOG WHIRLWIND ROAR HAZE CLEAR_SMOG STICKY_WEB_ TOXIC_SPIKES_ QUICK_GUARD WIDE_GUARD FOLLOW_ME RAGE_POWDER PSYCHIC_TERRAIN_ BESTOW FLING'''.split())


# the moves that only this game has
NEW = set(re.findall(r"\bM\('([A-Z_0-9]+)', '", open('dev_scripts/tourmaline/moves_v2_data.py', encoding='utf-8').read()))


def lineage(n):
    out = [n]
    while out[-1] in PRE:
        out.append(PRE[out[-1]])
    return out


def cap(level, mode):
    """how strong the moves may be that do not come from the level; EXTREME only holds back in the very first battles"""
    if mode == 'Extreme':
        return 50 if level < 8 else 65 if level < 12 else 80 if level < 15 else 999
    for l, p in ((8, 45), (10, 55), (14, 60), (18, 70), (24, 80), (32, 90), (40, 95)):
        if level < l:
            return p + (10 if mode == 'Hard' else 0)
    return 999


def legal(n, level, mode):
    out, c = set(), cap(level, mode)
    for i, k in enumerate(lineage(n)):
        s = SPECIES[k]
        # the new moves of the game a bit earlier than usual: trainers like to show them
        out |= {m for l, m in s['level'] if l <= level or m in NEW and l <= level + 12 and m in MOVES and rough(MOVES[m]) <= c + 5}
        extra = set(s['teach']) | set(s['egg'])
        if mode == 'Extreme':
            extra |= {m for l, m in s['level']} if i == 0 else set()
        for m in extra:
            v = MOVES.get(m)
            if v and (v['cat'] != 'STATUS' and rough(v) <= c or v['cat'] == 'STATUS' and (level >= (14 if mode == 'Normal' else 10))):
                out.add(m)
    return {m for m in out if m in MOVES and m not in NOT and MOVES[m]['effect'] not in BAD and 'explosion' not in MOVES[m]['flags'] and 'RECHARGE' not in MOVES[m]['side']}


def rough(v):
    p = POWER.get(v['effect'], v['power'])
    if 'multiHit' in v['flags']:
        p *= 3
    return p * max(v['strikes'], 1)


def worth(n, m, ability=''):
    """how much damage a move of this POKeMON does, about"""
    s, v = SPECIES[n], MOVES[m]
    if v['cat'] == 'STATUS':
        return 0
    p = rough(v)
    if v['effect'] == 'LEVEL_DAMAGE':
        return 40
    atk, spa = s['stats'][1], s['stats'][3]
    if ability in ('HUGE_POWER', 'PURE_POWER'):
        atk *= 2
    if ability == 'TECHNICIAN' and p <= 60:
        p *= 1.5
    if ability == 'SKILL_LINK' and 'multiHit' in v['flags']:
        p *= 1.6
    use = atk if v['cat'] == 'PHYSICAL' else spa
    if v['effect'] == 'BODY_PRESS':
        use = s['stats'][2]
    if v['effect'] == 'FOUL_PLAY':
        use = 85
    r = p * (use / max(atk, spa)) ** 2.1
    a = (v['acc'] or 100) / 100
    r *= a * (a if a < .86 else 1) * WEAK.get(v['effect'], 1)
    if v['type'] in s['types']:
        r *= 1.5
    if v['selfHit'] and 'STAT_MINUS' in v['side']:
        r *= .85
    if v['prio'] > 0:
        r *= 1.25
    return r


def fresh(n, moves, can, given, seed, ability):
    """in every second place one of the new moves of the game, where it is about as good as the old one"""
    out = list(moves)
    for i, m in enumerate(out):
        if m in given or m in NEW or MOVES[m]['cat'] == 'STATUS' or pick(n + m + seed, 3) == 0:
            continue
        new = [x for x in sorted(can) if x in NEW and x not in out and MOVES[x]['type'] == MOVES[m]['type'] and worth(n, x, ability) >= .85 * worth(n, m, ability)]
        if new:
            out[i] = new[pick(seed + n + m, len(new))]
    return out


def select(n, level, mode, ability, taken=(), given=(), doubles=False):
    """four moves that fit together; given: these are set"""
    s, can = SPECIES[n], legal(n, level, mode)
    out = [m for m in given if m in MOVES][:4]
    hits = sorted((m for m in can if MOVES[m]['cat'] != 'STATUS'), key=lambda m: (-worth(n, m, ability), m))
    phys = max((worth(n, m, ability) for m in hits if MOVES[m]['cat'] == 'PHYSICAL'), default=0)
    spec = max((worth(n, m, ability) for m in hits if MOVES[m]['cat'] == 'SPECIAL'), default=0)
    main = 'PHYSICAL' if phys >= spec else 'SPECIAL'
    best = worth(n, hits[0], ability) if hits else 0

    def have():
        return {MOVES[m]['type'] for m in out if MOVES[m]['cat'] != 'STATUS'}

    for t in sorted(s['types'], key=lambda t: -max([worth(n, m, ability) for m in hits if MOVES[m]['type'] == t] or [0])):
        for m in hits:
            if len(out) < 4 and MOVES[m]['type'] == t and t not in have() and worth(n, m, ability) > .4 * best:
                out.append(m)
                break
    if not have() and hits:
        out.append(hits[0])

    def cover():
        """the attack that adds most to what the others can already hit"""
        known, b = have(), None
        for m in hits:
            if m in out or MOVES[m]['type'] in known or worth(n, m, ability) < .3 * best:
                continue
            new = 0
            for d in TYPES:
                if d not in ('NONE', 'MYSTERY', 'STELLAR'):
                    old = max((CHART[k, d] for k in known), default=0)
                    new += max(0, CHART[MOVES[m]['type'], d] - old) * (1.6 if old < 1 else 1)
            v = worth(n, m, ability) * (1 + .13 * new)
            if b is None or v > b[0]:
                b = (v, m)
        return b and b[1]

    # one helping move: sets up if it hits hard, else spreads a status or heals
    bulk = s['stats'][0] + s['stats'][2] + s['stats'][4]
    hard = max(s['stats'][1], s['stats'][3])
    order = SETUP[main].split() if level >= 16 or mode == 'Extreme' else []
    if ability in ('GORILLA_TACTICS',):
        order = []
    elif hard < 75 or (bulk > 270 and hard < 100):
        order = STATUS.split() + HEAL.split() + order
    else:
        order = order[:7] + STATUS.split()[:-1] + order[7:]
    if mode == 'Normal' and pick(n + str(level), 3) == 0:
        order = STATUS.split()[:-1] + order
    helpers = [m for m in order if m in can and m not in out and not (m in SLEEP and 'sleep' in taken)
                   and not (m == 'TOXIC' and (level < 20 or bulk < 250)) and not (m == 'CURSE' and 'GHOST' in s['types'])]
    helper = helpers[pick(n + mode + str(level), min(len(helpers), 3))] if helpers else None      # not always THUNDER WAVE
    if len(out) < 4 and helper and not any(MOVES[m]['cat'] == 'STATUS' for m in out):
        c = cover() if len(have()) < 2 else None
        if c and len(out) < 3:
            out.append(c)
        out.append(helper)
    while len(out) < 4:
        c = cover()
        if not c:
            break
        out.append(c)
    # what is left: a new type, then one more helping move, then something of a type it already has, last LEER and the like
    kinds = lambda: {MOVES[m]['type'] for m in out if MOVES[m]['cat'] != 'STATUS'}
    solid = [m for m in hits if rough(MOVES[m]) >= 35 and worth(n, m, ability) > .2 * best]
    helping = [m for m in USEFUL.split() + STATUS.split() if m in can]
    if role(n, out, ability)[0] == 'SPECIAL':
        helping = [m for m in helping if m != 'SCREECH']
    else:
        helping = [m for m in helping if m not in ('FAKE_TEARS', 'METAL_SOUND')]
    for group in ('new', 'help', 'strong', 'prio', 'rest'):
        for m in dict(new=solid, help=helping, strong=[m for m in hits if worth(n, m, ability) > .45 * best], prio=[m for m in hits if MOVES[m]['prio'] > 0],
                      rest=EXTRA.split() + STATUS.split() + hits + sorted(can))[group]:
            if len(out) >= 4 or m not in can or m in out:
                continue
            if m in SLEEP and ('sleep' in taken or SLEEP & set(out)) or m == 'TOXIC' and level < 20:
                continue
            status = [x for x in out if MOVES[x]['cat'] == 'STATUS']
            if group == 'new' and MOVES[m]['type'] in kinds() or group == 'help' and len(status) >= 2 or group == 'help' and MOVES[m]['effect'] in [MOVES[x]['effect'] for x in status]:
                continue
            if group == 'help' and MOVES[m]['effect'] == 'NON_VOLATILE_STATUS' and any(MOVES[x]['effect'] == 'NON_VOLATILE_STATUS' for x in status):
                continue
            if group == 'rest' and MOVES[m]['cat'] == 'STATUS' and m not in EXTRA and m not in STATUS and len(can) > 5 and m not in order:
                continue
            out.append(m)
    if len(out) < 4:                              # very low levels: weak moves the line learns at some time or from somebody
        more = {m for k in lineage(n) for m in [x for l, x in SPECIES[k]['level']] + SPECIES[k]['teach'] + SPECIES[k]['egg'] if m in MOVES and m not in NOT and MOVES[m]['effect'] not in BAD}
        out += [m for m in sorted((m for m in more if MOVES[m]['cat'] != 'STATUS' and rough(MOVES[m]) <= 45), key=lambda m: (-worth(n, m, ability) * (.5 if MOVES[m]['type'] in have() else 1), m)) + [m for m in EXTRA.split() if m in more] if m not in out]
    for m in sorted(can):
        if len(out) < 4 and m not in out:
            out.append(m)
    return fresh(n, list(dict.fromkeys(out))[:4], [m for m in can if m not in given], given, str(level) + mode, ability)


# ------------------------------------------------------------------ abilities, natures, items
RATING = {}
for _r, _l in {
    5: 'HUGE_POWER PURE_POWER DROUGHT DRIZZLE SPEED_BOOST PROTEAN LIBERO MAGIC_GUARD PARENTAL_BOND SHADOW_TAG CONTRARY_ GORILLA_TACTICS WATER_BUBBLE FUR_COAT ICE_SCALES IMPOSTER WONDER_GUARD POISON_HEAL',
    4.5: 'REGENERATOR MULTISCALE SAND_STREAM SNOW_WARNING ADAPTABILITY MAGIC_BOUNCE PRANKSTER INTIMIDATE TOUGH_CLAWS SHEER_FORCE LEVITATE SERENE_GRACE ARENA_TRAP PIXILATE AERILATE REFRIGERATE GALVANIZE BEAST_BOOST DISGUISE FLUFFY TRANSISTOR DRAGONS_MAW PUNK_ROCK SHARPNESS SUPREME_OVERLORD GOOD_AS_GOLD PURIFYING_SALT',
    4: 'TECHNICIAN GUTS MOXIE MOLD_BREAKER FLASH_FIRE WATER_ABSORB VOLT_ABSORB SAP_SIPPER STORM_DRAIN LIGHTNING_ROD MOTOR_DRIVE EARTH_EATER WELL_BAKED_BODY THICK_FAT FILTER SOLID_ROCK TINTED_LENS SKILL_LINK UNAWARE IRON_FIST STRONG_JAW MEGA_LAUNCHER NO_GUARD COMPOUND_EYES STURDY NATURAL_CURE TOXIC_DEBRIS ELECTRIC_SURGE GRASSY_SURGE PSYCHIC_SURGE MISTY_SURGE TRACE STAMINA ROUGH_SKIN IRON_BARBS STEELWORKER STAKEOUT DARK_AURA FAIRY_AURA DEFIANT COMPETITIVE SHADOW_SHIELD GUARD_DOG',
    3.5: 'DRY_SKIN CLEAR_BODY MARVEL_SCALE DOWNLOAD RECKLESS SCRAPPY JUSTIFIED STATIC FLAME_BODY EFFECT_SPORE POISON_POINT INFILTRATOR UNBURDEN HUSTLE WEAK_ARMOR ANALYTIC BERSERK SYNCHRONIZE MUMMY CURSED_BODY SHED_SKIN GOOEY TANGLING_HAIR WATER_VEIL EFFECT_SPORE HARVEST SHIELD_DUST SNIPER POISON_TOUCH WIND_RIDER CUD_CHEW RATTLED_ SIMPLE MAGNET_PULL LONG_REACH OWN_TEMPO_',
    3: 'SWARM BLAZE TORRENT OVERGROW CLOUD_NINE VITAL_SPIRIT INSOMNIA LIMBER IMMUNITY INNER_FOCUS PRESSURE SOUNDPROOF AFTERMATH CUTE_CHARM BIG_PECKS_ AIR_LOCK STEADFAST LIQUID_OOZE OVERCOAT WHITE_SMOKE MAGMA_ARMOR STICKY_HOLD OBLIVIOUS HYDRATION',
    2: 'CHLOROPHYLL SWIFT_SWIM SAND_RUSH SLUSH_RUSH SAND_FORCE SOLAR_POWER RAIN_DISH ICE_BODY SAND_VEIL SNOW_CLOAK KEEN_EYE HYPER_CUTTER OWN_TEMPO SHELL_ARMOR BATTLE_ARMOR ROCK_HEAD QUICK_FEET FRISK GLUTTONY LEAF_GUARD SUCTION_CUPS DAMP UNNERVE HEALER_ FLARE_BOOST TOXIC_BOOST ANGER_POINT TANGLED_FEET RIVALRY SUPER_LUCK ANTICIPATION FOREWARN LIGHT_METAL HEAVY_METAL MOODY_ EARLY_BIRD AROMA_VEIL SWEET_VEIL FLOWER_VEIL PICKPOCKET RATTLED FORECAST COLOR_CHANGE COTTON_DOWN BIG_PECKS',
    0.5: 'RUN_AWAY PICKUP HONEY_GATHER ILLUMINATE STENCH FRIEND_GUARD PLUS MINUS TELEPATHY SYMBIOSIS HEALER BALL_FETCH CHEEK_POUCH BATTERY COMMANDER COSTAR',
    0: 'TRUANT SLOW_START DEFEATIST KLUTZ STALL NORMALIZE WIMP_OUT EMERGENCY_EXIT ZEN_MODE SCHOOLING_'}.items():
    for _a in _l.split():
        RATING[_a] = _r
# what rebalance4.py made: the new abilities, and dull ones that got a second effect
for _a in 'FLOWER_CROWN THUNDER_TAIL DESERT_KING OCEAN_KING WYRM_PRIDE BOXER_SOUL GRAVE_LORD HIVE_QUEEN IRON_FORTRESS PACK_LEADER NIGHT_HUNTER CRYSTAL_SKIN HERBAL_CURE STORM_WINGS MIND_BLADE LAVA_HEART FROST_QUEEN SPELL_WEAVER VENOM_KING GENTLE_GIANT WAR_DANCE STAGE_STAR'.split():
    RATING[_a] = 4.2
for _a in 'KEEN_EYE FRISK INSOMNIA VITAL_SPIRIT OWN_TEMPO OBLIVIOUS LIMBER IMMUNITY WATER_VEIL SWEET_VEIL AROMA_VEIL FRIEND_GUARD TELEPATHY SYMBIOSIS BATTERY POWER_SPOT HYPER_CUTTER STICKY_HOLD CUTE_CHARM EARLY_BIRD MIMICRY COSTAR CURIOUS_MEDICINE SCREEN_CLEANER PROPELLER_TAIL STALWART LINGERING_AROMA CLOUD_NINE POWER_OF_ALCHEMY RECEIVER HOSPITALITY MAGICIAN PICKPOCKET UNNERVE GLUTTONY LIQUID_OOZE JUSTIFIED CORROSION FLOWER_VEIL ANGER_POINT STEADFAST'.split():
    RATING[_a] = max(RATING.get(_a, 0), 3)


def ability(n, doubles=False):
    s = SPECIES[n]
    use = {}
    for v in SETS.get(n, []):
        use[v['ability']] = use.get(v['ability'], 0) + 1
    known = [a for a in s['abilities'] if a in use]
    def rate(a):
        r = RATING.get(a, 3.6) + min(use.get(a, 0), 3) * .5
        if doubles and a in ('PLUS', 'MINUS'):
            r = 4
        if a in ('MOODY',):
            r = 1
        if a == 'GUTS' and n == 'SWELLOW':
            r = 3
        return r
    return max(s['abilities'], key=lambda a: (rate(a), -s['abilities'].index(a))) if s['abilities'] else None


def role(n, moves, abil=''):
    phys = sum(worth(n, m, abil) for m in moves if MOVES[m]['cat'] == 'PHYSICAL')
    spec = sum(worth(n, m, abil) for m in moves if MOVES[m]['cat'] == 'SPECIAL')
    return ('PHYSICAL' if phys >= spec else 'SPECIAL', phys > 0 and spec > 0, phys + spec == 0)


def nature(n, moves, abil=''):
    kind, mixed, none = role(n, moves, abil)
    hp, a, d, sa, sd, sp = SPECIES[n]['stats']
    fast = sp >= 70
    if none:
        return 'Bold' if d <= sd else 'Calm'
    if mixed and fast:                            # the slow ones only lower what they do not need
        return 'Hasty' if kind == 'PHYSICAL' else 'Naive'
    if kind == 'PHYSICAL':
        return 'Jolly' if fast and sp >= 80 else 'Adamant'
    return 'Timid' if fast and sp >= 80 else 'Modest'


def evs(n, moves, abil=''):
    """252 / 252 / 4 for its part in the team"""
    kind, mixed, none = role(n, moves, abil)
    sp = SPECIES[n]['stats'][5]
    e = [0] * 6
    if none:
        return [252, 0, 128, 0, 128, 0]
    e[1 if kind == 'PHYSICAL' else 3] = 252
    e[5 if sp >= 65 else 0] = 252
    e[4] = 4
    return e


BOOST = dict(NORMAL='SILK_SCARF', FIRE='CHARCOAL', WATER='MYSTIC_WATER', ELECTRIC='MAGNET', GRASS='MIRACLE_SEED', ICE='NEVER_MELT_ICE', FIGHTING='BLACK_BELT', POISON='POISON_BARB', GROUND='SOFT_SAND',
             FLYING='SHARP_BEAK', PSYCHIC='TWISTED_SPOON', BUG='SILVER_POWDER', ROCK='HARD_STONE', GHOST='SPELL_TAG', DRAGON='DRAGON_FANG', DARK='BLACK_GLASSES', STEEL='METAL_COAT', FAIRY='FAIRY_FEATHER')
WISHES = set('LEFTOVERS LIFE_ORB FOCUS_SASH EXPERT_BELT ASSAULT_VEST HEAVY_DUTY_BOOTS ROCKY_HELMET EVIOLITE CHOICE_SCARF WEAKNESS_POLICY AIR_BALLOON FLAME_ORB TOXIC_ORB BLACK_SLUDGE THROAT_SPRAY'.split())
SPECIAL_ITEM = {'PIKACHU': 'LIGHT_BALL', 'MAROWAK': 'THICK_CLUB', 'CUBONE': 'THICK_CLUB'}


def boost(n, moves, abil=''):
    hits = [m for m in moves if MOVES[m]['cat'] != 'STATUS']
    if not hits:
        return None
    return BOOST.get(MOVES[max(hits, key=lambda m: worth(n, m, abil))]['type'])


def best_item(n, moves, abil, used, wish, level, own=None):
    """EXTREME: every item only once in a team; own: what was chosen by hand"""
    s = SPECIES[n]
    if own and own not in used and own in ITEMS and not (own in ('FLAME_ORB', 'TOXIC_ORB') and abil not in ('GUTS', 'MARVEL_SCALE', 'FLARE_BOOST', 'QUICK_FEET', 'MAGIC_GUARD', 'POISON_HEAL', 'TOXIC_BOOST')) and own not in ('IRON_BALL', 'BERRY_JUICE', 'ORAN_BERRY', 'BLACK_SLUDGE' if 'POISON' not in s['types'] else '') and not (own == 'ASSAULT_VEST' and any(MOVES[m]['cat'] == 'STATUS' for m in moves)):
        return own
    hp, a, d, sa, sd, sp = s['stats']
    status = any(MOVES[m]['cat'] == 'STATUS' for m in moves)
    late = not any(k == 'EVO_LEVEL' and p.isdigit() and 0 < int(p) <= level + 6 for k, p, t in s['evo'])
    order = [SPECIAL_ITEM.get(n)]
    if s['evo'] and late:
        order.append('EVIOLITE')
    if abil == 'POISON_HEAL':
        order.append('TOXIC_ORB')
    if wish in ('CHOICE_BAND', 'CHOICE_SPECS'):
        wish = 'LIFE_ORB'
    if wish == 'EVIOLITE' and not (s['evo'] and late) or wish == 'ASSAULT_VEST' and status or wish == 'CHOICE_SCARF' and status:
        wish = None
    if wish in ('FLAME_ORB', 'TOXIC_ORB') and abil not in ('GUTS', 'MARVEL_SCALE', 'FLARE_BOOST', 'QUICK_FEET', 'MAGIC_GUARD', 'POISON_HEAL', 'TOXIC_BOOST'):
        wish = None
    if wish and not wish.endswith('_BERRY') and wish not in WISHES:
        wish = None
    if wish and wish.endswith(('_Z', 'ITE', 'ITE_X', 'ITE_Y', '_GEM')) and wish != 'EVIOLITE' or wish in ('LAGGING_TAIL', 'IRON_BALL', 'RING_TARGET', 'POWER_HERB', 'WHITE_HERB', 'MENTAL_HERB', 'STICKY_BARB', 'BLACK_SLUDGE', 'BERRY_JUICE', 'NONE', 'NOTHING', 'EJECT_BUTTON', 'RED_CARD', 'EJECT_PACK'):
        wish = 'LEFTOVERS' if wish == 'BLACK_SLUDGE' else None
    order.append(wish)
    if abil in ('GUTS',):
        order.append('FLAME_ORB')
    frail = hp + d + sd < 220
    if frail:
        order += ['FOCUS_SASH', 'LIFE_ORB', 'EXPERT_BELT']
    elif max(a, sa) >= 95:
        order += ['LIFE_ORB', 'EXPERT_BELT', 'LUM_BERRY', 'LEFTOVERS']
    else:
        order += ['LEFTOVERS', 'SITRUS_BERRY', 'ROCKY_HELMET']
    order += [boost(n, moves, abil), 'LEFTOVERS', 'SITRUS_BERRY', 'LUM_BERRY', 'EXPERT_BELT', 'LIFE_ORB', 'ROCKY_HELMET', 'FOCUS_SASH', 'WEAKNESS_POLICY', 'HEAVY_DUTY_BOOTS', 'SHELL_BELL']
    return next(i for i in order if i and i in ITEMS and i not in used)


def tournament(n, level, abil_wish=None):
    """the usual set of this POKeMON, if there is one that works against the computer: at least two attacks, only legal moves"""
    can, best = legal(n, 100, 'Extreme'), None
    weak = cap(level, 'Extreme')
    for i, v in enumerate(SETS.get(n, [])):
        ok = [m for m in v['moves'] if m in can and m not in SET_NOT and (MOVES[m]['cat'] == 'STATUS' or rough(MOVES[m]) <= weak)]
        n_type = {}
        for m in list(ok):                        # not four attacks of one type
            if MOVES[m]['cat'] != 'STATUS':
                k = MOVES[m]['type']
                n_type[k] = n_type.get(k, 0) + 1
                if n_type[k] > (2 if k in SPECIES[n]['types'] and MOVES[m]['prio'] > 0 else 1):
                    ok.remove(m)
        hits = [m for m in ok if MOVES[m]['cat'] != 'STATUS']
        if not hits or len(ok) < 2 or v['ability'] not in SPECIES[n]['abilities']:
            continue
        val = len(ok) * 3 + min(len(hits), 3) * 2 - i * .3 + (2 if v['item'] not in ('CHOICE_BAND', 'CHOICE_SPECS', 'CHOICE_SCARF') else 0) - (3 if v['src'].startswith(('gen4', 'gen5')) else 0)
        if best is None or val > best[0]:
            best = (val, v, ok)
    return best and best[1:]
