"""Tourmaline: the data of the new Eternia Pokemon (three starter lines, cat, bird, dragon)."""

GRASS, FIRE, WATER, CAT, BIRD, DRAGON = 'grass', 'fire', 'water', 'cat', 'bird', 'dragon'

# stats: HP, Attack, Defense, Speed, Sp. Attack, Sp. Defense
MONS = [
 dict(key='FERNAWN', camel='Fernawn', de='Farnkitz', fam=GRASS, stage=0, types='TYPE_GRASS', stats=(52, 45, 50, 50, 68, 53), evo=(16, 'STAGLADE'), ev=('SpAttack', 1), exp=62, cat='Seer Fawn', h=5, w=65, color='BROWN',
      dex=['The green tourmaline on its brow', 'glows before rain or danger. It', 'wobbles on thin legs, yet it never', 'steps into a trap.'],
      dexde='Der Turmalin auf seiner Stirn leuchtet, bevor Regen oder Gefahr kommt. Trotz wackliger Beine tritt es nie in eine Falle.'),
 dict(key='STAGLADE', camel='Staglade', de='Hainhorn', fam=GRASS, stage=1, types='TYPE_GRASS, TYPE_PSYCHIC', stats=(68, 55, 63, 64, 87, 68), evo=(36, 'ORACERVID'), ev=('SpAttack', 2), exp=142, cat='Grove Seer', h=12, w=420, color='BROWN',
      dex=['Its young antlers catch the thoughts', 'of the forest. It leads lost', 'travelers home without making a', 'single sound.'],
      dexde='Sein junges Geweih fängt die Gedanken des Waldes auf. Lautlos führt es verirrte Reisende nach Hause.'),
 dict(key='ORACERVID', camel='Oracervid', de='Orakelch', fam=GRASS, stage=2, types='TYPE_GRASS, TYPE_PSYCHIC', stats=(90, 72, 83, 80, 112, 93), evo=None, ev=('SpAttack', 3), exp=265, cat='Oracle', h=21, w=1650, color='BROWN', mega='ORACERVID_MEGA',
      dex=['The oracle of Eternia. One eye in', 'its antlers sees what was, the other', 'what will be. It guards the region', 'and speaks only in dreams.'],
      dexde='Das Orakel von Eternia. Ein Auge im Geweih sieht, was war, das andere, was sein wird. Es spricht nur in Träumen.'),
 dict(key='KINDLUP', camel='Kindlup', de='Glimmwelp', fam=FIRE, stage=0, types='TYPE_FIRE', stats=(46, 63, 44, 66, 52, 47), evo=(16, 'RIMEWULF'), ev=('Speed', 1), exp=62, cat='Ember Pup', h=5, w=80, color='RED',
      dex=['Sparks fly from the tips of its ears', 'when it is happy. It yips at', 'everything that is bigger than', 'itself, and that is a lot.'],
      dexde='Wenn es sich freut, sprühen Funken von seinen Ohrspitzen. Es kläfft alles an, was größer ist, und das ist eine Menge.'),
 dict(key='RIMEWULF', camel='Rimewulf', de='Reifwolf', fam=FIRE, stage=1, types='TYPE_FIRE, TYPE_ICE', stats=(60, 82, 57, 87, 63, 56), evo=(36, 'FENRIGORE'), ev=('Speed', 2), exp=142, cat='Twin Fur', h=11, w=380, color='BLACK',
      dex=['Its mane burns while its tail is', 'frozen solid. The two forces fight', 'inside it, and only running keeps', 'them in balance.'],
      dexde='Seine Mähne brennt, sein Schweif ist gefroren. Beide Kräfte ringen in ihm, und nur im Lauf bleiben sie im Gleichgewicht.'),
 dict(key='FENRIGORE', camel='Fenrigore', de='Fenriglut', fam=FIRE, stage=2, types='TYPE_FIRE, TYPE_ICE', stats=(78, 118, 72, 108, 78, 76), evo=None, ev=('Attack', 3), exp=265, cat='Fire Frost', h=18, w=1150, color='BLACK', mega='FENRIGORE_MEGA',
      dex=['The blade of Eternia. It is said that', 'summer and winter began when it bit', 'the sun and the moon. Its howl', 'splits the sky in two.'],
      dexde='Die Klinge von Eternia. Sommer und Winter sollen begonnen haben, als es Sonne und Mond biss. Sein Heulen teilt den Himmel.'),
 dict(key='GILLKIN', camel='Gillkin', de='Kiemling', fam=WATER, stage=0, types='TYPE_WATER', stats=(58, 45, 58, 42, 60, 55), evo=(16, 'AXOLURK'), ev=('HP', 1), exp=62, cat='Gill Pup', h=4, w=55, color='BLUE',
      dex=['It tastes every puddle it finds. If', 'a gill breaks off, it grows back', 'overnight, and the new one is even', 'more colorful.'],
      dexde='Es kostet von jeder Pfütze. Bricht eine Kieme ab, wächst sie über Nacht nach und ist noch bunter als zuvor.'),
 dict(key='AXOLURK', camel='Axolurk', de='Axolauer', fam=WATER, stage=1, types='TYPE_WATER, TYPE_POISON', stats=(74, 58, 75, 54, 76, 68), evo=(36, 'TOXOLOTL'), ev=('HP', 2), exp=142, cat='Apprentice', h=11, w=340, color='BLUE',
      dex=['It mixes the poison of its gills with', 'spring water and keeps the brew in a', 'flask. Its giggle gives it away when', 'it lies in wait.'],
      dexde='Es mischt das Gift seiner Kiemen mit Quellwasser und füllt es in Flaschen. Beim Lauern verrät es sich durch sein Kichern.'),
 dict(key='TOXOLOTL', camel='Toxolotl', de='Toxolotl', fam=WATER, stage=2, types='TYPE_WATER, TYPE_POISON', stats=(98, 72, 94, 70, 103, 93), evo=None, ev=('SpAttack', 3), exp=265, cat='Alchemist', h=18, w=960, color='BLUE', mega='TOXOLOTL_MEGA',
      dex=['The alchemist of Eternia. It searches', 'for the elixir of eternal life. One', 'drop of its brew heals or poisons,', 'just as it likes.'],
      dexde='Der Alchemist von Eternia sucht das Elixier des ewigen Lebens. Ein Tropfen seines Gebräus heilt oder vergiftet, ganz nach Laune.'),
 dict(key='TOXIKIT', camel='Toxikit', de='Toxikätz', fam=CAT, stage=0, types='TYPE_NORMAL, TYPE_POISON', stats=(42, 48, 38, 52, 35, 38), evo=(15, 'STRAYVENN'), ev=('Speed', 1), exp=54, cat='Berry Cat', h=3, w=32, color='PURPLE', catch=255,
      dex=['It naps under belladonna bushes and', 'wears a berry behind its ear. The', 'poison does not harm it, but petting', 'hands go numb.'],
      dexde='Es döst unter Tollkirschen und trägt eine Beere hinter dem Ohr. Ihm schadet das Gift nicht, doch streichelnde Hände werden taub.'),
 dict(key='STRAYVENN', camel='Strayvenn', de='Streunox', fam=CAT, stage=1, types='TYPE_NORMAL, TYPE_POISON', stats=(58, 66, 52, 75, 48, 54), evo=(30, 'BELLADONYX'), ev=('Speed', 1), exp=128, cat='Alley Cat', h=7, w=118, color='PURPLE', catch=127,
      dex=['It rules the back alleys at night. It', 'dips its claws into its scarf, which', 'is soaked with poison, before every', 'fight.'],
      dexde='Nachts herrscht es über die Hinterhöfe. Vor jedem Kampf taucht es seine Krallen in sein giftgetränktes Halstuch.'),
 dict(key='BELLADONYX', camel='Belladonyx', de='Belladonix', fam=CAT, stage=2, types='TYPE_NORMAL, TYPE_POISON', stats=(75, 95, 70, 108, 65, 72), evo=None, ev=('Speed', 3), exp=218, cat='Nightshade', h=13, w=365, color='PURPLE', catch=60,
      dex=['The scent of its blossoms is sweet', 'and dizzying. It bows politely, and', 'by then its opponent is already', 'asleep.'],
      dexde='Der Duft seiner Blüten ist süß und betäubend. Es verbeugt sich höflich, und da schläft sein Gegner schon.'),
 dict(key='HOOPLET', camel='Hooplet', de='Hopfling', fam=BIRD, stage=0, types='TYPE_FLYING, TYPE_GROUND', stats=(45, 52, 40, 55, 34, 40), evo=(22, 'PHAROOPOE'), ev=('Speed', 1), exp=54, cat='Dune Chick', h=3, w=21, color='BROWN', catch=255,
      dex=['It digs its nest into sandy banks and', 'pokes the ground for food with its', 'long beak. Its crest pops up when it', 'is startled.'],
      dexde='Es gräbt sein Nest in sandige Ufer und stochert mit dem langen Schnabel nach Futter. Erschrickt es, stellt es die Haube auf.'),
 dict(key='PHAROOPOE', camel='Pharoopoe', de='Pharahopf', fam=BIRD, stage=1, types='TYPE_FLYING, TYPE_GROUND', stats=(75, 98, 72, 100, 58, 75), evo=None, ev=('Speed', 2), exp=172, cat='Dune King', h=14, w=285, color='BROWN', catch=60,
      dex=['The ancient kings of the desert wore', 'its feathers in their crowns. With a', 'beat of its wings it raises walls of', 'sand.'],
      dexde='Die alten Könige der Wüste trugen seine Federn in ihren Kronen. Mit einem Flügelschlag türmt es Wände aus Sand auf.'),
 dict(key='CHIMELET', camel='Chimelet', de='Klimpling', fam=DRAGON, stage=0, types='TYPE_DRAGON, TYPE_SOUND', stats=(50, 55, 50, 45, 58, 42), evo=(30, 'ARPEGGON'), ev=('SpAttack', 1), exp=60, cat='Chime', h=6, w=128, color='BLUE',
      dex=['The bell on its tail rings with every', 'step. It copies each tone it hears', 'and hums itself to sleep with its', 'little trumpet horns.'],
      dexde='Das Glöckchen am Schweif klingt bei jedem Schritt. Es ahmt jeden Ton nach und summt sich mit seinen Trompetenhörnern in den Schlaf.'),
 dict(key='ARPEGGON', camel='Arpeggon', de='Arpeggon', fam=DRAGON, stage=1, types='TYPE_DRAGON, TYPE_SOUND', stats=(70, 74, 68, 60, 83, 65), evo=(50, 'CRESCENDRAKE'), ev=('SpAttack', 2), exp=147, cat='Harp Dragon', h=13, w=560, color='BLUE',
      dex=['Its wings are strung like a harp. When', 'the wind blows through mountain', 'valleys, whole flocks of them play', 'together.'],
      dexde='Seine Flügel sind bespannt wie eine Harfe. Weht der Wind durch die Bergtäler, musizieren ganze Schwärme miteinander.'),
 dict(key='CRESCENDRAKE', camel='Crescendrake', de='Crescendrak', fam=DRAGON, stage=2, types='TYPE_DRAGON, TYPE_SOUND', stats=(95, 95, 90, 85, 130, 105), evo=None, ev=('SpAttack', 3), exp=300, cat='Maestro', h=22, w=1980, color='BLUE', mega='CRESCENDRAKE_MEGA',
      dex=['A living orchestra. Its song starts as', 'a whisper and ends as a storm that', 'splits rock. Legends say it sang the', 'mountains of Eternia awake.'],
      dexde='Ein lebendes Orchester. Sein Lied beginnt als Flüstern und endet als Sturm, der Felsen spaltet.'),
]
MEGAS = [
 dict(key='ORACERVID_MEGA', base='ORACERVID', camel='OracervidMega', stats=(90, 82, 98, 95, 145, 120), ability='PSYCHIC_SURGE', stone='ORACERVIDITE', h=24, w=1720, icon=((84, 52, 148), (214, 178, 252)), icon2=((10, 104, 104), (168, 255, 212)),
      dex=['A ring of tourmalines circles its', 'antlers. All of its eyes are open, and', 'it sees every possible future at the', 'same time.'],
      dexde='Ein Ring aus Turmalinen umkreist sein Geweih. Alle Augen sind offen, und es sieht jede mögliche Zukunft zugleich.'),
 dict(key='FENRIGORE_MEGA', base='FENRIGORE', camel='FenrigoreMega', stats=(78, 148, 82, 130, 105, 87), ability='AURORA_GLOW', stone='FENRIGORITE', h=21, w=1280, icon=((172, 34, 54), (254, 162, 58)), icon2=((60, 96, 214), (228, 250, 255)),
      dex=['Three tails of fire and a mane of ice', 'break out of it. The night sky above', 'it burns in all the colors of the', 'northern lights.'],
      dexde='Drei Feuerschweife und eine Mähne aus Eis brechen aus ihm hervor. Über ihm brennt der Nachthimmel in den Farben des Polarlichts.'),
 dict(key='TOXOLOTL_MEGA', base='TOXOLOTL', camel='ToxolotlMega', stats=(98, 82, 114, 85, 135, 116), ability='TOXIC_SURGE', stone='TOXOLOTLITE', h=20, w=1010, icon=((122, 28, 122), (255, 152, 208)), icon2=((64, 176, 48), (190, 255, 72)),
      dex=['It drank its own elixir. Its gills', 'have grown into a glowing mantle, and', 'the ground turns toxic wherever it', 'lets a drop fall.'],
      dexde='Es hat sein eigenes Elixier getrunken. Seine Kiemen sind zu einem leuchtenden Mantel gewachsen, und jeder Tropfen vergiftet den Boden.'),
 dict(key='CRESCENDRAKE_MEGA', base='CRESCENDRAKE', camel='CrescendrakeMega', stats=(95, 105, 110, 105, 170, 115), ability='CRESCENDO', stone='CRESCENDRAKITE', h=26, w=2240, icon=((72, 56, 144), (176, 160, 240)), icon2=((168, 40, 112), (255, 168, 216)),
      dex=['Organ pipes grow from its back, and its', 'heart beats like a drum. Whoever hears', 'the final chord will remember it for a', 'lifetime.'],
      dexde='Aus seinem Rücken wachsen Orgelpfeifen, und sein Herz schlägt wie eine Trommel. Den Schlussakkord vergisst niemand mehr.'),
]
BY = {m['key']: m for m in MONS}

ABIL = {GRASS: ('SAP_SIPPER', 'MAGIC_BOUNCE', 'ENLIGHTEN'), FIRE: ('INTIMIDATE', 'FLASH_FIRE', 'FROSTFIRE'), WATER: ('REGENERATOR', 'MERCILESS', 'VENOM_GILLS'),
        CAT: ('LIMBER', 'POISON_TOUCH', 'UNBURDEN'), BIRD: ('KEEN_EYE', 'SAND_RUSH', 'SAND_FORCE'), DRAGON: ('SOUNDPROOF', 'PUNK_ROCK', 'SOUND_CASCADE')}
EGGS = {GRASS: 'EGG_GROUP_FIELD, EGG_GROUP_GRASS', FIRE: 'EGG_GROUP_FIELD', WATER: 'EGG_GROUP_WATER_1, EGG_GROUP_FIELD', CAT: 'EGG_GROUP_FIELD', BIRD: 'EGG_GROUP_FLYING', DRAGON: 'EGG_GROUP_DRAGON'}

E1 = {
 GRASS: [(1, 'TACKLE'), (1, 'LEER'), (3, 'ABSORB'), (6, 'CONFUSION'), (9, 'LEAFAGE'), (12, 'HYPNOSIS'), (15, 'MEGA_DRAIN')],
 FIRE: [(1, 'TACKLE'), (1, 'TAIL_WHIP'), (3, 'EMBER'), (6, 'POWDER_SNOW'), (9, 'QUICK_ATTACK'), (12, 'BITE'), (15, 'FLAME_WHEEL')],
 WATER: [(1, 'POUND'), (1, 'WATER_GUN'), (3, 'SMOG'), (6, 'BUBBLE'), (9, 'ACID'), (12, 'DISABLE'), (15, 'BUBBLE_BEAM')],
 CAT: [(1, 'SCRATCH'), (1, 'TAIL_WHIP'), (4, 'POISON_STING'), (7, 'QUICK_ATTACK'), (10, 'BITE'), (13, 'POISON_FANG')],
 BIRD: [(1, 'PECK'), (1, 'SAND_ATTACK'), (5, 'MUD_SLAP'), (8, 'QUICK_ATTACK'), (12, 'WING_ATTACK'), (16, 'BULLDOZE'), (20, 'AERIAL_ACE')],
 DRAGON: [(1, 'TACKLE'), (1, 'GROWL'), (5, 'SUPERSONIC'), (10, 'TWISTER'), (15, 'ROUND'), (20, 'DRAGON_BREATH'), (25, 'ECHOED_VOICE')],
}
# later moves; the level grows a little with every stage
LATE = {
 GRASS: ['MAGICAL_LEAF', 'PSYBEAM', 'SYNTHESIS', 'GIGA_DRAIN', 'CALM_MIND', 'ZEN_HEADBUTT', 'ENERGY_BALL', 'PSYCHIC', 'HORN_LEECH'],
 FIRE: ['ICE_SHARD', 'FIRE_FANG', 'HOWL', 'ICE_FANG', 'CRUNCH', 'FIRE_LASH', 'PSYCHIC_FANGS', 'ICICLE_CRASH', 'FLARE_BLITZ'],
 WATER: ['WATER_PULSE', 'VENOSHOCK', 'RECOVER', 'SLUDGE', 'TOXIC', 'SCALD', 'SLUDGE_BOMB', 'ACID_ARMOR', 'HYDRO_PUMP'],
 CAT: ['FURY_SWIPES', 'TOXIC', 'SLASH', 'POISON_JAB', 'SWORDS_DANCE', 'PLAY_ROUGH', 'DOUBLE_EDGE'],
 BIRD: ['ROOST', 'SAND_TOMB', 'DRILL_RUN', 'DRILL_PECK', 'SANDSTORM', 'EARTHQUAKE', 'BRAVE_BIRD'],
 DRAGON: ['SCREECH', 'DRAGON_PULSE', 'HYPER_VOICE', 'DRAGON_DANCE', 'CLANGING_SCALES', 'BOOMBURST'],
}
LATE_START = {GRASS: ((18, 3), (20, 4), (20, 4)), FIRE: ((18, 3), (20, 4), (20, 4)), WATER: ((18, 3), (20, 4), (20, 4)),
              CAT: ((17, 4), (18, 5), (18, 6)), BIRD: ((24, 4), (25, 6)), DRAGON: ((30, 5), (32, 6), (32, 6))}
FINAL = {'ORACERVID': ([(0, 'FATEBLOOM')], [(60, 'FUTURE_SIGHT'), (64, 'LEAF_STORM')]), 'FENRIGORE': ([(0, 'RAGNAROK_FANG')], [(60, 'TRIPLE_AXEL'), (64, 'CLOSE_COMBAT')]),
         'TOXOLOTL': ([(0, 'ELIXIR_SURGE')], [(60, 'SLUDGE_WAVE'), (64, 'BANEFUL_BUNKER')]), 'STRAYVENN': ([], []), 'BELLADONYX': ([(0, 'CROSS_POISON')], [(62, 'GUNK_SHOT')]),
         'PHAROOPOE': ([(0, 'DUAL_WINGBEAT')], []), 'CRESCENDRAKE': ([(0, 'GRAND_FINALE')], [(68, 'DRACO_METEOR')])}

COMMON = ['TOXIC', 'HIDDEN_POWER', 'PROTECT', 'FRUSTRATION', 'RETURN', 'DOUBLE_TEAM', 'FACADE', 'SECRET_POWER', 'REST', 'ATTRACT',
          'ENDURE', 'MIMIC', 'SLEEP_TALK', 'SNORE', 'SUBSTITUTE', 'SWAGGER', 'DOUBLE_EDGE', 'BODY_SLAM']
TEACH = {
 GRASS: ['CALM_MIND', 'BULLET_SEED', 'SUNNY_DAY', 'TAUNT', 'LIGHT_SCREEN', 'GIGA_DRAIN', 'SAFEGUARD', 'SOLAR_BEAM', 'PSYCHIC', 'SHADOW_BALL', 'REFLECT', 'SKILL_SWAP',
         'FLASH', 'STRENGTH', 'ROCK_SMASH', 'DREAM_EATER', 'THUNDER_WAVE', 'IRON_TAIL', 'DIG'],
 FIRE: ['ROAR', 'SUNNY_DAY', 'TAUNT', 'ICE_BEAM', 'BLIZZARD', 'HAIL', 'IRON_TAIL', 'DIG', 'FLAMETHROWER', 'FIRE_BLAST', 'AERIAL_ACE', 'THIEF', 'OVERHEAT', 'BULK_UP', 'STRENGTH', 'ROCK_SMASH', 'ICY_WIND'],
 WATER: ['WATER_PULSE', 'HAIL', 'TAUNT', 'ICE_BEAM', 'BLIZZARD', 'RAIN_DANCE', 'SLUDGE_BOMB', 'TORMENT', 'THIEF', 'SURF', 'WATERFALL', 'DIVE', 'ICY_WIND', 'BRICK_BREAK', 'ROCK_SMASH', 'STRENGTH', 'DIG'],
 CAT: ['ROAR', 'SUNNY_DAY', 'RAIN_DANCE', 'TAUNT', 'IRON_TAIL', 'DIG', 'SHADOW_BALL', 'SLUDGE_BOMB', 'AERIAL_ACE', 'THIEF', 'SNATCH', 'TORMENT', 'CUT', 'FLASH', 'SWIFT', 'WATER_PULSE'],
 BIRD: ['SUNNY_DAY', 'SANDSTORM', 'STEEL_WING', 'AERIAL_ACE', 'THIEF', 'FLY', 'DIG', 'EARTHQUAKE', 'ROCK_TOMB', 'SWIFT', 'MUD_SLAP', 'SAFEGUARD'],
 DRAGON: ['DRAGON_CLAW', 'ROAR', 'RAIN_DANCE', 'SUNNY_DAY', 'IRON_TAIL', 'THUNDERBOLT', 'FLAMETHROWER', 'ICE_BEAM', 'BRICK_BREAK', 'AERIAL_ACE', 'STEEL_WING', 'SHOCK_WAVE', 'STRENGTH', 'ROCK_SMASH', 'CUT', 'FLASH'],
}
TEACH_FINAL = {GRASS: ['HYPER_BEAM', 'EARTHQUAKE'], FIRE: ['HYPER_BEAM', 'EARTHQUAKE'], WATER: ['HYPER_BEAM', 'EARTHQUAKE'], CAT: ['HYPER_BEAM'], BIRD: ['HYPER_BEAM'], DRAGON: ['HYPER_BEAM', 'EARTHQUAKE', 'FLY']}


def is_final(m):
    return m['evo'] is None


def levelup(m):
    first, extra = FINAL.get(m['key'], ([], []))
    start, step = LATE_START[m['fam']][m['stage']]
    return first + E1[m['fam']] + [(start + step * i, mv) for i, mv in enumerate(LATE[m['fam']])] + extra


def teach(m):
    return sorted(set(COMMON + TEACH[m['fam']] + (TEACH_FINAL[m['fam']] if is_final(m) else [])))
