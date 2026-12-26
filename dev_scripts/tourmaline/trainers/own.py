"""Tourmaline: ALL trainers of the game in the order of the story, their teams chosen by hand (used by make_trainers.py).
   STORY is a list of (heading, note under it, trainers). A trainer is one of
     normal(NAME, who that is, head, 'POKeMON ...', level)                     one team for all three modes
     boss(NAME, who that is, head, level, 'NORMAL', 'HARD', 'EXTREME')         HARD is one level higher, EXTREME two
   The last POKeMON is the strongest one: the SIGNATURE. It has the given level, the others one less.
   With a Mega Stone behind it (HERACROSS@HERACRONITE) it Mega Evolves; the other items are chosen by the generator.
   MOVES: moves that are chosen by hand, (trainer, mode) -> POKeMON -> 'ABILITY@ITEM: four moves' (or only the moves).
   A trainer name fits to all that begin with it. For all others the generator chooses."""


def head(name, cls, pic, gender, music, *more, ai='Smart Trainer'):
    return ['Name: ' + name, 'Class: ' + cls, 'Pic: ' + pic, 'Gender: ' + gender, 'Music: ' + music, 'Double Battle: No', 'AI: ' + ai, *more]


def normal(name, note, head_, team, level):
    return dict(name=name, note=note, head=head_, level=level, teams={'Normal': team})


def boss(name, note, head_, level, *teams):
    return dict(name=name, note=note, head=head_, level=level, teams=dict(zip(('Normal', 'Hard', 'Extreme'), teams)))


EASY, BASIC, SMART, ACE = 'Check Bad Move / Try To Faint', 'Basic Trainer', 'Smart Trainer', 'Smart Trainer / Ace Pokemon'
GYM = 'Battle Music: MUS_TM_VS_GYM_LEADER'

# ------------------------------------------------------------------ the rivals
LINNEA = head('LINNEA', 'Rival', 'Linnea', 'Female', 'Female', 'Mugshot: Pink')
CORVIN = head('CORVIN', 'Rival', 'Corvin', 'Male', 'Cool', 'Mugshot: Navy')
CORVIN_VILLAGE = head('CORVIN', 'Rival', 'Corvin', 'Male', 'Cool', 'Mugshot: Navy', ai=ACE)
LINNEA_TOWER = head('LINNEA', 'Rival', 'Linnea', 'Female', 'Female', 'Mugshot: Pink', 'Environment: Beach',
                    "Text Start: LINNEA: The keeper can wait.\\nYou can't! | LINNEA: Der Wärter kann warten.\\nDu nicht!",
                    "Text Last Pokemon: LINNEA: One left. That's when\\nI get dangerous! | LINNEA: Nur noch eins. Genau dann\\nwerde ich gefährlich!",
                    "Text Mega: LINNEA: Ears up, LOPUNNY!\\nNow we really hop! | LINNEA: Ohren hoch, SCHLAPOR!\\nJetzt wird gehüpft!", ai=ACE)
CORVIN_BEACH = head('CORVIN', 'Rival', 'Corvin', 'Male', 'Cool', 'Mugshot: Navy', 'Environment: Puddle', 'Battle Music: MUS_TM_VS_RIVAL',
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
                'ROOKIDEE %s SHINX ABSOL RIOLU %s' % (third, c),
                'CORVISQUIRE %s LUXIO ABSOL LUCARIO %s' % (third, GROWN[c]))


def linnea_tower(end):
    l = PARTNER[end][0]
    third = 'MARILL' if l == 'KINDLUP' else 'GROWLITHE'
    return boss('ISLE_LINNEA' + end, 'LINNEA, wenn du %s hast' % STARTER[end], LINNEA_TOWER, 17,
                'SWABLU FLAAFFY %s %s LOPUNNY' % (third, GROWN[l]),
                'SWABLU FLAAFFY %s TOGETIC %s LOPUNNY' % (third, GROWN[l]),
                'SWABLU FLAAFFY %s TOGETIC %s LOPUNNY@LOPUNNITE' % (third.replace('MARILL', 'AZUMARILL'), GROWN[l]))


def corvin_beach(end):
    c = PARTNER[end][1]
    third = 'SANDILE' if c == 'KINDLUP' else 'HOUNDOUR'
    return boss('ISLE_CORVIN_3' + end, 'CORVIN, wenn du %s hast' % STARTER[end], CORVIN_BEACH, 20,
                'CORVISQUIRE %s LUXIO %s LUCARIO' % (third, GROWN[c]),
                'CORVISQUIRE %s LUXIO ABSOL %s LUCARIO' % (third, GROWN[c]),
                'CORVISQUIRE %s LUXIO ABSOL %s LUCARIO@LUCARIONITE' % (dict(SANDILE='KROKOROK', HOUNDOUR='HOUNDOOM')[third], GROWN[c]))


# ------------------------------------------------------------------ the story
STORY = [
    ('1. INSEL CORALIA: das LABOR', 'Der erste Kampf, eins gegen eins. Was _FIRE und _WATER bedeutet, steht oben bei DIE RIVALEN.',
     [t for end in PARTNER for t in lab(end)]),

    ('2. INSELPFAD: der Weg nach MOOSHAIN', '', [
        normal('ISLE_JONAS', 'JONAS: Hier ist sein Wald, jedenfalls bis zu dem Baum da', head('JONAS', 'Youngster', 'Youngster', 'Male', 'Male', ai=EASY), 'STARLY SHINX', 8),
        normal('ISLE_MIRA', 'MIRA: das süßeste Team der Insel. Sie spricht von HASPIROR', head('MIRA', 'Lass', 'Lass', 'Female', 'Girl', ai=EASY), 'CLEFFA BUNEARY', 9),
        normal('ISLE_BENNO', 'BENNO: Da ist der Wurm drin', head('BENNO', 'Bug Catcher', 'Bug Catcher', 'Male', 'Male', ai=EASY), 'COMBEE GRUBBIN', 9),
        normal('ISLE_LEONIE', 'LEONIE: Picknick mit Pilzen. Sie spricht von KNILZ', head('LEONIE', 'Picnicker', 'Picnicker', 'Female', 'Girl', ai=BASIC), 'MAREEP SHROOMISH', 10),
        normal('ISLE_HANNES', 'HANNES: An ihm und seinen Brocken kommt keiner vorbei', head('HANNES', 'Hiker', 'Hiker', 'Male', 'Hiker', ai=BASIC), 'GEODUDE MAKUHITA MUNCHLAX', 10),
    ]),

    ('3. KÜSTE: der Weg zum LEUCHTTURM', '', [
        normal('ISLE_NELE', 'NELE: treibt mit AZURILL im Schwimmring', head('NELE', 'Tuber F', 'Tuber F', 'Female', 'Girl', ai=EASY), 'WOOPER AZURILL', 6),
        normal('ISLE_OLAF', 'OLAF: sein bester Fang', head('OLAF', 'Fisherman', 'Fisherman', 'Male', 'Hiker', ai=EASY), 'REMORAID CORPHISH', 7),
        normal('ISLE_KAI', 'KAI: hat jedes Meer befahren', head('KAI', 'Sailor', 'Sailor', 'Male', 'Male', ai=EASY), 'WINGULL MACHOP STARYU', 8),
    ]),

    ('4. MOOSHAIN: CORVIN vor der ARENA', 'Vor der Prüfung. Sein Rabe und RIOLU sind immer dabei.', [corvin_village(end) for end in PARTNER]),

    ('5. MOOSHAIN: die PFLANZEN-PRÜFUNG', 'Erst SILVAN in seinem Haus, dann die drei im BLÜTENWALD.', [
        boss('ISLE_SILVAN', 'SILVAN, der HAINWÄCHTER. Signature: MOGELBAUM',
             head('SILVAN', 'Grove Warden', 'Silvan', 'Male', 'Cool', GYM, 'Mugshot: Green',
                  "Text Last Pokemon: SILVAN: You think that's a tree?\\nLook again! | SILVAN: Du hältst das für einen Baum?\\nSieh genau hin!", ai=ACE), 14,
             'MORELULL TANGELA PHANTUMP SUDOWOODO',
             'MORELULL LOMBRE FERROSEED TANGELA PHANTUMP SUDOWOODO',
             'SHIINOTIC LOMBRE FERROSEED TANGELA PHANTUMP SUDOWOODO'),
        normal('ISLE_FLORA', 'FLORA: Blumen, dazu ihre SONNENBLUME', head('FLORA', 'Aroma Lady', 'Aroma Lady', 'Female', 'Female', ai=BASIC), 'FLABEBE SUNKERN BUDEW_ETERNIA', 12),
        normal('ISLE_TILL', 'TILL: Käfer aus dem Wald', head('TILL', 'Bug Catcher', 'Bug Catcher', 'Male', 'Male', ai=BASIC), 'SEWADDLE CUTIEFLY VENIPEDE', 13),
        normal('ISLE_RUNA', 'RUNA: bewacht den ALTAR', head('RUNA', 'Pkmn Ranger', 'Pokemon Ranger F', 'Female', 'Girl', ai=BASIC), 'DEERLING RUFFLET GROWLITHE', 13),
    ]),

    ('6. ARENA VON MOOSHAIN (Käfer): SEIDEN-ORDEN', 'Alle haben Käfer. Beim Kampf gegen SERICA liegt von Anfang an ein Klebenetz.', [
        normal('ISLE_LUIS', 'LUIS: fängt sie mit dem Netz im Flug', head('LUIS', 'Bug Catcher', 'Bug Catcher', 'Male', 'Male', ai=BASIC), 'BUTTERFREE YANMA BEEDRILL', 14),
        normal('ISLE_ANNI', 'ANNI: zählt 4218 Fäden', head('ANNI', 'Lass', 'Lass', 'Female', 'Girl', ai=BASIC), 'LEDYBA CUTIEFLY VIVILLON_MEADOW', 15),
        normal('ISLE_ROSALIE', 'ROSALIE: tanzende Flügel, erst WAUMPEL, dann Kokon', head('ROSALIE', 'Aroma Lady', 'Aroma Lady', 'Female', 'Female', ai=BASIC), 'ILLUMISE DUSTOX BEAUTIFLY', 15),
        normal('ISLE_KURT', 'KURT: seine Sammlung mit Panzer und Horn', head('KURT', 'Bug Maniac', 'Bug Maniac', 'Male', 'Suspicious', ai=BASIC), 'NINCADA DWEBBLE KARRABLAST', 15),
        normal('ISLE_FRIEDA', 'FRIEDA: Die Käfer waren schneller beim Kuchen', head('FRIEDA', 'Picnicker', 'Picnicker', 'Female', 'Girl', ai=BASIC), 'COMBEE SURSKIT SIZZLIPEDE', 15),
        normal('ISLE_NADJA', 'NADJA: die Beste vor SERICA, nur Spinnen', head('NADJA', 'Cooltrainer', 'Cooltrainer F', 'Female', 'Cool'), 'SPINARAK JOLTIK DEWPIDER', 16),
        boss('ISLE_SERICA', 'SERICA, die 1. ARENALEITERIN. Signature: SKARABORN, in Extreme als MEGA-SKARABORN',
             head('SERICA', 'Leader', 'Serica', 'Female', 'Female', GYM, 'Items: Super Potion', 'Mugshot: Purple', 'Starting Status: Sticky Web Player',
                  "Text Last Pokemon: SERICA: My strongest thread\\nhas a horn, HERACROSS! | SERICA: Mein stärkster Faden\\nträgt ein Horn, SKARABORN!",
                  "Text Mega: SERICA: Break out of your cocoon,\\nHERACROSS! | SERICA: Sprenge deinen Kokon,\\nSKARABORN!", ai=ACE), 17,
             'BEAUTIFLY CUTIEFLY SPIDOPS LEAVANNY HERACROSS',
             'DEWPIDER JOLTIK CUTIEFLY SPIDOPS LEAVANNY HERACROSS',
             'ARAQUANID JOLTIK RIBOMBEE SPIDOPS LEAVANNY HERACROSS@HERACRONITE'),
    ]),

    ('7. KÜSTE: LINNEA vor dem LEUCHTTURM', 'Nach dem 1. ORDEN. Signature: SCHLAPOR, in Extreme als MEGA-SCHLAPOR.', [linnea_tower(end) for end in PARTNER]),

    ('8. LEUCHTTURM: TEAM LICHT', 'Alles, was leuchtet: Etage für Etage nach oben, auf dem Dach die beiden VORSTÄNDE.', [
        normal('ISLE_LICHT_1', 'PHILO bei den Maschinen: Sein Lichtlein geht aus', head('PHILO', 'Team Licht', 'Licht Grunt M', 'Male', 'Aqua', 'Environment: Licht'), 'MORELULL VOLTORB LITWICK', 16),
        normal('ISLE_LICHT_2', 'AURORA bei den Flaggen: Polarlicht', head('AURORA', 'Team Licht', 'Licht Grunt F', 'Female', 'Aqua', 'Environment: Licht'), 'FLABEBE CHINCHOU AMAURA', 16),
        normal('ISLE_LICHT_3', 'LUX vor der Treppe: die letzte Lampe', head('LUX', 'Team Licht', 'Licht Grunt M', 'Male', 'Aqua', 'Environment: Licht'), 'HELIOPTILE VOLBEAT LUXIO', 17),
        boss('ISLE_SOLARA', 'SOLARA, die Sonne. Signature: SONNFEL, in Extreme als MEGA-SONNFEL',
             head('SOLARA', 'Licht Admin', 'Licht Admin F', 'Female', 'Aqua', 'Mugshot: Sand', 'Environment: Licht',
                  "Text Start: SOLARA: Look into the light.\\nIt burns every doubt away! | SOLARA: Sieh in das Licht.\\nEs brennt jeden Zweifel fort!",
                  "Text Last Pokemon: SOLARA: My sun has not set yet! | SOLARA: Meine Sonne ist noch nicht\\nuntergegangen!",
                  "Text Mega: SOLARA: Rise, my sun!\\nNever set again! | SOLARA: Geh auf, meine Sonne!\\nGeh nie wieder unter!", ai=ACE), 18,
             'HELIOPTILE LITLEO PONYTA_GALAR SUNFLORA SOLROCK',
             'HELIOPTILE LITLEO PONYTA_GALAR LARVESTA SUNFLORA SOLROCK',
             'HELIOLISK LITLEO ESPEON LARVESTA SUNFLORA SOLROCK@SOLROCKITE'),
        boss('ISLE_HELIO', 'HELIO an der Lampe. Signature: RAICHU, in Extreme als MEGA-RAICHU',
             head('HELIO', 'Licht Admin', 'Licht Admin M', 'Male', 'Aqua', 'Mugshot: Sand', 'Environment: Licht',
                  "Text Start: HELIO: You are standing in the\\ndark. Let me help you! | HELIO: Du stehst im Dunkeln.\\nIch helfe dir heraus!",
                  "Text Last Pokemon: HELIO: One spark is enough\\nfor a fire! | HELIO: Ein Funke genügt\\nfür ein Feuer!",
                  "Text Mega: HELIO: Full power, RAICHU!\\nLet it be day! | HELIO: Volle Leistung, RAICHU!\\nEs werde Tag!", ai=ACE), 19,
             'CHINCHOU FLETCHINDER MAGNEMITE HAWLUCHA RAICHU',
             'CHINCHOU FLETCHINDER MAGNEMITE TOGETIC HAWLUCHA RAICHU',
             'CHINCHOU FLETCHINDER MAGNEMITE TOGETIC HAWLUCHA RAICHU@RAICHUNITE_X'),
        normal('ISLE_LICHT_4', 'STELLA am WESTSTRAND, nach dem LEUCHTTURM: Mond, Stern und Sonne', head('STELLA', 'Team Licht', 'Licht Grunt F', 'Female', 'Aqua', 'Environment: Beach'), 'CLEFAIRY STARYU SOLROCK', 18),
    ]),

    ('9. SÜDSTRAND: CORVIN vor der Abfahrt', 'Das Finale der Insel. Signature: LUCARIO, in Extreme als MEGA-LUCARIO.', [corvin_beach(end) for end in PARTNER]),

    ('10. FESTLAND: der Strand von PALMERA', '', [
        normal('PALMERA_LENI', 'LENI: ihre Sandburg', head('LENI', 'Tuber F', 'Tuber F', 'Female', 'Female'), 'CORPHISH MARILL SANDYGAST', 17),
        normal('PALMERA_RICO', 'RICO: ist von der Insel hergeschwommen', head('RICO', 'Swimmer M', 'Swimmer M', 'Male', 'Swimmer'), 'CARVANHA HORSEA BUIZEL', 18),
        normal('PALMERA_MARISOL', 'MARISOL: tanzt. Sie spricht von CHOREOGEL', head('MARISOL', 'Beauty', 'Beauty', 'Female', 'Female'), 'SALANDIT STEENEE ORICORIO', 18),
        normal('PALMERA_PEDRO', 'PEDRO: giftig, bewaffnet oder ein Drache', head('PEDRO', 'Fisherman', 'Fisherman', 'Male', 'Hiker'), 'SKRELP CLAUNCHER DRATINI', 18),
        normal('PALMERA_JARO', 'JARO: trainiert seit Wochen für die ARENA', head('JARO', 'Cooltrainer', 'Cooltrainer M', 'Male', 'Cool'), 'EXEGGCUTE STARYU GIBLE', 19),
    ]),
]

MOVES = {
    # the signatures
    ('ISLE_SILVAN', 'Normal'): {'SUDOWOODO': 'ROCK_TOMB RAZOR_LEAF LOW_KICK FLAIL'},
    ('ISLE_SILVAN', 'Hard'): {'SUDOWOODO': 'STURDY@SITRUS_BERRY: SEED_BOMB ROCK_BLAST HAMMER_ARM SUCKER_PUNCH'},
    ('ISLE_SILVAN', 'Extreme'): {'SUDOWOODO': 'ROCK_HEAD@LIFE_ORB: WOOD_HAMMER ROCK_SLIDE SUCKER_PUNCH EARTHQUAKE', 'PHANTUMP': 'HORN_LEECH SHADOW_CLAW WILL_O_WISP SUCKER_PUNCH'},
    ('ISLE_SERICA', 'Normal'): {'HERACROSS': 'BUG_BITE ARM_THRUST HORN_ATTACK KNOCK_OFF', 'SPIDOPS': 'SPIDER_DROP SILK_TRAP LOW_KICK KNOCK_OFF'},
    ('ISLE_SERICA', 'Hard'): {'HERACROSS': 'MOXIE@LIFE_ORB: LUNGE BRICK_BREAK ROCK_BLAST SWORDS_DANCE', 'SPIDOPS': 'SPIDER_DROP SILK_TRAP BRICK_BREAK KNOCK_OFF'},
    # MEGA HERACROSS has SKILL LINK: PIN MISSILE and ROCK BLAST always hit five times. The web already lies there, nobody has to lay it
    ('ISLE_SERICA', 'Extreme'): {'HERACROSS': 'MOXIE: PIN_MISSILE CLOSE_COMBAT ROCK_BLAST SWORDS_DANCE', 'ARAQUANID': 'LIQUIDATION LEECH_LIFE CRUNCH TOXIC',
                                 'RIBOMBEE': 'QUIVER_DANCE MOONBLAST BUG_BUZZ STUN_SPORE', 'LEAVANNY': 'LEAF_BLADE X_SCISSOR SWORDS_DANCE KNOCK_OFF'},
    ('ISLE_LINNEA', 'Normal'): {'LOPUNNY': 'HEADBUTT DOUBLE_KICK FAKE_OUT CHARM'},
    ('ISLE_LINNEA', 'Hard'): {'LOPUNNY': 'FIRST_STRIKE@SILK_SCARF: BODY_SLAM DRAIN_PUNCH ICE_PUNCH FAKE_OUT'},
    ('ISLE_LINNEA', 'Extreme'): {'LOPUNNY': 'BODY_SLAM CLOSE_COMBAT TRIPLE_AXEL FAKE_OUT'},
    ('ISLE_CORVIN_3', 'Normal'): {'LUCARIO': 'FORCE_PALM METAL_CLAW BONE_RUSH WORK_UP'},
    ('ISLE_CORVIN_3', 'Hard'): {'LUCARIO': 'INNER_FOCUS@LIFE_ORB: AURA_SPHERE FLASH_CANNON DARK_PULSE NASTY_PLOT'},
    ('ISLE_SOLARA', 'Normal'): {'SOLROCK': 'ROCK_SLIDE ZEN_HEADBUTT WILL_O_WISP MORNING_SUN'},
    ('ISLE_SOLARA', 'Hard'): {'SOLROCK': 'LEVITATE@LEFTOVERS: ROCK_SLIDE ZEN_HEADBUTT FLARE_BLITZ MORNING_SUN'},
    # MEGA SOLROCK is ROCK and FIRE and brings the sun
    ('ISLE_SOLARA', 'Extreme'): {'SOLROCK': 'FLARE_BLITZ ROCK_SLIDE ZEN_HEADBUTT MORNING_SUN', 'HELIOLISK': 'VOLT_SWITCH HYPER_VOICE SURF DARK_PULSE'},
    ('ISLE_HELIO', 'Normal'): {'RAICHU': 'DISCHARGE SWIFT SIGNAL_BEAM THUNDER_WAVE'},
    ('ISLE_HELIO', 'Hard'): {'RAICHU': 'LIGHTNING_ROD@EXPERT_BELT: THUNDERBOLT SURF SIGNAL_BEAM NASTY_PLOT'},
    # MEGA RAICHU X hits with ATTACK and puts the whole field under power
    ('ISLE_HELIO', 'Extreme'): {'RAICHU': 'WILD_CHARGE EARTHQUAKE KNOCK_OFF PLAY_ROUGH', 'MAGNEMITE': 'FLASH_CANNON VOLT_SWITCH SIGNAL_BEAM THUNDER_WAVE'},
    # the others
    ('ISLE_BENNO', 'Normal'): {'GRUBBIN': 'BUG_BITE VISE_GRIP MUD_SLAP STRING_SHOT'},
}
