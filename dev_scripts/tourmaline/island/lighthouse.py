"""Tourmaline: the lighthouse of CORALIA ISLE, the first big story after the laboratory. Imported by routes.py, the rooms are
   painted by lighthouse_rooms.py, the mirrors work in src/tourmaline/lighthouse.c.
   VAR_CORALIA_LIGHT  0: LINNEA waits at the door, 1: the door is open, 2: OLE sleeps, there is no power, 3: the generator runs, the gate is open,
                      4: the light has destroyed the veil in front of the last stairs, 5: NYX is beaten, 6: OLE is awake, LINNEA wants to battle, 7: over
   In the cellar, FLAG_TEMP_PUMP and FLAG_TEMP_BOILER say what is already running: whoever leaves starts again.
   Only after the battle against LINNEA on the top floor the INLAND PATH opens (VAR_CORALIA_ROUTES)."""
import lighthouse_rooms as rooms
from mapkit import *
from lab import say, move, movements, WAIT, HEAL_HERE, ME, LEFT, RIGHT, UP, DOWN

HALL_, CELLAR, HOME_, LENSES, LAMP = ('CoraliaIsle_Lighthouse_' + n for n in ('Hall', 'Cellar', 'Home', 'Lenses', 'Lamp'))
NAMES = {HALL_: 'HALL', CELLAR: 'CELLAR', HOME_: 'HOME', LENSES: 'LENSES', LAMP: 'LAMP'}
DOOR = (107, 71)                                         # in the world
MUSIC_IN = 'MUS_TM_LIGHTHOUSE'                           # MUS_TM_LIGHTHOUSE_DAY from 5 on: GetLocationMusic in src/overworld.c
OL, LI, VO, NY = 'LOCALID_LIGHT_OLE', 'LOCALID_LIGHT_LINNEA', 'LOCALID_LIGHT_VOLBEAT', 'LOCALID_LIGHT_NYX'
OL2, LI2, VO2 = 'LOCALID_LAMP_OLE', 'LOCALID_LAMP_LINNEA', 'LOCALID_LAMP_VOLBEAT'
FRAME = '''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, @@_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, @@_OnFrame
	.byte 0
'''
INSIDE = dict(section='MAPSEC_CORALIA_COAST', music=MUSIC_IN)


def metatile(x, y, n, solid):
    return '\tsetmetatile %d, %d, 0x%X, %s\n' % (x, y, n, 'TRUE' if solid else 'FALSE')


def cry(who):
    return '\tplaymoncry SPECIES_%s, CRY_MODE_NORMAL\n' % who


# ------------------------------------------------------------------ outside

COAST_SCRIPT = r'''
@@_EventScript_ShowRivals::
	call CoraliaIsle_Lab_EventScript_SetRivals
	call_if_ge VAR_CORALIA_LIGHT, 7, @@_EventScript_ShowLicht
	goto_if_ne VAR_CORALIA_LIGHT, 0, Common_EventScript_NopReturn
	goto_if_unset FLAG_SYS_POKEMON_GET, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_LINNEA
	return

@@_EventScript_ShowLicht::
	clearflag FLAG_TEMP_HIDE_LICHT
	return

@@_EventScript_Linnea::
	lock
	faceplayer
'''


def coast():
    L = 'LOCALID_COAST_LINNEA'
    return COAST_SCRIPT + say('LINNEA', 'LinneaWaits') + '\tclosemessage\n' + move(L, UP) + WAIT + '\tdelay 20\n' + say('LINNEA', 'LinneaKnocked') + r'''	closemessage
	playse SE_THUNDER
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 5
	special ShakeCamera
	waitstate
''' + cry('VOLBEAT') + '\tapplymovement %s, Common_Movement_ExclamationMark\n\tapplymovement LOCALID_PLAYER, Common_Movement_ExclamationMark\n' % L + WAIT + '\twaitmoncry\n\tapplymovement %s, Common_Movement_FacePlayer\n' % L + WAIT + say('LINNEA', 'LinneaNoise') + '\tclosemessage\n\tplayse SE_DOOR\n' + \
        move(L, 'walk_up') + WAIT + r'''	playse SE_EXIT
	removeobject %s
	setflag FLAG_TEMP_HIDE_LINNEA
	setvar VAR_CORALIA_LIGHT, 1
	releaseall
	end

@@_EventScript_Licht::
	msgbox @@_Text_Licht, MSGBOX_NPC
	end

@@_EventScript_OldMan::
	lock
	faceplayer
	goto_if_ge VAR_CORALIA_LIGHT, 7, @@_EventScript_OldManAfter
	msgbox @@_Text_OldMan, MSGBOX_DEFAULT
	release
	end

@@_EventScript_OldManAfter::
	msgbox @@_Text_OldManAfter, MSGBOX_DEFAULT
	release
	end

@@_EventScript_Painter::
	lock
	faceplayer
	goto_if_ge VAR_CORALIA_LIGHT, 7, @@_EventScript_PainterAfter
	goto_if_eq VAR_CORALIA_LIGHT, 0, @@_EventScript_PainterBefore
	goto_if_ge VAR_CORALIA_LIGHT, 5, @@_EventScript_PainterAfter
@@_EventScript_PainterBefore::
	msgbox @@_Text_Painter, MSGBOX_DEFAULT
	release
	end

@@_EventScript_PainterAfter::
	msgbox @@_Text_PainterAfter, MSGBOX_DEFAULT
	release
	end
''' % L


COAST_TEXTS = [
    ('LinneaWaits', "{PLAYER}! Finally! I actually wanted to have our battle here, with a view of the sea…\\pBut look up there! The light is on. In broad daylight!\\pAnd it's all violet.",
     "{PLAYER}! Endlich! Eigentlich wollte ich hier mit dir kämpfen, mit Blick aufs Meer…\\pAber schau mal nach oben! Das Licht brennt. Am helllichten Tag!\\pUnd es ist ganz violett."),
    ('LinneaKnocked', "I've knocked three times. OLE, the keeper, doesn't answer. And his door is never locked at this time of day.",
     "Ich habe schon dreimal geklopft. OLE, der Wärter, macht nicht auf. Dabei ist seine Tür um diese Zeit nie abgeschlossen."),
    ('LinneaNoise', "Did you hear that? It came from inside!\\pThe lock has sprung open! Come on, let's have a look. Together, okay?",
     "Hast du das gehört? Das kam von drinnen!\\pDas Schloss ist aufgesprungen! Komm, wir sehen nach. Zusammen, ja?"),
    ('Licht', "What a wonderful light! Pure and golden, just as it should be.\\pYou drove the darkness away? Then you're on the right side.\\pRemember our name: TEAM LICHT. One day, there will be no more night at all!",
     "Was für ein wunderschönes Licht! Rein und golden, so wie es sein soll.\\pDu hast die Dunkelheit vertrieben? Dann stehst du auf der richtigen Seite.\\pMerk dir unseren Namen: TEAM LICHT. Eines Tages wird es gar keine Nacht mehr geben!"),
    ('OldManAfter', "The shadow was here again, wasn't it? I felt it.\\pBut look: this morning, a second blossom lay beside mine. He is still watching over us!",
     "Der Schatten war wieder da, nicht wahr? Ich habe es gespürt.\\pAber schau: Heute lag neben meiner Blüte eine zweite. Er wacht noch immer über uns!"),
    ('PainterAfter', "First violet, then golden! I've used up all my paint!\\p…It's the best picture I've ever painted.", "Erst violett, dann golden! Meine ganze Farbe ist alle!\\p…Es ist das schönste Bild, das ich je gemalt habe."),
]

# ------------------------------------------------------------------ the hall: OLE sleeps


def hall():
    G = rooms_data['Gate']
    return FRAME + r'''
@@_OnTransition:
	setflag FLAG_TEMP_HIDE_LINNEA
	call_if_lt VAR_CORALIA_LIGHT, 5, @@_EventScript_LinneaIsHere
	call_if_ge VAR_CORALIA_LIGHT, 5, @@_EventScript_OleIsAwake
	end

@@_EventScript_LinneaIsHere::
	clearflag FLAG_TEMP_HIDE_LINNEA
	return

@@_EventScript_OleIsAwake::
	setobjectmovementtype %s, MOVEMENT_TYPE_LOOK_AROUND
	return

@@_OnLoad:
	call_if_lt VAR_CORALIA_LIGHT, 3, @@_EventScript_CloseGate
	end

@@_EventScript_CloseGate::
''' % OL + ''.join(metatile(x, y, c, True) for x, y, c, o in G) + r'''	return

@@_OnFrame:
	map_script_2 VAR_CORALIA_LIGHT, 0, @@_EventScript_OleSleeps
	map_script_2 VAR_CORALIA_LIGHT, 1, @@_EventScript_OleSleeps
	.2byte 0

@@_EventScript_OleSleeps::
	lockall
''' + move(ME, *['walk_up'] * 5) + WAIT + '\tapplymovement %s, Common_Movement_ExclamationMark\n' % LI + WAIT + move(LI, DOWN) + move(ME, *['walk_left'] * 3 + ['walk_up'] + [LEFT]) + WAIT + say('LINNEA', 'OleSleeps') + '\tclosemessage\n' + move(LI, LEFT) + WAIT + \
        '\tdelay 30\n' + say('OLE', 'OleDreams') + '\tclosemessage\n' + move(LI, DOWN) + move(ME, UP) + WAIT + say('LINNEA', 'LikeYourDream') + '\tclosemessage\n' + cry('VOLBEAT') + move(VO, 'jump_in_place_down', 'jump_in_place_down') + move(ME, LEFT) + WAIT + '\tmsgbox @@_Text_VolbeatWorried, MSGBOX_DEFAULT\n\twaitmoncry\n' + move(ME, UP) + WAIT + \
        say('LINNEA', 'LinneaPlan', 'LinneaStays') + r'''	closemessage
	setvar VAR_CORALIA_LIGHT, 2
	releaseall
	end

@@_EventScript_Linnea::
	lock
	faceplayer
''' + say('LINNEA', 'LinneaHeals') + HEAL_HERE + '\tcall_if_eq VAR_CORALIA_LIGHT, 2, @@_EventScript_HintCellar\n\tcall_if_ge VAR_CORALIA_LIGHT, 3, @@_EventScript_HintUp\n\tclosemessage\n' + move(LI, LEFT) + WAIT + '\trelease\n\tend\n\n@@_EventScript_HintCellar::\n' + say('LINNEA', 'HintCellar') + '\treturn\n\n@@_EventScript_HintUp::\n' + say('LINNEA', 'HintUp') + r'''	return

@@_EventScript_Ole::
	lock
	goto_if_ge VAR_CORALIA_LIGHT, 5, @@_EventScript_OleAwake
	msgbox @@_Text_OleAsleep, MSGBOX_DEFAULT
	release
	end

@@_EventScript_OleAwake::
	faceplayer
	goto_if_set FLAG_RECEIVED_OLE_LENS, @@_EventScript_OleTea
	call CoraliaIsle_Lighthouse_Lamp_EventScript_OleGives
	release
	end

@@_EventScript_OleTea::
''' + say('OLE', 'OleTea') + HEAL_HERE + '\trelease\n\tend\n\n@@_EventScript_Volbeat::\n\tlock\n\tfaceplayer\n' + cry('VOLBEAT') + r'''	goto_if_ge VAR_CORALIA_LIGHT, 5, @@_EventScript_VolbeatHappy
	msgbox @@_Text_VolbeatWorried, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@@_EventScript_VolbeatHappy::
	msgbox @@_Text_VolbeatHappy, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@@_EventScript_Gate::
	lockall
	goto_if_ge VAR_CORALIA_LIGHT, 3, @@_EventScript_GateOpen
	playse SE_PIN
	msgbox @@_Text_GateClosed, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_GateOpen::
	msgbox @@_Text_GateOpen, MSGBOX_DEFAULT
	releaseall
	end
''' + ''.join('\n@@_EventScript_%s::\n\tmsgbox @@_Text_%s, MSGBOX_SIGN\n\tend\n' % (n, n) for n in ('Manual', 'Stove', 'Table', 'Barrels', 'Ship')) + movements()


HALL_TEXTS = [
    ('OleSleeps', "That's OLE! He's breathing quite calmly… but he just won't wake up!", "Das ist OLE! Er atmet ganz ruhig… aber er wacht einfach nicht auf!"),
    ('OleDreams', "…No… the shadow… let go of me…", "…Nein… der Schatten… lass mich los…"),
    ('LikeYourDream', "A shadow? {PLAYER}, that sounds exactly like your nightmare!", "Ein Schatten? {PLAYER}, das klingt genau wie dein Albtraum!"),
    ('VolbeatWorried', "VOLBEAT: Volbee! Volbee!\\pIt flutters around its sleeping friend and points to the stairs again and again.", "VOLBEAT: Volbii! Volbii!\\pEs flattert um seinen schlafenden Freund und zeigt immer wieder zur Treppe."),
    ('LinneaPlan', "I bet it's because of that violet light! Somebody has to go up and put it out.\\pBut the gate in front of the stairs is closed, and without power, it won't open. The generator is down in the cellar.",
     "Bestimmt ist das violette Licht daran schuld! Jemand muss hinauf und es ausmachen.\\pAber das Gitter vor der Treppe ist zu, und ohne Strom geht es nicht auf. Der Generator steht unten im Keller."),
    ('LinneaStays', "I'm staying with OLE. He shouldn't be alone when he dreams so badly.\\pThere's a manual on the wall. And if your POKéMON get tired, come to me!",
     "Ich bleibe bei OLE. Wer so schlecht träumt, soll nicht allein sein.\\pDa an der Wand hängt eine Anleitung. Und wenn deine POKéMON müde werden, komm zu mir!"),
    ('LinneaHeals', "There you are! Show me your team. A little care, and they're fit again!", "Da bist du ja! Zeig mal dein Team. Ein bisschen Pflege, und alle sind wieder fit!"),
    ('HintCellar', "The stairs on the left lead to the cellar. I've heard steps down there. Take care of yourself!", "Die linke Treppe führt in den Keller. Ich habe da unten Schritte gehört. Pass auf dich auf!"),
    ('HintUp', "The gate is open! The violet light comes from the very top. OLE is relying on you. And so am I!", "Das Gitter ist offen! Das violette Licht kommt von ganz oben. OLE verlässt sich auf dich. Und ich auch!"),
    ('OleAsleep', "The keeper of the lighthouse is fast asleep. His forehead is covered in sweat.", "Der Leuchtturmwärter schläft tief und fest. Schweiß steht ihm auf der Stirn."),
    ('OleTea', "Come in, come in! For you, there's always a cup of tea here. Drink it while it's hot!\\pYour POKéMON get some, too.", "Nur herein! Für dich steht hier immer eine Tasse Tee bereit. Trink, solange er heiß ist!\\pDeine POKéMON bekommen auch etwas ab."),
    ('VolbeatHappy', "VOLBEAT: Volbeee!\\pIts tail shines as golden as the lamp up there.", "VOLBEAT: Volbiii!\\pSein Schweif leuchtet so golden wie die Lampe dort oben."),
    ('GateClosed', "A heavy gate. Its electric lock is dead.\\pThere's no power.", "Ein schweres Gitter. Das elektrische Schloss ist tot.\\pEs gibt keinen Strom."),
    ('GateOpen', "The way up is open!", "Der Weg nach oben ist frei!"),
    ('Manual', "“HOW TO START THE MACHINES”\\p“First the PUMP. Without water, everything gets too hot.”\\p“Then the BOILER. Without steam, nothing turns.”\\p“The GENERATOR comes last. And after that, a cup of tea!”",
     "“SO STARTEST DU DIE MASCHINEN”\\p“Zuerst die PUMPE. Ohne Wasser wird alles zu heiß.”\\p“Dann der KESSEL. Ohne Dampf dreht sich nichts.”\\p“Ganz zum Schluss der GENERATOR. Und danach eine Tasse Tee!”"),
    ('Stove', "The fire has almost burned down. A tea kettle is still warm.", "Das Feuer ist fast heruntergebrannt. Eine Teekanne ist noch warm."),
    ('Table', "A half-written letter: “Dear granddaughter, last night the light was so strange…”\\pIt breaks off in the middle of the sentence.", "Ein halb fertiger Brief: “Liebe Enkelin, letzte Nacht war das Licht so seltsam…”\\pMitten im Satz bricht er ab."),
    ('Barrels', "Barrels full of lamp oil. They haven't been needed since there's been electricity.", "Fässer voller Lampenöl. Seit es Strom gibt, braucht sie niemand mehr."),
    ('Ship', "A model of the SEA FOAM I. There's a little sign on it:\\p“She found her way home.”", "Ein Modell der MEERSCHAUM I. Daran hängt ein kleines Schild:\\p“Sie hat nach Hause gefunden.”"),
]

# ------------------------------------------------------------------ the cellar: pump, boiler, generator


def lamp_cell(name, on):
    x, y, n = rooms_data['%s%d' % (name, on)]
    return metatile(x, y, n, True)


def grunt(name, n):
    return '''
@@_EventScript_%(n)s::
	trainerbattle_single TRAINER_ISLE_NIGHT_%(i)d, @@_Text_%(n)sIntro, @@_Text_%(n)sDefeat
	msgbox @@_Text_%(n)sAfter, MSGBOX_AUTOCLOSE
	end
''' % dict(n=name, i=n)


def cellar():
    def machine(name, flag):
        return '''
@@_EventScript_%(n)s::
	lockall
	goto_if_ge VAR_CORALIA_LIGHT, 3, @@_EventScript_%(n)sRuns
	goto_if_set FLAG_TEMP_%(f)s, @@_EventScript_%(n)sRuns
	msgbox @@_Text_%(n)sAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_Leave
	closemessage
	playse SE_SWITCH
	delay 20
''' % dict(n=name, f=flag), '''
@@_EventScript_%(n)sRuns::
	msgbox @@_Text_%(n)sRuns, MSGBOX_DEFAULT
	releaseall
	end
''' % dict(n=name)
    p, b, g = machine('Pump', 'PUMP'), machine('Boiler', 'BOILER'), machine('Generator', 'GENERATOR')
    draw = '\tspecial DrawWholeMapView\n'
    return '''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, @@_OnLoad
	.byte 0

@@_OnLoad:
	call_if_ge VAR_CORALIA_LIGHT, 3, @@_EventScript_AllRuns
	end

@@_EventScript_AllRuns::
''' + ''.join(lamp_cell(n, 1) for n in rooms.BULBS) + '\treturn\n\n@@_EventScript_AllStands::\n' + ''.join(lamp_cell(n, 0) for n in rooms.BULBS) + '\tclearflag FLAG_TEMP_PUMP\n\tclearflag FLAG_TEMP_BOILER\n' + draw + '''	return

@@_EventScript_Leave::
	releaseall
	end
''' + p[0] + '\tsetflag FLAG_TEMP_PUMP\n' + lamp_cell('Pump', 1) + draw + '''	playse SE_PUDDLE
	msgbox @@_Text_PumpStarts, MSGBOX_DEFAULT
	releaseall
	end
''' + p[1] + b[0] + '\tgoto_if_unset FLAG_TEMP_PUMP, @@_EventScript_TooHot\n\tsetflag FLAG_TEMP_BOILER\n' + lamp_cell('Boiler', 1) + draw + '''	playse SE_M_FLAME_WHEEL
	msgbox @@_Text_BoilerStarts, MSGBOX_DEFAULT
	releaseall
	end

@ the wrong order: everything stops
@@_EventScript_TooHot::
	playse SE_M_HAZE
	call @@_EventScript_AllStands
	msgbox @@_Text_TooHot, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_NoSteam::
	playse SE_FAILURE
	call @@_EventScript_AllStands
	msgbox @@_Text_NoSteam, MSGBOX_DEFAULT
	releaseall
	end
''' + b[1] + g[0] + '\tgoto_if_unset FLAG_TEMP_BOILER, @@_EventScript_NoSteam\n' + lamp_cell('Generator', 1) + draw + r'''	playse SE_TRUCK_MOVE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	playse SE_M_THUNDERBOLT
	msgbox @@_Text_GeneratorStarts, MSGBOX_DEFAULT
	closemessage
	playse SE_UNLOCK
	delay 40
	setvar VAR_CORALIA_LIGHT, 3
	msgbox @@_Text_GateRattles, MSGBOX_DEFAULT
	releaseall
	end
''' + g[1] + grunt('Grunt', 1) + r'''
@@_EventScript_Basin::
	lockall
	playmoncry SPECIES_CHINCHOU, CRY_MODE_NORMAL
	msgbox @@_Text_Basin, MSGBOX_DEFAULT
	waitmoncry
	releaseall
	end

@@_EventScript_Crate::
	msgbox @@_Text_Crate, MSGBOX_SIGN
	end
'''


CELLAR_TEXTS = [
    ('PumpAsk', "The PUMP. Its wheel is as big as a dinner plate.\\pTurn it?", "Die PUMPE. Ihr Rad ist so groß wie ein Teller.\\pDaran drehen?"),
    ('PumpStarts', "The PUMP gurgles, coughs… and draws in sea water.\\pThe lamp turns green!", "Die PUMPE gluckst, hustet… und saugt Meerwasser an.\\pDas Lämpchen wird grün!"),
    ('PumpRuns', "The PUMP gurgles contentedly.", "Die PUMPE gluckst zufrieden vor sich hin."),
    ('BoilerAsk', "The BOILER. The coal in it is still glowing.\\pLight the fire?", "Der KESSEL. Die Kohle darin glimmt noch.\\pDas Feuer anfachen?"),
    ('BoilerStarts', "The fire flares up and the pressure rises.\\pThe lamp turns green!", "Das Feuer lodert auf, und der Druck steigt.\\pDas Lämpchen wird grün!"),
    ('BoilerRuns', "The BOILER hisses. It's nice and warm here.", "Der KESSEL zischt. Hier ist es mollig warm."),
    ('TooHot', "Hisssss! Hot steam shoots out of the valve!\\pWithout cooling water, the BOILER switches itself off.", "Zischhh! Heißer Dampf schießt aus dem Ventil!\\pOhne Kühlwasser schaltet sich der KESSEL sofort ab."),
    ('GeneratorAsk', "The GENERATOR. A big red lever is on the wall.\\pPull it?", "Der GENERATOR. An der Wand ist ein großer roter Hebel.\\pUmlegen?"),
    ('NoSteam', "Clack. Nothing happens. The machines all come to a stop.\\pMaybe there was a manual somewhere…", "Klack. Nichts passiert. Alle Maschinen bleiben stehen.\\pGab es da nicht irgendwo eine Anleitung…?"),
    ('GeneratorStarts', "The GENERATOR shakes, rumbles and roars. All the lamps are green!\\pThe lighthouse has power again!", "Der GENERATOR rüttelt, rumpelt und brummt. Alle Lämpchen sind grün!\\pDer Leuchtturm hat wieder Strom!"),
    ('GateRattles', "Up in the hall, a gate rattles open.", "Oben in der Halle rasselt ein Gitter auf."),
    ('GeneratorRuns', "The GENERATOR hums. Better not touch it now!", "Der GENERATOR brummt. Jetzt lieber nichts mehr anfassen!"),
    ('Basin', "Two little lights are glowing deep down in the water.\\pCHINCHOU: Chinchooou!", "Tief unten im Wasser leuchten zwei kleine Lichter.\\pLAMPI: Lampiii!"),
    ('Crate', "“LIGHT BULBS, 1000 WATTS. FRAGILE!”", "“GLÜHBIRNEN, 1000 WATT. ZERBRECHLICH!”"),
    ('GruntIntro', "Hey! Hands off the lever! We turned the power off so that nobody disturbs us.\\pWho we are? TEAM ETERNITY! Remember the name while you're still awake!",
     "He! Finger weg vom Hebel! Wir haben den Strom abgestellt, damit uns keiner stört.\\pWer wir sind? TEAM ETERNITY! Merk dir den Namen, solange du noch wach bist!"),
    ('GruntDefeat', "It's far too bright in here for me!", "Mir ist es hier viel zu hell!"),
    ('GruntAfter', "Do what you want. NYX is up there already. Against her, no lamp in the world is going to help you.", "Mach doch, was du willst. NYX ist längst oben. Gegen sie hilft dir keine Lampe der Welt."),
]

# ------------------------------------------------------------------ OLE's home


def home():
    return '''
@@_MapScripts::
	.byte 0
''' + grunt('Grunt', 2) + r'''
@ the hat from the story at the camp fire
@@_EventScript_Hat::
	lockall
	goto_if_set FLAG_LIGHTHOUSE_GASTLY, @@_EventScript_HatEmpty
	msgbox @@_Text_Hat, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playmoncry SPECIES_GASTLY, CRY_MODE_ENCOUNTER
	msgbox @@_Text_HatMoves, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_GASTLY, 8, ITEM_SPELL_TAG
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	call_if_eq VAR_RESULT, B_OUTCOME_WON, @@_EventScript_GastlyGone
	call_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, @@_EventScript_GastlyGone
	releaseall
	end

@@_EventScript_GastlyGone::
	setflag FLAG_LIGHTHOUSE_GASTLY
	return

@@_EventScript_HatEmpty::
	msgbox @@_Text_HatEmpty, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_Bed::
	lockall
	msgbox @@_Text_Bed, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_NoRest
	closemessage
	fadescreen FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	fadescreen FADE_FROM_BLACK
	msgbox @@_Text_Rested, MSGBOX_DEFAULT
@@_EventScript_NoRest::
	releaseall
	end
''' + ''.join('\n@@_EventScript_%s::\n\tmsgbox @@_Text_%s, MSGBOX_SIGN\n\tend\n' % (n, n) for n in ('LogBook', 'Shelf', 'Kitchen', 'Window'))


HOME_TEXTS = [
    ('Hat', "An old top hat hangs on a hook. A little card is stuck to it: “Found on the beach. Whose is it?”\\p…Did it just move?", "An einem Haken hängt ein alter Zylinder. Daran steckt ein Kärtchen: “Am Strand gefunden. Wem gehört er?”\\p…Hat er sich gerade bewegt?"),
    ('HatMoves', "GASTLY: Gaaastly!\\pIt's finally found its hat, and it's not going to share it!", "NEBULAK: Nebuuu!\\pEs hat endlich seinen Hut gefunden und will ihn mit niemandem teilen!"),
    ('HatEmpty', "The hat hangs on its hook. Without its ghost, it looks a little lonely.", "Der Hut hängt an seinem Haken. Ohne seinen Geist sieht er ein bisschen einsam aus."),
    ('Bed', "OLE's bed is freshly made. He surely won't mind.\\pRest for a while?", "OLES Bett ist frisch bezogen. Er hat bestimmt nichts dagegen.\\pEin Weilchen ausruhen?"),
    ('Rested', "You and your POKéMON have had a good rest!", "Du und deine POKéMON habt euch gut erholt!"),
    ('LogBook', "“LOG BOOK OF THE LIGHTHOUSE”\\p“Monday. Clear view. VOLBEAT has polished the lamp.”\\p“Tuesday. A lady in black asked about the big lens. I sent her away.”\\p“Wednesday. The light was suddenly violet at night. Slept badly.”\\p“Thursday. I'm so tired. If somebody reads this: send light through all the mirrors, then the darkness cannot…”\\pThe rest is only a scribble.",
     "“LOGBUCH DES LEUCHTTURMS”\\p“Montag. Klare Sicht. VOLBEAT hat die Lampe geputzt.”\\p“Dienstag. Eine Dame in Schwarz fragte nach der großen Linse. Habe sie weggeschickt.”\\p“Mittwoch. Nachts war das Licht auf einmal violett. Schlecht geschlafen.”\\p“Donnerstag. Ich bin so müde. Falls das jemand liest: Schick Licht durch die Spiegel, dann kann die Dunkelheit nicht…”\\pDer Rest ist nur noch Gekritzel."),
    ('Shelf', "“1000 Knots for Beginners”, “The Sea and I”, “Lighthouses of ETERNIA”…\\pHalf of the books lie on the floor. Somebody has been searching here.", "“1000 Knoten für Einsteiger”, “Das Meer und ich”, “Leuchttürme in ETERNIA”…\\pDie Hälfte der Bücher liegt auf dem Boden. Hier hat jemand gesucht."),
    ('Kitchen', "One plate, one cup… and a tiny bowl that says “VOLBEAT”.", "Ein Teller, eine Tasse… und ein winziger Napf, auf dem “VOLBEAT” steht."),
    ('Window', "You can see the pier and the roofs of the village from here.", "Von hier aus sieht man den Steg und die Dächer vom Dorf."),
    ('GruntIntro', "Not in the shelf, not under the bed… Where did the old man hide the plans of the lamp?\\pHuh? You're not asleep? Then I'll sing you a lullaby!",
     "Nicht im Regal, nicht unterm Bett… Wo hat der Alte nur die Pläne der Lampe versteckt?\\pHä? Du schläfst ja gar nicht! Dann singe ich dir eben ein Schlaflied!"),
    ('GruntDefeat', "Now I'm the one who's yawning…", "Jetzt muss ich selber gähnen…"),
    ('GruntAfter', "Once it's night forever, nobody will have to get up early any more. What's so bad about that?", "Wenn für immer Nacht ist, muss nie wieder jemand früh aufstehen. Was soll daran schlimm sein?"),
]

# ------------------------------------------------------------------ the lenses: six mirrors and a veil of darkness

# as bits of VAR_TEMP_1, in the order of rooms.MIRRORS; 1: /
START, SOLUTION = 0b011000, 0b100011                     # the third mirror does not matter


def lenses():
    V = rooms_data['Veil']
    s = '''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, @@_OnLoad
	.byte 0

@@_OnTransition:
	setvar VAR_TEMP_1, %d
	call_if_ge VAR_CORALIA_LIGHT, 4, @@_EventScript_Solved
	end

@@_EventScript_Solved::
	setvar VAR_TEMP_1, %d
	return

@@_OnLoad:
	call_if_lt VAR_CORALIA_LIGHT, 4, @@_EventScript_HangVeil
	special Tourmaline_DrawBeam
	end

@@_EventScript_HangVeil::
''' % (START, SOLUTION) + ''.join(metatile(x, y, c, True) for x, y, c, o in V) + '\treturn\n'
    for i in range(len(rooms.MIRRORS)):
        s += '\n@@_EventScript_Mirror%d::\n\tlockall\n\tsetvar VAR_0x8004, %d\n\tgoto @@_EventScript_Turn\n\tend\n' % (i, i)
    return s + r'''
@@_EventScript_Turn::
	goto_if_ge VAR_CORALIA_LIGHT, 4, @@_EventScript_Finished
	goto_if_not_defeated TRAINER_ISLE_NIGHT_3, @@_EventScript_HandsOff
	playse SE_CLICK
	special Tourmaline_TurnMirror
	specialvar VAR_RESULT, Tourmaline_DrawBeam
	special DrawWholeMapView
	goto_if_eq VAR_RESULT, TRUE, @@_EventScript_VeilBurns
	releaseall
	end

@@_EventScript_Finished::
	msgbox @@_Text_MirrorsDone, MSGBOX_DEFAULT
	releaseall
	end

@ the third one of them does not let anybody touch the mirrors
@@_EventScript_HandsOff::
	applymovement LOCALID_LIGHT_GRUNT, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox @@_Text_HandsOff, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_NIGHT_3, @@_Text_GruntDefeat
	releaseall
	end

@@_EventScript_VeilBurns::
	delay 30
	playse SE_M_MORNING_SUN
	delay 40
	playse SE_ICE_BREAK
''' + ''.join(metatile(x, y, o, False) for x, y, c, o in V) + r'''	special DrawWholeMapView
	setvar VAR_CORALIA_LIGHT, 4
	msgbox @@_Text_VeilBurns, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_Veil::
	lockall
	goto_if_ge VAR_CORALIA_LIGHT, 4, @@_EventScript_VeilGone
	msgbox @@_Text_Veil, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_VeilGone::
	msgbox @@_Text_VeilGone, MSGBOX_DEFAULT
	releaseall
	end
''' + grunt('Grunt', 3) + ''.join('\n@@_EventScript_%s::\n\tmsgbox @@_Text_%s, MSGBOX_SIGN\n\tend\n' % (n, n) for n in ('Source', 'Wheels', 'Lens', 'Tools'))


LENSES_TEXTS = [
    ('MirrorsDone', "The light runs straight from mirror to mirror. Better leave them like this!", "Das Licht läuft schnurgerade von Spiegel zu Spiegel. So sollen sie bleiben!"),
    ('HandsOff', "Stop! Hands off the mirrors!", "Halt! Finger weg von den Spiegeln!"),
    ('VeilBurns', "The light hits the darkness!\\pIt hisses, it writhes… and scatters like ash in the wind.\\pThe stairs to the lamp are free!", "Das Licht trifft auf die Dunkelheit!\\pSie zischt, sie windet sich… und zerstiebt wie Asche im Wind.\\pDie Treppe zur Lampe ist frei!"),
    ('Veil', "The stairs are filled with living darkness. Two red eyes glow in it.\\pYour hand turns ice cold. Nobody can get through here… as long as it's dark.", "Lebendige Dunkelheit füllt die Treppe. Zwei rote Augen glimmen darin.\\pDeine Hand wird eiskalt. Hier kommt niemand durch… solange es dunkel ist."),
    ('VeilGone', "Not a trace of the darkness is left.", "Von der Dunkelheit ist keine Spur mehr übrig."),
    ('Source', "Sunlight falls in through a lens. It becomes a beam as straight as an arrow.\\pThe mirrors in the room can be turned.", "Durch eine Linse fällt Sonnenlicht. Es wird zu einem pfeilgeraden Strahl.\\pDie Spiegel im Raum lassen sich drehen."),
    ('Wheels', "The clockwork that turns the lamp. It ticks very quietly, like a sleeping heart.", "Das Uhrwerk, das die Lampe dreht. Es tickt ganz leise, wie ein schlafendes Herz."),
    ('Lens', "A spare lens. Your face looks huge in it!", "Eine Ersatzlinse. Dein Gesicht sieht darin riesig aus!"),
    ('Tools', "Polish, cloths and a feather duster. Everything is neatly in its place.", "Politur, Tücher und ein Staubwedel. Alles liegt ordentlich an seinem Platz."),
    ('GruntIntro', "Stop! I spent an hour getting these mirrors out of line. An hour!\\pNo ray of light gets to NYX as long as I'm standing here!", "Halt! Ich habe eine Stunde gebraucht, um die Spiegel zu verstellen. Eine Stunde!\\pSolange ich hier stehe, kommt kein Lichtstrahl zu NYX!"),
    ('GruntDefeat', "An hour of work, for nothing…", "Eine Stunde Arbeit, für nichts…"),
    ('GruntAfter', "A tip? From me? Forget it!\\p…All right: every mirror only knows two positions. And the dark on the stairs hates light.", "Ein Tipp? Von mir? Vergiss es!\\p…Na schön: Jeder Spiegel kennt nur zwei Stellungen. Und die Dunkelheit auf der Treppe hasst Licht."),
]

# ------------------------------------------------------------------ the lamp: NYX, the shadow, LINNEA


def lamp():
    """The player stands at (6, 9) in all scenes, whoever comes up appears at (3, 9)"""
    return '''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, @@_OnFrame
	.byte 0

@@_OnTransition:
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_NYX
	setflag FLAG_TEMP_HIDE_OLE
	setflag FLAG_TEMP_HIDE_SHARD
	call_if_lt VAR_CORALIA_LIGHT, 5, @@_EventScript_Night
	call_if_ge VAR_CORALIA_LIGHT, 5, @@_EventScript_Day
	call_if_eq VAR_CORALIA_LIGHT, 6, @@_EventScript_LinneaIsUp
	call_if_ge VAR_CORALIA_LIGHT, 7, @@_EventScript_LinneaIsBack
	end

@@_EventScript_Night::
	clearflag FLAG_TEMP_HIDE_NYX
	return

@@_EventScript_Day::
	setmaplayoutindex LAYOUT_TM_LIGHT_LAMP_DAY
	goto_if_set FLAG_ITEM_LIGHTHOUSE_DUSK_STONE, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_SHARD
	return

@ first she goes to MOSSGROVE, later she comes back
@@_EventScript_LinneaIsBack::
	goto_if_lt VAR_CORALIA_LAB, 4, Common_EventScript_NopReturn
@@_EventScript_LinneaIsUp::
	clearflag FLAG_TEMP_HIDE_LINNEA
	setobjectxyperm %(li)s, 10, 9
	return

@@_OnFrame:
	map_script_2 VAR_CORALIA_LIGHT, 4, @@_EventScript_Nyx
	map_script_2 VAR_CORALIA_LIGHT, 5, @@_EventScript_Morning
	.2byte 0

@@_EventScript_Nyx::
	lockall
	delay 30
''' % dict(li=LI2) + move(ME, *['walk_right'] * 3) + WAIT + '\tdelay 30\n\tmsgbox @@_Text_NyxBack, MSGBOX_DEFAULT\n' + say('NYX', 'NyxSees') + '\tclosemessage\n\tapplymovement %s, Common_Movement_ExclamationMark\n' % NY + WAIT + move(NY, 'delay_16', LEFT) + WAIT + \
        say('NYX', 'NyxChild', 'NyxIntroduces') + r'''	closemessage
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	trainerbattle_no_intro TRAINER_ISLE_NYX, @@_Text_NyxDefeat
	lockall
''' + say('NYX', 'NyxAfter') + '\tclosemessage\n\tplayse SE_ICE_BREAK\n' + move(NY, UP) + WAIT + r'''	msgbox @@_Text_CrystalCracks, MSGBOX_DEFAULT
	closemessage
	savebgm MUS_DUMMY
	fadedefaultbgm
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	playmoncry SPECIES_ETERNATUS, CRY_MODE_ROAR_1
	fadescreen FADE_TO_BLACK
	delay 60
	msgbox @@_Text_Shadow, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	delay 30
	fadescreen FADE_FROM_BLACK
''' + move(NY, LEFT) + WAIT + say('NYX', 'NyxLeaves') + r'''	closemessage
	playse SE_M_FAINT_ATTACK
	fadescreen FADE_TO_WHITE
	removeobject %s
	setvar VAR_CORALIA_LIGHT, 5
	playse SE_M_MORNING_SUN
	delay 60
	warpsilent %s, 6, 9
	waitstate
	releaseall
	end

@@_EventScript_Morning::
	lockall
	delay 30
''' % (NY, IDS[LAMP]) + move(ME, UP) + WAIT + '\tmsgbox @@_Text_LightIsBack, MSGBOX_DEFAULT\n\tclosemessage\n\tplayse SE_EXIT\n\tdelay 30\n' + move(ME, LEFT) + WAIT + \
        '\tclearflag FLAG_TEMP_HIDE_LINNEA\n\taddobject %s\n' % LI2 + move(LI2, 'walk_fast_right', 'walk_fast_right') + WAIT + '\tclearflag FLAG_TEMP_HIDE_OLE\n\taddobject %s\n' % OL2 + move(OL2, 'walk_right', 'walk_down', 'walk_right', RIGHT) + WAIT + '\taddobject %s\n' % VO2 + move(VO2, 'walk_right') + WAIT + \
        say('LINNEA', 'LinneaUp') + say('OLE', 'OleThanks', 'OleDream') + '\tapplymovement %s, Common_Movement_ExclamationMark\n' % LI2 + WAIT + say('LINNEA', 'LinneaSame') + \
        '\tcall_if_unset FLAG_RECEIVED_OLE_LENS, @@_EventScript_OleGives\n' + say('OLE', 'OleLeaves') + '\tclosemessage\n' + \
        move(VO2, 'walk_left') + WAIT + '\tremoveobject %s\n' % VO2 + move(OL2, 'walk_left', 'walk_up', 'walk_left') + WAIT + '\tplayse SE_EXIT\n\tremoveobject %s\n\tsetflag FLAG_TEMP_HIDE_OLE\n' % OL2 + r'''	setvar VAR_CORALIA_LIGHT, 6
	call_if_unset FLAG_RECEIVED_POKE_VIAL, @@_EventScript_FindsVial
	goto @@_EventScript_LinneaBattle
	end

@@_EventScript_FindsVial::
	closemessage
''' + move(LI2, 'walk_in_place_faster_down', 'delay_16', 'emote_question_mark', 'delay_16', RIGHT) + WAIT + say('LINNEA', 'LinneaFinds') + r'''	return

@@_EventScript_OleGives::
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_OleGives, MSGBOX_DEFAULT
	giveitem ITEM_WIDE_LENS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_OLE_LENS
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_OleLens, MSGBOX_DEFAULT
	return

@@_EventScript_Linnea::
	lock
	faceplayer
@@_EventScript_LinneaBattle::
	goto_if_defeated TRAINER_ISLE_LINNEA, @@_EventScript_LinneaGift
''' + say('LINNEA', 'LinneaAsks') + HEAL_HERE + say('LINNEA', 'LinneaBegins') + r'''	closemessage
	playbgm MUS_ENCOUNTER_MAY, FALSE
	trainerbattle_no_intro TRAINER_ISLE_LINNEA, @@_Text_LinneaDefeat
	lock
@@_EventScript_LinneaGift::
	setvar VAR_CORALIA_ROUTES, 2
	setvar VAR_CORALIA_LIGHT, 7
	goto_if_set FLAG_RECEIVED_LINNEA_BELL, @@_EventScript_LinneaAfter
''' + say('LINNEA', 'LinneaThanks') + r'''	closemessage
	giveitem ITEM_SOOTHE_BELL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_LINNEA_BELL
''' + say('LINNEA', 'LinneaGoOn') + '\treleaseall\n\tend\n\n@@_EventScript_LinneaAfter::\n' + say('LINNEA', 'LinneaAfter') + r'''	releaseall
	end

@@_EventScript_Lamp::
	lockall
	goto_if_ge VAR_CORALIA_LIGHT, 5, @@_EventScript_LampDay
	msgbox @@_Text_LampNight, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_LampDay::
	msgbox @@_Text_LampDay, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_View::
	msgbox @@_Text_View, MSGBOX_SIGN
	end

@@_EventScript_Tools::
	msgbox @@_Text_Tools, MSGBOX_SIGN
	end
''' + movements()


LAMP_TEXTS = [
    ('NyxBack', "A woman in black stands in front of the lamp. She doesn't turn around.", "Vor der Lampe steht eine Frau in Schwarz. Sie dreht sich nicht um."),
    ('NyxSees', "Do you see it, too? How quiet everything gets when the right light is burning.\\pNo morning, no farewell. Just one night that never ends.", "Siehst du es auch? Wie still alles wird, wenn das richtige Licht brennt.\\pKein Morgen, kein Abschied. Nur eine Nacht, die nie zu Ende geht."),
    ('NyxChild', "…A child? And wide awake? The light should have put you to sleep long ago.\\pThen you've already seen it. The shadow. And it let you go again…\\pInteresting.",
     "…Ein Kind? Und hellwach? Das Licht hätte dich längst einschläfern müssen.\\pDann hast du ihn schon gesehen. Den Schatten. Und er hat dich wieder gehen lassen…\\pInteressant."),
    ('NyxIntroduces', "I'm NYX of TEAM ETERNITY. This crystal is only a splinter of something far greater. Soon, the whole isle will dream of it.\\pYou're not going to disturb this night. Close your eyes!",
     "Ich bin NYX von TEAM ETERNITY. Dieser Kristall ist nur ein Splitter von etwas viel Größerem. Bald träumt die ganze Insel davon.\\pDu wirst diese Nacht nicht stören. Schließ die Augen!"),
    ('NyxDefeat', "My night… is getting cracks?", "Meine Nacht… bekommt Risse?"),
    ('NyxAfter', "You fight like somebody who has something to lose. I understand that better than you think.", "Du kämpfst wie jemand, der etwas zu verlieren hat. Das verstehe ich besser, als du denkst."),
    ('CrystalCracks', "Crack!\\pA jagged tear runs through the crystal in the lamp!", "Knack!\\pEin gezackter Riss läuft durch den Kristall in der Lampe!"),
    ('Shadow', "For a heartbeat, a gigantic shadow swallows the whole sea.\\pThen, out of nowhere, there's the scent of flowers…", "Für einen Herzschlag verschluckt ein gigantischer Schatten das ganze Meer.\\pDann liegt auf einmal der Duft von Blumen in der Luft…"),
    ('NyxLeaves', "It's awake. AEON was right. It doesn't need our little light any more.\\pEnjoy the morning, {PLAYER}. As long as there still is one.", "Er ist erwacht. AEON hatte recht. Unser kleines Licht braucht er gar nicht mehr.\\pGenieß den Morgen, {PLAYER}. Solange es noch einen gibt."),
    ('LightIsBack', "The light is golden again! The sea sparkles as far as the horizon.\\pA white blossom lies in front of the lamp.", "Das Licht ist wieder golden! Das Meer glitzert bis zum Horizont.\\pVor der Lampe liegt eine weiße Blüte."),
    ('LinneaUp', "{PLAYER}! You did it! OLE is awake!", "{PLAYER}! Du hast es geschafft! OLE ist aufgewacht!"),
    ('OleThanks', "Thirty years I've been looking after this light. And then I oversleep the very day it needs me!\\pThank you, {PLAYER}. From me and from everybody out there at sea.", "Dreißig Jahre hüte ich dieses Licht. Und dann verschlafe ich ausgerechnet den Tag, an dem es mich braucht!\\pDanke, {PLAYER}. Von mir und von allen da draußen auf See."),
    ('OleDream', "I had such a strange dream. A shadow, as big as the sky. It wouldn't let go of me.\\pThen a king came on a white steed. And wherever he rode, the snow turned into flowers.", "Ich habe so seltsam geträumt. Ein Schatten, so groß wie der Himmel. Er ließ mich nicht los.\\pDann kam ein König auf einem weißen Ross. Und wo er ritt, wurden aus Schnee lauter Blumen."),
    ('LinneaSame', "But… that's {PLAYER}'s dream! Exactly the same one!\\pWe have to tell PROF. CEDAR about this!", "Aber… das ist ja der Traum von {PLAYER}! Ganz genau derselbe!\\pDas müssen wir PROF. ZEDER erzählen!"),
    ('OleGives', "Here, this is for you. I ground it myself, from the glass of the very first lamp.", "Hier, das ist für dich. Ich habe sie selbst geschliffen, aus dem Glas der allerersten Lampe."),
    ('OleLens', "If a POKéMON looks through it, its moves hit their target more often.", "Wenn ein POKéMON hindurchsieht, treffen seine Attacken öfter ihr Ziel."),
    ('OleLeaves', "Come down when you're ready, I'm putting the kettle on. VOLBEAT, my friend, let's go!", "Kommt runter, wenn ihr so weit seid. Ich setze Tee auf. VOLBEAT, alter Freund, gehen wir!"),
    ('LinneaFinds', "Oh? There's a little bottle lying here. It's glowing!\\pI'll show it to CORVIN. He knows about things like that. Or at least he pretends to!", "Nanu? Da liegt ein kleines Fläschchen. Das leuchtet ja!\\pIch zeige es CORVIN. Der kennt sich mit so was aus. Oder er tut zumindest so!"),
    ('LinneaAsks', "And now look at this view! That's what I wanted to show you the whole time.\\pI only sat there while you did everything. Next time, I want to be able to help you!\\pSo battle me, {PLAYER}! But first, let me heal your team.",
     "Und jetzt schau dir diese Aussicht an! Die wollte ich dir die ganze Zeit zeigen.\\pIch saß nur da, während du alles allein gemacht hast. Das nächste Mal will ich dir helfen können!\\pAlso kämpf mit mir, {PLAYER}! Aber erst heile ich dein Team."),
    ('LinneaBegins', "Hooray! Let's go, and no hard feelings!", "Juhu! Dann los, und nicht böse sein, ja?"),
    ('LinneaDefeat', "You two really fit together!", "Ihr zwei passt richtig gut zusammen!"),
    ('LinneaThanks', "That was fun! My partner is beaming all over its face.\\pHere, this belongs to you now. If a POKéMON wears it, it feels safe with you.", "Das hat Spaß gemacht! Mein Partner strahlt über das ganze Gesicht.\\pHier, das gehört jetzt dir. Trägt ein POKéMON es, fühlt es sich bei dir geborgen."),
    ('LinneaGoOn', "The INLAND PATH starts north of the village. It leads to MOSSGROVE, CORVIN is surely waiting there already.\\pI'll enjoy the view for a little longer. See you there!", "Nördlich vom Dorf beginnt der INSELPFAD. Er führt nach MOOSHAIN, CORVIN wartet dort bestimmt schon.\\pIch genieße noch ein bisschen die Aussicht. Wir sehen uns dort!"),
    ('LinneaAfter', "I don't want to become CHAMPION. I want to get to know all the POKéMON of ETERNIA!\\pBut if somebody wants to take the morning away from them… then I'll fight, too.",
     "Ich will gar nicht CHAMP werden. Ich möchte alle POKéMON von ETERNIA kennenlernen!\\pAber wenn ihnen jemand den Morgen wegnehmen will… dann kämpfe ich auch."),
    ('LampNight', "A black crystal is stuck in the lamp. The longer you look into the violet light, the heavier your eyelids get…", "In der Lampe steckt ein schwarzer Kristall. Je länger du in das violette Licht schaust, desto schwerer werden deine Augen…"),
    ('LampDay', "The lamp shines warm and golden. It shows every sailor the way home.", "Die Lampe leuchtet warm und golden. Sie zeigt jedem Seemann den Weg nach Hause."),
    ('View', "You can see the whole isle from up here: the village, the pier, the woods…\\pAnd behind it all, the endless sea.", "Von hier oben siehst du die ganze Insel: das Dorf, den Steg, die Wälder…\\pUnd dahinter das endlose Meer."),
    ('Tools', "OLE's tools. A photo is stuck to the box: a young man with a tiny VOLBEAT on his shoulder.", "OLES Werkzeug. An der Kiste klebt ein Foto: ein junger Mann mit einem winzigen VOLBEAT auf der Schulter."),
]

rooms_data = None


def write(R):
    global rooms_data
    rooms_data = json.load(open('dev_scripts/tourmaline/island/lighthouse.json'))
    dl, ur, ul, h = rooms.UP_L, rooms.UP_R, rooms.UP_L, rooms.HATCH
    volbeat = lambda x, y, m, who, **k: R.mon('VOLBEAT', x, y, m, '@Volbeat', local=who, **k)
    # warps of the hall: 0 outside, 1 cellar, 2 up; everywhere else 0: down, 1: up
    write_map(HALL_, 'LAYOUT_TM_LIGHT_HALL', [warp(8, 13, R.COAST, 0), warp(*dl, CELLAR, 0), warp(*ur, HOME_, 0)], [
        obj('OLD_MAN', 4, 6, 'FACE_DOWN', '@Ole', local=OL), obj('LINNEA', 5, 6, 'FACE_LEFT', '@Linnea', 'FLAG_TEMP_HIDE_LINNEA', LI), volbeat(4, 7, 'FACE_UP', VO)], [
        sign(*ur, '@Gate')] + R.many([(7, 2), (8, 2), (9, 2)], '@Manual') + R.many([(2, 6), (3, 6)], '@Stove') + R.many([(6, 7), (7, 7)], '@Table') + R.many([(13, 6), (14, 6)], '@Barrels') + R.many([(11, 11), (12, 11)], '@Ship'), **INSIDE)
    write_scripts(HALL_, hall(), HALL_TEXTS)
    write_map(CELLAR, 'LAYOUT_TM_LIGHT_CELLAR', [warp(15, 2, HALL_, 1)], [
        R.fighter('ETERNITY_GRUNT_M', 6, 4, 'FACE_LEFT', '@Grunt', 3), ball(8, 4, 'ITEM_SUPER_POTION', 'FLAG_ITEM_LIGHTHOUSE_SUPER_POTION'), ball(1, 7, 'ITEM_LURE_BALL', 'FLAG_ITEM_LIGHTHOUSE_LURE_BALL')], [
        sign(4, 2, '@Generator')] + R.many([(1, 3), (2, 3), (3, 3)], '@Generator') + R.many([(15, 9), (16, 9), (16, 8)], '@Pump') + R.many([(1, 9), (2, 9), (1, 10), (2, 10)], '@Boiler') +
        R.many([(x, y) for x in range(8, 13) for y in (8, 9, 10)], '@Basin') + R.many([(13, 7), (11, 6), (10, 6), (11, 4), (15, 5), (16, 5)], '@Crate'), **INSIDE)
    write_scripts(CELLAR, cellar(), CELLAR_TEXTS)
    write_map(HOME_, 'LAYOUT_TM_LIGHT_HOME', [warp(*ur, HALL_, 2), warp(*ul, LENSES, 0)], [
        R.fighter('ETERNITY_GRUNT_F', 4, 7, 'FACE_UP', '@Grunt', 3), ball(13, 9, 'ITEM_REVIVE', 'FLAG_ITEM_LIGHTHOUSE_REVIVE')], [
        ] + R.many([(7, 2), (6, 2)], '@Hat') + R.many([(x, y) for x in (1, 2, 3) for y in (7, 8)], '@Bed') + R.many([(7, 9), (8, 9), (9, 9)], '@LogBook') + R.many([(13, 6), (14, 6), (15, 6)], '@Shelf') +
        R.many([(12, 10), (13, 10), (14, 10)], '@Kitchen') + R.many([(9, 2)], '@Window'), **INSIDE)
    write_scripts(HOME_, home(), HOME_TEXTS)
    g = R.fighter('ETERNITY_GRUNT_M', 7, 4, 'FACE_LEFT', '@Grunt', 3)
    g['local_id'] = 'LOCALID_LIGHT_GRUNT'
    write_map(LENSES, 'LAYOUT_TM_LIGHT_LENSES', [warp(*ul, HOME_, 1), warp(*ur, LAMP, 0)], [g, ball(2, 10, 'ITEM_ETHER', 'FLAG_ITEM_LIGHTHOUSE_ETHER')], [
        sign(*ur, '@Veil'), sign(*rooms.SOURCE, '@Source')] + [sign(x, y, '@Mirror%d' % i) for i, (x, y) in enumerate(rooms.MIRRORS)] + R.many([(7, 2), (8, 2), (9, 2)], '@Wheels') + R.many([(7, 8), (11, 8)], '@Lens') + R.many([(13, 7), (13, 8)], '@Tools'), **INSIDE)
    write_scripts(LENSES, lenses(), LENSES_TEXTS)
    write_map(LAMP, 'LAYOUT_TM_LIGHT_LAMP', [warp(*h, LENSES, 1)], [
        obj('ETERNITY_GRUNT_F', 8, 9, 'FACE_UP', '0x0', 'FLAG_TEMP_HIDE_NYX', NY), obj('LINNEA', 3, 9, 'FACE_LEFT', '@Linnea', 'FLAG_TEMP_HIDE_LINNEA', LI2), obj('OLD_MAN', 3, 9, 'FACE_RIGHT', '0x0', 'FLAG_TEMP_HIDE_OLE', OL2),
        volbeat(3, 9, 'FACE_RIGHT', VO2, flag='FLAG_TEMP_HIDE_OLE') | dict(script='0x0'), dict(ball(8, 8, 'ITEM_DUSK_STONE', 'FLAG_TEMP_HIDE_SHARD'), script='@Shard')],
        R.many([(x, y) for x in (7, 8, 9) for y in (6, 7)], '@Lamp') + R.many([(7, 2), (8, 2), (9, 2)], '@View') + R.many([(13, 8), (14, 8)], '@Tools'), **INSIDE)
    write_scripts(LAMP, lamp() + r'''
@ what is left of the crystal
@@_EventScript_Shard::
	giveitem ITEM_DUSK_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_LIGHTHOUSE_DUSK_STONE
	setflag FLAG_TEMP_HIDE_SHARD
	removeobject VAR_LAST_TALKED
	releaseall
	end
''', LAMP_TEXTS)
