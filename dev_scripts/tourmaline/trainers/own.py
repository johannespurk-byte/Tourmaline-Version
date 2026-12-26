"""Tourmaline: trainers whose teams are chosen by hand (used by make_trainers.py).
   NEW: name -> (head, POKeMON of NORMAL in order, level of the strongest one). The other modes are made from it.
   A species may carry an item: 'ABSOL@ABSOLITE'. GONE: trainers that are no longer in the game; their numbers stay taken.
   MEGA: which POKeMON Mega Evolves for a boss (name begins with ..., the longest one counts)."""


def head(name, cls, pic, gender, music, *more):
    return ['Name: ' + name, 'Class: ' + cls, 'Pic: ' + pic, 'Gender: ' + gender, 'Music: ' + music, 'Double Battle: No', 'AI: Smart Trainer', *more]


GONE = ('ISLE_LINNEA_2', 'ISLE_LINNEA_2_FIRE', 'ISLE_LINNEA_2_WATER', 'ISLE_NIGHT_1', 'ISLE_NIGHT_2', 'ISLE_NIGHT_3', 'ISLE_NYX')

_L = head('LINNEA', 'Rival', 'Linnea', 'Female', 'Female', 'Mugshot: Pink', 'Environment: Beach',
          "Text Start: LINNEA: The keeper can wait.\\nYou can't! | LINNEA: Der Wärter kann warten.\\nDu nicht!",
          "Text Last Pokemon: LINNEA: One left. That's when\\nI get dangerous! | LINNEA: Nur noch eins. Genau dann\\nwerde ich gefährlich!")
_C = head('CORVIN', 'Rival', 'Corvin', 'Male', 'Cool', 'Mugshot: Navy', 'Environment: Puddle', 'Battle Music: MUS_TM_VS_RIVAL',
          "Text Start: CORVIN: No excuses today.\\nNeither yours nor mine. | CORVIN: Heute keine Ausreden.\\nWeder deine noch meine.",
          "Text First Loss: CORVIN: Good. So you really\\nhave got better. | CORVIN: Gut. Du bist also\\nwirklich besser geworden.",
          "Text Last Pokemon: CORVIN: We don't lose on this\\nbeach. Not a second time! | CORVIN: An diesem Strand verlieren\\nwir nicht. Kein zweites Mal!")
NEW = {
    'ISLE_LINNEA': (_L, 'MAREEP SWABLU BUNEARY MARILL GILLKIN', 17),
    'ISLE_LINNEA_FIRE': (_L, 'MARILL SWABLU MAREEP BUNEARY FERNAWN', 17),
    'ISLE_LINNEA_WATER': (_L, 'EEVEE MARILL SWABLU MAREEP KINDLUP', 17),
    'ISLE_CORVIN_3': (_C, 'ROOKIDEE NICKIT RIOLU HOUNDOUR KINDLUP', 20),
    'ISLE_CORVIN_3_FIRE': (_C, 'MURKROW POOCHYENA MACHOP HOUNDOUR GILLKIN', 20),
    'ISLE_CORVIN_3_WATER': (_C, 'STARLY HOUNDOUR MACHOP NICKIT FERNAWN', 20),
    'ISLE_SOLARA': (head('SOLARA', 'Licht Admin', 'Licht Admin F', 'Female', 'Aqua', 'Mugshot: Sand', 'Environment: Licht',
                         "Text Start: SOLARA: Look into the light.\\nIt burns every doubt away! | SOLARA: Sieh in das Licht.\\nEs brennt jeden Zweifel fort!",
                         "Text Last Pokemon: SOLARA: My sun has not set yet! | SOLARA: Meine Sonne ist noch nicht\\nuntergegangen!"),
                    'PONYTA_GALAR LITLEO MORELULL HELIOPTILE SOLROCK', 18),
    'ISLE_HELIO': (head('HELIO', 'Licht Admin', 'Licht Admin M', 'Male', 'Aqua', 'Mugshot: Sand', 'Environment: Licht',
                        "Text Start: HELIO: You are standing in the\\ndark. Let me help you! | HELIO: Du stehst im Dunkeln.\\nIch helfe dir heraus!",
                        "Text Last Pokemon: HELIO: One spark is enough\\nfor a fire! | HELIO: Ein Funke genügt\\nfür ein Feuer!"),
                   'CHINCHOU FLETCHLING MAGNEMITE TOGEPI HAWLUCHA', 19),
    'ISLE_LICHT_1': (head('PHILO', 'Team Licht', 'Licht Grunt M', 'Male', 'Aqua', 'Environment: Licht'), 'MORELULL VOLTORB', 16),
    'ISLE_LICHT_2': (head('AURORA', 'Team Licht', 'Licht Grunt F', 'Female', 'Aqua', 'Environment: Licht'), 'FLABEBE CHINCHOU', 16),
    'ISLE_LICHT_3': (head('LUX', 'Team Licht', 'Licht Grunt M', 'Male', 'Aqua', 'Environment: Licht'), 'LITWICK HELIOPTILE STARYU', 17),
    'ISLE_LICHT_4': (head('STELLA', 'Team Licht', 'Licht Grunt F', 'Female', 'Aqua', 'Environment: Beach'), 'PONYTA MAREEP SOLROCK', 18),
    'PALMERA_LENI': (head('LENI', 'Tuber F', 'Tuber F', 'Female', 'Female'), 'SANDYGAST CORPHISH AZURILL', 17),
    'PALMERA_RICO': (head('RICO', 'Swimmer M', 'Swimmer M', 'Male', 'Swimmer'), 'CARVANHA HORSEA BUIZEL', 18),
    'PALMERA_MARISOL': (head('MARISOL', 'Beauty', 'Beauty', 'Female', 'Female'), 'ORICORIO STEENEE SALANDIT', 18),
    'PALMERA_PEDRO': (head('PEDRO', 'Fisherman', 'Fisherman', 'Male', 'Hiker'), 'SKRELP CLAUNCHER DRATINI', 18),
    'PALMERA_JARO': (head('JARO', 'Cooltrainer', 'Cooltrainer M', 'Male', 'Cool'), 'EXEGGCUTE STARYU GIBLE', 19),
}

MEGA = {'ISLE_LINNEA': 'AUDINO', 'ISLE_CORVIN': 'ABSOL', 'ISLE_SOLARA': 'SOLROCK', 'ISLE_HELIO': 'HAWLUCHA', 'ISLE_SERICA': 'PINSIR', 'ROXANNE': 'AERODACTYL', 'BRAWLY': 'HERACROSS', 'WATTSON': 'MANECTRIC',
        'FLANNERY': 'CAMERUPT', 'NORMAN': 'KANGASKHAN', 'WINONA': 'SKARMORY', 'TATE_AND_LIZA': 'SOLROCK', 'JUAN': 'KINGDRA', 'SIDNEY': 'ABSOL', 'PHOEBE': 'BANETTE', 'GLACIA': 'FROSLASS', 'DRAKE': 'SALAMENCE',
        'STEVEN': 'METAGROSS', 'WALLACE': 'GYARADOS', 'WALLY': 'GALLADE', 'BRENDAN': 'TROPIUS', 'MAY': 'ALTARIA', 'MAXIE': 'CAMERUPT', 'TABITHA': 'CAMERUPT', 'ARCHIE': 'SHARPEDO', 'SHELLY': 'SHARPEDO', 'MATT': 'SHARPEDO',
        'LICHT_ADMIN_SOLARA': 'SOLROCK', 'LICHT_ADMIN_HELIO': 'HAWLUCHA', 'LICHT_LEADER': 'AMPHAROS', 'ETERNITY_ADMIN': 'SABLEYE', 'ETERNITY_LEADER': 'GENGAR'}

# liked POKeMON come first for the normal trainers, dull ones last
COOL = set('''GIBLE LARVITAR BAGON DRATINI BELDUM RIOLU ZORUA AXEW DEINO DREEPY FRIGIBAX JANGMO_O GOOMY LARVESTA SCYTHER HERACROSS PINSIR ABSOL SNEASEL GROWLITHE HOUNDOUR SHINX LITWICK HONEDGE SANDILE TRAPINCH ARON
 GASTLY MISDREAVUS SKARMORY AERODACTYL ROOKIDEE RUFFLET FLETCHLING STARLY MURKROW CARVANHA HORSEA STARYU LAPRAS GLIGAR SKORUPI DRILBUR ROCKRUFF TOXEL HATENNA IMPIDIMP CHARCADET MIENFOO HAWLUCHA SCRAGGY MACHOP
 TYRUNT AMAURA CRANIDOS SHIELDON ARCHEN TIRTOUGA GOLETT DHELMISE MIMIKYU TOGEPI EEVEE RALTS MAREEP ELECTRIKE JOLTIK ELEKID MAGBY SALANDIT DARUMAKA ROSELIA SHROOMISH FOMANTIS SNOVER FROSLASS SPIRITOMB SKRELP
 CLAUNCHER BINACLE MAREANIE SEWADDLE VENIPEDE GRUBBIN SIZZLIPEDE NOIBAT SWABLU APPLIN BRONZOR PAWNIARD VULLABY TRUBBISH CORPHISH FERROSEED LILEEP ANORITH KANGASKHAN SNORLAX MUNCHLAX PORYGON ROTOM KLINK
 MAREEP_ETERNIA SWABLU_ETERNIA CARVANHA_ETERNIA GASTLY_ETERNIA BUDEW_ETERNIA CATERPIE_ETERNIA ARON_ETERNIA ROLYCOLY_ETERNIA WAILMER_ETERNIA SPHEAL_ETERNIA'''.split())
DULL = set('''ZIGZAGOON POOCHYENA WURMPLE RATTATA BIDOOF PATRAT SENTRET SUNKERN LUVDISC SPINDA PYUKUMUKU MAGIKARP KRICKETOT YUNGOOS SKWOVET BUNNELBY FURFROU PLUSLE MINUN VOLBEAT ILLUMISE CASTFORM CHERUBI COMBEE CATERPIE WEEDLE
 LEDYBA SPINARAK HOOTHOOT PIDGEY SPEAROW GOLDEEN SKITTY WHISMUR SEEDOT LILLIPUP TAILLOW WINGULL GULPIN NINCADA SURSKIT BURMY SCATTERBUG BLIPBUG HOPPIP MEOWTH GLAMEOW WOOLOO FIDOUGH CORSOLA DELIBIRD UNOWN CHATOT'''.split())
