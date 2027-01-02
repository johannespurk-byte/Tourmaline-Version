# Tourmaline: the hand-written data of rebalance4.py (moves, abilities, types, stats, evolutions, TMs)
from moves_v2_data import M, MOVES
MOVES.clear()

# ------------------------------------------------------------------ new moves (see moves_v2_data.py)
M('FROST_WISP', 'Frost Wisp', 'Frostlicht', 'ICE', 'X', 0, 85, 15, 'WillOWisp',
  ('Inflicts frostbite on the', 'foe with an icy flame.'),
  'Eine eisige Flamme fügt dem Ziel Frostbeulen zu.', '', inflict='FROSTBITE')
M('ICE_SHATTER', 'Ice Shatter', 'Eisbruch', 'ICE', 'P', 65, 100, 10, 'IcicleCrash',
  ('Doubles in power if the', 'foe has frostbite.'),
  'Doppelt so stark, wenn das Ziel Frostbeulen hat.', '', flags='contact', eff=('status', 'STATUS1_FROSTBITE'))
M('FROST_DRAIN', 'Frost Drain', 'Frostraub', 'ICE', 'S', 75, 100, 10, 'AuroraBeam',
  ('Draws out warmth. Heals', 'half the damage dealt.'),
  'Entzieht dem Ziel Wärme und heilt um den halben Schaden.', '', drain=50)
M('FAIRY_DASH', 'Fairy Dash', 'Feensprint', 'FAIRY', 'P', 50, 100, 20, 'QuickAttack',
  ('A glittering dash that', 'always strikes first.'),
  'Ein glitzernder Sprint mit Erstschlag.', '', flags='contact', prio=1)
M('WYRM_SNAP', 'Wyrm Snap', 'Wyrmschnapper', 'DRAGON', 'P', 50, 100, 20, 'Bite',
  ('Snaps at the foe before', 'it can move.'),
  'Schnappt blitzschnell zu. Erstschlag garantiert.', '', flags='contact bite', prio=1)
M('QUICK_STING', 'Quick Sting', 'Blitzstachel', 'POISON', 'P', 45, 100, 20, 'PoisonSting',
  ('Always strikes first. It', 'may also poison the foe.'),
  'Sticht zuerst zu und vergiftet das Ziel eventuell.', '', flags='contact stab', prio=1, fx=[('poison', 10)])
M('MIND_FLASH', 'Mind Flash', 'Gedankenblitz', 'PSYCHIC', 'S', 50, 100, 20, 'Confusion',
  ('A sudden thought that', 'always strikes first.'),
  'Ein plötzlicher Gedanke mit Erstschlag.', '', prio=1)
M('MUD_DASH', 'Mud Dash', 'Schlammsprint', 'GROUND', 'P', 50, 100, 20, 'MudSlap',
  ('Dashes through mud and', 'always strikes first.'),
  'Prescht durch Schlamm und greift zuerst an.', '', flags='contact', prio=1)
M('QUICK_VINE', 'Quick Vine', 'Rankenblitz', 'GRASS', 'P', 50, 100, 20, 'VineWhip',
  ('A lightning-fast vine that', 'always strikes first.'),
  'Eine blitzschnelle Ranke mit Erstschlag.', '', flags='contact', prio=1)
M('EMBER_DASH', 'Ember Dash', 'Glutsprint', 'FIRE', 'P', 45, 100, 20, 'FlameWheel',
  ('Always strikes first. It', 'may also burn the foe.'),
  'Greift zuerst an und verbrennt das Ziel eventuell.', '', flags='contact', prio=1, fx=[('burn', 10)])
M('RICOCHET', 'Ricochet', 'Querschläger', 'STEEL', 'P', 60, 100, 20, 'GyroBall',
  ('Bounces off the foe, then', 'the user switches out.'),
  'Prallt vom Ziel ab, danach wechselt der Anwender aus.', '', flags='contact', eff='escape')
M('TOXIC_SLIP', 'Toxic Slip', 'Giftflucht', 'POISON', 'S', 60, 100, 20, 'AcidSpray',
  ('Sprays poison, then the', 'user switches out.'),
  'Versprüht Gift, danach wechselt der Anwender aus.', '', eff='escape')
M('SOULFIRE', 'Soulfire', 'Seelenfeuer', 'GHOST', 'S', 75, 100, 15, 'Hex',
  ('Burning souls strike the', 'foe. It may cause a burn.'),
  'Brennende Seelen greifen an. Verbrennt eventuell.', '', fx=[('burn', 30)])
M('NIGHT_DRAIN', 'Night Drain', 'Nachtraub', 'DARK', 'P', 75, 100, 10, 'Crunch',
  ('Drains the foe. Heals', 'half the damage dealt.'),
  'Saugt dem Ziel Kraft aus und heilt um den halben Schaden.', '', flags='contact bite', drain=50)
M('TIDAL_DANCE', 'Tidal Dance', 'Gezeitentanz', 'WATER', 'X', 0, 0, 15, 'RainDance',
  ('Dances like the tide. Ups', 'Sp. Atk and Speed.'),
  'Tanzt wie die Gezeiten: Spez.-Angr. und Init. steigen.', '', stat=('self', {'spAtk': 1, 'speed': 1}), flags='dance')
M('FAE_WALTZ', 'Fae Waltz', 'Feenwalzer', 'FAIRY', 'X', 0, 0, 15, 'PetalDance',
  ('A charming waltz. Ups', 'Attack and Speed.'),
  'Ein bezaubernder Walzer: Angriff und Init. steigen.', '', stat=('self', {'attack': 1, 'speed': 1}), flags='dance')
NEW = list(MOVES)

# senseless moves: no Pokémon learns them any more (the data stays, old saves keep working)
BAD_MOVES = '''MUD_SPORT WATER_SPORT FORESIGHT ODOR_SLEUTH MIRACLE_EYE MIMIC RAGE BIDE CAPTIVATE ATTRACT TELEKINESIS
MAGIC_ROOM WONDER_ROOM HEAL_BLOCK EMBARGO GRUDGE SNATCH MAGIC_COAT CAMOUFLAGE NATURAL_GIFT SECRET_POWER RETURN
FRUSTRATION PRESENT ASSIST ME_FIRST ION_DELUGE ELECTRIFY FLOWER_SHIELD ROTOTILLER HOLD_HANDS CELEBRATE HAPPY_HOUR
LASER_FOCUS STUFF_CHEEKS TEATIME BARRAGE CONSTRICT RAZOR_WIND SPITE NIGHTMARE LOCK_ON MIND_READER HIDDEN_POWER
LUCKY_CHANT KINESIS FLASH SHARPEN MEDITATE BARRIER PSYWAVE MAGNITUDE EGG_BOMB TORMENT IMPRISON POWER_TRICK
GUARD_SWAP POWER_SWAP GUARD_SPLIT POWER_SPLIT ALLY_SWITCH AFTER_YOU QUASH RECYCLE BESTOW REFLECT_TYPE ENTRAINMENT
SIMPLE_BEAM SYNCHRONOISE TRUMP_CARD SPIT_UP SWALLOW STOCKPILE FAIRY_LOCK CRAFTY_SHIELD MAT_BLOCK PSYCH_UP
ACUPRESSURE SNORE UPROAR GRASS_WHISTLE SMELLING_SALTS WAKE_UP_SLAP NEEDLE_ARM ICE_BALL CLAMP MINIMIZE
DOUBLE_TEAM'''.split()

# what takes the place of a removed move: (physical, special, support), by type of the Pokémon
UTILITY = {
    'NORMAL': 'YAWN ENCORE SUBSTITUTE', 'FIRE': 'WILL_O_WISP STOKE SUNNY_DAY', 'WATER': 'LIFE_DEW AQUA_RING RAIN_DANCE',
    'GRASS': 'LEECH_SEED SYNTHESIS SPRING_BLOOM', 'ELECTRIC': 'THUNDER_WAVE CHARGE OVERCHARGE',
    'ICE': 'FROST_WISP AURORA_VEIL SNOWSCAPE', 'FIGHTING': 'BULK_UP FOOTWORK DETECT', 'POISON': 'TOXIC TOXIC_SPIKES COIL',
    'GROUND': 'SPIKES MUD_ARMOR SANDSTORM', 'FLYING': 'ROOST TAILWIND SOAR', 'PSYCHIC': 'CALM_MIND REFLECT CLAIRVOYANCE',
    'BUG': 'COCOON STRING_SHOT QUIVER_DANCE', 'ROCK': 'STEALTH_ROCK CORNERSTONE ROCK_POLISH', 'GHOST': 'CONFUSE_RAY SEANCE WILL_O_WISP',
    'DRAGON': 'DRAGON_DANCE DRAGON_PRIDE DRAGON_TAIL', 'DARK': 'TAUNT LURK KNOCK_OFF', 'STEEL': 'IRON_DEFENSE PLATING METAL_SOUND',
    'FAIRY': 'CHARM BLESSING MISTY_TERRAIN', 'SOUND': 'SING HYPER_VOICE SCREECH',
}
# new move: (type, condition on [hp, atk, def, spa, spd, spe] of the final stage, level, every n-th fitting line)
SPREAD = {
    'FROST_WISP': ('ICE', lambda s: True, 27, 1), 'ICE_SHATTER': ('ICE', lambda s: s[1] >= s[3], 34, 1),
    'FROST_DRAIN': ('ICE', lambda s: s[3] > s[1], 36, 1), 'FAIRY_DASH': ('FAIRY', lambda s: s[5] >= 60, 13, 1),
    'WYRM_SNAP': ('DRAGON', lambda s: s[1] >= s[3] - 10, 18, 1), 'QUICK_STING': ('POISON', lambda s: s[1] >= s[3], 13, 1),
    'MIND_FLASH': ('PSYCHIC', lambda s: s[3] >= s[1], 15, 1), 'MUD_DASH': ('GROUND', lambda s: s[1] >= s[3], 14, 1),
    'QUICK_VINE': ('GRASS', lambda s: s[1] >= s[3] - 10, 13, 1), 'EMBER_DASH': ('FIRE', lambda s: s[1] >= s[3] - 10, 13, 1),
    'RICOCHET': ('STEEL', lambda s: True, 26, 2), 'TOXIC_SLIP': ('POISON', lambda s: s[3] > s[1] - 10, 26, 1),
    'SOULFIRE': ('GHOST', lambda s: s[3] >= s[1] - 10, 32, 1), 'NIGHT_DRAIN': ('DARK', lambda s: s[1] >= s[3] - 10, 36, 1),
    'TIDAL_DANCE': ('WATER', lambda s: s[3] > s[1] and s[5] >= 60, 40, 2), 'FAE_WALTZ': ('FAIRY', lambda s: s[1] >= s[3], 38, 1),
}

# ------------------------------------------------------------------ TMs 01-100 (51 is SERICA's)
TMS = '''DRAIN_PUNCH DRAGON_CLAW WATER_PULSE CALM_MIND ROAR TOXIC SNOWSCAPE BULK_UP BULLET_SEED SWORDS_DANCE SUNNY_DAY
TAUNT ICE_BEAM BLIZZARD HYPER_BEAM LIGHT_SCREEN PROTECT RAIN_DANCE GIGA_DRAIN NASTY_PLOT PLAY_ROUGH SOLAR_BEAM IRON_HEAD
THUNDERBOLT THUNDER EARTHQUAKE BODY_SLAM DIG PSYCHIC SHADOW_BALL BRICK_BREAK SUBSTITUTE REFLECT WILD_CHARGE
FLAMETHROWER SLUDGE_BOMB SANDSTORM FIRE_BLAST ROCK_TOMB AERIAL_ACE FLARE_BLITZ FACADE MOONBLAST REST DRAGON_PULSE
KNOCK_OFF FLASH_CANNON PSYSHOCK U_TURN OVERHEAT SILK_SNARE FOCUS_BLAST ENERGY_BALL FALSE_SWIPE SCALD VOLT_SWITCH
THUNDER_WAVE ROCK_SLIDE STONE_EDGE POISON_JAB WILL_O_WISP FROST_WISP ACROBATICS HYPER_VOICE SHADOW_CLAW X_SCISSOR
BUG_BUZZ GIGA_IMPACT AGILITY AURORA_VEIL DAZZLING_GLEAM DARK_PULSE CRUNCH GYRO_BALL EARTH_POWER STEALTH_ROCK SPIKES
TOXIC_SPIKES ICE_PUNCH FIRE_PUNCH THUNDER_PUNCH DRAGON_DANCE LEECH_LIFE HEX TRICK_ROOM GRASS_KNOT FOUL_PLAY
ZEN_HEADBUTT AIR_SLASH HURRICANE HYDRO_PUMP SEED_BOMB FLIP_TURN AURA_SPHERE SUPERPOWER DRACO_METEOR
ELECTRIC_TERRAIN GRASSY_TERRAIN PSYCHIC_TERRAIN MISTY_TERRAIN'''.split()
assert len(TMS) == len(set(TMS)) == 100 and TMS[50] == 'SILK_SNARE', len(TMS)
TM_ALL = 'PROTECT REST SUBSTITUTE FACADE BODY_SLAM'.split()
# by type: P = only attackers with Attack >= Sp. Atk - 10, S = the other way round, '' = all; number = final BST at least
TM_TYPE = {
    'FIGHTING': 'DRAIN_PUNCH:P BULK_UP BRICK_BREAK:P FOCUS_BLAST:S AURA_SPHERE:S SUPERPOWER:P ROCK_SLIDE:P SWORDS_DANCE:P',
    'DRAGON': 'DRAGON_CLAW:P DRAGON_PULSE:S DRAGON_DANCE:P DRACO_METEOR ROAR', 'WATER': 'WATER_PULSE:S SCALD RAIN_DANCE HYDRO_PUMP:S FLIP_TURN ICE_BEAM:S',
    'PSYCHIC': 'PSYCHIC:S PSYSHOCK:S CALM_MIND LIGHT_SCREEN REFLECT TRICK_ROOM PSYCHIC_TERRAIN ZEN_HEADBUTT:P AGILITY',
    'ICE': 'ICE_BEAM:S BLIZZARD:S SNOWSCAPE FROST_WISP AURORA_VEIL ICE_PUNCH:P',
    'GRASS': 'BULLET_SEED:P GIGA_DRAIN:S SOLAR_BEAM:S ENERGY_BALL:S SEED_BOMB:P GRASS_KNOT:S GRASSY_TERRAIN SUNNY_DAY',
    'ELECTRIC': 'THUNDERBOLT:S THUNDER:S THUNDER_WAVE VOLT_SWITCH WILD_CHARGE:P THUNDER_PUNCH:P ELECTRIC_TERRAIN RAIN_DANCE',
    'GROUND': 'EARTHQUAKE:P DIG:P EARTH_POWER:S SPIKES SANDSTORM STEALTH_ROCK ROCK_SLIDE:P',
    'GHOST': 'SHADOW_BALL:S HEX:S SHADOW_CLAW:P WILL_O_WISP TRICK_ROOM TAUNT',
    'FIRE': 'FLAMETHROWER:S FIRE_BLAST:S OVERHEAT:S FLARE_BLITZ:P FIRE_PUNCH:P WILL_O_WISP SUNNY_DAY',
    'POISON': 'SLUDGE_BOMB:S TOXIC TOXIC_SPIKES POISON_JAB:P', 'ROCK': 'ROCK_TOMB ROCK_SLIDE:P STONE_EDGE:P STEALTH_ROCK SANDSTORM',
    'FLYING': 'AERIAL_ACE:P ACROBATICS:P AIR_SLASH:S HURRICANE:S U_TURN AGILITY', 'STEEL': 'IRON_HEAD:P FLASH_CANNON:S GYRO_BALL STEALTH_ROCK',
    'DARK': 'TAUNT KNOCK_OFF DARK_PULSE:S CRUNCH:P FOUL_PLAY NASTY_PLOT:S', 'NORMAL': 'FALSE_SWIPE SWORDS_DANCE:P HYPER_VOICE:S',
    'FAIRY': 'PLAY_ROUGH:P MOONBLAST:S DAZZLING_GLEAM:S CALM_MIND:S MISTY_TERRAIN LIGHT_SCREEN', 'BUG': 'U_TURN X_SCISSOR:P BUG_BUZZ:S LEECH_LIFE:P SILK_SNARE',
    'SOUND': 'HYPER_VOICE ROAR TAUNT',
}
UNIVERSAL = ['MOVE_PROTECT', 'MOVE_REST', 'MOVE_SUBSTITUTE', 'MOVE_FACADE', 'MOVE_TERA_BLAST']

# ------------------------------------------------------------------ types
TYPES = {
    'RAICHU': 'ELECTRIC GROUND', 'RAICHU_MEGA_X': 'ELECTRIC GROUND', 'RAICHU_MEGA_Y': 'ELECTRIC GROUND',
    'PORYGON_Z': 'NORMAL ELECTRIC', 'HYPNO': 'PSYCHIC DARK', 'GLALIE': 'ICE ROCK', 'GLALIE_MEGA': 'ICE ROCK',
    'CARNIVINE': 'GRASS DARK', 'LUMINEON': 'WATER FAIRY', 'CHERRIM_OVERCAST': 'GRASS FAIRY', 'CHERRIM_SUNSHINE': 'GRASS FAIRY',
    'MUSHARNA': 'PSYCHIC FAIRY', 'CRYOGONAL': 'ICE PSYCHIC', 'ACCELGOR': 'BUG WATER', 'GOODRA': 'DRAGON WATER', 'SLIGGOO': 'DRAGON WATER',
    'ZERAORA': 'ELECTRIC FIGHTING', 'ZERAORA_MEGA': 'ELECTRIC FIGHTING', 'TSAREENA': 'GRASS FIGHTING', 'ELDEGOSS': 'GRASS FAIRY',
    'GRAPPLOCT': 'FIGHTING WATER', 'CLOBBOPUS': 'FIGHTING WATER', 'FALINKS': 'FIGHTING STEEL', 'FALINKS_MEGA': 'FIGHTING STEEL',
    'PINCURCHIN': 'ELECTRIC WATER', 'EISCUE_ICE': 'ICE WATER', 'EISCUE_NOICE': 'ICE WATER', 'COPPERAJAH': 'STEEL GROUND',
    'COPPERAJAH_GMAX': 'STEEL GROUND', 'BELLIBOLT': 'ELECTRIC WATER', 'WUGTRIO': 'WATER GROUND', 'WIGLETT': 'WATER GROUND',
    'MANAPHY': 'WATER FAIRY', 'PHIONE': 'WATER FAIRY', 'CRESSELIA': 'PSYCHIC FAIRY', 'MUDSDALE': 'GROUND FIGHTING',
    'MARACTUS': 'GRASS GROUND', 'KLINK': 'STEEL ELECTRIC', 'KLANG': 'STEEL ELECTRIC', 'KLINKLANG': 'STEEL ELECTRIC',
    'DARKRAI': 'DARK GHOST', 'DARKRAI_MEGA': 'DARK GHOST', 'GRUMPIG': 'PSYCHIC DARK',
}

# ------------------------------------------------------------------ base stats: HP Atk Def SpA SpD Spe
STATS4 = {
    'RAICHU': '65 100 60 95 75 115', 'RAICHU_MEGA_X': '70 150 90 90 90 125', 'RAICHU_MEGA_Y': '65 90 65 155 95 145',
    'MEGANIUM': '90 65 100 105 105 65', 'MEGANIUM_MEGA': '90 75 120 145 120 80',
    'GARCHOMP_MEGA': '108 165 110 110 95 112', 'AMPHAROS': '90 75 85 120 95 50', 'AMPHAROS_MEGA': '90 85 105 165 110 55',
    'SCOLIPEDE_MEGA': '65 150 125 60 90 125', 'HEATRAN_MEGA': '91 115 106 175 128 85', 'CHESNAUGHT_MEGA': '88 137 162 74 105 64',
    'VENUSAUR_MEGA': '85 85 125 135 125 80', 'BARBARACLE_MEGA': '74 148 129 64 109 95', 'GOLURK_MEGA': '95 160 116 66 114 63',
    'DRAGALGE_MEGA': '68 86 111 143 153 56', 'DARMANITAN_STANDARD': '105 140 60 35 60 100', 'SANDSLASH_ALOLA': '85 115 120 35 70 75',
    'FLAREON': '75 130 65 85 80 90', 'KINGAMBIT': '100 135 120 60 85 50', 'ARIADOS': '75 105 80 65 80 75',
    'LEDIAN': '65 105 65 45 90 110', 'DELIBIRD': '65 95 60 85 65 110', 'CORSOLA': '75 60 110 80 115 40',
    'BEAUTIFLY': '70 55 60 115 75 105', 'DUSTOX': '80 50 90 70 125 65', 'MASQUERAIN': '75 50 65 115 85 90',
    'VOLBEAT': '70 90 80 55 90 95', 'ILLUMISE': '70 50 80 95 90 95', 'PLUSLE': '65 50 60 105 85 115', 'MINUN': '65 50 65 95 95 110',
    'PACHIRISU': '75 60 80 75 100 90', 'LUVDISC': '65 45 75 95 90 110', 'KRICKETUNE': '80 115 60 65 65 95', 'BIBAREL': '95 95 80 55 80 75',
    'DEDENNE': '70 60 65 95 80 110', 'CASTFORM_NORMAL': '80 70 75 95 75 85', 'DELCATTY': '75 95 75 65 75 100', 'GARBODOR': '85 105 95 60 90 55',
    'SIMISAGE': '75 98 65 98 65 101', 'FURRET': '85 95 70 60 65 110', 'LINOONE': '78 90 65 55 65 110', 'DUGTRIO': '45 110 60 50 75 130',
    'DUGTRIO_ALOLA': '50 110 80 50 75 115', 'NOCTOWL': '100 50 65 100 110 65', 'JUMPLUFF': '80 60 75 75 95 110',
    'XATU': '70 70 70 105 75 100', 'QWILFISH': '70 105 95 55 65 90', 'WATCHOG': '75 100 75 65 80 90', 'UNFEZANT': '80 120 80 60 60 95',
}
MIN_FINAL = 485   # fully evolved Pokémon below this get the rest in the stats that suit them
STAT_SKIP = '''SHEDINJA DITTO SMEARGLE UNOWN WOBBUFFET AZUMARILL MEDICHAM DIGGERSBY WISHIWASHI_SOLO PALAFIN_ZERO MELTAN FURRET_MEGA
SLAKING AEGISLASH_SHIELD AEGISLASH_BLADE TERAPAGOS_NORMAL EEVEE_GMAX MEOWTH_GMAX PIKACHU_GMAX PICHU_SPIKY_EARED'''.split()

# ------------------------------------------------------------------ evolutions
EVO_LEVELS = {  # new level for a plain level evolution (from, to)
    ('RUFFLET', 'BRAVIARY'): 44, ('RUFFLET', 'BRAVIARY_HISUI'): 44, ('VULLABY', 'MANDIBUZZ'): 44, ('PAWNIARD', 'BISHARP'): 42,
    ('LARVESTA', 'VOLCARONA'): 50, ('DEINO', 'ZWEILOUS'): 40, ('ZWEILOUS', 'HYDREIGON'): 55, ('MIENFOO', 'MIENSHAO'): 42,
    ('NOIBAT', 'NOIVERN'): 42, ('DREEPY', 'DRAKLOAK'): 40, ('DRAKLOAK', 'DRAGAPULT'): 55, ('GOLETT', 'GOLURK'): 38,
    ('RHYHORN', 'RHYDON'): 38, ('SLAKOTH', 'VIGOROTH'): 18, ('GOOMY', 'SLIGGOO'): 38, ('GOOMY', 'SLIGGOO_HISUI'): 38,
}
EVO_NEW = {  # replaces odd conditions by a clear one: (from, to): (method, value, conditions)
    ('PRIMEAPE', 'ANNIHILAPE'): ('EVO_LEVEL', '42', ''), ('FARFETCHD_GALAR', 'SIRFETCHD'): ('EVO_LEVEL', '34', ''),
    ('LICKITUNG', 'LICKILICKY'): ('EVO_LEVEL', '33', ''), ('TANGELA', 'TANGROWTH'): ('EVO_LEVEL', '36', ''),
    ('BONSLY', 'SUDOWOODO'): ('EVO_LEVEL', '18', ''), ('AIPOM', 'AMBIPOM'): ('EVO_LEVEL', '32', ''),
    ('YANMA', 'YANMEGA'): ('EVO_LEVEL', '33', ''), ('GIRAFARIG', 'FARIGIRAF'): ('EVO_LEVEL', '34', ''),
    ('QWILFISH_HISUI', 'OVERQWIL'): ('EVO_LEVEL', '32', ''), ('PILOSWINE', 'MAMOSWINE'): ('EVO_LEVEL', '42', ''),
    ('MANTYKE', 'MANTINE'): ('EVO_LEVEL', '26', ''), ('STANTLER', 'WYRDEER'): ('EVO_LEVEL', '34', ''),
    ('YAMASK_GALAR', 'RUNERIGUS'): ('EVO_LEVEL', '34', ''), ('KARRABLAST', 'ESCAVALIER'): ('EVO_LEVEL', '32', ''),
    ('SHELMET', 'ACCELGOR'): ('EVO_LEVEL', '32', ''), ('BISHARP', 'KINGAMBIT'): ('EVO_LEVEL', '56', ''),
    ('PANCHAM', 'PANGORO'): ('EVO_LEVEL', '32', ''), ('SLIGGOO', 'GOODRA'): ('EVO_LEVEL', '50', ''),
    ('SLIGGOO_HISUI', 'GOODRA_HISUI'): ('EVO_LEVEL', '50', ''), ('STEENEE', 'TSAREENA'): ('EVO_LEVEL', '30', ''),
    ('POIPOLE', 'NAGANADEL'): ('EVO_LEVEL', '45', ''), ('DIPPLIN', 'HYDRAPPLE'): ('EVO_LEVEL', '44', ''),
    ('CLOBBOPUS', 'GRAPPLOCT'): ('EVO_LEVEL', '32', ''), ('PAWMO', 'PAWMOT'): ('EVO_LEVEL', '32', ''),
    ('BRAMBLIN', 'BRAMBLEGHAST'): ('EVO_LEVEL', '30', ''), ('RELLOR', 'RABSCA'): ('EVO_LEVEL', '30', ''),
    ('GIMMIGHOUL_CHEST', 'GHOLDENGO'): ('EVO_LEVEL', '50', ''), ('GIMMIGHOUL_ROAMING', 'GHOLDENGO'): ('EVO_LEVEL', '50', ''),
    ('BASCULIN_WHITE_STRIPED', 'BASCULEGION_M'): ('EVO_LEVEL', '34', '{IF_GENDER, MON_MALE}'),
    ('BASCULIN_WHITE_STRIPED', 'BASCULEGION_F'): ('EVO_LEVEL', '34', '{IF_GENDER, MON_FEMALE}'),
    ('KUBFU', 'URSHIFU_SINGLE_STRIKE'): ('EVO_LEVEL', '50', '{IF_NOT_TIME, TIME_NIGHT}'),
    ('KUBFU', 'URSHIFU_RAPID_STRIKE'): ('EVO_LEVEL', '50', '{IF_TIME, TIME_NIGHT}'),
    ('DUNSPARCE', 'DUDUNSPARCE_TWO_SEGMENT'): ('EVO_LEVEL', '34', '{IF_PID_MODULO_100_GT, 0}'),
    ('DUNSPARCE', 'DUDUNSPARCE_THREE_SEGMENT'): ('EVO_LEVEL', '34', '{IF_PID_MODULO_100_EQ, 0}'),
    ('MIME_JR', 'MR_MIME'): ('EVO_LEVEL', '20', '{IF_NOT_TIME, TIME_NIGHT}'), ('MIME_JR', 'MR_MIME_GALAR'): ('EVO_LEVEL', '20', '{IF_TIME, TIME_NIGHT}'),
    ('URSARING', 'URSALUNA'): ('EVO_ITEM', 'ITEM_PEAT_BLOCK', '{IF_NOT_TIME, TIME_NIGHT}'),
    ('URSARING', 'URSALUNA_BLOODMOON'): ('EVO_ITEM', 'ITEM_PEAT_BLOCK', '{IF_TIME, TIME_NIGHT}'),
}

# ------------------------------------------------------------------ abilities
# const: (English, German, English text, German text, effects)
NEW_ABILITIES = {
    'FLOWER_CROWN': ('Flower Crown', 'Blütenkrone', 'Ups Fairy moves, heals.', 'Fee-Att. +30 %, heilt jede Runde.', 'TMA_TYPE_POWER, TYPE_FAIRY, 130|TMA_ENDTURN_HEAL, TMC_ALWAYS, 16'),
    'THUNDER_TAIL': ('Thunder Tail', 'Donnerschweif', 'Ups Electric, may paralyze.', 'Elektro +30 %, Kontakt lähmt evtl.', 'TMA_TYPE_POWER, TYPE_ELECTRIC, 130|TMA_HIT_STATUS, MOVE_EFFECT_PARALYSIS, 20, TMF_CONTACT'),
    'DESERT_KING': ('Desert King', 'Wüstenkönig', 'Ups Ground. Tough in sand.', 'Boden +30 %, im Sandsturm robuster.', 'TMA_TYPE_POWER, TYPE_GROUND, 130|TMA_STAT_MULT, STAT_DEF, 130, TMC_SAND'),
    'OCEAN_KING': ('Ocean King', 'Meereskönig', 'Ups Water and Defense.', 'Wasser-Att. +30 %, Vert. +20 %.', 'TMA_TYPE_POWER, TYPE_WATER, 130|TMA_STAT_MULT, STAT_DEF, 120, TMC_ALWAYS'),
    'WYRM_PRIDE': ('Wyrm Pride', 'Wyrmstolz', 'Ups Dragon. KOs up Attack.', 'Drache +30 %, K.O. stärkt Angriff.', 'TMA_TYPE_POWER, TYPE_DRAGON, 130|TMA_KO_RAISE, STAT_ATK'),
    'BOXER_SOUL': ('Boxer Soul', 'Boxerherz', 'Ups punches. KOs up Speed.', 'Hiebe +30 %, K.O. macht schneller.', 'TMA_FLAG_POWER, TMF_PUNCH, 130|TMA_KO_RAISE, STAT_SPEED'),
    'GRAVE_LORD': ('Grave Lord', 'Grabesfürst', 'Ups Ghost moves, heals.', 'Geist-Att. +30 %, heilt jede Runde.', 'TMA_TYPE_POWER, TYPE_GHOST, 130|TMA_ENDTURN_HEAL, TMC_ALWAYS, 16'),
    'HIVE_QUEEN': ('Hive Queen', 'Schwarmherrin', 'Ups Bug moves, heals.', 'Käfer-Att. +30 %, heilt jede Runde.', 'TMA_TYPE_POWER, TYPE_BUG, 130|TMA_ENDTURN_HEAL, TMC_ALWAYS, 16'),
    'IRON_FORTRESS': ('Iron Fortress', 'Eisenfestung', 'Less physical damage.', 'Phys. Schaden -20 %, Stahl +20 %.', 'TMA_CAT_RESIST, 0, 80|TMA_TYPE_POWER, TYPE_STEEL, 120'),
    'PACK_LEADER': ('Pack Leader', 'Rudelführer', 'Ups bites. Fast on entry.', 'Bisse +30 %, Init. steigt zu Beginn.', 'TMA_FLAG_POWER, TMF_BITE, 130|TMA_ENTRY_RAISE, STAT_SPEED, 1'),
    'NIGHT_HUNTER': ('Night Hunter', 'Nachtjäger', 'Ups Dark. KOs up Speed.', 'Unlicht +30 %, K.O. macht schneller.', 'TMA_TYPE_POWER, TYPE_DARK, 130|TMA_KO_RAISE, STAT_SPEED'),
    'CRYSTAL_SKIN': ('Crystal Skin', 'Kristallhaut', 'Less special damage.', 'Spez.-Schaden -20 %, Gestein +20 %.', 'TMA_CAT_RESIST, 1, 80|TMA_TYPE_POWER, TYPE_ROCK, 120'),
    'HERBAL_CURE': ('Herbal Cure', 'Heilkräuter', 'Heals. No status problems.', 'Kein Statusproblem, heilt jede Runde.', 'TMA_ENDTURN_HEAL, TMC_ALWAYS, 16|TMA_STATUS_IMMUNE, TMS_ALL'),
    'STORM_WINGS': ('Storm Wings', 'Sturmflügel', 'Ups Flying. Rides weather.', 'Flug +30 %, bei Wetter schneller.', 'TMA_TYPE_POWER, TYPE_FLYING, 130|TMA_STAT_MULT, STAT_SPEED, 150, TMC_ANY_WEATHER'),
    'MIND_BLADE': ('Mind Blade', 'Geistklinge', 'Ups slices and Psychic.', 'Schneide- und Psycho-Attacken +20 %.', 'TMA_FLAG_POWER, TMF_SLICE, 120|TMA_TYPE_POWER, TYPE_PSYCHIC, 120'),
    'LAVA_HEART': ('Lava Heart', 'Lavaherz', 'Ups Fire, resists Water.', 'Feuer +30 %, Wasser-Schaden -30 %.', 'TMA_TYPE_POWER, TYPE_FIRE, 130|TMA_TYPE_RESIST, TYPE_WATER, TYPE_NONE, 70'),
    'FROST_QUEEN': ('Frost Queen', 'Frostherrin', 'Ups Ice. Faster in snow.', 'Eis-Att. +30 %, im Schnee schneller.', 'TMA_TYPE_POWER, TYPE_ICE, 130|TMA_STAT_MULT, STAT_SPEED, 150, TMC_SNOW'),
    'SPELL_WEAVER': ('Spell Weaver', 'Zauberweber', 'Ups Psychic and Sp. Def.', 'Psycho-Attacken und Sp.-Vert. +20 %.', 'TMA_TYPE_POWER, TYPE_PSYCHIC, 120|TMA_STAT_MULT, STAT_SPDEF, 120, TMC_ALWAYS'),
    'VENOM_KING': ('Venom King', 'Giftkönig', 'Ups Poison, may poison.', 'Gift +30 %, Treffer vergiften evtl.', 'TMA_TYPE_POWER, TYPE_POISON, 130|TMA_HIT_STATUS, MOVE_EFFECT_TOXIC, 20, TMF_ANY'),
    'GENTLE_GIANT': ('Gentle Giant', 'Sanfter Riese', 'Takes less damage.', 'Nimmt immer 15 % weniger Schaden.', 'TMA_CAT_RESIST, 0, 85|TMA_CAT_RESIST, 1, 85'),
    'WAR_DANCE': ('War Dance', 'Kriegstanz', 'Ups Fighting. KOs up Speed.', 'Kampf +30 %, K.O. macht schneller.', 'TMA_TYPE_POWER, TYPE_FIGHTING, 130|TMA_KO_RAISE, STAT_SPEED'),
    'STAGE_STAR': ('Stage Star', 'Bühnenstar', 'Ups Sound and Sp. Def.', 'Schall-Att. +30 %, Sp.-Vert. +20 %.', 'TMA_TYPE_POWER, TYPE_SOUND, 130|TMA_STAT_MULT, STAT_SPDEF, 120, TMC_ALWAYS'),
}
# dull official abilities get a second effect: (English text, German text, effects)
UPGRADES = {
    'KEEN_EYE': ('Ups super effective hits.', 'Sehr effektive Treffer +20 %.', 'TMA_SE_BOOST, 120'),
    'FRISK': ('Sees items. Ups super hits.', 'Sieht Items, sehr eff. Treffer +15 %.', 'TMA_SE_BOOST, 115'),
    'INSOMNIA': ('Never sleeps. Ups Sp. Atk.', 'Schläft nie ein. Spezial-Angriff +20 %.', 'TMA_STAT_MULT, STAT_SPATK, 120, TMC_ALWAYS'),
    'VITAL_SPIRIT': ('Never sleeps. Ups Speed.', 'Schläft nie ein. Initiative +20 %.', 'TMA_STAT_MULT, STAT_SPEED, 120, TMC_ALWAYS'),
    'OWN_TEMPO': ('No confusion. Ups Sp. Def.', 'Wird nie verwirrt. Spezial-Vert. +20 %.', 'TMA_STAT_MULT, STAT_SPDEF, 120, TMC_ALWAYS'),
    'OBLIVIOUS': ('No taunts. Halves Fairy.', 'Nicht betörbar. Halber Fee-Schaden.', 'TMA_TYPE_RESIST, TYPE_FAIRY, TYPE_NONE, 50'),
    'LIMBER': ('No paralysis. Ups Speed.', 'Keine Paralyse. Initiative +20 %.', 'TMA_STAT_MULT, STAT_SPEED, 120, TMC_ALWAYS'),
    'IMMUNITY': ('No poison. Ups Sp. Def.', 'Keine Vergiftung. Spezial-Vert. +20 %.', 'TMA_STAT_MULT, STAT_SPDEF, 120, TMC_ALWAYS'),
    'WATER_VEIL': ('No burns. Ups Water moves.', 'Nie Verbrennung. Wasser +20 %.', 'TMA_TYPE_POWER, TYPE_WATER, 120'),
    'SWEET_VEIL': ('No sleep. Heals a little.', 'Team bleibt wach, heilt jede Runde.', 'TMA_ENDTURN_HEAL, TMC_ALWAYS, 16'),
    'AROMA_VEIL': ('Guards minds. Ups Sp. Def.', 'Kein Verhöhnen. Sp.-Vert. +20 %.', 'TMA_STAT_MULT, STAT_SPDEF, 120, TMC_ALWAYS'),
    'FRIEND_GUARD': ('Guards itself and allies.', 'Schützt Partner. Beide Vert. +20 %.', 'TMA_STAT_MULT, STAT_DEF, 120, TMC_ALWAYS|TMA_STAT_MULT, STAT_SPDEF, 120, TMC_ALWAYS'),
    'TELEPATHY': ('Reads minds. Ups Sp. Atk.', 'Weicht Partnern aus. Sp.-Ang. +20 %.', 'TMA_STAT_MULT, STAT_SPATK, 120, TMC_ALWAYS'),
    'SYMBIOSIS': ('Shares items, heals.', 'Teilt Items. Heilt jede Runde etwas.', 'TMA_ENDTURN_HEAL, TMC_ALWAYS, 16'),
    'BATTERY': ('Ups Electric moves.', 'Stärkt Partner. Elektro-Att. +30 %.', 'TMA_TYPE_POWER, TYPE_ELECTRIC, 130'),
    'POWER_SPOT': ('Ups Rock moves.', 'Stärkt Partner. Gestein-Att. +30 %.', 'TMA_TYPE_POWER, TYPE_ROCK, 130'),
    'HYPER_CUTTER': ('Ups slices. Attack is safe.', 'Angriff sinkt nie. Schnitte +20 %.', 'TMA_FLAG_POWER, TMF_SLICE, 120'),
    'STICKY_HOLD': ('Keeps items. Contact slows.', 'Behält Items. Kontakt senkt Init.', 'TMA_CONTACT_DROP, STAT_SPEED'),
    'CUTE_CHARM': ('Contact charms and weakens.', 'Kontakt betört evtl., senkt Angriff.', 'TMA_CONTACT_DROP, STAT_ATK'),
    'EARLY_BIRD': ('Wakes early. Ups Speed.', 'Wacht früh auf. Initiative +20 %.', 'TMA_STAT_MULT, STAT_SPEED, 120, TMC_ALWAYS'),
    'MIMICRY': ('Type of the field. Ups Def.', 'Typ passt zum Feld. Vert. +30 %.', 'TMA_STAT_MULT, STAT_DEF, 130, TMC_ALWAYS'),
    'COSTAR': ('Copies allies. Ups Attack.', 'Kopiert Partner. Angriff +20 %.', 'TMA_STAT_MULT, STAT_ATK, 120, TMC_ALWAYS'),
    'CURIOUS_MEDICINE': ('Resets allies, heals.', 'Hilft Partnern, heilt jede Runde.', 'TMA_ENDTURN_HEAL, TMC_ALWAYS, 16'),
    'SCREEN_CLEANER': ('Breaks screens. Ups Sp. Atk.', 'Zerstört Schilde. Sp.-Ang. +20 %.', 'TMA_STAT_MULT, STAT_SPATK, 120, TMC_ALWAYS'),
    'PROPELLER_TAIL': ('Can’t be diverted. Ups Speed.', 'Trifft immer das Ziel. Initiative +20 %.', 'TMA_STAT_MULT, STAT_SPEED, 120, TMC_ALWAYS'),
    'STALWART': ('Can’t be diverted. Ups Def.', 'Trifft immer das Ziel. Vert. +20 %.', 'TMA_STAT_MULT, STAT_DEF, 120, TMC_ALWAYS'),
    'LINGERING_AROMA': ('Contact spreads the aroma.', 'Überträgt Duft und senkt Angriff.', 'TMA_CONTACT_DROP, STAT_ATK'),
    'CLOUD_NINE': ('No weather. Ups Sp. Def.', 'Hebt Wetter auf. Spezial-Vert. +20 %.', 'TMA_STAT_MULT, STAT_SPDEF, 120, TMC_ALWAYS'),
    'POWER_OF_ALCHEMY': ('Copies allies. Tougher.', 'Kopiert Partner. Beide Vert. +20 %.', 'TMA_STAT_MULT, STAT_DEF, 120, TMC_ALWAYS|TMA_STAT_MULT, STAT_SPDEF, 120, TMC_ALWAYS'),
    'RECEIVER': ('Copies allies. Ups Attack.', 'Kopiert Partner. Angriff +30 %.', 'TMA_STAT_MULT, STAT_ATK, 130, TMC_ALWAYS'),
    'HOSPITALITY': ('Heals allies and itself.', 'Heilt Partner und sich jede Runde.', 'TMA_ENDTURN_HEAL, TMC_ALWAYS, 16'),
    'MAGICIAN': ('Steals items. Ups Sp. Atk.', 'Stiehlt Items. Spezial-Angriff +20 %.', 'TMA_STAT_MULT, STAT_SPATK, 120, TMC_ALWAYS'),
    'PICKPOCKET': ('Steals items. Ups Speed.', 'Stiehlt bei Kontakt. Init. +20 %.', 'TMA_STAT_MULT, STAT_SPEED, 120, TMC_ALWAYS'),
    'UNNERVE': ('No Berries. Lowers Speed.', 'Keine Beeren, Gegner wird langsamer.', 'TMA_ENTRY_LOWER, STAT_SPEED, 0'),
    'GLUTTONY': ('Eats early. Heals when low.', 'Isst Beeren früh, heilt bei wenig KP.', 'TMA_ENDTURN_HEAL, TMC_LOW_HP, 8'),
    'LIQUID_OOZE': ('Poisons by touch.', 'Saugen schadet. Kontakt vergiftet evtl.', 'TMA_CONTACT_STATUS, MOVE_EFFECT_POISON, 30'),
    'JUSTIFIED': ('Dark hits up Attack.', 'Halber Unlicht-Schaden, Angriff steigt.', 'TMA_TYPE_RESIST, TYPE_DARK, TYPE_NONE, 50'),
    'CORROSION': ('Poisons all. Ups Poison.', 'Vergiftet auch Stahl. Gift +20 %.', 'TMA_TYPE_POWER, TYPE_POISON, 120'),
    'FLOWER_VEIL': ('Guards Grass. Ups Sp. Def.', 'Schützt Pflanzen. Sp.-Vert. +20 %.', 'TMA_STAT_MULT, STAT_SPDEF, 120, TMC_ALWAYS'),
    'ANGER_POINT': ('Anger ups Attack.', 'Sehr eff. Treffer: Angriff steigt.', 'TMA_HIT_RAISE, TMH_SUPER_EFFECTIVE, STAT_ATK, 1, 0'),
    'STEADFAST': ('Flinch or KO ups Speed.', 'Init. steigt bei Schreck oder K.O.', 'TMA_KO_RAISE, STAT_SPEED'),
}
# species (the whole line gets it, if its stages have no entry of their own): slot 1, slot 2, hidden
ABIL = {k: v.split() for k, v in {
    'PIDGEOT': 'KEEN_EYE GALE_FORCE STORM_WINGS', 'RATICATE': 'GUTS HUSTLE STAKEOUT', 'RAICHU': 'STATIC THUNDER_TAIL LIGHTNING_ROD',
    'SANDSLASH': 'SAND_RUSH DESERT_KING TOUGH_CLAWS', 'NIDOQUEEN': 'POISON_POINT VENOM_KING SHEER_FORCE', 'NIDOKING': 'POISON_POINT VENOM_KING SHEER_FORCE',
    'NINETALES_ALOLA': 'SNOW_CLOAK FROST_QUEEN SNOW_WARNING', 'PERSIAN': 'LIMBER TECHNICIAN NIGHT_HUNTER', 'PERSIAN_ALOLA': 'FUR_COAT TECHNICIAN UMBRATE',
    'GOLDUCK': 'CLOUD_NINE SWIFT_SWIM MIND_MENACE', 'ALAKAZAM': 'SYNCHRONIZE SPELL_WEAVER MAGIC_GUARD', 'HYPNO': 'INSOMNIA BAD_DREAMS INNER_FOCUS',
    'HITMONCHAN': 'BOXER_SOUL IRON_FIST INNER_FOCUS', 'LICKILICKY': 'OWN_TEMPO CLOUD_NINE THICK_HIDE', 'DODRIO': 'EARLY_BIRD MOMENTUM SECOND_WIND',
    'STEELIX': 'ROCK_HEAD STURDY IRON_FORTRESS', 'MEGANIUM': 'OVERGROW TRIAGE FLOWER_CROWN', 'FURRET': 'SPRINT_START KEEN_EYE FRISK',
    'LEDIAN': 'SWARM BOXER_SOUL IRON_FIST', 'ARIADOS': 'SWARM VENOM_TIP SNIPER', 'BELLOSSOM': 'CHLOROPHYLL DANCE_FEVER FLOWER_CROWN',
    'SUDOWOODO': 'STURDY ROCK_HEAD ROCK_HIDE', 'FORRETRESS': 'STURDY IRON_FORTRESS OVERCOAT', 'GRANBULL': 'INTIMIDATE PACK_LEADER RATTLED',
    'MAGCARGO': 'LAVA_HEART FLAME_BODY WEAK_ARMOR', 'SKARMORY': 'STURDY IRON_FORTRESS WEAK_ARMOR', 'HOUNDOOM': 'PACK_LEADER FLASH_FIRE NIGHT_HUNTER',
    'MANTINE': 'SWIFT_SWIM WATER_ABSORB SLIPSTREAM', 'XATU': 'SYNCHRONIZE SPELL_ECHO MAGIC_BOUNCE', 'DONPHAN': 'STURDY TERRALATE TOUGH_HIDE',
    'OCTILLERY': 'SUCTION_CUPS LONG_RANGE MOODY', 'MAMOSWINE': 'OBLIVIOUS PERMAFROST THICK_FAT', 'FARIGIRAF': 'CUD_CHEW ARMOR_TAIL PSYCHILATE',
    'MIGHTYENA': 'INTIMIDATE PACK_LEADER MOXIE', 'BEAUTIFLY': 'SWARM DANCE_FEVER STORM_WINGS', 'SWELLOW': 'GUTS STORM_WINGS SCRAPPY',
    'DELCATTY': 'CUTE_CHARM PURE_FORCE WONDER_SKIN', 'SABLEYE': 'KEEN_EYE NIGHT_HUNTER PRANKSTER', 'AGGRON': 'STURDY ROCK_HEAD IRON_FORTRESS',
    'WAILORD': 'OCEAN_KING WATER_VEIL PRESSURE', 'CAMERUPT': 'LAVA_HEART SOLID_ROCK ANGER_POINT', 'GRUMPIG': 'THICK_FAT SPELL_WEAVER GLUTTONY',
    'FLYGON': 'LEVITATE DESERT_KING WYRM_FURY', 'BANETTE': 'INSOMNIA CURSED_BODY GRAVE_LORD', 'DUSKNOIR': 'PRESSURE GRAVE_LORD FRISK',
    'TROPIUS': 'CHLOROPHYLL HERBAL_CURE HARVEST', 'ABSOL': 'SUPER_LUCK WEAK_SPOT NIGHT_HUNTER', 'FROSLASS': 'SNOW_CLOAK FROST_QUEEN CURSED_BODY',
    'SWALOT': 'LIQUID_OOZE VENOM_EATER GLUTTONY', 'CRADILY': 'SUCTION_CUPS REGROWTH STORM_DRAIN', 'INFERNAPE': 'BLAZE WAR_DANCE IRON_FIST',
    'EMPOLEON': 'TORRENT OCEAN_KING COMPETITIVE', 'STARAPTOR': 'INTIMIDATE STORM_WINGS RECKLESS', 'VESPIQUEN': 'PRESSURE HIVE_QUEEN UNNERVE',
    'PACHIRISU': 'VOLT_ABSORB PICKUP FRIEND_GUARD', 'PURUGLY': 'THICK_FAT INTIMIDATE DEFIANT', 'CHATOT': 'STAGE_STAR KEEN_EYE SONATE',
    'GARCHOMP': 'SAND_VEIL WYRM_PRIDE ROUGH_SKIN', 'HIPPOWDON': 'SAND_STREAM DESERT_KING SAND_FORCE', 'DRAPION': 'BATTLE_ARMOR SNIPER VENOM_KING',
    'BIBAREL': 'SIMPLE UNAWARE HYDROLATE', 'BRONZONG': 'LEVITATE HEATPROOF WARD_SPIRIT', 'SPIRITOMB': 'PRESSURE AMBUSHER SOUL_EATER',
    'STOUTLAND': 'INTIMIDATE PACK_LEADER SCRAPPY', 'UNFEZANT': 'STORM_WINGS SUPER_LUCK RIVALRY', 'GIGALITH': 'STURDY SAND_STREAM CRYSTAL_SKIN',
    'LILLIGANT': 'CHLOROPHYLL DANCE_FEVER OWN_TEMPO', 'KROOKODILE': 'INTIMIDATE MOXIE DESERT_KING', 'VANILLUXE': 'ICE_BODY SNOW_WARNING FROST_QUEEN',
    'BRAVIARY': 'SHEER_FORCE STORM_WINGS DEFIANT', 'HAXORUS': 'RIVALRY MOLD_BREAKER WYRM_PRIDE', 'DURANT': 'SWARM HUSTLE TOUGH_CLAWS',
    'ZEBSTRIKA': 'LIGHTNING_ROD FLEET_FOOT SAP_SIPPER', 'MUSHARNA': 'FOREWARN MIND_EATER TELEPATHY', 'SIMISEAR': 'GLUTTONY HOT_FOOT BLAZE',
    'THROH': 'GUTS COMEBACK MOLD_BREAKER', 'CRUSTLE': 'STURDY HARD_SHELL WEAK_ARMOR', 'CRYOGONAL': 'LEVITATE FROST_HEART MYSTIC_WARD',
    'BEHEEYEM': 'TELEPATHY ARCANE_SPARK ANALYTIC', 'HEATMOR': 'GLUTTONY EMBER_EATER WHITE_SMOKE', 'DELPHOX': 'BLAZE SPELL_WEAVER MAGICIAN',
    'PYROAR': 'RIVALRY UNNERVE PYROLATE', 'CARBINK': 'CLEAR_BODY CRYSTAL_SKIN STURDY', 'AVALUGG': 'ICE_EATER ICE_BODY STURDY',
    'LYCANROC_MIDDAY': 'PACK_LEADER SAND_RUSH STEADFAST', 'KOMMO_O': 'BULLETPROOF SOUNDPROOF WYRM_PRIDE', 'BEWEAR': 'FLUFFY KLUTZ GENTLE_GIANT',
    'RIBOMBEE': 'HONEY_GATHER SHIELD_DUST MIST_DANCER', 'CORVIKNIGHT': 'PRESSURE IRON_FORTRESS MIRROR_ARMOR', 'BOLTUND': 'STRONG_JAW PACK_LEADER COMPETITIVE',
    'THIEVUL': 'NIGHT_HUNTER UNBURDEN STAKEOUT', 'COPPERAJAH': 'SHEER_FORCE IRON_FORTRESS HEAVY_METAL', 'HATTERENE': 'SPELL_WEAVER ANTICIPATION MAGIC_BOUNCE',
    'MABOSSTIFF': 'INTIMIDATE PACK_LEADER STAKEOUT', 'QUAQUAVAL': 'TORRENT WAR_DANCE MOXIE', 'CETITAN': 'THICK_FAT GENTLE_GIANT SHEER_FORCE',
    'FLAMIGO': 'SCRAPPY WAR_DANCE COSTAR', 'VELUZA': 'MOLD_BREAKER MIND_BLADE SHARPNESS', 'GALLADE': 'STEADFAST MIND_BLADE SHARPNESS',
    'EXPLOUD': 'SOUNDPROOF STAGE_STAR SCRAPPY', 'MELOETTA_ARIA': 'SERENE_GRACE STAGE_STAR RESONANCE', 'ARBOLIVA': 'SEED_SOWER FLORALATE HARVEST',
    'REGIGIGAS': 'SLOW_START GENTLE_GIANT PURE_FORCE', 'ORTHWORM': 'EARTH_EATER BRAWN IRON_FORTRESS', 'MIDNIGHT_X': '',
    'GLALIE': 'INNER_FOCUS FROST_FURY CRYSTAL_SKIN', 'TSAREENA': 'QUEENLY_MAJESTY WAR_DANCE SWEET_VEIL', 'COMFEY': 'FLOWER_VEIL TRIAGE FLOWER_CROWN',
    'ROSERADE_ETERNIA': 'FLAME_BODY DANCE_FEVER FLOWER_CROWN', 'DRACEON': 'WYRM_PRIDE INTIMIDATE MYTHIC_HIDE', 'PHANTEON': 'GRAVE_LORD CURSED_BODY PHANTOM_STEP',
    'CHITINEON': 'HIVE_QUEEN SKITTER TINTED_LENS', 'FERREON': 'IRON_FORTRESS STURDY MIRROR_ARMOR', 'TOXEON': 'VENOM_KING POISON_POINT CLEAN_BLOOD',
    'SONEON': 'STAGE_STAR OVERTURE EARMUFFS', 'ZEPHYREON': 'STORM_WINGS GALE_FORCE WIND_RIDER', 'VALOREON': 'WAR_DANCE IRON_HIDE MOXIE',
    'TERREON': 'DESERT_KING SAND_FORCE SAND_FORTRESS', 'LITHOREON': 'BEDROCK SOLID_ROCK ROCK_CATCHER', 'BELLADONYX': 'LIMBER POISON_TOUCH TOXILATE',
}.items() if v}
# never delete these, even if nobody has them
KEEP_ABILITIES = []
