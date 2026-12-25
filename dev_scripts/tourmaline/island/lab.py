"""Tourmaline: the laboratory of PROF. ZEDER in the village and the two rivals from CORALIA ISLE. Imported by routes.py.
   VAR_CORALIA_LAB  0: nothing yet, 1: LINNEA has brought the player to the laboratory, 2: may choose a POKéMON, 3: has POKéMON and POKéDEX,
                    4: has beaten LINNEA and CORVIN in MOSSGROVE,
                    9: a game from the time before the laboratory that has already left the isle"""
from mapkit import *

LAB = 'CoraliaIsle_Lab'
IDS[LAB] = 'MAP_CORALIA_ISLE_LAB'


def say(who, *texts):
    """who speaks is written above the text box"""
    return ''.join('\tsetspeaker SP_NAME_%s\n\tmsgbox @@_Text_%s, MSGBOX_DEFAULT\n' % (who, t) for t in texts)


def move(who, *steps):
    """moves somebody; the movements get their own labels (see movements())"""
    n = 'M%d' % len(MOVES)
    MOVES.append((n, steps))
    return '\tapplymovement %s, @@_Movement_%s\n' % (who, n)


def movements():
    out = ''.join('\n@@_Movement_%s:\n%s\tstep_end\n' % (n, ''.join('\t%s\n' % s for s in steps)) for n, steps in MOVES)
    MOVES.clear()
    return out


MOVES = []
WAIT = '\twaitmovement 0\n'
ME, Z, L, C = 'LOCALID_PLAYER', 'LOCALID_CORALIA_LAB_ZEDER', 'LOCALID_CORALIA_LAB_LINNEA', 'LOCALID_CORALIA_LAB_CORVIN'
LEFT, RIGHT, UP, DOWN = ('walk_in_place_faster_' + d for d in ('left', 'right', 'up', 'down'))
SPECIES = ('FERNAWN', 'KINDLUP', 'GILLKIN')
BALLS = ('LOCALID_CORALIA_LAB_BALL_GRASS', 'LOCALID_CORALIA_LAB_BALL_FIRE', 'LOCALID_CORALIA_LAB_BALL_WATER')
KIND = ('Grass', 'Fire', 'Water')
# the team is healed on the spot, without a black screen
HEAL_HERE = '\tclosemessage\n\tplayfanfare MUS_HEAL\n\tspecial HealPlayerParty\n\twaitfanfare\n'

# ------------------------------------------------------------------ outside: LINNEA calls the player (in the scripts of the village)

VILLAGE_FRAME = '''
@@_OnFrame:
	map_script_2 VAR_CORALIA_LAB, 0, @@_EventScript_LinneaCalls
	.2byte 0
'''
OUT = 'LOCALID_CORALIA_LINNEA'


def together(way, after=False):
    """LINNEA walks one step ahead of the player; way: d, u, l, r. With after, it ends with LINNEA in the last
       place and the player beside her; else with the player in the last place"""
    step = dict(d='walk_down', u='walk_up', l='walk_left', r='walk_right')
    if after:
        return move(OUT, *[step[c] for c in way[1:]]) + move(ME, *[step[c] for c in way[:-1]]) + WAIT
    return move(OUT, *[step[c] for c in way[1:] + way[-1]]) + move(ME, *[step[c] for c in way]) + WAIT


def village_scene():
    s = '''
@@_EventScript_LinneaCalls::
	call CoraliaIsle_Lab_EventScript_CheckOldGame
	goto_if_ne VAR_CORALIA_LAB, 0, @@_EventScript_NoScene
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 11, @@_EventScript_NotAtTheDoor
	goto_if_ne VAR_0x8005, 9, @@_EventScript_NotAtTheDoor
	lockall
	clearflag FLAG_TEMP_HIDE_LINNEA
	addobject LOCALID_CORALIA_LINNEA
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_ENCOUNTER_MAY, FALSE
''' + move(OUT, *['walk_fast_left'] * 8 + ['walk_fast_up'] * 2) + WAIT + move(ME, DOWN) + WAIT + say('LINNEA', 'LinneaGreets', 'LinneaDream') + '\tclosemessage\n' + \
        together('dddrrrddddrrrd') + move(OUT, RIGHT) + move(ME, RIGHT) + WAIT + '\tdelay 20\n' + say('LINNEA', 'LinneaShadow') + \
        move(OUT, UP) + move(ME, DOWN) + WAIT + say('LINNEA', 'LinneaWish') + '\tclosemessage\n' + move(OUT, RIGHT) + move(ME, RIGHT) + WAIT + '\tdelay 30\n\tplayse SE_PUDDLE\n\tdelay 50\n' + \
        move(OUT, 'emote_heart', 'delay_16', 'delay_16') + WAIT + say('LINNEA', 'LinneaSecret') + '\tclosemessage\n' + together('d' * 14 + 'r' * 8, True) + \
        move(OUT, 'delay_16', LEFT) + WAIT + say('LINNEA', 'LinneaHere') + '''	closemessage
	opendoor 25, 30
	waitdooranim
''' + move(OUT, 'walk_up', 'set_invisible') + move(ME, 'walk_right', 'walk_up') + WAIT + '''	hideplayer
	closedoor 25, 30
	waitdooranim
	setvar VAR_CORALIA_LAB, 1
	warpsilent MAP_CORALIA_ISLE_LAB, 6, 10
	waitstate
	releaseall
	end

@ a game that was saved somewhere else in the village
@@_EventScript_NotAtTheDoor::
	setvar VAR_CORALIA_LAB, 1
@@_EventScript_NoScene::
	end
'''
    return s + movements()


VILLAGE_TEXTS = [
    ('LinneaGreets', "{PLAYER}! There you are! I've been standing here since nine!\\pPROF. CEDAR came with the night boat and has opened the LAB. Today we're getting our first POKéMON!",
     "{PLAYER}! Da bist du ja! Ich stehe hier schon seit neun Uhr!\\pPROF. ZEDER ist mit dem Nachtboot gekommen und hat das LABOR geöffnet. Heute bekommen wir unsere ersten POKéMON!"),
    ('LinneaDream', "But you look tired… A nightmare?\\pTell me about it on the way. Come on, let's go together!",
     "Aber du siehst müde aus… Ein Albtraum?\\pErzähl mir unterwegs davon. Komm, wir gehen zusammen!"),
    ('LinneaShadow', "A giant shadow? And then a king, and everything around him was in bloom?\\pThat sounds like an old fairy tale!", "Ein riesiger Schatten? Und dann ein König, um den herum alles geblüht hat?\\pDas klingt ja wie aus einem alten Märchen!"),
    ('LinneaWish', "You know what? Let's make a wish at the fountain. That helps against bad dreams!", "Weißt du was? Wir wünschen uns etwas am Brunnen. Das hilft gegen böse Träume!"),
    ('LinneaSecret', "I won't tell you what I wished for. Otherwise it won't come true!\\pAnd now quickly to the LAB!", "Was ich mir gewünscht habe, verrate ich nicht. Sonst geht es nicht in Erfüllung!\\pUnd jetzt schnell zum LABOR!"),
    ('LinneaHere', "Here we are! CORVIN is surely inside already. He can never wait.\\pAre you ready? I'm so nervous!", "Da sind wir! CORVIN ist bestimmt schon drin. Der kann es ja nie erwarten.\\pBist du bereit? Ich bin so aufgeregt!"),
]

# ------------------------------------------------------------------ the laboratory


def ball_script(i):
    return '''
@@_EventScript_Ball%(k)s::
	lockall
	goto_if_ne VAR_CORALIA_LAB, 2, @@_EventScript_NotYours
	goto_if_eq VAR_FACING, DIR_SOUTH, @@_EventScript_FromTheFront
	bufferspeciesname STR_VAR_1, SPECIES_%(s)s
	showmonpic SPECIES_%(s)s, 10, 3
	playmoncry SPECIES_%(s)s, CRY_MODE_NORMAL
	setspeaker SP_NAME_CEDAR
	msgbox @@_Text_Choose%(k)s, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, @@_EventScript_TakeYourTime
	setvar VAR_STARTER_MON, %(i)d
	removeobject %(b)s
	givemon SPECIES_%(s)s, 5
	goto @@_EventScript_Received
	end
''' % dict(k=KIND[i], s=SPECIES[i], b=BALLS[i], i=i)


def rival_takes(who, name, i, home):
    """i: number of the ball; home: where the rival stands in row 6. They pass below the player, who stands in row 5"""
    x, d = 5 + i, abs(home - 5 - i)
    to, back = ('left', 'right') if x < home else ('right', 'left')
    return '''
@@_EventScript_%(n)sTakes%(k)s::
%(go)s	waitmovement 0
	removeobject %(b)s
	bufferspeciesname STR_VAR_1, SPECIES_%(s)s
	playmoncry SPECIES_%(s)s, CRY_MODE_NORMAL
	waitmoncry
%(back)s	waitmovement 0
	return
''' % dict(n=name, k=KIND[i], b=BALLS[i], s=SPECIES[i], go=move(who, *['walk_' + to] * d + ['walk_up', 'delay_16']), back=move(who, 'walk_down', *['walk_' + back] * d + [UP]))


def write_lab():
    write_map(LAB, 'LAYOUT_TM_ISLAND_LAB', [warp(6, 10, 'CoraliaIsle', 4), warp(7, 10, 'CoraliaIsle', 4)], [
        obj('PROF_BIRCH', 6, 3, 'FACE_DOWN', '@Zeder', 'FLAG_TEMP_HIDE_ZEDER', Z),
        obj('LINNEA', 4, 6, 'FACE_UP', '@Linnea', 'FLAG_TEMP_HIDE_LINNEA', L),
        obj('CORVIN', 8, 6, 'FACE_UP', '@Corvin', 'FLAG_TEMP_HIDE_CORVIN', C)] +
        [obj('ITEM_BALL', 5 + i, 4, 'FACE_DOWN', '@Ball' + KIND[i], 'FLAG_TEMP_HIDE_BALLS', BALLS[i]) for i in range(3)] +
        [obj('SCIENTIST_1', 10, 8, 'LOOK_AROUND', '@Aide')],
        [sign(x, 2, '@Books') for x in (0, 1, 2)] + [sign(x, 2, '@Machine') for x in (10, 11, 12)] + [sign(x, 2, '@Map') for x in (4, 5, 7, 8)] + [sign(x, y, '@Glass') for x in (0, 1, 2) for y in (6, 7)] + [sign(x, 9, '@Tubes') for x in (0, 1)] + [sign(12, 9, '@Globe')] +
        [sign(x, y, '@Computer') for x in (10, 11, 12) for y in (5, 6)],
        music='MUS_TM_LAB', coords=[dict(type='trigger', x=x, y=9, elevation=3, var='VAR_CORALIA_LAB', var_value='2', script='@Leave') for x in range(13)])
    code = r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, @@_OnFrame
	.byte 0

@@_OnTransition:
	call @@_EventScript_SetRivals
	call_if_eq VAR_CORALIA_LAB, 0, @@_EventScript_AllHere
	call_if_eq VAR_CORALIA_LAB, 1, @@_EventScript_AllHere
	call_if_eq VAR_CORALIA_LAB, 2, @@_EventScript_AllHere
	end

@@_EventScript_AllHere::
	clearflag FLAG_TEMP_HIDE_LINNEA
	clearflag FLAG_TEMP_HIDE_CORVIN
	clearflag FLAG_TEMP_HIDE_BALLS
	goto_if_eq VAR_CORALIA_LAB, 2, Common_EventScript_NopReturn
	setobjectxyperm LOCALID_CORALIA_LAB_ZEDER, 10, 3
	setobjectmovementtype LOCALID_CORALIA_LAB_ZEDER, MOVEMENT_TYPE_FACE_UP
	setobjectxyperm LOCALID_CORALIA_LAB_LINNEA, 7, 10
	return

@ A game that left the isle before there was a laboratory gets its POKéMON in LITTLEROOT (or has got it already)
@@_EventScript_CheckOldGame::
	goto_if_ne VAR_CORALIA_LAB, 0, Common_EventScript_NopReturn
	goto_if_set FLAG_SYS_POKEMON_GET, @@_EventScript_OldGame
	goto_if_lt VAR_CORALIA_STATE, 3, Common_EventScript_NopReturn
@@_EventScript_OldGame::
	setvar VAR_CORALIA_LAB, 9
	return

@ Who is where: called when a map of the isle is entered. The temporary flags are cleared with every map.
@@_EventScript_SetRivals::
	call @@_EventScript_CheckOldGame
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_CORVIN
	setflag FLAG_TEMP_HIDE_CORVIN_2
	setflag FLAG_TEMP_HIDE_BALLS
	call_if_ge VAR_CORALIA_STATE, 3, @@_EventScript_ZederLeft
	return

@@_EventScript_ZederLeft::
	setflag FLAG_TEMP_HIDE_ZEDER
	return

@@_OnFrame:
	map_script_2 VAR_CORALIA_LAB, 0, @@_EventScript_Welcome
	map_script_2 VAR_CORALIA_LAB, 1, @@_EventScript_Welcome
	.2byte 0

@@_EventScript_Welcome::
	lockall
''' + move(ME, *['walk_up'] * 4) + move(L, 'walk_up', 'walk_left', 'walk_left', 'walk_left', 'walk_up', 'walk_up', 'walk_up') + WAIT + move(C, LEFT) + move(ME, RIGHT) + WAIT + say('CORVIN', 'CorvinLate') + move(L, RIGHT) + WAIT + \
        say('LINNEA', 'LinneaLate') + '\tclosemessage\n' + r'''	playse SE_BIKE_BELL
	setvar VAR_0x8004, 0 @ the machine at the wall goes off
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 4
	special ShakeCamera
	playse SE_M_THUNDERBOLT
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	applymovement LOCALID_CORALIA_LAB_LINNEA, Common_Movement_ExclamationMark
	applymovement LOCALID_CORALIA_LAB_CORVIN, Common_Movement_ExclamationMark
	waitstate
	waitmovement 0
''' + move(L, UP) + move(C, UP) + move(ME, UP) + WAIT + say('CEDAR', 'CedarMachine') + '\tclosemessage\n' + move(Z, DOWN, 'delay_16', UP, 'delay_16') + WAIT + say('CEDAR', 'CedarMeasured') + move(L, RIGHT) + WAIT + \
        say('LINNEA', 'LinneaTells') + '\tclosemessage\n\tapplymovement %s, Common_Movement_ExclamationMark\n' % Z + WAIT + move(Z, *['walk_left'] * 4 + [DOWN]) + move(L, 'delay_16', UP) + WAIT + \
        '\tcopyobjectxytoperm %s\n\tcopyobjectxytoperm %s\n' % (Z, L) + say('CEDAR', 'CedarDream', 'CedarFlowers') + move(C, LEFT) + WAIT + say('CORVIN', 'CorvinHurry') + move(L, RIGHT) + WAIT + say('LINNEA', 'LinneaPatience') + \
        move(L, UP) + move(C, UP) + WAIT + say('CEDAR', 'Welcome', 'ThreePokemon') + ''.join('''	bufferspeciesname STR_VAR_1, SPECIES_%s
	showmonpic SPECIES_%s, 10, 3
	playmoncry SPECIES_%s, CRY_MODE_NORMAL
	setspeaker SP_NAME_CEDAR
	msgbox @@_Text_Present%s, MSGBOX_DEFAULT
	waitmoncry
	hidemonpic
''' % (sp, sp, sp, k) for sp, k in zip(SPECIES, KIND)) + say('LINNEA', 'LinneaCute') + say('CEDAR', 'YouFirst') + move(C, LEFT) + WAIT + say('CORVIN', 'CorvinFine') + move(C, UP) + WAIT + r'''	setvar VAR_CORALIA_LAB, 2
	releaseall
	end

@@_EventScript_Leave::
	lockall
''' + say('CEDAR', 'DontLeave') + '\tclosemessage\n' + move(ME, 'walk_up') + WAIT + r'''	releaseall
	end

@@_EventScript_NotYours::
	releaseall
	end

@@_EventScript_FromTheFront::
''' + say('CEDAR', 'FromTheFront') + r'''	releaseall
	end

@@_EventScript_TakeYourTime::
''' + say('CEDAR', 'TakeYourTime') + r'''	releaseall
	end
''' + ''.join(ball_script(i) for i in range(3)) + r'''
@@_EventScript_Received::
	setflag FLAG_SYS_POKEMON_GET
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message @@_Text_Received
	waitmessage
	waitfanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_RivalsChoose
	setvar VAR_0x8004, 0
	call Common_EventScript_NameReceivedPartyMon
	lockall
@@_EventScript_RivalsChoose::
	closemessage
	call_if_eq VAR_STARTER_MON, 0, @@_EventScript_CorvinTakesFire
	call_if_eq VAR_STARTER_MON, 1, @@_EventScript_CorvinTakesWater
	call_if_eq VAR_STARTER_MON, 2, @@_EventScript_CorvinTakesGrass
''' + say('CORVIN', 'CorvinTook') + '\tclosemessage\n' + r'''	call_if_eq VAR_STARTER_MON, 0, @@_EventScript_LinneaTakesWater
	call_if_eq VAR_STARTER_MON, 1, @@_EventScript_LinneaTakesGrass
	call_if_eq VAR_STARTER_MON, 2, @@_EventScript_LinneaTakesFire
''' + say('LINNEA', 'LinneaTook') + say('CEDAR', 'Partners') + '\tclosemessage\n' + \
        '\tplaybgm MUS_ENCOUNTER_MAY, FALSE\n\tapplymovement %s, Common_Movement_ExclamationMark\n' % L + WAIT + move(L, RIGHT) + move(ME, 'walk_down', LEFT) + move(C, LEFT) + WAIT + say('LINNEA', 'LinneaChallenge') + r'''	closemessage
	trainerbattle_earlyrival TRAINER_ISLE_LINNEA_LAB, RIVAL_BATTLE_HEAL_AFTER, @@_Text_LinneaDefeat, @@_Text_LinneaVictory
	call_if_eq VAR_RESULT, TRUE, @@_EventScript_LinneaWon
	call_if_eq VAR_RESULT, FALSE, @@_EventScript_LinneaLost
''' + move(ME, UP) + WAIT + say('CEDAR', 'CedarHeals') + HEAL_HERE + '\tplaybgm MUS_ENCOUNTER_BRENDAN, FALSE\n\tapplymovement %s, Common_Movement_ExclamationMark\n' % C + WAIT + move(ME, RIGHT) + WAIT + \
        say('CORVIN', 'CorvinChallenge') + r'''	closemessage
	trainerbattle_earlyrival TRAINER_ISLE_CORVIN_1, RIVAL_BATTLE_HEAL_AFTER, @@_Text_CorvinDefeat, @@_Text_CorvinVictory
	call_if_eq VAR_RESULT, TRUE, @@_EventScript_CorvinWon
	call_if_eq VAR_RESULT, FALSE, @@_EventScript_CorvinLost
''' + say('LINNEA', 'LinneaWow') + move(ME, UP) + move(L, UP) + move(C, UP) + WAIT + say('CEDAR', 'CedarHealsAgain') + HEAL_HERE + say('CEDAR', 'WhatABattle', 'Pokedex') + r'''	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message @@_Text_ReceivedPokedex
	waitmessage
	waitfanfare
	call @@_EventScript_StartAdventure
''' + say('CEDAR', 'ExplainPokedex') + r'''	closemessage
	giveitem ITEM_POKE_BALL, 10
''' + say('CEDAR', 'GoAndExplore') + move(C, LEFT) + WAIT + say('CORVIN', 'CorvinLeaves') + '\tclosemessage\n' + move(
        C, 'walk_down', 'walk_down', 'walk_down', 'walk_left', 'walk_down') + move(ME, 'delay_16', RIGHT, 'delay_16', 'delay_16', DOWN) + WAIT + '\tplayse SE_EXIT\n\tremoveobject %s\n\tdelay 20\n' % C + \
        move(L, RIGHT) + move(ME, LEFT) + WAIT + say('LINNEA', 'LinneaLeaves') + r'''	closemessage
	giveitem ITEM_POTION, 3
	closemessage
''' + move(L, 'walk_down', 'walk_down', 'walk_down', 'walk_right', 'walk_right', 'walk_down') + move(ME, 'delay_16', 'delay_16', 'delay_16', DOWN) + WAIT + '\tplayse SE_EXIT\n\tremoveobject %s\n' % L + r'''	setvar VAR_CORALIA_LAB, 3
	releaseall
	end

@@_EventScript_LinneaWon::
''' + say('LINNEA', 'LinneaWon') + '\treturn\n\n@@_EventScript_LinneaLost::\n' + say('LINNEA', 'LinneaLost') + r'''	return

@@_EventScript_CorvinWon::
''' + say('CORVIN', 'CorvinWon') + '\treturn\n\n@@_EventScript_CorvinLost::\n' + say('CORVIN', 'CorvinLost') + r'''	return

@ Everything the first POKéMON, the rescue on ROUTE 101 and the POKéDEX in LITTLEROOT changed before
@@_EventScript_StartAdventure::
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	setflag FLAG_HIDE_ROUTE_101_ZIGZAGOON
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	clearflag FLAG_HIDE_ROUTE_101_BOY
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setflag FLAG_BIRCH_AIDE_MET
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setflag FLAG_ADVENTURE_STARTED
	setvar VAR_CABLE_CLUB_TUTORIAL_STATE, 1
	setvar VAR_ROUTE101_STATE, 3
	setvar VAR_BIRCH_LAB_STATE, 5
	setvar VAR_OLDALE_TOWN_STATE, 1
	setvar VAR_LITTLEROOT_TOWN_STATE, 4
	setvar VAR_CORALIA_ROUTES, 3
	return

@@_EventScript_Zeder::
	lock
	faceplayer
	goto_if_eq VAR_CORALIA_LAB, 2, @@_EventScript_ZederChoose
''' + say('CEDAR', 'ZederRest') + HEAL_HERE + say('CEDAR', 'ZederSeeYou') + r'''	release
	end

@@_EventScript_ZederChoose::
''' + say('CEDAR', 'TakeYourTime') + '\trelease\n\tend\n\n@@_EventScript_Linnea::\n\tlock\n\tfaceplayer\n' + say('LINNEA', 'LinneaChoose') + '\trelease\n\tend\n\n@@_EventScript_Corvin::\n\tlock\n\tfaceplayer\n' + \
        say('CORVIN', 'CorvinChoose') + r'''	release
	end

@@_EventScript_Aide::
	lock
	faceplayer
	goto_if_ge VAR_CORALIA_STATE, 3, @@_EventScript_AideAlone
	msgbox @@_Text_Aide, MSGBOX_DEFAULT
	release
	end

@@_EventScript_AideAlone::
	msgbox @@_Text_AideAlone, MSGBOX_DEFAULT
	release
	end
''' + ''.join('\n@@_EventScript_%s::\n\tmsgbox @@_Text_%s, MSGBOX_SIGN\n\tend\n' % (n, n) for n in ('Books', 'Machine', 'Map', 'Glass', 'Computer', 'Tubes', 'Globe')) + \
        ''.join(rival_takes(C, 'Corvin', i, 8) + rival_takes(L, 'Linnea', i, 4) for i in range(3))
    write_scripts(LAB, code + movements(), TEXTS)


TEXTS = [
    ('CorvinLate', "You're late. Three minutes.",
     "Ihr seid zu spät. Drei Minuten."),
    ('LinneaLate', "Three minutes are nothing at all, CORVIN! We had to make a wish first!",
     "Drei Minuten sind doch gar nichts, CORVIN! Wir mussten uns erst noch etwas wünschen!"),
    ('CedarMachine', "Wait, wait… Don't fall apart on me now, old thing!",
     "Halt, halt… Fall mir jetzt bloß nicht auseinander, altes Ding!"),
    ('CedarMeasured', "There! The same reading as last night! At three o'clock, it measured dark energy. Right here, above the village!",
     "Da! Derselbe Ausschlag wie heute Nacht! Um drei Uhr hat sie dunkle Energie gemessen. Genau hier, über dem Dorf!"),
    ('LinneaTells', "Last night? {PLAYER} had a nightmare then! About a giant shadow!",
     "Heute Nacht? Da hatte {PLAYER} doch einen Albtraum! Von einem riesigen Schatten!"),
    ('CedarDream', "A shadow? {PLAYER}, is that true?\\pAnd then a light came, you say? And flowers…?",
     "Ein Schatten? {PLAYER}, ist das wahr?\\pUnd dann kam ein Licht, sagst du? Und Blumen…?"),
    ('CedarFlowers', "Flowers, in the middle of the night. That can't be a coincidence.\\pWe have to talk about that in peace some time. Not a word to the newspaper!",
     "Blumen, mitten in der Nacht. Das kann kein Zufall sein.\\pDarüber müssen wir einmal in Ruhe reden. Kein Wort zur Zeitung!"),
    ('Welcome', "Ho, ho! I was the same at your age. Forgive an old man!\\pSo then: welcome to my LAB! I'm CEDAR. All of ETERNIA calls me the POKéMON PROFESSOR.",
     "Ho, ho! So war ich in eurem Alter auch. Verzeiht einem alten Mann!\\pAlso dann: Willkommen in meinem LABOR! Ich heiße ZEDER. In ganz ETERNIA nennt man mich den POKéMON-PROFESSOR."),
    ('CorvinHurry', "Dreams, machines… Can we finally get to the POKéMON, PROF?",
     "Träume, Maschinen… Können wir jetzt endlich zu den POKéMON kommen, PROF?"),
    ('LinneaPatience', "CORVIN! Don't be so impatient!", "CORVIN! Sei doch nicht so ungeduldig!"),
    ('ThreePokemon', "I've brought three POKéMON for you. They all come from ETERNIA, and they're at least as nervous as you are.\\pMay I introduce them?",
     "Ich habe euch drei POKéMON mitgebracht. Sie stammen alle aus ETERNIA und sind mindestens so aufgeregt wie ihr.\\pDarf ich vorstellen?"),
    ('PresentGrass', "On the left, {STR_VAR_1}! A GRASS POKéMON.\\pIt slept in my hat the whole way here.",
     "Links {STR_VAR_1}! Ein PFLANZEN-POKéMON.\\pEs hat die ganze Überfahrt in meinem Hut geschlafen."),
    ('PresentFire', "In the middle, {STR_VAR_1}! A FIRE POKéMON.\\pIt has already burned a hole in my coat.",
     "In der Mitte {STR_VAR_1}! Ein FEUER-POKéMON.\\pEs hat mir schon ein Loch in den Kittel gebrannt."),
    ('PresentWater', "And on the right, {STR_VAR_1}! A WATER POKéMON.\\pIt would have loved to swim here by itself.",
     "Und rechts {STR_VAR_1}! Ein WASSER-POKéMON.\\pEs wäre am liebsten selbst hierher geschwommen."),
    ('LinneaCute', "Oh, they're all so cute!",
     "Oh, sind die alle süß!"),
    ('YouFirst', "{PLAYER}, after a night like that, you may go first. Step up to the table and take your time!",
     "{PLAYER}, nach so einer Nacht darfst du anfangen. Tritt an den Tisch und lass dir Zeit!"),
    ('CorvinFine', "Hmpf. Fine by me. I'll just take the one that beats yours.", "Hmpf. Von mir aus. Dann nehme ich eben das, das deins besiegt."),
    ('DontLeave', "Hold on, {PLAYER}! Your partner is still waiting on the table.", "Nicht so schnell, {PLAYER}! Auf dem Tisch wartet noch dein Partner."),
    ('FromTheFront', "Do come around to the front of the table, please.", "Komm doch bitte nach vorn an den Tisch."),
    ('TakeYourTime', "Take your time. A choice like this is only made once.", "Lass dir Zeit. So eine Wahl trifft man nur einmal."),
    ('ChooseGrass', "This is {STR_VAR_1}, the GRASS POKéMON. It's gentle and never gives up.\\pShall it be your partner?", "Das ist {STR_VAR_1}, das PFLANZEN-POKéMON. Es ist sanft und gibt niemals auf.\\pSoll es dein Partner werden?"),
    ('ChooseFire', "This is {STR_VAR_1}, the FIRE POKéMON. It's brave and has a warm heart.\\pShall it be your partner?", "Das ist {STR_VAR_1}, das FEUER-POKéMON. Es ist mutig und hat ein warmes Herz.\\pSoll es dein Partner werden?"),
    ('ChooseWater', "This is {STR_VAR_1}, the WATER POKéMON. It's cheerful and always curious.\\pShall it be your partner?", "Das ist {STR_VAR_1}, das WASSER-POKéMON. Es ist fröhlich und immer neugierig.\\pSoll es dein Partner werden?"),
    ('Received', "{PLAYER} received {STR_VAR_1} from PROF. CEDAR!", "{PLAYER} erhält {STR_VAR_1} von PROF. ZEDER!"),
    ('CorvinTook', "{STR_VAR_1}. Just as I planned.\\pYou should have learned the type chart, {PLAYER}.", "{STR_VAR_1}. Genau wie geplant.\\pDu hättest die Typentabelle lernen sollen, {PLAYER}."),
    ('LinneaTook', "Then you belong to me! Hello, {STR_VAR_1}!\\pOh, look! It winked at me!", "Dann gehörst du zu mir! Hallo, {STR_VAR_1}!\\pOh, schaut mal! Es hat mir zugezwinkert!"),
    ('Partners', "Splendid! Three TRAINERS, three partners. From today on, you'll grow together.", "Prächtig! Drei TRAINER, drei Partner. Von heute an wachst ihr zusammen."),
    ('LinneaChallenge', "Oh, I can't wait any longer! {PLAYER}, shall we try it out right away?\\pA real battle, just the two of us! But be nice to {STR_VAR_1}, okay?",
     "Oh, ich kann nicht länger warten! {PLAYER}, wollen wir es gleich ausprobieren?\\pEin echter Kampf, nur wir zwei! Aber sei lieb zu {STR_VAR_1}, ja?"),
    ('LinneaDefeat', "Oh! You two were faster!",
     "Oh! Ihr zwei wart schneller!"),
    ('LinneaVictory', "We won? Really?",
     "Wir haben gewonnen? Wirklich?"),
    ('LinneaWon', "That was our very first victory! But you were so close!",
     "Das war unser allererster Sieg! Aber ihr wart ganz nah dran!"),
    ('LinneaLost', "That was great! Your two hearts are already beating in time!",
     "Das war toll! Eure Herzen schlagen ja jetzt schon im gleichen Takt!"),
    ('CedarHeals', "Bravo, both of you! Now let me just get your POKéMON fit again.",
     "Bravo, ihr beiden! Jetzt mache ich eure POKéMON schnell wieder fit."),
    ('CedarHealsAgain', "What a battle! Quickly, let me take care of your POKéMON once more.",
     "Was für ein Kampf! Schnell, ich kümmere mich noch einmal um eure POKéMON."),
    ('CorvinChallenge', "Enough warming up. Now it's my turn.\\p{PLAYER}! Let's see which of us chose better!",
     "Genug aufgewärmt. Jetzt bin ich dran.\\p{PLAYER}! Wir finden jetzt heraus, wer von uns besser gewählt hat!"),
    ('CorvinDefeat', "What? But I had the better type!", "Was? Aber ich hatte doch den besseren Typ!"),
    ('CorvinVictory', "Exactly as I calculated.", "Genau wie berechnet."),
    ('CorvinWon', "See? Preparation is everything.\\pBut… you didn't give up. Not bad.", "Siehst du? Vorbereitung ist alles.\\pAber… du hast nicht aufgegeben. Nicht übel."),
    ('CorvinLost', "So there's more to it than the type chart…\\pEnjoy it. That won't happen a second time.", "Es zählt also mehr als die Typentabelle…\\pGenieß es. Ein zweites Mal passiert mir das nicht."),
    ('LinneaWow', "Wow! That was so exciting! I forgot to breathe!", "Wahnsinn! War das spannend! Ich habe das Atmen vergessen!"),
    ('WhatABattle', "Two battles, one right after the other, and that on the very first day! I haven't seen that in a long time.",
     "Zwei Kämpfe direkt hintereinander, und das gleich am ersten Tag! Das habe ich lange nicht mehr erlebt."),
    ('Pokedex', "Now for my request. ETERNIA is full of POKéMON nobody has ever described.\\pEach of you gets a POKéDEX from me. Help me fill it!",
     "Nun zu meiner Bitte. ETERNIA ist voller POKéMON, die noch niemand beschrieben hat.\\pIhr bekommt alle drei einen POKéDEX von mir. Helft mir, ihn zu füllen!"),
    ('ReceivedPokedex', "{PLAYER} received the POKéDEX!", "{PLAYER} erhält den POKéDEX!"),
    ('ExplainPokedex', "It records every POKéMON you meet. If you catch one, it learns much more.\\pAnd for that you'll need these!", "Er zeichnet jedes POKéMON auf, dem ihr begegnet. Fangt ihr eins, erfährt er noch viel mehr.\\pUnd dafür braucht ihr die hier!"),
    ('GoAndExplore', "The way to the lighthouse is open to you now. LINNEA will show you around there. After that, take the INLAND PATH to MOSSGROVE.\\pAnd keep your eyes open. If you see a strange shadow somewhere, come to me at once!",
     "Der Weg zum Leuchtturm steht euch jetzt offen. LINNEA zeigt dir dort alles. Danach geht es über den INSELPFAD nach MOOSHAIN.\\pUnd haltet die Augen auf. Wenn ihr irgendwo einen seltsamen Schatten seht, kommt sofort zu mir!"),
    ('CorvinLeaves', "I'm going to MOSSGROVE. There's a GYM there.\\pTry to keep up, {PLAYER}.", "Ich gehe nach MOOSHAIN. Dort gibt es eine ARENA.\\pVersuch mitzuhalten, {PLAYER}."),
    ('LinneaLeaves', "He means it nicely. I think.\\pI'm going to the lighthouse, you can see the whole coast from there. Come there first, promise? I want to battle you once more!\\pOh, and take these with you!", "Er meint es nett. Glaube ich.\\pIch gehe zum Leuchtturm, von da sieht man die ganze Küste. Komm zuerst dorthin, versprochen? Ich will noch mal gegen dich kämpfen!\\pAch, und nimm die hier mit!"),
    ('LinneaChoose', "I like all three of them! How are you supposed to choose?", "Ich mag sie alle drei! Wie soll man sich da entscheiden?"),
    ('CorvinChoose', "Grass beats water, water beats fire, fire beats grass. So choose wisely.", "Pflanze schlägt Wasser, Wasser schlägt Feuer, Feuer schlägt Pflanze. Also überleg gut."),
    ('ZederRest', "Back already, {PLAYER}? Let your POKéMON rest for a moment.", "Schon zurück, {PLAYER}? Gönn deinen POKéMON eine kleine Pause."),
    ('ZederSeeYou', "All fit! And {PLAYER}… if you ever have a dream like that again, tell me. I'm always here.",
     "Alle fit! Und {PLAYER}… falls du noch einmal so etwas träumst, sag mir Bescheid. Ich bin immer hier."),
    ('Aide', "The PROFESSOR hasn't slept all night. And why? Because of the anticipation!", "Der PROFESSOR hat die ganze Nacht nicht geschlafen. Und warum? Vor lauter Vorfreude!"),
    ('AideAlone', "PROF. CEDAR is travelling.\\pI look after the LAB here. And after the biscuits.",
     "PROF. ZEDER ist verreist.\\pIch passe hier auf das LABOR auf. Und auf die Kekse."),
    ('Books', "“The Legend of the Tourmaline”, “Light and Shadow”, “1000 Kinds of Moss”…\\pThere's a cedar leaf between the pages.", "“Die Legende vom Turmalin”, “Licht und Schatten”, “1000 Arten von Moos”…\\pZwischen den Seiten steckt ein Zedernzweig."),
    ('Machine', "A machine with a lot of little lamps. It hums softly to itself.", "Eine Maschine mit vielen kleinen Lampen. Sie summt leise vor sich hin."),
    ('Map', "A map of CORALIA ISLE. Somebody has marked the lighthouse with a red cross.\\p“Measured strange light at night!”", "Eine Karte der INSEL CORALIA. Jemand hat den Leuchtturm rot angekreuzt.\\p“Nachts seltsames Licht gemessen!”"),
    ('Glass', "A little forest behind glass. Something is asleep under the leaves.", "Ein kleiner Wald hinter Glas. Unter den Blättern schläft etwas."),
    ('Tubes', "Something bubbles in the glass tubes. The label says: “Moon water. Do not drink!”", "In den Glasröhren blubbert etwas. Auf dem Etikett steht: “Mondwasser. Nicht trinken!”"),
    ('Globe', "A globe. ETERNIA is so small on it that your thumb covers it completely.", "Ein Globus. ETERNIA ist darauf so klein, dass dein Daumen es ganz verdeckt."),
    ('Computer', "“Dear colleague, the shadow has been seen again…”\\pBetter not read any further.", "“Werter Kollege, der Schatten wurde wieder gesehen…”\\pMan sollte lieber nicht weiterlesen."),
]

# ------------------------------------------------------------------ LINNEA at the lighthouse and both rivals in MOSSGROVE

SHOW = '''
@@_EventScript_ShowRivals::
	call CoraliaIsle_Lab_EventScript_SetRivals
	goto_if_lt VAR_CORALIA_LAB, 3, Common_EventScript_NopReturn
	goto_if_unset FLAG_SYS_POKEMON_GET, Common_EventScript_NopReturn
%s	return
'''


def linnea_coast():
    return SHOW % '\tclearflag FLAG_TEMP_HIDE_LINNEA\n' + r'''
@@_EventScript_Linnea::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_LINNEA_BELL, @@_EventScript_LinneaAfter
	goto_if_defeated TRAINER_ISLE_LINNEA, @@_EventScript_LinneaGift
	setspeaker SP_NAME_LINNEA
	msgbox @@_Text_LinneaAsks, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_LinneaLater
	setspeaker SP_NAME_LINNEA
	msgbox @@_Text_LinneaBegins, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_MAY, FALSE
	trainerbattle_no_intro TRAINER_ISLE_LINNEA, @@_Text_LinneaDefeat
	lock
	faceplayer
	setvar VAR_CORALIA_ROUTES, 2
@@_EventScript_LinneaGift::
''' + say('LINNEA', 'LinneaThanks') + r'''	closemessage
	giveitem ITEM_SOOTHE_BELL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_LINNEA_BELL
@@_EventScript_LinneaAfter::
''' + say('LINNEA', 'LinneaAfter') + '\trelease\n\tend\n\n@@_EventScript_LinneaLater::\n' + say('LINNEA', 'LinneaLater') + '\trelease\n\tend\n'


COAST_TEXTS = [
    ('LinneaAsks', "{PLAYER}! Isn't the view beautiful? At night, the light goes all the way to the horizon.\\pMy partner and I have been practising. Do you want to have a battle with us?",
     "{PLAYER}! Ist die Aussicht nicht herrlich? Nachts reicht das Licht bis zum Horizont.\\pMein Partner und ich haben geübt. Habt ihr Lust auf einen Kampf mit uns?"),
    ('LinneaBegins', "Hooray! Let's go, and no hard feelings!", "Juhu! Dann los, und nicht böse sein, ja?"),
    ('LinneaDefeat', "You two really fit together!", "Ihr zwei passt richtig gut zusammen!"),
    ('LinneaLater', "All right! We're staying here and looking at the sea. But don't sneak off to MOSSGROVE without our battle!", "Na gut! Wir bleiben hier und schauen aufs Meer. Aber schleich dich nicht ohne unseren Kampf nach MOOSHAIN!"),
    ('LinneaThanks', "That was fun! My partner is beaming all over its face.\\pHere, this belongs to you now. If a POKéMON wears it, it feels safe with you.\\pThe INLAND PATH starts north of the village. It leads to MOSSGROVE. See you there!",
     "Das hat Spaß gemacht! Mein Partner strahlt über das ganze Gesicht.\\pHier, das gehört jetzt dir. Trägt ein POKéMON es, fühlt es sich bei dir geborgen.\\pNördlich vom Dorf beginnt der INSELPFAD. Er führt nach MOOSHAIN. Wir sehen uns dort!"),
    ('LinneaAfter', "I don't want to become CHAMPION. I want to get to know all the POKéMON of ETERNIA!\\pCORVIN laughs about it. But he's always the first to look into my notebook.",
     "Ich will gar nicht CHAMP werden. Ich möchte alle POKéMON von ETERNIA kennenlernen!\\pCORVIN lacht darüber. Aber er schaut immer als Erster in mein Notizbuch."),
]


GATE = 6    # the rows of the way into the village, from 24 on; the player and the rivals meet in the third one
GL, GC = 'LOCALID_MOSSGROVE_LINNEA', 'LOCALID_MOSSGROVE_CORVIN'
HEAL = HEAL_HERE


def rivals_grove():
    """At the entrance of the village: first LINNEA, then CORVIN, and the team is healed before every battle.
       Who loses against CORVIN only has to face him the next time."""
    rows = ''.join("""
@@_EventScript_RivalsTrigger%(r)d::
	lockall
	setvar VAR_0x8008, %(r)d
	goto @@_EventScript_RivalsStop
	end
""" % dict(r=r) for r in range(GATE))
    walk = ''.join('\n@@_EventScript_RivalsRow%d::\n%s\treturn\n' % (r, move(ME, *['walk_down' if r < 2 else 'walk_up'] * abs(r - 2) + ['walk_right'])) for r in range(GATE))
    return SHOW % """	call_if_not_defeated TRAINER_ISLE_CORVIN_2, @@_EventScript_RivalsAtEntrance
	call_if_defeated TRAINER_ISLE_CORVIN_2, @@_EventScript_CorvinAtArena
""" + """
@@_EventScript_RivalsAtEntrance::
	clearflag FLAG_TEMP_HIDE_CORVIN
	clearflag FLAG_TEMP_HIDE_LINNEA
	return

@@_EventScript_CorvinAtArena::
	clearflag FLAG_TEMP_HIDE_CORVIN_2
	return

@ The whole width of the way: nobody gets past them
""" + rows + """
@@_EventScript_RivalsStop::
	playse SE_PIN
	applymovement %s, Common_Movement_ExclamationMark
	applymovement %s, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_ENCOUNTER_MAY, FALSE
""" % (GL, GC) + ''.join('\tcall_if_eq VAR_0x8008, %d, @@_EventScript_RivalsRow%d\n' % (r, r) for r in range(GATE)) + \
        move(GL, *['walk_left'] * 3) + move(GC, *['walk_left'] * 3) + WAIT + '\tcall_if_not_defeated TRAINER_ISLE_LINNEA_2, @@_EventScript_LinneaFights\n' + \
        move(GL, 'walk_up', DOWN) + move(GC, 'walk_up', 'walk_left') + WAIT + """	goto @@_EventScript_CorvinFights
	end
""" + walk + """
@@_EventScript_LinneaFights::
""" + say('LINNEA', 'LinneaIntro') + say('CORVIN', 'CorvinWaits') + say('LINNEA', 'LinneaHeals') + '\tclosemessage\n' + HEAL + say('LINNEA', 'LinneaReady') + """	closemessage
	trainerbattle_no_intro TRAINER_ISLE_LINNEA_2, @@_Text_LinneaDefeat
	lockall
""" + say('LINNEA', 'LinneaAfter') + """	closemessage
	return

@ In games from the time before the laboratory, the two wait here but do not stop anybody
@@_EventScript_Rivals::
	lockall
	applymovement %s, Common_Movement_FacePlayer
	applymovement %s, Common_Movement_FacePlayer
	waitmovement 0
	call_if_not_defeated TRAINER_ISLE_LINNEA_2, @@_EventScript_LinneaFights
@@_EventScript_CorvinFights::
""" % (GL, GC) + say('CORVIN', 'CorvinHeals') + '\tclosemessage\n' + HEAL + '\tplaybgm MUS_ENCOUNTER_BRENDAN, FALSE\n' + say('CORVIN', 'CorvinIntro') + """	closemessage
	trainerbattle_no_intro TRAINER_ISLE_CORVIN_2, @@_Text_CorvinDefeat
	lockall
""" + say('CORVIN', 'CorvinAfter') + '\tcall_if_unset FLAG_RECEIVED_POKE_VIAL, @@_EventScript_GiveVial\n' + say('LINNEA', 'LinneaTalk') + say('CORVIN', 'CorvinTalk') + say('LINNEA', 'LinneaGoodbye') + '\tclosemessage\n' + HEAL + """	fadescreen FADE_TO_BLACK
	removeobject """ + GL + """
	removeobject """ + GC + """
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_CORVIN
	clearflag FLAG_TEMP_HIDE_CORVIN_2
	addobject LOCALID_MOSSGROVE_CORVIN_2
	call_if_eq VAR_CORALIA_LAB, 3, @@_EventScript_RivalsDone
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

@@_EventScript_RivalsDone::
	setvar VAR_CORALIA_LAB, 4
	return

@ the prize for the victory
@@_EventScript_GiveVial::
	checkitem ITEM_POKE_VIAL
	goto_if_eq VAR_RESULT, TRUE, @@_EventScript_HasVial
""" + say('LINNEA', 'LinneaVial') + """	closemessage
	giveitem ITEM_POKE_VIAL
	closemessage
""" + say('LINNEA', 'LinneaVialHow') + """@@_EventScript_HasVial::
	setflag FLAG_RECEIVED_POKE_VIAL
	return

@ for games in which the two were beaten before they had the prize
@@_EventScript_CorvinGivesVial::
	checkitem ITEM_POKE_VIAL
	goto_if_eq VAR_RESULT, TRUE, @@_EventScript_HasVial
""" + say('CORVIN', 'CorvinVial') + """	closemessage
	giveitem ITEM_POKE_VIAL
	closemessage
	setflag FLAG_RECEIVED_POKE_VIAL
""" + say('CORVIN', 'CorvinTalk') + """	return

@@_EventScript_CorvinArena::
	lock
	faceplayer
""" + '\tcall_if_unset FLAG_RECEIVED_POKE_VIAL, @@_EventScript_CorvinGivesVial\n\tgoto_if_ge VAR_CORALIA_TRIAL, 4, @@_EventScript_CorvinArenaOpen\n' + say('CORVIN', 'CorvinArena') + '\tclosemessage\n\tapplymovement LOCALID_MOSSGROVE_CORVIN_2, Common_Movement_FaceOriginalDirection\n\twaitmovement 0\n\trelease\n\tend\n\n@@_EventScript_CorvinArenaOpen::\n' + say('CORVIN', 'CorvinArenaOpen') + '\trelease\n\tend\n' + movements()


GROVE_TEXTS = [
    ('LinneaIntro', "{PLAYER}! You've made it through the woods! Isn't it lovely here?\\pCORVIN and I made a bet: whoever beats you may choose the ice cream!",
     "{PLAYER}! Du hast es durch den Wald geschafft! Ist es nicht wunderschön hier?\\pCORVIN und ich haben gewettet: Wer dich besiegt, darf das Eis aussuchen!"),
    ('CorvinWaits', "I didn't bet. I only said that I'd win.", "Ich habe nicht gewettet. Ich habe nur gesagt, dass ich gewinne."),
    ('LinneaHeals', "I'll go first! But your POKéMON look tired from the long way. Hold still, I'll take care of them!", "Ich fange an! Aber deine POKéMON sind ja ganz müde von dem langen Weg. Haltet still, ich kümmere mich um sie!"),
    ('LinneaReady', "All fit! Now show us what the two of you have learned!", "Alle fit! Jetzt zeigt mal, was ihr gelernt habt!"),
    ('LinneaDefeat', "Oh! There goes my strawberry ice cream!", "Oh! Da schmilzt mein Erdbeereis dahin!"),
    ('LinneaAfter', "Wow, you've become so strong! CORVIN, it's your turn. Good luck!", "Mensch, seid ihr stark geworden! CORVIN, du bist dran. Viel Glück!"),
    ('CorvinHeals', "Wait. I don't want a win against a tired team.\\pHere, heal your POKéMON first.", "Warte. Einen Sieg gegen ein müdes Team will ich nicht.\\pHier, heil erst deine POKéMON."),
    ('CorvinIntro', "Since the LAB, I've been thinking about every single move, {PLAYER}. This time I'm prepared!", "Seit dem LABOR bin ich jeden einzelnen Zug durchgegangen, {PLAYER}. Diesmal bin ich vorbereitet!"),
    ('CorvinDefeat', "That… wasn't part of my plan.", "Das… war in meinem Plan nicht vorgesehen."),
    ('CorvinAfter', "Hmpf. You're getting better. That annoys me.\\pMy grandfather was the LEADER of the GYM here. One day, my name will be on the sign.\\pI'll go and have a look at it now.",
     "Hmpf. Du wirst besser. Das ärgert mich.\\pMein Großvater hat früher die ARENA hier geleitet. Eines Tages steht mein Name auf dem Schild.\\pIch gehe sie mir jetzt ansehen."),
    ('LinneaVial', "A bet is a bet! And whoever beats us both gets our prize. We found it together, down at the lighthouse!", "Wette ist Wette! Und wer uns beide besiegt, bekommt unseren Preis. Den haben wir zusammen unten am Leuchtturm gefunden!"),
    ('LinneaVialHow', "That's a POKéVIAL! Use it from your BAG, and your whole team is healthy again. Anywhere, and as often as you like!", "Das ist ein POKéVIAL! Benutz es aus deinem BEUTEL, und dein ganzes Team ist wieder fit. Überall und so oft du willst!"),
    ('LinneaTalk', "Now have a good look around MOSSGROVE! You should talk to EVERYBODY here. The people know a lot, and some of them even have presents!", "Schau dich jetzt in Ruhe in MOOSHAIN um! Du solltest hier mit ALLEN Leuten reden. Sie wissen eine Menge, und manche haben sogar Geschenke!"),
    ('CorvinTalk', "Go into the houses, too. Especially into the one in the far SOUTH EAST.\\pSomebody called SILVAN lives there. He knows about POKéMON that are stronger than all the others.", "Geh auch in die Häuser. Vor allem in das ganz unten rechts.\\pDort wohnt ein gewisser SILVAN. Er weiß etwas über POKéMON, die stärker sind als alle anderen."),
    ('CorvinVial', "You again. LINNEA left something for you, and I'm supposed to hand it over: a POKéVIAL. It heals your whole team, as often as you like.", "Du schon wieder. LINNEA hat etwas für dich dagelassen, und ich soll es dir geben: ein POKéVIAL. Es heilt dein ganzes Team, so oft du willst."),
    ('LinneaGoodbye', "Then {PLAYER} gets to choose the ice cream!\\pI'll run back to the lighthouse, I want to see the sunset. But first, let me heal your POKéMON once more!",
     "Dann darf {PLAYER} das Eis aussuchen!\\pIch laufe zurück zum Leuchtturm, ich will den Sonnenuntergang sehen. Aber vorher heile ich noch schnell deine POKéMON!"),
    ('CorvinArenaOpen', "SERICA is back. She once learned everything from my grandfather.\\pI'm not going in until my team is perfect. You go first. Then I'll at least know what to look out for!",
     "SERICA ist zurück. Sie hat damals alles von meinem Großvater gelernt.\\pIch gehe erst hinein, wenn mein Team perfekt ist. Geh du zuerst. Dann weiß ich wenigstens, worauf ich achten muss!"),
    ('CorvinArena', "Closed. Of all days.\\pThen I'll train in the woods until it opens. And you'll still be my first opponent!", "Geschlossen. Ausgerechnet heute.\\pDann trainiere ich eben im Wald, bis sie öffnet. Und du bleibst trotzdem mein erster Gegner!"),
]
