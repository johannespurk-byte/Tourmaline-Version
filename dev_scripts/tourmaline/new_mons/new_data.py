"""Tourmaline: the data of Plaguin and of the ten new evolutions of Eevee.

stats: HP, Attack, Defense, Speed, Sp. Attack, Sp. Defense. Texts are wrapped by the scripts.
learn: (level, move); level 0 = learned on evolving.
"""

# ------------------------------------------------------------------ Eevee
EEVEE_ALL = [(1, 'TACKLE'), (1, 'TAIL_WHIP'), (1, 'HELPING_HAND'), (5, 'SAND_ATTACK')]
EON_LEVELS = (9, 17, 21, 25, 29, 33, 37, 41, 45)
EON_TEACH = ['ATTRACT', 'CUT', 'DIG', 'DOUBLE_TEAM', 'FACADE', 'FLASH', 'FRUSTRATION', 'HIDDEN_POWER', 'HYPER_BEAM', 'IRON_TAIL', 'PROTECT', 'RAIN_DANCE', 'REST', 'RETURN', 'ROAR', 'ROCK_SMASH',
             'SECRET_POWER', 'SHADOW_BALL', 'SUNNY_DAY', 'TAUNT', 'TOXIC', 'BODY_SLAM', 'DOUBLE_EDGE', 'ENDURE', 'MIMIC', 'MUD_SLAP', 'SLEEP_TALK', 'SNORE', 'SUBSTITUTE', 'SWAGGER', 'SWIFT']


def eon(key, de, typ, stats, ab, ev, cat, h, w, color, first, late, teach, dex, dexde, items):
    camel = key.capitalize()
    learn = [(0, first)] + EEVEE_ALL + [(13, 'QUICK_ATTACK')] + list(zip(EON_LEVELS, late))
    hp, a, d, sa, sd, s = stats
    return dict(key=key, camel=camel, de=de, folder=key.lower(), types=(typ,), stats=(hp, a, d, s, sa, sd), ab=ab, ev=ev, exp=184, cat=cat, h=h, w=w, color=color, size=1, catch=45,
                gender='12.5', cycles=35, growth='MEDIUM_FAST', eggs='EGG_GROUP_FIELD', learn=sorted(learn, key=lambda q: q[0]), teach=sorted(set(EON_TEACH + teach)), dex=dex, dexde=dexde, items=items, near='SYLVEON')


MONS = [
 dict(key='PLAGUIN', camel='Plaguin', de='Pestuin', folder='plaguin', types=('POISON', 'ICE'), stats=(85, 60, 90, 70, 115, 100), ab=('VENOM_GLAND', 'FROST_BODY', 'CORROSION'), ev=('SpAttack', 2), exp=182,
      cat='Plague Dr.', h=12, w=385, color='PURPLE', size=1, catch=60, gender='50', cycles=20, growth='MEDIUM_SLOW', eggs='EGG_GROUP_WATER_1, EGG_GROUP_FLYING', near='GLALIE', mega='PLAGUIN_MEGA', items=('ITEM_NEVER_MELT_ICE', 'ITEM_BLACK_SLUDGE'),
      learn=[(1, 'POISON_GAS'), (1, 'POWDER_SNOW'), (1, 'PECK'), (6, 'SMOG'), (11, 'ICY_WIND'), (16, 'CLEAR_SMOG'), (21, 'MIASMA'), (25, 'HAZE'), (29, 'FROST_BREATH'), (33, 'VENOSHOCK'), (37, 'COLD_SNAP'),
             (41, 'SLUDGE_BOMB'), (45, 'PURIFY'), (49, 'ICE_BEAM'), (53, 'ACID_FLOOD'), (57, 'FREEZE_DRY'), (62, 'BLIZZARD')],
      teach=['TOXIC', 'HAIL', 'HIDDEN_POWER', 'TAUNT', 'ICE_BEAM', 'BLIZZARD', 'HYPER_BEAM', 'PROTECT', 'RAIN_DANCE', 'SAFEGUARD', 'FRUSTRATION', 'RETURN', 'SHADOW_BALL', 'DOUBLE_TEAM', 'SLUDGE_BOMB', 'TORMENT', 'FACADE',
             'SECRET_POWER', 'REST', 'ATTRACT', 'THIEF', 'SKILL_SWAP', 'SNATCH', 'SURF', 'DIVE', 'WATER_PULSE', 'WATERFALL', 'ICY_WIND', 'ENDURE', 'MIMIC', 'SLEEP_TALK', 'SNORE', 'SUBSTITUTE', 'SWAGGER', 'PSYCHIC', 'FLASH', 'BODY_SLAM', 'DOUBLE_EDGE'],
      dex='Its beak is a mask of ice. It walks from town to town, breathes in sicknesses and freezes them in little bottles so that they harm nobody.',
      dexde='Sein Schnabel ist eine Maske aus Eis. Es zieht von Ort zu Ort, atmet Krankheiten ein und friert sie in kleinen Flaschen ein.'),
 eon('VALOREON', 'Bravura', 'FIGHTING', (95, 130, 65, 60, 65, 110), ('MARTIAL_SPIRIT', 'IRON_HIDE', 'MOXIE'), ('Attack', 2), 'Brave', 10, 262, 'RED', 'DOUBLE_KICK',
     ['MACH_PUNCH', 'LOW_SWEEP', 'BULK_UP', 'BRICK_BREAK', 'COUNTER_JAB', 'SPINNING_HEEL', 'DRAIN_PUNCH', 'CROSS_CHOP', 'CLOSE_COMBAT'], ['BULK_UP', 'BRICK_BREAK', 'FOCUS_PUNCH', 'STRENGTH', 'AERIAL_ACE', 'ROCK_TOMB'],
     'It ties its headband anew before every fight. It never strikes from behind, and it bows to whoever beats it.',
     'Vor jedem Kampf bindet es sein Stirnband neu. Es greift nie von hinten an und verneigt sich vor jedem, der es besiegt.', ('ITEM_ORAN_BERRY', 'ITEM_BLACK_BELT')),
 eon('PHANTEON', 'Spektrala', 'GHOST', (95, 60, 65, 130, 65, 110), ('SPECTRAL_HEART', 'CURSED_BODY', 'PHANTOM_STEP'), ('SpAttack', 2), 'Wisp', 10, 1, 'BLUE', 'HEX',
     ['ASTONISH', 'CONFUSE_RAY', 'OMINOUS_WIND', 'SOUL_SIPHON', 'WILL_O_WISP', 'GRAVE_CHILL', 'SHADOW_BALL', 'ECTOPLASM', 'DESTINY_BOND'], ['CALM_MIND', 'PSYCHIC', 'THIEF', 'SKILL_SWAP', 'SNATCH', 'TORMENT', 'DREAM_EATER'],
     'Its legs fade into mist, and it leaves no tracks in the snow. The lights in its mane guide lost children home.',
     'Seine Beine vergehen zu Nebel, und im Schnee bleibt keine Spur. Die Irrlichter seiner Mähne führen verirrte Kinder heim.', ('ITEM_ORAN_BERRY', 'ITEM_SPELL_TAG')),
 eon('DRACEON', 'Drakonira', 'DRAGON', (110, 130, 95, 65, 65, 60), ('WYRM_FURY', 'INTIMIDATE', 'MYTHIC_HIDE'), ('Attack', 2), 'Scale', 11, 348, 'GREEN', 'DRAGON_BREATH',
     ['TWISTER', 'BREAKING_SWIPE', 'DRAGON_DASH', 'DRAGON_CLAW', 'DRAGON_DANCE', 'WYRM_BITE', 'DRAGON_LANCE', 'DRAKE_DIVE', 'OUTRAGE'], ['DRAGON_CLAW', 'FLAMETHROWER', 'STRENGTH', 'ROCK_TOMB', 'AERIAL_ACE'],
     'The blood of an old dragon awoke in it. When it is angry, the golden frill on its neck stands up and glows.',
     'In ihm ist das Blut eines alten Drachen erwacht. Ist es wütend, stellt sich seine goldene Halskrause auf und glüht.', ('ITEM_ORAN_BERRY', 'ITEM_DRAGON_FANG')),
 eon('CHITINEON', 'Chitina', 'BUG', (65, 110, 95, 60, 65, 130), ('HIVE_MIND', 'SKITTER', 'TINTED_LENS'), ('Speed', 2), 'Rose Beetle', 9, 171, 'GREEN', 'BUG_BITE',
     ['FURY_CUTTER', 'STRUGGLE_BUG', 'POUNCE', 'CHITIN_BASH', 'AGILITY', 'U_TURN', 'X_SCISSOR', 'LUNGE', 'MEGAHORN'], ['GIGA_DRAIN', 'AERIAL_ACE', 'SWORDS_DANCE', 'SOLAR_BEAM'],
     'By day it sleeps in rose blossoms. At night its wing cases shimmer in every color, and it dances through the woods.',
     'Tagsüber schläft es in Rosenblüten. Nachts schimmern seine Flügeldecken in allen Farben, und es tanzt durch den Wald.', ('ITEM_ORAN_BERRY', 'ITEM_SILVER_POWDER')),
 eon('FERREON', 'Ferrura', 'STEEL', (65, 95, 130, 60, 110, 65), ('FORGE_HEART', 'STURDY', 'MIRROR_ARMOR'), ('Defense', 2), 'Knight', 10, 642, 'GRAY', 'METAL_CLAW',
     ['BULLET_PUNCH', 'METAL_SOUND', 'IRON_DEFENSE', 'SMART_STRIKE', 'KINGS_SHIELD', 'IRON_HEAD', 'SWORDS_DANCE', 'RAPIER_THRUST', 'HEAVY_SLAM'], ['STEEL_WING', 'REFLECT', 'SAFEGUARD', 'STRENGTH', 'AERIAL_ACE', 'SWORDS_DANCE'],
     'It polishes its armor every evening. Its tail is a blade, yet it only draws it to protect somebody else.',
     'Jeden Abend poliert es seine Rüstung. Sein Schweif ist eine Klinge, doch es zieht sie nur, um andere zu beschützen.', ('ITEM_ORAN_BERRY', 'ITEM_METAL_COAT')),
 eon('LITHOREON', 'Lithura', 'ROCK', (110, 95, 130, 60, 65, 65), ('BEDROCK', 'SOLID_ROCK', 'ROCK_CATCHER'), ('Defense', 2), 'Gemstone', 10, 710, 'GRAY', 'ROCK_THROW',
     ['ROLLOUT', 'ROCK_POLISH', 'SMACK_DOWN', 'ACCELEROCK', 'STEALTH_ROCK', 'ROCK_SLIDE', 'CRYSTAL_LANCE', 'CORNERSTONE', 'STONE_EDGE'], ['SANDSTORM', 'ROCK_TOMB', 'EARTHQUAKE', 'STRENGTH', 'ROCK_SLIDE'],
     'Tourmalines grow in its mane. It can stand still for so long that hikers mistake it for a rock and sit down on it.',
     'In seiner Mähne wachsen Turmaline. Es steht so lange still, dass Wanderer es für einen Felsen halten und sich daraufsetzen.', ('ITEM_ORAN_BERRY', 'ITEM_HARD_STONE')),
 eon('TERREON', 'Terrana', 'GROUND', (130, 110, 95, 65, 60, 65), ('BEDROCK_POWER', 'SAND_FORCE', 'SAND_FORTRESS'), ('HP', 2), 'Dune Fox', 10, 304, 'YELLOW', 'MUD_SHOT',
     ['MUD_SLAP', 'SAND_TOMB', 'BULLDOZE', 'TUNNEL_STRIKE', 'SANDSTORM', 'DRILL_RUN', 'SHORE_UP', 'HIGH_HORSEPOWER', 'EARTHQUAKE'], ['SANDSTORM', 'EARTHQUAKE', 'ROCK_TOMB', 'STRENGTH'],
     'With its big ears it hears water flowing deep below the desert. Old cave paintings show it leading whole tribes.',
     'Mit seinen großen Ohren hört es Wasser tief unter der Wüste. Alte Höhlenbilder zeigen, wie es ganze Völker führte.', ('ITEM_ORAN_BERRY', 'ITEM_SOFT_SAND')),
 eon('TOXEON', 'Toxiana', 'POISON', (110, 65, 65, 95, 130, 60), ('VENOM_GLAND', 'POISON_POINT', 'CLEAN_BLOOD'), ('SpDefense', 2), 'Warning', 10, 236, 'PURPLE', 'ACID_SPRAY',
     ['POISON_STING', 'POISON_GAS', 'VENOSHOCK', 'CORRODE', 'TOXIC', 'VENOM_DRAIN', 'SLUDGE_BOMB', 'BANEFUL_BUNKER', 'SLUDGE_WAVE'], ['SLUDGE_BOMB', 'GIGA_DRAIN', 'THIEF', 'TORMENT', 'PSYCHIC'],
     'The bright rings on its fur are a warning. A drop from its tail cures or paralyzes, and only it knows which.',
     'Die grellen Ringe im Fell sind eine Warnung. Ein Tropfen von seinem Schweif heilt oder lähmt, und nur es selbst weiß, was.', ('ITEM_ORAN_BERRY', 'ITEM_POISON_BARB')),
 eon('SONEON', 'Melodira', 'SOUND', (95, 65, 60, 130, 110, 65), ('RESONANCE', 'OVERTURE', 'EARMUFFS'), ('SpAttack', 2), 'Melody', 10, 228, 'PINK', 'ECHOED_VOICE',
     ['SOUND_WAVE', 'SING', 'CHORUS', 'JAMMING', 'HEAL_BELL', 'HYPER_VOICE', 'BLUE_NOTE', 'TUNE_UP', 'ARIA'], ['CALM_MIND', 'PSYCHIC', 'LIGHT_SCREEN', 'REFLECT', 'SAFEGUARD', 'SKILL_SWAP'],
     'Its ears are horns that make every sound beautiful. If two of them meet, they sing in harmony until dawn.',
     'Seine Ohren sind Trichter, die jeden Laut schön klingen lassen. Treffen sich zwei, singen sie zweistimmig bis zum Morgen.', ('ITEM_ORAN_BERRY', 'ITEM_THROAT_SPRAY')),
 eon('ZEPHYREON', 'Zephira', 'FLYING', (65, 60, 65, 110, 95, 130), ('SKY_LORD', 'GALE_FORCE', 'WIND_RIDER'), ('Speed', 2), 'Zephyr', 10, 84, 'BLUE', 'GUST',
     ['PECK', 'AIR_CUTTER', 'TAILWIND', 'DOWNBURST', 'ROOST', 'AIR_SLASH', 'FEATHER_DANCE', 'GALE_LASH', 'HURRICANE'], ['AERIAL_ACE', 'FLY', 'STEEL_WING', 'ICY_WIND'],
     'It is so light that it runs across clouds. Where it shakes its tail, a warm wind blows for the rest of the day.',
     'Es ist so leicht, dass es über Wolken läuft. Wo es seinen Schweif schüttelt, weht den ganzen Tag ein warmer Wind.', ('ITEM_ORAN_BERRY', 'ITEM_SHARP_BEAK')),
]

MEGAS = [
 dict(key='PLAGUIN_MEGA', base='PLAGUIN', camel='PlaguinMega', folder='plaguin/mega', stats=(85, 70, 115, 70, 155, 125), ab='FROST_PLAGUE', stone='PLAGUINITE', stone_en='Plaguinite', stone_de='Pestuinnit', h=17, w=512,
      icon=((108, 44, 152), (200, 124, 232)), icon2=((60, 124, 176), (200, 240, 252)),
      dex='All the sickness it ever froze has become its cloak. Even steel turns brittle and rusts in its cold breath.',
      dexde='All die Krankheiten, die es je eingefroren hat, sind sein Umhang geworden. In seinem kalten Atem rostet sogar Stahl.'),
]
BY = {m['key']: m for m in MONS}

# ------------------------------------------------------------------ forms of Eternia: the dream sheep
DREAM_TEACH = ['CALM_MIND', 'PSYCHIC', 'SHADOW_BALL', 'SKILL_SWAP', 'TAUNT', 'THIEF', 'TOXIC', 'HIDDEN_POWER', 'LIGHT_SCREEN', 'REFLECT', 'PROTECT', 'RAIN_DANCE', 'SAFEGUARD', 'FRUSTRATION', 'RETURN', 'DOUBLE_TEAM', 'FACADE', 'SECRET_POWER', 'REST', 'ATTRACT', 'FLASH', 'DREAM_EATER', 'BODY_SLAM', 'DOUBLE_EDGE', 'ENDURE', 'MIMIC', 'SLEEP_TALK', 'SNORE', 'SUBSTITUTE', 'SWAGGER', 'SWIFT']
DREAM_AB = ('DROWSY_FUR', 'PSI_FOCUS', 'DEEP_CALM')
DREAM = dict(ab=DREAM_AB, gender='50', cycles=20, growth='MEDIUM_SLOW', eggs='EGG_GROUP_MONSTER, EGG_GROUP_FIELD', near='AMPHAROS')
MONS += [
 dict(DREAM, key='MAREEP_ETERNIA', camel='MareepEternia', name='Mareep', dexkey='MAREEP', de='Voltilamm', folder='mareep/eternia', types=('PSYCHIC',), stats=(55, 40, 40, 35, 65, 45), ev=('SpAttack', 1), exp=63, cat='Dream Wool', h=6, w=78,
      color='BLUE', size=0, catch=235, items=('ITEM_STARDUST', 'ITEM_EVIOLITE'), forms='sMareepFormSpeciesIdTable', evo='{EVO_LEVEL, 15, SPECIES_FLAAFFY_ETERNIA}', teach=DREAM_TEACH,
      learn=[(1, 'TACKLE'), (1, 'GROWL'), (4, 'CONFUSION'), (8, 'HYPNOSIS'), (11, 'SWIFT'), (15, 'COTTON_SPORE'), (18, 'PSYBEAM'), (22, 'TAKE_DOWN'), (25, 'CALM_MIND'), (29, 'DREAM_EATER'), (32, 'COTTON_GUARD'), (36, 'PSYCHIC'), (40, 'LIGHT_SCREEN'), (45, 'FUTURE_SIGHT')],
      dex='If you count the stars in its wool, you fall asleep before the tenth. The small moon in its tail shows what you dream of.',
      dexde='Wer die Sterne in seiner Wolle zählt, schläft vor dem zehnten ein. Die Kugel an seinem Schweif zeigt, was man träumt.'),
 dict(DREAM, key='FLAAFFY_ETERNIA', camel='FlaaffyEternia', name='Flaaffy', dexkey='FLAAFFY', de='Waaty', folder='flaaffy/eternia', types=('PSYCHIC', 'DARK'), stats=(70, 55, 55, 45, 80, 60), ev=('SpAttack', 2), exp=142, cat='Dream Wool', h=8, w=133,
      color='PURPLE', size=1, catch=120, items=('ITEM_STARDUST', 'ITEM_EVIOLITE'), forms='sFlaaffyFormSpeciesIdTable', evo='{EVO_LEVEL, 30, SPECIES_AMPHAROS_ETERNIA, CONDITIONS({IF_TIME, TIME_NIGHT})}', teach=DREAM_TEACH + ['DARK_PULSE'],
      learn=[(1, 'TACKLE'), (1, 'GROWL'), (1, 'CONFUSION'), (1, 'HYPNOSIS'), (11, 'SWIFT'), (16, 'COTTON_SPORE'), (20, 'PSYBEAM'), (25, 'SNARL'), (29, 'CALM_MIND'), (34, 'DREAM_EATER'), (38, 'COTTON_GUARD'), (43, 'PSYCHIC'), (47, 'DARK_PULSE'), (52, 'FUTURE_SIGHT')],
      dex='It shakes its wool over sleeping towns at night. Wherever a star falls down, nobody has a nightmare.',
      dexde='Nachts schüttelt es seine Wolle über schlafenden Städten aus. Wo ein Stern hinfällt, hat niemand einen Albtraum.'),
 dict(DREAM, key='AMPHAROS_ETERNIA', camel='AmpharosEternia', name='Ampharos', dexkey='AMPHAROS', de='Ampharos', folder='ampharos/eternia', types=('PSYCHIC', 'DARK'), stats=(90, 75, 85, 55, 115, 90), ev=('SpAttack', 3), exp=260, cat='Dream', h=14, w=615,
      color='BLUE', size=2, catch=45, items=('ITEM_STARDUST', 'ITEM_STAR_PIECE'), forms='sAmpharosFormSpeciesIdTable', teach=DREAM_TEACH + ['DARK_PULSE', 'HYPER_BEAM', 'STRENGTH', 'BRICK_BREAK'],
      learn=[(0, 'NIGHTFALL'), (1, 'MOONBLAST'), (1, 'CONFUSION'), (1, 'HYPNOSIS'), (1, 'SWIFT'), (16, 'COTTON_SPORE'), (20, 'PSYBEAM'), (25, 'SNARL'), (29, 'CALM_MIND'), (35, 'DREAM_EATER'), (40, 'COTTON_GUARD'), (46, 'PSYCHIC'), (51, 'DARK_PULSE'), (57, 'FUTURE_SIGHT'), (62, 'MOONBLAST')],
      dex='In its glowing ball it keeps the dreams of a whole town. Sailors who were lost at sea saw their home in it.',
      dexde='In seiner leuchtenden Kugel bewahrt es die Träume einer ganzen Stadt. Verirrte Seeleute sahen darin ihr Zuhause.'),
]

# ------------------------------------------------------------------ forms of Eternia, package 2
FORM_TEACH = ['ATTRACT', 'DOUBLE_TEAM', 'FACADE', 'FRUSTRATION', 'HIDDEN_POWER', 'PROTECT', 'REST', 'RETURN', 'SECRET_POWER', 'TOXIC', 'BODY_SLAM', 'DOUBLE_EDGE', 'ENDURE', 'MIMIC', 'SLEEP_TALK', 'SNORE', 'SUBSTITUTE', 'SWAGGER']


def form(key, de, types, stats, ab, ev, exp, cat, h, w, color, size, teach, learn, dex, dexde, evo=None, **k):
    """stats: HP, Attack, Defense, Speed, Sp. Attack, Sp. Defense, as the original"""
    camel = key.capitalize()
    m = dict(key=key + '_ETERNIA', camel=camel + 'Eternia', name=camel, dexkey=key, de=de, folder=key.lower() + '/eternia', types=types, stats=stats, ab=ab, ev=ev, exp=exp, cat=cat, h=h, w=w, color=color, size=size,
             teach=sorted(set(FORM_TEACH + teach)), learn=learn, dex=dex, dexde=dexde, forms='s%sFormSpeciesIdTable' % camel, near=key, **k)
    if evo:
        m['evo'] = evo
    return m


ROSE_AB = ('FLAME_BODY', 'KINDLING', 'LEAF_CATCHER')
ROSE = dict(gender='50', cycles=20, growth='MEDIUM_SLOW', items=('ITEM_CHARCOAL', 'ITEM_MIRACLE_SEED'))
ROSE_TEACH = ['SUNNY_DAY', 'FLAMETHROWER', 'FIRE_BLAST', 'OVERHEAT', 'WILL_O_WISP', 'GIGA_DRAIN', 'SOLAR_BEAM', 'BULLET_SEED', 'ENERGY_BALL', 'DAZZLING_GLEAM', 'SHADOW_BALL', 'SWIFT', 'FLASH', 'CUT']
GEM_AB = ('STATIC', 'OVERCHARGE', 'STURDY')
GEM = dict(gender='50', cycles=15, growth='MEDIUM_SLOW', eggs='EGG_GROUP_MINERAL', items=('ITEM_HARD_STONE', 'ITEM_CELL_BATTERY'), ab=GEM_AB)
GEM_TEACH = ['ROCK_TOMB', 'ROCK_SMASH', 'SANDSTORM', 'THUNDERBOLT', 'THUNDER', 'SHOCK_WAVE', 'RAIN_DANCE', 'STRENGTH', 'EARTHQUAKE', 'DIG', 'ROCK_SLIDE', 'ROLLOUT', 'THUNDER_WAVE', 'EXPLOSION', 'SELF_DESTRUCT', 'FLASH']
MOTH = dict(gender='50', cycles=15, growth='MEDIUM_FAST', eggs='EGG_GROUP_BUG', items=('ITEM_SILVER_POWDER', 'ITEM_SPELL_TAG'))
MOTH_TEACH = ['GIGA_DRAIN', 'SHADOW_BALL', 'PSYCHIC', 'SAFEGUARD', 'SUNNY_DAY', 'RAIN_DANCE', 'AERIAL_ACE', 'THIEF', 'SKILL_SWAP', 'DREAM_EATER', 'SWIFT', 'FLASH']
NILE = dict(gender='12.5', cycles=20, growth='MEDIUM_SLOW', eggs='EGG_GROUP_FIELD, EGG_GROUP_DRAGON', catch=45, items=('ITEM_SOFT_SAND', 'ITEM_TWISTED_SPOON'))
NILE_TEACH = ['SANDSTORM', 'DIG', 'EARTHQUAKE', 'ROCK_TOMB', 'CALM_MIND', 'TAUNT', 'LIGHT_SCREEN', 'REFLECT', 'IRON_TAIL', 'MUD_SLAP', 'SUNNY_DAY']
DRUM = dict(gender='12.5', cycles=20, growth='MEDIUM_SLOW', eggs='EGG_GROUP_FIELD, EGG_GROUP_HUMAN_LIKE', catch=45, items=('ITEM_THROAT_SPRAY', 'ITEM_BLACK_BELT'))
DRUM_TEACH = ['ROAR', 'HYPER_VOICE', 'BRICK_BREAK', 'BULK_UP', 'DIG', 'TAUNT', 'TORMENT', 'ROCK_SMASH', 'STRENGTH', 'IRON_TAIL', 'AERIAL_ACE', 'CUT', 'MEGA_PUNCH', 'MEGA_KICK', 'SEISMIC_TOSS', 'COUNTER', 'DYNAMIC_PUNCH', 'THUNDER_PUNCH', 'FIRE_PUNCH', 'SWIFT']
BATH = dict(gender='50', cycles=20, growth='MEDIUM_SLOW', eggs='EGG_GROUP_WATER_1, EGG_GROUP_FIELD', items=('ITEM_MYSTIC_WATER', 'ITEM_CHARCOAL'))
BATH_TEACH = ['WATER_PULSE', 'SURF', 'WATERFALL', 'DIVE', 'RAIN_DANCE', 'SUNNY_DAY', 'IRON_TAIL', 'EARTHQUAKE', 'STRENGTH', 'ROCK_SMASH', 'ROAR', 'ROCK_TOMB', 'ROLLOUT', 'DEFENSE_CURL', 'SCALD', 'WILL_O_WISP']

MONS += [
 # ---- ember roses
 form('BUDEW', 'Knospi', ('GRASS', 'FIRE'), (40, 30, 35, 55, 50, 70), ROSE_AB, ('SpAttack', 1), 56, 'Ember Bud', 2, 12, 'RED', 0, ROSE_TEACH,
      [(1, 'ABSORB'), (1, 'GROWTH'), (4, 'EMBER'), (7, 'STUN_SPORE'), (10, 'MEGA_DRAIN'), (13, 'KINDLE'), (16, 'WORRY_SEED'), (20, 'FIRE_SPIN'), (25, 'SYNTHESIS'), (30, 'GIGA_DRAIN')],
      'It sprouts from ash that is still warm. If you hold its buds to your ears in winter, they never get cold.',
      'Es keimt in Asche, die noch warm ist. Wer im Winter seine Knospen an die Ohren hält, friert nicht mehr.',
      '{EVO_LEVEL, 0, SPECIES_ROSELIA_ETERNIA, CONDITIONS({IF_MIN_FRIENDSHIP, FRIENDSHIP_EVO_THRESHOLD}, {IF_NOT_TIME, TIME_NIGHT})}', catch=255, **dict(ROSE, eggs='EGG_GROUP_NO_EGGS_DISCOVERED')),
 form('ROSELIA', 'Roselia', ('FIRE', 'FAIRY'), (50, 60, 45, 65, 100, 80), ROSE_AB, ('SpAttack', 2), 140, 'Ember Rose', 3, 20, 'RED', 1, ROSE_TEACH + ['PSYCHIC'],
      [(1, 'ABSORB'), (1, 'GROWTH'), (1, 'EMBER'), (7, 'STUN_SPORE'), (10, 'MEGA_DRAIN'), (13, 'KINDLE'), (17, 'FAIRY_WIND'), (21, 'FIRE_SPIN'), (25, 'MAGICAL_LEAF'), (29, 'DRAINING_KISS'), (33, 'FLAME_BURST'), (37, 'AROMATHERAPY'), (41, 'FIERY_DANCE'), (45, 'DAZZLING_GLEAM'), (50, 'PETAL_DANCE')],
      'The petals of its roses glow like coals. Lovers let it light their lanterns so that they never go out.',
      'Die Blüten seiner Rosen glimmen wie Kohlen. Verliebte lassen sich von ihm Laternen anzünden, die nie ausgehen sollen.',
      '{EVO_ITEM, ITEM_FIRE_STONE, SPECIES_ROSERADE_ETERNIA}', catch=150, **dict(ROSE, eggs='EGG_GROUP_FAIRY, EGG_GROUP_GRASS')),
 form('ROSERADE', 'Roserade', ('FIRE', 'FAIRY'), (60, 70, 65, 90, 125, 105), ('FLAME_BODY', 'KINDLING', 'DANCE_FEVER'), ('SpAttack', 3), 261, 'Fire Dance', 9, 145, 'RED', 2, ROSE_TEACH + ['PSYCHIC', 'HYPER_BEAM'],
      [(0, 'FIERY_DANCE'), (1, 'ABSORB'), (1, 'GROWTH'), (1, 'EMBER'), (1, 'FAIRY_WIND'), (1, 'MAGICAL_LEAF'), (1, 'DRAINING_KISS'), (1, 'MYSTICAL_FIRE'), (36, 'FLAMETHROWER'), (42, 'QUIVER_DANCE'), (48, 'MOONBLAST'), (55, 'PETAL_DANCE'), (62, 'OVERHEAT')],
      'Behind its mask of ash it dances until its cape throws sparks. Nobody has ever seen the last step of the dance.',
      'Hinter seiner Maske aus Asche tanzt es, bis sein Umhang Funken wirft. Den letzten Schritt hat nie jemand gesehen.', catch=75, **dict(ROSE, eggs='EGG_GROUP_FAIRY, EGG_GROUP_GRASS')),
 # ---- tourmaline golems
 form('ROLYCOLY', 'Klonkett', ('ROCK',), (30, 40, 50, 30, 40, 50), ev=('Defense', 1), exp=48, cat='Gemstone', h=3, w=120, color='GRAY', size=0, teach=GEM_TEACH,
      learn=[(1, 'TACKLE'), (1, 'CHARGE'), (5, 'SMACK_DOWN'), (8, 'THUNDER_SHOCK'), (11, 'ROCK_POLISH'), (15, 'ANCIENT_POWER'), (20, 'SPARK'), (25, 'STEALTH_ROCK'), (30, 'GEM_FLASH'), (35, 'POWER_GEM')],
      dex='It ate tourmalines instead of coal. When it rolls downhill, its crystals charge up and the dust on it stands on end.',
      dexde='Es fraß Turmaline statt Kohle. Rollt es bergab, laden sich seine Kristalle auf und der Staub auf ihm steht zu Berge.',
      evo='{EVO_LEVEL, 18, SPECIES_CARKOL_ETERNIA}', catch=255, **GEM),
 form('CARKOL', 'Wagong', ('ROCK', 'ELECTRIC'), (80, 60, 90, 50, 60, 70), ev=('Defense', 2), exp=144, cat='Gemstone', h=11, w=780, color='GRAY', size=1, teach=GEM_TEACH,
      learn=[(0, 'STATIC_FIELD'), (1, 'TACKLE'), (1, 'CHARGE'), (1, 'SMACK_DOWN'), (1, 'THUNDER_SHOCK'), (15, 'ANCIENT_POWER'), (21, 'SPARK'), (26, 'STEALTH_ROCK'), (31, 'GEM_FLASH'), (36, 'DISCHARGE'), (41, 'POWER_GEM'), (46, 'ROCK_SLIDE'), (52, 'THUNDERBOLT')],
      dex='Its load of gems hums under pressure. In old mines, a single one of them lit up all the tunnels at night.',
      dexde='Seine Ladung aus Edelsteinen summt unter Druck. In alten Minen beleuchtete ein einziges nachts alle Stollen.',
      evo='{EVO_ITEM, ITEM_THUNDER_STONE, SPECIES_COALOSSAL_ETERNIA}', catch=120, **GEM),
 form('COALOSSAL', 'Montecarbo', ('ROCK', 'ELECTRIC'), (110, 80, 120, 30, 80, 90), ev=('Defense', 3), exp=255, cat='Gemstone', h=28, w=3105, color='GRAY', size=2, teach=GEM_TEACH + ['HYPER_BEAM', 'BRICK_BREAK', 'BODY_PRESS', 'THUNDER_PUNCH'],
      learn=[(0, 'CRYSTAL_LANCE'), (1, 'TACKLE'), (1, 'CHARGE'), (1, 'SMACK_DOWN'), (1, 'THUNDER_SHOCK'), (1, 'STATIC_FIELD'), (31, 'GEM_FLASH'), (37, 'DISCHARGE'), (43, 'POWER_GEM'), (48, 'ROCK_SLIDE'), (54, 'THUNDERBOLT'), (60, 'GEODE_BURST'), (66, 'OVERLOAD')],
      dex='A mountain of tourmaline grows on its back. It is gentle, but anyone who tries to steal a gem gets a shock.',
      dexde='Auf seinem Rücken wächst ein Berg aus Turmalin. Es ist sanft, doch wer einen Stein stehlen will, bekommt einen Schlag.',
      catch=45, mega='COALOSSAL_ETERNIA_MEGA', **GEM),
 # ---- death's-head moths
 form('CATERPIE', 'Raupy', ('BUG',), (50, 35, 40, 55, 40, 40), ('SHIELD_DUST', 'RUN_AWAY', 'PHANTOM_STEP'), ('HP', 1), 39, 'Lantern Worm', 3, 29, 'PURPLE', 0, ['GIGA_DRAIN'],
      [(1, 'TACKLE'), (1, 'STRING_SHOT'), (1, 'ASTONISH'), (5, 'STRUGGLE_BUG'), (9, 'BUG_BITE'), (15, 'CONFUSE_RAY')],
      'It crawls over old graves at night. The shine of its eyes shows lost wanderers the way back to the village.',
      'Nachts kriecht es über alte Gräber. Das Licht seiner Augen zeigt verirrten Wanderern den Weg zurück ins Dorf.',
      '{EVO_LEVEL, 7, SPECIES_METAPOD_ETERNIA}', catch=255, **MOTH),
 form('METAPOD', 'Safcon', ('BUG', 'GHOST'), (60, 25, 100, 35, 40, 75), ('SHED_SKIN', 'STURDY_SHELL', 'SHED_SKIN'), ('Defense', 2), 72, 'Shroud', 7, 99, 'WHITE', 1, ['GIGA_DRAIN', 'SHADOW_BALL'],
      [(0, 'COCOON'), (1, 'HARDEN'), (1, 'ASTONISH'), (1, 'STRUGGLE_BUG'), (9, 'BUG_BITE'), (12, 'NIGHT_SHADE'), (16, 'CONFUSE_RAY')],
      'It wraps itself in cloth from another world. If you listen closely, you hear soft voices telling it stories.',
      'Es wickelt sich in Stoff aus einer anderen Welt. Wer genau hinhört, vernimmt leise Stimmen, die ihm Geschichten erzählen.',
      '{EVO_LEVEL, 10, SPECIES_BUTTERFREE_ETERNIA, CONDITIONS({IF_TIME, TIME_NIGHT})}', catch=120, **MOTH),
 form('BUTTERFREE', 'Smettbo', ('BUG', 'GHOST'), (75, 45, 65, 95, 110, 95), ('COMPOUND_EYES', 'SPECTRAL_HEART', 'INFILTRATOR'), ('SpAttack', 2), 198, 'Soul Moth', 11, 320, 'PURPLE', 2, MOTH_TEACH + ['HYPER_BEAM'],
      [(0, 'GUST'), (1, 'TACKLE'), (1, 'ASTONISH'), (1, 'STRUGGLE_BUG'), (12, 'SLEEP_POWDER'), (13, 'STUN_SPORE'), (16, 'OMINOUS_WIND'), (20, 'SILVER_WIND'), (24, 'SOUL_SIPHON'), (28, 'HEX'), (32, 'TAILWIND'), (36, 'BUG_BUZZ'), (40, 'SHADOW_BALL'), (45, 'QUIVER_DANCE'), (50, 'ECTOPLASM'), (55, 'POLLEN_BURST')],
      'It flies ahead of lost souls so that they are not afraid. Its skull pattern is not a threat but a greeting.',
      'Es fliegt verirrten Seelen voraus, damit sie sich nicht fürchten. Sein Schädelmuster ist keine Drohung, sondern ein Gruß.', catch=45, mega='BUTTERFREE_ETERNIA_MEGA', **MOTH),
 # ---- desert serpents
 form('SNIVY', 'Serpifeu', ('GROUND',), (45, 45, 55, 63, 45, 55), ('SAND_VEIL', 'BEDROCK_POWER', 'MIND_SHIELD'), ('Speed', 1), 62, 'Desert Snake', 6, 81, 'YELLOW', 0, NILE_TEACH,
      [(1, 'TACKLE'), (1, 'LEER'), (4, 'SAND_ATTACK'), (7, 'MUD_SLAP'), (10, 'WRAP'), (13, 'SAND_TOMB'), (16, 'GROWTH'), (19, 'CONFUSION'), (22, 'MUD_SHOT'), (25, 'COIL'), (28, 'SCORCHING_SANDS'), (32, 'SHORE_UP'), (36, 'EARTH_POWER')],
      'It is a child of the royal court and knows it. It only walks on sand that nobody has stepped on before.',
      'Es ist ein Kind des Königshofs und weiß das auch. Es läuft nur über Sand, den vor ihm noch niemand betreten hat.',
      '{EVO_LEVEL, 17, SPECIES_SERVINE_ETERNIA}', **NILE),
 form('SERVINE', 'Efoserp', ('GROUND', 'PSYCHIC'), (60, 60, 75, 83, 60, 75), ('SAND_VEIL', 'BEDROCK_POWER', 'MIND_SHIELD'), ('Speed', 2), 145, 'Desert Snake', 8, 160, 'YELLOW', 1, NILE_TEACH + ['PSYCHIC', 'SKILL_SWAP'],
      [(0, 'PSYBEAM'), (1, 'TACKLE'), (1, 'LEER'), (1, 'SAND_ATTACK'), (1, 'MUD_SLAP'), (13, 'SAND_TOMB'), (16, 'GROWTH'), (20, 'CONFUSION'), (24, 'MUD_SHOT'), (28, 'COIL'), (32, 'SCORCHING_SANDS'), (36, 'SHORE_UP'), (40, 'EARTH_POWER'), (44, 'PSYCHIC')],
      'The eyes on its hood can see through a sandstorm. It leads caravans to water, but it demands a bow first.',
      'Die Augen auf seiner Haube sehen durch jeden Sandsturm. Es führt Karawanen zum Wasser, verlangt aber erst eine Verbeugung.',
      '{EVO_LEVEL, 36, SPECIES_SERPERIOR_ETERNIA}', **NILE),
 form('SERPERIOR', 'Serpiroyal', ('GROUND', 'PSYCHIC'), (75, 75, 95, 113, 75, 95), ('SAND_VEIL', 'SAND_SAGE', 'MAGIC_BOUNCE'), ('Speed', 3), 238, 'Pharaoh', 33, 630, 'YELLOW', 2, NILE_TEACH + ['PSYCHIC', 'SKILL_SWAP', 'HYPER_BEAM', 'STRENGTH', 'ROAR'],
      [(0, 'GEO_PULSE'), (1, 'TACKLE'), (1, 'LEER'), (1, 'SAND_ATTACK'), (1, 'PSYBEAM'), (13, 'SAND_TOMB'), (16, 'GROWTH'), (20, 'CONFUSION'), (24, 'MUD_SHOT'), (28, 'COIL'), (32, 'SCORCHING_SANDS'), (38, 'SHORE_UP'), (44, 'EARTH_POWER'), (50, 'PSYCHIC'), (56, 'CALM_MIND'), (62, 'SANDSEAR_STORM')],
      'The queen of the desert. A single look from her hood stops a storm. King Cobras stand guard at her court.',
      'Die Königin der Wüste. Ein einziger Blick ihrer Haube hält einen Sturm an. Kobras stehen an ihrem Hof Wache.', **NILE),
 # ---- drum apes
 form('CHIMCHAR', 'Panflam', ('SOUND',), (44, 58, 44, 61, 58, 44), ('RESONANCE', 'VITAL_SPIRIT', 'IRON_FIST'), ('Speed', 1), 62, 'Drum Chimp', 5, 62, 'BLUE', 0, DRUM_TEACH,
      [(1, 'SCRATCH'), (1, 'LEER'), (5, 'SNARE_HIT'), (8, 'TAUNT'), (11, 'TAP_DANCE'), (14, 'FURY_SWIPES'), (18, 'ECHOED_VOICE'), (22, 'DRUM_ROLL'), (26, 'HYPE_UP'), (30, 'STOMP_BEAT'), (34, 'SONIC_PUNCH'), (39, 'FORTISSIMO')],
      'It drums with its tail even while it sleeps. If the beat stops, something is wrong with it.',
      'Es trommelt mit dem Schweif, sogar im Schlaf. Setzt der Takt einmal aus, stimmt etwas nicht mit ihm.',
      '{EVO_LEVEL, 14, SPECIES_MONFERNO_ETERNIA}', **DRUM),
 form('MONFERNO', 'Panpyro', ('SOUND', 'FIGHTING'), (64, 78, 52, 81, 78, 52), ('RESONANCE', 'VITAL_SPIRIT', 'IRON_FIST'), ('Speed', 2), 142, 'Drum Chimp', 9, 220, 'BLUE', 1, DRUM_TEACH,
      [(0, 'MACH_PUNCH'), (1, 'SCRATCH'), (1, 'LEER'), (1, 'SNARE_HIT'), (11, 'TAP_DANCE'), (16, 'FURY_SWIPES'), (20, 'ECHOED_VOICE'), (24, 'DRUM_ROLL'), (28, 'HYPE_UP'), (32, 'STOMP_BEAT'), (36, 'SONIC_PUNCH'), (40, 'CLOSE_COMBAT'), (46, 'FORTISSIMO')],
      'It fights in time with its own drum. Troops of them play so loudly that the leaves fall from the trees.',
      'Es kämpft im Takt der eigenen Trommel. Ganze Trupps spielen so laut, dass die Blätter von den Bäumen fallen.',
      '{EVO_LEVEL, 36, SPECIES_INFERNAPE_ETERNIA}', **DRUM),
 form('INFERNAPE', 'Panferno', ('SOUND', 'FIGHTING'), (76, 104, 71, 108, 104, 71), ('RESONANCE', 'OVERTURE', 'IRON_FIST'), ('Attack', 1), 267, 'Thunder Drum', 12, 550, 'BLUE', 2, DRUM_TEACH + ['HYPER_BEAM', 'EARTHQUAKE', 'FOCUS_PUNCH'],
      [(0, 'SONIC_PUNCH'), (1, 'SCRATCH'), (1, 'LEER'), (1, 'SNARE_HIT'), (1, 'MACH_PUNCH'), (11, 'TAP_DANCE'), (20, 'ECHOED_VOICE'), (24, 'DRUM_ROLL'), (28, 'HYPE_UP'), (32, 'STOMP_BEAT'), (40, 'BASS_SLAM'), (46, 'CLOSE_COMBAT'), (52, 'FORTISSIMO'), (58, 'BULK_UP'), (64, 'KETTLE_DRUM')],
      'Five drums float around it and answer every blow. Its mane is made of pure sound and only sinks when it rests.',
      'Fünf Trommeln umkreisen es und antworten auf jeden Schlag. Seine Mähne besteht aus Klang und fällt erst, wenn es ruht.', **DRUM),
 # ---- hot spring walruses
 form('SPHEAL', 'Seemops', ('WATER',), (70, 40, 50, 25, 55, 50), ('THICK_FAT', 'STEAM_HIDE', 'OBLIVIOUS'), ('HP', 1), 58, 'Hot Spring', 8, 395, 'PINK', 0, BATH_TEACH,
      [(1, 'DEFENSE_CURL'), (1, 'WATER_GUN'), (1, 'GROWL'), (5, 'ROLLOUT'), (9, 'ENCORE'), (13, 'EMBER'), (17, 'WATER_PULSE'), (21, 'BODY_SLAM'), (26, 'SCALD'), (31, 'REST'), (31, 'SNORE'), (36, 'STEAM_BLAST'), (41, 'SURF')],
      'It rolls from one hot spring to the next. The towel on its head is folded anew every morning by the whole herd.',
      'Es kugelt von einer heißen Quelle zur nächsten. Das Handtuch auf seinem Kopf faltet jeden Morgen die ganze Herde neu.',
      '{EVO_LEVEL, 32, SPECIES_SEALEO_ETERNIA}', catch=255, **BATH),
 form('SEALEO', 'Seejong', ('WATER', 'FIRE'), (90, 60, 70, 45, 75, 70), ('THICK_FAT', 'STEAM_HIDE', 'OBLIVIOUS'), ('HP', 2), 144, 'Hot Spring', 11, 876, 'PINK', 1, BATH_TEACH + ['FLAMETHROWER', 'FIRE_BLAST'],
      [(0, 'LAVA_PLUME'), (1, 'DEFENSE_CURL'), (1, 'WATER_GUN'), (1, 'ROLLOUT'), (1, 'EMBER'), (17, 'WATER_PULSE'), (21, 'BODY_SLAM'), (26, 'SCALD'), (31, 'REST'), (31, 'SNORE'), (38, 'STEAM_BLAST'), (43, 'SURF'), (48, 'HEAT_WAVE')],
      'It tests the water with its nose and heats it until it is just right. Old people swear by a bath beside it.',
      'Mit der Nase prüft es das Wasser und heizt es, bis es genau richtig ist. Alte Leute schwören auf ein Bad neben ihm.',
      '{EVO_LEVEL, 44, SPECIES_WALREIN_ETERNIA}', catch=120, **BATH),
 form('WALREIN', 'Walraisa', ('WATER', 'FIRE'), (110, 80, 90, 65, 95, 90), ('THICK_FAT', 'STEAM_HIDE', 'STEAM_ENGINE'), ('HP', 3), 265, 'Hot Spring', 14, 1506, 'PINK', 2, BATH_TEACH + ['FLAMETHROWER', 'FIRE_BLAST', 'OVERHEAT', 'HYPER_BEAM'],
      [(0, 'HYDRO_STEAM'), (1, 'DEFENSE_CURL'), (1, 'WATER_GUN'), (1, 'ROLLOUT'), (1, 'EMBER'), (1, 'CRUNCH'), (21, 'BODY_SLAM'), (26, 'SCALD'), (31, 'REST'), (31, 'SNORE'), (38, 'STEAM_BLAST'), (47, 'SURF'), (52, 'HEAT_WAVE'), (58, 'GEYSER'), (65, 'STEAM_ERUPTION')],
      'Its tusks are obsidian from the bottom of a volcano. Where it lies down to sleep, a new hot spring appears.',
      'Seine Stoßzähne sind aus Obsidian vom Grund eines Vulkans. Wo es sich schlafen legt, entsteht eine neue heiße Quelle.', catch=45, **BATH),
]
# these two use the Mega Stones of the originals
MEGAS += [
 dict(key='COALOSSAL_ETERNIA_MEGA', base='COALOSSAL_ETERNIA', camel='CoalossalEterniaMega', folder='coalossal/eternia_mega', stats=(110, 100, 140, 50, 100, 110), ab='TRANSISTOR', stone='COALOSSALITE', h=42, w=4200,
      dex='Its whole body has become a giant geode. Lightning jumps between the peaks and never touches the ground.',
      dexde='Sein ganzer Körper ist eine riesige Kristalldruse. Zwischen den Spitzen springen Blitze, die nie den Boden berühren.'),
 dict(key='BUTTERFREE_ETERNIA_MEGA', base='BUTTERFREE_ETERNIA', camel='ButterfreeEterniaMega', folder='butterfree/eternia_mega', stats=(85, 45, 80, 115, 135, 125), ab='SHADOW_SHIELD', stone='BUTTERFREENITE', h=17, w=340,
      dex='Moonlight shines through its wings like through the windows of a church. In its lantern it keeps a single soul warm.',
      dexde='Mondlicht fällt durch seine Flügel wie durch Kirchenfenster. In seiner Laterne hält es eine einzelne Seele warm.'),
]
BY = {m['key']: m for m in MONS}
# ------------------------------------------------------------------ forms of Eternia, package 3
SAND = dict(gender='50', cycles=20, growth='SLOW', eggs='EGG_GROUP_WATER_2, EGG_GROUP_FIELD', items=('ITEM_SOFT_SAND', 'ITEM_DEEP_SEA_TOOTH'), ab=('ROUGH_SKIN', 'SAND_RUSH', 'STRONG_JAW'))
SAND_TEACH = ['SANDSTORM', 'DIG', 'EARTHQUAKE', 'ROCK_TOMB', 'TAUNT', 'TORMENT', 'THIEF', 'ROAR', 'MUD_SLAP', 'STRENGTH', 'ROCK_SMASH']
STORM = dict(gender='50', cycles=20, growth='ERRATIC', eggs='EGG_GROUP_FLYING, EGG_GROUP_DRAGON', items=('ITEM_CELL_BATTERY', 'ITEM_SHARP_BEAK'))
STORM_TEACH = ['THUNDERBOLT', 'THUNDER', 'SHOCK_WAVE', 'THUNDER_WAVE', 'RAIN_DANCE', 'FLY', 'AERIAL_ACE', 'STEEL_WING', 'SAFEGUARD', 'HEAL_BELL', 'HYPER_VOICE', 'SWIFT', 'FLASH']
STONE = dict(gender='50', cycles=35, growth='SLOW', eggs='EGG_GROUP_MONSTER, EGG_GROUP_MINERAL', items=('ITEM_HARD_STONE', 'ITEM_MIRACLE_SEED'), ab=('STURDY', 'ROCK_HEAD', 'GRASS_PELT'))
STONE_TEACH = ['ROCK_TOMB', 'ROCK_SLIDE', 'EARTHQUAKE', 'SANDSTORM', 'SUNNY_DAY', 'GIGA_DRAIN', 'SOLAR_BEAM', 'BULLET_SEED', 'DIG', 'ROAR', 'STRENGTH', 'ROCK_SMASH', 'IRON_TAIL', 'CUT', 'ROLLOUT', 'DEFENSE_CURL', 'MUD_SLAP']
CANDY = dict(gender='50', cycles=20, growth='MEDIUM_SLOW', eggs='EGG_GROUP_AMORPHOUS, EGG_GROUP_FAIRY', items=('ITEM_SPELL_TAG', 'ITEM_LEFTOVERS'))
CANDY_TEACH = ['SHADOW_BALL', 'PSYCHIC', 'DAZZLING_GLEAM', 'GIGA_DRAIN', 'TAUNT', 'TORMENT', 'THIEF', 'SNATCH', 'SKILL_SWAP', 'DREAM_EATER', 'NIGHTMARE', 'THUNDERBOLT', 'WILL_O_WISP', 'EXPLOSION']
BELL = dict(gender=None, cycles=40, growth='SLOW', eggs='EGG_GROUP_MINERAL', catch=3, items=('ITEM_METAL_COAT', 'ITEM_THROAT_SPRAY'))
BELL_TEACH = ['HYPER_VOICE', 'ROAR', 'STEEL_WING', 'FLASH_CANNON', 'LIGHT_SCREEN', 'REFLECT', 'SAFEGUARD', 'EARTHQUAKE', 'ROCK_TOMB', 'ROCK_SLIDE', 'STRENGTH', 'ROCK_SMASH', 'CUT', 'BRICK_BREAK', 'HEAL_BELL', 'IRON_DEFENSE', 'SWIFT']
SKY = dict(gender='50', cycles=40, growth='FLUCTUATING', eggs='EGG_GROUP_FIELD, EGG_GROUP_WATER_2', items=('ITEM_STARDUST', 'ITEM_STAR_PIECE'))
SKY_TEACH = ['PSYCHIC', 'CALM_MIND', 'SKILL_SWAP', 'LIGHT_SCREEN', 'REFLECT', 'RAIN_DANCE', 'AERIAL_ACE', 'FLY', 'EARTHQUAKE', 'STRENGTH', 'ROAR', 'ICY_WIND', 'DREAM_EATER', 'SURF', 'SWIFT', 'FLASH']
MANT = dict(gender='50', cycles=20, growth='SLOW', eggs='EGG_GROUP_BUG, EGG_GROUP_DRAGON', items=('ITEM_POISON_BARB', 'ITEM_DRAGON_FANG'), ab=('BATTLE_ARMOR', 'SNIPER', 'VENOM_TIP'))
MANT_TEACH = ['DRAGON_CLAW', 'SLUDGE_BOMB', 'X_SCISSOR', 'DIG', 'TAUNT', 'TORMENT', 'THIEF', 'AERIAL_ACE', 'ROCK_TOMB', 'ROCK_SMASH', 'STRENGTH', 'CUT', 'SWORDS_DANCE', 'POISON_JAB', 'FURY_CUTTER']

MONS += [
 # ---- sand sharks
 form('CARVANHA', 'Kanivanha', ('GROUND',), (45, 90, 40, 65, 45, 20), ev=('Attack', 1), exp=61, cat='Sand Shark', h=8, w=208, color='BROWN', size=0, teach=SAND_TEACH, catch=225,
      learn=[(1, 'BITE'), (1, 'LEER'), (4, 'SAND_ATTACK'), (8, 'MUD_SLAP'), (12, 'FOCUS_ENERGY'), (16, 'SAND_TOMB'), (20, 'SANDSTORM'), (24, 'CRUNCH'), (28, 'TUNNEL_STRIKE'), (32, 'METAL_CLAW'), (36, 'DIG'), (40, 'DRILL_RUN')],
      dex='When the sea of the desert dried up, it simply kept swimming. In the sand, only its fin gives it away.',
      dexde='Als das Meer der Wüste austrocknete, schwamm es einfach weiter. Im Sand verrät es nur noch seine Rückenflosse.',
      evo='{EVO_LEVEL, 30, SPECIES_SHARPEDO_ETERNIA, CONDITIONS({IF_WEATHER, WEATHER_SANDSTORM})}', **SAND),
 form('SHARPEDO', 'Tohaido', ('GROUND', 'STEEL'), (75, 125, 85, 105, 55, 45), ev=('Attack', 2), exp=161, cat='Sand Shark', h=18, w=888, color='BROWN', size=2, teach=SAND_TEACH + ['HYPER_BEAM', 'FLASH_CANNON', 'IRON_HEAD'], catch=60,
      learn=[(0, 'GEAR_SPIN'), (1, 'BITE'), (1, 'LEER'), (1, 'SAND_ATTACK'), (1, 'MUD_SLAP'), (16, 'SAND_TOMB'), (20, 'SANDSTORM'), (24, 'CRUNCH'), (28, 'TUNNEL_STRIKE'), (34, 'METAL_CLAW'), (39, 'DIG'), (44, 'IRON_HEAD'), (50, 'DRILL_RUN'), (56, 'EARTHQUAKE'), (62, 'HEADLONG_RUSH')],
      dex='Its rusty plates come from sunken ships. Its fin cuts through rock, so caravans listen for the sound of a saw.',
      dexde='Seine rostigen Platten stammen von versunkenen Schiffen. Karawanen fürchten das Geräusch seiner Säge im Fels.', **SAND),
 # ---- thunderbirds
 form('SWABLU', 'Wablu', ('ELECTRIC', 'FLYING'), (45, 40, 60, 50, 40, 75), ('STATIC', 'WIND_POWER', 'CLOUD_NINE'), ('SpDefense', 1), 62, 'Storm Cloud', 4, 12, 'BLUE', 0, STORM_TEACH,
      [(1, 'PECK'), (1, 'GROWL'), (4, 'THUNDER_SHOCK'), (8, 'CHARGE'), (12, 'GUST'), (16, 'SING'), (20, 'SPARK'), (24, 'AIR_CUTTER'), (28, 'COTTON_GUARD'), (32, 'SHOCK_WAVE'), (37, 'ROOST'), (42, 'DISCHARGE')],
      'Its wings are little storm clouds. When it is startled, it rains for a minute, but only right above it.',
      'Seine Schwingen sind kleine Sturmwolken. Erschrickt es, regnet es eine Minute lang, aber nur genau über ihm.',
      '{EVO_LEVEL, 35, SPECIES_ALTARIA_ETERNIA}', catch=255, **STORM),
 form('ALTARIA', 'Altaria', ('ELECTRIC', 'FLYING'), (75, 70, 70, 80, 105, 90), ('STATIC', 'WIND_POWER', 'STORM_MIND'), ('SpAttack', 2), 172, 'Thunderbird', 11, 206, 'BLUE', 2, STORM_TEACH + ['HYPER_BEAM', 'ROAR'],
      [(0, 'STORM_CALL'), (1, 'PECK'), (1, 'GROWL'), (1, 'THUNDER_SHOCK'), (1, 'CHARGE'), (12, 'GUST'), (16, 'SING'), (20, 'SPARK'), (24, 'AIR_CUTTER'), (28, 'COTTON_GUARD'), (32, 'SHOCK_WAVE'), (39, 'ROOST'), (45, 'DISCHARGE'), (51, 'AIR_SLASH'), (57, 'STORM_STRIKE'), (64, 'HURRICANE')],
      'It sings before every thunderstorm. Farmers in Eternia leave their windows open to hear the first note.',
      'Es singt vor jedem Gewitter. Die Bauern von Eternia lassen ihre Fenster offen, um den ersten Ton zu hören.', catch=45, **STORM),
 # ---- temple guards
 form('ARON', 'Stollunior', ('ROCK',), (50, 70, 100, 30, 40, 40), ev=('Defense', 1), exp=66, cat='Temple Guard', h=4, w=600, color='GRAY', size=0, teach=STONE_TEACH, catch=180,
      learn=[(1, 'TACKLE'), (1, 'HARDEN'), (4, 'ROCK_THROW'), (8, 'LEAFAGE'), (12, 'HEADBUTT'), (16, 'ROCK_TOMB'), (20, 'SYNTHESIS'), (24, 'TAKE_DOWN'), (28, 'ROCK_SLIDE'), (33, 'SEED_BOMB'), (38, 'IRON_DEFENSE')],
      dex='It was carved to guard a temple. After a nap of a thousand years, it woke up with a meadow on its head.',
      dexde='Es wurde gemeißelt, um einen Tempel zu bewachen. Nach tausend Jahren Schlaf wuchs eine Wiese auf seinem Kopf.',
      evo='{EVO_LEVEL, 32, SPECIES_LAIRON_ETERNIA}', **STONE),
 form('LAIRON', 'Stollrak', ('ROCK', 'GRASS'), (60, 90, 140, 40, 50, 50), ev=('Defense', 2), exp=151, cat='Temple Guard', h=9, w=1200, color='GRAY', size=1, teach=STONE_TEACH, catch=90,
      learn=[(0, 'ROOT_CRUSH'), (1, 'TACKLE'), (1, 'HARDEN'), (1, 'ROCK_THROW'), (1, 'LEAFAGE'), (16, 'ROCK_TOMB'), (20, 'SYNTHESIS'), (24, 'TAKE_DOWN'), (28, 'ROCK_SLIDE'), (35, 'SEED_BOMB'), (41, 'IRON_DEFENSE'), (47, 'INGRAIN'), (53, 'STONE_EDGE')],
      dex='The signs on its body tell the story of its temple. If moss covers a word, it asks to be brushed.',
      dexde='Die Zeichen auf ihm erzählen die Geschichte seines Tempels. Deckt Moos ein Wort zu, möchte es gebürstet werden.',
      evo='{EVO_ITEM, ITEM_LEAF_STONE, SPECIES_AGGRON_ETERNIA}', **STONE),
 form('AGGRON', 'Stolloss', ('ROCK', 'GRASS'), (100, 110, 140, 50, 60, 70), ev=('Defense', 3), exp=265, cat='Temple Guard', h=21, w=3600, color='GRAY', size=2, teach=STONE_TEACH + ['HYPER_BEAM', 'BRICK_BREAK', 'BODY_PRESS', 'FOCUS_PUNCH'], catch=45, mega='AGGRON_ETERNIA_MEGA',
      learn=[(0, 'WOOD_HAMMER'), (1, 'TACKLE'), (1, 'HARDEN'), (1, 'ROCK_THROW'), (1, 'LEAFAGE'), (1, 'ROOT_CRUSH'), (28, 'ROCK_SLIDE'), (35, 'SEED_BOMB'), (43, 'IRON_DEFENSE'), (50, 'INGRAIN'), (57, 'STONE_EDGE'), (64, 'HEAD_SMASH')],
      dex='Two trees grow where its horns once were. Birds nest in them, so it never runs faster than a walk.',
      dexde='Wo einst seine Hörner saßen, wachsen zwei Bäume. Weil Vögel darin nisten, geht es immer nur im Schritt.', **STONE),
 # ---- candy ghosts
 form('GASTLY', 'Nebulak', ('GHOST',), (30, 35, 30, 80, 100, 35), ('LEVITATE', 'STICKY_SLIME', 'FAE_STEP'), ('SpAttack', 1), 62, 'Cotton Candy', 13, 1, 'PINK', 0, CANDY_TEACH,
      [(1, 'LICK'), (1, 'SWEET_SCENT'), (4, 'FAIRY_WIND'), (8, 'CONFUSE_RAY'), (12, 'ASTONISH'), (16, 'SWEET_KISS'), (20, 'SUGAR_RUSH'), (24, 'HEX'), (29, 'SPITE'), (34, 'SHADOW_BALL'), (39, 'DAZZLING_GLEAM')],
      'It was left behind when the fair moved on. It tastes of strawberries, but it bites back.',
      'Es blieb zurück, als der Jahrmarkt weiterzog. Es schmeckt nach Erdbeeren, beißt aber zurück.',
      '{EVO_LEVEL, 25, SPECIES_HAUNTER_ETERNIA}', catch=190, **CANDY),
 form('HAUNTER', 'Alpollo', ('GHOST', 'FAIRY'), (45, 50, 45, 95, 115, 55), ('LEVITATE', 'STICKY_SLIME', 'FAE_STEP'), ('SpAttack', 2), 142, 'Cotton Candy', 16, 1, 'PINK', 1, CANDY_TEACH,
      [(0, 'SHADOW_PUNCH'), (1, 'LICK'), (1, 'SWEET_SCENT'), (1, 'FAIRY_WIND'), (1, 'CONFUSE_RAY'), (12, 'ASTONISH'), (16, 'SWEET_KISS'), (20, 'SUGAR_RUSH'), (24, 'HEX'), (31, 'SPITE'), (37, 'SHADOW_BALL'), (43, 'DAZZLING_GLEAM'), (49, 'NASTY_PLOT')],
      'It sneaks sweets out of bags with its sticky hands. In return it leaves a joke that is only funny days later.',
      'Mit klebrigen Händen stibitzt es Süßes aus Taschen. Dafür lässt es einen Witz da, der erst Tage später lustig ist.',
      '{EVO_ITEM, ITEM_SHINY_STONE, SPECIES_GENGAR_ETERNIA}', catch=90, **CANDY),
 form('GENGAR', 'Gengar', ('GHOST', 'FAIRY'), (60, 65, 60, 110, 130, 75), ('CURSED_BODY', 'PRANKSTER', 'FAE_HEART'), ('SpAttack', 3), 250, 'Showman', 15, 405, 'PINK', 2, CANDY_TEACH + ['HYPER_BEAM', 'BRICK_BREAK', 'FOCUS_PUNCH', 'THUNDER_PUNCH'],
      [(0, 'PLAY_ROUGH'), (1, 'LICK'), (1, 'SWEET_SCENT'), (1, 'FAIRY_WIND'), (1, 'CONFUSE_RAY'), (1, 'SHADOW_PUNCH'), (20, 'SUGAR_RUSH'), (24, 'HEX'), (31, 'SPITE'), (37, 'SHADOW_BALL'), (43, 'DAZZLING_GLEAM'), (49, 'NASTY_PLOT'), (55, 'MOONBLAST'), (62, 'DESTINY_BOND')],
      'The ringmaster of a circus that appears only at midnight. Whoever laughs at its tricks may go home again.',
      'Der Direktor eines Zirkus, der nur um Mitternacht erscheint. Wer über seine Tricks lacht, darf wieder nach Hause.', catch=45, mega='GENGAR_ETERNIA_MEGA', **CANDY),
 # ---- bells of a sunken cathedral
 form('BELDUM', 'Tanhel', ('STEEL', 'SOUND'), (40, 55, 80, 30, 35, 60), ('CLEAR_BODY', 'RINGING_BODY', 'LIGHT_METAL'), ('Defense', 1), 60, 'Bell Clapper', 6, 952, 'BROWN', 0, ['HYPER_VOICE', 'IRON_DEFENSE', 'HEADBUTT', 'STEEL_WING'],
      [(1, 'TACKLE'), (1, 'TAKE_DOWN'), (5, 'SOUND_WAVE'), (10, 'METAL_SOUND'), (15, 'BELL_STRIKE')],
      'It is the clapper of a bell that lies on the bottom of the sea. It searches for it and rings at every hour.',
      'Es ist der Klöppel einer Glocke, die am Meeresgrund liegt. Es sucht nach ihr und schlägt zu jeder vollen Stunde.',
      '{EVO_LEVEL, 20, SPECIES_METANG_ETERNIA}', **BELL),
 form('METANG', 'Metang', ('STEEL', 'SOUND'), (60, 75, 100, 50, 55, 80), ('CLEAR_BODY', 'RINGING_BODY', 'LIGHT_METAL'), ('Defense', 2), 147, 'Twin Bells', 12, 2025, 'BROWN', 1, BELL_TEACH,
      [(0, 'BELL_STRIKE'), (1, 'TACKLE'), (1, 'TAKE_DOWN'), (1, 'SOUND_WAVE'), (1, 'METAL_SOUND'), (24, 'METAL_CLAW'), (28, 'ECHO_CHAMBER'), (32, 'FLASH_CANNON'), (37, 'IRON_DEFENSE'), (42, 'GONG_BASH'), (47, 'HEAL_BELL'), (52, 'RESONANCE')],
      'Its two bells are tuned to each other. If one of them is cracked, it hums the missing note itself.',
      'Seine zwei Glocken sind aufeinander gestimmt. Hat eine davon einen Sprung, summt es den fehlenden Ton selbst.',
      '{EVO_LEVEL, 42, SPECIES_METAGROSS_ETERNIA}', **BELL),
 form('METAGROSS', 'Metagross', ('STEEL', 'SOUND'), (80, 95, 130, 70, 135, 90), ('CLEAR_BODY', 'RINGING_BODY', 'RESONANCE'), ('Defense', 3), 300, 'Bell Tower', 16, 5500, 'BROWN', 2, BELL_TEACH + ['HYPER_BEAM', 'BODY_PRESS', 'EXPLOSION'],
      [(0, 'RESONANCE'), (1, 'TACKLE'), (1, 'TAKE_DOWN'), (1, 'SOUND_WAVE'), (1, 'METAL_SOUND'), (1, 'BELL_STRIKE'), (28, 'ECHO_CHAMBER'), (32, 'FLASH_CANNON'), (37, 'IRON_DEFENSE'), (45, 'GONG_BASH'), (51, 'HEAL_BELL'), (57, 'HYMN'), (63, 'METEOR_MASH'), (70, 'REQUIEM')],
      'The tower of a cathedral that sank into the sea. When its great bell rings, the waves lie down.',
      'Der Turm einer Kathedrale, die im Meer versank. Läutet seine große Glocke, legen sich die Wellen zur Ruhe.', mega='METAGROSS_ETERNIA_MEGA', **BELL),
 # ---- sky whales
 form('WAILMER', 'Wailmer', ('FLYING', 'PSYCHIC'), (130, 70, 35, 60, 70, 35), ('LEVITATE', 'MARVEL_SCALE', 'PRESSURE'), ('HP', 1), 80, 'Sky Whale', 20, 1300, 'BLUE', 1, SKY_TEACH,
      [(1, 'TACKLE'), (1, 'GROWL'), (5, 'GUST'), (9, 'CONFUSION'), (13, 'ASTONISH'), (17, 'SWIFT'), (21, 'AIR_CUTTER'), (25, 'PSYBEAM'), (29, 'COSMIC_POWER'), (33, 'BODY_SLAM'), (37, 'ZEN_HEADBUTT'), (42, 'AIR_SLASH')],
      'It bounces from cloud to cloud and swallows falling stars. That is why its back glitters.',
      'Es hüpft von Wolke zu Wolke und verschluckt Sternschnuppen. Deshalb glitzert sein Rücken.',
      '{EVO_LEVEL, 40, SPECIES_WAILORD_ETERNIA, CONDITIONS({IF_TIME, TIME_NIGHT})}', catch=125, **SKY),
 form('WAILORD', 'Wailord', ('FLYING', 'PSYCHIC'), (170, 90, 45, 60, 90, 45), ('MULTISCALE', 'MARVEL_SCALE', 'PRESSURE'), ('HP', 2), 175, 'Sky Whale', 145, 3980, 'BLUE', 2, SKY_TEACH + ['HYPER_BEAM'],
      [(0, 'SOAR'), (1, 'TACKLE'), (1, 'GROWL'), (1, 'GUST'), (1, 'CONFUSION'), (17, 'SWIFT'), (21, 'AIR_CUTTER'), (25, 'PSYBEAM'), (29, 'COSMIC_POWER'), (33, 'BODY_SLAM'), (37, 'ZEN_HEADBUTT'), (46, 'AIR_SLASH'), (52, 'PSYCHIC'), (58, 'ROOST'), (64, 'FUTURE_SIGHT'), (70, 'SKY_ATTACK')],
      'On clear nights it glides over Eternia. Sailors steer by the constellations on its back.',
      'In klaren Nächten gleitet es über Eternia. Seeleute richten sich nach den Sternbildern auf seinem Rücken.', catch=60, **SKY),
 # ---- manticores
 form('SKORUPI', 'Pionskora', ('BUG', 'DRAGON'), (40, 50, 90, 65, 30, 55), ev=('Defense', 1), exp=66, cat='Manticore', h=8, w=120, color='RED', size=0, teach=MANT_TEACH, catch=120,
      learn=[(1, 'BITE'), (1, 'POISON_STING'), (1, 'LEER'), (5, 'HONE_CLAWS'), (9, 'BUG_BITE'), (13, 'DRAGON_BREATH'), (17, 'ACUPRESSURE'), (21, 'POISON_FANG'), (25, 'STING_BARRAGE'), (30, 'DUAL_CHOP'), (35, 'TOXIC_SPIKES'), (40, 'STINGER_LANCE')],
      dex='Nobody knows if it is a dragon or a scorpion. It roars like a dragon, but it is only as loud as a cat.',
      dexde='Ob Drache oder Skorpion, weiß niemand. Es brüllt wie ein Drache, ist dabei aber nur so laut wie eine Katze.',
      evo='{EVO_LEVEL, 40, SPECIES_DRAPION_ETERNIA}', **MANT),
 form('DRAPION', 'Piondragi', ('POISON', 'DRAGON'), (70, 90, 110, 95, 60, 75), ev=('Defense', 2), exp=175, cat='Manticore', h=13, w=615, color='RED', size=2, teach=MANT_TEACH + ['HYPER_BEAM', 'FLY', 'ROAR', 'EARTHQUAKE', 'OUTRAGE', 'IRON_TAIL'], catch=45,
      learn=[(0, 'WYVERN_GALE'), (1, 'BITE'), (1, 'POISON_STING'), (1, 'LEER'), (1, 'HONE_CLAWS'), (13, 'DRAGON_BREATH'), (17, 'ACUPRESSURE'), (21, 'POISON_FANG'), (25, 'STING_BARRAGE'), (30, 'DUAL_CHOP'), (35, 'TOXIC_SPIKES'), (43, 'VENOM_LANCE'), (49, 'DRAGON_CLAW'), (55, 'SWORDS_DANCE'), (61, 'GUNK_SHOT'), (67, 'OUTRAGE')],
      dex='The poison of its two tails turns to mist in the air. On its hunts, the whole valley glows violet.',
      dexde='Das Gift seiner zwei Schweife wird an der Luft zu Nebel. Jagt es, leuchtet das ganze Tal violett.', **MANT),
]
MEGAS += [
 dict(key='AGGRON_ETERNIA_MEGA', base='AGGRON_ETERNIA', camel='AggronEterniaMega', folder='aggron/eternia_mega', stats=(100, 140, 190, 50, 60, 90), ab='GRASSY_SURGE', stone='AGGRONITE', h=26, w=4400,
      dex='It carries the last pillars of its temple on its shoulders. Where it walks, spring comes early.',
      dexde='Auf den Schultern trägt es die letzten Säulen seines Tempels. Wo es geht, beginnt der Frühling früher.'),
 dict(key='GENGAR_ETERNIA_MEGA', base='GENGAR_ETERNIA', camel='GengarEterniaMega', folder='gengar/eternia_mega', stats=(60, 65, 80, 130, 170, 95), ab='MAGIC_GUARD', stone='GENGARITE', h=22, w=880,
      dex='A whole carousel turns on its head. The ride is free, but nobody can say how long it lasts.',
      dexde='Auf seinem Kopf dreht sich ein ganzes Karussell. Die Fahrt ist umsonst, doch niemand weiß, wie lange sie dauert.'),
 dict(key='METAGROSS_ETERNIA_MEGA', base='METAGROSS_ETERNIA', camel='MetagrossEterniaMega', folder='metagross/eternia_mega', stats=(80, 105, 150, 110, 145, 110), ab='PUNK_ROCK', stone='METAGROSSITE', h=25, w=9429,
      dex='Eight bells circle around it, one for each sunken tower. Together they play a song that no one has written.',
      dexde='Acht Glocken umkreisen es, eine für jeden versunkenen Turm. Zusammen spielen sie ein Lied, das niemand schrieb.'),
]
BY = {m['key']: m for m in MONS}
# the new ways for Eevee to evolve; they are tried before the old ones
EEVEE = [
 '{EVO_BATTLE_END, 0, SPECIES_VALOREON, CONDITIONS({IF_CRITICAL_HITS_GE, 3})}',
 '{EVO_ITEM, ITEM_DUSK_STONE, SPECIES_PHANTEON}',
 '{EVO_ITEM, ITEM_DRAGON_SCALE, SPECIES_DRACEON}',
 '{EVO_ITEM, ITEM_METAL_COAT, SPECIES_FERREON}',
 '{EVO_LEVEL, 0, SPECIES_LITHOREON, CONDITIONS({IF_HOLD_ITEM, ITEM_HARD_STONE})}',
 '{EVO_LEVEL, 0, SPECIES_TOXEON, CONDITIONS({IF_HOLD_ITEM, ITEM_BLACK_SLUDGE})}',
 '{EVO_LEVEL, 0, SPECIES_TERREON, CONDITIONS({IF_WEATHER, WEATHER_SANDSTORM})}',
 '{EVO_LEVEL, 0, SPECIES_CHITINEON, CONDITIONS({IF_IN_MAP, MAP_PETALBURG_WOODS}, {IF_TIME, TIME_NIGHT})}',
 '{EVO_LEVEL, 0, SPECIES_SONEON, CONDITIONS({IF_MIN_FRIENDSHIP, FRIENDSHIP_EVO_THRESHOLD}, {IF_KNOWS_MOVE_TYPE, TYPE_SOUND})}',
 '{EVO_SPIN, SPIN_ANY, SPECIES_ZEPHYREON, CONDITIONS({IF_HOLD_ITEM, ITEM_SHARP_BEAK})}',
]
