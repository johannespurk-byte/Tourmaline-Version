# Tourmaline: hand-made rework of every Gen 9 Pokemon (and its forms). Same format as gen1.py:
#   NAME: (types or None = keep, [HP, Atk, Def, Speed, SpAtk, SpDef], [ability 1, ability 2, hidden] or None = keep)
# Ogerpon (shared #define) keeps its original data.

FAMILIES = []
MACROS = []


def fam(note, members):
    FAMILIES.append((note, members))


fam('Felori-Reihe: Maskagato bleibt Pflanze/Unlicht, sehr schneller physischer Angreifer (Original-Werte).', {
    'SPRIGATITO':  (None, [40, 61, 54, 65, 45, 45], None),
    'FLORAGATO':   (None, [61, 80, 63, 83, 60, 63], None),
    'MEOWSCARADA': (None, [76, 110, 70, 123, 81, 70], None),
})

fam('Krokel-Reihe: Skelokrok bleibt Feuer/Geist, dicker Sonder-Angreifer (Original-Werte).', {
    'FUECOCO':    (None, [67, 45, 59, 36, 63, 40], None),
    'CROCALOR':   (None, [81, 55, 78, 49, 90, 58], None),
    'SKELEDIRGE': (None, [104, 75, 100, 66, 110, 75], None),
})

fam('Kwaks-Reihe: Bailonda bleibt Wasser/Kampf, physischer Tänzer (Original-Werte).', {
    'QUAXLY':    (None, [55, 65, 45, 50, 50, 45], None),
    'QUAXWELL':  (None, [70, 85, 65, 65, 65, 60], None),
    'QUAQUAVAL': (None, [85, 120, 80, 85, 85, 75], None),
})

fam('Ferkuli-Reihe: Fragrunz ist ein dicker Allrounder, beide Geschlechter gleich stark (Original-Werte).', {
    'LECHONK':      (None, [54, 45, 40, 35, 35, 45], None),
    'OINKOLOGNE_M': (None, [110, 100, 75, 65, 59, 80], None),
    'OINKOLOGNE_F': (None, [115, 90, 70, 65, 59, 90], None),
})

fam('Tarundel-Reihe: Spinsidias war mit 404 zu schwach, jetzt ein Panzer mit 470.', {
    'TAROUNTULA': (None, [35, 41, 45, 20, 29, 40], None),
    'SPIDOPS':    (None, [75, 85, 110, 40, 55, 105], None),
})

fam('Micrick-Reihe: Lextremo ist ein schneller physischer Angreifer, statt 450 jetzt 480.', {
    'NYMBLE': (None, [33, 46, 40, 45, 21, 25], None),
    'LOKIX':  (None, [75, 110, 80, 100, 55, 60], None),
})

fam('Pamo-Reihe: Pamomamo ist ein schneller physischer Angreifer (Original-Werte).', {
    'PAWMI':  (None, [45, 50, 20, 60, 40, 25], None),
    'PAWMO':  (None, [60, 75, 40, 85, 50, 40], None),
    'PAWMOT': (None, [70, 115, 70, 105, 70, 60], None),
})

fam('Zwieps-Reihe: Famieps ist ein schneller Unterstützer mit Techniker, beide Formen gleich (Original-Werte).', {
    'TANDEMAUS':      (None, [50, 50, 45, 75, 40, 45], None),
    'MAUSHOLD_THREE': (None, [74, 75, 70, 111, 65, 75], None),
    'MAUSHOLD_FOUR':  (None, [74, 75, 70, 111, 65, 75], None),
})

fam('Hefel-Reihe: Backel ist ein physischer Panzer (Original-Werte).', {
    'FIDOUGH':  (None, [37, 55, 70, 65, 30, 55], None),
    'DACHSBUN': (None, [57, 80, 115, 95, 50, 80], None),
})

fam('Olini-Reihe: Olithena ist eine Sonder-Angreiferin (Original-Werte).', {
    'SMOLIV':   (None, [41, 35, 45, 30, 58, 51], None),
    'DOLLIV':   (None, [52, 53, 60, 33, 78, 78], None),
    'ARBOLIVA': (None, [78, 69, 90, 39, 125, 109], None),
})

fam('Krawalloro: alle Gefieder gleich, schneller physischer Angreifer ohne Entwicklung, statt 417 jetzt 460.', {
    'SQUAWKABILLY_GREEN':  (None, [85, 105, 60, 100, 50, 60], None),
    'SQUAWKABILLY_BLUE':   (None, [85, 105, 60, 100, 50, 60], None),
    'SQUAWKABILLY_YELLOW': (None, [85, 105, 60, 100, 50, 60], None),
    'SQUAWKABILLY_WHITE':  (None, [85, 105, 60, 100, 50, 60], None),
})

fam('Geosali-Reihe: Saltigant ist ein Panzer mit Läutersalz (Original-Werte).', {
    'NACLI':     (None, [55, 55, 75, 25, 35, 35], None),
    'NACLSTACK': (None, [60, 60, 100, 35, 35, 65], None),
    'GARGANACL': (None, [100, 100, 130, 35, 45, 90], None),
})

fam('Knarbon-Reihe: Crimanzo speziell, Azugladis physisch, Spiegel-Paar (Original-Werte).', {
    'CHARCADET': (None, [40, 50, 40, 35, 50, 40], None),
    'ARMAROUGE': (None, [85, 60, 100, 75, 125, 80], None),
    'CERULEDGE': (None, [75, 125, 80, 85, 60, 100], None),
})

fam('Blipp-Reihe: Wampitz ist ein dicker Sonder-Angreifer (Original-Werte).', {
    'TADBULB':   (None, [61, 31, 41, 45, 59, 35], None),
    'BELLIBOLT': (None, [109, 64, 91, 45, 103, 83], None),
})

fam('Voltrel-Reihe: Voltrean ist ein sehr schneller Sonder-Angreifer (Original-Werte).', {
    'WATTREL':     (None, [40, 40, 35, 70, 55, 40], None),
    'KILOWATTREL': (None, [70, 70, 60, 125, 105, 60], None),
})

fam('Mobtiff-Reihe: Mastifioso ist ein physischer Angreifer (Original-Werte).', {
    'MASCHIFF':   (None, [60, 78, 60, 51, 40, 51], None),
    'MABOSSTIFF': (None, [80, 120, 90, 85, 60, 70], None),
})

fam('Sproxi-Reihe: Affiti ist ein schneller Unruhestifter (Original-Werte).', {
    'SHROODLE': (None, [40, 65, 35, 75, 40, 35], None),
    'GRAFAIAI': (None, [63, 95, 65, 110, 80, 72], None),
})

fam('Weherba-Reihe: Horrerba ist ein schneller physischer Angreifer (Original-Werte).', {
    'BRAMBLIN':     (None, [40, 65, 30, 60, 45, 35], None),
    'BRAMBLEGHAST': (None, [55, 115, 70, 90, 80, 70], None),
})

fam('Tentagra-Reihe: Tenterra ist ein schneller Sp.-Verteidiger (Original-Werte).', {
    'TOEDSCOOL':  (None, [40, 40, 35, 70, 50, 100], None),
    'TOEDSCRUEL': (None, [80, 70, 65, 100, 80, 120], None),
})

fam('Klibbe: physischer Panzer ohne Entwicklung, statt 450 jetzt 480.', {
    'KLAWF': (None, [75, 110, 120, 75, 40, 60], None),
})

fam('Chilingel-Reihe: Halupenjo ist ein Misch-Angreifer (Original-Werte).', {
    'CAPSAKID':        (None, [50, 62, 40, 50, 62, 40], None),
    'SCOVILLAIN':      (None, [65, 108, 65, 75, 108, 65], None),
    'SCOVILLAIN_MEGA': (None, [68, 150, 89, 79, 140, 89], None),
})

fam('Relluk-Reihe: Skarabaks ist ein langsamer Sonder-Angreifer (Original-Werte).', {
    'RELLOR': (None, [41, 50, 60, 30, 31, 58], None),
    'RABSCA': (None, [75, 50, 85, 45, 115, 100], None),
})

fam('Flattutu-Reihe: Psiopatra ist ein schneller Sonder-Angreifer (Original-Werte).', {
    'FLITTLE':  (None, [30, 35, 30, 75, 55, 30], None),
    'ESPATHRA': (None, [95, 60, 60, 105, 101, 60], None),
})

fam('Forgita-Reihe: Granforgita ist eine schnelle Verteidigerin mit Hammer (Original-Werte).', {
    'TINKATINK': (None, [50, 45, 45, 58, 35, 64], None),
    'TINKATUFF': (None, [65, 55, 55, 78, 45, 82], None),
    'TINKATON':  (None, [85, 75, 77, 94, 70, 105], None),
})

fam('Schligda-Reihe: Schligdri ist eine sehr schnelle Glaskanone, statt 425 jetzt 470.', {
    'WIGLETT': (None, [10, 55, 25, 95, 35, 25], None),
    'WUGTRIO': (None, [45, 110, 55, 125, 55, 80], None),
})

fam('Adebom: physischer Angreifer ohne Entwicklung (Original-Werte).', {
    'BOMBIRDIER': (None, [70, 103, 85, 82, 60, 85], None),
})

fam('Normifin-Reihe: Delfinator wechselt zur Heldenform (Original-Werte).', {
    'FINIZEN':      (None, [70, 45, 40, 75, 45, 40], None),
    'PALAFIN_ZERO': (None, [100, 70, 72, 100, 53, 62], None),
    'PALAFIN_HERO': (None, [100, 160, 97, 100, 106, 87], None),
})

fam('Knattox-Reihe: Knattatox ist ein physischer Angreifer (Original-Werte).', {
    'VAROOM':    (None, [45, 70, 63, 47, 30, 45], None),
    'REVAVROOM': (None, [80, 119, 90, 90, 54, 67], None),
})

fam('Mopex und Schlurm: Pokémon ohne Entwicklung, Mopex schnell, Schlurm ein Panzer (Original-Werte).', {
    'CYCLIZAR': (None, [70, 95, 65, 121, 85, 65], None),
    'ORTHWORM': (None, [70, 85, 145, 65, 60, 65], None),
})

fam('Lumispross-Reihe: Lumiflora ist eine Sonder-Kanone (Original-Werte).', {
    'GLIMMET':       (None, [48, 35, 42, 60, 105, 60], None),
    'GLIMMORA':      (None, [83, 55, 90, 86, 130, 81], None),
    'GLIMMORA_MEGA': (None, [83, 90, 105, 101, 150, 96], None),
})

fam('Gruff-Reihe: Friedwuff ist ein physischer Panzer (Original-Werte).', {
    'GREAVARD':   (None, [50, 61, 60, 34, 30, 55], None),
    'HOUNDSTONE': (None, [72, 101, 100, 68, 50, 97], None),
})

fam('Flaminkno: physischer Angreifer ohne Entwicklung.', {
    'FLAMIGO': (None, [82, 115, 74, 90, 75, 64], None),
})

fam('Flaniwal-Reihe: Kolowal hat riesige KP (Original-Werte).', {
    'CETODDLE': (None, [108, 68, 45, 43, 30, 40], None),
    'CETITAN':  (None, [170, 113, 65, 73, 45, 55], None),
})

fam('Agiluza, Heerashai und Nigiragi: Pokémon ohne Entwicklung (Original-Werte). Alle Nigiragi-Formen gleich stark.', {
    'VELUZA':             (None, [90, 102, 73, 70, 78, 65], None),
    'DONDOZO':            (None, [150, 100, 115, 35, 65, 65], None),
    'TATSUGIRI_CURLY':    (None, [68, 50, 60, 82, 120, 95], None),
    'TATSUGIRI_DROOPY':   (None, [68, 50, 60, 82, 120, 95], None),
    'TATSUGIRI_STRETCHY': (None, [68, 50, 60, 82, 120, 95], None),
    'TATSUGIRI_CURLY_MEGA':    (None, [72, 66, 96, 98, 146, 134], None),
    'TATSUGIRI_DROOPY_MEGA':   (None, [72, 66, 96, 98, 146, 134], None),
    'TATSUGIRI_STRETCHY_MEGA': (None, [72, 66, 96, 98, 146, 134], None),
})

fam('Frospino-Reihe: zurück zu den Original-Werten (Frospino hatte 360). Espinodon ist ein harter physischer Drache.', {
    'FRIGIBAX':        (None, [65, 75, 45, 55, 35, 45], None),
    'ARCTIBAX':        (None, [90, 95, 66, 62, 45, 65], None),
    'BAXCALIBUR':      (None, [115, 145, 92, 87, 75, 86], None),
    'BAXCALIBUR_MEGA': (None, [115, 175, 117, 87, 105, 101], None),
})

fam('Gierspenst-Reihe: Gierspenst hatte 352, jetzt 300 (Original). Monetigo bleibt eine Sonder-Kanone.', {
    'GIMMIGHOUL_CHEST':   (None, [45, 30, 70, 10, 75, 70], None),
    'GIMMIGHOUL_ROAMING': (None, [45, 30, 25, 80, 75, 45], None),
    'GHOLDENGO':          (None, [87, 60, 95, 84, 133, 91], None),
})

fam('Mortcha-Reihe: Fatalitcha ist ein Sonder-Panzer, beide Formen gleich (Original-Werte).', {
    'POLTCHAGEIST_COUNTERFEIT': (None, [40, 45, 45, 50, 74, 54], None),
    'POLTCHAGEIST_ARTISAN':     (None, [40, 45, 45, 50, 74, 54], None),
    'SINISTCHA_UNREMARKABLE':   (None, [71, 60, 106, 70, 121, 80], None),
    'SINISTCHA_MASTERPIECE':    (None, [71, 60, 106, 70, 121, 80], None),
})

fam('Terapagos: die Normalform hatte 580, jetzt 450 (Original). Sie wechselt im Kampf sofort zur Terakristall-Form; Terakristall- und Stellar-Form bleiben.', {
    'TERAPAGOS_NORMAL':   (None, [90, 65, 85, 60, 65, 85], None),
    'TERAPAGOS_TERASTAL': (None, [95, 95, 110, 85, 105, 110], None),
    'TERAPAGOS_STELLAR':  (None, [160, 105, 110, 85, 130, 110], None),
})

fam('Paradox-Pokémon, Schätze des Unheils, Legendäre und Mysteriöse: Werte und eigene Tourmaline-Fähigkeiten bleiben.', {
    'GREAT_TUSK':   (None, [115, 131, 131, 87, 53, 53], None),
    'SCREAM_TAIL':  (None, [119, 59, 99, 114, 60, 119], None),
    'BRUTE_BONNET': (None, [116, 136, 101, 50, 66, 101], None),
    'FLUTTER_MANE': (None, [55, 55, 55, 135, 135, 135], None),
    'SLITHER_WING': (None, [85, 147, 77, 80, 72, 109], None),
    'SANDY_SHOCKS': (None, [82, 66, 99, 105, 136, 82], None),
    'IRON_TREADS':  (None, [90, 117, 127, 110, 59, 67], None),
    'IRON_BUNDLE':  (None, [56, 80, 114, 136, 124, 60], None),
    'IRON_HANDS':   (None, [154, 140, 108, 50, 50, 68], None),
    'IRON_JUGULIS': (None, [95, 63, 84, 115, 137, 76], None),
    'IRON_MOTH':    (None, [80, 70, 60, 110, 140, 110], None),
    'IRON_THORNS':  (None, [102, 145, 114, 69, 57, 83], None),
    'WO_CHIEN':     (None, [85, 85, 100, 70, 95, 135], None),
    'CHIEN_PAO':    (None, [80, 120, 80, 135, 90, 65], None),
    'TING_LU':      (None, [155, 110, 125, 45, 55, 80], None),
    'CHI_YU':       (None, [55, 80, 80, 100, 135, 120], None),
    'ROARING_MOON': (None, [105, 139, 71, 119, 55, 101], None),
    'IRON_VALIANT': (None, [69, 136, 88, 119, 124, 54], None),
    'KORAIDON':     (None, [100, 135, 115, 135, 85, 100], None),
    'MIRAIDON':     (None, [100, 85, 100, 135, 135, 115], None),
    'WALKING_WAKE': (None, [101, 67, 89, 115, 139, 79], None),
    'IRON_LEAVES':  (None, [87, 146, 85, 107, 52, 113], None),
    'OKIDOGI':      (None, [90, 134, 118, 82, 58, 88], None),
    'MUNKIDORI':    (None, [90, 75, 67, 109, 137, 92], None),
    'FEZANDIPITI':  (None, [90, 93, 84, 101, 70, 132], None),
    'GOUGING_FIRE': (None, [108, 123, 132, 89, 47, 91], None),
    'RAGING_BOLT':  (None, [133, 58, 91, 72, 148, 88], None),
    'IRON_BOULDER': (None, [89, 126, 78, 132, 54, 111], None),
    'IRON_CROWN':   (None, [88, 54, 102, 99, 134, 113], None),
    'PECHARUNT':    (None, [88, 88, 160, 88, 88, 88], None),
})
