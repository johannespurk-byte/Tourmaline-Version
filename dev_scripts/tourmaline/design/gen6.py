# Tourmaline: hand-made rework of every Gen 6 Pokemon (and its forms). Same format as gen1.py:
#   NAME: (types or None = keep, [HP, Atk, Def, Speed, SpAtk, SpDef], [ability 1, ability 2, hidden] or None = keep)
# MACROS covers species whose data sits in a shared #define (all Vivillon patterns, Flabebe colours, ...):
#   MACRO_NAME: (label for the doc, types or None, stats or None, abilities or None)

FAMILIES = []
MACROS = []


def fam(note, members):
    FAMILIES.append((note, members))


def macro(note, members):
    MACROS.append((note, members))


fam('Igamaro-Reihe: Brigaron bleibt Pflanze/Kampf, physischer Panzer (Original-Werte).', {
    'CHESPIN':         (None, [56, 61, 65, 38, 48, 45], None),
    'QUILLADIN':       (None, [61, 78, 95, 57, 56, 58], None),
    'CHESNAUGHT':      (None, [88, 107, 122, 64, 74, 75], None),
    'CHESNAUGHT_MEGA': (None, [88, 137, 172, 44, 74, 115], None),
})

fam('Fynx-Reihe: Fennexis bleibt Feuer/Psycho, schneller Sonder-Angreifer (Original-Werte).', {
    'FENNEKIN':     (None, [40, 45, 40, 60, 62, 60], None),
    'BRAIXEN':      (None, [59, 59, 58, 73, 90, 70], None),
    'DELPHOX':      (None, [75, 69, 72, 104, 114, 100], None),
    'DELPHOX_MEGA': (None, [75, 69, 72, 134, 159, 125], None),
})

fam('Froxy-Reihe: Quajutsu bleibt Wasser/Unlicht, sehr schneller Misch-Angreifer (Original-Werte). Die Ash-Form und Mega bleiben.', {
    'FROAKIE':              (None, [41, 56, 40, 71, 62, 44], None),
    'FROGADIER':            (None, [54, 63, 52, 97, 83, 56], None),
    'GRENINJA':             (None, [72, 95, 67, 122, 103, 71], None),
    'GRENINJA_BATTLE_BOND': (None, [72, 95, 67, 122, 103, 71], None),
    'GRENINJA_ASH':         (None, [72, 145, 67, 132, 153, 71], None),
    'GRENINJA_MEGA':        (None, [72, 125, 77, 142, 133, 81], None),
})

fam('Scoppel-Reihe: Grebbit hat Kraftkoloss (doppelter Angriff), deshalb bleibt die Summe bewusst klein.', {
    'BUNNELBY':  (None, [38, 36, 38, 57, 32, 36], None),
    'DIGGERSBY': (None, [85, 60, 80, 80, 50, 80], None),
})

fam('Dartiri-Reihe: Fiaro ist ein sehr schneller Flieger mit Orkanschwingen (Original-Werte).', {
    'FLETCHLING':  (None, [45, 50, 43, 62, 40, 38], None),
    'FLETCHINDER': (None, [62, 73, 55, 84, 56, 52], None),
    'TALONFLAME':  (None, [78, 81, 71, 126, 74, 69], None),
})

fam('Leufeo-Reihe: Pyroleo ist ein schneller Sonder-Angreifer (Original-Werte).', {
    'LITLEO':      (None, [62, 50, 58, 72, 73, 54], None),
    'PYROAR':      (None, [86, 68, 72, 106, 109, 66], None),
    'PYROAR_MEGA': (None, [87, 88, 94, 129, 135, 87], None),
})

fam('Flabébé-Reihe: Florges ist eine Sp.-Verteidigerin. Die Ewige Floette bleibt.', {
    'FLOETTE_ETERNAL': (None, [74, 65, 67, 92, 125, 128], None),
    'FLOETTE_MEGA':    (None, [74, 85, 87, 102, 155, 148], None),
})

fam('Mähikel-Reihe: Chevrumm bleibt Pflanze/Boden, dicker Misch-Angreifer (Original-Werte).', {
    'SKIDDO': (None, [66, 65, 48, 52, 62, 57], None),
    'GOGOAT': (None, [123, 100, 62, 68, 97, 81], None),
})

fam('Pam-Pam-Reihe: Pandagro ist ein harter physischer Angreifer.', {
    'PANCHAM': (None, [67, 82, 62, 43, 46, 48], None),
    'PANGORO': (None, [95, 124, 78, 58, 69, 71], None),
})

fam('Psiau-Reihe: Psiaugon ist ein schneller Unterstützer, beide Geschlechter gleich stark.', {
    'ESPURR':          (None, [62, 48, 54, 68, 63, 60], None),
    'MEOWSTIC_M':      (None, [75, 48, 80, 105, 90, 85], None),
    'MEOWSTIC_F':      (None, [75, 48, 80, 105, 90, 85], None),
    'MEOWSTIC_M_MEGA': (None, [79, 48, 81, 134, 159, 109], None),
    'MEOWSTIC_F_MEGA': (None, [79, 48, 81, 134, 159, 109], None),
})

fam('Gramokles-Reihe: Durengard wechselt zwischen Schild und Klinge (Original-Werte).', {
    'HONEDGE':          (None, [45, 80, 100, 28, 35, 37], None),
    'DOUBLADE':         (None, [59, 110, 150, 35, 45, 49], None),
    'AEGISLASH_SHIELD': (None, [60, 50, 140, 60, 50, 140], None),
    'AEGISLASH_BLADE':  (None, [60, 140, 50, 60, 140, 50], None),
})

fam('Parfi-Reihe: Parfinesse ist eine langsame, dicke Heilerin.', {
    'SPRITZEE':   (None, [78, 52, 60, 23, 63, 65], None),
    'AROMATISSE': (None, [105, 72, 75, 30, 100, 88], None),
})

fam('Flauschling-Reihe: Sabbaione ist ein Allrounder mit Entlastung.', {
    'SWIRLIX':  (None, [62, 48, 66, 49, 59, 57], None),
    'SLURPUFF': (None, [82, 80, 86, 72, 85, 75], None),
})

fam('Iscalar-Reihe: Calamanero ist ein physischer Angreifer mit Umkehrung.', {
    'INKAY':        (None, [53, 54, 53, 45, 37, 46], None),
    'MALAMAR':      (None, [86, 92, 88, 73, 68, 75], None),
    'MALAMAR_MEGA': (None, [91, 108, 93, 93, 99, 130], None),
})

fam('Bithora-Reihe: Thanathora ist ein physischer Panzer.', {
    'BINACLE':         (None, [42, 52, 67, 50, 39, 56], None),
    'BARBARACLE':      (None, [72, 105, 115, 68, 54, 86], None),
    'BARBARACLE_MEGA': (None, [74, 148, 134, 90, 64, 109], None),
})

fam('Algitt-Reihe: Tandrak ist ein langsamer Sp.-Verteidiger mit Sonder-Angriff.', {
    'SKRELP':        (None, [50, 60, 60, 30, 60, 60], None),
    'DRAGALGE':      (None, [65, 75, 90, 44, 97, 123], None),
    'DRAGALGE_MEGA': (None, [68, 86, 111, 46, 143, 163], None),
})

fam('Scampisto-Reihe: Wummer ist ein Sonder-Angreifer mit Megawumme.', {
    'CLAUNCHER': (None, [50, 53, 62, 44, 58, 63], None),
    'CLAWITZER': (None, [71, 73, 88, 59, 120, 89], None),
})

fam('Eguana-Reihe: Elezard ist ein schneller Sonder-Angreifer.', {
    'HELIOPTILE': (None, [44, 38, 33, 70, 61, 43], None),
    'HELIOLISK':  (None, [62, 55, 52, 109, 109, 94], None),
})

fam('Fossilien: Monargoras physisch, Amagarga dick und speziell (Original-Werte).', {
    'TYRUNT':    (None, [58, 89, 77, 48, 45, 45], None),
    'TYRANTRUM': (None, [82, 121, 119, 71, 69, 59], None),
    'AMAURA':    (None, [77, 59, 50, 46, 67, 63], None),
    'AURORUS':   (None, [123, 77, 72, 58, 99, 92], None),
})

fam('Resladero: schneller Ringer ohne Entwicklung, Mega 100 darüber.', {
    'HAWLUCHA':      (None, [78, 92, 75, 118, 74, 63], None),
    'HAWLUCHA_MEGA': (None, [80, 144, 103, 122, 74, 96], None),
})

fam('Dedenne: schneller Unterstützer ohne Entwicklung.', {
    'DEDENNE': (None, [70, 58, 65, 105, 90, 72], None),
})

fam('Rocara: extremer Panzer (Original-Werte).', {
    'CARBINK': (None, [50, 50, 150, 50, 50, 150], None),
})

fam('Viscora-Reihe: zurück zu den Original-Werten (Viscora hatte 360). Viscogon ist ein extremer Sp.-Verteidiger.', {
    'GOOMY':         (None, [45, 50, 35, 40, 55, 75], None),
    'SLIGGOO':       (None, [68, 75, 53, 60, 83, 113], None),
    'GOODRA':        (None, [90, 100, 70, 80, 110, 150], None),
    'SLIGGOO_HISUI': (None, [58, 75, 83, 40, 83, 113], None),
    'GOODRA_HISUI':  (None, [80, 100, 100, 60, 110, 150], None),
})

fam('Clavion: Unterstützer mit Strolch. Zauberer und Leichtmetall statt Muskelkraft.', {
    'KLEFKI': (None, [57, 80, 91, 75, 80, 87], ['PRANKSTER', 'MAGICIAN', 'LIGHT_METAL']),
})

fam('Paragoni-Reihe: Trombork ist ein physischer Angreifer.', {
    'PHANTUMP':  (None, [43, 70, 48, 38, 50, 60], None),
    'TREVENANT': (None, [90, 115, 80, 56, 65, 84], None),
})

fam('Irrbis-Reihe: Pumpdjinn je nach Größe schneller oder dicker, alle Größen gleich stark (Original-Werte).', {
    'PUMPKABOO_AVERAGE': (None, [49, 66, 70, 51, 44, 55], None),
    'PUMPKABOO_SMALL':   (None, [44, 66, 70, 56, 44, 55], None),
    'PUMPKABOO_LARGE':   (None, [54, 66, 70, 46, 44, 55], None),
    'PUMPKABOO_SUPER':   (None, [59, 66, 70, 41, 44, 55], None),
    'GOURGEIST_AVERAGE': (None, [65, 90, 122, 84, 58, 75], None),
    'GOURGEIST_SMALL':   (None, [55, 85, 122, 99, 58, 75], None),
    'GOURGEIST_LARGE':   (None, [75, 95, 122, 69, 58, 75], None),
    'GOURGEIST_SUPER':   (None, [85, 100, 122, 54, 58, 75], None),
})

fam('Arktip-Reihe: Arktilas ist ein extremer physischer Panzer (Original-Werte).', {
    'BERGMITE':      (None, [55, 69, 85, 28, 32, 35], None),
    'AVALUGG':       (None, [95, 117, 184, 28, 44, 46], None),
    'AVALUGG_HISUI': (None, [95, 127, 184, 38, 34, 36], None),
})

fam('eF-eM-Reihe: UHaFnir bleibt Klang/Drache, sehr schneller Sonder-Angreifer. Schnüffler statt der Drachen-Seele.', {
    'NOIBAT':  (None, [40, 30, 35, 55, 45, 40], None),
    'NOIVERN': (None, [85, 70, 80, 123, 97, 80], ['RESONANCE', 'INFILTRATOR', 'FRISK']),
})

fam('Legendäre und Mysteriöse: Werte und eigene Tourmaline-Fähigkeiten bleiben, auch die neuen Megas von Xerneas und Yveltal.', {
    'XERNEAS_NEUTRAL':            (None, [126, 131, 95, 99, 131, 98], None),
    'XERNEAS_ACTIVE':             (None, [126, 131, 95, 99, 131, 98], None),
    'XERNEAS_MEGA':               (None, [126, 111, 115, 109, 181, 138], None),
    'YVELTAL':                    (None, [126, 131, 95, 99, 131, 98], None),
    'YVELTAL_MEGA':               (None, [126, 151, 105, 129, 161, 108], None),
    'ZYGARDE_50':                 (None, [108, 100, 121, 95, 81, 95], None),
    'ZYGARDE_50_POWER_CONSTRUCT': (None, [108, 100, 121, 95, 81, 95], None),
    'ZYGARDE_10_AURA_BREAK':      (None, [63, 122, 85, 144, 64, 102], None),
    'ZYGARDE_10_POWER_CONSTRUCT': (None, [63, 122, 85, 144, 64, 102], None),
    'ZYGARDE_COMPLETE':           (None, [216, 100, 121, 85, 91, 95], None),
    'ZYGARDE_MEGA':               (None, [216, 70, 91, 100, 216, 85], None),
    'DIANCIE':                    (None, [50, 100, 150, 50, 100, 150], None),
    'DIANCIE_MEGA':               (None, [50, 160, 110, 110, 160, 110], None),
    'HOOPA_CONFINED':             (None, [80, 110, 60, 70, 150, 130], None),
    'HOOPA_UNBOUND':              (None, [80, 160, 60, 80, 170, 130], None),
    'VOLCANION':                  (None, [80, 110, 120, 70, 130, 90], None),
})

macro('Purmel-Reihe (alle 20 Muster): Vivillon ist ein schneller Sonder-Angreifer, statt 411 jetzt 460. '
      'Puponcho bekommt Panzerschale als zweite Wahl.', {
    'SCATTERBUG_SPECIES_INFO': ('Purmel (alle Muster)', None, [38, 35, 40, 35, 27, 25], None),
    'SPEWPA_SPECIES_INFO':     ('Puponcho (alle Muster)', None, [45, 22, 60, 29, 27, 30], ['SHED_SKIN', 'STURDY_SHELL', 'FRIEND_GUARD']),
    'VIVILLON_MISC_INFO':      ('Vivillon (alle Muster)', None, [80, 50, 60, 100, 105, 65], None),
})

macro('Flabébé-Reihe (alle Blütenfarben): Werte bleiben. Feenherz als zweite Wahl neben Blütenhülle.', {
    'FLABEBE_MISC_INFO':   ('Flabébé (alle Farben)', None, None, ['FLOWER_VEIL', 'FAE_HEART', 'SYMBIOSIS']),
    'FLOETTE_NORMAL_INFO': ('Floette (alle Farben)', None, [54, 45, 47, 52, 75, 98], None),
    'FLOETTE_MISC_INFO':   ('Floette (Fähigkeiten, alle Formen)', None, None, ['FLOWER_VEIL', 'FAE_HEART', 'SYMBIOSIS']),
    'FLORGES_MISC_INFO':   ('Florges (alle Farben)', None, [78, 65, 68, 75, 112, 154], ['FLOWER_VEIL', 'FAE_HEART', 'SYMBIOSIS']),
})
