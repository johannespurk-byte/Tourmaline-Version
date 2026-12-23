# Tourmaline: hand-made rework of every Gen 8 Pokemon (and its forms). Same format as gen1.py:
#   NAME: (types or None = keep, [HP, Atk, Def, Speed, SpAtk, SpDef], [ability 1, ability 2, hidden] or None = keep)
# MACROS: species whose data sits in a shared #define, MACRO_NAME: (label, types or None, stats or None, abilities or None)
# Gigadynamax forms keep their stats and abilities.

FAMILIES = []
MACROS = []


def fam(note, members):
    FAMILIES.append((note, members))


def macro(note, members):
    MACROS.append((note, members))


fam('Chimpep-Reihe: Gortrom bleibt Pflanze/Klang (Trommler), dicker physischer Angreifer (Original-Werte).', {
    'GROOKEY':        (None, [50, 65, 50, 65, 40, 40], None),
    'THWACKEY':       (None, [70, 85, 70, 80, 55, 60], None),
    'RILLABOOM':      (None, [100, 125, 90, 85, 60, 70], None),
    'RILLABOOM_GMAX': (None, [100, 155, 105, 110, 60, 100], None),
})

fam('Hopplo-Reihe: Liberlo bleibt Feuer/Kampf, sehr schneller physischer Angreifer (Original-Werte).', {
    'SCORBUNNY':      (None, [50, 71, 40, 69, 40, 40], None),
    'RABOOT':         (None, [65, 86, 60, 94, 55, 60], None),
    'CINDERACE':      (None, [80, 116, 75, 119, 65, 75], None),
    'CINDERACE_GMAX': (None, [80, 146, 85, 149, 65, 105], None),
})

fam('Memmeon-Reihe: Intelleon bleibt Wasser/Unlicht, schneller Sonder-Angreifer (Original-Werte).', {
    'SOBBLE':        (None, [50, 40, 40, 70, 70, 40], None),
    'DRIZZILE':      (None, [65, 60, 55, 90, 95, 55], None),
    'INTELEON':      (None, [70, 85, 65, 120, 125, 65], None),
    'INTELEON_GMAX': (None, [70, 95, 75, 150, 165, 75], None),
})

fam('Raffel-Reihe: Schlaraffel ist ein langsamer, dicker Verteidiger.', {
    'SKWOVET':  (None, [70, 55, 55, 25, 35, 35], None),
    'GREEDENT': (None, [120, 100, 100, 25, 55, 80], None),
})

fam('Meikro-Reihe: Krarmor ist ein Panzer mit Spiegelrüstung (Original-Werte).', {
    'ROOKIDEE':         (None, [38, 47, 35, 57, 33, 35], None),
    'CORVISQUIRE':      (None, [68, 67, 55, 77, 43, 55], None),
    'CORVIKNIGHT':      (None, [98, 87, 105, 67, 53, 85], None),
    'CORVIKNIGHT_GMAX': (None, [98, 117, 125, 87, 53, 115], None),
})

fam('Sensect-Reihe: Maritellit ist ein Unterstützer (Original-Werte, erste Stufen bewusst klein).', {
    'BLIPBUG':       (None, [25, 20, 20, 45, 25, 45], None),
    'DOTTLER':       (None, [50, 35, 80, 30, 50, 90], None),
    'ORBEETLE':      (None, [60, 45, 110, 90, 80, 120], None),
    'ORBEETLE_GMAX': (None, [60, 45, 130, 120, 110, 140], None),
})

fam('Kleptifux-Reihe: Gaunux ist ein schneller Unruhestifter.', {
    'NICKIT':  (None, [40, 28, 28, 50, 47, 52], None),
    'THIEVUL': (None, [70, 60, 60, 105, 95, 90], None),
})

fam('Cottini-Reihe: Cottomi ist ein Sp.-Verteidiger mit Belebekraft.', {
    'GOSSIFLEUR': (None, [40, 40, 60, 10, 40, 60], None),
    'ELDEGOSS':   (None, [70, 50, 95, 60, 85, 120], None),
})

fam('Wolly-Reihe: Zwollock ist ein physischer Panzer (Original-Werte).', {
    'WOOLOO':  (None, [42, 40, 55, 48, 40, 45], None),
    'DUBWOOL': (None, [72, 80, 100, 88, 60, 90], None),
})

fam('Kamehaps-Reihe: Kamalm ist ein physischer Angreifer (Original-Werte).', {
    'CHEWTLE':      (None, [50, 64, 50, 44, 38, 38], None),
    'DREDNAW':      (None, [90, 115, 90, 74, 48, 68], None),
    'DREDNAW_GMAX': (None, [90, 145, 110, 104, 48, 88], None),
})

fam('Voldi-Reihe: Bellektro ist ein sehr schneller Angreifer (Original-Werte).', {
    'YAMPER':  (None, [59, 45, 50, 26, 40, 50], None),
    'BOLTUND': (None, [69, 90, 60, 121, 90, 60], None),
})

fam('Klonkett-Reihe: Montecarbo ist ein langsamer Panzer (Original-Werte).', {
    'ROLYCOLY':       (None, [30, 40, 50, 30, 40, 50], None),
    'CARKOL':         (None, [80, 60, 90, 50, 60, 70], None),
    'COALOSSAL':      (None, [110, 80, 120, 30, 80, 90], None),
    'COALOSSAL_GMAX': (None, [110, 100, 140, 50, 100, 110], None),
})

fam('Knapfel-Reihe: Drapfel physisch, Schlapfel dick und speziell, Hydrapfel ein Sonder-Panzer (Original-Werte).', {
    'APPLIN':        (None, [40, 40, 80, 20, 40, 40], None),
    'FLAPPLE':       (None, [70, 110, 80, 70, 95, 60], None),
    'FLAPPLE_GMAX':  (None, [70, 150, 90, 100, 95, 80], None),
    'APPLETUN':      (None, [110, 85, 80, 30, 100, 80], None),
    'APPLETUN_GMAX': (None, [110, 95, 110, 30, 130, 110], None),
    'DIPPLIN':       (None, [80, 80, 110, 40, 95, 80], None),
    'HYDRAPPLE':     (None, [106, 80, 110, 44, 120, 80], None),
})

fam('Salanga-Reihe: Sanaconda ist ein physischer Panzer (Original-Werte).', {
    'SILICOBRA':       (None, [52, 57, 75, 46, 35, 50], None),
    'SANDACONDA':      (None, [72, 107, 125, 71, 65, 70], None),
    'SANDACONDA_GMAX': (None, [72, 137, 155, 81, 65, 100], None),
})

fam('Urgl: alle drei Formen gleich, Allrounder ohne Entwicklung (Original-Werte).', {
    'CRAMORANT':          (None, [70, 85, 55, 85, 85, 95], None),
    'CRAMORANT_GULPING':  (None, [70, 85, 55, 85, 85, 95], None),
    'CRAMORANT_GORGING':  (None, [70, 85, 55, 85, 85, 95], None),
})

fam('Pikuda-Reihe: Barrakiefa ist eine sehr schnelle Glaskanone (Original-Werte).', {
    'ARROKUDA':    (None, [41, 63, 40, 66, 40, 30], None),
    'BARRASKEWDA': (None, [61, 123, 60, 136, 60, 50], None),
})

fam('Toxel-Reihe: Riffex ist ein Klang-Sonder-Angreifer, beide Formen gleich stark (Original-Werte).', {
    'TOXEL':                   (None, [40, 38, 35, 40, 54, 35], None),
    'TOXTRICITY_AMPED':        (None, [75, 98, 70, 75, 114, 70], None),
    'TOXTRICITY_AMPED_GMAX':   (None, [75, 128, 80, 105, 144, 70], None),
    'TOXTRICITY_LOW_KEY':      (None, [75, 98, 70, 75, 114, 70], None),
    'TOXTRICITY_LOW_KEY_GMAX': (None, [75, 98, 90, 105, 154, 80], None),
})

fam('Thermopod-Reihe: Infernopod ist ein dicker physischer Angreifer (Original-Werte).', {
    'SIZZLIPEDE':       (None, [50, 65, 45, 45, 50, 50], None),
    'CENTISKORCH':      (None, [100, 115, 65, 65, 90, 90], None),
    'CENTISKORCH_GMAX': (None, [100, 145, 85, 85, 100, 110], None),
})

fam('Klopptopus-Reihe: Kaocto ist ein langsamer physischer Angreifer (Original-Werte).', {
    'CLOBBOPUS': (None, [50, 68, 60, 32, 50, 50], None),
    'GRAPPLOCT': (None, [80, 118, 90, 42, 70, 80], None),
})

fam('Fatalitee-Reihe: Mortipot ist eine Sonder-Kanone, echte und unechte Form gleich (Original-Werte).', {
    'SINISTEA_PHONY':      (None, [40, 45, 45, 50, 74, 54], None),
    'SINISTEA_ANTIQUE':    (None, [40, 45, 45, 50, 74, 54], None),
    'POLTEAGEIST_PHONY':   (None, [60, 65, 65, 70, 134, 114], None),
    'POLTEAGEIST_ANTIQUE': (None, [60, 65, 65, 70, 134, 114], None),
})

fam('Brimova-Reihe: Silembrim ist eine langsame Sonder-Kanone (Original-Werte).', {
    'HATENNA':        (None, [42, 30, 45, 39, 56, 53], None),
    'HATTREM':        (None, [57, 40, 65, 49, 86, 73], None),
    'HATTERENE':      (None, [57, 90, 95, 29, 136, 103], None),
    'HATTERENE_GMAX': (None, [57, 90, 115, 49, 176, 123], None),
})

fam('Bähmon-Reihe: Olangaar ist ein physischer Angreifer mit Strolch (Original-Werte).', {
    'IMPIDIMP':        (None, [45, 45, 30, 50, 55, 40], None),
    'MORGREM':         (None, [65, 60, 45, 70, 75, 55], None),
    'GRIMMSNARL':      (None, [95, 120, 65, 60, 95, 75], None),
    'GRIMMSNARL_GMAX': (None, [95, 160, 85, 80, 95, 95], None),
})

fam('Hokumil-Reihe: Hokumil hatte 480, mehr als die meisten Endstufen; jetzt 270 (Original). Pokusan ist eine Sp.-Verteidigerin.', {
    'MILCERY':       (None, [45, 40, 40, 34, 50, 61], None),
    'ALCREMIE_GMAX': (None, [65, 60, 95, 94, 140, 141], None),
})

fam('Legios: Phalanx ohne Entwicklung, Mega 100 darüber.', {
    'FALINKS':      (None, [65, 100, 100, 75, 70, 60], None),
    'FALINKS_MEGA': (None, [70, 130, 130, 95, 70, 75], None),
})

fam('Britzigel: langsamer Angreifer ohne Entwicklung. Eisenstachel statt Donnerhand.', {
    'PINCURCHIN': (None, [60, 105, 100, 15, 95, 95], ['LIGHTNING_ROD', 'IRON_BARBS', 'ELECTRIC_SURGE']),
})

fam('Snomnom-Reihe: Mottineva ist ein Sonder-Angreifer (Original-Werte).', {
    'SNOM':     (None, [30, 25, 35, 20, 45, 30], None),
    'FROSMOTH': (None, [70, 65, 60, 65, 125, 90], None),
})

fam('Humanolith, Kubuin und Servol: Pokémon ohne Entwicklung, jetzt um 470.', {
    'STONJOURNER': (None, [100, 125, 135, 70, 20, 20], None),
    'EISCUE_ICE':  (None, [75, 80, 110, 50, 65, 90], None),
    'EISCUE_NOICE': (None, [75, 80, 70, 130, 65, 50], None),
    'INDEEDEE_M':  (None, [60, 65, 55, 95, 105, 95], None),
    'INDEEDEE_F':  (None, [70, 55, 65, 85, 95, 105], None),
})

fam('Morpeko: schneller physischer Angreifer, beide Formen gleich. Die Kohldampf-Form hat jetzt dieselben Fähigkeiten wie die Satt-Form (vorher Donnerhand).', {
    'MORPEKO_FULL_BELLY': (None, [65, 100, 65, 105, 70, 65], None),
    'MORPEKO_HANGRY':     (None, [65, 100, 65, 105, 70, 65], ['HUNGER_SWITCH', 'OVERCHARGE', 'SHOCK_TOUCH']),
})

fam('Kupfanti-Reihe: Patinaraja ist ein langsamer, dicker Angreifer (Original-Werte).', {
    'CUFANT':          (None, [72, 80, 49, 40, 40, 49], None),
    'COPPERAJAH':      (None, [122, 130, 69, 30, 80, 69], None),
    'COPPERAJAH_GMAX': (None, [122, 160, 99, 30, 90, 99], None),
})

fam('Fossil-Chimären: alle vier mit 505 (Original-Werte), die Drachen-Hälfte schneller.', {
    'DRACOZOLT': (None, [90, 100, 90, 75, 80, 70], None),
    'ARCTOZOLT': (None, [90, 100, 90, 55, 90, 80], None),
    'DRACOVISH': (None, [90, 90, 100, 75, 70, 80], None),
    'ARCTOVISH': (None, [90, 90, 100, 55, 80, 90], None),
})

fam('Duraludon-Reihe: Briduradon ist ein Sonder-Panzer (Original-Werte).', {
    'DURALUDON':      (None, [70, 95, 115, 85, 120, 50], None),
    'DURALUDON_GMAX': (None, [70, 115, 135, 105, 150, 60], None),
    'ARCHALUDON':     (None, [90, 105, 130, 85, 125, 65], None),
})

fam('Grolldra-Reihe: zurück zu den Original-Werten (Grolldra hatte 360). Katapuldra ist sehr schnell.', {
    'DREEPY':    (None, [28, 60, 30, 82, 40, 30], None),
    'DRAKLOAK':  (None, [68, 80, 50, 102, 60, 50], None),
    'DRAGAPULT': (None, [88, 120, 75, 142, 100, 75], None),
})

fam('Dakuma: hatte 570, so viel wie Wulaosu, zu dem es sich erst entwickelt. Jetzt 385 (Original); Wulaosu bleibt.', {
    'KUBFU': (None, [60, 90, 60, 72, 53, 50], None),
})

fam('Legendäre und Mysteriöse: Werte und eigene Tourmaline-Fähigkeiten bleiben, auch die neuen Coronospa-Megas.', {
    'ZACIAN_HERO':                (None, [92, 120, 115, 138, 80, 115], None),
    'ZACIAN_CROWNED':             (None, [92, 150, 115, 148, 80, 115], None),
    'ZAMAZENTA_HERO':             (None, [92, 120, 115, 138, 80, 115], None),
    'ZAMAZENTA_CROWNED':          (None, [92, 120, 140, 128, 80, 140], None),
    'ETERNATUS':                  (None, [140, 85, 95, 130, 145, 95], None),
    'ETERNATUS_ETERNAMAX':        (None, [255, 115, 250, 130, 125, 250], None),
    'URSHIFU_SINGLE_STRIKE':      (None, [103, 139, 103, 100, 63, 62], None),
    'URSHIFU_SINGLE_STRIKE_GMAX': (None, [100, 160, 120, 117, 63, 90], None),
    'URSHIFU_RAPID_STRIKE':       (None, [103, 139, 103, 100, 63, 62], None),
    'URSHIFU_RAPID_STRIKE_GMAX':  (None, [100, 160, 120, 117, 63, 90], None),
    'ZARUDE':                     (None, [105, 120, 105, 105, 70, 95], None),
    'ZARUDE_DADA':                (None, [105, 120, 105, 105, 70, 95], None),
    'REGIELEKI':                  (None, [80, 100, 50, 200, 100, 50], None),
    'REGIDRAGO':                  (None, [200, 100, 50, 80, 100, 50], None),
    'GLASTRIER':                  (None, [100, 145, 130, 30, 65, 110], None),
    'SPECTRIER':                  (None, [100, 65, 60, 130, 145, 80], None),
    'CALYREX':                    (None, [120, 94, 94, 94, 84, 94], None),
    'CALYREX_ICE':                (None, [100, 165, 150, 50, 85, 130], None),
    'CALYREX_ICE_MEGA':           (None, [110, 195, 185, 40, 85, 165], None),
    'CALYREX_SHADOW':             (None, [100, 85, 80, 150, 165, 100], None),
    'CALYREX_SHADOW_MEGA':        (None, [100, 85, 90, 170, 205, 130], None),
    'ENAMORUS_INCARNATE':         (None, [74, 115, 70, 106, 135, 80], None),
    'ENAMORUS_THERIAN':           (None, [74, 115, 110, 46, 135, 100], None),
})

macro('Pokusan (alle Sahne- und Dekor-Varianten): Werte bleiben (495). Feenherz als zweite Wahl wie bei Hokumil.', {
    'ALCREMIE_MISC_INFO': ('Pokusan (alle Varianten)', None, None, ['SWEET_VEIL', 'FAE_HEART', 'AROMA_VEIL']),
})
