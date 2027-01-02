"""Tourmaline: the lighthouse of CORALIA ISLE, the big story after the first GYM. Imported by routes.py, the rooms are painted by
   lighthouse_rooms.py, the mirrors and the signal lamps work in src/tourmaline/lighthouse.c. What comes after it is in finale.py.
   VAR_CORALIA_TOWER  0: before the SILK BADGE, 1: LINNEA waits outside the GYM, 2: she waits at the closed lighthouse, 3: she is beaten, the door is open,
                      4: the player knows the hall, 5: the generator runs, 6: the flags are up, 7: light falls on the shutter, 8: the signal has been answered,
                      9: SOLARA and HELIO are beaten, 10: LINNEA has run to the cellar with the key, 11 and more: OLE is free, see finale.py
   Ground floor: tea for the team and the closed cellar. 1: machines, 2: spilled oil, 3: flags, 4: mirrors, 5: signal lamps, 6: the roof"""
import lighthouse_rooms as rooms
import make_world as mw
from mapkit import *
import stories
import voyage
import dream
from lab import say, move, movements, WAIT, HEAL_HERE, ME, LEFT, RIGHT, UP, DOWN

NAMES = {'CoraliaIsle_Lighthouse_' + n: n.upper() for n in ('Hall', 'Cellar', 'Engine', 'Oil', 'Home', 'Lenses', 'Signal', 'Lamp')}
HALL_, CELLAR, ENGINE, OIL, HOME_, LENSES, SIGNAL, LAMP = NAMES
DOOR = (107, 71)                                         # in the world
MUSIC_IN = 'MUS_TM_LIGHTHOUSE'                           # MUS_TM_LIGHTHOUSE_DAY from 9 on: GetLocationMusic in src/overworld.c
T = 'VAR_CORALIA_TOWER'
OL, LI, VO = 'LOCALID_LIGHT_OLE', 'LOCALID_LIGHT_LINNEA', 'LOCALID_LIGHT_VOLBEAT'
SO, HE, LI2 = 'LOCALID_LAMP_SOLARA', 'LOCALID_LAMP_HELIO', 'LOCALID_LAMP_LINNEA'
OL3, LI3 = 'LOCALID_CELLAR_OLE', 'LOCALID_CELLAR_LINNEA'
INSIDE = dict(section='MAPSEC_CORALIA_COAST', music=MUSIC_IN)
DRAW = '\tspecial DrawWholeMapView\n'
SHAKE = """	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 5
	special ShakeCamera
	waitstate
"""


def metatile(x, y, n, solid):
    return '\tsetmetatile %d, %d, 0x%X, %s\n' % (x, y, n, 'TRUE' if solid else 'FALSE')


def shut(name):
    return ''.join(metatile(x, y, c, True) for x, y, c, o in rooms_data[name])


def opened(name):
    return ''.join(metatile(x, y, o, False) for x, y, c, o in rooms_data[name])


def cry(who):
    return '\tplaymoncry SPECIES_%s, CRY_MODE_NORMAL\n' % who


def grunt(name, n):
    return '''
@@_EventScript_%(n)s::
	trainerbattle_single TRAINER_ISLE_LICHT_%(i)d, @@_Text_%(n)sIntro, @@_Text_%(n)sDefeat
	msgbox @@_Text_%(n)sAfter, MSGBOX_AUTOCLOSE
	end
''' % dict(n=name, i=n)


def read(*names):
    return ''.join('\n@@_EventScript_%s::\n\tmsgbox @@_Text_%s, MSGBOX_SIGN\n\tend\n' % (n, n) for n in names)


def gate_sign(state, closed='GateClosed', free='GateOpen'):
    return '''
@@_EventScript_Gate::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, %d, @@_EventScript_GateOpen
	playse SE_PIN
	msgbox @@_Text_%s, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_GateOpen::
	msgbox @@_Text_%s, MSGBOX_DEFAULT
	releaseall
	end
''' % (state, closed, free)


GATE_OPEN = ('GateOpen', "The way up is open!", "Der Weg nach oben ist frei!")

# ------------------------------------------------------------------ MOSSGROVE: LINNEA waits outside the GYM

def grove():
    """called when MOSSGROVE is entered: only whoever comes out of the GYM meets her"""
    y0, x0 = mw.MAPS['Mossgrove'][1], mw.MAPS['Mossgrove'][0]
    a, b = (c[0] - x0 for c in mw.ARENA_DOOR)
    G = 'LOCALID_MOSSGROVE_LINNEA'
    return '''
@@_EventScript_LinneaAfterGym::
	goto_if_ne VAR_CORALIA_TOWER, 0, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE01_GET, Common_EventScript_NopReturn
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_gt VAR_0x8009, %(y)d, Common_EventScript_NopReturn
	goto_if_lt VAR_0x8009, %(d)d, Common_EventScript_NopReturn
	goto_if_lt VAR_0x8008, %(a)d, Common_EventScript_NopReturn
	goto_if_gt VAR_0x8008, %(b)d, Common_EventScript_NopReturn
	setvar VAR_CORALIA_TOWER, 1
	clearflag FLAG_TEMP_HIDE_LINNEA
	setobjectxyperm %(g)s, VAR_0x8008, %(s)d
	setobjectmovementtype %(g)s, MOVEMENT_TYPE_FACE_UP
	return

@@_OnFrame:
%(frame)s	map_script_2 VAR_CORALIA_TOWER, 1, @@_EventScript_LinneaRuns
	.2byte 0

@@_EventScript_LinneaRuns::
	lockall
	delay 20
	playbgm MUS_TM_ENC_LINNEA, FALSE
''' % dict(frame=dream.FRAME, y=mw.ARENA_DOOR[0][1] + 1 - y0, d=mw.ARENA_DOOR[0][1] - y0, a=a, b=b, g=G, s=27 - y0) + move(G, *['walk_fast_up'] * 5) + move(ME, DOWN) + WAIT + '\tapplymovement %s, Common_Movement_ExclamationMark\n' % G + WAIT + \
        say('LINNEA', 'LinneaBadge', 'LinneaLight', 'LinneaComes') + '\tclosemessage\n' + move(G, *['walk_fast_down'] * 7) + WAIT + '''	removeobject %s
	setflag FLAG_TEMP_HIDE_LINNEA
	setvar VAR_CORALIA_TOWER, 2
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end
''' % G


GROVE_TEXTS = [
    ('LinneaBadge', "{PLAYER}! The SILK BADGE! You've really done it! I knew it!\\pOh, but I didn't run all the way through the forest for that. Something's wrong at the lighthouse!",
     "{PLAYER}! Der SEIDEN-ORDEN! Du hast es wirklich geschafft! Ich wusste es!\\pAber deswegen bin ich nicht durch den ganzen Wald gerannt. Am Leuchtturm stimmt etwas nicht!"),
    ('LinneaLight', "The light has been burning since yesterday. In the middle of the day! And so bright that the WINGULL fly in circles.\\pEven the HOOTHOOT can't sleep any more.",
     "Das Licht brennt seit gestern. Mitten am Tag! Und so hell, dass die WINGULL nur noch im Kreis fliegen.\\pNicht einmal die HOOTHOOT können mehr schlafen."),
    ('LinneaComes', "I'm running ahead and I'll wait for you at the door. The way is east of our village, along the coast.\\pHurry up, okay?",
     "Ich laufe schon vor und warte an der Tür auf dich. Der Weg geht östlich von unserem Dorf an der Küste entlang.\\pBeeil dich, ja?"),
]

# ------------------------------------------------------------------ outside

COAST_SCRIPT = r'''
@@_EventScript_ShowRivals::
	call CoraliaIsle_Lab_EventScript_SetRivals
	goto_if_ge VAR_CORALIA_TOWER, 9, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE01_GET, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_LICHT
	goto_if_ge VAR_CORALIA_TOWER, 3, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_LINNEA
	return

@ The door stays closed until LINNEA has been beaten
@@_OnLoad:
	call_if_lt VAR_CORALIA_TOWER, 3, @@_EventScript_CloseDoor
	end

@@_EventScript_CloseDoor::
%(shut)s	return

@@_EventScript_Door::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 3, @@_EventScript_DoorOpen
	goto_if_unset FLAG_BADGE01_GET, @@_EventScript_DoorNote
	playse SE_PIN
	msgbox @@_Text_DoorClosed, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_DoorNote::
	msgbox @@_Text_DoorNote, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_DoorOpen::
	msgbox @@_Text_DoorOpen, MSGBOX_DEFAULT
	releaseall
	end

@ the bell for the victory; whoever had no room for it gets it in the hall
CoraliaIsle_Lighthouse_EventScript_Bell::
	goto_if_set FLAG_RECEIVED_LINNEA_BELL, Common_EventScript_NopReturn
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Coast_Text_LinneaThanks, MSGBOX_DEFAULT
	giveitem ITEM_SOOTHE_BELL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_LINNEA_BELL
	return

@@_EventScript_Linnea::
	lock
	faceplayer
'''


def coast(world):
    L = 'LOCALID_COAST_LINNEA'
    x0, y0, w = mw.MAPS['CoraliaIsle_Coast'][:3]
    x, y = DOOR[0] - x0, DOOR[1] - y0
    n = world.out['CoraliaIsle_Coast'][y * w + x] & 1023
    return COAST_SCRIPT % dict(shut=metatile(x, y, n, True)) + say('LINNEA', 'LinneaWaits', 'LinneaKeeper') + '\tclosemessage\n' + move(L, UP) + WAIT + '\tdelay 30\n\tplayse SE_DOOR\n\tdelay 30\n' + move(L, DOWN) + WAIT + \
        '\tapplymovement %s, Common_Movement_FacePlayer\n' % L + WAIT + say('LINNEA', 'LinneaBattle') + HEAL_HERE + say('LINNEA', 'LinneaBegins') + r'''	closemessage
	playbgm MUS_TM_ENC_LINNEA, FALSE
	trainerbattle_no_intro TRAINER_ISLE_LINNEA, @@_Text_LinneaDefeat
	lock
	setvar VAR_CORALIA_TOWER, 3
	call CoraliaIsle_Lighthouse_EventScript_Bell
	closemessage
	delay 20
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	delay 20
	fadescreen FADE_FROM_WHITE
''' + cry('VOLBEAT') + '\tapplymovement %s, Common_Movement_ExclamationMark\n\tapplymovement LOCALID_PLAYER, Common_Movement_ExclamationMark\n' % L + WAIT + '\twaitmoncry\n' + say('LINNEA', 'LinneaFlash') + '\tclosemessage\n\tplayse SE_UNLOCK\n' + metatile(x, y, n, False) + DRAW + \
        '\tdelay 30\n' + move(L, UP) + WAIT + say('LINNEA', 'LinneaOpens') + '\tclosemessage\n\tplayse SE_DOOR\n' + move(L, 'walk_up') + WAIT + r'''	playse SE_EXIT
	removeobject %s
	setflag FLAG_TEMP_HIDE_LINNEA
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

@@_EventScript_Licht::
	msgbox @@_Text_Licht, MSGBOX_NPC
	end

@@_EventScript_OldMan::
	msgbox @@_Text_OldMan, MSGBOX_NPC
	end

@@_EventScript_Painter::
	lock
	faceplayer
	call_if_eq VAR_QUEST_MAIL, 1, @@_EventScript_Letter3
	goto_if_ge VAR_CORALIA_TOWER, 9, @@_EventScript_PainterAfter
	goto_if_set FLAG_BADGE01_GET, @@_EventScript_PainterBlind
	msgbox @@_Text_Painter, MSGBOX_DEFAULT
	release
	end

@@_EventScript_PainterBlind::
	msgbox @@_Text_PainterBlind, MSGBOX_DEFAULT
	release
	end

@@_EventScript_PainterAfter::
	msgbox @@_Text_PainterAfter, MSGBOX_DEFAULT
	release
	end
''' % L


COAST_TEXTS = [
    ('LinneaWaits', "{PLAYER}! There you are! Shield your eyes with your hand, or you'll see spots.\\pI wanted to ask OLE, the keeper, what's going on. But he isn't here!",
     "{PLAYER}! Da bist du ja! Halt dir die Hand vor die Augen, sonst siehst du Sternchen.\\pIch wollte OLE fragen, was hier los ist, den Leuchtturmwärter. Aber er ist nicht da!"),
    ('LinneaKeeper', "The door is locked, and his VOLBEAT is alone in there. OLE never goes anywhere without VOLBEAT. Never!\\pAnd that person in white over there just keeps saying: “Everything is all right.” That's exactly what people say when nothing is all right!",
     "Die Tür ist zu, und sein VOLBEAT ist ganz allein da drin. OLE geht nie ohne VOLBEAT weg. Niemals!\\pUnd die Person in Weiß da drüben sagt nur immer: “Alles in Ordnung.” Das sagt man doch nur, wenn gar nichts in Ordnung ist!"),
    ('LinneaBattle', "I've knocked seven times. I can't just stand around here and wait, I'll burst!\\pSo battle me, {PLAYER}! Right here, right now! After that, my head is clear again, and we'll find a way in.\\pBut first, your POKéMON get their strength back. I want you at your best!",
     "Siebenmal habe ich geklopft. Ich kann hier nicht einfach herumstehen und warten, sonst platze ich!\\pAlso kämpf mit mir, {PLAYER}! Hier und jetzt! Danach habe ich wieder einen klaren Kopf, und wir finden einen Weg hinein.\\pAber erst kommen deine POKéMON wieder zu Kräften. Ich will euch in Bestform!"),
    ('LinneaBegins', "We've trained every single day since the LAB. Watch out!", "Seit dem LABOR haben wir jeden Tag trainiert. Pass gut auf!"),
    ('LinneaDefeat', "Phew… Now I can think again!", "Puh… Jetzt kann ich wieder denken!"),
    ('LinneaThanks', "Did you see how my partner looked at you? It wants to become like yours!\\pHere, this is for you. If a POKéMON wears it, it feels safe with you.", "Hast du gesehen, wie mein Partner dich angeschaut hat? Er will so werden wie deiner!\\pHier, das ist für dich. Trägt ein POKéMON es, fühlt es sich bei dir geborgen."),
    ('LinneaFlash', "Ouch, that was bright! And that was VOLBEAT, inside! It's calling for help!\\pWait… the lock! It has jumped open!", "Au, war das hell! Und das war VOLBEAT, da drin! Es ruft um Hilfe!\\pWarte mal… das Schloss! Es ist aufgesprungen!"),
    ('LinneaOpens', "OLE? VOLBEAT? We're coming in!", "OLE? VOLBEAT? Wir kommen jetzt rein!"),
    ('DoorClosed', "The door of the lighthouse is locked. Nobody answers.", "Die Tür vom Leuchtturm ist abgeschlossen. Niemand macht auf."),
    ('DoorNote', "The door is locked. A note hangs on it:\\p“I'm asleep! Whoever keeps the light at night has to sleep by day. Visitors are welcome once they have a BADGE. OLE”", "Die Tür ist abgeschlossen. Ein Zettel hängt daran:\\p“Ich schlafe! Wer nachts das Licht hütet, muss tagsüber schlafen. Besuch mit einem ORDEN ist herzlich willkommen. OLE”"),
    ('DoorOpen', "The door is open. Warm light falls through the gap.", "Die Tür ist offen. Durch den Spalt fällt warmes Licht."),
    ('Licht', "Everything is all right. We're only doing a little maintenance.\\pIsn't it wonderful how bright it is? No shadow, nowhere! Soon it will never get dark here again.\\p…Did I say that out loud?",
     "Alles in Ordnung. Wir machen hier nur eine kleine Wartung.\\pIst es nicht herrlich, wie hell es ist? Kein Schatten, nirgends! Bald wird es hier überhaupt nie mehr dunkel.\\p…Habe ich das gerade laut gesagt?"),
    ('PainterBlind', "White. White. Everything is white! How am I supposed to paint that?\\pI need a new pair of eyes. Or sunglasses.", "Weiß. Weiß. Alles weiß! Wie soll ich das denn malen?\\pIch brauche neue Augen. Oder eine Sonnenbrille."),
    ('PainterAfter', "Finally, a proper evening light again! Golden, not glaring.\\p…It's the best picture I've ever painted.", "Endlich wieder ein richtiges Abendlicht! Golden statt grell.\\p…Es ist das schönste Bild, das ich je gemalt habe."),
]

# ------------------------------------------------------------------ the hall: tea and the closed cellar

def hall():
    return r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, @@_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, @@_OnFrame
	.byte 0

@@_OnTransition:
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_OLE
	call_if_lt VAR_CORALIA_TOWER, 9, @@_EventScript_LinneaIsHere
	call_if_ge VAR_CORALIA_TOWER, 11, @@_EventScript_OleIsHere
	end

@@_EventScript_LinneaIsHere::
	clearflag FLAG_TEMP_HIDE_LINNEA
	return

@@_EventScript_OleIsHere::
	clearflag FLAG_TEMP_HIDE_OLE
	return

@@_OnLoad:
	call_if_lt VAR_CORALIA_TOWER, 10, @@_EventScript_CloseCellar
	end

@@_EventScript_CloseCellar::
''' + shut('CellarGate') + r'''	return

@@_OnFrame:
	map_script_2 VAR_CORALIA_TOWER, 3, @@_EventScript_NobodyHere
	.2byte 0

@@_EventScript_NobodyHere::
	lockall
''' + move(ME, *['walk_up'] * 5) + WAIT + '\tapplymovement %s, Common_Movement_ExclamationMark\n' % LI + WAIT + move(LI, DOWN) + move(ME, *['walk_left'] * 3 + ['walk_up'] + [LEFT]) + WAIT + say('LINNEA', 'EmptyChair') + '\tclosemessage\n' + \
        cry('VOLBEAT') + move(VO, 'jump_in_place_down', 'jump_in_place_down') + move(ME, DOWN) + WAIT + '\tmsgbox @@_Text_VolbeatWorried, MSGBOX_DEFAULT\n\twaitmoncry\n\tclosemessage\n\tdelay 20\n' + ('\tplayse SE_M_VITAL_THROW2\n\tdelay 14\n' * 3) + \
        '\tapplymovement %s, Common_Movement_ExclamationMark\n\tapplymovement LOCALID_PLAYER, Common_Movement_ExclamationMark\n' % LI + WAIT + move(LI, UP) + move(ME, UP) + WAIT + '\tmsgbox @@_Text_Knocking, MSGBOX_DEFAULT\n' + say('LINNEA', 'CellarLocked') + move(LI, DOWN) + WAIT + \
        say('LINNEA', 'LinneaPlan', 'LinneaStays') + r'''	call CoraliaIsle_Lighthouse_EventScript_Bell
	closemessage
	setvar VAR_CORALIA_TOWER, 4
	releaseall
	end

@@_EventScript_Linnea::
	lock
	faceplayer
	call CoraliaIsle_Lighthouse_EventScript_Bell
''' + ''.join('\tcall_if_eq VAR_CORALIA_TOWER, %d, @@_EventScript_Hint%d\n' % (i, i) for i in range(4, 9)) + '\tclosemessage\n' + move(LI, UP) + WAIT + '\trelease\n\tend\n' + \
        ''.join('\n@@_EventScript_Hint%d::\n' % i + say('LINNEA', 'Hint%d' % i) + '\treturn\n' for i in range(4, 9)) + r'''
@ On the ground floor, VOLBEAT looks after everybody
@@_EventScript_Volbeat::
	lock
	faceplayer
''' + cry('VOLBEAT') + '\tmsgbox @@_Text_VolbeatTea, MSGBOX_DEFAULT\n\twaitmoncry\n' + HEAL_HERE + '\tmsgbox @@_Text_Rested, MSGBOX_DEFAULT\n\trelease\n\tend\n\n@@_EventScript_Stove::\n\tlockall\n\tmsgbox @@_Text_Stove, MSGBOX_YESNO\n\tgoto_if_eq VAR_RESULT, NO, @@_EventScript_NoTea\n' + \
        HEAL_HERE + r'''	msgbox @@_Text_Rested, MSGBOX_DEFAULT
@@_EventScript_NoTea::
	releaseall
	end

@@_EventScript_Ole::
	lock
	faceplayer
	goto_if_unset FLAG_RECEIVED_OLE_LENS, @@_EventScript_OleGives
	goto_if_ge VAR_CORALIA_TOWER, 14, @@_EventScript_OleTea
''' + say('OLE', 'OleGoToLab') + '\trelease\n\tend\n\n@@_EventScript_OleTea::\n' + voyage.OLE_ASK + say('OLE', 'OleTea') + HEAL_HERE + r'''	call @@_EventScript_OlePages
	release
	end
''' + voyage.ole_code() + stories.OLE_CODE + r'''

@@_EventScript_OleGives::
	call CoraliaIsle_Lighthouse_Cellar_EventScript_OleLens
	release
	end
''' + gate_sign(10, 'CellarClosed', 'CellarOpen') + read('Manual', 'Table', 'Barrels', 'Ship') + movements()


HALL_TEXTS = stories.OLE_TEXTS + voyage.OLE_TEXTS + [
    ('EmptyChair', "Nobody here… His chair is empty. But look, the tea is still warm! He can't be far away.", "Niemand da… Sein Sessel ist leer. Aber schau, der Tee ist noch warm! Weit kann er nicht sein."),
    ('VolbeatWorried', "VOLBEAT: Volbee! Volbee!\\pIt flies from one staircase to the other and doesn't know where to go first.", "VOLBEAT: Volbii! Volbii!\\pEs schwirrt von einer Treppe zur anderen und weiß nicht, wohin zuerst."),
    ('Knocking', "Knock. Knock. Knock.\\pSomebody is knocking from below!", "Poch. Poch. Poch.\\pVon unten klopft jemand!"),
    ('CellarLocked', "OLE?! He's locked in the cellar! And this gate has a brand new lock on it…", "OLE?! Er ist im Keller eingesperrt! Und an diesem Gitter hängt ein nagelneues Schloss…"),
    ('LinneaPlan', "Whoever did this is still up there with the lamp. And they have the key!\\pUp to the roof, there are six floors. OLE always says: “My tower only lets those pass who use their heads.”",
     "Wer das war, ist bestimmt noch oben bei der Lampe. Und hat den Schlüssel!\\pBis zum Dach sind es sechs Etagen. OLE sagt immer: “Mein Turm lässt nur Leute durch, die ihren Kopf benutzen.”"),
    ('LinneaStays', "I'll stay here and keep talking to OLE, so that he isn't afraid down there.\\pIf your POKéMON get tired, come back: VOLBEAT makes the best tea on the isle. And if you're stuck, ask me!",
     "Ich bleibe hier und rede mit OLE, damit er da unten keine Angst bekommt.\\pWenn deine POKéMON müde sind, komm zurück: VOLBEAT kocht den besten Tee der Insel. Und wenn du nicht weiterweißt, frag mich!"),
    ('Hint4', "OLE shouts through the floor: “First the water, then the fire, then the power!”\\pI think he means the machines on the 1st floor.", "OLE ruft durch den Boden: “Erst das Wasser, dann das Feuer, dann der Strom!”\\pIch glaube, er meint die Maschinen in der 1. Etage."),
    ('Hint5', "On the 2nd floor, oil has been spilled? Then slide from barrel to barrel. If you're lost, go back to the stairs and start again.\\pAnd on the 3rd floor, OLE writes down in his log book how he hoists the flags.",
     "In der 2. Etage ist Öl ausgelaufen? Dann rutsch von Fass zu Fass. Wenn du dich verirrst, geh zurück zur Treppe und fang von vorn an.\\pUnd in der 3. Etage steht in OLES Logbuch, wie er die Flaggen hisst."),
    ('Hint6', "The mirrors on the 4th floor? OLE once showed me: follow the beam with your finger, then turn the mirror where it goes astray.\\pThe shutter only opens if light falls on it.",
     "Die Spiegel in der 4. Etage? Das hat OLE mir mal gezeigt: Fahr mit dem Finger am Strahl entlang und dreh den Spiegel, bei dem er falsch abbiegt.\\pDer Rollladen geht nur auf, wenn Licht darauf fällt."),
    ('Hint7', "On the 5th floor, OLE talks to the ships! The lamps light up one after the other, and you answer in the same order.\\pI always say the colours out loud. That helps!",
     "In der 5. Etage redet OLE mit den Schiffen! Die Lampen leuchten nacheinander auf, und du antwortest in derselben Reihenfolge.\\pIch sage die Farben immer laut mit. Das hilft!"),
    ('Hint8', "Only the roof is left! Have some tea first, and then show them!\\pI'll come up as soon as I can.", "Jetzt fehlt nur noch das Dach! Trink vorher einen Tee, und dann zeig es denen!\\pIch komme hoch, sobald ich kann."),
    ('VolbeatTea', "VOLBEAT: Volbee!\\pIt carries the tea pot over with both arms and fills a cup for everybody.", "VOLBEAT: Volbii!\\pMit beiden Armen schleppt es die Teekanne herbei und schenkt allen eine Tasse ein."),
    ('Rested', "You and your POKéMON feel wonderful again!", "Du und deine POKéMON fühlt euch wieder wunderbar!"),
    ('CellarClosed', "A gate with a brand new lock. A white sun is stamped on it.\\pKnock. Knock. Somebody is down there!", "Ein Gitter mit einem nagelneuen Schloss. Eine weiße Sonne ist darauf geprägt.\\pPoch. Poch. Da unten ist jemand!"),
    ('CellarOpen', "The gate to the cellar is open.", "Das Gitter zum Keller steht offen."),
    ('OleGoToLab', "Now off to PROF. CEDAR, quickly! Those people in white asked about the old sea chart, and it's hanging in the LAB!", "Jetzt aber schnell zu PROF. ZEDER! Diese Leute in Weiß haben nach der alten Seekarte gefragt, und die hängt im LABOR!"),
    ('OleTea', "Come in, come in! For you, there's always a cup of tea here. Drink it while it's hot!\\pYour POKéMON get some, too.", "Nur herein! Für dich steht hier immer eine Tasse Tee bereit. Trink, solange er heiß ist!\\pDeine POKéMON bekommen auch etwas ab."),
    ('Manual', "“MY TOWER”\\p“CELLAR: potatoes. GROUND FLOOR: tea. 1: machines. 2: oil. 3: me. 4: mirrors. 5: signals. 6: the roof.”\\p“Whoever wants to go up uses their head. Whoever wants to go down uses the handrail!”",
     "“MEIN TURM”\\p“KELLER: Kartoffeln. ERDGESCHOSS: Tee. 1: Maschinen. 2: Öl. 3: ich. 4: Spiegel. 5: Signale. 6: das Dach.”\\p“Wer hinauf will, benutzt den Kopf. Wer hinunter will, das Geländer!”"),
    ('Stove', "A tea pot is steaming on the stove. It smells of honey.\\pHave a cup with your POKéMON?", "Auf dem Ofen dampft eine Teekanne. Es duftet nach Honig.\\pEine Tasse mit deinen POKéMON trinken?"),
    ('Table', "A half-written letter: “Dear granddaughter, two very polite people in white have just knocked at the door…”\\pIt breaks off in the middle of the page.", "Ein halb fertiger Brief: “Liebe Enkelin, gerade haben zwei sehr höfliche Leute in Weiß geklopft…”\\pMitten auf der Seite bricht er ab."),
    ('Barrels', "Barrels full of lamp oil. They haven't been needed since there's been electricity.", "Fässer voller Lampenöl. Seit es Strom gibt, braucht sie niemand mehr."),
    ('Ship', "A model of the SEA FOAM I. There's a little sign on it:\\p“She found her way home.”", "Ein Modell der MEERSCHAUM I. Daran hängt ein kleines Schild:\\p“Sie hat nach Hause gefunden.”"),
]

# ------------------------------------------------------------------ the cellar: OLE

def cellar():
    return r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, @@_OnFrame
	.byte 0

@@_OnTransition:
	setflag FLAG_TEMP_HIDE_OLE
	goto_if_ne VAR_CORALIA_TOWER, 10, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_OLE
	end

@@_OnFrame:
	map_script_2 VAR_CORALIA_TOWER, 10, @@_EventScript_OleIsFree
	.2byte 0

@@_EventScript_OleIsFree::
	lockall
	delay 20
''' + move(LI3, UP) + move(ME, 'walk_down', LEFT) + WAIT + say('LINNEA', 'LinneaFound') + '\tclosemessage\n' + move(OL3, 'walk_right', RIGHT) + WAIT + say('OLE', 'OleThanks', 'OleTells') + '\tapplymovement %s, Common_Movement_ExclamationMark\n' % LI3 + WAIT + \
        say('LINNEA', 'LinneaChart') + say('OLE', 'OleStone') + r'''	call @@_EventScript_OleLens
''' + say('LINNEA', 'LinneaRuns') + r'''	closemessage
	setvar VAR_CORALIA_TOWER, 11
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject %s
	removeobject %s
	setflag FLAG_TEMP_HIDE_OLE
	delay 30
	fadescreen FADE_FROM_BLACK
	releaseall
	end

@@_EventScript_OleLens::
	goto_if_set FLAG_RECEIVED_OLE_LENS, Common_EventScript_NopReturn
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_OleGives, MSGBOX_DEFAULT
	giveitem ITEM_WIDE_LENS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_OLE_LENS
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_OleLens, MSGBOX_DEFAULT
	return

@@_EventScript_Basin::
	lockall
	playmoncry SPECIES_CHINCHOU, CRY_MODE_NORMAL
	msgbox @@_Text_Basin, MSGBOX_DEFAULT
	waitmoncry
	releaseall
	end
''' % (LI3, OL3) + read('Crate') + movements()


CELLAR_TEXTS = [
    ('LinneaFound', "{PLAYER}! I've found him! He's fine. A little dusty, but fine!", "{PLAYER}! Ich habe ihn gefunden! Es geht ihm gut. Ein bisschen staubig, aber gut!"),
    ('OleThanks', "So you're the one who made my light gentle again! I felt it, even down here.\\pThirty years I've been looking after it, and never has a guest locked me in my own cellar. Thank you, {PLAYER}!",
     "Du hast also mein Licht wieder sanft gemacht! Das habe ich sogar hier unten gespürt.\\pDreißig Jahre hüte ich es, und noch nie hat mich ein Gast in meinen eigenen Keller gesperrt. Danke, {PLAYER}!"),
    ('OleTells', "They were so polite! They even brought cake. TEAM LICHT, they said, wants to drive the darkness out of the world.\\pBut a lighthouse needs the night, I told them. Without the dark, nobody would look for a light.\\pThey didn't like that. And then they asked about the old sea chart.",
     "Sie waren so höflich! Sogar Kuchen haben sie mitgebracht. TEAM LICHT will die Dunkelheit aus der Welt vertreiben, haben sie gesagt.\\pAber ein Leuchtturm braucht die Nacht, habe ich geantwortet. Ohne das Dunkel würde doch niemand nach einem Licht suchen.\\pDas hat ihnen nicht gefallen. Und dann haben sie nach der alten Seekarte gefragt."),
    ('LinneaChart', "The sea chart? But it's hanging in PROF. CEDAR's LAB!", "Die Seekarte? Aber die hängt doch im LABOR von PROF. ZEDER!"),
    ('OleStone', "It shows the way across the sea to ETERNIA, and eighteen signs nobody can read any more. If they want that, my lamp was only the beginning.\\pOh, and have a look around down here. For years, something has been sparkling behind the crates that I could never make use of. A STARMIE would love it. Take it!",
     "Darauf ist der Weg übers Meer nach ETERNIA eingezeichnet, und achtzehn Zeichen, die keiner mehr lesen kann. Wenn sie die haben wollen, war meine Lampe erst der Anfang.\\pAch, und schau dich ruhig hier unten um. Hinter den Kisten funkelt seit Jahren etwas, mit dem ich nie etwas anfangen konnte. Ein STARMIE hätte seine Freude daran. Nimm es mit!"),
    ('OleGives', "And this is for you. I ground it myself, from the glass of the very first lamp.", "Und das hier ist für dich. Ich habe sie selbst geschliffen, aus dem Glas der allerersten Lampe."),
    ('OleLens', "If a POKéMON looks through it, its moves hit their target more often.", "Wenn ein POKéMON hindurchsieht, treffen seine Attacken öfter ihr Ziel."),
    ('LinneaRuns', "I'll take OLE upstairs and then run to the PROF! Come after me, {PLAYER}!", "Ich bringe OLE nach oben, und dann laufe ich zum PROF! Komm nach, {PLAYER}!"),
    ('Basin', "Two little lights are glowing deep down in the water.\\pCHINCHOU: Chinchooou!", "Tief unten im Wasser leuchten zwei kleine Lichter.\\pLAMPI: Lampiii!"),
    ('Crate', "“POTATOES. NOT FOR VOLBEAT!”\\pSomebody has nibbled at the corner anyway.", "“KARTOFFELN. NICHT FÜR VOLBEAT!”\\pAn der Ecke hat trotzdem jemand geknabbert."),
]

# ------------------------------------------------------------------ 1st floor: pump, boiler, generator

def lamp_cell(name, on):
    x, y, n = rooms_data['%s%d' % (name, on)]
    return metatile(x, y, n, True)


def engine():
    def machine(name, flag):
        return '''
@@_EventScript_%(n)s::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 5, @@_EventScript_%(n)sRuns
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
    draw = DRAW
    return '''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, @@_OnLoad
	.byte 0

@@_OnLoad:
	call_if_ge VAR_CORALIA_TOWER, 5, @@_EventScript_AllRuns
	call_if_lt VAR_CORALIA_TOWER, 5, @@_EventScript_CloseGate
	end

@@_EventScript_AllRuns::
''' + ''.join(lamp_cell(n, 1) for n in rooms.BULBS) + '\treturn\n\n@@_EventScript_CloseGate::\n' + shut('EngineGate') + '\treturn\n\n@@_EventScript_AllStands::\n' + ''.join(lamp_cell(n, 0) for n in rooms.BULBS) + '\tclearflag FLAG_TEMP_PUMP\n\tclearflag FLAG_TEMP_BOILER\n' + draw + '''	return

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
''' + opened('EngineGate') + draw + r'''	setvar VAR_CORALIA_TOWER, 5
	msgbox @@_Text_GateRattles, MSGBOX_DEFAULT
	releaseall
	end
''' + g[1] + grunt('Grunt', 1) + r'''''' + gate_sign(5) + read('Manual', 'Crate')


ENGINE_TEXTS = [
    ('PumpAsk', "The PUMP. Its wheel is as big as a dinner plate.\\pTurn it?", "Die PUMPE. Ihr Rad ist so groß wie ein Teller.\\pDaran drehen?"),
    ('PumpStarts', "The PUMP gurgles, coughs… and draws in sea water.\\pThe lamp turns green!", "Die PUMPE gluckst, hustet… und saugt Meerwasser an.\\pDas Lämpchen wird grün!"),
    ('PumpRuns', "The PUMP gurgles contentedly.", "Die PUMPE gluckst zufrieden vor sich hin."),
    ('BoilerAsk', "The BOILER. The coal in it is still glowing.\\pLight the fire?", "Der KESSEL. Die Kohle darin glimmt noch.\\pDas Feuer anfachen?"),
    ('BoilerStarts', "The fire flares up and the pressure rises.\\pThe lamp turns green!", "Das Feuer lodert auf, und der Druck steigt.\\pDas Lämpchen wird grün!"),
    ('BoilerRuns', "The BOILER hisses. It's nice and warm here.", "Der KESSEL zischt. Hier ist es mollig warm."),
    ('TooHot', "Hisssss! Hot steam shoots out of the valve!\\pWithout cooling water, the BOILER switches itself off.", "Zischhh! Heißer Dampf schießt aus dem Ventil!\\pOhne Kühlwasser schaltet sich der KESSEL sofort ab."),
    ('GeneratorAsk', "The GENERATOR. A big red lever is on the wall.\\pPull it?", "Der GENERATOR. An der Wand ist ein großer roter Hebel.\\pUmlegen?"),
    ('NoSteam', "Clack. Nothing happens. The machines all come to a stop.\\pThe note on the wall might help…", "Klack. Nichts passiert. Alle Maschinen bleiben stehen.\\pVielleicht hilft der Zettel an der Wand…"),
    ('GeneratorStarts', "The GENERATOR shakes, rumbles and roars. All the lamps are green!\\pThe stairs have power again!", "Der GENERATOR rüttelt, rumpelt und brummt. Alle Lämpchen sind grün!\\pDie Treppe hat wieder Strom!"),
    ('GateRattles', "The gate in front of the stairs rattles open.", "Das Gitter vor der Treppe rasselt auf."),
    ('GeneratorRuns', "The GENERATOR hums. Better not touch it now!", "Der GENERATOR brummt. Jetzt lieber nichts mehr anfassen!"),
    ('GateClosed', "A heavy gate. Its electric lock is dead.\\pThere's no power.", "Ein schweres Gitter. Das elektrische Schloss ist tot.\\pEs gibt keinen Strom."),
    GATE_OPEN,
    ('Manual', "OLE's note is covered in soot. You can only read this much:\\p“Without steam, the GENERATOR sleeps.”\\p“Without water, the BOILER boils over.”\\p“Whoever pulls the lever too early starts from the beginning!”",
     "OLES Zettel ist ganz verrußt. Nur das hier kannst du noch lesen:\\p“Ohne Dampf schläft der GENERATOR.”\\p“Ohne Wasser kocht der KESSEL über.”\\p“Wer zu früh am Hebel zieht, fängt von vorn an!”"),
    ('Crate', "“LIGHT BULBS, 1000 WATTS. FRAGILE!”", "“GLÜHBIRNEN, 1000 WATT. ZERBRECHLICH!”"),
    ('GruntIntro', "Oh, a visitor! How nice! I'm sorry, but the stairs are switched off. For your own safety, of course.\\pWho we are? TEAM LICHT! We bring the light. And you're standing in it!",
     "Oh, Besuch! Wie schön! Tut mir leid, aber die Treppe ist abgeschaltet. Natürlich nur zu deiner Sicherheit.\\pWer wir sind? TEAM LICHT! Wir bringen das Licht. Und du stehst mitten darin herum!"),
    ('GruntDefeat', "My little light has gone out…", "Mein Lichtlein ist aus…"),
    ('GruntAfter', "Three machines, and only one order is right. We needed the whole morning for that.\\pTo switch them OFF, I mean.", "Drei Maschinen, und nur eine Reihenfolge ist richtig. Wir haben den ganzen Vormittag gebraucht.\\pUm sie AUSzuschalten, meine ich."),
]

# ------------------------------------------------------------------ 2nd floor: spilled oil

OIL_TEXTS = [
    ('Barrel', "A barrel full of lamp oil. It stands as firm as a rock.", "Ein Fass voller Lampenöl. Es steht fest wie ein Fels."),
    ('Window', "A lot of WINGULL are circling around the tower. They look dizzy.", "Um den Turm kreisen lauter WINGULL. Ihnen ist wohl schwindelig."),
    ('Oil', "Lamp oil has been spilled all over the floor. Whoever steps on it slides until something is in the way!", "Der ganze Boden ist voller Lampenöl. Wer darauf tritt, rutscht, bis etwas im Weg steht!"),
]


def oil():
    return '''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, @@_OnFrame
	.byte 0

@@_OnFrame:
	map_script_2 VAR_TEMP_1, 0, @@_EventScript_Look
	.2byte 0

@ only the first time
@@_EventScript_Look::
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_LIGHTHOUSE_OIL_SEEN, @@_EventScript_Seen
	lockall
	setflag FLAG_LIGHTHOUSE_OIL_SEEN
	msgbox @@_Text_Oil, MSGBOX_DEFAULT
	releaseall
@@_EventScript_Seen::
	end
''' + read('Barrel', 'Window')

# ------------------------------------------------------------------ 3rd floor: OLE's home and the flags

ORDER = ('Blue', 'Gold', 'Red', 'White')                 # as the log book says


def home():
    def flag(n, up):
        return ''.join(metatile(c[0], c[1], c[2 + up], True) for c in rooms_data['Flag' + n])
    s = '''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, @@_OnLoad
	.byte 0

@@_OnLoad:
	call_if_lt VAR_CORALIA_TOWER, 6, @@_EventScript_CloseGate
	call_if_ge VAR_CORALIA_TOWER, 6, @@_EventScript_AllUp
	end

@@_EventScript_CloseGate::
''' + shut('HomeGate') + '\treturn\n\n@@_EventScript_AllUp::\n' + ''.join(flag(n, 1) for n in ORDER) + '\treturn\n\n@@_EventScript_AllDown::\n' + ''.join(flag(n, 0) for n in ORDER) + '\tsetvar VAR_TEMP_1, 0\n' + DRAW + '\treturn\n'
    for i, n in enumerate(ORDER):
        s += '''
@@_EventScript_Flag%(n)s::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 6, @@_EventScript_FlagsDone
	goto_if_gt VAR_TEMP_1, %(i)d, @@_EventScript_FlagIsUp
	msgbox @@_Text_Flag%(n)s, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_Leave
	closemessage
	playse SE_M_VITAL_THROW
%(up)s%(draw)s	delay 20
	goto_if_ne VAR_TEMP_1, %(i)d, @@_EventScript_WrongFlag
	addvar VAR_TEMP_1, 1
	goto_if_eq VAR_TEMP_1, 4, @@_EventScript_FlagsSolved
	playse SE_SUCCESS
	releaseall
	end
''' % dict(n=n, i=i, up=flag(n, 1), draw=DRAW)
    s += '''
@@_EventScript_Leave::
	releaseall
	end

@@_EventScript_WrongFlag::
	playse SE_FAILURE
	call @@_EventScript_AllDown
	msgbox @@_Text_WrongFlag, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_FlagIsUp::
	msgbox @@_Text_FlagIsUp, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_FlagsDone::
	msgbox @@_Text_FlagsDone, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_FlagsSolved::
	playse SE_UNLOCK
	delay 30
''' + opened('HomeGate') + DRAW + '''	setvar VAR_CORALIA_TOWER, 6
	msgbox @@_Text_FlagsSolved, MSGBOX_DEFAULT
	releaseall
	end
''' + grunt('Grunt', 2) + gate_sign(6) + r'''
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
	setwildbattle SPECIES_GASTLY, 16, ITEM_SPELL_TAG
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
''' + read('LogBook', 'Shelf', 'Kitchen')
    return s


HOME_TEXTS = [
    ('Hat', "An old top hat hangs on a hook. A little card is stuck to it: “Found on the beach. Whose is it?”\\p…Did it just move?", "An einem Haken hängt ein alter Zylinder. Daran steckt ein Kärtchen: “Am Strand gefunden. Wem gehört er?”\\p…Hat er sich gerade bewegt?"),
    ('HatMoves', "GASTLY: Gaaastly!\\pIt's finally found its hat, and it's not going to share it!", "NEBULAK: Nebuuu!\\pEs hat endlich seinen Hut gefunden und will ihn mit niemandem teilen!"),
    ('HatEmpty', "The hat hangs on its hook. Without its ghost, it looks a little lonely.", "Der Hut hängt an seinem Haken. Ohne seinen Geist sieht er ein bisschen einsam aus."),
    ('Bed', "OLE's bed is freshly made. He surely won't mind.\\pRest for a while?", "OLES Bett ist frisch bezogen. Er hat bestimmt nichts dagegen.\\pEin Weilchen ausruhen?"),
    ('Rested', "You and your POKéMON have had a good rest!", "Du und deine POKéMON habt euch gut erholt!"),
    ('LogBook', "“LOG BOOK OF THE LIGHTHOUSE”\\p“Every evening, I hoist my four flags. The bolt of the stairs hangs on their cords, so that nobody sneaks up.”\\p“First the colour of the sea. Then that of the sun when it dives into it. Then that of the sky as it glows like a FLAREON.”\\p“And at the very end the foam, for it stays the whole night.”",
     "“LOGBUCH DES LEUCHTTURMS”\\p“Jeden Abend hisse ich meine vier Flaggen. An ihren Leinen hängt der Riegel der Treppe, damit sich keiner hinaufschleicht.”\\p“Zuerst die Farbe vom Meer. Dann die der Sonne, wenn sie hineintaucht. Dann die vom Himmel, wenn er glüht wie ein FLAMARA.”\\p“Und ganz zum Schluss der Schaum, denn der bleibt die ganze Nacht.”"),
    ('FlagBlue', "A cord with a rolled-up BLUE flag. Hoist it?", "Eine Leine mit einer eingerollten BLAUEN Flagge. Hissen?"),
    ('FlagGold', "A cord with a rolled-up YELLOW flag. Hoist it?", "Eine Leine mit einer eingerollten GELBEN Flagge. Hissen?"),
    ('FlagRed', "A cord with a rolled-up RED flag. Hoist it?", "Eine Leine mit einer eingerollten ROTEN Flagge. Hissen?"),
    ('FlagWhite', "A cord with a rolled-up WHITE flag. Hoist it?", "Eine Leine mit einer eingerollten WEISSEN Flagge. Hissen?"),
    ('WrongFlag', "Something clacks behind the wall, and all the flags come down again.\\pThat was the wrong order.", "Hinter der Wand klackt es, und alle Flaggen sausen wieder herunter.\\pDas war die falsche Reihenfolge."),
    ('FlagIsUp', "This flag is already up.", "Diese Flagge ist schon oben."),
    ('FlagsDone', "All four flags are up. They flutter a little in the draught.", "Alle vier Flaggen sind oben. Sie flattern ein wenig im Luftzug."),
    ('FlagsSolved', "Blue, yellow, red, white. The cords tighten, and the bolt slides back!\\pThe way up is open!", "Blau, gelb, rot, weiß. Die Leinen spannen sich, und der Riegel gleitet zurück!\\pDer Weg nach oben ist frei!"),
    ('GateClosed', "A gate with a heavy bolt. Four thin cords run from it to the wall.", "Ein Gitter mit einem schweren Riegel. Vier dünne Leinen führen von ihm zur Wand."),
    GATE_OPEN,
    ('Shelf', "“1000 Knots for Beginners”, “The Sea and I”, “The Loneliest Light in the World”…\\pHalf of the books lie on the floor. Somebody has been searching here.", "“1000 Knoten für Einsteiger”, “Das Meer und ich”, “Das einsamste Licht der Welt”…\\pDie Hälfte der Bücher liegt auf dem Boden. Hier hat jemand gesucht."),
    ('Kitchen', "One plate, one cup… and a tiny bowl that says “VOLBEAT”.", "Ein Teller, eine Tasse… und ein winziger Napf, auf dem “VOLBEAT” steht."),
    ('GruntIntro', "Flags! Four of them! Hoisted in the right order, and the old man is keeping it a secret!\\pYou won't find it out either. I've been standing here for three hours, and I'm the clever one!",
     "Flaggen! Vier Stück! Man muss sie richtig hissen, und der Alte verrät nicht, wie!\\pDu findest es auch nicht heraus. Ich stehe hier seit drei Stunden, und ich bin die Schlaue von uns!"),
    ('GruntDefeat', "Then I'm the second cleverest…", "Dann bin ich eben die Zweitschlauste…"),
    ('GruntAfter', "The others climbed up outside, with a rope. I'm afraid of heights.\\pA log book? Which log book?", "Die anderen sind außen am Seil hochgeklettert. Ich habe Höhenangst.\\pEin Logbuch? Welches Logbuch?"),
]

# ------------------------------------------------------------------ 4th floor: six mirrors and a shutter that opens for light

# as bits of VAR_TEMP_1, in the order of rooms.MIRRORS; 1: /
START, SOLUTION = 0b011000, 0b100011                     # the third mirror does not matter


def lenses():
    s = '''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, @@_OnLoad
	.byte 0

@@_OnTransition:
	setvar VAR_TEMP_1, %d
	call_if_ge VAR_CORALIA_TOWER, 7, @@_EventScript_Solved
	end

@@_EventScript_Solved::
	setvar VAR_TEMP_1, %d
	return

@@_OnLoad:
	call_if_lt VAR_CORALIA_TOWER, 7, @@_EventScript_CloseShutter
	special Tourmaline_DrawBeam
	end

@@_EventScript_CloseShutter::
''' % (START, SOLUTION) + shut('Shutter') + '\treturn\n'
    for i in range(len(rooms.MIRRORS)):
        s += '\n@@_EventScript_Mirror%d::\n\tlockall\n\tsetvar VAR_0x8004, %d\n\tgoto @@_EventScript_Turn\n\tend\n' % (i, i)
    return s + r'''
@@_EventScript_Turn::
	goto_if_ge VAR_CORALIA_TOWER, 7, @@_EventScript_Finished
	playse SE_CLICK
	special Tourmaline_TurnMirror
	specialvar VAR_RESULT, Tourmaline_DrawBeam
	special DrawWholeMapView
	goto_if_eq VAR_RESULT, TRUE, @@_EventScript_ShutterOpens
	releaseall
	end

@@_EventScript_Finished::
	msgbox @@_Text_MirrorsDone, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_ShutterOpens::
	delay 30
	playse SE_M_MORNING_SUN
	delay 40
	playse SE_UNLOCK
''' + opened('Shutter') + r'''	special DrawWholeMapView
	setvar VAR_CORALIA_TOWER, 7
	msgbox @@_Text_ShutterOpens, MSGBOX_DEFAULT
	releaseall
	end

''' + gate_sign(7) + read('Source', 'Wheels', 'Lens', 'Tools')


LENSES_TEXTS = [
    ('MirrorsDone', "The light runs straight from mirror to mirror. Better leave them like this!", "Das Licht läuft schnurgerade von Spiegel zu Spiegel. So sollen sie bleiben!"),
    ('ShutterOpens', "The beam hits the eye of glass!\\pIt blinks, it hums… and the shutter rolls up all by itself.\\pThe way up is open!", "Der Strahl trifft genau das gläserne Auge!\\pEs blinzelt, es surrt… und der Rollladen fährt ganz von selbst hoch.\\pDer Weg nach oben ist frei!"),
    ('GateClosed', "A shutter of steel. In its middle sits an eye of glass that looks at you sleepily.\\p“ONLY LIGHT OPENS ME”, it says below.", "Ein Rollladen aus Stahl. In der Mitte sitzt ein gläsernes Auge und schaut dich schläfrig an.\\p“NUR LICHT WECKT MICH”, steht darunter."),
    GATE_OPEN,
    ('Source', "Sunlight falls in through a lens. It becomes a beam as straight as an arrow.\\pThe mirrors in the room can be turned.", "Durch eine Linse fällt Sonnenlicht. Es wird zu einem pfeilgeraden Strahl.\\pDie Spiegel im Raum lassen sich drehen."),
    ('Wheels', "The clockwork that turns the lamp. It ticks very quietly, like a sleeping heart.", "Das Uhrwerk, das die Lampe dreht. Es tickt ganz leise, wie ein schlafendes Herz."),
    ('Lens', "A spare lens. Your face looks huge in it!", "Eine Ersatzlinse. Dein Gesicht sieht darin riesig aus!"),
    ('Tools', "Polish, cloths and a feather duster. Everything is neatly in its place.", "Politur, Tücher und ein Staubwedel. Alles liegt ordentlich an seinem Platz."),
]

# ------------------------------------------------------------------ 5th floor: signals for the ships

COLOURS = ('Red', 'Blue', 'Green', 'Gold')
NOTES = ('SE_NOTE_C', 'SE_NOTE_E', 'SE_NOTE_G', 'SE_NOTE_C_HIGH')
FIRST, LAST = 3, 5                                       # lamps in the first and in the last signal


def signal():
    """VAR_TEMP_2: the signal (see src/tourmaline/lighthouse.c), VAR_TEMP_3: how many lamps of it, VAR_TEMP_4: how many the player has got right, VAR_TEMP_5: 1 while it is their turn"""
    s = '''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, @@_OnLoad
	.byte 0

@@_OnLoad:
	call_if_lt VAR_CORALIA_TOWER, 8, @@_EventScript_CloseGate
	end

@@_EventScript_CloseGate::
''' + shut('SignalGate') + '''	return

@@_EventScript_Console::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 8, @@_EventScript_Answered
	msgbox @@_Text_Console, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_Leave
	closemessage
	special Tourmaline_NewSignal
	setvar VAR_TEMP_3, %d
@@_EventScript_ShowSignal::
	setvar VAR_TEMP_5, 0
	setvar VAR_TEMP_4, 0
	setvar VAR_0x8004, 0
	delay 40
@@_EventScript_ShowNext::
	specialvar VAR_RESULT, Tourmaline_GetSignal
	call @@_EventScript_Flash
	addvar VAR_0x8004, 1
	goto_if_lt VAR_0x8004, VAR_TEMP_3, @@_EventScript_ShowNext
	setvar VAR_TEMP_5, 1
	playse SE_PIN
@@_EventScript_Leave::
	releaseall
	end

@@_EventScript_Answered::
	msgbox @@_Text_Answered, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_Flash::
''' % FIRST + ''.join('\tcall_if_eq VAR_RESULT, %d, @@_EventScript_Flash%s\n' % (i, n) for i, n in enumerate(COLOURS)) + '\tdelay 6\n\treturn\n'
    for i, n in enumerate(COLOURS):
        x, y, d0, u0, d1, u1 = rooms_data['Signal' + n]
        s += '''
@@_EventScript_Flash%s::
	playse %s
%s%s%s	delay 20
%s%s%s	return

@@_EventScript_Lamp%s::
	lockall
	setvar VAR_0x8005, %d
	goto @@_EventScript_Press
	end
''' % (n, NOTES[i], metatile(x, y, d1, True), metatile(x, y - 1, u1, False), DRAW, metatile(x, y, d0, True), metatile(x, y - 1, u0, False), DRAW, n, i)
    return s + '''
@@_EventScript_Press::
	copyvar VAR_RESULT, VAR_0x8005
	call @@_EventScript_Flash
	goto_if_eq VAR_TEMP_5, 0, @@_EventScript_Leave
	copyvar VAR_0x8004, VAR_TEMP_4
	specialvar VAR_RESULT, Tourmaline_GetSignal
	goto_if_ne VAR_RESULT, VAR_0x8005, @@_EventScript_WrongLamp
	addvar VAR_TEMP_4, 1
	goto_if_lt VAR_TEMP_4, VAR_TEMP_3, @@_EventScript_Leave
	setvar VAR_TEMP_5, 0
	playse SE_SUCCESS
	goto_if_ge VAR_TEMP_3, %d, @@_EventScript_Solved
	addvar VAR_TEMP_3, 1
	msgbox @@_Text_Longer, MSGBOX_DEFAULT
	closemessage
	goto @@_EventScript_ShowSignal
	end

@@_EventScript_WrongLamp::
	setvar VAR_TEMP_5, 0
	playse SE_FAILURE
	msgbox @@_Text_WrongLamp, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_Solved::
	delay 30
	playse SE_SHIP
	msgbox @@_Text_ShipAnswers, MSGBOX_DEFAULT
	closemessage
	playse SE_UNLOCK
''' % LAST + opened('SignalGate') + DRAW + '''	setvar VAR_CORALIA_TOWER, 8
	delay 20
	msgbox @@_Text_GateOpen, MSGBOX_DEFAULT
	releaseall
	end
''' + grunt('Grunt', 3) + gate_sign(8) + read('Shelf', 'Crate', 'Window')


SIGNAL_TEXTS = [
    ('Console', "“SIGNAL LAMPS. Out at sea, somebody is asking a question. Watch, and answer in the same order!”\\pStart?", "“SIGNALLAMPEN. Draußen auf See stellt jemand eine Frage. Schau zu und antworte in derselben Reihenfolge!”\\pAnfangen?"),
    ('Longer', "Correct! The ship asks a longer question.", "Richtig! Das Schiff stellt eine längere Frage."),
    ('WrongLamp', "The ship honks twice. That means: “I beg your pardon?”\\pStart again at the console.", "Das Schiff hupt zweimal. Das heißt: “Wie bitte?”\\pFang am Pult noch einmal an."),
    ('ShipAnswers', "A long, deep tone comes from the sea: “Thank you, lighthouse!”\\pThe lock on the stairs has been listening, too.", "Vom Meer kommt ein langer, tiefer Ton: “Danke, Leuchtturm!”\\pAuch das Schloss an der Treppe hat zugehört."),
    ('Answered', "All ships have received their answer.", "Alle Schiffe haben ihre Antwort bekommen."),
    ('GateClosed', "A gate with four little lamps: red, blue, green, yellow. They're waiting for a signal.", "Ein Gitter mit vier Lämpchen: rot, blau, grün, gelb. Sie warten auf ein Signal."),
    GATE_OPEN,
    ('Shelf', "“The Language of Lamps”, “Who Is Honking There?”, “1000 Ships and Their Captains”…", "“Die Sprache der Lampen”, “Wer hupt denn da?”, “1000 Schiffe und ihre Kapitäne”…"),
    ('Crate', "Spare bulbs in red, blue, green and yellow. The purple ones are missing.", "Ersatzbirnen in Rot, Blau, Grün und Gelb. Nur die violetten fehlen."),
    ('Window', "Far out, a ship is waiting. It has slowed down, because it can't tell day from night any more.", "Weit draußen wartet ein Schiff. Es fährt ganz langsam, weil es Tag und Nacht nicht mehr unterscheiden kann."),
    ('GruntIntro', "Stop! SOLARA and HELIO are on the roof, and they must not be disturbed while they're making eternity!\\pI'm the last lamp before the stairs. And I never go out!",
     "Halt! SOLARA und HELIO sind auf dem Dach und dürfen nicht gestört werden, solange sie die Ewigkeit machen!\\pIch bin die letzte Lampe vor der Treppe. Und ich gehe niemals aus!"),
    ('GruntDefeat', "Flicker… flicker… pop.", "Flacker… flacker… puff."),
    ('GruntAfter', "I haven't slept for three days, because it's always so bright. Tell nobody, but… I miss the night a little.", "Ich habe seit drei Tagen nicht geschlafen, weil es immer so hell ist. Verrat es keinem, aber… ein bisschen vermisse ich die Nacht."),
]

# ------------------------------------------------------------------ the roof: SOLARA and HELIO

def lamp():
    """The player stands at (6, 9) in all scenes, whoever comes up appears at (3, 9)"""
    return '''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, @@_OnFrame
	.byte 0

@@_OnTransition:
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_ADMINS
	setflag FLAG_TEMP_HIDE_SHARD
	call_if_lt VAR_CORALIA_TOWER, 9, @@_EventScript_TooBright
	call_if_ge VAR_CORALIA_TOWER, 9, @@_EventScript_Day
	call_if_eq VAR_CORALIA_TOWER, 9, @@_EventScript_LinneaIsUp
	end

@@_EventScript_TooBright::
	clearflag FLAG_TEMP_HIDE_ADMINS
	goto_if_not_defeated TRAINER_ISLE_SOLARA, Common_EventScript_NopReturn
	setobjectxyperm %(so)s, 8, 10
	setobjectmovementtype %(so)s, MOVEMENT_TYPE_FACE_LEFT
	return

@@_EventScript_Day::
	setmaplayoutindex LAYOUT_TM_LIGHT_LAMP_DAY
	goto_if_set FLAG_ITEM_LIGHTHOUSE_DUSK_STONE, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_SHARD
	return

@@_EventScript_LinneaIsUp::
	clearflag FLAG_TEMP_HIDE_LINNEA
	setobjectxyperm %(li)s, 5, 9
	return

@@_OnFrame:
	map_script_2 VAR_CORALIA_TOWER, 8, @@_EventScript_Admins
	map_script_2 VAR_CORALIA_TOWER, 9, @@_EventScript_Evening
	.2byte 0

@@_EventScript_Admins::
	lockall
	delay 30
''' % dict(li=LI2, so=SO) + move(ME, *['walk_right'] * 3) + WAIT + '''	goto_if_defeated TRAINER_ISLE_SOLARA, @@_EventScript_HelioAgain
	delay 20
	msgbox @@_Text_TwoInWhite, MSGBOX_DEFAULT
''' + say('SOLARA', 'SolaraHurry') + say('HELIO', 'HelioAlmost') + '\tclosemessage\n\tapplymovement %s, Common_Movement_ExclamationMark\n' % HE + WAIT + move(HE, LEFT) + WAIT + say('HELIO', 'HelioSees') + '\tclosemessage\n' + move(SO, 'delay_16', LEFT) + WAIT + \
        say('SOLARA', 'SolaraChild', 'SolaraKeeper', 'SolaraIntroduces') + r'''	closemessage
	playbgm MUS_TM_ENC_LICHT, FALSE
	trainerbattle_no_intro TRAINER_ISLE_SOLARA, @@_Text_SolaraDefeat
	lockall
''' + say('SOLARA', 'SolaraAfter') + '\tclosemessage\n' + move(SO, 'walk_down', LEFT) + WAIT + '''	goto @@_EventScript_HelioComes
	end

@@_EventScript_HelioAgain::
''' + say('SOLARA', 'SolaraAgain') + '\tclosemessage\n@@_EventScript_HelioComes::\n' + move(HE, *['walk_left'] * 3) + WAIT + say('HELIO', 'HelioTurn') + '\tclosemessage\n\tplayse SE_EXIT\n\tclearflag FLAG_TEMP_HIDE_LINNEA\n\taddobject %s\n' % LI2 + \
        move(LI2, 'walk_fast_right', 'walk_fast_right') + move(ME, 'delay_16', LEFT) + WAIT + say('LINNEA', 'LinneaTea') + HEAL_HERE + say('LINNEA', 'LinneaCheers') + '\tclosemessage\n' + move(ME, RIGHT) + WAIT + say('HELIO', 'HelioIntro') + r'''	closemessage
	playbgm MUS_TM_ENC_LICHT, FALSE
	trainerbattle_no_intro TRAINER_ISLE_HELIO, @@_Text_HelioDefeat
	lockall
''' + say('HELIO', 'HelioAfter') + '\tclosemessage\n\tplayse SE_ICE_BREAK\n' + move(HE, UP) + move(SO, UP) + move(ME, UP) + WAIT + '\tmsgbox @@_Text_CrystalCracks, MSGBOX_DEFAULT\n' + say('HELIO', 'HelioRun') + '\tclosemessage\n' + move(HE, RIGHT) + move(SO, LEFT) + WAIT + say('SOLARA', 'SolaraLeaves') + r'''	closemessage
	savebgm MUS_DUMMY
	fadedefaultbgm
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	removeobject %s
	removeobject %s
	setvar VAR_CORALIA_TOWER, 9
	delay 60
	warpsilent %s, 6, 9
	waitstate
	releaseall
	end

@ the light is golden again, the sea is blue
@@_EventScript_Evening::
	lockall
	delay 30
''' % (SO, HE, IDS[LAMP]) + move(ME, UP) + WAIT + '\tmsgbox @@_Text_LightIsBack, MSGBOX_DEFAULT\n\tclosemessage\n' + move(ME, LEFT) + WAIT + say('LINNEA', 'LinneaWow') + '\tclosemessage\n' + move(LI2, 'walk_in_place_faster_down', 'delay_16', 'emote_question_mark', 'delay_16') + WAIT + \
        '\tplayse SE_PIN\n' + move(LI2, RIGHT) + WAIT + say('LINNEA', 'LinneaKey') + '\tclosemessage\n' + move(LI2, 'walk_fast_left', 'walk_fast_left') + WAIT + r'''	playse SE_EXIT
	removeobject %s
	setflag FLAG_TEMP_HIDE_LINNEA
	setvar VAR_CORALIA_TOWER, 10
	releaseall
	end

@@_EventScript_Lamp::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 9, @@_EventScript_LampDay
	msgbox @@_Text_LampBright, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_LampDay::
	msgbox @@_Text_LampDay, MSGBOX_DEFAULT
	releaseall
	end
''' % LI2 + read('View', 'Tools') + movements()


LAMP_TEXTS = [
    ('TwoInWhite', "Up here, everything is blindingly white. Two people in white coats stand at the lamp.", "Hier oben ist alles blendend weiß. Zwei Leute in weißen Mänteln stehen an der Lampe."),
    ('SolaraHurry', "How much longer, HELIO? By this evening, it has to be so bright that the night can't find this isle any more.", "Wie lange noch, HELIO? Bis heute Abend muss es so hell sein, dass die Nacht diese Insel nicht mehr findet."),
    ('HelioAlmost', "The SUN SHARD is glowing nicely. One more turn, and the lamp will never go out again. Never ever.", "Der SONNENSPLITTER glüht prächtig. Noch eine Drehung, und die Lampe geht nie wieder aus. Nie, nie wieder."),
    ('HelioSees', "…SOLARA? The gate down there was locked, wasn't it?", "…SOLARA? Das Gitter da unten war doch abgeschlossen, oder?"),
    ('SolaraChild', "A child! With a SILK BADGE. And solved all five floors…\\pMy compliments. The old man told us that nobody would manage it without him.", "Ein Kind! Mit einem SEIDEN-ORDEN. Und alle fünf Etagen gelöst…\\pMein Kompliment. Der Alte hat behauptet, ohne ihn schafft das keiner."),
    ('SolaraKeeper', "He's sitting in the cellar and thinking things over. He wanted to switch the light off every morning. Off! Can you imagine that?\\pAll the bad things in the world come out of the dark. Nightmares. Shadows. Farewells. We simply leave them no room any more.",
     "Er sitzt im Keller und denkt nach. Er wollte das Licht jeden Morgen ausmachen. Aus! Kannst du dir das vorstellen?\\pAlles Schlimme auf der Welt kommt aus dem Dunkeln. Albträume. Schatten. Abschiede. Wir lassen ihnen einfach keinen Platz mehr."),
    ('SolaraIntroduces', "I'm SOLARA of TEAM LICHT, and this is HELIO. Nobody has to be afraid of us.\\p…Except for those who stand in the light!", "Ich bin SOLARA von TEAM LICHT, und das ist HELIO. Vor uns muss sich niemand fürchten.\\p…Außer, wer uns im Licht steht!"),
    ('SolaraDefeat', "A cloud… in front of my sun?", "Eine Wolke… vor meiner Sonne?"),
    ('SolaraAfter', "You battle without hate. Then why don't you understand us?", "Du kämpfst ganz ohne Hass. Warum verstehst du uns dann nicht?"),
    ('SolaraAgain', "You again? How stubborn. HELIO, it's your turn!", "Du schon wieder? Wie hartnäckig. HELIO, du bist dran!"),
    ('HelioTurn', "Step aside, SOLARA. I'll be quick. The lamp is getting hot, and I don't like leaving it alone.", "Tritt zur Seite, SOLARA. Das geht schnell. Die Lampe wird heiß, und ich lasse sie nur ungern allein."),
    ('LinneaTea', "{PLAYER}! Phew, those stairs! VOLBEAT sends you tea. I spilled only half of it!", "{PLAYER}! Puh, diese Treppen! VOLBEAT schickt dir Tee. Ich habe nur die Hälfte verschüttet!"),
    ('LinneaCheers', "And now show him! OLE and the whole isle are counting on you!", "Und jetzt zeig es ihm! OLE und die ganze Insel zählen auf dich!"),
    ('HelioIntro', "Friends, tea, a sunset… You only know the friendly kind of darkness.\\pI've seen the other one. That's why I'll never let a light go out again!", "Freunde, Tee, ein Sonnenuntergang… Du kennst nur die freundliche Dunkelheit.\\pIch habe die andere gesehen. Darum lasse ich nie wieder ein Licht ausgehen!"),
    ('HelioDefeat', "The fuse… has blown!", "Die Sicherung… ist durch!"),
    ('HelioAfter', "How can you be so strong and still not be afraid of the night?", "Wie kannst du so stark sein und trotzdem keine Angst vor der Nacht haben?"),
    ('CrystalCracks', "Crack!\\pA jagged tear runs through the glowing crystal in the lamp!", "Knack!\\pEin gezackter Riss läuft durch den glühenden Kristall in der Lampe!"),
    ('HelioRun', "The SUN SHARD! It's overheating! SOLARA, get away from here!", "Der SONNENSPLITTER! Er überhitzt! SOLARA, weg hier!"),
    ('SolaraLeaves', "It was only a splinter… The great light it broke from is waiting beyond the sea. And LUMEN already knows how to find it.\\pFarewell, {PLAYER}. May it never get dark where you are!",
     "Es war nur ein Splitter… Das große Licht, von dem er stammt, wartet jenseits des Meeres. Und LUMEN weiß längst, wie man es findet.\\pLeb wohl, {PLAYER}. Möge es bei dir niemals dunkel werden!"),
    ('LightIsBack', "The glare is gone. The sea is blue again, and far below, the WINGULL settle down on the rocks.\\pThe lamp shines gently, just as it should.", "Das grelle Licht ist fort. Das Meer ist wieder blau, und tief unten lassen sich die WINGULL auf den Felsen nieder.\\pDie Lampe leuchtet sanft, so wie es sein soll."),
    ('LinneaWow', "You did it! {PLAYER}, that was unbelievable! They jumped onto a TROPIUS and simply flew off!\\pAnd now look at that view. That's what I wanted to show you the whole time!",
     "Du hast es geschafft! {PLAYER}, das war unglaublich! Die beiden sind auf ein TROPIUS gesprungen und einfach davongeflogen!\\pUnd jetzt schau dir diese Aussicht an. Die wollte ich dir die ganze Zeit zeigen!"),
    ('LinneaKey', "Huh? Something fell out of HELIO's pocket… A key with a white sun on it!\\pThe cellar! OLE! I'll run ahead!", "Nanu? Da ist HELIO etwas aus der Tasche gefallen… Ein Schlüssel mit einer weißen Sonne!\\pDer Keller! OLE! Ich laufe schon mal vor!"),
    ('LampBright', "A glowing crystal is stuck in the lamp. It's so bright that you can only see it with your eyes closed.", "In der Lampe steckt ein glühender Kristall. Er ist so hell, dass du ihn nur mit geschlossenen Augen siehst."),
    ('LampDay', "The lamp shines warm and golden. It shows every sailor the way home.", "Die Lampe leuchtet warm und golden. Sie zeigt jedem Seemann den Weg nach Hause."),
    ('View', "You can see the whole isle from up here: the village, the pier, the woods…\\pAnd behind it all, the endless sea.", "Von hier oben siehst du die ganze Insel: das Dorf, den Steg, die Wälder…\\pUnd dahinter das endlose Meer."),
    ('Tools', "OLE's tools. A photo is stuck to the box: a young man with a tiny VOLBEAT on his shoulder.", "OLES Werkzeug. An der Kiste klebt ein Foto: ein junger Mann mit einem winzigen VOLBEAT auf der Schulter."),
]

rooms_data = None


def write(R):
    ul, ur, h = rooms.UP_L, rooms.UP_R, rooms.HATCH
    volbeat = lambda x, y, m, who, **k: R.mon('VOLBEAT', x, y, m, '@Volbeat', local=who, **k)
    up = lambda c, script='@Gate': [sign(*c, script)]
    # warps of the hall: 0 outside, 1 cellar, 2 up; everywhere else 0: down, 1: up
    write_map(HALL_, 'LAYOUT_TM_LIGHT_HALL', [warp(8, 13, R.COAST, 0), warp(*ul, CELLAR, 0), warp(*ur, ENGINE, 0)], [
        obj('OLD_MAN', 4, 6, 'LOOK_AROUND', '@Ole', 'FLAG_TEMP_HIDE_OLE', OL), obj('LINNEA', 5, 6, 'FACE_UP', '@Linnea', 'FLAG_TEMP_HIDE_LINNEA', LI), volbeat(4, 7, 'FACE_DOWN', VO)],
        up(ul) + R.many([(7, 2), (8, 2), (9, 2)], '@Manual') + R.many([(2, 6), (3, 6)], '@Stove') + R.many([(6, 7), (7, 7)], '@Table') + R.many([(13, 6), (14, 6)], '@Barrels') + R.many([(11, 11), (12, 11)], '@Ship'), **INSIDE)
    write_scripts(HALL_, hall(), HALL_TEXTS)
    write_map(CELLAR, 'LAYOUT_TM_LIGHT_CELLAR', [warp(15, 2, HALL_, 1)], [
        obj('OLD_MAN', 13, 4, 'FACE_RIGHT', '0x0', 'FLAG_TEMP_HIDE_OLE', OL3), obj('LINNEA', 14, 5, 'FACE_UP', '0x0', 'FLAG_TEMP_HIDE_OLE', LI3),
        ball(1, 7, 'ITEM_STARMINITE', 'FLAG_ITEM_LIGHTHOUSE_STARMINITE'), ball(8, 4, 'ITEM_SUPER_POTION', 'FLAG_ITEM_LIGHTHOUSE_SUPER_POTION'), ball(5, 3, 'ITEM_LURE_BALL', 'FLAG_ITEM_LIGHTHOUSE_LURE_BALL')],
        R.many([(x, y) for x in range(8, 13) for y in (8, 9, 10)], '@Basin') + R.many([(x, y) for y, row in enumerate(rooms.CELLAR) for x, ch in enumerate(row) if ch in 'CB'], '@Crate'), **INSIDE)
    write_scripts(CELLAR, cellar(), CELLAR_TEXTS)
    (px, py), (bx, by), (gx, gy), (sx, sy) = rooms.PUMP, rooms.BOILER, rooms.GENERATOR, rooms.BULBS['Generator']
    write_map(ENGINE, 'LAYOUT_TM_LIGHT_ENGINE', [warp(*ur, HALL_, 2), warp(*ul, OIL, 0)], [R.fighter('LICHT_GRUNT_M', 8, 9, 'FACE_UP', '@Grunt', 4)],
        up(ul) + R.many([(sx, sy), (sx, sy + 1), (gx, gy), (gx + 1, gy), (gx + 2, gy)], '@Generator') + R.many([(px, py), (px + 1, py), (px + 1, py - 1)], '@Pump') + R.many([(bx, by), (bx + 1, by), (bx, by + 1), (bx + 1, by + 1)], '@Boiler') +
        R.many([(6, 2), (6, 3)], '@Manual') + R.many([(11, 11), (12, 11), (2, 6)], '@Crate'), **INSIDE)
    write_scripts(ENGINE, engine(), ENGINE_TEXTS)
    write_map(OIL, 'LAYOUT_TM_LIGHT_OIL', [warp(*ul, ENGINE, 1), warp(*ur, HOME_, 0)], [], R.many([c for c, ch in rooms.oil_grid().items() if ch == '#'], '@Barrel') + R.many([(8, 2), (8, 3)], '@Window'), **INSIDE)
    write_scripts(OIL, oil(), OIL_TEXTS)
    write_map(HOME_, 'LAYOUT_TM_LIGHT_HOME', [warp(*ur, OIL, 1), warp(*ul, LENSES, 0)], [
        R.fighter('LICHT_GRUNT_F', 10, 7, 'FACE_UP', '@Grunt', 3), ball(13, 9, 'ITEM_REVIVE', 'FLAG_ITEM_LIGHTHOUSE_REVIVE')],
        up(ul) + [sign(x, y, '@Flag' + n) for n, x in rooms.FLAGS.items() for y in (2, 3)] + R.many([(7, 2), (6, 2), (6, 3)], '@Hat') + R.many([(x, y) for x in (1, 2, 3) for y in (7, 8)], '@Bed') + R.many([(7, 9), (8, 9), (9, 9)], '@LogBook') +
        R.many([(13, 6), (14, 6), (15, 6)], '@Shelf') + R.many([(12, 10), (13, 10), (14, 10)], '@Kitchen'), **INSIDE)
    write_scripts(HOME_, home(), HOME_TEXTS)
    write_map(LENSES, 'LAYOUT_TM_LIGHT_LENSES', [warp(*ul, HOME_, 1), warp(*ur, SIGNAL, 0)], [ball(2, 10, 'ITEM_ETHER', 'FLAG_ITEM_LIGHTHOUSE_ETHER')],
        up(ur) + [sign(*rooms.SOURCE, '@Source')] + [sign(x, y, '@Mirror%d' % i) for i, (x, y) in enumerate(rooms.MIRRORS)] + R.many([(7, 2), (8, 2), (9, 2)], '@Wheels') + R.many([(7, 8), (11, 8)], '@Lens') + R.many([(13, 7), (13, 8)], '@Tools'), **INSIDE)
    write_scripts(LENSES, lenses(), LENSES_TEXTS)
    write_map(SIGNAL, 'LAYOUT_TM_LIGHT_SIGNAL', [warp(*ur, LENSES, 1), warp(*ul, LAMP, 0)], [R.fighter('LICHT_GRUNT_M', 10, 6, 'FACE_UP', '@Grunt', 2), ball(14, 9, 'ITEM_LIGHT_CLAY', 'FLAG_ITEM_LIGHTHOUSE_LIGHT_CLAY')],
        up(ul) + [sign(*rooms.CONSOLE, '@Console')] + [sign(*c, '@Lamp' + n) for n, c in rooms.SIGNALS.items()] + R.many([(1, 6), (2, 6), (3, 6)], '@Shelf') + [sign(13, 6, '@Crate')] + R.many([(6, 2), (6, 3), (8, 2), (10, 2), (10, 3)], '@Window'), **INSIDE)
    write_scripts(SIGNAL, signal(), SIGNAL_TEXTS)
    write_map(LAMP, 'LAYOUT_TM_LIGHT_LAMP', [warp(*h, SIGNAL, 1)], [
        obj('LICHT_ADMIN_F', 8, 9, 'FACE_UP', '0x0', 'FLAG_TEMP_HIDE_ADMINS', SO), obj('LICHT_ADMIN_M', 10, 9, 'FACE_UP', '0x0', 'FLAG_TEMP_HIDE_ADMINS', HE), obj('LINNEA', 3, 9, 'FACE_RIGHT', '0x0', 'FLAG_TEMP_HIDE_LINNEA', LI2),
        dict(ball(8, 8, 'ITEM_SUN_STONE', 'FLAG_TEMP_HIDE_SHARD'), script='@Shard')],
        R.many([(x, y) for x in (7, 8, 9) for y in (6, 7)], '@Lamp') + R.many([(7, 2), (8, 2), (9, 2)], '@View') + R.many([(13, 8), (14, 8)], '@Tools'), **INSIDE)
    write_scripts(LAMP, lamp() + r'''
@ what is left of the crystal
@@_EventScript_Shard::
	giveitem ITEM_SUN_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_LIGHTHOUSE_DUSK_STONE
	setflag FLAG_TEMP_HIDE_SHARD
	removeobject VAR_LAST_TALKED
	releaseall
	end
''', LAMP_TEXTS)


def load():
    global rooms_data
    rooms_data = json.load(open('dev_scripts/tourmaline/island/lighthouse.json'))


load()
