# Tourmaline: hand-made rework of every Gen 4 Pokemon (and its forms). Same format as gen1.py:
#   NAME: (types or None = keep, [HP, Atk, Def, Speed, SpAtk, SpDef], [ability 1, ability 2, hidden] or None = keep)

FAMILIES = []


def fam(note, members):
    FAMILIES.append((note, members))


fam('Chelast-Reihe: Chelterrar bleibt Pflanze/Boden, langsamer physischer Panzer.', {
    'TURTWIG':  (None, [55, 68, 64, 31, 45, 55], ['OVERGROW', 'VERDANT_HEART', 'SHELL_ARMOR']),
    'GROTLE':   (None, [75, 89, 85, 36, 55, 65], ['OVERGROW', 'VERDANT_HEART', 'SHELL_ARMOR']),
    'TORTERRA': (None, [95, 109, 105, 56, 75, 85], ['OVERGROW', 'VERDANT_HEART', 'SHELL_ARMOR']),
})

fam('Panflam-Reihe: Panferno bleibt Feuer/Kampf, schneller Misch-Angreifer mit Faust-Fähigkeiten.', {
    'CHIMCHAR':  (None, [44, 58, 44, 61, 58, 44], ['BLAZE', 'MARTIAL_SPIRIT', 'IRON_FIST']),
    'MONFERNO':  (None, [64, 78, 52, 81, 78, 52], ['BLAZE', 'MARTIAL_SPIRIT', 'IRON_FIST']),
    'INFERNAPE': (None, [76, 104, 71, 108, 104, 71], ['BLAZE', 'MARTIAL_SPIRIT', 'IRON_FIST']),
})

fam('Plinfa-Reihe: Impoleon bleibt Wasser/Stahl, Sonder-Angreifer mit guter Verteidigung.', {
    'PIPLUP':   (None, [53, 51, 53, 40, 61, 56], ['TORRENT', 'FORGE_HEART', 'COMPETITIVE']),
    'PRINPLUP': (None, [64, 66, 68, 50, 81, 76], ['TORRENT', 'FORGE_HEART', 'COMPETITIVE']),
    'EMPOLEON': (None, [84, 86, 88, 60, 111, 101], ['TORRENT', 'FORGE_HEART', 'COMPETITIVE']),
})

fam('Staralili-Reihe: Staraptor ist ein harter physischer Flieger, nah an den Original-Werten.', {
    'STARLY':         (None, [40, 55, 30, 60, 30, 30], ['KEEN_EYE', 'SKY_LORD', 'RECKLESS']),
    'STARAVIA':       (None, [55, 75, 50, 80, 40, 40], ['INTIMIDATE', 'SKY_LORD', 'RECKLESS']),
    'STARAPTOR':      (None, [85, 120, 70, 100, 50, 60], ['INTIMIDATE', 'SKY_LORD', 'RECKLESS']),
    'STARAPTOR_MEGA': (None, [85, 150, 90, 120, 50, 90], None),
})

fam('Bidiza-Reihe: Bidifas bleibt Normal/Wasser (der Biber), Allrounder für frühe Routen.', {
    'BIDOOF':  (None, [59, 45, 40, 31, 35, 40], ['SIMPLE', 'UNAWARE', 'MOODY']),
    'BIBAREL': (None, [85, 90, 70, 70, 55, 70], ['SIMPLE', 'UNAWARE', 'MOODY']),
})

fam('Zirpurze-Reihe: Zirpeise bleibt Käfer/Klang (Geigen-Grille), schneller physischer Angreifer. Techniker statt der Stahl-Seele.', {
    'KRICKETOT':  (None, [45, 35, 45, 30, 30, 45], ['SHED_SKIN', 'CRESCENDO', 'RUN_AWAY']),
    'KRICKETUNE': (None, [80, 110, 55, 90, 60, 60], ['SWARM', 'CRESCENDO', 'TECHNICIAN']),
})

fam('Sheinux-Reihe: Luxtra bleibt Elektro/Unlicht, physischer Angreifer.', {
    'SHINX':  (None, [45, 65, 34, 45, 40, 34], ['RIVALRY', 'INTIMIDATE', 'GUTS']),
    'LUXIO':  (None, [60, 85, 49, 60, 60, 49], ['RIVALRY', 'INTIMIDATE', 'GUTS']),
    'LUXRAY': (None, [80, 120, 79, 70, 95, 79], ['RIVALRY', 'INTIMIDATE', 'NIGHT_FURY']),
})

fam('Fossilien: Rameidon ist eine extreme Angriffs-Kanone, Bollterus ein extremer Panzer (Original-Werte).', {
    'CRANIDOS':  (None, [67, 125, 40, 58, 30, 30], ['MOLD_BREAKER', 'BEDROCK', 'SHEER_FORCE']),
    'RAMPARDOS': (None, [97, 165, 60, 58, 65, 50], ['MOLD_BREAKER', 'BEDROCK', 'SHEER_FORCE']),
    'SHIELDON':  (None, [30, 42, 118, 30, 42, 88], ['STURDY', 'STURDY_SHELL', 'SOUNDPROOF']),
    'BASTIODON': (None, [60, 52, 168, 30, 47, 138], ['STURDY', 'STURDY_SHELL', 'SOUNDPROOF']),
})

fam('Burmy-Reihe: Burmy-Formen sind kleine Kokons, Burmadame je nach Umhang Sp.-Verteidiger (Pflanze), physischer Panzer (Sand) oder Allrounder (Lumpen).', {
    'BURMY_PLANT':    (None, [45, 35, 55, 40, 35, 55], None),
    'BURMY_SANDY':    (None, [45, 35, 55, 40, 35, 55], None),
    'BURMY_TRASH':    (None, [45, 35, 55, 40, 35, 55], None),
    'WORMADAM_PLANT': (None, [70, 60, 95, 40, 90, 115], None),
    'WORMADAM_SANDY': (None, [70, 90, 115, 40, 60, 95], None),
    'WORMADAM_TRASH': (None, [70, 75, 105, 40, 75, 105], None),
})

fam('Wadribie-Reihe: Honweisel ist eine langsame Verteidigerin.', {
    'COMBEE':    (None, [40, 35, 45, 70, 35, 45], ['HONEY_GATHER', 'WIND_CATCHER', 'HUSTLE']),
    'VESPIQUEN': (None, [80, 85, 105, 45, 85, 105], ['PRESSURE', 'WIND_CATCHER', 'UNNERVE']),
})

fam('Pachirisu: wird wieder reines Elektro (Fee passte nicht), schneller Unterstützer ohne Entwicklung.', {
    'PACHIRISU': (('ELECTRIC',), [70, 50, 75, 105, 45, 95], ['RUN_AWAY', 'PICKUP', 'VOLT_ABSORB']),
})

fam('Bamelin-Reihe: Bojelin ist ein schneller physischer Schwimmer.', {
    'BUIZEL':   (None, [55, 65, 35, 85, 60, 30], ['SWIFT_SWIM', 'TIDAL_HEART', 'WATER_VEIL']),
    'FLOATZEL': (None, [85, 105, 55, 115, 85, 50], ['SWIFT_SWIM', 'TIDAL_HEART', 'WATER_VEIL']),
})

fam('Kikugi-Reihe: Kinoso ist ein schneller Sonnen-Angreifer, beide Formen gleich stark.', {
    'CHERUBI':          (None, [45, 35, 45, 35, 62, 53], ['CHLOROPHYLL', 'LEAF_CATCHER', 'SOLAR_CHARGE']),
    'CHERRIM_OVERCAST': (None, [75, 60, 75, 90, 100, 80], None),
    'CHERRIM_SUNSHINE': (None, [75, 60, 75, 90, 100, 80], None),
})

fam('Schalellos-Reihe: Gastrodon ist ein dicker Verteidiger mit Sturmsog.', {
    'SHELLOS_WEST':   (None, [76, 48, 48, 34, 57, 62], None),
    'SHELLOS_EAST':   (None, [76, 48, 48, 34, 57, 62], None),
    'GASTRODON_WEST': (None, [115, 80, 75, 40, 95, 90], None),
    'GASTRODON_EAST': (None, [115, 80, 75, 40, 95, 90], None),
})

fam('Driftlon-Reihe: Drifzepeli ist ein KP-Riese, nah an den Original-Werten.', {
    'DRIFLOON': (None, [90, 50, 34, 70, 60, 44], None),
    'DRIFBLIM': (None, [150, 80, 44, 80, 90, 54], None),
})

fam('Haspiror-Reihe: Schlapor bleibt Normal/Kampf (wie seine Mega-Form), schneller physischer Angreifer.', {
    'BUNEARY':      (None, [55, 66, 44, 85, 44, 56], ['RUN_AWAY', 'KLUTZ', 'LIMBER']),
    'LOPUNNY':      (None, [70, 90, 85, 110, 55, 95], ['CUTE_CHARM', 'FIRST_STRIKE', 'LIMBER']),
    'LOPUNNY_MEGA': (None, [70, 140, 95, 135, 55, 110], None),
})

fam('Charmian-Reihe: Shnurgarst wird wieder reines Normal (Unlicht passte nicht), schneller physischer Angreifer.', {
    'GLAMEOW': (None, [49, 55, 42, 85, 42, 37], ['LIMBER', 'OWN_TEMPO', 'KEEN_EYE']),
    'PURUGLY': (('NORMAL',), [85, 90, 70, 110, 55, 65], ['THICK_FAT', 'OWN_TEMPO', 'DEFIANT']),
})

fam('Skunkapuh-Reihe: Skuntank ist ein dicker physischer Angreifer.', {
    'STUNKY':   (None, [63, 63, 47, 74, 41, 41], ['STENCH', 'AFTERMATH', 'KEEN_EYE']),
    'SKUNTANK': (None, [103, 93, 67, 84, 71, 61], ['STENCH', 'AFTERMATH', 'KEEN_EYE']),
})

fam('Bronzel-Reihe: Bronzong ist ein Panzer auf beiden Seiten (Original-Werte).', {
    'BRONZOR':  (None, [57, 24, 86, 23, 24, 86], ['LEVITATE', 'HEATPROOF', 'HEAVY_METAL']),
    'BRONZONG': (None, [67, 89, 116, 33, 79, 116], ['LEVITATE', 'HEATPROOF', 'HEAVY_METAL']),
})

fam('Plaudagei: bleibt Klang/Flug (der Papagei), schneller Klang-Angreifer ohne Entwicklung.', {
    'CHATOT': (None, [80, 60, 55, 105, 110, 60], ['KEEN_EYE', 'TANGLED_FEET', 'BIG_PECKS']),
})

fam('Kryppuk: zurück zu den Original-Werten.', {
    'SPIRITOMB': (None, [50, 92, 108, 35, 92, 108], ['PRESSURE', 'AMBUSHER', 'INFILTRATOR']),
})

fam('Kaumalat-Reihe: zurück zu den Original-Werten (Kaumalat hatte 360). Die Megas bleiben.', {
    'GIBLE':           (None, [58, 70, 45, 42, 40, 45], ['SAND_VEIL', 'BEDROCK_POWER', 'ROUGH_SKIN']),
    'GABITE':          (None, [68, 90, 65, 82, 50, 55], ['SAND_VEIL', 'BEDROCK_POWER', 'ROUGH_SKIN']),
    'GARCHOMP':        (None, [108, 130, 95, 102, 80, 85], ['SAND_VEIL', 'BEDROCK_POWER', 'ROUGH_SKIN']),
    'GARCHOMP_MEGA':   (None, [108, 170, 115, 92, 120, 95], None),
    'GARCHOMP_MEGA_Z': (None, [108, 130, 85, 151, 141, 85], None),
})

fam('Riolu-Reihe: Lucario ist ein schneller Misch-Angreifer. Redlichkeit statt der Psycho-Seele.', {
    'RIOLU':          (None, [40, 70, 40, 60, 35, 40], ['STEADFAST', 'INNER_FOCUS', 'PRANKSTER']),
    'LUCARIO':        (None, [70, 110, 70, 90, 115, 70], ['STEADFAST', 'INNER_FOCUS', 'JUSTIFIED']),
    'LUCARIO_MEGA':   (None, [70, 145, 88, 112, 140, 70], None),
    'LUCARIO_MEGA_Z': (None, [70, 100, 70, 151, 164, 70], None),
})

fam('Hippopotas-Reihe: Hippoterus ist ein Sand-Panzer (Original-Werte).', {
    'HIPPOPOTAS': (None, [68, 72, 78, 32, 38, 42], ['SAND_STREAM', 'LANDSLIDE', 'SAND_FORCE']),
    'HIPPOWDON':  (None, [108, 112, 118, 47, 68, 72], ['SAND_STREAM', 'LANDSLIDE', 'SAND_FORCE']),
})

fam('Pionskora-Reihe: Piondragi bleibt Gift/Unlicht, physischer Panzer.', {
    'SKORUPI': (None, [40, 50, 90, 65, 30, 55], ['BATTLE_ARMOR', 'SNIPER', 'KEEN_EYE']),
    'DRAPION': (None, [70, 90, 110, 95, 60, 75], ['BATTLE_ARMOR', 'SNIPER', 'KEEN_EYE']),
})

fam('Glibunkel-Reihe: Toxiquak ist ein Misch-Angreifer (Original-Werte).', {
    'CROAGUNK':  (None, [48, 61, 40, 50, 61, 40], ['ANTICIPATION', 'DRY_SKIN', 'POISON_TOUCH']),
    'TOXICROAK': (None, [83, 106, 65, 85, 86, 65], ['ANTICIPATION', 'DRY_SKIN', 'POISON_TOUCH']),
})

fam('Venuflibis: physischer Angreifer ohne Entwicklung.', {
    'CARNIVINE': (None, [80, 110, 80, 50, 80, 80], ['LEVITATE', 'LEAF_CATCHER', 'REGROWTH']),
})

fam('Finneon-Reihe: Lumineon ist ein schneller Unterstützer.', {
    'FINNEON':  (None, [49, 49, 56, 66, 49, 61], ['SWIFT_SWIM', 'STORM_DRAIN', 'WATER_VEIL']),
    'LUMINEON': (None, [75, 70, 80, 95, 70, 90], ['SWIFT_SWIM', 'STORM_DRAIN', 'WATER_VEIL']),
})

fam('Shnebedeck-Reihe: Rexblisar ist ein langsamer Misch-Angreifer mit Hagelalarm.', {
    'SNOVER':         (None, [60, 62, 50, 40, 62, 60], ['SNOW_WARNING', 'FROST_HEART', 'SOUNDPROOF']),
    'ABOMASNOW':      (None, [95, 100, 80, 60, 95, 85], ['SNOW_WARNING', 'FROST_HEART', 'SOUNDPROOF']),
    'ABOMASNOW_MEGA': (None, [95, 135, 110, 30, 135, 110], None),
})

fam('Rotom: alle Formen bleiben wie gehabt (die Geräte-Formen und die neue Musikbox-Form sind schon abgestimmt).', {
    'ROTOM':         (None, [56, 52, 89, 106, 112, 89], None),
    'ROTOM_HEAT':    (None, [45, 53, 117, 87, 110, 112], None),
    'ROTOM_WASH':    (None, [45, 53, 117, 87, 110, 112], None),
    'ROTOM_FROST':   (None, [45, 53, 117, 87, 110, 112], None),
    'ROTOM_FAN':     (None, [45, 53, 117, 87, 110, 112], None),
    'ROTOM_MOW':     (None, [45, 53, 117, 87, 110, 112], None),
    'ROTOM_JUKEBOX': (None, [45, 53, 117, 87, 110, 112], None),
})

fam('Seen-Trio, Dialga, Palkia, Giratina, Cresselia, Regigigas, Manaphy, Darkrai, Shaymin: Werte und eigene Tourmaline-Fähigkeiten bleiben.', {
    'UXIE':             (None, [75, 75, 130, 95, 75, 130], None),
    'MESPRIT':          (None, [80, 105, 105, 80, 105, 105], None),
    'AZELF':            (None, [75, 125, 70, 115, 125, 70], None),
    'DIALGA':           (None, [100, 120, 120, 90, 150, 100], None),
    'DIALGA_ORIGIN':    (None, [100, 100, 120, 90, 150, 120], None),
    'PALKIA':           (None, [90, 120, 100, 100, 150, 120], None),
    'PALKIA_ORIGIN':    (None, [90, 100, 100, 120, 150, 120], None),
    'REGIGIGAS':        (None, [110, 160, 110, 100, 80, 110], None),
    'GIRATINA_ALTERED': (None, [150, 100, 120, 90, 100, 120], None),
    'GIRATINA_ORIGIN':  (None, [150, 120, 100, 90, 120, 100], None),
    'CRESSELIA':        (None, [120, 70, 110, 85, 75, 120], None),
    'MANAPHY':          (None, [100, 100, 100, 100, 100, 100], None),
    'DARKRAI':          (None, [70, 90, 90, 125, 135, 90], None),
    'SHAYMIN_LAND':     (None, [100, 100, 100, 100, 100, 100], None),
    'SHAYMIN_SKY':      (None, [100, 103, 75, 127, 120, 75], None),
})

fam('Heatran und Mega-Darkrai: Bei beiden Megas waren Fähigkeiten-Slots leer. Mega-Heatran bekommt dreimal Magmakern (Heatrans eigene Fähigkeit), '
    'Mega-Darkrai dreimal Albtraumherr (Darkrais eigene Fähigkeit).', {
    'HEATRAN':      (None, [91, 90, 106, 77, 130, 106], None),
    'HEATRAN_MEGA': (None, [91, 120, 106, 67, 175, 141], ['MAGMA_CORE'] * 3),
    'DARKRAI_MEGA': (None, [70, 120, 130, 85, 165, 130], ['NIGHTMARE_LORD'] * 3),
})

fam('Phione: hatte 580, so viel wie ein Legendäres. Es ist aber der kleine Verwandte von Manaphy; jetzt 520.', {
    'PHIONE': (None, [90, 80, 85, 90, 85, 90], ['HYDRATION', 'RIPTIDE', 'TIDAL_HEART']),
})
