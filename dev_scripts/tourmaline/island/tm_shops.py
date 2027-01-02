"""Tourmaline: who sells which TM. MOSSGROVE has the simple ones, PALMERA the strong ones (two sellers).
FIRNHEIM has lightning and ice. TM51 (Silk Snare) is a present from SERICA, TM34 (Wild Charge) one from EINAR."""
import re

ALL = re.findall(r'F\((\w+)\)', re.search(r'#define FOREACH_TM\(F\)(.*?)#define FOREACH_HM', open('include/constants/tms_hms.h').read(), re.S).group(1))
MOSSGROVE = '''WATER_PULSE ROAR SNOWSCAPE BULLET_SEED SUNNY_DAY TAUNT LIGHT_SCREEN PROTECT RAIN_DANCE DIG BRICK_BREAK SUBSTITUTE REFLECT
SANDSTORM ROCK_TOMB AERIAL_ACE FACADE REST U_TURN FALSE_SWIPE VOLT_SWITCH THUNDER_WAVE WILL_O_WISP FROST_WISP ACROBATICS SHADOW_CLAW
AGILITY HEX GRASS_KNOT FLIP_TURN TOXIC BODY_SLAM'''.split()
MOVES = open('src/data/moves_info.h', encoding='utf-8').read()


def physical(t):
    return 'DAMAGE_CATEGORY_PHYSICAL' in re.search(r'\[MOVE_%s\] =\n.*?\n    \},\n' % t, MOVES, re.S).group(0)


FIRNHEIM = '''ICE_BEAM BLIZZARD THUNDERBOLT SHOCK_WAVE ICE_PUNCH THUNDER_PUNCH AURORA_VEIL DAZZLING_GLEAM ENERGY_BALL PSYSHOCK FLAME_CHARGE BULLDOZE
SWIFT CALM_MIND ICE_SPINNER ICY_WIND CHARGE_BEAM IRON_HEAD STEEL_WING WATERFALL SCALD'''.split()
FIRNHEIM = [t for t in FIRNHEIM if t in ALL and t not in MOSSGROVE]
assert not set(MOSSGROVE) - set(ALL)
REST = [t for t in ALL if t not in MOSSGROVE + FIRNHEIM and t not in ('SILK_SNARE', 'WILD_CHARGE')]
PALMERA_1 = [t for t in REST if physical(t)]
PALMERA_2 = [t for t in REST if not physical(t)]


def items(tms):
    return tuple('TM_' + t for t in tms)
