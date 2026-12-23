# Tourmaline: hand-made rework of every Gen 5 Pokemon (and its forms). Same format as gen1.py:
#   NAME: (types or None = keep, [HP, Atk, Def, Speed, SpAtk, SpDef], [ability 1, ability 2, hidden] or None = keep)

FAMILIES = []


def fam(note, members):
    FAMILIES.append((note, members))


fam('Victini: Werte und eigene Tourmaline-Fähigkeiten bleiben.', {
    'VICTINI': (None, [100, 100, 100, 100, 100, 100], None),
})

fam('Serpifeu-Reihe: Serpiroyal bleibt Pflanze/Drache, schneller Verteidiger mit Umkehrung (Original-Werte).', {
    'SNIVY':     (None, [45, 45, 55, 63, 45, 55], None),
    'SERVINE':   (None, [60, 60, 75, 83, 60, 75], None),
    'SERPERIOR': (None, [75, 75, 95, 113, 75, 95], None),
})

fam('Floink-Reihe: Flambirex ist ein dicker physischer Angreifer. Speckschicht statt Donnerhand, Achtlos bleibt versteckt.', {
    'TEPIG':       (None, [65, 63, 45, 45, 45, 45], ['BLAZE', 'THICK_FAT', 'RECKLESS']),
    'PIGNITE':     (None, [90, 93, 55, 55, 70, 55], ['BLAZE', 'THICK_FAT', 'RECKLESS']),
    'EMBOAR':      (None, [110, 123, 65, 65, 100, 65], ['BLAZE', 'THICK_FAT', 'RECKLESS']),
    'EMBOAR_MEGA': (None, [110, 148, 75, 75, 110, 110], None),
})

fam('Ottaro-Reihe: Admurai bleibt Wasser/Kampf (Samurai), Misch-Angreifer. Die Hisui-Form ist physisch.', {
    'OSHAWOTT':       (None, [55, 55, 45, 45, 63, 45], None),
    'DEWOTT':         (None, [75, 75, 60, 60, 83, 60], None),
    'SAMUROTT':       (None, [95, 100, 85, 70, 108, 70], None),
    'SAMUROTT_HISUI': (None, [90, 108, 80, 85, 100, 65], None),
})

fam('Nagelotz-Reihe: Kukmarda wird wieder reines Normal (Unlicht passte nicht), schneller Späher.', {
    'PATRAT':  (None, [45, 55, 39, 42, 35, 39], None),
    'WATCHOG': (('NORMAL',), [70, 90, 70, 80, 60, 80], None),
})

fam('Yorkleff-Reihe: Bissbark wird wieder reines Normal (Unlicht passte nicht), physischer Angreifer.', {
    'LILLIPUP':  (None, [45, 60, 45, 55, 25, 45], None),
    'HERDIER':   (None, [65, 80, 65, 60, 35, 65], None),
    'STOUTLAND': (('NORMAL',), [85, 110, 90, 80, 45, 90], None),
})

fam('Felilou-Reihe: Kleoparda ist ein schneller Unruhestifter.', {
    'PURRLOIN': (None, [41, 50, 37, 66, 50, 37], None),
    'LIEPARD':  (None, [70, 95, 55, 110, 90, 50], None),
})

fam('Elementaraffen: drei gleich starke, schnelle Misch-Angreifer.', {
    'PANSAGE':  (None, [50, 53, 48, 64, 53, 48], None),
    'SIMISAGE': (None, [75, 98, 63, 101, 98, 63], None),
    'PANSEAR':  (None, [50, 53, 48, 64, 53, 48], None),
    'SIMISEAR': (None, [75, 98, 63, 101, 98, 63], None),
    'PANPOUR':  (None, [50, 53, 48, 64, 53, 48], None),
    'SIMIPOUR': (None, [75, 98, 63, 101, 98, 63], None),
})

fam('Somniam-Reihe: Somnivora ist ein langsamer, dicker Sonder-Angreifer.', {
    'MUNNA':    (None, [76, 25, 45, 24, 67, 55], None),
    'MUSHARNA': (None, [116, 55, 85, 29, 107, 95], None),
})

fam('Dusselgurr-Reihe: Fasasnob ist ein physischer Flieger.', {
    'PIDOVE':    (None, [50, 55, 50, 43, 36, 30], None),
    'TRANQUILL': (None, [62, 77, 62, 65, 50, 42], None),
    'UNFEZANT':  (None, [80, 115, 80, 93, 65, 55], None),
})

fam('Elezeba-Reihe: Zebritz wird wieder reines Elektro (Kampf passte nicht), sehr schneller Angreifer.', {
    'BLITZLE':   (None, [45, 60, 32, 76, 50, 32], None),
    'ZEBSTRIKA': (('ELECTRIC',), [75, 100, 63, 116, 80, 63], None),
})

fam('Kiesling-Reihe: Brockoloss ist ein langsamer Sand-Panzer (Original-Werte).', {
    'ROGGENROLA': (None, [55, 75, 85, 15, 25, 25], None),
    'BOLDORE':    (None, [70, 105, 105, 20, 50, 40], None),
    'GIGALITH':   (None, [85, 135, 130, 25, 60, 80], None),
})

fam('Fleknoil-Reihe: Fletiamo bleibt Psycho/Klang (Echoortung), schneller Unterstützer.', {
    'WOOBAT':  (None, [55, 45, 43, 72, 55, 43], None),
    'SWOOBAT': (None, [75, 60, 65, 120, 90, 65], None),
})

fam('Rotomurf-Reihe: Stalobor ist ein harter physischer Angreifer (Original-Werte).', {
    'DRILBUR':        (None, [60, 85, 40, 68, 30, 45], None),
    'EXCADRILL':      (None, [110, 135, 60, 88, 50, 65], None),
    'EXCADRILL_MEGA': (None, [116, 165, 103, 106, 65, 66], None),
})

fam('Ohrdoch: dicker Heiler ohne Entwicklung, Mega-Ohrdoch 100 darüber.', {
    'AUDINO':      (None, [110, 60, 90, 50, 65, 90], None),
    'AUDINO_MEGA': (None, [110, 60, 126, 50, 85, 134], None),
})

fam('Praktibalk-Reihe: Meistagrif ist ein langsamer, harter Angreifer (Original-Werte).', {
    'TIMBURR':    (None, [75, 80, 55, 35, 25, 35], None),
    'GURDURR':    (None, [85, 105, 85, 40, 40, 50], None),
    'CONKELDURR': (None, [105, 140, 95, 45, 55, 65], None),
})

fam('Schallquap-Reihe: Branawarz ist ein dicker Allrounder (Original-Werte).', {
    'TYMPOLE':    (None, [50, 50, 40, 64, 50, 40], None),
    'PALPITOAD':  (None, [75, 65, 55, 69, 65, 55], None),
    'SEISMITOAD': (None, [105, 95, 75, 74, 85, 75], None),
})

fam('Jiutesto und Karadonis: Kampf-Paar ohne Entwicklung, Jiutesto dick, Karadonis schnell.', {
    'THROH': (None, [120, 100, 85, 45, 30, 85], None),
    'SAWK':  (None, [75, 125, 75, 85, 30, 75], None),
})

fam('Strawickl-Reihe: Matrifol ist ein schneller physischer Angreifer.', {
    'SEWADDLE': (None, [45, 53, 70, 42, 40, 60], None),
    'SWADLOON': (None, [55, 63, 90, 42, 50, 80], None),
    'LEAVANNY': (None, [75, 103, 80, 92, 70, 80], None),
})

fam('Toxiped-Reihe: Cerapendra ist ein sehr schneller physischer Angreifer.', {
    'VENIPEDE':       (None, [30, 45, 59, 57, 30, 39], None),
    'WHIRLIPEDE':     (None, [40, 55, 99, 47, 40, 79], None),
    'SCOLIPEDE':      (None, [65, 105, 90, 115, 55, 70], None),
    'SCOLIPEDE_MEGA': (None, [62, 148, 161, 64, 76, 104], None),
})

fam('Waumboll-Reihe: Elfun bleibt Pflanze/Fee, sehr schneller Unterstützer mit Strolch.', {
    'COTTONEE':   (None, [40, 27, 60, 66, 37, 50], None),
    'WHIMSICOTT': (None, [60, 67, 85, 116, 77, 75], None),
})

fam('Lilminip-Reihe: Dressella speziell, die Hisui-Form physisch.', {
    'PETILIL':         (None, [45, 35, 50, 30, 70, 50], None),
    'LILLIGANT':       (None, [70, 60, 75, 90, 110, 75], None),
    'LILLIGANT_HISUI': (None, [70, 105, 75, 105, 50, 75], None),
})

fam('Barschuft und Salmagnis: alle Barschuft-Formen gleich stark, Salmagnis männlich physisch, weiblich speziell.', {
    'BASCULIN_RED_STRIPED':   (None, [70, 92, 65, 98, 80, 55], None),
    'BASCULIN_BLUE_STRIPED':  (None, [70, 92, 65, 98, 80, 55], None),
    'BASCULIN_WHITE_STRIPED': (None, [70, 92, 65, 98, 80, 55], None),
    'BASCULEGION_M':          (None, [120, 112, 65, 78, 80, 75], None),
    'BASCULEGION_F':          (None, [120, 92, 65, 78, 100, 75], None),
})

fam('Ganovil-Reihe: Rabigator ist ein schneller physischer Angreifer.', {
    'SANDILE':    (None, [50, 72, 35, 65, 35, 35], None),
    'KROKOROK':   (None, [60, 82, 45, 74, 45, 45], None),
    'KROOKODILE': (None, [95, 117, 80, 92, 65, 70], None),
})

fam('Flampion-Reihe: Flampivian ist ein Kraftprotz, der Trance-Modus kippt die Werte (Original-Werte, auch Galar).', {
    'DARUMAKA':                  (None, [70, 90, 45, 50, 15, 45], None),
    'DARMANITAN_STANDARD':       (None, [105, 140, 55, 95, 30, 55], None),
    'DARMANITAN_ZEN':            (None, [105, 30, 105, 55, 140, 105], None),
    'DARUMAKA_GALAR':            (None, [70, 90, 45, 50, 15, 45], None),
    'DARMANITAN_GALAR_STANDARD': (None, [105, 140, 55, 95, 30, 55], None),
    'DARMANITAN_GALAR_ZEN':      (None, [105, 160, 55, 135, 30, 55], None),
})

fam('Maracamba: Sonder-Angreifer ohne Entwicklung.', {
    'MARACTUS': (None, [75, 80, 70, 65, 110, 70], None),
})

fam('Lithomith-Reihe: Castellith ist ein physischer Panzer.', {
    'DWEBBLE': (None, [50, 65, 85, 55, 35, 35], None),
    'CRUSTLE': (None, [70, 105, 125, 45, 65, 75], None),
})

fam('Zurrokex-Reihe: Irokex ist ein Panzer auf beiden Seiten.', {
    'SCRAGGY':     (None, [50, 75, 70, 48, 35, 70], None),
    'SCRAFTY':     (None, [65, 90, 115, 58, 45, 115], None),
    'SCRAFTY_MEGA': (None, [67, 136, 145, 70, 55, 143], None),
})

fam('Symvolara: schneller Sonder-Angreifer ohne Entwicklung.', {
    'SIGILYPH': (None, [72, 58, 80, 97, 103, 80], None),
})

fam('Makabaja-Reihe: Echnatoll speziell, die Galar-Form Oghnatoll physisch.', {
    'YAMASK':       (None, [38, 30, 85, 30, 55, 65], None),
    'COFAGRIGUS':   (None, [58, 50, 145, 30, 95, 105], None),
    'YAMASK_GALAR': (None, [38, 55, 85, 30, 30, 65], None),
    'RUNERIGUS':    (None, [58, 95, 145, 30, 50, 105], None),
})

fam('Fossilien: Karippas ist ein Panzer, Aeropteryx eine Kanone mit Schwächling als Nachteil (Original-Werte).', {
    'TIRTOUGA':   (None, [54, 78, 103, 22, 53, 45], None),
    'CARRACOSTA': (None, [74, 108, 133, 32, 83, 65], None),
    'ARCHEN':     (None, [55, 112, 45, 70, 74, 45], None),
    'ARCHEOPS':   (None, [75, 140, 65, 110, 112, 65], None),
})

fam('Unratütox-Reihe: Deponitox ist ein physischer Angreifer.', {
    'TRUBBISH':      (None, [50, 50, 62, 65, 40, 62], None),
    'GARBODOR':      (None, [80, 95, 82, 75, 60, 82], None),
    'GARBODOR_GMAX': (None, [80, 125, 112, 95, 60, 102], None),
})

fam('Zorua-Reihe: Zoroark ist ein schneller Sonder-Angreifer. Grauensaura statt der Geister-Seele, wie bei Zorua.', {
    'ZORUA':         (None, [40, 65, 40, 65, 80, 40], None),
    'ZOROARK':       (None, [60, 105, 60, 105, 120, 60], ['ILLUSION', 'SHADOW_HEART', 'DREAD_AURA']),
    'ZORUA_HISUI':   (None, [35, 60, 40, 70, 85, 40], None),
    'ZOROARK_HISUI': (None, [55, 100, 60, 110, 125, 60], None),
})

fam('Picochilla-Reihe: Chillabell wird wieder reines Normal (Fee passte nicht), schneller Angreifer mit Wertelink.', {
    'MINCCINO': (None, [55, 50, 40, 75, 40, 40], None),
    'CINCCINO': (('NORMAL',), [75, 95, 60, 115, 65, 60], None),
})

fam('Mollimorba-Reihe: Morbitesse bleibt Psycho/Unlicht, Sp.-Verteidigerin.', {
    'GOTHITA':    (None, [45, 30, 50, 45, 55, 65], None),
    'GOTHORITA':  (None, [60, 45, 70, 55, 75, 85], None),
    'GOTHITELLE': (None, [70, 55, 95, 65, 95, 110], None),
})

fam('Monozyto-Reihe: Zytomega ist ein langsamer Sonder-Angreifer.', {
    'SOLOSIS':   (None, [45, 30, 40, 20, 105, 50], None),
    'DUOSION':   (None, [65, 40, 50, 30, 125, 60], None),
    'REUNICLUS': (None, [110, 65, 75, 30, 125, 85], None),
})

fam('Piccolente-Reihe: Swaroness ist ein schneller Misch-Angreifer.', {
    'DUCKLETT': (None, [62, 44, 50, 55, 44, 50], None),
    'SWANNA':   (None, [75, 87, 63, 98, 87, 63], None),
})

fam('Gelatini-Reihe: Gelatwino ist ein Sonder-Angreifer (Original-Werte).', {
    'VANILLITE': (None, [36, 50, 50, 44, 65, 60], None),
    'VANILLISH': (None, [51, 65, 65, 59, 80, 75], None),
    'VANILLUXE': (None, [71, 95, 85, 79, 110, 95], None),
})

fam('Sesokitz-Reihe: alle Jahreszeiten-Formen gleich, Kronjuwild ist ein schneller physischer Angreifer.', {
    'DEERLING_SPRING': (None, [60, 60, 50, 75, 40, 50], None),
    'DEERLING_SUMMER': (None, [60, 60, 50, 75, 40, 50], None),
    'DEERLING_AUTUMN': (None, [60, 60, 50, 75, 40, 50], None),
    'DEERLING_WINTER': (None, [60, 60, 50, 75, 40, 50], None),
    'SAWSBUCK_SPRING': (None, [80, 100, 70, 95, 60, 70], None),
    'SAWSBUCK_SUMMER': (None, [80, 100, 70, 95, 60, 70], None),
    'SAWSBUCK_AUTUMN': (None, [80, 100, 70, 95, 60, 70], None),
    'SAWSBUCK_WINTER': (None, [80, 100, 70, 95, 60, 70], None),
})

fam('Emolga: schneller Unterstützer ohne Entwicklung.', {
    'EMOLGA': (None, [70, 80, 65, 110, 85, 65], None),
})

fam('Laukaps und Schnuthelm: Tausch-Paar. Cavalanzas ist ein langsamer Ritter, Hydragil ein sehr schneller Sonder-Angreifer.', {
    'KARRABLAST': (None, [50, 75, 45, 60, 40, 45], None),
    'ESCAVALIER': (None, [70, 135, 105, 20, 60, 105], None),
    'SHELMET':    (None, [50, 40, 85, 25, 40, 65], None),
    'ACCELGOR':   (None, [80, 70, 40, 145, 100, 60], None),
})

fam('Tarnpignon-Reihe: Hutsassa ist ein dicker Verteidiger mit Belebekraft.', {
    'FOONGUS':   (None, [69, 55, 45, 15, 55, 55], None),
    'AMOONGUSS': (None, [120, 85, 80, 30, 85, 90], None),
})

fam('Quabbel-Reihe: Apoquallyp ist ein Sp.-Verteidiger.', {
    'FRILLISH':  (None, [55, 40, 50, 40, 65, 85], None),
    'JELLICENT': (None, [100, 60, 70, 60, 85, 105], None),
})

fam('Mamolida: riesige KP, Heiler ohne Entwicklung.', {
    'ALOMOMOLA': (None, [165, 75, 80, 65, 40, 45], None),
})

fam('Wattzapf-Reihe: Voltula ist ein schneller Sonder-Angreifer.', {
    'JOLTIK':     (None, [50, 47, 50, 65, 57, 50], None),
    'GALVANTULA': (None, [70, 77, 60, 108, 97, 60], None),
})

fam('Kastadur-Reihe: Tentantel ist ein extremer Panzer (Original-Werte).', {
    'FERROSEED':  (None, [44, 50, 91, 10, 24, 86], None),
    'FERROTHORN': (None, [74, 94, 131, 20, 54, 116], None),
})

fam('Klikk-Reihe: Klikdiklak ist ein physischer Angreifer (Original-Werte).', {
    'KLINK':     (None, [40, 55, 70, 30, 45, 60], None),
    'KLANG':     (None, [60, 80, 95, 50, 70, 85], None),
    'KLINKLANG': (None, [60, 100, 115, 90, 70, 85], None),
})

fam('Zapplardin-Reihe: Zapplarang wird wieder reines Elektro (wie seine Mega-Form) und hat durch Schwebe keine Schwäche.', {
    'TYNAMO':          (None, [35, 55, 40, 60, 45, 40], None),
    'EELEKTRIK':       (None, [65, 85, 70, 40, 75, 70], None),
    'EELEKTROSS':      (('ELECTRIC',), [85, 115, 80, 50, 105, 80], None),
    'EELEKTROSS_MEGA': (None, [86, 150, 80, 80, 135, 91], None),
})

fam('Pygraulon-Reihe: Megalon ist ein langsamer Sonder-Angreifer.', {
    'ELGYEM':   (None, [55, 55, 55, 30, 85, 55], None),
    'BEHEEYEM': (None, [75, 75, 75, 40, 125, 95], None),
})

fam('Lichtel-Reihe: Skelabra ist eine Sonder-Kanone (Original-Werte).', {
    'LITWICK':         (None, [50, 30, 55, 20, 65, 55], None),
    'LAMPENT':         (None, [60, 40, 60, 55, 95, 60], None),
    'CHANDELURE':      (None, [60, 55, 90, 80, 145, 90], None),
    'CHANDELURE_MEGA': (None, [60, 75, 113, 90, 175, 111], None),
})

fam('Milza-Reihe: Maxax ist ein harter physischer Drache (Original-Werte).', {
    'AXEW':    (None, [46, 87, 60, 57, 30, 40], None),
    'FRAXURE': (None, [66, 117, 70, 67, 40, 50], None),
    'HAXORUS': (None, [76, 147, 90, 97, 60, 70], None),
})

fam('Petznief-Reihe: Siberio bleibt Eis/Kampf, langsamer physischer Angreifer.', {
    'CUBCHOO': (None, [55, 70, 40, 40, 60, 40], None),
    'BEARTIC': (None, [95, 130, 80, 50, 70, 80], None),
})

fam('Frigometri: schneller Sp.-Verteidiger ohne Entwicklung.', {
    'CRYOGONAL': (None, [80, 50, 50, 105, 95, 135], None),
})

fam('Flunschlik: beide Formen dicke Verteidiger, die Galar-Form physisch.', {
    'STUNFISK':       (None, [109, 66, 84, 32, 81, 99], None),
    'STUNFISK_GALAR': (None, [109, 81, 99, 32, 66, 84], None),
})

fam('Lin-Fu-Reihe: Wie-Shu ist ein schneller physischer Angreifer.', {
    'MIENFOO':  (None, [45, 85, 50, 65, 55, 50], None),
    'MIENSHAO': (None, [65, 125, 60, 105, 95, 60], None),
})

fam('Shardrago: bleibt Drache/Feuer, physischer Angreifer ohne Entwicklung.', {
    'DRUDDIGON': (None, [77, 120, 90, 48, 60, 90], None),
})

fam('Golbit-Reihe: Golgantes ist ein physischer Angreifer.', {
    'GOLETT':      (None, [59, 74, 50, 35, 35, 50], None),
    'GOLURK':      (None, [89, 124, 80, 55, 55, 80], None),
    'GOLURK_MEGA': (None, [95, 160, 116, 58, 71, 114], None),
})

fam('Gladiantri-Reihe: Original-Werte, Gladimperio ist der langsame König.', {
    'PAWNIARD':  (None, [45, 85, 70, 60, 40, 40], None),
    'BISHARP':   (None, [65, 125, 100, 70, 60, 70], None),
    'KINGAMBIT': (None, [100, 135, 120, 50, 60, 85], None),
})

fam('Bisofank: bleibt Normal/Kampf, physischer Angreifer ohne Entwicklung.', {
    'BOUFFALANT': (None, [95, 110, 95, 55, 40, 95], None),
})

fam('Geronimatz-Reihe: Washakwil physisch, die Hisui-Form speziell.', {
    'RUFFLET':        (None, [70, 83, 50, 60, 37, 50], None),
    'BRAVIARY':       (None, [100, 123, 75, 80, 57, 75], None),
    'BRAVIARY_HISUI': (None, [110, 83, 70, 65, 112, 70], None),
})

fam('Skallyk-Reihe: Grypheldis ist eine Verteidigerin.', {
    'VULLABY':   (None, [70, 55, 75, 60, 45, 65], None),
    'MANDIBUZZ': (None, [110, 65, 105, 80, 55, 95], None),
})

fam('Furnifraß und Fermicula: Rivalen ohne Entwicklung, Furnifraß Misch-Angreifer, Fermicula schneller Panzer.', {
    'HEATMOR': (None, [85, 97, 66, 65, 105, 66], None),
    'DURANT':  (None, [58, 109, 112, 109, 48, 48], None),
})

fam('Kapuno-Reihe: zurück zu den Original-Werten (Kapuno hatte 360). Trikephalo bekommt Schattenherz statt der Flug-Seele.', {
    'DEINO':     (None, [52, 65, 50, 38, 45, 50], None),
    'ZWEILOUS':  (None, [72, 85, 70, 58, 65, 70], None),
    'HYDREIGON': (None, [92, 105, 90, 98, 125, 90], ['LEVITATE', 'DESPERATION', 'SHADOW_HEART']),
})

fam('Ignivor-Reihe: Ramoth ist ein Tänzer und Sonder-Angreifer (Original-Werte). Hexaplaga statt der Flug-Seele.', {
    'LARVESTA':  (None, [55, 85, 55, 60, 50, 55], None),
    'VOLCARONA': (None, [85, 60, 65, 100, 135, 105], ['FLAME_BODY', 'DANCE_FEVER', 'SWARM']),
})

fam('Legendäre und Mysteriöse: Werte und eigene Tourmaline-Fähigkeiten bleiben.', {
    'COBALION':            (None, [91, 90, 129, 108, 90, 72], None),
    'TERRAKION':           (None, [91, 129, 90, 108, 72, 90], None),
    'VIRIZION':            (None, [91, 90, 72, 108, 90, 129], None),
    'TORNADUS_INCARNATE':  (None, [79, 115, 70, 111, 125, 80], None),
    'TORNADUS_THERIAN':    (None, [79, 100, 80, 121, 110, 90], None),
    'THUNDURUS_INCARNATE': (None, [79, 115, 70, 111, 125, 80], None),
    'THUNDURUS_THERIAN':   (None, [79, 105, 70, 101, 145, 80], None),
    'RESHIRAM':            (None, [100, 120, 100, 90, 150, 120], None),
    'ZEKROM':              (None, [100, 150, 120, 90, 120, 100], None),
    'LANDORUS_INCARNATE':  (None, [89, 125, 90, 101, 115, 80], None),
    'LANDORUS_THERIAN':    (None, [89, 145, 90, 91, 105, 80], None),
    'KYUREM':              (None, [125, 130, 90, 95, 130, 90], None),
    'KYUREM_WHITE':        (None, [125, 120, 90, 95, 170, 100], None),
    'KYUREM_BLACK':        (None, [125, 170, 100, 95, 120, 90], None),
    'KELDEO_ORDINARY':     (None, [91, 72, 90, 108, 129, 90], None),
    'KELDEO_RESOLUTE':     (None, [91, 72, 90, 108, 129, 90], None),
    'MELOETTA_ARIA':       (None, [100, 77, 77, 90, 128, 128], None),
    'MELOETTA_PIROUETTE':  (None, [100, 128, 90, 128, 77, 77], None),
})
