"""Tourmaline: ALL trainers of the game in the order of the story, their teams chosen by hand (used by make_trainers.py).
   STORY is a list of (heading, note under it, trainers). A trainer is one of
     normal(NAME, who that is, head, level, 'NORMAL', 'HARD', 'EXTREME')       everybody on the way
     boss(NAME, who that is, head, level, 'NORMAL', 'HARD', 'EXTREME')         the important ones: raised stats, tactics, Mega Evolution
   Both have an own team for every mode; HARD is one level higher, EXTREME two
   The last POKeMON is the strongest one: the SIGNATURE. It has the given level, the others one less.
   With a Mega Stone behind it (HERACROSS@HERACRONITE) it Mega Evolves; the other items are chosen by the generator.
   MOVES: moves that are chosen by hand, (trainer, mode) -> POKeMON -> 'ABILITY@ITEM: four moves' (or only the moves).
   A trainer name fits to all that begin with it. For all others the generator chooses.
   BATTLE: what else happens, (trainer, mode) -> lines for the trainer ('') and for a POKeMON (SIGNATURE = the last one)."""


def head(name, cls, pic, gender, music, *more, ai='Smart Trainer'):
    return ['Name: ' + name, 'Class: ' + cls, 'Pic: ' + pic, 'Gender: ' + gender, 'Music: ' + music, 'Double Battle: No', 'AI: ' + ai, *more]


def normal(name, note, head_, level, *teams):
    return dict(name=name, note=note, head=head_, level=level, boss=False, teams=dict(zip(('Normal', 'Hard', 'Extreme'), teams)))


def boss(name, note, head_, level, *teams):
    return dict(name=name, note=note, head=head_, level=level, boss=True, teams=dict(zip(('Normal', 'Hard', 'Extreme'), teams)))


EASY, BASIC, SMART, ACE = 'Check Bad Move / Try To Faint', 'Basic Trainer', 'Smart Trainer', 'Smart Trainer / Ace Pokemon'
GYM = 'Battle Music: MUS_TM_VS_GYM_LEADER'

# ------------------------------------------------------------------ the rivals
LINNEA = head('LINNEA', 'Rival', 'Linnea', 'Female', 'Linnea', 'Mugshot: Pink')
CORVIN = head('CORVIN', 'Rival', 'Corvin', 'Male', 'Corvin', 'Mugshot: Navy')
CORVIN_VILLAGE = head('CORVIN', 'Rival', 'Corvin', 'Male', 'Corvin', 'Mugshot: Navy', ai=ACE)
LINNEA_TOWER = head('LINNEA', 'Rival', 'Linnea', 'Female', 'Linnea', 'Mugshot: Pink', 'Environment: Beach',
                    "Text Start: LINNEA: The keeper can wait.\\nYou can't! | LINNEA: Der Wärter kann warten.\\nDu nicht!",
                    "Text Last Pokemon: LINNEA: One left. That's when\\nI get dangerous! | LINNEA: Nur noch eins. Genau dann\\nwerde ich gefährlich!",
                    "Text Mega: LINNEA: Ears up, LOPUNNY!\\nNow we really hop! | LINNEA: Ohren hoch, SCHLAPOR!\\nJetzt wird gehüpft!", ai=ACE)
LINNEA_SNOW = head('LINNEA', 'Rival', 'Linnea', 'Female', 'Linnea', 'Mugshot: Pink', 'Environment: Snow',
                   "Text Start: LINNEA: Snowball fight!\\nBut with POKéMON! | LINNEA: Schneeballschlacht!\\nAber mit POKéMON!",
                   "Text First Loss: LINNEA: My toes are cold,\\nbut my heart is on fire! | LINNEA: Meine Zehen sind kalt,\\naber mein Herz brennt!",
                   "Text Last Pokemon: LINNEA: LOPUNNY, show them\\nhow one dances on ice! | LINNEA: SCHLAPOR, zeig mal,\\nwie man auf Eis tanzt!",
                   "Text Mega: LINNEA: Higher than the\\nFROSTHORN, LOPUNNY! | LINNEA: Höher als das\\nFROSTHORN, SCHLAPOR!", ai=ACE)
CORVIN_BEACH = head('CORVIN', 'Rival', 'Corvin', 'Male', 'Corvin', 'Mugshot: Navy', 'Environment: Puddle', 'Battle Music: MUS_TM_VS_RIVAL',
                    "Text Start: CORVIN: No excuses today.\\nNeither yours nor mine. | CORVIN: Heute keine Ausreden.\\nWeder deine noch meine.",
                    "Text First Loss: CORVIN: Good. So you really\\nhave got better. | CORVIN: Gut. Du bist also\\nwirklich besser geworden.",
                    "Text Last Pokemon: CORVIN: We don't lose on this\\nbeach. Not a second time! | CORVIN: An diesem Strand verlieren\\nwir nicht. Kein zweites Mal!",
                    "Text Mega: CORVIN: I have planned this move\\nfor weeks, LUCARIO. Now! | CORVIN: Diesen Zug plane ich seit\\nWochen, LUCARIO. Jetzt!", ai=ACE)

# What stands behind the name -> (partner of LINNEA, partner of CORVIN): '' = the player has FERNAWN
PARTNER = {'': ('GILLKIN', 'KINDLUP'), '_FIRE': ('FERNAWN', 'GILLKIN'), '_WATER': ('KINDLUP', 'FERNAWN')}
GROWN = {'GILLKIN': 'AXOLURK', 'KINDLUP': 'RIMEWULF', 'FERNAWN': 'STAGLADE'}
STARTER = {'': 'FERNAWN', '_FIRE': 'KINDLUP', '_WATER': 'GILLKIN'}


def lab(end):
    l, c = PARTNER[end]
    return [boss('ISLE_LINNEA_LAB' + end, 'LINNEA, wenn du %s hast' % STARTER[end], LINNEA, 5, l, l, l),
            boss('ISLE_CORVIN_1' + end, 'CORVIN, wenn du %s hast' % STARTER[end], CORVIN, 5, c, c, c)]


def corvin_village(end):
    """the raven and RIOLU are always there, the third one fits to his partner"""
    c = PARTNER[end][1]
    third = 'SANDILE' if c == 'KINDLUP' else 'HOUNDOUR'
    return boss('ISLE_CORVIN_2' + end, 'CORVIN, wenn du %s hast' % STARTER[end], CORVIN_VILLAGE, 12,
                'ROOKIDEE %s RIOLU %s' % (third, c),
                'ROOKIDEE %s ARON SKORUPI RIOLU %s' % (third, c),
                'CORVISQUIRE %s ARON ABSOL LUCARIO %s' % (third, GROWN[c]))


def linnea_tower(end):
    l = PARTNER[end][0]
    third = 'MARILL' if l == 'KINDLUP' else 'VULPIX'
    return boss('ISLE_LINNEA' + end, 'LINNEA, wenn du %s hast' % STARTER[end], LINNEA_TOWER, 17,
                'SWABLU_ETERNIA TOGETIC %s %s LOPUNNY' % (third, GROWN[l]),
                'SWABLU_ETERNIA FLAAFFY_ETERNIA %s TOGETIC %s LOPUNNY' % (third, GROWN[l]),
                'SWABLU_ETERNIA FLAAFFY_ETERNIA %s TOGETIC %s LOPUNNY@LOPUNNITE' % (third.replace('MARILL', 'AZUMARILL'), GROWN[l]))


def linnea_gym(end):
    l = PARTNER[end][0]
    third = 'AZUMARILL' if l == 'KINDLUP' else 'VULPIX_ALOLA'
    return boss('ISLE_LINNEA_2' + end, 'LINNEA, wenn du %s hast' % STARTER[end], LINNEA_SNOW, 24,
                'FLAAFFY_ETERNIA TOGETIC %s %s LOPUNNY' % (third, GROWN[l]),
                'FLAAFFY_ETERNIA ALTARIA_ETERNIA TOGETIC %s %s LOPUNNY' % (third, GROWN[l]),
                'AMPHAROS_ETERNIA ALTARIA_ETERNIA TOGEKISS %s %s LOPUNNY@LOPUNNITE' % (third.replace('VULPIX_ALOLA', 'NINETALES_ALOLA'), GROWN[l]))


def corvin_beach(end):
    c = PARTNER[end][1]
    third = 'SANDILE' if c == 'KINDLUP' else 'HOUNDOUR'
    return boss('ISLE_CORVIN_3' + end, 'CORVIN, wenn du %s hast' % STARTER[end], CORVIN_BEACH, 26,
                'CORVISQUIRE %s ARON %s LUCARIO' % (third, GROWN[c]),
                'CORVISQUIRE %s ARON SKORUPI %s LUCARIO' % (third, GROWN[c]),
                'CORVISQUIRE %s METANG ABSOL %s LUCARIO@LUCARIONITE' % (dict(SANDILE='KROKOROK', HOUNDOUR='HOUNDOOM')[third], GROWN[c]))


# ------------------------------------------------------------------ the story
STORY = [
    ('1. INSEL CORALIA: das LABOR', 'Der erste Kampf, eins gegen eins. Was _FIRE und _WATER bedeutet, steht oben bei DIE RIVALEN.',
     [t for end in PARTNER for t in lab(end)]),

    ('2. INSELPFAD: der Weg nach MOOSHAIN', '', [
        normal('ISLE_JONAS', 'JONAS: Hier ist sein Wald, jedenfalls bis zu dem Baum da', head('JONAS', 'Youngster', 'Youngster', 'Male', 'Male', ai=EASY), 8,
               'FLETCHLING SEEDOT',
               'FLETCHLING SPINARAK SEEDOT',
               'FLETCHLING SPINARAK ODDISH SEEDOT'),
        normal('ISLE_MIRA', 'MIRA: das süßeste Team der Insel. Sie spricht von HASPIROR', head('MIRA', 'Lass', 'Lass', 'Female', 'Girl', ai=EASY), 9,
               'PICHU BUNEARY',
               'PICHU MARILL BUNEARY',
               'PICHU MARILL CLEFFA BUNEARY'),
        normal('ISLE_BENNO', 'BENNO: Da ist der Wurm drin', head('BENNO', 'Bug Catcher', 'Bug Catcher', 'Male', 'Male', ai=EASY), 9,
               'CATERPIE_ETERNIA GRUBBIN',
               'CATERPIE_ETERNIA SEWADDLE GRUBBIN',
               'METAPOD_ETERNIA VENIPEDE SEWADDLE GRUBBIN'),
        normal('ISLE_LEONIE', 'LEONIE: Picknick mit Pilzen. Sie spricht von KNILZ', head('LEONIE', 'Picnicker', 'Picnicker', 'Female', 'Girl', ai=BASIC), 10,
               'PARAS SHROOMISH',
               'PARAS MORELULL SHROOMISH',
               'PARAS FOONGUS MORELULL SHROOMISH'),
        normal('ISLE_HANNES', 'HANNES: An ihm und seinen Brocken kommt keiner vorbei', head('HANNES', 'Hiker', 'Hiker', 'Male', 'Hiker', ai=BASIC), 10,
               'ARON_ETERNIA MACHOP ROLYCOLY_ETERNIA',
               'ARON_ETERNIA MACHOP MUNCHLAX ROLYCOLY_ETERNIA',
               'GEODUDE MAKUHITA MUNCHLAX ROLYCOLY_ETERNIA'),
    ]),

    ('3. KÜSTE: der Weg zum LEUCHTTURM', '', [
        normal('ISLE_NELE', 'NELE: treibt mit AZURILL im Schwimmring', head('NELE', 'Tuber F', 'Tuber F', 'Female', 'Girl', ai=EASY), 6,
               'PSYDUCK AZURILL',
               'PSYDUCK WOOPER AZURILL',
               'PSYDUCK WOOPER LOTAD AZURILL'),
        normal('ISLE_OLAF', 'OLAF: sein bester Fang', head('OLAF', 'Fisherman', 'Fisherman', 'Male', 'Hiker', ai=EASY), 7,
               'REMORAID KRABBY',
               'REMORAID STARYU KRABBY',
               'REMORAID CHINCHOU STARYU KRABBY'),
        normal('ISLE_KAI', 'KAI: hat jedes Meer befahren', head('KAI', 'Sailor', 'Sailor', 'Male', 'Male', ai=EASY), 8,
               'WINGULL MACHOP TENTACOOL',
               'WINGULL MACHOP SPHEAL_ETERNIA TENTACOOL',
               'WINGULL MACHOP CHINCHOU TENTACOOL'),
    ]),

    ('4. MOOSHAIN: CORVIN vor der ARENA', 'Vor der Prüfung. Sein Rabe und RIOLU sind immer dabei.', [corvin_village(end) for end in PARTNER]),

    ('5. MOOSHAIN: die PFLANZEN-PRÜFUNG', 'Erst SILVAN in seinem Haus, dann die drei im BLÜTENWALD.', [
        boss('ISLE_SILVAN', 'SILVAN, der HAINWÄCHTER. Signature: MOGELBAUM',
             head('SILVAN', 'Grove Warden', 'Silvan', 'Male', 'Cool', GYM, 'Mugshot: Green',
                  "Text Last Pokemon: SILVAN: You think that's a tree?\\nLook again! | SILVAN: Du hältst das für einen Baum?\\nSieh genau hin!", ai=ACE), 14,
             'COTTONEE EXEGGCUTE PHANTUMP SUDOWOODO',
             'COTTONEE NUZLEAF FERROSEED FOONGUS PHANTUMP SUDOWOODO',
             'WHIMSICOTT LOMBRE FERROSEED FOONGUS PHANTUMP SUDOWOODO'),
        normal('ISLE_FLORA', 'FLORA: Blumen, dazu ihre SONNENBLUME', head('FLORA', 'Aroma Lady', 'Aroma Lady', 'Female', 'Female', ai=BASIC), 12,
               'FLABEBE SUNKERN BUDEW_ETERNIA',
               'HOPPIP FLABEBE SUNKERN BUDEW_ETERNIA',
               'FLABEBE COMFEY SUNFLORA BUDEW_ETERNIA'),
        normal('ISLE_TILL', 'TILL: Käfer aus dem Wald', head('TILL', 'Bug Catcher', 'Bug Catcher', 'Male', 'Male', ai=BASIC), 13,
               'PARAS SEWADDLE BEEDRILL',
               'PARAS SEWADDLE NINCADA BEEDRILL',
               'PARAS SEWADDLE HERACROSS BEEDRILL'),
        normal('ISLE_RUNA', 'RUNA: bewacht den ALTAR', head('RUNA', 'Pkmn Ranger', 'Pokemon Ranger F', 'Female', 'Girl', ai=BASIC), 13,
               'MISDREAVUS DEERLING GROWLITHE_HISUI',
               'MISDREAVUS EEVEE DEERLING GROWLITHE_HISUI',
               'MISDREAVUS DEERLING ABSOL GROWLITHE_HISUI'),
    ]),

    ('6. ARENA VON MOOSHAIN (Käfer): SEIDEN-ORDEN', 'Alle haben Käfer. Beim Kampf gegen SERICA liegt von Anfang an ein Klebenetz.', [
        normal('ISLE_LUIS', 'LUIS: fängt sie mit dem Netz im Flug', head('LUIS', 'Bug Catcher', 'Bug Catcher', 'Male', 'Male', ai=BASIC), 14,
               'BUTTERFREE COMBEE YANMA',
               'BUTTERFREE COMBEE VOLBEAT YANMA',
               'BUTTERFREE COMBEE NINJASK YANMA'),
        normal('ISLE_ANNI', 'ANNI: zählt 4218 Fäden', head('ANNI', 'Lass', 'Lass', 'Female', 'Girl', ai=BASIC), 15,
               'SURSKIT JOLTIK CUTIEFLY',
               'SURSKIT JOLTIK LEDYBA CUTIEFLY',
               'MASQUERAIN JOLTIK LEDIAN CUTIEFLY'),
        normal('ISLE_ROSALIE', 'ROSALIE: tanzende Flügel, erst WAUMPEL, dann Kokon', head('ROSALIE', 'Aroma Lady', 'Aroma Lady', 'Female', 'Female', ai=BASIC), 15,
               'ILLUMISE DUSTOX BEAUTIFLY',
               'VOLBEAT ILLUMISE DUSTOX BEAUTIFLY',
               'VOLBEAT ILLUMISE BUTTERFREE DUSTOX BEAUTIFLY'),
        normal('ISLE_KURT', 'KURT: seine Sammlung mit Panzer und Stachel', head('KURT', 'Bug Maniac', 'Bug Maniac', 'Male', 'Suspicious', ai=BASIC), 15,
               'DWEBBLE SKORUPI_ETERNIA KARRABLAST',
               'DWEBBLE VENIPEDE SKORUPI_ETERNIA KARRABLAST',
               'DWEBBLE SHEDINJA SKORUPI_ETERNIA ESCAVALIER'),
        normal('ISLE_FRIEDA', 'FRIEDA: Die Käfer waren schneller beim Kuchen', head('FRIEDA', 'Picnicker', 'Picnicker', 'Female', 'Girl', ai=BASIC), 15,
               'VENIPEDE NINCADA SIZZLIPEDE',
               'VENIPEDE NINCADA PARAS SIZZLIPEDE',
               'VENIPEDE NINJASK LEDIAN PARAS SIZZLIPEDE'),
        normal('ISLE_NADJA', 'NADJA: die Beste vor SERICA, nur Spinnen', head('NADJA', 'Cooltrainer', 'Cooltrainer F', 'Female', 'Cool'), 16,
               'SPINARAK DEWPIDER SPIDOPS',
               'SPINARAK DEWPIDER JOLTIK SPIDOPS',
               'ARIADOS DEWPIDER JOLTIK SPIDOPS'),
        boss('ISLE_SERICA', 'SERICA, die 1. ARENALEITERIN. Signature: VIVILLON, in Extreme als MEGA-VIVILLON',
             head('SERICA', 'Leader', 'Serica', 'Female', 'Female', GYM, 'Items: Super Potion', 'Mugshot: Purple', 'Starting Status: Sticky Web Player',
                  "Text Start: SERICA: You are already\\nstanding in my web! | SERICA: Du stehst längst\\nin meinem Netz!",
                  "Text Last Pokemon: SERICA: My finest thread\\nhas wings, VIVILLON! | SERICA: Mein feinster Faden\\nhat Flügel, VIVILLON!",
                  "Text Mega: SERICA: Break out of your cocoon,\\nVIVILLON! | SERICA: Sprenge deinen Kokon,\\nVIVILLON!", ai=ACE), 17,
             'LARVESTA JOLTIK BUTTERFREE_ETERNIA LEAVANNY VIVILLON_MEADOW',
             'DEWPIDER JOLTIK LARVESTA BUTTERFREE_ETERNIA LEAVANNY VIVILLON_MEADOW',
             'ARAQUANID JOLTIK ESCAVALIER BUTTERFREE_ETERNIA LEAVANNY VIVILLON_MEADOW@VIVILLONITE'),
    ]),

    ('7. KÜSTE: LINNEA vor dem LEUCHTTURM', 'Nach dem 1. ORDEN. Signature: SCHLAPOR, in Extreme als MEGA-SCHLAPOR.', [linnea_tower(end) for end in PARTNER]),

    ('8. LEUCHTTURM: TEAM LICHT', 'Alles, was leuchtet: Etage für Etage nach oben, auf dem Dach die beiden VORSTÄNDE.', [
        normal('ISLE_LICHT_1', 'PHILO bei den Maschinen: Sein Lichtlein geht aus', head('PHILO', 'Team Licht', 'Licht Grunt M', 'Male', 'Licht', 'Environment: Licht'), 16,
               'MORELULL VOLTORB_HISUI LITWICK',
               'MORELULL FINNEON VOLTORB_HISUI LITWICK',
               'MORELULL CHINCHOU VOLTORB_HISUI LITWICK'),
        normal('ISLE_LICHT_2', 'AURORA bei den Flaggen: Polarlicht', head('AURORA', 'Team Licht', 'Licht Grunt F', 'Female', 'Licht', 'Environment: Licht'), 16,
               'SPHEAL_ETERNIA SNORUNT AMAURA',
               'SPHEAL_ETERNIA VULPIX_ALOLA SNORUNT AMAURA',
               'SPHEAL_ETERNIA VULPIX_ALOLA FROSLASS AMAURA'),
        normal('ISLE_LICHT_3', 'LUX vor der Treppe: die letzte Lampe', head('LUX', 'Team Licht', 'Licht Grunt M', 'Male', 'Licht', 'Environment: Licht'), 17,
               'LUXIO GROWLITHE VOLBEAT',
               'LUXIO GROWLITHE ILLUMISE VOLBEAT',
               'LUXIO GROWLITHE FLETCHINDER ILLUMISE VOLBEAT'),
        boss('ISLE_SOLARA', 'SOLARA, die Sonne. Signature: SONNFEL, in Extreme als MEGA-SONNFEL',
             head('SOLARA', 'Licht Admin', 'Licht Admin F', 'Female', 'Licht', 'Mugshot: Sand', 'Environment: Licht',
                  "Text Start: SOLARA: Look into the light.\\nIt burns every doubt away! | SOLARA: Sieh in das Licht.\\nEs brennt jeden Zweifel fort!",
                  "Text Last Pokemon: SOLARA: My sun has not set yet! | SOLARA: Meine Sonne ist noch nicht\\nuntergegangen!",
                  "Text Mega: SOLARA: Rise, my sun!\\nNever set again! | SOLARA: Geh auf, meine Sonne!\\nGeh nie wieder unter!", ai=ACE), 18,
             'CASTFORM LITLEO ROSELIA_ETERNIA SUNFLORA SOLROCK',
             'CASTFORM PONYTA ROSELIA_ETERNIA TROPIUS SUNFLORA SOLROCK',
             'TORKOAL TROPIUS ESPEON ROSELIA_ETERNIA SUNFLORA SOLROCK@SOLROCKITE'),
        boss('ISLE_HELIO', 'HELIO an der Lampe. Signature: RAICHU, in Extreme als MEGA-RAICHU',
             head('HELIO', 'Licht Admin', 'Licht Admin M', 'Male', 'Licht', 'Mugshot: Sand', 'Environment: Licht',
                  "Text Start: HELIO: You are standing in the\\ndark. Let me help you! | HELIO: Du stehst im Dunkeln.\\nIch helfe dir heraus!",
                  "Text Last Pokemon: HELIO: One spark is enough\\nfor a fire! | HELIO: Ein Funke genügt\\nfür ein Feuer!",
                  "Text Mega: HELIO: Full power, RAICHU!\\nLet it be day! | HELIO: Volle Leistung, RAICHU!\\nEs werde Tag!", ai=ACE), 19,
             'CHINCHOU ELEKID MAGNEMITE HAWLUCHA RAICHU',
             'CHINCHOU ELEKID MAGNEMITE STARYU HAWLUCHA RAICHU',
             'LANTURN ELEKID MAGNEMITE STARMIE HAWLUCHA RAICHU@RAICHUNITE_X'),
        normal('ISLE_LICHT_4', 'STELLA am WESTSTRAND, nach dem LEUCHTTURM: Mond, Stern und Sonne', head('STELLA', 'Team Licht', 'Licht Grunt F', 'Female', 'Licht', 'Environment: Beach'), 18,
               'CLEFAIRY STARYU HELIOPTILE',
               'CLEFAIRY STARYU ESPEON HELIOPTILE',
               'CLEFAIRY STARMIE ESPEON HELIOLISK'),
        normal('ISLE_LICHT_5', 'PHARUS im kahlen Kreis auf dem INSELPFAD, mit dem gestohlenen Kompass: alles, was nach Norden zeigt', head('PHARUS', 'Team Licht', 'Licht Grunt M', 'Male', 'Licht'), 24,
               'NOSEPASS KLINK MAGNEMITE',
               'NOSEPASS KLINK TYNAMO MAGNEMITE',
               'NOSEPASS KLINK TOGEDEMARU MAGNEMITE'),
    ]),

    ('9. MOOSHAIN: RABAN, der Großvater von CORVIN', 'Freiwillig, ab dem 1. ORDEN. Alte Vögel. Signature: PANZAERON, in Extreme als MEGA-PANZAERON.', [
        boss('ISLE_RABAN', 'RABAN: war vor SERICA der ARENALEITER',
             head('RABAN', 'Expert', 'Expert M', 'Male', 'Intense', 'Mugshot: Green', 'Environment: Building',
                  "Text Start: RABAN: Up into the air, you old\\nfeather dusters! | RABAN: Hoch in die Luft,\\nihr alten Staubwedel!",
                  "Text Last Pokemon: RABAN: SKARMORY, my old one.\\nOne more time! | RABAN: PANZAERON, mein Alter.\\nEin letztes Mal noch!",
                  "Text Mega: RABAN: Off with the rust,\\nSKARMORY! | RABAN: Runter mit dem Rost,\\nPANZAERON!", ai=ACE), 19,
             'HOOTHOOT STARAVIA FLETCHINDER SWABLU_ETERNIA SKARMORY',
             'HOOTHOOT STARAVIA FLETCHINDER CORVISQUIRE SWABLU_ETERNIA SKARMORY',
             'NOCTOWL STARAVIA FLETCHINDER CORVISQUIRE HAWLUCHA SKARMORY@SKARMORITE'),
    ]),

    ('10. FROSTHORN: HANG, SCHNEEFELD und GIPFEL', 'Nach dem LEUCHTTURM: Eis treibt vor dem Steg. Der Weg führt durch den Tunnel am INSELPFAD auf den Berg.', [
        normal('ISLE_ANTON', 'ANTON am HANG: erst mal aufwärmen', head('ANTON', 'Hiker', 'Hiker', 'Male', 'Hiker', ai=BASIC), 19,
               'ONIX NUMEL GRAVELER',
               'ONIX NUMEL LAIRON GRAVELER',
               'ONIX NUMEL RHYHORN LAIRON GRAVELER'),
        normal('ISLE_BERTA', 'BERTA am HANG: ihre Thermoskanne ist leer', head('BERTA', 'Picnicker', 'Picnicker', 'Female', 'Girl', ai=BASIC), 19,
               'SINISTEA STANTLER TEDDIURSA',
               'SINISTEA STANTLER MINCCINO TEDDIURSA',
               'POLTEAGEIST STANTLER MINCCINO URSARING'),
        normal('ISLE_GERNOT', 'GERNOT am HANG: sein Zelt ist weggeflogen', head('GERNOT', 'Camper', 'Camper', 'Male', 'Male', ai=BASIC), 19,
               'HOPPIP SWELLOW DRIFLOON',
               'SKIPLOOM SWELLOW WINGULL DRIFLOON',
               'JUMPLUFF SWELLOW PELIPPER DRIFBLIM'),
        normal('ISLE_MILO', 'MILO auf der Treppe: ein Fuß im Winter, einer im Sommer', head('MILO', 'Youngster', 'Youngster', 'Male', 'Male', ai=BASIC), 20,
               'SKIDDO SPINDA SWINUB',
               'SKIDDO SPINDA SLUGMA SWINUB',
               'GOGOAT SPINDA MAGCARGO PILOSWINE'),
        normal('ISLE_JETTE', 'JETTE an der Schneegrenze: Schneeballschlacht', head('JETTE', 'Lass', 'Lass', 'Female', 'Girl', ai=BASIC), 20,
               'DELIBIRD SMOOCHUM SNOVER',
               'DELIBIRD SMOOCHUM SNORUNT SNOVER',
               'DELIBIRD JYNX SNORUNT SNOVER'),
        boss('ISLE_EIRA', 'EIRA in der BERGHÜTTE, die Wächterin des EIS-TOTEMS. Signature: REXBLISAR, in Extreme als MEGA-REXBLISAR',
             head('EIRA', 'Totem Keeper', 'Eira', 'Female', 'Cool', GYM, 'Mugshot: Blue', 'Environment: Snow',
                  "Text Start: EIRA: Hold on tight.\\nNow it gets windy! | EIRA: Halt dich gut fest.\\nJetzt wird es windig!",
                  "Text Last Pokemon: EIRA: The mountain itself\\nstands behind me! | EIRA: Hinter mir steht\\nder ganze Berg!",
                  "Text Mega: EIRA: Let it snow until nobody\\nsees the sky, ABOMASNOW! | EIRA: Lass es schneien, bis der\\nHimmel weg ist, REXBLISAR!", ai=ACE), 20,
             'SNEASEL CUBCHOO CETODDLE BERGMITE ABOMASNOW',
             'SNEASEL CUBCHOO CETODDLE SANDSLASH_ALOLA BERGMITE ABOMASNOW',
             'WEAVILE BEARTIC CETODDLE SANDSLASH_ALOLA AVALUGG ABOMASNOW@ABOMASITE'),
        normal('ISLE_LASSE', 'LASSE auf dem SCHNEEFELD: läuft in zwei Paar Socken', head('LASSE', 'Triathlete', 'Running Triathlete M', 'Male', 'Male'), 20,
               'DODUO BUIZEL DARUMAKA_GALAR',
               'DODUO FLOATZEL LINOONE_GALAR DARUMAKA_GALAR',
               'DODRIO FLOATZEL LINOONE_GALAR DARMANITAN_GALAR'),
        normal('ISLE_SVEA', 'SVEA auf dem SCHNEEFELD: zeichnet Schneeflocken', head('SVEA', 'School Kid', 'School Kid F', 'Female', 'Girl'), 21,
               'VANILLITE SNOM CRYOGONAL',
               'VANILLISH VULPIX_ALOLA SNOM CRYOGONAL',
               'VANILLISH NINETALES_ALOLA FROSMOTH CRYOGONAL'),
        normal('ISLE_IVO', 'IVO auf dem SCHNEEFELD: sucht das verschollene Zelt', head('IVO', 'Ruin Maniac', 'Ruin Maniac', 'Male', 'Hiker'), 20,
               'BRONZOR DUSKULL STUNFISK',
               'BRONZOR DUSKULL YAMASK STUNFISK',
               'BRONZONG DUSCLOPS YAMASK STUNFISK_GALAR'),
        normal('ISLE_GRETA', 'GRETA am SPIEGELSEE: Eiskunstlauf seit 70 Jahren', head('GRETA', 'Expert', 'Expert F', 'Female', 'Intense'), 21,
               'SEEL EISCUE SNEASEL_HISUI',
               'DEWGONG EISCUE MIME_JR SNEASEL_HISUI',
               'DEWGONG EISCUE MR_RIME SNEASLER'),
        normal('ISLE_NILS', 'NILS in seiner Schneeburg', head('NILS', 'Ninja Boy', 'Ninja Boy', 'Male', 'Male', ai=BASIC), 21,
               'BERGMITE AMAURA PILOSWINE',
               'BERGMITE AMAURA SEALEO_ETERNIA PILOSWINE',
               'AVALUGG AMAURA SEALEO_ETERNIA PILOSWINE'),
        normal('ISLE_RUNAR', 'RUNAR vor dem GIPFEL: schlägt Eis', head('RUNAR', 'Black Belt', 'Black Belt', 'Male', 'Intense'), 21,
               'MEDITITE SCRAGGY CRABOMINABLE',
               'MEDICHAM SCRAGGY MACHOKE CRABOMINABLE',
               'MEDICHAM SCRAFTY MACHOKE CRABOMINABLE'),
        normal('ISLE_ALMA', 'ALMA auf dem GIPFEL: hat alles kommen sehen', head('ALMA', 'Hex Maniac', 'Hex Maniac', 'Female', 'Suspicious'), 21,
               'NATU SOLOSIS JYNX',
               'NATU DUOSION CHIMECHO JYNX',
               'XATU DUOSION CHIMECHO JYNX'),
        normal('ISLE_LICHT_6', 'FUNKE am SONNENFÄNGER: kein Schatten erlaubt', head('FUNKE', 'Team Licht', 'Licht Grunt M', 'Male', 'Licht', 'Environment: Snow'), 21,
               'ELECTRODE VOLBEAT LANTURN',
               'ELECTRODE VOLBEAT ILLUMISE LANTURN',
               'ELECTRODE VOLBEAT HELIOLISK LANTURN'),
        normal('ISLE_LICHT_7', 'ALBA am SONNENFÄNGER: hat die Lampen hochgeschleppt', head('ALBA', 'Team Licht', 'Licht Grunt F', 'Female', 'Licht', 'Environment: Snow'), 21,
               'SHIINOTIC VULPIX_ALOLA LAMPENT',
               'SHIINOTIC VULPIX_ALOLA TOGETIC LAMPENT',
               'SHIINOTIC NINETALES_ALOLA TOGETIC LAMPENT'),
        boss('ISLE_SOLARA_2', 'SOLARA am SONNENFÄNGER auf dem GIPFEL. Signature: SONNFEL, in Extreme als MEGA-SONNFEL',
             head('SOLARA', 'Licht Admin', 'Licht Admin F', 'Female', 'Licht', 'Mugshot: Sand', 'Environment: Snow',
                  "Text Start: SOLARA: Snow or not.\\nToday the sun wins! | SOLARA: Schnee hin oder her.\\nHeute siegt die Sonne!",
                  "Text Last Pokemon: SOLARA: A thousand mirrors\\nfor you, SOLROCK! | SOLARA: Tausend Spiegel\\nnur für dich, SONNFEL!",
                  "Text Mega: SOLARA: Gather all the light\\nof this mountain! | SOLARA: Sammle alles Licht\\ndieses Berges!", ai=ACE), 22,
             'CASTFORM CHERRIM PYROAR ROSELIA_ETERNIA SOLROCK',
             'CASTFORM CHERRIM PYROAR HELIOLISK ROSELIA_ETERNIA SOLROCK',
             'NINETALES CHERRIM PYROAR HELIOLISK ROSERADE_ETERNIA SOLROCK@SOLROCKITE'),
    ]),

    ('11. ARENA VON FIRNHEIM (Elektro): NORDLICHT-ORDEN', 'Nach der EIS-PRÜFUNG. Drei Felder aus Glasplatten, unter den meisten fließt Strom.', [
        normal('ISLE_EMIL', 'EMIL: bekommt ständig eine gewischt', head('EMIL', 'Youngster', 'Youngster', 'Male', 'Male', ai=BASIC), 21,
               'PLUSLE MINUN TOXEL',
               'PLUSLE MINUN ELEKID TOXEL',
               'PLUSLE MINUN ELECTABUZZ TOXTRICITY_AMPED'),
        normal('ISLE_JULE', 'JULE: wie ein Ballon am Haar', head('JULE', 'Lass', 'Lass', 'Female', 'Girl'), 21,
               'PACHIRISU TYNAMO EMOLGA',
               'PACHIRISU TYNAMO WATTREL EMOLGA',
               'PACHIRISU EELEKTRIK KILOWATTREL EMOLGA'),
        normal('ISLE_FALK', 'FALK: prüft die Leitungen', head('FALK', 'Guitarist', 'Guitarist', 'Male', 'Male'), 22,
               'MAGNEMITE CHARJABUG ROTOM',
               'MAGNETON CHARJABUG VOLTORB ROTOM',
               'MAGNETON CHARJABUG ELECTRODE ROTOM_HEAT'),
        normal('ISLE_SMILLA', 'SMILLA: die Letzte vor EINAR', head('SMILLA', 'Cooltrainer', 'Cooltrainer F', 'Female', 'Cool'), 22,
               'DEDENNE YAMPER LUXIO',
               'DEDENNE PINCURCHIN YAMPER LUXIO',
               'DEDENNE PINCURCHIN BOLTUND LUXRAY'),
        boss('ISLE_EINAR', 'EINAR, der 2. ARENALEITER, der Bruder von EIRA. Signature: VOLTENSO, in Extreme als MEGA-VOLTENSO',
             head('EINAR', 'Leader', 'Einar', 'Male', 'Male', GYM, 'Items: Super Potion', 'Mugshot: Navy', 'Starting Status: Electric Terrain',
                  "Text Start: EINAR: Listen to the air.\\nIt is already humming. | EINAR: Hör auf die Luft.\\nSie summt schon.",
                  "Text Last Pokemon: EINAR: Count with me,\\nMANECTRIC. One, two… | EINAR: Zähl mit mir,\\nVOLTENSO. Eins, zwei…",
                  "Text Mega: EINAR: Green, violet, gold.\\nBe the sky, MANECTRIC! | EINAR: Grün, Violett, Gold.\\nSei der Himmel, VOLTENSO!", ai=ACE), 23,
             'TADBULB CHARJABUG EELEKTRIK JOLTEON MANECTRIC',
             'TADBULB CHARJABUG ROTOM_FROST EELEKTRIK JOLTEON MANECTRIC',
             'BELLIBOLT VIKAVOLT ROTOM_FROST LANTURN JOLTEON MANECTRIC@MANECTITE'),
    ]),

    ('12. FIRNHEIM: LINNEA vor der ARENA', 'Nach dem 2. ORDEN. Signature: SCHLAPOR, in Extreme als MEGA-SCHLAPOR.', [linnea_gym(end) for end in PARTNER]),

    ('13. FIRNHEIM: BERTHOLD im BADEHAUS', 'Freiwillig, ab dem 2. ORDEN (Aufgabe). Signature: CAMERUPT, in Extreme als MEGA-CAMERUPT.', [
        boss('ISLE_BERTHOLD', 'BERTHOLD, der Bademeister: heißes Wasser und noch mehr Dampf',
             head('BERTHOLD', 'Bath Master', 'Black Belt', 'Male', 'Intense', 'Mugshot: Red', 'Environment: Building',
                  "Text Start: BERTHOLD: Bathing caps on!\\nIt will get wet! | BERTHOLD: Badekappen auf!\\nJetzt wird es nass!",
                  "Text Last Pokemon: BERTHOLD: And now the\\ngrand infusion! | BERTHOLD: Und jetzt kommt\\nder große Aufguss!",
                  "Text Mega: BERTHOLD: Full steam ahead,\\nCAMERUPT! | BERTHOLD: Volldampf voraus,\\nCAMERUPT!", ai=ACE), 25,
             'MAGCARGO POLIWHIRL SLOWBRO SEALEO_ETERNIA CAMERUPT',
             'MAGCARGO POLIWHIRL LUDICOLO SLOWBRO SEALEO_ETERNIA CAMERUPT',
             'MAGCARGO POLITOED LUDICOLO SLOWBRO COALOSSAL_ETERNIA CAMERUPT@CAMERUPTITE'),
    ]),

    ('14. SÜDSTRAND: die letzte Nacht am Lagerfeuer', 'TEAM ETERNITY zeigt sich zum ersten Mal. Verlieren ist erlaubt. Signature: ZOBIRIS (frisst Edelsteine), in Extreme als MEGA-ZOBIRIS.', [
        boss('ISLE_NYX', 'NYX, VORSTAND von TEAM ETERNITY: was in der Nacht wach ist',
             head('NYX', 'Eternity Admin', 'Eternity Admin', 'Female', 'Eternity', 'Mugshot: Purple', 'Environment: Eternity',
                  "Text Start: NYX: Listen… how quiet\\nit is without light. | NYX: Hör mal… wie still\\nes ist ohne Licht.",
                  "Text Last Pokemon: NYX: SABLEYE smells the\\nTOURMALINE on you! | NYX: ZOBIRIS riecht den\\nTURMALIN an dir!",
                  "Text Mega: NYX: Open your gem, SABLEYE.\\nDevour the light! | NYX: Öffne dein Juwel, ZOBIRIS.\\nFriss das Licht!", ai=ACE), 25,
             'HOUNDOUR PHANTUMP MISDREAVUS GASTLY SABLEYE',
             'HOUNDOUR PHANTUMP MISDREAVUS GASTLY UMBREON SABLEYE',
             'HOUNDOOM PHANTUMP MISDREAVUS HAUNTER UMBREON SABLEYE@SABLENITE'),
    ]),

    ('15. SÜDSTRAND: CORVIN vor der Abfahrt', 'Das Finale der Insel. Signature: LUCARIO, in Extreme als MEGA-LUCARIO.', [corvin_beach(end) for end in PARTNER]),

    ('16. FESTLAND: der Strand von PALMERA', '', [
        normal('PALMERA_SOL', 'SOL am Weg ins Dorf, bedrängt KAIA: ewiger Mittag', head('SOL', 'Team Licht', 'Licht Grunt M', 'Male', 'Licht', 'Environment: Beach'), 26,
               'CHERRIM NUMEL TORKOAL',
               'CHERRIM NUMEL SKIPLOOM TORKOAL',
               'CHERRIM NUMEL SKIPLOOM HELIOLISK TORKOAL'),
        normal('PALMERA_LENI', 'LENI: ihre Sandburg', head('LENI', 'Tuber F', 'Tuber F', 'Female', 'Female'), 24,
               'SHELLOS_WEST CORPHISH SANDYGAST',
               'SHELLOS_WEST CORPHISH CARVANHA_ETERNIA SANDYGAST',
               'SHELLOS_WEST CORPHISH CARVANHA_ETERNIA SANDILE SANDYGAST'),
        normal('PALMERA_RICO', 'RICO: ist von der Insel hergeschwommen', head('RICO', 'Swimmer M', 'Swimmer M', 'Male', 'Swimmer'), 24,
               'HORSEA WAILMER_ETERNIA BUIZEL',
               'HORSEA WAILMER_ETERNIA CHINCHOU BUIZEL',
               'HORSEA WAILMER_ETERNIA CHINCHOU MANTINE BUIZEL'),
        normal('PALMERA_MARISOL', 'MARISOL: tanzt. Sie spricht von CHOREOGEL', head('MARISOL', 'Beauty', 'Beauty', 'Female', 'Female'), 25,
               'SALANDIT PETILIL ORICORIO',
               'LOMBRE SALANDIT PETILIL ORICORIO',
               'LOMBRE CLEFAIRY SALANDIT LILLIGANT ORICORIO'),
        normal('PALMERA_PEDRO', 'PEDRO: giftig, bewaffnet oder ein Drache', head('PEDRO', 'Fisherman', 'Fisherman', 'Male', 'Hiker'), 25,
               'MAREANIE CLAUNCHER DRATINI',
               'MAREANIE SKRELP CLAUNCHER DRATINI',
               'MAREANIE SKRELP CLAUNCHER CARVANHA DRATINI'),
        normal('PALMERA_JARO', 'JARO: trainiert seit Wochen für die ARENA', head('JARO', 'Cooltrainer', 'Cooltrainer M', 'Male', 'Cool'), 26,
               'VIGOROTH CARKOL GIBLE',
               'VIGOROTH CARKOL HAWLUCHA GIBLE',
               'VIGOROTH CARKOL HAWLUCHA ARPEGGON GIBLE'),
    ]),
]

MOVES = {
    # ---------------- NORMAL: every move by hand. Each POKeMON has one job: hit, slow down, heal or get stronger.
    # Only what it learns itself or what fits to it; no more than one POKeMON of a team puts to sleep
    ('ISLE_LINNEA_LAB', 'Normal'): {'GILLKIN': 'REGENERATOR: WATER_GUN POUND SMOG BUBBLE', 'KINDLUP': 'INTIMIDATE: EMBER TACKLE TAIL_WHIP QUICK_ATTACK', 'FERNAWN': 'SAP_SIPPER: ABSORB TACKLE LEER CONFUSION'},
    ('ISLE_CORVIN_1', 'Normal'): {'GILLKIN': 'REGENERATOR: WATER_GUN POUND SMOG BUBBLE', 'KINDLUP': 'INTIMIDATE: EMBER TACKLE TAIL_WHIP QUICK_ATTACK', 'FERNAWN': 'SAP_SIPPER: ABSORB TACKLE LEER CONFUSION'},
    ('ISLE_JONAS', 'Normal'): {'FLETCHLING': 'GALE_WINGS: PECK QUICK_ATTACK GROWL TAILWIND',
                               'SEEDOT': 'TACKLE ABSORB ASTONISH HARDEN'},
    ('ISLE_MIRA', 'Normal'): {'PICHU': 'STATIC: THUNDER_SHOCK NUZZLE SWEET_KISS TAIL_WHIP',
                              'BUNEARY': 'LIMBER: POUND QUICK_ATTACK FAKE_OUT BABY_DOLL_EYES'},
    ('ISLE_BENNO', 'Normal'): {'CATERPIE_ETERNIA': 'SHIELD_DUST: TACKLE ASTONISH STRING_SHOT BUG_BITE',
                               'GRUBBIN': 'VISE_GRIP BUG_BITE MUD_SLAP STRING_SHOT'},
    ('ISLE_LEONIE', 'Normal'): {'PARAS': 'EFFECT_SPORE: FURY_CUTTER ABSORB SCRATCH STUN_SPORE',
                                'SHROOMISH': 'EFFECT_SPORE: ABSORB TACKLE LEECH_SEED HEADBUTT'},
    ('ISLE_HANNES', 'Normal'): {'ARON_ETERNIA': 'STURDY: ROCK_THROW LEAFAGE TACKLE HARDEN',
                                'MACHOP': 'GUTS: LOW_KICK REVENGE SEISMIC_TOSS LEER',
                                'ROLYCOLY_ETERNIA': 'STURDY: THUNDER_SHOCK TACKLE ROLLOUT CHARGE'},
    ('ISLE_NELE', 'Normal'): {'PSYDUCK': 'CLOUD_NINE: WATER_GUN SCRATCH TAIL_WHIP CONFUSION',
                              'AZURILL': 'HUGE_POWER: WATER_GUN TAIL_WHIP SPLASH BUBBLE_BEAM'},
    ('ISLE_OLAF', 'Normal'): {'REMORAID': 'WATER_GUN WATER_PULSE PSYBEAM HELPING_HAND',
                              'KRABBY': 'SHELL_ARMOR: WATER_GUN METAL_CLAW HARDEN LEER'},
    ('ISLE_KAI', 'Normal'): {'WINGULL': 'KEEN_EYE: WATER_GUN QUICK_ATTACK GROWL SUPERSONIC',
                             'MACHOP': 'GUTS: LOW_KICK SEISMIC_TOSS LEER FOCUS_ENERGY',
                             'TENTACOOL': 'CLEAR_BODY: WATER_GUN ACID POISON_STING SUPERSONIC'},
    ('ISLE_CORVIN_2', 'Normal'): {'ROOKIDEE': 'IRON_FORTRESS: PECK SAND_ATTACK LEER HONE_CLAWS',
                                  'SANDILE': 'INTIMIDATE: TUNNEL_STRIKE PURSUIT SAND_TOMB LEER',
                                  'HOUNDOUR': 'FLASH_FIRE: EMBER SNARL LEER HOWL',
                                  'RIOLU': 'INNER_FOCUS: REVENGE METAL_CLAW QUICK_ATTACK BULLET_PUNCH',
                                  'KINDLUP': 'INTIMIDATE: EMBER POWDER_SNOW QUICK_ATTACK TAIL_WHIP',
                                  'GILLKIN': 'REGENERATOR: BUBBLE ACID ICY_WIND POUND',
                                  'FERNAWN': 'SAP_SIPPER: ABSORB CONFUSION LEAFAGE LEER'},
    ('ISLE_SILVAN', 'Normal'): {'COTTONEE': 'PRANKSTER: MEGA_DRAIN FAIRY_WIND STUN_SPORE LEECH_SEED',
                                'EXEGGCUTE': 'HARVEST: MIND_SHATTER ABSORB REFLECT HYPNOSIS',
                                'PHANTUMP': 'HARVEST@MIRACLE_SEED: BRANCH_POKE ASTONISH LEECH_SEED CONFUSE_RAY',
                                'SUDOWOODO': 'STURDY: ROCK_TOMB TRAILBLAZE LOW_KICK SLAM'},
    ('ISLE_FLORA', 'Normal'): {'FLABEBE': 'FAIRY_WIND VINE_WHIP TACKLE SAFEGUARD',
                               'SUNKERN': 'CHLOROPHYLL: MEGA_DRAIN EMBER GROWTH FIRE_SPIN',
                               'BUDEW_ETERNIA': 'FLAME_BODY: KINDLE MEGA_DRAIN STUN_SPORE GROWTH'},
    ('ISLE_TILL', 'Normal'): {'PARAS': 'EFFECT_SPORE: FURY_CUTTER SPORE_CLOUD SCRATCH STUN_SPORE',
                              'SEWADDLE': 'SWARM: BUG_BITE TRAILBLAZE TACKLE STRING_SHOT',
                              'BEEDRILL': 'SWARM: BUG_BITE POISON_STING PURSUIT HARDEN'},
    ('ISLE_RUNA', 'Normal'): {'MISDREAVUS': 'LEVITATE: OMINOUS_WIND CONFUSION ASTONISH CONFUSE_RAY',
                              'DEERLING': 'SAP_SIPPER: DOUBLE_KICK ABSORB TACKLE SAND_ATTACK',
                              'GROWLITHE_HISUI': 'INTIMIDATE: FLAME_WHEEL ROCK_TOMB BITE HOWL'},
    ('ISLE_LUIS', 'Normal'): {'BUTTERFREE': 'COMPOUND_EYES: CONFUSION GUST SLEEP_POWDER SILK_SNARE',
                              'COMBEE': 'HIVE_QUEEN: BUG_BITE GUST SWEET_SCENT TAILWIND',
                              'YANMA': 'SPEED_BOOST: SWOOP SILVER_WIND ANCIENT_POWER QUICK_ATTACK'},
    ('ISLE_ANNI', 'Normal'): {'SURSKIT': 'INTIMIDATE: BUBBLE_BURST SILK_SNARE ICY_WIND AGILITY',
                              'JOLTIK': 'COMPOUND_EYES: ELECTROWEB BUG_BITE ABSORB THUNDER_WAVE',
                              'CUTIEFLY': 'SHIELD_DUST: SILK_SNARE DRAINING_KISS STUN_SPORE MAGICAL_LEAF'},
    ('ISLE_ROSALIE', 'Normal'): {'ILLUMISE': 'PRANKSTER: SILVER_WIND DISARMING_VOICE CHARM MOONLIGHT',
                                 'DUSTOX': 'SHIELD_DUST: VENOSHOCK TOXIC SILK_SNARE MOONLIGHT',
                                 'BEAUTIFLY': 'SWARM: AIR_CUTTER SILK_SNARE MEGA_DRAIN STUN_SPORE'},
    ('ISLE_KURT', 'Normal'): {'DWEBBLE': 'STURDY: ROCK_TOMB BUG_BITE KNOCK_OFF ROCK_POLISH',
                              'SKORUPI_ETERNIA': 'BATTLE_ARMOR: BUG_BITE DRAGON_BREATH BITE HONE_CLAWS',
                              'KARRABLAST': 'SWARM: BUG_BITE SLASH PECK SCARY_FACE'},
    ('ISLE_FRIEDA', 'Normal'): {'VENIPEDE': 'POISON_POINT: POISON_TAIL BUG_BITE SCREECH PROTECT',
                                'NINCADA': 'COMPOUND_EYES: TUNNEL_STRIKE BUG_BITE METAL_CLAW SAND_ATTACK',
                                'SIZZLIPEDE': 'FLAME_BODY: FLAME_WHEEL BUG_BITE BITE COIL'},
    ('ISLE_NADJA', 'Normal'): {'SPINARAK': 'SWARM: CROSS_POISON BUG_BITE SHADOW_SNEAK SCARY_FACE',
                               'DEWPIDER': 'WATER_BUBBLE: BUBBLE_BEAM BUG_BITE BITE ICY_WIND',
                               'SPIDOPS': 'STAKEOUT: SPIDER_DROP KNOCK_OFF ROCK_TOMB CIRCLE_THROW'},
    ('ISLE_SERICA', 'Normal'): {'LARVESTA': 'FLAME_BODY: FLAME_WHEEL BUG_BITE WILL_O_WISP FLAME_CHARGE',
                                'JOLTIK': 'COMPOUND_EYES: ELECTROWEB SILK_SNARE ABSORB THUNDER_WAVE',
                                'BUTTERFREE_ETERNIA': 'COMPOUND_EYES: OMINOUS_WIND GUST SLEEP_POWDER CONFUSE_RAY',
                                'LEAVANNY': 'SWARM@SILVER_POWDER: BUG_BITE RAZOR_LEAF KNOCK_OFF PROTECT',
                                'VIVILLON_MEADOW': 'COMPOUND_EYES: SILK_SNARE GUST PSYBEAM STUN_SPORE'},
    ('ISLE_LINNEA', 'Normal'): {'SWABLU_ETERNIA': 'STATIC: SHOCK_WAVE GUST SING CHARGE',
                                'TOGETIC': 'SERENE_GRACE@FAIRY_FEATHER: DRAINING_KISS AIR_CUTTER ANCIENT_POWER SWEET_KISS',
                                'VULPIX': 'DROUGHT: KINDLE HEX WILL_O_WISP CONFUSE_RAY',
                                'MARILL': 'HUGE_POWER: CHARM_STRIKE AQUA_JET TAIL_LASH CHARM',
                                'AXOLURK': 'REGENERATOR: BUBBLE_BEAM ACID ICY_WIND POUND',
                                'STAGLADE': 'MAGIC_BOUNCE: MEGA_DRAIN CONFUSION CALM_MIND LEER',
                                'RIMEWULF': 'INTIMIDATE: FLAME_WHEEL POWDER_SNOW BITE QUICK_ATTACK',
                                'LOPUNNY': 'LIMBER: HEADBUTT DOUBLE_KICK FAKE_OUT CHARM'},
    ('ISLE_LICHT_1', 'Normal'): {'MORELULL': 'EFFECT_SPORE: MEGA_DRAIN GLIMMER SLEEP_POWDER MOONLIGHT',
                                 'VOLTORB_HISUI': 'STATIC: VOLT_SWITCH MAGICAL_LEAF SCREECH THUNDER_WAVE',
                                 'LITWICK': 'FLASH_FIRE: HEX FLAME_BURST WILL_O_WISP CONFUSE_RAY'},
    ('ISLE_LICHT_2', 'Normal'): {'SPHEAL_ETERNIA': 'THICK_FAT: WATER_GUN EMBER ENCORE GROWL',
                                 'SNORUNT': 'INNER_FOCUS: ICE_FANG BITE HEADBUTT ICE_SHARD',
                                 'AMAURA': 'SNOW_WARNING: FREEZE_DRY ANCIENT_POWER THUNDER_WAVE LIGHT_SCREEN'},
    ('ISLE_LICHT_3', 'Normal'): {'LUXIO': 'INTIMIDATE: SPARK BITE SCARY_FACE THUNDER_WAVE',
                                 'GROWLITHE': 'FLASH_FIRE: FLAME_WHEEL BITE HOWL AERIAL_ACE',
                                 'VOLBEAT': 'PRANKSTER: BUG_BITE THUNDER_KICK CONFUSE_RAY MOONLIGHT'},
    ('ISLE_SOLARA', 'Normal'): {'CASTFORM': 'FORECAST@HEAT_ROCK: SUNNY_DAY WEATHER_BALL ENERGY_BALL THUNDER_WAVE',
                                'LITLEO': 'UNNERVE: KINDLE HEADBUTT WORK_UP SNARL',
                                'ROSELIA_ETERNIA': 'FLAME_BODY: KINDLE FAIRY_WIND MEGA_DRAIN STUN_SPORE',
                                'SUNFLORA': 'SOLAR_POWER: MAGICAL_LEAF EMBER GROWTH SYNTHESIS',
                                'SOLROCK': 'LEVITATE: ROCK_SLIDE ZEN_HEADBUTT WILL_O_WISP MORNING_SUN'},
    ('ISLE_HELIO', 'Normal'): {'CHINCHOU': 'VOLT_ABSORB: BUBBLE_BEAM SPARK CONFUSE_RAY THUNDER_WAVE',
                               'ELEKID': 'STATIC: THUNDER_PUNCH BRICK_BREAK QUICK_ATTACK SCREECH',
                               'MAGNEMITE': 'STURDY@MAGNET: DISCHARGE FLASH_CANNON THUNDER_WAVE METAL_SOUND',
                               'HAWLUCHA': 'MOLD_BREAKER: WING_ATTACK BRICK_BREAK ROOST HONE_CLAWS',
                               'RAICHU': 'LIGHTNING_ROD: DISCHARGE BRICK_BREAK SWIFT NASTY_PLOT'},
    ('ISLE_LICHT_4', 'Normal'): {'CLEFAIRY': 'MAGIC_GUARD: DISARMING_VOICE SING MOONLIGHT MAGICAL_LEAF',
                                 'STARYU': 'NATURAL_CURE: BUBBLE_BURST SWIFT RECOVER CONFUSE_RAY',
                                 'HELIOPTILE': 'DRY_SKIN: PARABOLIC_CHARGE SWIFT GRASS_KNOT THUNDER_WAVE'},
    ('ISLE_LICHT_5', 'Normal'): {'NOSEPASS': 'STURDY: ROCK_SLIDE SPARK THUNDER_WAVE SANDSTORM',
                                 'KLINK': 'CLEAR_BODY: METAL_SOUND DISCHARGE MIRROR_SHOT CHARGE_BEAM',
                                 'MAGNEMITE': 'STURDY: DISCHARGE FLASH_CANNON THUNDER_WAVE SWIFT'},
    ('PALMERA_SOL', 'Normal'): {'CHERRIM': 'FLOWER_GIFT: MAGICAL_LEAF DRAINING_KISS LEECH_SEED MORNING_SUN',
                                'NUMEL': 'OWN_TEMPO: BULLDOZE FLAME_BURST YAWN FOCUS_ENERGY',
                                'TORKOAL': 'DROUGHT: FLAME_WHEEL RAPID_SPIN WILL_O_WISP PROTECT'},
    ('ISLE_RABAN', 'Normal'): {'HOOTHOOT': 'TINTED_LENS: EXTRASENSORY AIR_SLASH REFLECT HYPNOSIS',
                               'STARAVIA': 'INTIMIDATE@SHARP_BEAK: WING_ATTACK QUICK_ATTACK STEEL_WING AGILITY',
                               'FLETCHINDER': 'GALE_WINGS: WING_ATTACK FLAME_CHARGE ROOST U_TURN',
                               'SWABLU_ETERNIA': 'STATIC: SHOCK_WAVE GUST CHARGE STEEL_WING',
                               'SKARMORY': 'STURDY: STEEL_WING DRILL_PECK ROOST METAL_SOUND'},
    ('ISLE_NYX', 'Normal'): {'HOUNDOUR': 'FLASH_FIRE: KINDLE SNARL NASTY_PLOT WILL_O_WISP',
                             'PHANTUMP': 'NATURAL_CURE: HORN_LEECH SHADOW_CLAW LEECH_SEED CURSE',
                             'MISDREAVUS': 'LEVITATE@SPELL_TAG: HEX PSYBEAM POWER_GEM CONFUSE_RAY',
                             'GASTLY': 'LEVITATE: SHADOW_BALL CORRODE HYPNOSIS CURSE',
                             'SABLEYE': 'PRANKSTER: KNOCK_OFF SHADOW_CLAW WILL_O_WISP RECOVER'},
    ('ISLE_CORVIN_3', 'Normal'): {'CORVISQUIRE': 'IRON_FORTRESS@SHARP_BEAK: DRILL_PECK PAYBACK TAUNT HONE_CLAWS',
                                  'SANDILE': 'INTIMIDATE: CRUNCH DIG ROCK_TOMB SCARY_FACE',
                                  'HOUNDOUR': 'FLASH_FIRE: DARK_PULSE KINDLE NASTY_PLOT WILL_O_WISP',
                                  'ARON': 'STURDY: IRON_HEAD ROCK_SLIDE METAL_SOUND PROTECT',
                                  'AXOLURK': 'REGENERATOR: WATER_PULSE ACID ICY_WIND TOXIC',
                                  'STAGLADE': 'MAGIC_BOUNCE: GIGA_DRAIN CONFUSION SHADOW_BALL CALM_MIND',
                                  'RIMEWULF': 'INTIMIDATE: FLAME_WHEEL ICE_SHARD BITE QUICK_ATTACK',
                                  'LUCARIO': 'INNER_FOCUS: FORCE_PALM METAL_CLAW BONE_RUSH SWORDS_DANCE'},
    ('PALMERA_LENI', 'Normal'): {'SHELLOS_WEST': 'STORM_DRAIN: WATER_PULSE QUICKSAND RECOVER RAIN_DANCE',
                                 'CORPHISH': 'ADAPTABILITY: AQUA_JET KNOCK_OFF DOUBLE_HIT SWORDS_DANCE',
                                 'SANDYGAST': 'WATER_COMPACTION: SOUL_SIPHON SCORCHING_SANDS HYPNOSIS SHORE_UP'},
    ('PALMERA_RICO', 'Normal'): {'HORSEA': 'SNIPER: BUBBLE_BURST DRAGON_BREATH AGILITY LEER',
                                 'WAILMER_ETERNIA': 'MARVEL_SCALE: CONFUSION GUST SWIFT LIGHT_SCREEN',
                                 'BUIZEL': 'WATER_VEIL: AQUA_JET BITE DOUBLE_HIT BULK_UP'},
    ('PALMERA_MARISOL', 'Normal'): {'SALANDIT': 'CORROSION: VENOM_DRAIN FLAME_BURST TOXIC NASTY_PLOT',
                                    'PETILIL': 'OWN_TEMPO: MAGICAL_LEAF SLEEP_POWDER LEECH_SEED CHARM',
                                    'ORICORIO': 'DANCER: KINDLE AIR_CUTTER THOUGHT_WAVE SWORDS_DANCE'},
    ('PALMERA_PEDRO', 'Normal'): {'MAREANIE': 'REGENERATOR: VENOM_DRAIN BITE TOXIC RECOVER',
                                  'CLAUNCHER': 'MEGA_LAUNCHER: BUBBLE_BURST VENOSHOCK VISE_GRIP AQUA_JET',
                                  'DRATINI': 'SHED_SKIN: DRAGON_TAIL AQUA_JET THUNDER_WAVE DRAGON_DANCE'},
    ('PALMERA_JARO', 'Normal'): {'VIGOROTH': 'VITAL_SPIRIT: SLASH THROAT_CHOP BRICK_BREAK SLACK_OFF',
                                 'CARKOL': 'FLASH_FIRE: ROCK_BLAST HEAT_CRASH RAPID_SPIN ROCK_POLISH',
                                 'GIBLE': 'ROUGH_SKIN: DRAGON_CLAW DIG ROCK_SLIDE SCARY_FACE'},
    # ---------------- the mountain
    ('ISLE_ANTON', 'Normal'): {'ONIX': 'STURDY: ROCK_TOMB TUNNEL_STRIKE DRAGON_BREATH SCREECH',
                               'NUMEL': 'SOLID_ROCK: FLAME_BURST BULLDOZE AMNESIA STOMP',
                               'GRAVELER': 'STURDY: ROCK_SLIDE BULLDOZE ROLLOUT DEFENSE_CURL'},
    ('ISLE_BERTA', 'Normal'): {'SINISTEA': 'WEAK_ARMOR: HEX MEGA_DRAIN SUCKER_PUNCH AROMATIC_MIST',
                               'STANTLER': 'INTIMIDATE: STOMP PSYSHIELD_BASH CONFUSE_RAY SAND_ATTACK',
                               'TEDDIURSA': 'QUICK_FEET: SLASH ICE_PUNCH PLAY_ROUGH BABY_DOLL_EYES'},
    ('ISLE_GERNOT', 'Normal'): {'HOPPIP': 'INFILTRATOR: ACROBATICS BULLET_SEED LEECH_SEED STUN_SPORE',
                                'SWELLOW': 'GUTS: WING_ATTACK QUICK_ATTACK PURSUIT FOCUS_ENERGY',
                                'DRIFLOON': 'UNBURDEN: HEX AIR_CUTTER WILL_O_WISP ICY_WIND'},
    ('ISLE_MILO', 'Normal'): {'SKIDDO': 'SAP_SIPPER: RAZOR_LEAF BULLDOZE LEECH_SEED SYNTHESIS',
                              'SPINDA': 'CONTRARY: DIZZY_PUNCH PSYBEAM TEETER_DANCE SUCKER_PUNCH',
                              'SWINUB': 'THICK_FAT: ICE_SHARD BULLDOZE ICY_WIND ENDURE'},
    ('ISLE_JETTE', 'Normal'): {'DELIBIRD': 'VITAL_SPIRIT: ICE_SHARD AERIAL_ACE FAKE_OUT BABY_DOLL_EYES',
                               'SMOOCHUM': 'OBLIVIOUS: CONFUSION ICY_WIND DRAINING_KISS SING',
                               'SNOVER': 'SNOW_WARNING: ICE_SHARD RAZOR_LEAF ICY_WIND STOMP'},
    ('ISLE_EIRA', 'Normal'): {'SNEASEL': 'INNER_FOCUS: ICE_SHARD BITE METAL_CLAW TAUNT',
                              'CUBCHOO': 'SLUSH_RUSH: SNOWSCAPE ICE_PUNCH SLASH CHARM',
                              'CETODDLE': 'THICK_FAT: AVALANCHE BULLDOZE ICE_SHARD REST',
                              'BERGMITE': 'STURDY: ICE_FANG RAPID_SPIN RECOVER IRON_DEFENSE',
                              'ABOMASNOW': 'SNOW_WARNING@NEVER_MELT_ICE: ICE_PUNCH RAZOR_LEAF ICE_SHARD BULLDOZE'},
    ('ISLE_LASSE', 'Normal'): {'DODUO': 'EARLY_BIRD: WING_ATTACK DOUBLE_HIT QUICK_ATTACK AGILITY',
                               'BUIZEL': 'WATER_VEIL: AQUA_JET ICE_FANG DOUBLE_HIT BRICK_BREAK',
                               'DARUMAKA_GALAR': 'HUSTLE: ICE_FANG HEADBUTT FIRE_FANG WORK_UP'},
    ('ISLE_SVEA', 'Normal'): {'VANILLITE': 'ICE_BODY: FROST_BREATH MIRROR_SHOT HAIL TAUNT',
                              'SNOM': 'ICE_SCALES: ICY_WIND STRUGGLE_BUG FAIRY_WIND POWDER_SNOW',
                              'CRYOGONAL': 'LEVITATE: AURORA_BEAM ANCIENT_POWER CONFUSE_RAY RAPID_SPIN'},
    ('ISLE_IVO', 'Normal'): {'BRONZOR': 'LEVITATE: EXTRASENSORY GYRO_BALL HYPNOSIS CONFUSE_RAY',
                             'DUSKULL': 'FRISK: SHADOW_SNEAK HEX WILL_O_WISP DISABLE',
                             'STUNFISK': 'STATIC: SHOCK_WAVE MUD_SHOT SUCKER_PUNCH CHARGE'},
    ('ISLE_GRETA', 'Normal'): {'SEEL': 'THICK_FAT: AURORA_BEAM BUBBLE_BEAM ENCORE FAKE_OUT',
                               'EISCUE': 'ICE_FACE: AQUA_JET ICE_PUNCH HEADBUTT AMNESIA',
                               'SNEASEL_HISUI': 'INNER_FOCUS: BRICK_BREAK POISON_TAIL FAKE_OUT TAUNT'},
    ('ISLE_NILS', 'Normal'): {'BERGMITE': 'STURDY: AVALANCHE BITE CURSE RECOVER',
                              'AMAURA': 'REFRIGERATE: ANCIENT_POWER AURORA_BEAM THUNDER_WAVE ENCORE',
                              'PILOSWINE': 'THICK_FAT: ICE_FANG BULLDOZE ICE_SHARD ANCIENT_POWER'},
    ('ISLE_RUNAR', 'Normal'): {'MEDITITE': 'PURE_POWER: FORCE_PALM CONFUSION DETECT FAKE_OUT',
                               'SCRAGGY': 'SHED_SKIN: BRICK_BREAK PAYBACK HEADBUTT SCARY_FACE',
                               'CRABOMINABLE': 'IRON_FIST: ICE_PUNCH BRICK_BREAK PAYBACK PROTECT'},
    ('ISLE_ALMA', 'Normal'): {'NATU': 'MAGIC_BOUNCE: STORED_POWER OMINOUS_WIND CALM_MIND CONFUSE_RAY',
                              'SOLOSIS': 'MAGIC_GUARD: PSYSHOCK SHOCK_WAVE RECOVER REFLECT',
                              'JYNX': 'DRY_SKIN: ICE_PUNCH PSYCHO_CUT SWEET_KISS FAKE_TEARS'},
    ('ISLE_LICHT_6', 'Normal'): {'ELECTRODE': 'STATIC: SPARK SIGNAL_BEAM LIGHT_SCREEN SCREECH',
                                 'VOLBEAT': 'PRANKSTER: LUNGE THUNDER_WAVE ENCORE DIZZY_PUNCH',
                                 'LANTURN': 'VOLT_ABSORB: SPARK BUBBLE_BEAM CONFUSE_RAY ICY_WIND'},
    ('ISLE_LICHT_7', 'Normal'): {'SHIINOTIC': 'EFFECT_SPORE: GLIMMER MEGA_DRAIN SLEEP_POWDER MOONLIGHT',
                                 'VULPIX_ALOLA': 'SNOW_WARNING: AURORA_BEAM DRAINING_KISS CONFUSE_RAY DISABLE',
                                 'LAMPENT': 'FLASH_FIRE: HEX FLAME_BURST WILL_O_WISP CLEAR_SMOG'},
    ('ISLE_SOLARA_2', 'Normal'): {'CASTFORM': 'FORECAST@HEAT_ROCK: SUNNY_DAY WEATHER_BALL OMINOUS_WIND HEADBUTT',
                                  'CHERRIM': 'FLOWER_GIFT: MAGICAL_LEAF WEATHER_BALL LEECH_SEED MORNING_SUN',
                                  'PYROAR': 'UNNERVE: FIRE_FANG HEADBUTT NOBLE_ROAR SNARL',
                                  'ROSELIA_ETERNIA': 'FLAME_BODY: GIGA_DRAIN KINDLE SYNTHESIS STUN_SPORE',
                                  'SOLROCK': 'LEVITATE@SITRUS_BERRY: ROCK_SLIDE ZEN_HEADBUTT FLARE_BLITZ MORNING_SUN'},
    ('ISLE_EMIL', 'Normal'): {'PLUSLE': 'LIGHTNING_ROD: SPARK SIGNAL_BEAM ENCORE THUNDER_WAVE',
                              'MINUN': 'VOLT_ABSORB: ELECTROWEB QUICK_ATTACK NUZZLE COPYCAT',
                              'TOXEL': 'STATIC: SHOCK_WAVE ACID NUZZLE SMOG'},
    ('ISLE_JULE', 'Normal'): {'PACHIRISU': 'VOLT_ABSORB: SPARK QUICK_ATTACK NUZZLE CHARM',
                              'TYNAMO': 'LEVITATE: SPARK CHARGE_BEAM THUNDER_WAVE KNOCK_OFF',
                              'EMOLGA': 'STATIC: ACROBATICS SPARK QUICK_ATTACK CHARGE'},
    ('ISLE_FALK', 'Normal'): {'MAGNEMITE': 'STURDY: MAGNET_BOMB SPARK THUNDER_WAVE SCREECH',
                              'CHARJABUG': 'BATTERY: BUG_BITE SPARK STICKY_WEB BITE',
                              'ROTOM': 'LEVITATE: SHOCK_WAVE HEX CONFUSE_RAY CHARGE'},
    ('ISLE_SMILLA', 'Normal'): {'DEDENNE': 'CHEEK_POUCH@SITRUS_BERRY: PARABOLIC_CHARGE DRAINING_KISS NUZZLE CHARM',
                                'YAMPER': 'STRONG_JAW: THUNDER_FANG CRUNCH FIRE_FANG CHARM',
                                'LUXIO': 'INTIMIDATE: SPARK BITE ICE_FANG SCARY_FACE'},
    ('ISLE_EINAR', 'Normal'): {'TADBULB': 'OWN_TEMPO: PARABOLIC_CHARGE WATER_GUN ACID_SPRAY CHARGE',
                               'CHARJABUG': 'BATTERY: STICKY_WEB X_SCISSOR SPARK BITE',
                               'EELEKTRIK': 'LEVITATE: DISCHARGE CRUNCH ACID_SPRAY THUNDER_WAVE',
                               'JOLTEON': 'VOLT_ABSORB: SHOCK_WAVE DOUBLE_KICK SIGNAL_BEAM QUICK_ATTACK',
                               'MANECTRIC': 'LIGHTNING_ROD@SITRUS_BERRY: THUNDER_FANG FLAME_BURST BITE HOWL'},
    ('ISLE_LINNEA_2', 'Normal'): {'FLAAFFY_ETERNIA': 'DROWSY_FUR: PSYBEAM SNARL HYPNOSIS DREAM_EATER',
                                  'TOGETIC': 'SERENE_GRACE@FAIRY_FEATHER: AIR_SLASH DRAINING_KISS ANCIENT_POWER LIFE_DEW',
                                  'VULPIX_ALOLA': 'SNOW_WARNING: AURORA_BEAM EXTRASENSORY CONFUSE_RAY DRAINING_KISS',
                                  'AZUMARILL': 'HUGE_POWER: AQUA_JET CHARM_STRIKE ICE_PUNCH CHARM',
                                  'AXOLURK': 'REGENERATOR: BUBBLE_BEAM SLUDGE ICY_WIND RECOVER',
                                  'STAGLADE': 'MAGIC_BOUNCE: MEGA_DRAIN PSYBEAM CALM_MIND SYNTHESIS',
                                  'RIMEWULF': 'INTIMIDATE: FIRE_FANG ICE_FANG CRUNCH QUICK_ATTACK',
                                  'LOPUNNY': 'LIMBER@SITRUS_BERRY: HEADBUTT BRICK_BREAK ICE_PUNCH FAKE_OUT'},
    ('ISLE_BERTHOLD', 'Normal'): {'MAGCARGO': 'FLAME_BODY: FLAME_BURST ROCK_SLIDE YAWN CLEAR_SMOG',
                                  'POLIWHIRL': 'WATER_ABSORB: BUBBLE_BEAM BODY_SLAM ICE_PUNCH RAIN_DANCE',
                                  'SLOWBRO': 'REGENERATOR: WATER_PULSE PSYBEAM AMNESIA DISABLE',
                                  'SEALEO_ETERNIA': 'STEAM_HIDE: SCALD LAVA_PLUME BODY_SLAM ENCORE',
                                  'CAMERUPT': 'SOLID_ROCK@SITRUS_BERRY: LAVA_PLUME EARTH_POWER ROCK_SLIDE AMNESIA'},
    # ---------------- HARD and EXTREME: the signatures and what the generator would not choose well
    ('ISLE_SILVAN', 'Hard'): {'SUDOWOODO': 'STURDY@SITRUS_BERRY: SEED_BOMB ROCK_BLAST HAMMER_ARM SUCKER_PUNCH'},
    ('ISLE_SILVAN', 'Extreme'): {'SUDOWOODO': 'ROCK_HEAD@LIFE_ORB: WOOD_HAMMER ROCK_SLIDE SUCKER_PUNCH EARTHQUAKE', 'PHANTUMP': 'HORN_LEECH SHADOW_CLAW WILL_O_WISP SUCKER_PUNCH'},
    # the web already lies there, nobody has to lay it. MEGA VIVILLON has MULTISCALE: QUIVER DANCE behind it is the danger
    ('ISLE_SERICA', 'Hard'): {'VIVILLON_MEADOW': 'COMPOUND_EYES@LIFE_ORB: BUG_BUZZ GUST DRAINING_KISS SLEEP_POWDER'},
    ('ISLE_SERICA', 'Extreme'): {'VIVILLON_MEADOW': 'COMPOUND_EYES: HURRICANE BUG_BUZZ QUIVER_DANCE SLEEP_POWDER', 'ARAQUANID': 'LIQUIDATION LEECH_LIFE CRUNCH TOXIC',
                                 'LEAVANNY': 'LEAF_BLADE X_SCISSOR SWORDS_DANCE KNOCK_OFF'},
    ('ISLE_LINNEA', 'Hard'): {'VULPIX': 'DROUGHT@HEAT_ROCK: FLAME_BURST ENERGY_BALL WILL_O_WISP DARK_PULSE',
                              'LOPUNNY': 'FIRST_STRIKE@SILK_SCARF: BODY_SLAM DRAIN_PUNCH ICE_PUNCH FAKE_OUT'},
    ('ISLE_LINNEA', 'Extreme'): {'LOPUNNY': 'BODY_SLAM CLOSE_COMBAT TRIPLE_AXEL FAKE_OUT', 'VULPIX': 'DROUGHT@HEAT_ROCK: FLAMETHROWER ENERGY_BALL WILL_O_WISP DARK_PULSE'},
    ('ISLE_CORVIN_3', 'Hard'): {'LUCARIO': 'INNER_FOCUS@LIFE_ORB: AURA_SPHERE FLASH_CANNON DARK_PULSE NASTY_PLOT'},
    ('ISLE_SOLARA', 'Hard'): {'CASTFORM': 'WEATHER_RIDER@HEAT_ROCK: SUNNY_DAY WEATHER_BALL ENERGY_BALL THUNDER_WAVE', 'PONYTA': 'FLASH_FIRE: FLAME_WHEEL DOUBLE_KICK WILD_CHARGE WILL_O_WISP', 'TROPIUS': 'HARVEST@SITRUS_BERRY: LEAF_STORM AIR_SLASH LEECH_SEED SYNTHESIS',
                              'SOLROCK': 'LEVITATE@LEFTOVERS: ROCK_SLIDE ZEN_HEADBUTT FLARE_BLITZ MORNING_SUN'},
    # MEGA SOLROCK is ROCK and FIRE and brings the sun
    ('ISLE_SOLARA', 'Extreme'): {'TROPIUS': 'HARVEST@SITRUS_BERRY: ENERGY_BALL AIR_SLASH LEECH_SEED SYNTHESIS',
                                 'SOLROCK': 'FLARE_BLITZ ROCK_SLIDE ZEN_HEADBUTT MORNING_SUN', 'TORKOAL': 'LAVA_PLUME EARTH_POWER YAWN RAPID_SPIN'},
    ('ISLE_HELIO', 'Hard'): {'RAICHU': 'LIGHTNING_ROD@EXPERT_BELT: THUNDERBOLT SURF SIGNAL_BEAM NASTY_PLOT'},
    # MEGA RAICHU X hits with ATTACK and puts the whole field under power
    ('ISLE_HELIO', 'Extreme'): {'RAICHU': 'WILD_CHARGE EARTHQUAKE KNOCK_OFF PLAY_ROUGH', 'MAGNEMITE': 'FLASH_CANNON VOLT_SWITCH SIGNAL_BEAM THUNDER_WAVE'},
    ('ISLE_NYX', 'Hard'): {'UMBREON': 'KNOCK_OFF CONFUSE_RAY WISH PROTECT'},
    ('ISLE_EINAR', 'Hard'): {'MANECTRIC': 'LIGHTNING_ROD@LIFE_ORB: THUNDERBOLT FLAMETHROWER SIGNAL_BEAM VOLT_SWITCH'},
    # MEGA MANECTRIC has INTIMIDATE and hits before everybody else
    ('ISLE_EINAR', 'Extreme'): {'MANECTRIC': 'LIGHTNING_ROD: THUNDERBOLT FLAMETHROWER SNARL VOLT_SWITCH', 'ROTOM_FROST': 'VOLT_SWITCH BLIZZARD WILL_O_WISP HEX'},
    ('ISLE_LINNEA_2', 'Hard'): {'LOPUNNY': 'FIRST_STRIKE@SILK_SCARF: BODY_SLAM DRAIN_PUNCH ICE_PUNCH FAKE_OUT'},
    ('ISLE_LINNEA_2', 'Extreme'): {'LOPUNNY': 'BODY_SLAM CLOSE_COMBAT TRIPLE_AXEL FAKE_OUT'},
    ('ISLE_BERTHOLD', 'Extreme'): {'CAMERUPT': 'SOLID_ROCK: LAVA_PLUME EARTH_POWER FLASH_CANNON ROCK_SLIDE'},
    ('ISLE_TILL', 'Extreme'): {'HERACROSS': 'MOXIE: LUNGE BRICK_BREAK KNOCK_OFF AERIAL_ACE'},
    ('ISLE_NADJA', 'Extreme'): {'DEWPIDER': 'LIQUIDATION LEECH_LIFE CRUNCH TOXIC'},
    ('ISLE_ROSALIE', 'Extreme'): {'VOLBEAT': 'LUNGE THUNDER_KICK THUNDER_WAVE ENCORE'},
    ('ISLE_LICHT_2', 'Hard'): {'VULPIX_ALOLA': 'SNOW_WARNING: AURORA_BEAM AURORA_VEIL DARK_PULSE DAZZLING_GLEAM',
                               'SPHEAL_ETERNIA': 'SCALD EMBER WILL_O_WISP BODY_SLAM'},
    ('ISLE_LICHT_3', 'Extreme'): {'VOLBEAT': 'LUNGE THUNDER_KICK THUNDER_WAVE ENCORE'},
    ('ISLE_LEONIE', 'Hard'): {'SHROOMISH': 'EFFECT_SPORE: MEGA_DRAIN HEADBUTT LEECH_SEED STUN_SPORE', 'MORELULL': 'EFFECT_SPORE: SPORE_CLOUD DRAINING_KISS SLEEP_POWDER CONFUSE_RAY'},
    ('ISLE_LEONIE', 'Extreme'): {'SHROOMISH': 'EFFECT_SPORE: GIGA_DRAIN DRAIN_PUNCH LEECH_SEED STUN_SPORE'},
    ('ISLE_KAI', 'Hard'): {'SPHEAL_ETERNIA': 'THICK_FAT: WATER_GUN EMBER ENCORE ROCK_TOMB'},
    ('ISLE_NYX', 'Extreme'): {'PHANTUMP': 'HARVEST@SITRUS_BERRY: HORN_LEECH SHADOW_CLAW WILL_O_WISP LEECH_SEED', 'SABLEYE': 'PRANKSTER: KNOCK_OFF SHADOW_CLAW WILL_O_WISP RECOVER'},
    ('ISLE_RABAN', 'Hard'): {'SKARMORY': 'STURDY@LEFTOVERS: IRON_HEAD DRILL_PECK ROOST BODY_PRESS'},
    ('ISLE_RABAN', 'Extreme'): {'SKARMORY': 'STURDY: BODY_PRESS DRILL_PECK IRON_DEFENSE ROOST'},
    ('ISLE_ANNI', 'Extreme'): {'LEDIAN': 'IRON_FIST: LUNGE DOUBLE_KICK ICE_PUNCH ROOST'},
    ('ISLE_FRIEDA', 'Extreme'): {'LEDIAN': 'IRON_FIST: LUNGE DOUBLE_KICK ICE_PUNCH ROOST'},
    ('PALMERA_JARO', 'Extreme'): {'VIGOROTH': 'VITAL_SPIRIT: BODY_SLAM THROAT_CHOP BULK_UP SLACK_OFF'},
    ('PALMERA_JARO', 'Hard'): {'GIBLE': 'ROUGH_SKIN@LIFE_ORB: DRAGON_CLAW DIG ROCK_SLIDE HONE_CLAWS', 'CARKOL': 'FLASH_FIRE: HEAT_CRASH ROCK_SLIDE ROCK_POLISH BODY_PRESS'},
}


# ------------------------------------------------------------------ turning points, legacies, tactics: see party_header.txt
def phase(hp, text, effects='', boosts='', moves=''):
    return ['Phase HP: %d%%' % hp, 'Phase Text: ' + text] + ['Phase %s: %s' % x for x in (('Effects', effects), ('Boosts', boosts), ('Moves', moves)) if x[1]]


def last_stand(text):
    return ['Last Stand: Yes', 'Last Stand Text: ' + text]


PLAN_B = "CORVIN: Plan B! I always\\nhave a plan B! | CORVIN: Plan B! Ich habe\\nimmer einen Plan B!"
FOREST = "SILVAN: The forest lends you\\nits strength, SUDOWOODO! | SILVAN: Der Wald gibt dir\\nKraft, MOGELBAUM!"
SLOW = "SILVAN: Deep in the forest\\nthe slow ones come first! | SILVAN: Tief im Wald sind\\ndie Langsamen die Ersten!"
SILK = "SERICA: My silk holds you,\\nVIVILLON! | SERICA: Meine Seide hält dich,\\nVIVILLON!"
WEAVE = "SERICA: Weave on! Not one\\nthread has torn yet! | SERICA: Webe weiter! Noch ist\\nkein Faden gerissen!"
HEIR = "LEAVANNY leaves a coat of silk\\nbehind for the next one! | MATRIFOL hinterlässt ein Kleid\\naus Seide für das Nächste!"
AWAKE = "LINNEA: Not tired yet!\\nWe are just starting! | LINNEA: Noch nicht müde!\\nWir fangen gerade erst an!"
JUMP = "LINNEA: All or nothing,\\nLOPUNNY! Jump! | LINNEA: Alles oder nichts,\\nSCHLAPOR! Spring!"
NOON = "SOLARA: It is noon!\\nNo shadow is left! | SOLARA: Es ist Mittag!\\nKein Schatten bleibt übrig!"
NIGHT = "SOLARA: Burn away the night,\\nonce and for all! | SOLARA: Brenn die Nacht weg,\\nein für alle Mal!"
WARM = "SOLARA: Feel how warm\\nit gets? | SOLARA: Spürst du, wie\\nwarm es wird?"
POWER = "HELIO: More power! The lamp\\nmust not go out! | HELIO: Mehr Strom! Die Lampe\\ndarf nicht ausgehen!"
FUSES = "HELIO: Forget the fuses!\\nEverything at once! | HELIO: Vergiss die Sicherungen!\\nAlles auf einmal!"
CHARGE = "HELIO: The lamp turns once more.\\nCharge up! | HELIO: Die Lampe dreht sich.\\nLadet euch auf!"
WORKED = "CORVIN: That is exactly how\\nI worked it out! | CORVIN: Genau so habe ich\\nes ausgerechnet!"
TRUST = "CORVIN: Forget the plan!\\nI trust you, LUCARIO! | CORVIN: Vergiss den Plan!\\nIch vertraue dir, LUCARIO!"

RUST = "RABAN: You rust, you rest!\\nSpread your wings! | RABAN: Wer rastet, der rostet!\\nBreite die Flügel aus!"
NOTCH = "RABAN: That will not be notch\\ntwo hundred and thirteen! | RABAN: Das wird nicht Kerbe\\nzweihundertdreizehn!"
DARKER = "NYX: The brighter you burn,\\nthe longer your shadow! | NYX: Je heller du brennst, desto\\nlänger wird dein Schatten!"
DREAMS = "NYX: HE is dreaming of you.\\nDo you hear HIM? | NYX: ER träumt von dir.\\nHörst du IHN?"

GALE = "EIRA: Feel the wind?\\nIt blows for us! | EIRA: Spürst du den Wind?\\nEr weht für uns!"
DEPTH = "EIRA: Under the snow there\\nis more snow! | EIRA: Unter dem Schnee\\nist noch mehr Schnee!"
LENS = "SOLARA: All mirrors on!\\nBurn a hole into the winter! | SOLARA: Alle Spiegel an!\\nBrenn ein Loch in den Winter!"
NORTH = "EINAR: There it is. Do you\\nsee the colours? | EINAR: Da ist es. Siehst\\ndu die Farben?"
STORM = "EINAR: And now as loud\\nas the sky! | EINAR: Und jetzt so laut\\nwie der Himmel!"
HUM = "EINAR: It is humming again… | EINAR: Es summt schon wieder…"
SNOWBALL = "LINNEA: One snowball is\\nnone! Again! | LINNEA: Ein Schneeball ist\\nkein Schneeball! Noch mal!"
STEAM = "BERTHOLD: Another ladle\\non the stones! | BERTHOLD: Noch eine Kelle\\nauf die Steine!"
COLD = "BERTHOLD: After the heat\\ncomes the ice bucket! | BERTHOLD: Nach der Hitze\\nkommt der Eiskübel!"

BATTLE = {
    ('ISLE_EIRA', 'Normal'): {'SIGNATURE': phase(50, GALE, 'Snow 4 / Heal 10', '+1 Def')},
    ('ISLE_EIRA', 'Hard'): {'SIGNATURE': phase(50, GALE, 'Aurora Veil 3 / Heal 15', '+1 Atk')},
    ('ISLE_EIRA', 'Extreme'): {'SIGNATURE': last_stand("The snow carries ABOMASNOW.\\nIt does not fall! | Der Schnee trägt REXBLISAR.\\nEs fällt nicht!")
                               + phase(60, GALE, 'Aurora Veil 4 / Heal 15', '+1 Atk') + phase(25, DEPTH, 'Trick Room 4')},
    ('ISLE_SOLARA_2', 'Normal'): {'SIGNATURE': phase(50, LENS, 'Sun 5 / Heal 10', '+1 Atk')},
    ('ISLE_SOLARA_2', 'Hard'): {'': ['Every Turns: 4', 'Every Text: ' + WARM, 'Every Effects: Sun'], 'SIGNATURE': phase(50, LENS, 'Sun 5 / Heal 20', '+1 Atk')},
    ('ISLE_SOLARA_2', 'Extreme'): {'': ['Every Turns: 3', 'Every Text: ' + WARM, 'Every Effects: Sun / Heal 6'],
                                   'SIGNATURE': last_stand("The mirrors burst, but\\nSOLROCK keeps glowing! | Die Spiegel springen, aber\\nSONNFEL glüht weiter!")
                                   + phase(60, LENS, 'Sun 5 / Heal 15', '+1 Atk') + phase(25, NIGHT, 'Light Screen 3 / Safeguard 3', '+1 Spe')},
    ('ISLE_EINAR', 'Normal'): {'SIGNATURE': phase(50, NORTH, 'Electric Terrain 5 / Heal 15', '+1 Spe')},
    ('ISLE_EINAR', 'Hard'): {'': ['Every Turns: 5', 'Every Text: ' + HUM, 'Every Effects: Electric Terrain'],
                             'SIGNATURE': phase(50, NORTH, 'Electric Terrain 5 / Heal 20 / Cure', '+1 SpA')},
    ('ISLE_EINAR', 'Extreme'): {'': ['Every Turns: 4', 'Every Text: ' + HUM, 'Every Effects: Electric Terrain', 'Every Boosts: +1 Spe'],
                                'SIGNATURE': last_stand("The aurora flares up.\\nMANECTRIC stays standing! | Das Nordlicht flammt auf.\\nVOLTENSO bleibt stehen!")
                                + phase(60, NORTH, 'Electric Terrain 5 / Heal 15 / Cure', '+1 SpA') + phase(25, STORM, 'Thunderstorm 3 / Light Screen 3')},
    ('ISLE_LINNEA_2', 'Normal'): {'SIGNATURE': phase(50, SNOWBALL, 'Heal 15', '+1 Spe')},
    ('ISLE_LINNEA_2', 'Hard'): {'': ['Lead: Random'], 'SIGNATURE': phase(50, SNOWBALL, 'Heal 20 / Cure / Tailwind 3', '+1 Atk')},
    ('ISLE_LINNEA_2', 'Extreme'): {'': ['Lead: Random'], 'SIGNATURE': last_stand("LOPUNNY digs its paws into\\nthe snow and holds on! | SCHLAPOR stemmt die Pfoten\\nin den Schnee und hält durch!")
                                   + phase(60, SNOWBALL, 'Heal 15 / Cure / Tailwind 3', '+1 Atk') + phase(25, JUMP, 'Focus Energy', '+1 Spe')},
    ('ISLE_BERTHOLD', 'Normal'): {'SIGNATURE': phase(50, STEAM, 'Heal 15', '+1 SpA')},
    ('ISLE_BERTHOLD', 'Hard'): {'SIGNATURE': phase(50, STEAM, 'Heal 20 / Cure', '+1 SpA')},
    ('ISLE_BERTHOLD', 'Extreme'): {'SIGNATURE': last_stand("CAMERUPT is steaming with\\nrage and stays on its feet! | CAMERUPT dampft vor Wut\\nund bleibt auf den Beinen!")
                                   + phase(60, STEAM, 'Heal 15 / Cure', '+1 SpA') + phase(25, COLD, 'Trick Room 4 / Haze')},
    ('ISLE_RABAN', 'Normal'): {'SIGNATURE': phase(50, RUST, 'Heal 10 / Tailwind 3')},
    ('ISLE_RABAN', 'Hard'): {'': ['Lead: Best'], 'SIGNATURE': phase(50, RUST, 'Heal 20 / Tailwind 3', '+1 Atk')},
    ('ISLE_RABAN', 'Extreme'): {'': ['Lead: Best'], 'SIGNATURE': last_stand("SKARMORY creaks in every hinge…\\nand does not fall! | PANZAERON quietscht in allen\\nScharnieren… und fällt nicht!")
                                + phase(60, RUST, 'Heal 15 / Tailwind 3', '+1 Atk') + phase(25, NOTCH, 'Reflect 3 / Light Screen 3')},
    ('ISLE_NYX', 'Normal'): {'SIGNATURE': phase(50, DARKER, 'Heal 10', '+1 SpD')},
    ('ISLE_NYX', 'Hard'): {'': ['Every Turns: 5', 'Every Text: ' + DREAMS, 'Every Effects: Eclipse'], 'SIGNATURE': phase(50, DARKER, 'Heal 20 / Cure', '+1 Def')},
    ('ISLE_NYX', 'Extreme'): {'': ['Every Turns: 4', 'Every Text: ' + DREAMS, 'Every Effects: Eclipse / Heal 6'],
                              'SIGNATURE': last_stand("SABLEYE's eyes flash.\\nIt refuses to close them! | ZOBIRIS' Augen blitzen auf.\\nEs will sie nicht schließen!")
                              + phase(60, DARKER, 'Heal 15 / Cure', '+1 Def / +1 SpD') + phase(25, DREAMS, 'Light Screen 3 / Safeguard 3', '+1 Atk')},
    ('ISLE_CORVIN_2', 'Normal'): {'SIGNATURE': phase(50, PLAN_B, 'Focus Energy')},
    ('ISLE_CORVIN_2', 'Hard'): {'': ['Lead: Best'], 'SIGNATURE': phase(50, PLAN_B, 'Heal 15 / Focus Energy', '+1 Spe')},
    ('ISLE_CORVIN_2', 'Extreme'): {'': ['Lead: Best'], 'SIGNATURE': phase(50, PLAN_B, 'Heal 20 / Focus Energy', '+1 Spe')},
    ('ISLE_SILVAN', 'Normal'): {'SIGNATURE': phase(50, FOREST, 'Grassy Terrain 4')},
    ('ISLE_SILVAN', 'Hard'): {'SIGNATURE': phase(50, FOREST, 'Grassy Terrain 5 / Heal 15', '+1 Def')},
    ('ISLE_SILVAN', 'Extreme'): {'SIGNATURE': last_stand("SUDOWOODO sways like a tree\\nin a storm. But it holds! | MOGELBAUM wankt wie ein Baum\\nim Sturm. Aber es hält!")
                                 + phase(60, FOREST, 'Grassy Terrain 5 / Heal 15', '+1 Def') + phase(25, SLOW, 'Trick Room 4')},
    ('ISLE_SERICA', 'Normal'): {'SIGNATURE': phase(50, SILK, 'Heal 15 / Cure', '+1 Def')},
    ('ISLE_SERICA', 'Hard'): {'LEAVANNY': ['Legacy Text: ' + HEIR, 'Legacy Boosts: +1 Def'], 'SIGNATURE': phase(50, SILK, 'Heal 20 / Cure / Reflect 3', '+1 Spe')},
    ('ISLE_SERICA', 'Extreme'): {'LEAVANNY': ['Legacy Text: ' + HEIR, 'Legacy Boosts: +1 Def / +1 SpD'],
                                 'SIGNATURE': last_stand("VIVILLON hangs by a thread.\\nBut the thread holds! | VIVILLON hängt am seidenen\\nFaden. Aber der Faden hält!")
                                 + phase(60, SILK, 'Heal 15 / Cure / Sticky Web', '+1 Spe') + phase(25, WEAVE, 'Light Screen 3 / Tailwind 3')},
    ('ISLE_LINNEA', 'Normal'): {'SIGNATURE': phase(50, AWAKE, 'Heal 10', '+1 Spe')},
    ('ISLE_LINNEA', 'Hard'): {'': ['Lead: Random'], 'SIGNATURE': phase(50, AWAKE, 'Heal 20 / Cure / Tailwind 3', '+1 Atk')},
    ('ISLE_LINNEA', 'Extreme'): {'': ['Lead: Random'], 'SIGNATURE': last_stand("LOPUNNY does not want to let\\nLINNEA down and holds on! | SCHLAPOR will LINNEA nicht\\nenttäuschen und hält durch!")
                                 + phase(60, AWAKE, 'Heal 15 / Cure / Tailwind 3', '+1 Atk') + phase(25, JUMP, 'Focus Energy', '+1 Spe')},
    ('ISLE_SOLARA', 'Normal'): {'SIGNATURE': phase(50, NOON, 'Sun 4 / Heal 10')},
    ('ISLE_SOLARA', 'Hard'): {'': ['Every Turns: 5', 'Every Text: ' + WARM, 'Every Effects: Sun'], 'SIGNATURE': phase(50, NOON, 'Sun 5 / Heal 20', moves='Solar Beam')},
    ('ISLE_SOLARA', 'Extreme'): {'': ['Every Turns: 4', 'Every Text: ' + WARM, 'Every Effects: Sun / Heal 6'],
                                 'SIGNATURE': last_stand("The sun stands still.\\nSOLROCK refuses to set! | Die Sonne steht still.\\nSONNFEL will nicht untergehen!")
                                 + phase(60, NOON, 'Sun 5 / Heal 15', moves='Solar Beam') + phase(25, NIGHT, 'Light Screen 3 / Safeguard 3', '+1 Atk')},
    ('ISLE_HELIO', 'Normal'): {'SIGNATURE': phase(50, POWER, 'Electric Terrain 4 / Heal 10')},
    ('ISLE_HELIO', 'Hard'): {'SIGNATURE': ['Entry Effects: Light Screen 3', 'Entry Once: Yes'] + phase(50, POWER, 'Electric Terrain 5 / Heal 20', '+1 Spe')},
    ('ISLE_HELIO', 'Extreme'): {'': ['Every Turns: 4', 'Every Text: ' + CHARGE, 'Every Boosts: +1 Spe'],
                                'SIGNATURE': ['Entry Effects: Light Screen 3', 'Entry Once: Yes'] + last_stand("The lamp flickers…\\nbut RAICHU stays on its feet! | Die Lampe flackert…\\naber RAICHU bleibt stehen!")
                                + phase(60, POWER, 'Electric Terrain 5 / Heal 15', '+1 Spe') + phase(25, FUSES, 'Thunderstorm 3', '+1 Atk / -1 Def / -1 SpD')},
    ('ISLE_CORVIN_3', 'Normal'): {'SIGNATURE': phase(50, WORKED, 'Heal 10 / Focus Energy')},
    ('ISLE_CORVIN_3', 'Hard'): {'': ['Lead: Best'], 'SIGNATURE': phase(50, WORKED, 'Heal 20 / Focus Energy', '+1 Spe')},
    ('ISLE_CORVIN_3', 'Extreme'): {'': ['Lead: Best'], 'SIGNATURE': last_stand("LUCARIO feels the aura of\\nCORVIN and keeps standing! | LUCARIO spürt CORVINS Aura\\nund bleibt stehen!")
                                   + phase(60, WORKED, 'Haze / Heal 15', '+1 Atk / +1 Spe') + phase(25, TRUST, 'Reflect 3 / Light Screen 3')},
    # the others
    ('ISLE_LICHT_4', 'Normal'): {'': ['Lead: Random']},
    ('ISLE_LICHT_4', 'Hard'): {'': ['Lead: Random']},
    ('ISLE_LICHT_4', 'Extreme'): {'': ['Lead: Random']},
    ('ISLE_NADJA', 'Normal'): {'': ['Lead: Best'], 'SIGNATURE': ['Random Item: Oran Berry / Silver Powder / Focus Band']},
    ('ISLE_NADJA', 'Hard'): {'': ['Lead: Best']},
    ('ISLE_NADJA', 'Extreme'): {'': ['Lead: Best']},
    ('PALMERA_JARO', 'Normal'): {'': ['Lead: Best'], 'SIGNATURE': ['Random Item: Sitrus Berry / Dragon Fang / Soft Sand']},
    ('PALMERA_JARO', 'Hard'): {'': ['Lead: Best']},
    ('PALMERA_JARO', 'Extreme'): {'': ['Lead: Best']},
}
