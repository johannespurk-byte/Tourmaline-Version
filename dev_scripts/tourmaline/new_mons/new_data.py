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
