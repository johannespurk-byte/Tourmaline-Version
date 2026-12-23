# Tourmaline: hand-made rework of every Gen 3 Pokemon (and its forms). Same format as gen1.py:
#   NAME: (types or None = keep, [HP, Atk, Def, Speed, SpAtk, SpDef], [ability 1, ability 2, hidden] or None = keep)

FAMILIES = []


def fam(note, members):
    FAMILIES.append((note, members))


fam('Geckarbor-Reihe: Gewaldro bleibt Pflanze/Drache (passt zur Mega-Form), sehr schneller Misch-Angreifer. '
    'Scharfkantig (Schneid-Attacken wie Laubklinge stärker) statt Blattfänger.', {
    'TREECKO':       (None, [40, 45, 35, 70, 65, 55], ['OVERGROW', 'SHARPNESS', 'UNBURDEN']),
    'GROVYLE':       (None, [50, 65, 45, 95, 85, 65], ['OVERGROW', 'SHARPNESS', 'UNBURDEN']),
    'SCEPTILE':      (None, [70, 85, 65, 120, 105, 85], ['OVERGROW', 'SHARPNESS', 'UNBURDEN']),
    'SCEPTILE_MEGA': (None, [70, 110, 75, 145, 145, 85], None),
})

fam('Flemmli-Reihe: Lohgock ist ein physischer Kämpfer mit Tritten. Achtlos (Rückstoß-Attacken wie Turmkick stärker) statt Donnerfaust; '
    'Temposchub bleibt versteckt.', {
    'TORCHIC':       (None, [45, 60, 40, 45, 70, 50], ['BLAZE', 'RECKLESS', 'SPEED_BOOST']),
    'COMBUSKEN':     (None, [60, 85, 60, 55, 85, 60], ['BLAZE', 'RECKLESS', 'SPEED_BOOST']),
    'BLAZIKEN':      (None, [80, 120, 70, 80, 110, 70], ['BLAZE', 'RECKLESS', 'SPEED_BOOST']),
    'BLAZIKEN_MEGA': (None, [80, 160, 80, 100, 130, 80], None),
})

fam('Hydropi-Reihe: Sumpex ist ein robuster physischer Angreifer.', {
    'MUDKIP':        (None, [50, 70, 50, 40, 50, 50], ['TORRENT', 'BEDROCK_POWER', 'DAMP']),
    'MARSHTOMP':     (None, [70, 85, 70, 50, 60, 70], ['TORRENT', 'BEDROCK_POWER', 'DAMP']),
    'SWAMPERT':      (None, [100, 110, 90, 60, 85, 90], ['TORRENT', 'BEDROCK_POWER', 'DAMP']),
    'SWAMPERT_MEGA': (None, [100, 150, 110, 70, 95, 110], None),
})

fam('Fiffyen-Reihe: Magnayen wird wieder reines Unlicht (Kampf passte nicht), physischer Angreifer mit Einschüchterung.', {
    'POOCHYENA': (None, [45, 65, 40, 50, 30, 35], ['RUN_AWAY', 'QUICK_FEET', 'RATTLED']),
    'MIGHTYENA': (('DARK',), [80, 105, 75, 85, 60, 70], ['INTIMIDATE', 'QUICK_FEET', 'MOXIE']),
})

fam('Zigzachs-Reihe: Geradaks wird wieder reines Normal (Boden passte nicht), schneller Allrounder. Die Galar-Formen bleiben Unlicht/Normal.', {
    'ZIGZAGOON':       (None, [40, 35, 45, 65, 30, 45], ['PICKUP', 'GLUTTONY', 'QUICK_FEET']),
    'LINOONE':         (('NORMAL',), [80, 75, 65, 105, 50, 65], ['PICKUP', 'GLUTTONY', 'QUICK_FEET']),
    'ZIGZAGOON_GALAR': (None, [40, 35, 45, 65, 30, 45], ['PICKUP', 'GLUTTONY', 'QUICK_FEET']),
    'LINOONE_GALAR':   (None, [78, 70, 61, 100, 50, 61], ['PICKUP', 'GLUTTONY', 'QUICK_FEET']),
    'OBSTAGOON':       (None, [93, 95, 101, 95, 60, 81], ['RECKLESS', 'GUTS', 'DEFIANT']),
})

fam('Waumpel-Reihe: Papinella wird Käfer/Flug (Fee passte nicht) und tanzt mit Tanzfieber; Pudox ist ein Sp.-Verteidiger.', {
    'WURMPLE':   (None, [50, 45, 40, 30, 25, 35], ['SHIELD_DUST', 'RUN_AWAY', 'SHIELD_DUST']),
    'SILCOON':   (None, [55, 35, 65, 25, 25, 40], ['SHED_SKIN', 'STURDY_SHELL', 'SHED_SKIN']),
    'BEAUTIFLY': (('BUG', 'FLYING'), [70, 55, 55, 95, 115, 70], ['SWARM', 'DANCE_FEVER', 'RIVALRY']),
    'CASCOON':   (None, [55, 35, 65, 25, 25, 40], ['SHED_SKIN', 'STURDY_SHELL', 'SHED_SKIN']),
    'DUSTOX':    (None, [75, 50, 85, 65, 55, 130], ['SHIELD_DUST', 'TOXIN_SPINES', 'COMPOUND_EYES']),
})

fam('Loturzel-Reihe: Kappalores ist ein Sp.-Verteidiger im Regen. Es tanzt gern, deshalb Tanzfieber statt Tempomacher.', {
    'LOTAD':    (None, [45, 35, 40, 40, 50, 60], ['SWIFT_SWIM', 'RAIN_DISH', 'OWN_TEMPO']),
    'LOMBRE':   (None, [65, 50, 55, 60, 65, 75], ['SWIFT_SWIM', 'RAIN_DISH', 'OWN_TEMPO']),
    'LUDICOLO': (None, [85, 70, 75, 75, 100, 110], ['SWIFT_SWIM', 'RAIN_DISH', 'DANCE_FEVER']),
})

fam('Samurzel-Reihe: Tengulist ist ein Misch-Angreifer mit Windreiter.', {
    'SEEDOT':  (None, [50, 55, 55, 35, 30, 35], ['CHLOROPHYLL', 'EARLY_BIRD', 'PICKPOCKET']),
    'NUZLEAF': (None, [70, 80, 50, 65, 60, 45], ['CHLOROPHYLL', 'EARLY_BIRD', 'PICKPOCKET']),
    'SHIFTRY': (None, [90, 110, 60, 85, 100, 60], ['CHLOROPHYLL', 'WIND_RIDER', 'PICKPOCKET']),
})

fam('Schwalbini-Reihe: Schwalboss ist ein sehr schneller physischer Flieger mit Adrenalin.', {
    'TAILLOW': (None, [40, 55, 30, 85, 30, 30], ['GUTS', 'PURE_FORCE', 'SCRAPPY']),
    'SWELLOW': (None, [70, 95, 60, 125, 55, 55], ['GUTS', 'PURE_FORCE', 'SCRAPPY']),
})

fam('Wingull-Reihe: Pelipper ist ein Regen-Verteidiger mit Niesel.', {
    'WINGULL':  (None, [40, 30, 30, 85, 55, 30], ['KEEN_EYE', 'HYDRATION', 'RAIN_DISH']),
    'PELIPPER': (None, [65, 50, 105, 65, 100, 75], ['KEEN_EYE', 'DRIZZLE', 'RAIN_DISH']),
})

fam('Trasla-Reihe: Guardevoir speziell, Galagladi physisch. Guardevoir verliert die Flug-Seele und bekommt Telepathie zurück.', {
    'RALTS':          (None, [35, 30, 30, 45, 55, 45], ['SYNCHRONIZE', 'TRACE', 'TELEPATHY']),
    'KIRLIA':         (None, [50, 40, 40, 60, 80, 70], ['SYNCHRONIZE', 'TRACE', 'TELEPATHY']),
    'GARDEVOIR':      (None, [70, 65, 65, 85, 125, 115], ['SYNCHRONIZE', 'TRACE', 'TELEPATHY']),
    'GARDEVOIR_MEGA': (None, [70, 85, 65, 105, 165, 135], None),
    'GALLADE':        (None, [70, 125, 65, 85, 65, 115], ['STEADFAST', 'SHARPNESS', 'JUSTIFIED']),
    'GALLADE_MEGA':   (None, [70, 165, 95, 110, 65, 120], None),
})

fam('Gehweiher-Reihe: Maskeregen bleibt Käfer/Wasser, Sonder-Angreifer im Regen.', {
    'SURSKIT':    (None, [40, 30, 32, 65, 50, 52], ['INTIMIDATE', 'STORM_MIND', 'UNNERVE']),
    'MASQUERAIN': (None, [75, 55, 65, 90, 110, 85], ['INTIMIDATE', 'STORM_MIND', 'UNNERVE']),
})

fam('Knilz-Reihe: Kapilz ist ein harter physischer Angreifer mit Aufheber.', {
    'SHROOMISH': (None, [60, 40, 60, 35, 40, 60], ['EFFECT_SPORE', 'POISON_HEAL', 'QUICK_FEET']),
    'BRELOOM':   (None, [65, 135, 85, 75, 60, 65], ['EFFECT_SPORE', 'POISON_HEAL', 'TECHNICIAN']),
})

fam('Bummelz-Reihe: zurück zu den Original-Werten. Letarking hatte im zweiten Slot eine Fähigkeit ohne Schnarchnase; '
    'mit 670 Summe und ohne Nachteil war es viel zu stark. Jetzt hat es nur Schnarchnase.', {
    'SLAKOTH':  (None, [60, 60, 60, 30, 35, 35], ['TRUANT', 'PURE_FORCE', 'FULL_VIGOR']),
    'VIGOROTH': (None, [80, 80, 80, 90, 55, 55], ['VITAL_SPIRIT', 'PURE_FORCE', 'FULL_VIGOR']),
    'SLAKING':  (None, [150, 160, 100, 100, 95, 65], ['TRUANT'] * 3),
})

fam('Nincada-Reihe: Ninjask zurück auf die Original-Werte. Ninjatom hatte im zweiten Slot eine andere Fähigkeit statt Wunderwache; '
    'mit 1 KP ist das sinnlos, jetzt hat es nur Wunderwache.', {
    'NINCADA':  (None, [31, 45, 90, 40, 30, 30], ['COMPOUND_EYES', 'MOMENTUM', 'RUN_AWAY']),
    'NINJASK':  (None, [61, 95, 45, 160, 50, 50], ['SPEED_BOOST', 'MOMENTUM', 'INFILTRATOR']),
    'SHEDINJA': (None, [1, 90, 45, 40, 30, 30], ['WONDER_GUARD'] * 3),
})

fam('Flurmel-Reihe: Krawumms bleibt Klang/Normal, dicker Klang-Angreifer. Rauflust statt der Drachen-Seele; Mega-Krawumms bleibt wie gerade eingebaut.', {
    'WHISMUR':      (None, [70, 55, 30, 30, 55, 30], ['SOUNDPROOF', 'CRESCENDO', 'RATTLED']),
    'LOUDRED':      (None, [84, 71, 43, 48, 71, 43], ['SOUNDPROOF', 'CRESCENDO', 'SCRAPPY']),
    'EXPLOUD':      (None, [110, 95, 65, 70, 100, 76], ['SOUNDPROOF', 'CRESCENDO', 'SCRAPPY']),
    'EXPLOUD_MEGA': (None, [126, 89, 89, 75, 144, 93], None),
})

fam('Makuhita-Reihe: Hariyama wird wieder reiner Kampf-Typ (Stahl passte nicht), dicker physischer Angreifer.', {
    'MAKUHITA': (None, [80, 70, 35, 25, 20, 35], ['THICK_FAT', 'GUTS', 'SHEER_FORCE']),
    'HARIYAMA': (('FIGHTING',), [144, 120, 60, 50, 40, 60], ['THICK_FAT', 'GUTS', 'SHEER_FORCE']),
})

fam('Nasgnet-Reihe: Voluminas ist ein Panzer auf beiden Seiten.', {
    'NOSEPASS':  (None, [30, 45, 135, 30, 45, 90], ['STURDY', 'MAGNET_PULL', 'SAND_FORCE']),
    'PROBOPASS': (None, [60, 55, 145, 40, 75, 150], ['STURDY', 'MAGNET_PULL', 'SAND_FORCE']),
})

fam('Eneco-Reihe: Enekoro wird wieder reines Normal (Fee passte nicht), schneller Allrounder.', {
    'SKITTY':   (None, [50, 45, 45, 50, 35, 35], ['CUTE_CHARM', 'NORMALIZE', 'WONDER_SKIN']),
    'DELCATTY': (('NORMAL',), [75, 75, 70, 100, 65, 75], ['CUTE_CHARM', 'NORMALIZE', 'WONDER_SKIN']),
})

fam('Zobiris und Flunkifer: Pokémon ohne Entwicklung, deshalb um 460. Ihre Megas liegen 100 darüber.', {
    'SABLEYE':      (None, [60, 85, 95, 55, 75, 90], ['KEEN_EYE', 'STALL', 'PRANKSTER']),
    'SABLEYE_MEGA': (None, [60, 95, 140, 25, 95, 145], None),
    'MAWILE':       (None, [65, 100, 100, 55, 60, 80], ['HYPER_CUTTER', 'INTIMIDATE', 'SHEER_FORCE']),
    'MAWILE_MEGA':  (None, [65, 120, 140, 55, 60, 120], None),
})

fam('Stollunior-Reihe: Stolloss ist ein extremer physischer Panzer. Schwermetall statt der Boden-Seele.', {
    'ARON':        (None, [50, 70, 100, 30, 40, 40], ['STURDY', 'ROCK_HEAD', 'HEAVY_METAL']),
    'LAIRON':      (None, [60, 90, 140, 40, 50, 50], ['STURDY', 'ROCK_HEAD', 'HEAVY_METAL']),
    'AGGRON':      (None, [70, 110, 180, 50, 60, 60], ['STURDY', 'ROCK_HEAD', 'HEAVY_METAL']),
    'AGGRON_MEGA': (None, [70, 140, 230, 50, 60, 80], None),
})

fam('Meditie-Reihe: Meditalis lebt von Mentalkraft (doppelter Angriff), deshalb bleibt der Grundwert für Angriff klein.', {
    'MEDITITE':      (None, [30, 40, 55, 60, 40, 55], ['PURE_POWER', 'INNER_CALM', 'TELEPATHY']),
    'MEDICHAM':      (None, [65, 65, 80, 85, 60, 80], ['PURE_POWER', 'INNER_CALM', 'TELEPATHY']),
    'MEDICHAM_MEGA': (None, [65, 100, 85, 105, 80, 100], None),
})

fam('Frizelbliz-Reihe: Voltenso ist ein schneller Sonder-Angreifer.', {
    'ELECTRIKE':      (None, [40, 45, 40, 65, 65, 40], ['STATIC', 'LIGHTNING_ROD', 'MINUS']),
    'MANECTRIC':      (None, [70, 75, 60, 105, 105, 60], ['STATIC', 'LIGHTNING_ROD', 'MINUS']),
    'MANECTRIC_MEGA': (None, [70, 75, 80, 135, 135, 80], None),
})

fam('Plusle und Minun: schnelle Unterstützer ohne Entwicklung, Plusle offensiver, Minun defensiver.', {
    'PLUSLE': (None, [65, 55, 45, 105, 95, 75], ['PLUS', 'CONDUCTOR', 'LIGHTNING_ROD']),
    'MINUN':  (None, [65, 45, 55, 105, 80, 90], ['MINUS', 'CONDUCTOR', 'VOLT_ABSORB']),
})

fam('Volbeat und Illumise: Partner-Paar, Volbeat physisch, Illumise speziell.', {
    'VOLBEAT':  (None, [65, 80, 75, 85, 45, 85], ['ILLUMINATE', 'LIVE_WIRE', 'PRANKSTER']),
    'ILLUMISE': (None, [65, 45, 75, 85, 80, 85], ['OBLIVIOUS', 'FAE_HEART', 'PRANKSTER']),
})

fam('Knospi-Reihe: Roserade ist ein schneller Sonder-Angreifer.', {
    'BUDEW':    (None, [40, 30, 35, 55, 50, 70], ['NATURAL_CURE', 'POISON_POINT', 'LEAF_GUARD']),
    'ROSELIA':  (None, [50, 60, 45, 65, 100, 80], ['NATURAL_CURE', 'POISON_POINT', 'LEAF_GUARD']),
    'ROSERADE': (None, [60, 70, 65, 90, 125, 105], ['NATURAL_CURE', 'POISON_POINT', 'TECHNICIAN']),
})

fam('Schluppuck-Reihe: Schlukwech ist ein dicker Verteidiger.', {
    'GULPIN': (None, [70, 43, 53, 40, 43, 53], ['LIQUID_OOZE', 'STICKY_HOLD', 'GLUTTONY']),
    'SWALOT': (None, [110, 75, 90, 55, 75, 90], ['LIQUID_OOZE', 'STICKY_HOLD', 'GLUTTONY']),
})

fam('Kanivanha-Reihe: Tohaido ist eine schnelle Glaskanone.', {
    'CARVANHA':      (None, [45, 90, 20, 65, 65, 20], ['ROUGH_SKIN', 'CRUSHING_GLARE', 'SPEED_BOOST']),
    'SHARPEDO':      (None, [75, 125, 45, 105, 95, 45], ['ROUGH_SKIN', 'CRUSHING_GLARE', 'SPEED_BOOST']),
    'SHARPEDO_MEGA': (None, [75, 145, 75, 115, 110, 70], None),
})

fam('Wailmer-Reihe: Wailord wird wieder reines Wasser (Boden passte nicht), riesige KP.', {
    'WAILMER': (None, [130, 70, 35, 60, 70, 35], ['WATER_VEIL', 'OBLIVIOUS', 'PRESSURE']),
    'WAILORD': (('WATER',), [170, 90, 45, 60, 90, 45], ['WATER_VEIL', 'OBLIVIOUS', 'PRESSURE']),
})

fam('Camaub-Reihe: Camerupt ist ein langsamer Sonder-Angreifer.', {
    'NUMEL':         (None, [60, 60, 40, 35, 65, 45], ['OBLIVIOUS', 'SIMPLE', 'OWN_TEMPO']),
    'CAMERUPT':      (None, [80, 100, 75, 40, 110, 80], ['MAGMA_ARMOR', 'SOLID_ROCK', 'ANGER_POINT']),
    'CAMERUPT_MEGA': (None, [80, 120, 105, 20, 150, 110], None),
})

fam('Qurtel: zurück zu den Original-Werten, Panzer mit Dürre.', {
    'TORKOAL': (None, [70, 85, 140, 20, 85, 70], ['WHITE_SMOKE', 'DROUGHT', 'SHELL_ARMOR']),
})

fam('Spoink-Reihe: Groink wird wieder reines Psycho (Fee passte nicht), Sp.-Verteidiger.', {
    'SPOINK':  (None, [60, 25, 35, 60, 70, 80], ['THICK_FAT', 'OWN_TEMPO', 'GLUTTONY']),
    'GRUMPIG': (('PSYCHIC',), [80, 45, 65, 80, 90, 110], ['THICK_FAT', 'OWN_TEMPO', 'GLUTTONY']),
})

fam('Pandir: wird wieder reines Normal (Klang passte nicht), schwankender Allrounder.', {
    'SPINDA': (('NORMAL',), [70, 70, 65, 65, 65, 65], ['OWN_TEMPO', 'DIZZY_TOUCH', 'CONTRARY']),
})

fam('Knacklion-Reihe: Libelldra ist ein schneller Misch-Angreifer. Vibrava und Libelldra hatten dreimal Schwebe; jetzt gibt es eine Wahl.', {
    'TRAPINCH': (None, [45, 100, 45, 10, 45, 45], ['HYPER_CUTTER', 'ARENA_TRAP', 'SHEER_FORCE']),
    'VIBRAVA':  (None, [50, 70, 50, 70, 50, 50], ['LEVITATE', 'SAND_RUSH', 'TINTED_LENS']),
    'FLYGON':   (None, [80, 100, 80, 100, 80, 80], ['LEVITATE', 'SAND_RUSH', 'WYRM_FURY']),
})

fam('Tuska-Reihe: Noktuska ist ein Misch-Angreifer.', {
    'CACNEA':   (None, [50, 85, 40, 35, 85, 40], ['SAND_VEIL', 'NIGHT_FURY', 'WATER_ABSORB']),
    'CACTURNE': (None, [70, 115, 60, 55, 115, 60], ['SAND_VEIL', 'NIGHT_FURY', 'WATER_ABSORB']),
})

fam('Wablu-Reihe: Altaria bleibt Drache/Fee (Wolkenflügel, passt zur Mega-Form), Sp.-Verteidiger.', {
    'SWABLU':       (None, [45, 40, 60, 50, 40, 75], ['NATURAL_CURE', 'WIND_CATCHER', 'CLOUD_NINE']),
    'ALTARIA':      (None, [75, 70, 90, 80, 70, 105], ['NATURAL_CURE', 'WIND_CATCHER', 'CLOUD_NINE']),
    'ALTARIA_MEGA': (None, [75, 110, 110, 80, 110, 105], None),
})

fam('Sengo und Vipitis: Rivalen ohne Entwicklung. Sengo bleibt Normal/Kampf, Vipitis Gift/Unlicht.', {
    'ZANGOOSE': (None, [75, 120, 60, 95, 60, 65], ['IMMUNITY', 'LAST_STAND', 'TOXIC_BOOST']),
    'SEVIPER':  (None, [75, 105, 60, 70, 100, 65], ['SHED_SKIN', 'TOXIC_RAGE', 'INFILTRATOR']),
})

fam('Lunastein und Sonnfel: Spiegel-Paar, Lunastein speziell, Sonnfel physisch.', {
    'LUNATONE': (None, [90, 55, 70, 75, 105, 85], ['LEVITATE', 'MIND_RUSH', 'RUBBLE_ARMOR']),
    'SOLROCK':  (None, [90, 105, 85, 75, 55, 70], ['LEVITATE', 'ROCK_CATCHER', 'PETRILATE']),
})

fam('Schmerbe-Reihe: Welsar wird wieder Wasser/Boden (der Erdbeben-Wels; Elektro passte nicht), dicker Verteidiger.', {
    'BARBOACH': (None, [50, 48, 43, 60, 46, 41], ['OBLIVIOUS', 'ANTICIPATION', 'HYDRATION']),
    'WHISCASH': (('WATER', 'GROUND'), [110, 78, 73, 60, 76, 71], ['OBLIVIOUS', 'ANTICIPATION', 'HYDRATION']),
})

fam('Krebscorps-Reihe: Krebutack ist ein harter physischer Angreifer.', {
    'CORPHISH':  (None, [43, 80, 65, 35, 50, 35], ['HYPER_CUTTER', 'SHELL_ARMOR', 'ADAPTABILITY']),
    'CRAWDAUNT': (None, [65, 130, 90, 60, 85, 60], ['HYPER_CUTTER', 'SHELL_ARMOR', 'ADAPTABILITY']),
})

fam('Puppance-Reihe: Lepumentas ist ein Verteidiger.', {
    'BALTOY':  (None, [40, 40, 55, 55, 40, 70], ['LEVITATE', 'SAND_ARMOR', 'SHOCK_ABSORBER']),
    'CLAYDOL': (None, [60, 70, 105, 75, 70, 120], ['LEVITATE', 'SAND_ARMOR', 'SHOCK_ABSORBER']),
})

fam('Fossilien: Wielie ist ein Sp.-Verteidiger, Armaldo ein physischer Angreifer.', {
    'LILEEP':  (None, [66, 41, 77, 23, 61, 87], ['SUCTION_CUPS', 'REGROWTH', 'STORM_DRAIN']),
    'CRADILY': (None, [86, 81, 97, 43, 81, 107], ['SUCTION_CUPS', 'REGROWTH', 'STORM_DRAIN']),
    'ANORITH': (None, [45, 95, 50, 75, 40, 50], ['BATTLE_ARMOR', 'BARRAGE', 'SWIFT_SWIM']),
    'ARMALDO': (None, [75, 125, 100, 45, 70, 80], ['BATTLE_ARMOR', 'BARRAGE', 'SWIFT_SWIM']),
})

fam('Barschwa-Reihe: Barschwa hatte 149 Initiative, das ist zurück auf schwach. Milotic bleibt Wasser/Fee (Schönheit), '
    'Sp.-Verteidiger. Charmebolzen statt der Drachen-Seele.', {
    'FEEBAS':  (None, [20, 15, 20, 80, 10, 55], ['SWIFT_SWIM', 'OBLIVIOUS', 'ADAPTABILITY']),
    'MILOTIC': (None, [95, 60, 79, 81, 100, 125], ['MARVEL_SCALE', 'COMPETITIVE', 'CUTE_CHARM']),
})

fam('Formeo: alle Wetter-Formen bleiben wie gehabt (eigene Tourmaline-Formen mit eigener Verteilung).', {
    'CASTFORM_NORMAL':  (None, [80, 70, 70, 90, 95, 70], None),
    'CASTFORM_SUNNY':   (None, [80, 70, 70, 90, 95, 70], None),
    'CASTFORM_RAINY':   (None, [80, 70, 70, 90, 95, 70], None),
    'CASTFORM_SNOWY':   (None, [80, 70, 70, 90, 95, 70], None),
    'CASTFORM_SANDY':   (None, [80, 70, 90, 70, 90, 75], None),
    'CASTFORM_STORMY':  (None, [75, 70, 65, 100, 95, 70], None),
    'CASTFORM_AURORA':  (None, [80, 65, 70, 80, 90, 90], None),
    'CASTFORM_ECLIPSE': (None, [75, 70, 70, 90, 100, 70], None),
})

fam('Kecleon: wird wieder reines Normal (Geist passte nicht), Sp.-Verteidiger mit Wandlungskunst.', {
    'KECLEON': (('NORMAL',), [70, 95, 75, 50, 60, 120], ['COLOR_CHANGE', 'AMBUSHER', 'PROTEAN']),
})

fam('Shuppet-Reihe: Banette wird wieder reiner Geist (wie seine Mega-Form), physischer Angreifer.', {
    'SHUPPET':      (None, [44, 75, 35, 45, 63, 33], ['INSOMNIA', 'FRISK', 'CURSED_BODY']),
    'BANETTE':      (('GHOST',), [70, 120, 65, 70, 85, 70], ['INSOMNIA', 'FRISK', 'CURSED_BODY']),
    'BANETTE_MEGA': (None, [70, 165, 75, 85, 95, 90], None),
})

fam('Zwirrlicht-Reihe: Zwirrfinst ist ein extremer Panzer.', {
    'DUSKULL':  (None, [20, 40, 90, 25, 30, 90], ['LEVITATE', 'PHANTOM_RAGE', 'FRISK']),
    'DUSCLOPS': (None, [40, 70, 130, 25, 60, 130], ['PRESSURE', 'PHANTOM_RAGE', 'FRISK']),
    'DUSKNOIR': (None, [45, 100, 135, 45, 65, 135], ['PRESSURE', 'PHANTOM_RAGE', 'FRISK']),
})

fam('Tropius: dicker Verteidiger ohne Entwicklung.', {
    'TROPIUS': (None, [105, 70, 90, 55, 75, 85], ['CHLOROPHYLL', 'SOLAR_POWER', 'HARVEST']),
})

fam('Klingplim-Reihe: Palimpalim bleibt Psycho/Klang (Windspiel), Mega-Palimpalim Psycho/Stahl.', {
    'CHINGLING':     (None, [45, 30, 50, 45, 65, 50], ['LEVITATE', 'RESONANCE', 'OVERTURE']),
    'CHIMECHO':      (None, [80, 45, 85, 70, 100, 95], ['LEVITATE', 'RESONANCE', 'OVERTURE']),
    'CHIMECHO_MEGA': (None, [80, 50, 115, 70, 140, 120], None),
})

fam('Absol: wird wieder reines Unlicht (Fee passte nicht zum Unheilsboten), auch Mega-Absol. Mega-Absol Z bleibt Unlicht/Geist. '
    'Redlichkeit statt der Geister-Seele.', {
    'ABSOL':        (('DARK',), [65, 130, 60, 85, 75, 60], ['SUPER_LUCK', 'WEAK_SPOT', 'JUSTIFIED']),
    'ABSOL_MEGA':   (('DARK',), [65, 150, 60, 115, 115, 70], None),
    'ABSOL_MEGA_Z': (None, [65, 160, 60, 150, 75, 65], None),
})

fam('Schneppke-Reihe: Firnontor wird wieder reines Eis (wie seine Mega-Form), ausgewogen. Frosdedje ist schnell und speziell.', {
    'SNORUNT':       (None, [50, 50, 50, 50, 50, 50], ['INNER_FOCUS', 'ICE_BODY', 'MOODY']),
    'GLALIE':        (('ICE',), [80, 80, 80, 80, 80, 80], ['INNER_FOCUS', 'FROST_FURY', 'MOODY']),
    'GLALIE_MEGA':   (None, [80, 120, 80, 100, 120, 80], None),
    'FROSLASS':      (None, [70, 70, 70, 110, 90, 70], ['SNOW_CLOAK', 'FROST_HEART', 'CURSED_BODY']),
    'FROSLASS_MEGA': (None, [70, 75, 75, 125, 145, 90], None),
})

fam('Seemops-Reihe: Walraisa ist ein dicker Sonder-Angreifer.', {
    'SPHEAL':  (None, [70, 40, 50, 25, 55, 50], ['THICK_FAT', 'ICE_BODY', 'OBLIVIOUS']),
    'SEALEO':  (None, [90, 60, 70, 45, 75, 70], ['THICK_FAT', 'ICE_BODY', 'OBLIVIOUS']),
    'WALREIN': (None, [110, 80, 90, 65, 95, 90], ['THICK_FAT', 'ICE_BODY', 'OBLIVIOUS']),
})

fam('Perlu-Reihe: Aalabyss physisch (Wasser/Unlicht, Tiefsee-Jäger), Saganabyss speziell (Wasser/Fee, Schönheit).', {
    'CLAMPERL': (None, [35, 64, 85, 32, 74, 55], ['SHELL_ARMOR', 'TIDAL_HEART', 'RATTLED']),
    'HUNTAIL':  (None, [55, 104, 105, 52, 94, 75], ['SWIFT_SWIM', 'TIDAL_HEART', 'WATER_VEIL']),
    'GOREBYSS': (None, [55, 84, 105, 52, 114, 75], ['SWIFT_SWIM', 'STORM_MIND', 'HYDRATION']),
})

fam('Relicanth und Liebiskus: Pokémon ohne Entwicklung. Relicanth zurück auf die Original-Werte, Liebiskus ein schneller Unterstützer.', {
    'RELICANTH': (None, [100, 90, 130, 55, 45, 65], ['SWIFT_SWIM', 'ROCK_HEAD', 'STURDY']),
    'LUVDISC':   (None, [65, 45, 65, 100, 85, 80], ['SWIFT_SWIM', 'FAE_HEART', 'HYDRATION']),
})

fam('Kindwurm-Reihe: zurück zu den Original-Werten (Kindwurm hatte 360).', {
    'BAGON':          (None, [45, 75, 60, 50, 40, 30], ['ROCK_HEAD', 'UPDRAFT', 'SHEER_FORCE']),
    'SHELGON':        (None, [65, 95, 100, 50, 60, 50], ['ROCK_HEAD', 'UPDRAFT', 'OVERCOAT']),
    'SALAMENCE':      (None, [95, 135, 80, 100, 110, 80], ['INTIMIDATE', 'UPDRAFT', 'MOXIE']),
    'SALAMENCE_MEGA': (None, [95, 145, 130, 120, 120, 90], None),
})

fam('Tanhel-Reihe: zurück zu den Original-Werten (Tanhel hatte 360).', {
    'BELDUM':         (None, [40, 55, 80, 30, 35, 60], ['CLEAR_BODY', 'METALLIZE', 'LIGHT_METAL']),
    'METANG':         (None, [60, 75, 100, 50, 55, 80], ['CLEAR_BODY', 'METALLIZE', 'LIGHT_METAL']),
    'METAGROSS':      (None, [80, 135, 130, 70, 95, 90], ['CLEAR_BODY', 'METALLIZE', 'LIGHT_METAL']),
    'METAGROSS_MEGA': (None, [80, 145, 150, 110, 105, 110], None),
})

fam('Legendäre und Mysteriöse: Werte und eigene Tourmaline-Fähigkeiten bleiben. Kyogre bleibt Wasser/Elektro, Groudon Feuer/Boden.', {
    'REGIROCK':       (None, [80, 100, 200, 50, 50, 100], None),
    'REGICE':         (None, [80, 50, 100, 50, 100, 200], None),
    'REGISTEEL':      (None, [80, 75, 150, 50, 75, 150], None),
    'LATIAS':         (None, [80, 80, 90, 110, 110, 130], None),
    'LATIAS_MEGA':    (None, [80, 100, 120, 110, 140, 150], None),
    'LATIOS':         (None, [80, 90, 80, 110, 130, 110], None),
    'LATIOS_MEGA':    (None, [80, 130, 100, 110, 160, 120], None),
    'KYOGRE':         (None, [100, 100, 90, 90, 150, 140], None),
    'KYOGRE_PRIMAL':  (None, [100, 150, 90, 90, 180, 160], None),
    'GROUDON':        (None, [100, 150, 140, 90, 100, 90], None),
    'GROUDON_PRIMAL': (None, [100, 180, 160, 90, 150, 90], None),
    'RAYQUAZA':       (None, [105, 150, 90, 95, 150, 90], None),
    'RAYQUAZA_MEGA':  (None, [105, 180, 100, 115, 180, 100], None),
    'JIRACHI':        (None, [100, 100, 100, 100, 100, 100], None),
    'DEOXYS_NORMAL':  (None, [50, 150, 50, 150, 150, 50], None),
    'DEOXYS_ATTACK':  (None, [50, 180, 20, 150, 180, 20], None),
    'DEOXYS_DEFENSE': (None, [50, 70, 160, 90, 70, 160], None),
    'DEOXYS_SPEED':   (None, [50, 95, 90, 180, 95, 90], None),
})
