# Tourmaline: hand-made rework of every Gen 2 Pokemon (and its forms). Same format as gen1.py:
#   NAME: (types or None = keep, [HP, Atk, Def, Speed, SpAtk, SpDef], [ability 1, ability 2, hidden] or None = keep)

FAMILIES = []


def fam(note, members):
    FAMILIES.append((note, members))


fam('Endivie-Reihe: Meganie bleibt Pflanze/Fee (Blüte, heilender Duft) und ist ein robuster Verteidiger. '
    'Innere Kraft statt Sonnenladung, die nicht zu einem Verteidiger passt.', {
    'CHIKORITA':     (None, [45, 49, 65, 45, 49, 65], ['OVERGROW', 'NATURAL_CURE', 'LEAF_GUARD']),
    'BAYLEEF':       (None, [60, 62, 80, 60, 63, 80], ['OVERGROW', 'NATURAL_CURE', 'LEAF_GUARD']),
    'MEGANIUM':      (None, [85, 82, 100, 80, 83, 100], ['OVERGROW', 'NATURAL_CURE', 'LEAF_GUARD']),
    'MEGANIUM_MEGA': (None, [85, 92, 115, 85, 143, 110], None),
})

fam('Feurigel-Reihe: Tornupto bleibt Feuer/Boden (Vulkan-Rücken), schneller Sonder-Angreifer. Glutquell (Magma-Feld) als versteckte Fähigkeit '
    'statt einer zweiten Sonnen-Fähigkeit. Hisui-Tornupto (Feuer/Geist) mit Tastfluch.', {
    'CYNDAQUIL':        (None, [42, 50, 43, 68, 64, 50], ['BLAZE', 'FLASH_FIRE', 'MAGMA_SURGE']),
    'QUILAVA':          (None, [58, 62, 58, 84, 82, 66], ['BLAZE', 'FLASH_FIRE', 'MAGMA_SURGE']),
    'TYPHLOSION':       (None, [78, 80, 78, 100, 113, 85], ['BLAZE', 'FLASH_FIRE', 'MAGMA_SURGE']),
    'TYPHLOSION_HISUI': (None, [73, 80, 78, 95, 123, 85], ['BLAZE', 'FRISK', 'CURSED_BODY']),
})

fam('Karnimani-Reihe: Impergator bleibt Wasser/Unlicht, physischer Angreifer. Titankiefer (stärkere Biss-Attacken) statt Sturmwut. '
    'Bei Mega-Impergator war ein Fähigkeiten-Slot leer; jetzt hat es dreimal Drachenschicht.', {
    'TOTODILE':        (None, [50, 65, 64, 43, 44, 48], ['TORRENT', 'STRONG_JAW', 'SHEER_FORCE']),
    'CROCONAW':        (None, [65, 80, 80, 58, 59, 63], ['TORRENT', 'STRONG_JAW', 'SHEER_FORCE']),
    'FERALIGATR':      (None, [85, 110, 100, 78, 79, 83], ['TORRENT', 'STRONG_JAW', 'SHEER_FORCE']),
    'FERALIGATR_MEGA': (None, [85, 150, 125, 88, 89, 98], ['DRAGONIZE'] * 3),
})

fam('Wiesor-Reihe: Wiesenior wird wieder reines Normal (Fee passte nicht), schneller Allrounder für frühe Routen.', {
    'SENTRET': (None, [45, 52, 40, 45, 35, 45], ['RUN_AWAY', 'KEEN_EYE', 'FRISK']),
    'FURRET':  (('NORMAL',), [90, 85, 70, 100, 45, 60], ['RUN_AWAY', 'KEEN_EYE', 'FRISK']),
})

fam('Hoothoot-Reihe: Noctuh bleibt Psycho/Flug (die weise Eule), Sonder-Verteidiger.', {
    'HOOTHOOT': (None, [60, 30, 30, 50, 36, 56], ['INSOMNIA', 'KEEN_EYE', 'TINTED_LENS']),
    'NOCTOWL':  (None, [100, 50, 60, 70, 96, 104], ['INSOMNIA', 'PSI_FOCUS', 'TINTED_LENS']),
})

fam('Ledyba-Reihe: Ledian ist Käfer/Kampf und hat Faust-Fähigkeiten, aber nur 37 Angriff. Jetzt ist es ein schneller Boxer.', {
    'LEDYBA': (None, [40, 45, 30, 55, 25, 70], ['SWARM', 'EARLY_BIRD', 'IRON_FIST']),
    'LEDIAN': (None, [70, 95, 60, 95, 40, 95], ['SWARM', 'IRON_FIST', 'THUNDER_FIST']),
})

fam('Webarak-Reihe: Ariados ist ein physischer Fallensteller.', {
    'SPINARAK': (None, [45, 65, 45, 30, 40, 40], ['SWARM', 'INSOMNIA', 'SNIPER']),
    'ARIADOS':  (None, [80, 105, 75, 55, 60, 80], ['SWARM', 'INSOMNIA', 'SNIPER']),
})

fam('Lampi-Reihe: Lanturn ist ein dicker Sonder-Verteidiger.', {
    'CHINCHOU': (None, [70, 40, 40, 65, 55, 55], ['VOLT_ABSORB', 'ILLUMINATE', 'WATER_ABSORB']),
    'LANTURN':  (None, [125, 58, 58, 67, 86, 86], ['VOLT_ABSORB', 'ILLUMINATE', 'WATER_ABSORB']),
})

fam('Togepi-Reihe: Togekiss ist ein Sonder-Angreifer mit Edelmut (Zusatzeffekte doppelt so oft).', {
    'TOGEPI':   (None, [40, 20, 65, 20, 40, 65], ['HUSTLE', 'SERENE_GRACE', 'SUPER_LUCK']),
    'TOGETIC':  (None, [60, 40, 85, 40, 80, 105], ['HUSTLE', 'SERENE_GRACE', 'SUPER_LUCK']),
    'TOGEKISS': (None, [85, 50, 95, 80, 120, 115], ['HUSTLE', 'SERENE_GRACE', 'SUPER_LUCK']),
})

fam('Natu-Reihe: Xatu ist ein schneller Psycho-Flieger mit Magiespiegel.', {
    'NATU': (None, [40, 50, 45, 70, 70, 45], ['SYNCHRONIZE', 'EARLY_BIRD', 'MAGIC_BOUNCE']),
    'XATU': (None, [65, 75, 70, 100, 95, 70], ['SYNCHRONIZE', 'EARLY_BIRD', 'MAGIC_BOUNCE']),
})

fam('Voltilamm-Reihe: Ampharos bleibt Elektro/Drache (passt zur Mega-Form), langsamer Sonder-Angreifer.', {
    'MAREEP':        (None, [55, 40, 40, 35, 65, 45], ['STATIC', 'OVERCHARGE', 'PLUS']),
    'FLAAFFY':       (None, [70, 55, 55, 45, 80, 60], ['STATIC', 'OVERCHARGE', 'PLUS']),
    'AMPHAROS':      (None, [90, 75, 85, 55, 115, 90], ['STATIC', 'OVERCHARGE', 'PLUS']),
    'AMPHAROS_MEGA': (None, [90, 95, 105, 45, 165, 110], None),
})

fam('Azurill-Reihe: Azumarill lebt von Kraftkoloss (doppelter Angriff), deshalb bleibt der Grundwert für Angriff klein.', {
    'AZURILL':   (None, [50, 20, 40, 20, 20, 40], ['THICK_FAT', 'HUGE_POWER', 'SAP_SIPPER']),
    'MARILL':    (None, [70, 20, 50, 40, 20, 50], ['THICK_FAT', 'HUGE_POWER', 'SAP_SIPPER']),
    'AZUMARILL': (None, [100, 55, 85, 55, 60, 85], ['THICK_FAT', 'HUGE_POWER', 'SAP_SIPPER']),
})

fam('Mobai-Reihe: Mogelbaum bleibt Gestein/Pflanze (der falsche Baum), langsamer physischer Panzer.', {
    'BONSLY':    (None, [50, 80, 95, 10, 10, 45], ['STURDY', 'ROCK_HEAD', 'RATTLED']),
    'SUDOWOODO': (None, [85, 115, 130, 35, 30, 75], ['STURDY', 'ROCK_HEAD', 'RATTLED']),
})

fam('Hoppspross-Reihe: Papungha ist ein schneller Unterstützer.', {
    'HOPPIP':   (None, [35, 35, 40, 50, 35, 55], ['CHLOROPHYLL', 'LEAF_GUARD', 'INFILTRATOR']),
    'SKIPLOOM': (None, [55, 45, 50, 80, 45, 65], ['CHLOROPHYLL', 'LEAF_GUARD', 'INFILTRATOR']),
    'JUMPLUFF': (None, [75, 55, 70, 110, 55, 95], ['CHLOROPHYLL', 'LEAF_GUARD', 'INFILTRATOR']),
})

fam('Griffel-Reihe: Ambidiffel bleibt Normal/Kampf (boxt mit beiden Schweifen), schneller Techniker.', {
    'AIPOM':   (None, [55, 70, 55, 85, 40, 55], ['RUN_AWAY', 'PICKUP', 'SKILL_LINK']),
    'AMBIPOM': (None, [75, 100, 66, 115, 60, 66], ['TECHNICIAN', 'PICKUP', 'SKILL_LINK']),
})

fam('Sonnkern-Reihe: Sonnflora bleibt Pflanze/Feuer, langsamer Sonnen-Angreifer.', {
    'SUNKERN':  (None, [40, 30, 35, 30, 45, 40], ['CHLOROPHYLL', 'SOLAR_POWER', 'EARLY_BIRD']),
    'SUNFLORA': (None, [85, 75, 70, 50, 115, 85], ['CHLOROPHYLL', 'SOLAR_POWER', 'SOLAR_CHARGE']),
})

fam('Yanma-Reihe: Yanmega ist ein Sonder-Angreifer mit Temposchub.', {
    'YANMA':   (None, [65, 65, 45, 95, 75, 45], ['SPEED_BOOST', 'COMPOUND_EYES', 'FRISK']),
    'YANMEGA': (None, [86, 76, 86, 95, 116, 56], ['SPEED_BOOST', 'TINTED_LENS', 'FRISK']),
})

fam('Felino-Reihe: Morlord und Suelord sind langsame, dicke Verteidiger mit Unkenntnis.', {
    'WOOPER':        (None, [60, 50, 50, 20, 30, 30], ['DAMP', 'WATER_ABSORB', 'UNAWARE']),
    'QUAGSIRE':      (None, [105, 90, 90, 35, 65, 70], ['DAMP', 'WATER_ABSORB', 'UNAWARE']),
    'WOOPER_PALDEA': (None, [60, 50, 50, 20, 30, 30], ['POISON_POINT', 'WATER_ABSORB', 'UNAWARE']),
    'CLODSIRE':      (None, [135, 80, 65, 20, 45, 110], ['POISON_POINT', 'WATER_ABSORB', 'UNAWARE']),
})

fam('Kramurx-Reihe: Kramshef ist ein harter Misch-Angreifer mit Hochmut.', {
    'MURKROW':   (None, [60, 85, 42, 91, 85, 42], ['INSOMNIA', 'SUPER_LUCK', 'PRANKSTER']),
    'HONCHKROW': (None, [100, 125, 52, 71, 105, 52], ['INSOMNIA', 'SUPER_LUCK', 'MOXIE']),
})

fam('Traunfugil-Reihe: Traunmagil bleibt Geist/Fee (die Hexe), schneller Sonder-Angreifer.', {
    'MISDREAVUS': (None, [60, 60, 60, 85, 85, 85], ['LEVITATE', 'HAUNTED', 'PHANTOM_RAGE']),
    'MISMAGIUS':  (None, [65, 60, 65, 110, 110, 105], ['LEVITATE', 'HAUNTED', 'PHANTOM_RAGE']),
})

fam('Isso-Reihe: zurück zu den Original-Werten. Woingenau kämpft nur mit Konter und Spiegelcape, mehr Angriff hatte keinen Sinn.', {
    'WYNAUT':    (None, [95, 23, 48, 23, 23, 48], ['SHADOW_TAG', 'STUBBORN', 'TELEPATHY']),
    'WOBBUFFET': (None, [190, 33, 58, 33, 33, 58], ['SHADOW_TAG', 'STUBBORN', 'TELEPATHY']),
})

fam('Girafarig-Reihe: Farigiraf ist ein dicker Sonder-Angreifer.', {
    'GIRAFARIG': (None, [70, 80, 65, 85, 90, 65], ['INNER_FOCUS', 'EARLY_BIRD', 'SAP_SIPPER']),
    'FARIGIRAF': (None, [120, 90, 70, 60, 110, 70], ['CUD_CHEW', 'ARMOR_TAIL', 'SAP_SIPPER']),
})

fam('Tannza-Reihe: Forstellka ist ein physischer Panzer.', {
    'PINECO':     (None, [50, 65, 90, 15, 35, 35], ['STURDY', 'FORGE_HEART', 'OVERCOAT']),
    'FORRETRESS': (None, [75, 90, 140, 40, 60, 60], ['STURDY', 'FORGE_HEART', 'OVERCOAT']),
})

fam('Dummisel-Reihe: Dummimisel bleibt Normal/Drache (die kleine Schlange mit Drachen-Ahnen).', {
    'DUNSPARCE':                 (None, [100, 70, 70, 45, 65, 65], ['SERENE_GRACE', 'RUN_AWAY', 'RATTLED']),
    'DUDUNSPARCE_TWO_SEGMENT':   (None, [125, 100, 80, 55, 85, 75], ['SERENE_GRACE', 'RUN_AWAY', 'RATTLED']),
    'DUDUNSPARCE_THREE_SEGMENT': (None, [125, 100, 80, 55, 85, 75], ['SERENE_GRACE', 'RUN_AWAY', 'RATTLED']),
})

fam('Skorgla-Reihe: Skorgro ist ein physischer Verteidiger mit Aufheber.', {
    'GLIGAR':  (None, [65, 75, 105, 85, 35, 65], ['HYPER_CUTTER', 'SAND_VEIL', 'IMMUNITY']),
    'GLISCOR': (None, [75, 95, 125, 95, 45, 75], ['HYPER_CUTTER', 'SAND_VEIL', 'POISON_HEAL']),
})

fam('Snubbull-Reihe: Granbull bleibt Fee/Kampf (die Bulldogge), harter physischer Angreifer.', {
    'SNUBBULL': (None, [60, 80, 50, 30, 40, 40], ['INTIMIDATE', 'RUN_AWAY', 'RATTLED']),
    'GRANBULL': (None, [95, 125, 80, 50, 60, 65], ['INTIMIDATE', 'QUICK_FEET', 'RATTLED']),
})

fam('Baldorfish-Reihe: Baldorfish hat keine Weiterentwicklung, deshalb liegt es bei 460. Hisui-Baldorfish entwickelt sich zu Myriador.', {
    'QWILFISH':       (None, [70, 100, 90, 85, 55, 60], ['POISON_POINT', 'SWIFT_SWIM', 'INTIMIDATE']),
    'QWILFISH_HISUI': (None, [65, 95, 85, 85, 55, 55], ['POISON_POINT', 'SWIFT_SWIM', 'INTIMIDATE']),
    'OVERQWIL':       (None, [85, 115, 95, 85, 65, 65], ['POISON_POINT', 'SWIFT_SWIM', 'INTIMIDATE']),
})

fam('Pottrott: zurück zu den Original-Werten (extremer Panzer, sonst nichts).', {
    'SHUCKLE': (None, [20, 10, 230, 5, 10, 230], ['STURDY', 'GLUTTONY', 'CONTRARY']),
})

fam('Skaraborn: physischer Angreifer, Mega-Skaraborn mit Wertelink.', {
    'HERACROSS':      (None, [80, 125, 75, 85, 40, 95], ['SWARM', 'GUTS', 'MOXIE']),
    'HERACROSS_MEGA': (None, [80, 185, 115, 75, 40, 105], None),
})

fam('Sniebel-Reihe: Snibunna schnell und physisch, Hisui-Snieboss ebenso.', {
    'SNEASEL':       (None, [55, 95, 55, 115, 35, 75], ['INNER_FOCUS', 'KEEN_EYE', 'PICKPOCKET']),
    'WEAVILE':       (None, [70, 120, 65, 125, 45, 85], ['PRESSURE', 'NIGHT_FURY', 'PICKPOCKET']),
    'SNEASEL_HISUI': (None, [55, 95, 55, 115, 35, 75], ['INNER_FOCUS', 'KEEN_EYE', 'PICKPOCKET']),
    'SNEASLER':      (None, [80, 130, 60, 120, 40, 80], ['PRESSURE', 'UNBURDEN', 'POISON_TOUCH']),
})

fam('Teddiursa-Reihe: Ursaring bleibt Normal/Boden, Ursaluna Boden/Normal; harte, langsame physische Angreifer.', {
    'TEDDIURSA':          (None, [60, 80, 50, 40, 50, 50], ['PICKUP', 'QUICK_FEET', 'HONEY_GATHER']),
    'URSARING':           (None, [90, 130, 75, 55, 75, 75], ['GUTS', 'QUICK_FEET', 'UNNERVE']),
    'URSALUNA':           (None, [130, 140, 105, 50, 45, 80], ['GUTS', 'BULLETPROOF', 'UNNERVE']),
    'URSALUNA_BLOODMOON': (None, [113, 70, 120, 52, 135, 65], ['MINDS_EYE', 'BEDROCK_POWER', 'SAND_ARMOR']),
})

fam('Schneckmag-Reihe: Magcargo ist ein langsamer Panzer mit gutem Sp.-Angriff.', {
    'SLUGMA':   (None, [40, 40, 40, 20, 70, 40], ['MAGMA_ARMOR', 'FLAME_BODY', 'WEAK_ARMOR']),
    'MAGCARGO': (None, [70, 50, 130, 30, 100, 85], ['MAGMA_ARMOR', 'FLAME_BODY', 'WEAK_ARMOR']),
})

fam('Quiekel-Reihe: Mamutel ist ein harter physischer Angreifer.', {
    'SWINUB':    (None, [50, 50, 40, 50, 30, 30], ['OBLIVIOUS', 'SNOW_CLOAK', 'THICK_FAT']),
    'PILOSWINE': (None, [100, 100, 80, 50, 60, 60], ['OBLIVIOUS', 'SNOW_CLOAK', 'THICK_FAT']),
    'MAMOSWINE': (None, [110, 130, 80, 80, 70, 60], ['OBLIVIOUS', 'SNOW_CLOAK', 'THICK_FAT']),
})

fam('Corasonn-Reihe: Corasonn (ohne Entwicklung) ist ein Verteidiger mit Belebekraft, Galar-Corasonn entwickelt sich zu Gorgasonn.', {
    'CORSOLA':       (None, [75, 60, 105, 40, 70, 110], ['HUSTLE', 'NATURAL_CURE', 'REGENERATOR']),
    'CORSOLA_GALAR': (None, [60, 55, 100, 30, 65, 100], ['WEAK_ARMOR', 'HEX_GLARE', 'CURSED_BODY']),
    'CURSOLA':       (None, [60, 95, 50, 30, 145, 130], ['WEAK_ARMOR', 'HEX_GLARE', 'PERISH_BODY']),
})

fam('Remoraid-Reihe: Octillery bleibt Wasser/Feuer (es spuckt Flammen wie eine Kanone), Misch-Angreifer.', {
    'REMORAID':  (None, [35, 65, 35, 65, 65, 35], ['HUSTLE', 'SNIPER', 'MOODY']),
    'OCTILLERY': (None, [75, 105, 75, 45, 105, 75], ['SUCTION_CUPS', 'SNIPER', 'MOODY']),
})

fam('Botogel: bleibt Eis/Fee (der Geschenkebringer), schneller physischer Angreifer ohne Entwicklung.', {
    'DELIBIRD': (None, [65, 95, 55, 105, 70, 60], ['VITAL_SPIRIT', 'FROST_TOUCH', 'INSOMNIA']),
})

fam('Mantirps-Reihe: Mantax ist ein großer Sp.-Verteidiger.', {
    'MANTYKE': (None, [45, 20, 50, 50, 60, 120], ['SWIFT_SWIM', 'WATER_ABSORB', 'WATER_VEIL']),
    'MANTINE': (None, [85, 40, 70, 70, 80, 140], ['SWIFT_SWIM', 'WATER_ABSORB', 'WATER_VEIL']),
})

fam('Panzaeron: physischer Verteidiger, Mega-Panzaeron wird zum schnellen Angreifer.', {
    'SKARMORY':      (None, [70, 85, 145, 70, 40, 80], ['KEEN_EYE', 'STURDY', 'WEAK_ARMOR']),
    'SKARMORY_MEGA': (None, [70, 145, 125, 110, 40, 100], None),
})

fam('Hunduster-Reihe: Hundemon ist ein schneller Sonder-Angreifer. Anspannung statt der Geister-Seele.', {
    'HOUNDOUR':      (None, [45, 50, 30, 65, 80, 50], ['EARLY_BIRD', 'FLASH_FIRE', 'UNNERVE']),
    'HOUNDOOM':      (None, [75, 90, 50, 95, 110, 80], ['EARLY_BIRD', 'FLASH_FIRE', 'UNNERVE']),
    'HOUNDOOM_MEGA': (None, [75, 90, 90, 115, 140, 90], None),
})

fam('Phanpy-Reihe: Donphan bleibt Boden/Stahl (gepanzerter Elefant), physischer Panzer.', {
    'PHANPY':  (None, [90, 60, 60, 40, 40, 40], ['PICKUP', 'TERRALATE', 'SAND_VEIL']),
    'DONPHAN': (None, [90, 120, 120, 50, 60, 60], ['STURDY', 'TERRALATE', 'SAND_VEIL']),
})

fam('Damhirplex-Reihe: Damythir ist ein Misch-Angreifer.', {
    'STANTLER': (None, [73, 95, 62, 85, 85, 65], ['INTIMIDATE', 'FRISK', 'SAP_SIPPER']),
    'WYRDEER':  (None, [103, 105, 72, 65, 105, 75], ['INTIMIDATE', 'FRISK', 'SAP_SIPPER']),
})

fam('Farbeagle: zurück zu den Original-Werten. Es kann jede Attacke lernen, 456 Summe waren zu viel.', {
    'SMEARGLE': (None, [55, 20, 35, 75, 20, 45], ['OWN_TEMPO', 'TECHNICIAN', 'MOODY']),
})

fam('Miltank: wird wieder reines Normal (Fee passte nicht), physischer Verteidiger.', {
    'MILTANK': (('NORMAL',), [95, 80, 105, 100, 40, 70], ['THICK_FAT', 'SCRAPPY', 'SAP_SIPPER']),
})

fam('Legendäre Hunde: Original-Verteilungen und ihre eigenen Tourmaline-Fähigkeiten bleiben.', {
    'RAIKOU':  (None, [90, 85, 75, 115, 115, 100], None),
    'ENTEI':   (None, [115, 115, 85, 100, 90, 75], None),
    'SUICUNE': (None, [100, 75, 115, 85, 90, 115], None),
})

fam('Larvitar-Reihe: zurück zu den Original-Werten. Despotar verliert die Drachen-Seele und bekommt Anspannung.', {
    'LARVITAR':       (None, [50, 64, 50, 41, 45, 50], ['GUTS', 'SHADOW_HEART', 'SAND_VEIL']),
    'PUPITAR':        (None, [70, 84, 70, 51, 65, 70], ['SHED_SKIN', 'SHADOW_HEART', 'PETRILATE']),
    'TYRANITAR':      (None, [100, 134, 110, 61, 95, 100], ['SAND_STREAM', 'SHADOW_HEART', 'UNNERVE']),
    'TYRANITAR_MEGA': (None, [100, 164, 150, 71, 95, 120], None),
})

fam('Lugia, Ho-Oh, Celebi: Original-Werte und ihre eigenen Tourmaline-Fähigkeiten bleiben.', {
    'LUGIA':  (None, [106, 90, 130, 110, 90, 154], None),
    'HO_OH':  (None, [106, 130, 90, 90, 110, 154], None),
    'CELEBI': (None, [100, 100, 100, 100, 100, 100], None),
})


# Species whose data sits in a shared #define: MACRO_NAME: (label, types or None, stats or None, abilities or None)
MACROS = [
    ('Icognito (alle 28 Buchstaben): kann nur Kraftreserve und war mit 336 sehr schwach. Jetzt ein schneller '
     'Sonder-Angreifer mit 450; Aufwertung und Analyse helfen der einen Attacke.', {
        'UNOWN_MISC_INFO': ('Icognito (alle Buchstaben)', None, [60, 60, 60, 90, 120, 60], ['LEVITATE', 'TINTED_LENS', 'ANALYTIC']),
    }),
]
