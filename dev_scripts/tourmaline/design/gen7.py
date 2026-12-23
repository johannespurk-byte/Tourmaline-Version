# Tourmaline: hand-made rework of every Gen 7 Pokemon (and its forms). Same format as gen1.py:
#   NAME: (types or None = keep, [HP, Atk, Def, Speed, SpAtk, SpDef], [ability 1, ability 2, hidden] or None = keep)
# Totem forms get the same base stats as their normal form (as in Gen 1); they keep their single ability.

FAMILIES = []
MACROS = []


def fam(note, members):
    FAMILIES.append((note, members))


fam('Bauz-Reihe: Silvarro bleibt Pflanze/Geist, Misch-Angreifer (Original-Werte). Die Hisui-Form bekommt Langstrecke statt Donnerhand.', {
    'ROWLET':          (None, [68, 55, 55, 42, 50, 50], None),
    'DARTRIX':         (None, [78, 75, 75, 52, 70, 70], None),
    'DECIDUEYE':       (None, [78, 107, 75, 70, 100, 100], None),
    'DECIDUEYE_HISUI': (None, [88, 112, 80, 60, 95, 95], ['OVERGROW', 'LONG_REACH', 'SCRAPPY']),
})

fam('Flamiau-Reihe: Fuegro bleibt Feuer/Unlicht, physischer Ringer (Original-Werte).', {
    'LITTEN':     (None, [45, 65, 40, 70, 60, 40], None),
    'TORRACAT':   (None, [65, 85, 50, 90, 80, 50], None),
    'INCINEROAR': (None, [95, 115, 90, 60, 80, 90], None),
})

fam('Robball-Reihe: Primarene bleibt Wasser/Fee, Sonder-Angreiferin (Original-Werte).', {
    'POPPLIO':   (None, [50, 54, 54, 40, 66, 56], None),
    'BRIONNE':   (None, [60, 69, 69, 50, 91, 81], None),
    'PRIMARINA': (None, [80, 74, 74, 60, 126, 116], None),
})

fam('Peppeck-Reihe: Tukanon ist ein langsamer physischer Flieger.', {
    'PIKIPEK':   (None, [35, 75, 30, 65, 30, 30], None),
    'TRUMBEAK':  (None, [55, 85, 50, 75, 40, 50], None),
    'TOUCANNON': (None, [80, 120, 75, 60, 75, 75], None),
})

fam('Mangunior-Reihe: Manguspektor wird wieder reines Normal (Unlicht passte nicht), physischer Angreifer mit Beschattung. Die Totem-Form bekommt dieselben Werte.', {
    'YUNGOOS':        (None, [48, 70, 30, 45, 30, 30], None),
    'GUMSHOOS':       (('NORMAL',), [95, 120, 70, 50, 55, 70], None),
    'GUMSHOOS_TOTEM': (None, [95, 120, 70, 50, 55, 70], None),
})

fam('Mabula-Reihe: Donarion ist eine langsame Sonder-Kanone (Original-Werte).', {
    'GRUBBIN':        (None, [47, 62, 45, 46, 55, 45], None),
    'CHARJABUG':      (None, [57, 82, 95, 36, 55, 75], None),
    'VIKAVOLT':       (None, [77, 70, 90, 43, 145, 75], None),
    'VIKAVOLT_TOTEM': (None, [77, 70, 90, 43, 145, 75], None),
})

fam('Krabbox-Reihe: Krawell ist ein langsamer physischer Angreifer.', {
    'CRABRAWLER':        (None, [47, 82, 57, 63, 42, 47], None),
    'CRABOMINABLE':      (None, [100, 135, 80, 45, 65, 75], None),
    'CRABOMINABLE_MEGA': (None, [105, 160, 136, 34, 63, 115], None),
})

fam('Choreogel: alle vier Tanzstile gleich stark, schneller Sonder-Angreifer ohne Entwicklung.', {
    'ORICORIO_BAILE':   (None, [75, 60, 70, 105, 115, 75], None),
    'ORICORIO_POM_POM': (None, [75, 60, 70, 105, 115, 75], None),
    'ORICORIO_PAU':     (None, [75, 60, 70, 105, 115, 75], None),
    'ORICORIO_SENSU':   (None, [75, 60, 70, 105, 115, 75], None),
})

fam('Wommel-Reihe: Bandelby ist ein sehr schneller Sonder-Angreifer.', {
    'CUTIEFLY':       (None, [40, 45, 40, 84, 55, 40], None),
    'RIBOMBEE':       (None, [60, 55, 65, 125, 100, 75], None),
    'RIBOMBEE_TOTEM': (None, [60, 55, 65, 125, 100, 75], None),
})

fam('Wuffels-Reihe: Wolwerock je nach Tageszeit schneller oder robuster (Original-Werte).', {
    'ROCKRUFF':           (None, [45, 65, 40, 60, 30, 40], None),
    'ROCKRUFF_OWN_TEMPO': (None, [45, 65, 40, 60, 30, 40], None),
    'LYCANROC_MIDDAY':    (None, [75, 115, 65, 112, 55, 65], None),
    'LYCANROC_MIDNIGHT':  (None, [85, 115, 75, 82, 55, 75], None),
    'LYCANROC_DUSK':      (None, [75, 117, 65, 110, 55, 65], None),
})

fam('Lusardin: Einzel- und Schwarmform bleiben (Original-Werte).', {
    'WISHIWASHI_SOLO':   (None, [45, 20, 20, 40, 25, 25], None),
    'WISHIWASHI_SCHOOL': (None, [45, 140, 130, 30, 140, 135], None),
})

fam('Garstella-Reihe: Aggrostella ist ein extremer Panzer (Original-Werte).', {
    'MAREANIE': (None, [50, 53, 62, 45, 43, 52], None),
    'TOXAPEX':  (None, [50, 63, 152, 35, 53, 142], None),
})

fam('Pampuli-Reihe: Pampross ist ein langsamer, dicker physischer Angreifer (Original-Werte).', {
    'MUDBRAY':  (None, [70, 100, 70, 45, 45, 55], None),
    'MUDSDALE': (None, [100, 125, 100, 35, 55, 85], None),
})

fam('Araqua-Reihe: Aranestro ist ein Sp.-Verteidiger mit Wasserblase.', {
    'DEWPIDER':        (None, [38, 40, 52, 27, 40, 72], None),
    'ARAQUANID':       (None, [75, 75, 95, 45, 55, 135], None),
    'ARAQUANID_TOTEM': (None, [75, 75, 95, 45, 55, 135], None),
})

fam('Imantis-Reihe: Mantidea ist ein langsamer physischer Angreifer.', {
    'FOMANTIS':       (None, [40, 55, 35, 35, 50, 35], None),
    'LURANTIS':       (None, [70, 105, 90, 45, 80, 90], None),
    'LURANTIS_TOTEM': (None, [70, 105, 90, 45, 80, 90], None),
})

fam('Bubungus-Reihe: Lamellux war mit 405 zu schwach, jetzt ein Sp.-Verteidiger mit 470.', {
    'MORELULL':  (None, [40, 35, 55, 15, 65, 75], None),
    'SHIINOTIC': (None, [75, 45, 90, 35, 100, 125], None),
})

fam('Molunk-Reihe: Amfira ist eine sehr schnelle Sonder-Angreiferin (Original-Werte).', {
    'SALANDIT':       (None, [48, 44, 40, 77, 71, 40], None),
    'SALAZZLE':       (None, [68, 64, 60, 117, 111, 60], None),
    'SALAZZLE_TOTEM': (None, [68, 64, 60, 117, 111, 60], None),
})

fam('Velursi-Reihe: Kosturso ist ein dicker physischer Angreifer.', {
    'STUFFUL': (None, [70, 75, 50, 50, 45, 50], None),
    'BEWEAR':  (None, [120, 125, 80, 60, 55, 60], None),
})

fam('Frubberl-Reihe: Fruyal ist eine physische Angreiferin (Original-Werte, erste Stufen bewusst klein).', {
    'BOUNSWEET': (None, [42, 30, 38, 32, 30, 38], None),
    'STEENEE':   (None, [52, 40, 48, 62, 40, 48], None),
    'TSAREENA':  (None, [72, 120, 98, 72, 50, 98], None),
})

fam('Curelei, Kommandutan und Quartermak: Unterstützer ohne Entwicklung. Quartermak bekommt Adrenalin statt Donnerhand.', {
    'COMFEY':    (None, [51, 52, 90, 100, 82, 110], None),
    'ORANGURU':  (None, [90, 60, 80, 60, 90, 110], None),
    'PASSIMIAN': (None, [100, 120, 90, 80, 40, 60], ['RECEIVER', 'GUTS', 'DEFIANT']),
})

fam('Reißlaus-Reihe: Tectass ist ein physischer Panzer (Original-Werte).', {
    'WIMPOD':         (None, [25, 35, 40, 80, 20, 30], None),
    'GOLISOPOD':      (None, [75, 125, 140, 40, 60, 90], None),
    'GOLISOPOD_MEGA': (None, [75, 150, 175, 40, 70, 120], None),
})

fam('Sankabuh-Reihe: Colossand ist ein langsamer Panzer.', {
    'SANDYGAST': (None, [55, 55, 80, 15, 70, 45], None),
    'PALOSSAND': (None, [85, 75, 110, 35, 100, 75], None),
})

fam('Gufa: extremer Panzer ohne Entwicklung, statt 410 jetzt 470.', {
    'PYUKUMUKU': (None, [70, 60, 140, 10, 40, 150], None),
})

fam('Typ:Null: hatte 570, so viel wie ein Legendäres. Es entwickelt sich aber noch zu Amigento; jetzt 534 (Original). Amigento bleibt bei 570.', {
    'TYPE_NULL': (None, [95, 95, 95, 59, 95, 95], None),
})

fam('Weitere Pokémon ohne Entwicklung: Koalelu, Tortunator, Togedemaru, Mimigma, Knirfish, Sen-Long und Moruda. Totem-Formen bekommen dieselben Werte.', {
    'KOMALA':                  (None, [65, 115, 65, 65, 75, 95], None),
    'TURTONATOR':              (None, [60, 78, 135, 36, 91, 85], None),
    'TOGEDEMARU':              (None, [70, 105, 70, 100, 45, 80], None),
    'TOGEDEMARU_TOTEM':        (None, [70, 105, 70, 100, 45, 80], None),
    'MIMIKYU_DISGUISED':       (None, [55, 90, 80, 96, 50, 105], None),
    'MIMIKYU_BUSTED':          (None, [55, 90, 80, 96, 50, 105], None),
    'MIMIKYU_TOTEM_DISGUISED': (None, [55, 90, 80, 96, 50, 105], None),
    'MIMIKYU_BUSTED_TOTEM':    (None, [55, 90, 80, 96, 50, 105], None),
    'BRUXISH':                 (None, [68, 105, 70, 92, 70, 70], None),
    'DRAMPA':                  (None, [78, 60, 85, 36, 135, 91], None),
    'DRAMPA_MEGA':             (None, [84, 87, 119, 38, 160, 127], None),
    'DHELMISE':                (None, [70, 131, 100, 40, 86, 90], None),
})

fam('Miniras-Reihe: zurück zu den Original-Werten (Miniras hatte 360). Grandiras ist ein Panzer mit Angriff.', {
    'JANGMO_O':      (None, [45, 55, 65, 45, 45, 45], None),
    'HAKAMO_O':      (None, [55, 75, 90, 65, 65, 70], None),
    'KOMMO_O':       (None, [75, 110, 125, 85, 100, 105], None),
    'KOMMO_O_TOTEM': (None, [75, 110, 125, 85, 100, 105], None),
})

fam('Cosmog, Cosmovum, Venicro und Meltan: Vorstufen hatten 570–580, so viel wie Legendäre. Sie bekommen ihre Original-Werte; die Endstufen bleiben.', {
    'COSMOG':  (None, [43, 29, 31, 37, 29, 31], None),
    'COSMOEM': (None, [43, 29, 131, 37, 29, 131], None),
    'POIPOLE': (None, [67, 73, 67, 73, 73, 67], None),
    'MELTAN':  (None, [46, 65, 65, 34, 55, 35], None),
})

fam('Kapu-Wächter, Solgaleo, Lunala, Ultrabestien und Mysteriöse: Werte und eigene Tourmaline-Fähigkeiten bleiben.', {
    'TAPU_KOKO':              (None, [70, 115, 85, 130, 95, 75], None),
    'TAPU_LELE':              (None, [70, 85, 75, 95, 130, 115], None),
    'TAPU_BULU':              (None, [70, 130, 115, 75, 85, 95], None),
    'TAPU_FINI':              (None, [70, 75, 115, 85, 95, 130], None),
    'SOLGALEO':               (None, [137, 137, 107, 97, 113, 89], None),
    'LUNALA':                 (None, [137, 113, 89, 97, 137, 107], None),
    'NIHILEGO':               (None, [109, 53, 47, 103, 127, 131], None),
    'BUZZWOLE':               (None, [107, 139, 139, 79, 53, 53], None),
    'PHEROMOSA':              (None, [71, 137, 37, 151, 137, 37], None),
    'XURKITREE':              (None, [84, 90, 71, 84, 170, 71], None),
    'CELESTEELA':             (None, [97, 103, 106, 50, 111, 103], None),
    'KARTANA':                (None, [59, 181, 131, 109, 59, 31], None),
    'GUZZLORD':               (None, [223, 101, 53, 43, 97, 53], None),
    'NECROZMA':               (None, [97, 107, 101, 79, 127, 89], None),
    'NECROZMA_DUSK_MANE':     (None, [97, 157, 127, 77, 113, 109], None),
    'NECROZMA_DAWN_WINGS':    (None, [97, 113, 109, 77, 157, 127], None),
    'NECROZMA_ULTRA':         (None, [97, 167, 97, 129, 167, 97], None),
    'MAGEARNA':               (None, [80, 95, 115, 65, 130, 115], None),
    'MAGEARNA_ORIGINAL':      (None, [80, 95, 115, 65, 130, 115], None),
    'MAGEARNA_MEGA':          (None, [80, 125, 115, 95, 170, 115], None),
    'MAGEARNA_ORIGINAL_MEGA': (None, [80, 125, 115, 95, 170, 115], None),
    'MARSHADOW':              (None, [90, 125, 80, 125, 90, 90], None),
    'NAGANADEL':              (None, [77, 74, 77, 128, 137, 77], None),
    'STAKATAKA':              (None, [61, 131, 211, 13, 53, 101], None),
    'BLACEPHALON':            (None, [53, 127, 53, 107, 151, 79], None),
    'ZERAORA':                (None, [88, 112, 75, 143, 102, 80], None),
    'ZERAORA_MEGA':           (None, [88, 157, 75, 153, 147, 80], None),
    'MELMETAL':               (None, [135, 143, 143, 34, 80, 65], None),
    'MELMETAL_GMAX':          (None, [135, 163, 163, 64, 90, 85], None),
})
