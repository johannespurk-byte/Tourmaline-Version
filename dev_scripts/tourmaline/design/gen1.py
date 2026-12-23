# Tourmaline: hand-made rework of every Gen 1 Pokemon (and its forms).
# Each family: a role note (German, for the review document), then every member:
#   NAME: (types or None = keep, [HP, Atk, Def, Speed, SpAtk, SpDef], [ability 1, ability 2, hidden] or None = keep)
# Stages: first ~300-330, middle ~400-420, final 480-540 (strong two-stage lines like Arcanine more),
# Mega = final + 100, legendary birds 580, Mewtwo 680, Mew 600.

FAMILIES = []


def fam(note, members):
    FAMILIES.append((note, members))


fam('Bisasam-Reihe: robuster Sonder-Angreifer. Hohe KP und Verteidigungen, guter Sp.-Angriff, dafür wenig Angriff und mittlere Initiative. '
    'Nachwuchs (heilt jede Runde) passt zur Pflanze besser als eine zweite Sonnen-Fähigkeit.', {
    'BULBASAUR':     (None, [50, 45, 55, 45, 65, 60], ['OVERGROW', 'CHLOROPHYLL', 'REGROWTH']),
    'IVYSAUR':       (None, [65, 55, 70, 60, 85, 80], ['OVERGROW', 'CHLOROPHYLL', 'REGROWTH']),
    'VENUSAUR':      (None, [85, 70, 90, 75, 110, 105], ['OVERGROW', 'CHLOROPHYLL', 'REGROWTH']),
    'VENUSAUR_MEGA': (None, [85, 95, 125, 75, 130, 125], ['THICK_FAT'] * 3),
    'VENUSAUR_GMAX': (None, [85, 85, 95, 110, 140, 120], ['GRASSY_SURGE'] * 3),
})

fam('Glumanda-Reihe: schneller Misch-Angreifer, Feuer/Drache wie bisher (passt zu Mega-Glurak X). '
    'Statt doppelter Sonnen-Fähigkeit: Großbrand, Solarkraft und Drachenwut (Drachen-Attacken stärker in Not).', {
    'CHARMANDER':       (None, [42, 52, 43, 65, 66, 50], ['BLAZE', 'SOLAR_POWER', 'WYRM_FURY']),
    'CHARMELEON':       (None, [60, 62, 58, 82, 82, 66], ['BLAZE', 'SOLAR_POWER', 'WYRM_FURY']),
    'CHARIZARD':        (None, [78, 80, 78, 104, 110, 85], ['BLAZE', 'SOLAR_POWER', 'WYRM_FURY']),
    'CHARIZARD_MEGA_X': (None, [78, 130, 111, 100, 130, 85], ['TOUGH_CLAWS'] * 3),
    'CHARIZARD_MEGA_Y': (None, [78, 104, 78, 100, 159, 115], ['DROUGHT'] * 3),
    'CHARIZARD_GMAX':   (('FIRE', 'FLYING'), [78, 100, 88, 135, 138, 96], ['SPEED_BOOST'] * 3),
})

fam('Schiggy-Reihe: Turtok wird Wasser/Stahl (Panzer und Wasserkanonen). Defensiver Sonder-Angreifer. '
    'Kanonier (Kugel- und Bomben-Attacken stärker) ersetzt die überflüssige Stahl-Seele, Mega-Turtok behält Megawumme.', {
    'SQUIRTLE':       (None, [46, 48, 66, 43, 50, 64], ['TORRENT', 'RAIN_DISH', 'CANNONEER']),
    'WARTORTLE':      (None, [62, 63, 82, 58, 66, 80], ['TORRENT', 'RAIN_DISH', 'CANNONEER']),
    'BLASTOISE':      (('WATER', 'STEEL'), [82, 78, 108, 70, 90, 107], ['TORRENT', 'RAIN_DISH', 'CANNONEER']),
    'BLASTOISE_MEGA': (('WATER', 'STEEL'), [84, 103, 120, 78, 135, 115], ['MEGA_LAUNCHER'] * 3),
    'BLASTOISE_GMAX': (('WATER', 'STEEL'), [90, 90, 125, 85, 115, 130], ['WATER_BUBBLE'] * 3),
})

fam('Raupy-Reihe: Smettbo bleibt Käfer/Psycho, schneller Sonder-Angreifer mit Tanzfieber (Falterreigen). '
    'Raupy und Safcon sind kurze Zwischenstufen mit kleiner Summe; Safcon ist sehr defensiv (Kokon).', {
    'CATERPIE':        (None, [50, 35, 40, 55, 40, 40], ['SHIELD_DUST', 'RUN_AWAY', 'COMPOUND_EYES']),
    'METAPOD':         (None, [60, 25, 100, 35, 40, 75], ['SHED_SKIN', 'STURDY_SHELL', 'SHED_SKIN']),
    'BUTTERFREE':      (None, [75, 45, 65, 95, 110, 95], ['COMPOUND_EYES', 'TINTED_LENS', 'DANCE_FEVER']),
    'BUTTERFREE_GMAX': (('BUG', 'PSYCHIC'), [85, 45, 80, 115, 135, 125], ['COMPOUND_EYES'] * 3),
})

fam('Hornliu-Reihe: Bibor ist ein schneller physischer Angreifer. Giftspitze und Speerspitze (stärkere Stich-Attacken wie Giftstich) passen zum Stachel.', {
    'WEEDLE':        (None, [45, 55, 35, 60, 25, 35], ['SHIELD_DUST', 'RUN_AWAY', 'VENOM_TIP']),
    'KAKUNA':        (None, [55, 40, 80, 40, 30, 60], ['SHED_SKIN', 'STURDY_SHELL', 'SHED_SKIN']),
    'BEEDRILL':      (None, [70, 125, 50, 115, 45, 90], ['SWARM', 'VENOM_TIP', 'SPEARHEAD']),
    'BEEDRILL_MEGA': (None, [80, 170, 60, 155, 25, 105], ['ADAPTABILITY'] * 3),
})

fam('Taubsi-Reihe: Tauboss ist ein sehr schneller Flieger. Sturmkraft (Wind-Attacken wie Orkan stärker) ersetzt Fußangel.', {
    'PIDGEY':       (None, [48, 50, 45, 66, 42, 45], ['KEEN_EYE', 'GALE_FORCE', 'BIG_PECKS']),
    'PIDGEOTTO':    (None, [68, 66, 60, 90, 56, 58], ['KEEN_EYE', 'GALE_FORCE', 'BIG_PECKS']),
    'PIDGEOT':      (None, [85, 85, 75, 115, 80, 75], ['KEEN_EYE', 'GALE_FORCE', 'SKY_LORD']),
    'PIDGEOT_MEGA': (None, [85, 85, 85, 130, 140, 90], ['NO_GUARD'] * 3),
})

fam('Rattfratz-Reihe: Rattikarl ist ein schneller physischer Angreifer (Normal/Unlicht bleibt). Alola-Rattikarl ist der langsame, dicke Gegenentwurf.', {
    'RATTATA':              (None, [35, 60, 38, 75, 25, 40], ['RUN_AWAY', 'GUTS', 'HUSTLE']),
    'RATICATE':             (None, [65, 100, 60, 110, 45, 75], ['RUN_AWAY', 'GUTS', 'HUSTLE']),
    'RATTATA_ALOLA':        (None, [45, 55, 45, 60, 25, 45], ['GLUTTONY', 'HUSTLE', 'THICK_FAT']),
    'RATICATE_ALOLA':       (None, [85, 85, 80, 80, 40, 85], ['GLUTTONY', 'HUSTLE', 'THICK_FAT']),
    'RATICATE_ALOLA_TOTEM': (None, [85, 85, 80, 80, 40, 85], ['THICK_FAT', 'NONE', 'NONE']),
})

fam('Habitak-Reihe: Ibitak ist ein schneller, sehr starker physischer Flieger.', {
    'SPEAROW': (None, [42, 62, 35, 72, 30, 35], ['KEEN_EYE', 'MOMENTUM', 'SNIPER']),
    'FEAROW':  (None, [70, 110, 65, 115, 45, 65], ['KEEN_EYE', 'MOMENTUM', 'SNIPER']),
})

fam('Rettan-Reihe: Arbok bleibt Gift/Unlicht, physischer Angreifer mit Einschüchterung. Giftbiss (Biss-Attacken vergiften) statt Anspannung.', {
    'EKANS': (None, [40, 65, 45, 55, 40, 50], ['INTIMIDATE', 'SHED_SKIN', 'VENOM_JAWS']),
    'ARBOK': (None, [75, 105, 75, 85, 60, 85], ['INTIMIDATE', 'SHED_SKIN', 'VENOM_JAWS']),
})

fam('Pichu-Reihe: Pikachu wird etwas stärker, Raichu ein schneller Misch-Angreifer. Die Kostüm-Pikachus hatten absurde 153 Initiative; '
    'sie sind jetzt ein etwas stärkeres Pikachu. Mega-Raichu X physisch, Mega-Raichu Y speziell mit Transistor statt Schildlos.', {
    'PICHU':              (None, [30, 45, 25, 70, 40, 35], ['STATIC', 'LIVE_WIRE', 'LIGHTNING_ROD']),
    'PICHU_SPIKY_EARED':  (None, [35, 55, 30, 80, 50, 40], ['STATIC', 'OVERCHARGE', 'SHOCK_TOUCH']),
    'PIKACHU':            (None, [40, 60, 40, 95, 55, 50], ['STATIC', 'LIVE_WIRE', 'LIGHTNING_ROD']),
    'PIKACHU_ROCK_STAR':  (None, [45, 80, 50, 110, 75, 60], None),
    'PIKACHU_BELLE':      (None, [45, 80, 50, 110, 75, 60], None),
    'PIKACHU_POP_STAR':   (None, [45, 80, 50, 110, 75, 60], None),
    'PIKACHU_PHD':        (None, [45, 80, 50, 110, 75, 60], None),
    'PIKACHU_LIBRE':      (None, [45, 80, 50, 110, 75, 60], None),
    'PIKACHU_ORIGINAL':   (None, [45, 80, 50, 110, 75, 60], None),
    'PIKACHU_HOENN':      (None, [45, 80, 50, 110, 75, 60], None),
    'PIKACHU_SINNOH':     (None, [45, 80, 50, 110, 75, 60], None),
    'PIKACHU_UNOVA':      (None, [45, 80, 50, 110, 75, 60], None),
    'PIKACHU_KALOS':      (None, [45, 80, 50, 110, 75, 60], None),
    'PIKACHU_ALOLA':      (None, [45, 80, 50, 110, 75, 60], None),
    'PIKACHU_PARTNER':    (None, [45, 80, 50, 110, 75, 60], None),
    'PIKACHU_WORLD':      (None, [45, 80, 50, 110, 75, 60], None),
    'PIKACHU_STARTER':    (None, [55, 90, 55, 120, 90, 70], None),
    'PIKACHU_GMAX':       (None, [55, 100, 55, 130, 120, 80], ['ELECTRIC_SURGE'] * 3),
    'RAICHU':             (None, [65, 95, 60, 115, 95, 80], ['STATIC', 'LIVE_WIRE', 'LIGHTNING_ROD']),
    'RAICHU_ALOLA':       (None, [60, 85, 50, 115, 105, 95], ['SURGE_SURFER', 'PSI_FOCUS', 'GROUNDING']),
    'RAICHU_MEGA_X':      (None, [70, 145, 95, 120, 90, 95], ['ELECTRIC_SURGE'] * 3),
    'RAICHU_MEGA_Y':      (None, [65, 90, 60, 145, 160, 95], ['TRANSISTOR'] * 3),
})

fam('Sandan-Reihe: Sandamer ist ein physischer Verteidiger mit gutem Angriff, Alola-Sandamer (Eis/Stahl) noch defensiver.', {
    'SANDSHREW':       (None, [50, 70, 80, 40, 20, 35], ['SAND_VEIL', 'LANDSLIDE', 'SAND_RUSH']),
    'SANDSLASH':       (None, [85, 110, 120, 75, 45, 65], ['SAND_VEIL', 'LANDSLIDE', 'SAND_RUSH']),
    'SANDSHREW_ALOLA': (None, [50, 70, 85, 40, 20, 35], ['SNOW_CLOAK', 'FROST_HEART', 'SLUSH_RUSH']),
    'SANDSLASH_ALOLA': (None, [85, 110, 125, 70, 35, 75], ['SNOW_CLOAK', 'FROST_HEART', 'SLUSH_RUSH']),
})

fam('Nidoran-Reihen: Nidoqueen ist die robuste Verteidigerin, Nidoking der schnellere Misch-Angreifer. '
    'Rivalität kehrt bei den Weibchen zurück, die Männchen behalten Speerspitze (Horn-Attacken).', {
    'NIDORAN_F': (None, [60, 52, 56, 45, 45, 52], ['POISON_POINT', 'RIVALRY', 'HUSTLE']),
    'NIDORINA':  (None, [78, 70, 72, 58, 58, 69], ['POISON_POINT', 'RIVALRY', 'HUSTLE']),
    'NIDOQUEEN': (None, [100, 92, 95, 75, 78, 90], ['POISON_POINT', 'RIVALRY', 'SHEER_FORCE']),
    'NIDORAN_M': (None, [52, 64, 46, 56, 46, 46], ['POISON_POINT', 'SPEARHEAD', 'HUSTLE']),
    'NIDORINO':  (None, [68, 84, 62, 70, 62, 59], ['POISON_POINT', 'SPEARHEAD', 'HUSTLE']),
    'NIDOKING':  (None, [85, 110, 80, 90, 90, 75], ['POISON_POINT', 'SPEARHEAD', 'SHEER_FORCE']),
})

fam('Pii-Reihe: Pixi ist eine bullige Fee mit gutem Sp.-Angriff. Mega-Pixi (Fee/Flug) behält Magiespiegel.', {
    'CLEFFA':       (None, [55, 25, 30, 20, 50, 50], ['CUTE_CHARM', 'MAGIC_GUARD', 'FRIEND_GUARD']),
    'CLEFAIRY':     (None, [80, 45, 55, 40, 80, 75], ['CUTE_CHARM', 'MAGIC_GUARD', 'FRIEND_GUARD']),
    'CLEFABLE':     (None, [105, 65, 80, 60, 105, 100], ['CUTE_CHARM', 'MAGIC_GUARD', 'UNAWARE']),
    'CLEFABLE_MEGA': (None, [105, 80, 100, 80, 130, 120], ['MAGIC_BOUNCE'] * 3),
})

fam('Vulpix-Reihe: Vulnona bleibt Feuer/Geist, schneller Sonder-Angreifer. Fluchkörper passt zum rachsüchtigen Geisterfuchs, '
    'die Feen-Seele (dritter Typ Fee) fällt weg. Alola-Vulnona: Eis/Fee wie gehabt.', {
    'VULPIX':          (None, [44, 40, 44, 68, 56, 66], ['FLASH_FIRE', 'DROUGHT', 'CURSED_BODY']),
    'NINETALES':       (None, [75, 65, 75, 105, 100, 105], ['FLASH_FIRE', 'DROUGHT', 'CURSED_BODY']),
    'VULPIX_ALOLA':    (None, [44, 38, 44, 70, 52, 70], ['SNOW_CLOAK', 'FAE_FURY', 'SNOW_WARNING']),
    'NINETALES_ALOLA': (None, [75, 60, 75, 115, 90, 110], ['SNOW_CLOAK', 'FAE_FURY', 'SNOW_WARNING']),
})

fam('Pummeluff-Reihe: Fee/Klang (Sänger) bleibt. Knuddeluff mit sehr hohen KP. Resonanz (Klang-Attacken stärker) statt Schnüffler.', {
    'IGGLYBUFF':  (None, [90, 30, 15, 15, 40, 20], ['CUTE_CHARM', 'COMPETITIVE', 'RESONANCE']),
    'JIGGLYPUFF': (None, [115, 45, 25, 25, 50, 30], ['CUTE_CHARM', 'COMPETITIVE', 'RESONANCE']),
    'WIGGLYTUFF': (None, [145, 70, 55, 50, 95, 65], ['CUTE_CHARM', 'COMPETITIVE', 'RESONANCE']),
})

fam('Zubat-Reihe: Iksbat ist einer der schnellsten Pokémon. Giftbiss (Biss-Attacken vergiften) statt Giftwut.', {
    'ZUBAT':  (None, [45, 52, 40, 72, 32, 45], ['INNER_FOCUS', 'VENOM_JAWS', 'INFILTRATOR']),
    'GOLBAT': (None, [75, 80, 70, 95, 60, 75], ['INNER_FOCUS', 'VENOM_JAWS', 'INFILTRATOR']),
    'CROBAT': (None, [85, 90, 80, 130, 70, 80], ['INNER_FOCUS', 'VENOM_JAWS', 'INFILTRATOR']),
})

fam('Myrapla-Reihe: Giflor ist ein langsamer Sonder-Angreifer. Blubella wird Pflanze/Fee (tanzende Blume) mit Tanzfieber.', {
    'ODDISH':    (None, [45, 48, 55, 30, 75, 62], ['CHLOROPHYLL', 'EFFECT_SPORE', 'STENCH']),
    'GLOOM':     (None, [65, 62, 72, 40, 90, 76], ['CHLOROPHYLL', 'EFFECT_SPORE', 'STENCH']),
    'VILEPLUME': (None, [80, 70, 85, 50, 120, 100], ['CHLOROPHYLL', 'EFFECT_SPORE', 'VENOM_SIPHON']),
    'BELLOSSOM': (('GRASS', 'FAIRY'), [80, 70, 95, 65, 100, 105], ['CHLOROPHYLL', 'DANCE_FEVER', 'HEALER']),
})

fam('Paras-Reihe: Parasek ist ein langsamer, robuster physischer Angreifer.', {
    'PARAS':    (None, [40, 75, 55, 25, 40, 55], ['EFFECT_SPORE', 'DRY_SKIN', 'DAMP']),
    'PARASECT': (None, [75, 110, 95, 30, 60, 95], ['EFFECT_SPORE', 'DRY_SKIN', 'DAMP']),
})

fam('Bluzuk-Reihe: Omot ist ein schneller Sonder-Angreifer.', {
    'VENONAT':  (None, [60, 50, 50, 45, 45, 55], ['COMPOUND_EYES', 'TINTED_LENS', 'RUN_AWAY']),
    'VENOMOTH': (None, [75, 55, 65, 100, 105, 85], ['SHIELD_DUST', 'TINTED_LENS', 'WONDER_SKIN']),
})

fam('Digda-Reihe: Digdri ist der schnelle Angreifer mit wenig KP, wie im Original.', {
    'DIGLETT':       (None, [15, 60, 30, 95, 35, 45], ['SAND_VEIL', 'ARENA_TRAP', 'SAND_FORCE']),
    'DUGTRIO':       (None, [45, 110, 55, 125, 45, 70], ['SAND_VEIL', 'ARENA_TRAP', 'SAND_FORCE']),
    'DIGLETT_ALOLA': (None, [15, 60, 35, 90, 35, 45], ['SAND_VEIL', 'TANGLING_HAIR', 'SAND_FORCE']),
    'DUGTRIO_ALOLA': (None, [45, 105, 65, 115, 45, 75], ['SAND_VEIL', 'TANGLING_HAIR', 'SAND_FORCE']),
})

fam('Mauzi-Reihe: Snobilikat schnell und physisch, Alola-Snobilikat schnell und speziell, Mauzinger langsam und hart.', {
    'MEOWTH':       (None, [40, 50, 40, 90, 40, 40], ['PICKUP', 'TECHNICIAN', 'UNNERVE']),
    'PERSIAN':      (None, [70, 85, 65, 120, 60, 70], ['LIMBER', 'TECHNICIAN', 'UNNERVE']),
    'MEOWTH_ALOLA': (None, [40, 35, 40, 90, 50, 45], ['PICKUP', 'TECHNICIAN', 'RATTLED']),
    'PERSIAN_ALOLA': (None, [70, 60, 65, 120, 80, 75], ['FUR_COAT', 'TECHNICIAN', 'RATTLED']),
    'MEOWTH_GALAR': (None, [50, 70, 60, 40, 40, 40], ['PICKUP', 'TOUGH_CLAWS', 'UNNERVE']),
    'PERRSERKER':   (None, [80, 120, 100, 50, 50, 70], ['BATTLE_ARMOR', 'TOUGH_CLAWS', 'STEELY_SPIRIT']),
    'MEOWTH_GMAX':  (None, [60, 95, 60, 130, 50, 55], ['TECHNICIAN'] * 3),
})

fam('Enton-Reihe: Entoron bleibt Wasser/Psycho, schneller Sonder-Angreifer.', {
    'PSYDUCK': (None, [50, 48, 48, 55, 65, 50], ['DAMP', 'CLOUD_NINE', 'SWIFT_SWIM']),
    'GOLDUCK': (None, [80, 75, 78, 90, 105, 82], ['DAMP', 'CLOUD_NINE', 'SWIFT_SWIM']),
})

fam('Menki-Reihe: Rasaff schnell und physisch, Epitaff (Kampf/Geist) robuster.', {
    'MANKEY':     (None, [40, 80, 35, 70, 35, 45], ['VITAL_SPIRIT', 'ANGER_POINT', 'DEFIANT']),
    'PRIMEAPE':   (None, [70, 110, 60, 95, 45, 70], ['VITAL_SPIRIT', 'ANGER_POINT', 'DEFIANT']),
    'ANNIHILAPE': (None, [110, 120, 80, 90, 45, 90], ['VITAL_SPIRIT', 'INNER_FOCUS', 'DEFIANT']),
})

fam('Fukano-Reihe: Arkani wird wieder reines Feuer (der Kampf-Typ passte nicht), starker schneller Misch-Angreifer. '
    'Die Drachen-Seele fällt weg, Redlichkeit kehrt zurück. Hisui-Arkani bleibt Feuer/Gestein.', {
    'GROWLITHE':       (None, [55, 72, 45, 62, 62, 50], ['INTIMIDATE', 'FLASH_FIRE', 'JUSTIFIED']),
    'ARCANINE':        (('FIRE',), [90, 115, 80, 100, 90, 80], ['INTIMIDATE', 'FLASH_FIRE', 'JUSTIFIED']),
    'GROWLITHE_HISUI': (None, [60, 75, 45, 55, 65, 50], ['INTIMIDATE', 'FLASH_FIRE', 'ROCK_HEAD']),
    'ARCANINE_HISUI':  (None, [95, 120, 85, 90, 90, 75], ['INTIMIDATE', 'FLASH_FIRE', 'ROCK_HEAD']),
})

fam('Quapsel-Reihe: Quappo ist der physische Kämpfer mit Eisenfaust, Quaxo der singende Sonder-Angreifer mit Niesel.', {
    'POLIWAG':   (None, [45, 50, 40, 85, 40, 40], ['WATER_ABSORB', 'DAMP', 'SWIFT_SWIM']),
    'POLIWHIRL': (None, [70, 70, 70, 80, 50, 60], ['WATER_ABSORB', 'DAMP', 'SWIFT_SWIM']),
    'POLIWRATH': (None, [100, 105, 95, 70, 60, 90], ['WATER_ABSORB', 'IRON_FIST', 'SWIFT_SWIM']),
    'POLITOED':  (None, [95, 65, 75, 70, 105, 110], ['WATER_ABSORB', 'RESONANCE', 'DRIZZLE']),
})

fam('Abra-Reihe: Simsala ist der klassische Glaskanonen-Sonder-Angreifer. Magieschild statt der Feen-Seele.', {
    'ABRA':          (None, [25, 20, 15, 90, 105, 55], ['SYNCHRONIZE', 'INNER_FOCUS', 'MAGIC_GUARD']),
    'KADABRA':       (None, [40, 35, 30, 105, 120, 70], ['SYNCHRONIZE', 'INNER_FOCUS', 'MAGIC_GUARD']),
    'ALAKAZAM':      (None, [55, 45, 50, 120, 135, 95], ['SYNCHRONIZE', 'INNER_FOCUS', 'MAGIC_GUARD']),
    'ALAKAZAM_MEGA': (None, [55, 50, 65, 150, 175, 105], ['TRACE'] * 3),
})

fam('Machollo-Reihe: Machomei wird wieder reiner Kampf-Typ (Gestein passte nicht), langsamer, sehr starker physischer Angreifer.', {
    'MACHOP':       (None, [70, 80, 50, 35, 35, 35], ['GUTS', 'NO_GUARD', 'STEADFAST']),
    'MACHOKE':      (None, [80, 100, 70, 45, 50, 60], ['GUTS', 'NO_GUARD', 'STEADFAST']),
    'MACHAMP':      (('FIGHTING',), [95, 135, 85, 55, 65, 85], ['GUTS', 'NO_GUARD', 'STEADFAST']),
    'MACHAMP_GMAX': (('FIGHTING',), [100, 175, 110, 65, 60, 110], ['IRON_FIST'] * 3),
})

fam('Knofensa-Reihe: Sarzenia ist ein Misch-Angreifer, schneller auf Graswiese.', {
    'BELLSPROUT':      (None, [50, 75, 35, 40, 70, 30], ['CHLOROPHYLL', 'MEADOW_RUSH', 'GLUTTONY']),
    'WEEPINBELL':      (None, [65, 90, 50, 55, 85, 45], ['CHLOROPHYLL', 'MEADOW_RUSH', 'GLUTTONY']),
    'VICTREEBEL':      (None, [80, 115, 65, 70, 100, 70], ['CHLOROPHYLL', 'MEADOW_RUSH', 'GLUTTONY']),
    'VICTREEBEL_MEGA': (None, [85, 125, 85, 75, 135, 95], ['INNARDS_OUT'] * 3),
})

fam('Tentacha-Reihe: Tentoxa ist ein schneller Sp.-Verteidiger.', {
    'TENTACOOL':  (None, [40, 40, 35, 70, 50, 100], ['CLEAR_BODY', 'LIQUID_OOZE', 'RAIN_DISH']),
    'TENTACRUEL': (None, [80, 70, 65, 100, 80, 120], ['CLEAR_BODY', 'LIQUID_OOZE', 'RAIN_DISH']),
})

fam('Kleinstein-Reihe: Geowaz ist ein langsamer physischer Panzer. Sandgewalt statt Sandschleier als versteckte Fähigkeit.', {
    'GEODUDE':       (None, [45, 80, 100, 20, 30, 30], ['ROCK_HEAD', 'STURDY', 'SAND_FORCE']),
    'GRAVELER':      (None, [60, 95, 115, 35, 45, 50], ['ROCK_HEAD', 'STURDY', 'SAND_FORCE']),
    'GOLEM':         (None, [85, 120, 130, 45, 55, 70], ['ROCK_HEAD', 'STURDY', 'SAND_FORCE']),
    'GEODUDE_ALOLA': (None, [45, 80, 100, 20, 30, 30], ['MAGNET_PULL', 'STURDY', 'GALVANIZE']),
    'GRAVELER_ALOLA': (None, [60, 95, 115, 35, 45, 50], ['MAGNET_PULL', 'STURDY', 'GALVANIZE']),
    'GOLEM_ALOLA':   (None, [85, 120, 130, 45, 55, 70], ['MAGNET_PULL', 'STURDY', 'GALVANIZE']),
})

fam('Ponita-Reihe: Gallopa ist ein schneller physischer Angreifer. Beide Formen haben ein Horn, deshalb Speerspitze (Horn-Attacken stärker).', {
    'PONYTA':         (None, [50, 80, 55, 85, 55, 60], ['RUN_AWAY', 'FLASH_FIRE', 'FLAME_BODY']),
    'RAPIDASH':       (None, [70, 110, 70, 115, 65, 80], ['FLASH_FIRE', 'SPEARHEAD', 'FLAME_BODY']),
    'PONYTA_GALAR':   (None, [50, 80, 55, 85, 55, 60], ['RUN_AWAY', 'PASTEL_VEIL', 'ANTICIPATION']),
    'RAPIDASH_GALAR': (None, [70, 100, 70, 115, 75, 80], ['SPEARHEAD', 'PASTEL_VEIL', 'ANTICIPATION']),
})

fam('Flegmon-Reihe: langsame Verteidiger mit Belebekraft, Lahmus physisch, Laschoking speziell defensiv.', {
    'SLOWPOKE':       (None, [90, 65, 65, 15, 40, 40], ['OBLIVIOUS', 'OWN_TEMPO', 'REGENERATOR']),
    'SLOWBRO':        (None, [100, 75, 115, 30, 100, 80], ['OBLIVIOUS', 'OWN_TEMPO', 'REGENERATOR']),
    'SLOWKING':       (None, [100, 75, 80, 30, 100, 115], ['OBLIVIOUS', 'OWN_TEMPO', 'REGENERATOR']),
    'SLOWBRO_MEGA':   (None, [100, 75, 180, 30, 135, 80], ['SHELL_ARMOR'] * 3),
    'SLOWPOKE_GALAR': (None, [90, 65, 65, 15, 40, 40], ['GLUTTONY', 'OWN_TEMPO', 'REGENERATOR']),
    'SLOWBRO_GALAR':  (None, [100, 105, 95, 30, 100, 70], ['QUICK_DRAW', 'OWN_TEMPO', 'REGENERATOR']),
    'SLOWKING_GALAR': (None, [100, 65, 80, 30, 110, 115], ['CURIOUS_MEDICINE', 'OWN_TEMPO', 'REGENERATOR']),
})

fam('Magnetilo-Reihe: Magnezone ist ein langsamer, gepanzerter Sonder-Angreifer. Analyse statt der Flug-Seele.', {
    'MAGNEMITE': (None, [25, 35, 70, 45, 95, 55], ['MAGNET_PULL', 'STURDY', 'ANALYTIC']),
    'MAGNETON':  (None, [50, 60, 95, 70, 120, 70], ['MAGNET_PULL', 'STURDY', 'ANALYTIC']),
    'MAGNEZONE': (None, [70, 70, 115, 60, 130, 90], ['MAGNET_PULL', 'STURDY', 'ANALYTIC']),
})

fam('Porenta-Reihe: Porenta bleibt Kampf/Flug (Lauch als Schwert), Scharfkantig (Schneid-Attacken stärker) statt Glutklinge.', {
    'FARFETCHD':       (None, [70, 115, 70, 100, 50, 75], ['KEEN_EYE', 'SHARPNESS', 'DEFIANT']),
    'FARFETCHD_GALAR': (None, [55, 95, 65, 55, 50, 60], ['STEADFAST', 'SHARPNESS', 'SCRAPPY']),
    'SIRFETCHD':       (None, [65, 135, 95, 65, 65, 85], ['STEADFAST', 'SHARPNESS', 'SCRAPPY']),
})

fam('Dodu-Reihe: Dodri ist ein schneller physischer Angreifer.', {
    'DODUO':  (None, [35, 85, 45, 75, 35, 35], ['RUN_AWAY', 'EARLY_BIRD', 'TANGLED_FEET']),
    'DODRIO': (None, [65, 120, 70, 115, 45, 65], ['EARLY_BIRD', 'MOMENTUM', 'TANGLED_FEET']),
})

fam('Jurob-Reihe: Jugong ist ein robuster Wasser/Eis-Verteidiger.', {
    'SEEL':    (None, [65, 45, 55, 45, 45, 70], ['THICK_FAT', 'HYDRATION', 'ICE_BODY']),
    'DEWGONG': (None, [100, 70, 85, 70, 75, 100], ['THICK_FAT', 'HYDRATION', 'ICE_BODY']),
})

fam('Sleima-Reihe: Sleimok ist ein dicker, langsamer physischer Angreifer.', {
    'GRIMER':       (None, [80, 80, 50, 25, 40, 50], ['STENCH', 'STICKY_HOLD', 'POISON_TOUCH']),
    'MUK':          (None, [105, 105, 75, 50, 65, 100], ['STENCH', 'STICKY_HOLD', 'POISON_TOUCH']),
    'GRIMER_ALOLA': (None, [80, 80, 50, 25, 40, 50], ['POISON_TOUCH', 'GLUTTONY', 'POWER_OF_ALCHEMY']),
    'MUK_ALOLA':    (None, [105, 105, 75, 50, 65, 100], ['POISON_TOUCH', 'GLUTTONY', 'POWER_OF_ALCHEMY']),
})

fam('Muschas-Reihe: Austos ist ein extremer physischer Panzer mit Wertelink.', {
    'SHELLDER': (None, [30, 65, 100, 40, 45, 25], ['SHELL_ARMOR', 'SKILL_LINK', 'OVERCOAT']),
    'CLOYSTER': (None, [50, 95, 180, 70, 85, 45], ['SHELL_ARMOR', 'SKILL_LINK', 'OVERCOAT']),
})

fam('Nebulak-Reihe: Gengar bleibt der schnelle Sonder-Angreifer. Spukgestalt (Geister-Treffer heben Sp.-Angriff) als versteckte Fähigkeit.', {
    'GASTLY':      (None, [30, 35, 30, 80, 100, 35], ['LEVITATE', 'PHANTOM_RAGE', 'PHANTOM_STEP']),
    'HAUNTER':     (None, [45, 50, 45, 95, 115, 55], ['LEVITATE', 'PHANTOM_RAGE', 'PHANTOM_STEP']),
    'GENGAR':      (None, [60, 65, 60, 110, 130, 75], ['CURSED_BODY', 'PHANTOM_RAGE', 'HAUNTED']),
    'GENGAR_MEGA': (None, [60, 65, 80, 130, 170, 95], ['SHADOW_TAG'] * 3),
    'GENGAR_GMAX': (None, [60, 65, 80, 140, 165, 90], ['TINTED_LENS'] * 3),
})

fam('Onix-Reihe: Onix und Stahlos sind extreme physische Verteidiger.', {
    'ONIX':         (None, [45, 50, 160, 70, 30, 45], ['ROCK_HEAD', 'STURDY', 'WEAK_ARMOR']),
    'STEELIX':      (None, [80, 95, 200, 30, 55, 65], ['ROCK_HEAD', 'STURDY', 'SHEER_FORCE']),
    'STEELIX_MEGA': (None, [80, 125, 230, 30, 55, 95], ['SAND_FORCE'] * 3),
})

fam('Traumato-Reihe: Hypno ist ein Sp.-Verteidiger mit Hypnose-Werkzeugen.', {
    'DROWZEE': (None, [60, 48, 45, 42, 43, 90], ['INSOMNIA', 'FOREWARN', 'INNER_FOCUS']),
    'HYPNO':   (None, [90, 70, 75, 70, 85, 115], ['INSOMNIA', 'FOREWARN', 'INNER_FOCUS']),
})

fam('Krabby-Reihe: Kingler bleibt Wasser/Stahl (Panzerschere), langsamer Riesen-Angriff.', {
    'KRABBY':       (None, [35, 100, 85, 50, 25, 25], ['HYPER_CUTTER', 'SHELL_ARMOR', 'SHEER_FORCE']),
    'KINGLER':      (None, [65, 135, 120, 75, 50, 55], ['HYPER_CUTTER', 'SHELL_ARMOR', 'SHEER_FORCE']),
    'KINGLER_GMAX': (('WATER', 'STEEL'), [65, 165, 140, 95, 50, 80], ['TOUGH_CLAWS'] * 3),
})

fam('Voltobal-Reihe: Lektrobal ist der schnellste Sonder-Angreifer der Generation.', {
    'VOLTORB':         (None, [40, 30, 50, 100, 55, 55], ['SOUNDPROOF', 'STATIC', 'AFTERMATH']),
    'ELECTRODE':       (None, [65, 50, 75, 150, 90, 85], ['SOUNDPROOF', 'STATIC', 'AFTERMATH']),
    'VOLTORB_HISUI':   (None, [40, 30, 50, 100, 55, 55], ['SOUNDPROOF', 'STATIC', 'AFTERMATH']),
    'ELECTRODE_HISUI': (None, [65, 50, 75, 150, 90, 85], ['SOUNDPROOF', 'STATIC', 'AFTERMATH']),
})

fam('Owei-Reihe: Kokowei ist ein langsamer Sonder-Angreifer, Alola-Kokowei (Pflanze/Drache) mit Drachenwut statt Verzweiflung.', {
    'EXEGGCUTE':       (None, [60, 40, 80, 40, 60, 45], ['CHLOROPHYLL', 'MIND_MENACE', 'HARVEST']),
    'EXEGGUTOR':       (None, [95, 95, 85, 55, 125, 75], ['CHLOROPHYLL', 'MIND_MENACE', 'HARVEST']),
    'EXEGGUTOR_ALOLA': (None, [95, 105, 85, 45, 125, 75], ['FRISK', 'WYRM_FURY', 'HARVEST']),
})

fam('Tragosso-Reihe: Knogga bleibt Boden/Geist (trauert um die Mutter), physischer Verteidiger mit Knochen-Attacken.', {
    'CUBONE':              (None, [50, 55, 90, 35, 40, 55], ['ROCK_HEAD', 'LIGHTNING_ROD', 'BATTLE_ARMOR']),
    'MAROWAK':             (None, [75, 95, 115, 50, 50, 85], ['ROCK_HEAD', 'LIGHTNING_ROD', 'BATTLE_ARMOR']),
    'MAROWAK_ALOLA':       (None, [75, 95, 115, 50, 50, 85], ['CURSED_BODY', 'LIGHTNING_ROD', 'ROCK_HEAD']),
    'MAROWAK_ALOLA_TOTEM': (None, [75, 95, 115, 50, 50, 85], ['ROCK_HEAD', 'NONE', 'NONE']),
})

fam('Rabauz-Reihe: drei Kämpfer mit klaren Rollen: Kicklee schnell und hart, Nockchan ausgewogen, Kapoera robust.', {
    'TYROGUE':    (None, [40, 50, 40, 40, 35, 40], ['GUTS', 'STEADFAST', 'VITAL_SPIRIT']),
    'HITMONLEE':  (None, [60, 125, 55, 95, 35, 110], ['LIMBER', 'RECKLESS', 'UNBURDEN']),
    'HITMONCHAN': (None, [60, 110, 80, 80, 35, 115], ['KEEN_EYE', 'IRON_FIST', 'INNER_FOCUS']),
    'HITMONTOP':  (None, [60, 100, 100, 75, 35, 110], ['INTIMIDATE', 'TECHNICIAN', 'STEADFAST']),
})

fam('Schlurp-Reihe: Schlurplek ist ein dicker, ausgewogener Verteidiger.', {
    'LICKITUNG':  (None, [90, 55, 75, 30, 60, 75], ['OWN_TEMPO', 'OBLIVIOUS', 'CLOUD_NINE']),
    'LICKILICKY': (None, [110, 85, 95, 50, 80, 95], ['OWN_TEMPO', 'OBLIVIOUS', 'CLOUD_NINE']),
})

fam('Smogon-Reihe: Smogmog ist ein physischer Verteidiger.', {
    'KOFFING':        (None, [40, 65, 95, 35, 60, 45], ['LEVITATE', 'NEUTRALIZING_GAS', 'STENCH']),
    'WEEZING':        (None, [70, 90, 120, 60, 85, 70], ['LEVITATE', 'NEUTRALIZING_GAS', 'STENCH']),
    'WEEZING_GALAR':  (None, [70, 90, 120, 60, 85, 70], ['LEVITATE', 'NEUTRALIZING_GAS', 'MISTY_SURGE']),
})

fam('Rihorn-Reihe: langsame, sehr harte physische Angreifer (wie im Original).', {
    'RHYHORN':   (None, [80, 85, 95, 25, 30, 30], ['LIGHTNING_ROD', 'ROCK_HEAD', 'RECKLESS']),
    'RHYDON':    (None, [105, 130, 120, 40, 45, 45], ['LIGHTNING_ROD', 'ROCK_HEAD', 'RECKLESS']),
    'RHYPERIOR': (None, [115, 140, 130, 40, 55, 55], ['LIGHTNING_ROD', 'SOLID_ROCK', 'RECKLESS']),
})

fam('Chaneira-Reihe: zurück zu den Original-Werten. Wonneira hatte 153 KP und sonst fast nichts, das war unausgewogen.', {
    'HAPPINY': (None, [100, 5, 5, 30, 15, 65], ['NATURAL_CURE', 'SERENE_GRACE', 'FRIEND_GUARD']),
    'CHANSEY': (None, [250, 5, 5, 50, 35, 105], ['NATURAL_CURE', 'SERENE_GRACE', 'HEALER']),
    'BLISSEY': (None, [255, 10, 10, 55, 75, 135], ['NATURAL_CURE', 'SERENE_GRACE', 'HEALER']),
})

fam('Tangela-Reihe: physische Verteidiger mit gutem Sp.-Angriff (wie im Original).', {
    'TANGELA':   (None, [65, 55, 115, 60, 100, 40], ['CHLOROPHYLL', 'LEAF_GUARD', 'REGENERATOR']),
    'TANGROWTH': (None, [100, 100, 125, 50, 110, 50], ['CHLOROPHYLL', 'LEAF_GUARD', 'REGENERATOR']),
})

fam('Kangama: Normal/Kampf bleibt (boxendes Känguru), auch die Mega-Form ist jetzt Normal/Kampf.', {
    'KANGASKHAN':      (None, [105, 100, 85, 90, 40, 80], ['EARLY_BIRD', 'SCRAPPY', 'INNER_FOCUS']),
    'KANGASKHAN_MEGA': (('NORMAL', 'FIGHTING'), [105, 130, 105, 100, 60, 100], ['PARENTAL_BOND'] * 3),
})

fam('Seeper-Reihe: Seedraking ist ein ausgewogener Misch-Angreifer. Flut (Wasser-Attacken zuerst bei vollen KP) statt der Flug-Seele.', {
    'HORSEA':  (None, [30, 40, 70, 60, 70, 25], ['SWIFT_SWIM', 'SNIPER', 'DAMP']),
    'SEADRA':  (None, [55, 65, 95, 85, 95, 45], ['POISON_POINT', 'SNIPER', 'DAMP']),
    'KINGDRA': (None, [75, 95, 95, 85, 95, 95], ['SWIFT_SWIM', 'SNIPER', 'RIPTIDE']),
})

fam('Goldini-Reihe: Golking wird wieder reines Wasser (Stahl passte nicht), physischer Angreifer mit Horn.', {
    'GOLDEEN': (None, [45, 70, 60, 63, 35, 50], ['SWIFT_SWIM', 'SPEARHEAD', 'LIGHTNING_ROD']),
    'SEAKING': (('WATER',), [85, 105, 70, 75, 60, 85], ['SWIFT_SWIM', 'SPEARHEAD', 'LIGHTNING_ROD']),
})

fam('Sterndu-Reihe: Starmie ist ein schneller Sonder-Angreifer. Analyse statt der Feen-Seele.', {
    'STARYU':       (None, [30, 45, 55, 85, 70, 55], ['ILLUMINATE', 'NATURAL_CURE', 'ANALYTIC']),
    'STARMIE':      (None, [60, 75, 85, 115, 100, 85], ['ILLUMINATE', 'NATURAL_CURE', 'ANALYTIC']),
    'STARMIE_MEGA': (None, [60, 100, 105, 120, 130, 105], ['HUGE_POWER'] * 3),
})

fam('Pantimos-Reihe: Pantimos ist ein Sp.-Verteidiger mit Schutzschilden, Galar-Pantimos und Pantifrost Eis/Psycho.', {
    'MIME_JR':       (None, [20, 25, 45, 60, 70, 90], ['SOUNDPROOF', 'FILTER', 'TECHNICIAN']),
    'MR_MIME':       (None, [50, 45, 75, 95, 105, 125], ['SOUNDPROOF', 'FILTER', 'TECHNICIAN']),
    'MR_MIME_GALAR': (None, [50, 65, 65, 100, 90, 90], ['VITAL_SPIRIT', 'SCREEN_CLEANER', 'ICE_BODY']),
    'MR_RIME':       (None, [80, 85, 75, 70, 110, 100], ['TANGLED_FEET', 'SCREEN_CLEANER', 'ICE_BODY']),
})

fam('Sichlor-Reihe: Sichlor schnell, Scherox langsam und gepanzert, Axantor hart. Scharfkantig für die Klingen; die Stahl-Seele fällt weg.', {
    'SCYTHER':     (None, [70, 110, 80, 105, 55, 80], ['SWARM', 'TECHNICIAN', 'SHARPNESS']),
    'SCIZOR':      (None, [70, 130, 100, 65, 55, 80], ['SWARM', 'TECHNICIAN', 'LIGHT_METAL']),
    'SCIZOR_MEGA': (None, [70, 150, 140, 75, 65, 100], ['TECHNICIAN'] * 3),
    'KLEAVOR':     (None, [70, 135, 95, 85, 45, 70], ['SWARM', 'SHEER_FORCE', 'SHARPNESS']),
})

fam('Kussilla-Reihe: Rossana ist ein schneller Sonder-Angreifer.', {
    'SMOOCHUM': (None, [45, 30, 15, 65, 85, 65], ['OBLIVIOUS', 'FOREWARN', 'HYDRATION']),
    'JYNX':     (None, [70, 50, 45, 100, 120, 95], ['OBLIVIOUS', 'FOREWARN', 'DRY_SKIN']),
})

fam('Elekid-Reihe: Elevoltek bleibt Elektro/Kampf (Donnerfaust-Schläger).', {
    'ELEKID':     (None, [45, 63, 37, 95, 65, 55], ['STATIC', 'LIVE_WIRE', 'VITAL_SPIRIT']),
    'ELECTABUZZ': (None, [65, 83, 57, 105, 95, 85], ['STATIC', 'LIVE_WIRE', 'VITAL_SPIRIT']),
    'ELECTIVIRE': (None, [75, 123, 67, 95, 95, 85], ['MOTOR_DRIVE', 'LIVE_WIRE', 'VITAL_SPIRIT']),
})

fam('Magby-Reihe: Magbrant bleibt Feuer/Stahl. Seine Arme sind Kanonen, wie bei Turtok; dazu Kanonier.', {
    'MAGBY':     (None, [45, 75, 37, 83, 70, 55], ['FLAME_BODY', 'FIERY_WILL', 'VITAL_SPIRIT']),
    'MAGMAR':    (None, [65, 95, 57, 93, 100, 85], ['FLAME_BODY', 'FIERY_WILL', 'VITAL_SPIRIT']),
    'MAGMORTAR': (None, [75, 95, 67, 83, 125, 95], ['FLAME_BODY', 'FIERY_WILL', 'CANNONEER']),
})

fam('Pinsir: Käfer/Kampf bleibt (Hirschkäfer-Ringer). Die Original-Fähigkeiten Scherenmacht, Überbrückung und Hochmut kehren zurück.', {
    'PINSIR':      (None, [70, 125, 100, 85, 55, 70], ['HYPER_CUTTER', 'MOLD_BREAKER', 'MOXIE']),
    'PINSIR_MEGA': (None, [70, 155, 120, 105, 65, 90], ['AERILATE'] * 3),
})

fam('Tauros: wird wieder reiner Normal-Typ (Boden passte nicht). Die Paldea-Formen bleiben Kampf, Kampf/Feuer und Kampf/Wasser.', {
    'TAUROS':               (('NORMAL',), [75, 100, 95, 110, 40, 70], ['INTIMIDATE', 'ANGER_POINT', 'SHEER_FORCE']),
    'TAUROS_PALDEA_COMBAT': (None, [75, 110, 105, 100, 30, 70], ['INTIMIDATE', 'ANGER_POINT', 'CUD_CHEW']),
    'TAUROS_PALDEA_BLAZE':  (None, [75, 110, 105, 100, 30, 70], ['INTIMIDATE', 'ANGER_POINT', 'CUD_CHEW']),
    'TAUROS_PALDEA_AQUA':   (None, [75, 110, 105, 100, 30, 70], ['INTIMIDATE', 'ANGER_POINT', 'CUD_CHEW']),
})

fam('Karpador-Reihe: Karpador hatte 149 Initiative, das ist zurück auf schwach. Garados bleibt Wasser/Drache. '
    'Wutmodus (Angriff steigt in Not) ersetzt Momentum, das dasselbe tat wie Hochmut.', {
    'MAGIKARP':      (None, [25, 15, 60, 80, 15, 25], ['SWIFT_SWIM', 'SWIFT_SWIM', 'RATTLED']),
    'GYARADOS':      (None, [95, 130, 80, 85, 50, 100], ['INTIMIDATE', 'RAGE_MODE', 'MOXIE']),
    'GYARADOS_MEGA': (None, [95, 155, 109, 81, 70, 130], ['MOLD_BREAKER'] * 3),
})

fam('Lapras: großer, ausgewogener Verteidiger. Lapras singt, deshalb Resonanz statt Psycho-Seele.', {
    'LAPRAS':      (None, [130, 85, 80, 60, 85, 95], ['WATER_ABSORB', 'SHELL_ARMOR', 'RESONANCE']),
    'LAPRAS_GMAX': (None, [130, 95, 100, 80, 115, 115], ['ICE_SCALES'] * 3),
})

fam('Ditto: unverändert schwach (es verwandelt sich ja). Letzte Bastion ergab keinen Sinn.', {
    'DITTO': (None, [48, 48, 48, 48, 48, 48], ['LIMBER', 'LIMBER', 'IMPOSTER']),
})

fam('Evoli-Reihe: Evoli zurück auf 325. Jede Entwicklung bekommt eine Typ-Fähigkeit statt doppelter Fähigkeiten und fremder Seelen. '
    'Flamara ist jetzt schneller (95 statt 65), dafür weniger Sp.-Verteidigung.', {
    'EEVEE':         (None, [55, 55, 50, 55, 45, 65], ['RUN_AWAY', 'ADAPTABILITY', 'ANTICIPATION']),
    'EEVEE_STARTER': (None, [75, 75, 70, 90, 75, 95], ['RUN_AWAY', 'ADAPTABILITY', 'ANTICIPATION']),
    'EEVEE_GMAX':    (None, [70, 90, 75, 95, 70, 85], ['ADAPTABILITY'] * 3),
    'VAPOREON':      (None, [130, 65, 60, 65, 110, 95], ['WATER_ABSORB', 'TIDAL_HEART', 'HYDRATION']),
    'JOLTEON':       (None, [65, 65, 60, 130, 110, 95], ['VOLT_ABSORB', 'LIVE_WIRE', 'QUICK_FEET']),
    'FLAREON':       (None, [65, 130, 60, 95, 95, 80], ['FLASH_FIRE', 'KINDLING', 'GUTS']),
    'ESPEON':        (None, [65, 65, 60, 110, 130, 95], ['SYNCHRONIZE', 'PSI_FOCUS', 'MAGIC_BOUNCE']),
    'UMBREON':       (None, [95, 65, 110, 65, 60, 130], ['SYNCHRONIZE', 'STUBBORN', 'INNER_FOCUS']),
    'LEAFEON':       (None, [65, 110, 130, 95, 60, 65], ['LEAF_GUARD', 'VERDANT_HEART', 'CHLOROPHYLL']),
    'GLACEON':       (None, [65, 60, 110, 65, 130, 95], ['SNOW_CLOAK', 'FROST_HEART', 'ICE_BODY']),
    'SYLVEON':       (None, [95, 65, 65, 60, 110, 130], ['CUTE_CHARM', 'FAE_HEART', 'PIXILATE']),
})

fam('Porygon-Reihe: digitale Sonder-Angreifer, zurück zu den Original-Verteilungen.', {
    'PORYGON':   (None, [65, 60, 70, 40, 85, 75], ['TRACE', 'DOWNLOAD', 'ANALYTIC']),
    'PORYGON2':  (None, [85, 80, 90, 60, 105, 95], ['TRACE', 'DOWNLOAD', 'ANALYTIC']),
    'PORYGON_Z': (None, [85, 80, 70, 90, 135, 75], ['ADAPTABILITY', 'DOWNLOAD', 'ANALYTIC']),
})

fam('Fossilien: Amoroso speziell und gepanzert, Kabutops physisch mit Klingen (Scharfkantig). Aerodactyl sehr schnell.', {
    'OMANYTE':         (None, [35, 40, 100, 35, 90, 55], ['SWIFT_SWIM', 'SHELL_ARMOR', 'WEAK_ARMOR']),
    'OMASTAR':         (None, [75, 60, 125, 55, 115, 75], ['SWIFT_SWIM', 'SHELL_ARMOR', 'WEAK_ARMOR']),
    'KABUTO':          (None, [30, 80, 90, 55, 55, 45], ['SWIFT_SWIM', 'BATTLE_ARMOR', 'WEAK_ARMOR']),
    'KABUTOPS':        (None, [65, 120, 105, 85, 55, 75], ['SWIFT_SWIM', 'SHARPNESS', 'WEAK_ARMOR']),
    'AERODACTYL':      (None, [80, 105, 65, 130, 60, 75], ['ROCK_HEAD', 'PRESSURE', 'UNNERVE']),
    'AERODACTYL_MEGA': (None, [80, 135, 85, 150, 70, 95], ['TOUGH_CLAWS'] * 3),
})

fam('Mampfaxo-Reihe: Relaxo ist der dicke Spezial-Verteidiger. Völlerei kehrt als versteckte Fähigkeit zurück; die Boden-Seele fällt weg. '
    'Seine Mega-Form bekommt Ausdauer statt Läutersalz.', {
    'MUNCHLAX':     (None, [135, 85, 40, 5, 40, 85], ['PICKUP', 'THICK_FAT', 'GLUTTONY']),
    'SNORLAX':      (None, [160, 110, 65, 30, 65, 110], ['IMMUNITY', 'THICK_FAT', 'GLUTTONY']),
    'SNORLAX_GMAX': (None, [170, 145, 100, 30, 70, 125], ['STAMINA'] * 3),
})

fam('Legendäre Vögel: Original-Verteilungen und ihre eigenen Tourmaline-Fähigkeiten bleiben.', {
    'ARTICUNO':       (None, [90, 85, 100, 85, 95, 125], None),
    'ARTICUNO_GALAR': (None, [90, 85, 85, 95, 125, 100], None),
    'ZAPDOS':         (None, [90, 90, 85, 100, 125, 90], None),
    'ZAPDOS_GALAR':   (None, [90, 125, 90, 100, 85, 90], None),
    'MOLTRES':        (None, [90, 100, 90, 90, 125, 85], None),
    'MOLTRES_GALAR':  (None, [90, 85, 90, 90, 100, 125], None),
})

fam('Dratini-Reihe: zurück zu den Original-Werten (Dratini hatte 360, mehr als manche Endstufe).', {
    'DRATINI':       (None, [41, 64, 45, 50, 50, 50], ['SHED_SKIN', 'SKY_LORD', 'MARVEL_SCALE']),
    'DRAGONAIR':     (None, [61, 84, 65, 70, 70, 70], ['SHED_SKIN', 'SKY_LORD', 'MARVEL_SCALE']),
    'DRAGONITE':     (None, [91, 134, 95, 80, 100, 100], ['INNER_FOCUS', 'SKY_LORD', 'MULTISCALE']),
    'DRAGONITE_MEGA': (None, [91, 124, 115, 100, 145, 125], ['MULTISCALE'] * 3),
})

fam('Mewtu: wieder reiner Psycho-Typ, nur Mega-Mewtu X ist Psycho/Kampf. Mega-Mewtu X bekommt Brachialkraft (physische Attacken stärker), '
    'Mega-Mewtu Y Arkankraft (Spezial-Attacken stärker) statt Insomnia.', {
    'MEWTWO':        (('PSYCHIC',), [106, 110, 90, 130, 154, 90], ['PSI_OVERLORD', 'PRESSURE', 'UNNERVE']),
    'MEWTWO_MEGA_X': (('PSYCHIC', 'FIGHTING'), [106, 190, 100, 130, 154, 100], ['BRUTE_FORCE'] * 3),
    'MEWTWO_MEGA_Y': (('PSYCHIC',), [106, 150, 70, 140, 194, 120], ['ARCANE_POWER'] * 3),
})

fam('Mew: kann jede Attacke lernen, deshalb Wandlungskunst als versteckte Fähigkeit.', {
    'MEW': (None, [100, 100, 100, 100, 100, 100], ['ORIGIN_GENE', 'SYNCHRONIZE', 'PROTEAN']),
})
