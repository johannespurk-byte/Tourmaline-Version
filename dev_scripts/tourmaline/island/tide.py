"""Tourmaline: THE TIDE AT THREE, the story on PALMERA BEACH. Imported by mainland.py. VAR_PALMERA_STORY counts:
     0: not arrived yet, 1: TEAM LICHT harasses KAIA, the GYM LEADER of PALMERA, at the way into the village; nobody gets past,
     2: SOL is beaten, KAIA waits at the camp fire for the night, 3: it is night on the beach (Tourmaline_IsAlwaysNight), 4: the sea is calm again.
   Games that have been in PALMERA before this story existed meet it on their next visit to the beach.
   The battle at the water: src/data/tourmaline/totems/tide.h"""
from mapkit import *

V = 'VAR_PALMERA_STORY'
K, S1, S2, L2, C2 = ('LOCALID_TIDE_' + n for n in ('KAIA', 'SOL', 'LICHT', 'LINNEA', 'CORVIN'))
KF, LF, CF, JELLY = ('LOCALID_TIDE_' + n for n in ('FIRE_KAIA', 'FIRE_LINNEA', 'FIRE_CORVIN', 'JELLICENT'))
GATE_X = 41                                              # nobody passes this column (further south there are only trees) as long as KAIA needs help or the night lasts
SEAT, AT_SEA = (26, 31), (26, 33)                        # the player at the fire, and what comes out of the water


def objects():
    return [
        obj('PHOEBE', 38, 21, 'FACE_LEFT', '@Trouble', 'FLAG_TEMP_HIDE_LICHT', K), obj('LICHT_GRUNT_M', 36, 21, 'FACE_RIGHT', '@Trouble', 'FLAG_TEMP_HIDE_LICHT', S1),
        obj('LICHT_GRUNT_F', 36, 20, 'FACE_RIGHT', '@Trouble', 'FLAG_TEMP_HIDE_LICHT', S2), obj('LINNEA', 38, 22, 'FACE_LEFT', '@Trouble', 'FLAG_TEMP_HIDE_LICHT', L2),
        obj('CORVIN', 38, 20, 'FACE_LEFT', '@Trouble', 'FLAG_TEMP_HIDE_LICHT', C2),
        obj('PHOEBE', 26, 28, 'FACE_RIGHT', '@Kaia', 'FLAG_TEMP_HIDE_KAIA', KF), obj('LINNEA', 24, 32, 'FACE_DOWN', '@NightLinnea', 'FLAG_TEMP_HIDE_TIDE', LF),
        obj('CORVIN', 27, 32, 'FACE_DOWN', '@NightCorvin', 'FLAG_TEMP_HIDE_TIDE', CF),
        mon_('JELLICENT', *AT_SEA)]


def mon_(species, x, y):
    return obj('OBJ_EVENT_GFX_SPECIES(%s)' % species, x, y, 'FACE_UP', '0x0', 'FLAG_TEMP_HIDE_TOTEM', JELLY)


def triggers(walk):
    return [dict(type='trigger', x=GATE_X, y=y, elevation=3, var=V, var_value=str(n), script='@TideGate%d' % n) for y in range(8, 36) for n in (1, 3) if (GATE_X, y) in walk]


TRANSITION = '''	setflag FLAG_TEMP_HIDE_LICHT
	setflag FLAG_TEMP_HIDE_KAIA
	setflag FLAG_TEMP_HIDE_TIDE
	setflag FLAG_TEMP_HIDE_TOTEM
	call_if_ge VAR_CORALIA_TOWER, 16, @@_EventScript_OlderGames
	call_if_eq VAR_PALMERA_STORY, 1, @@_EventScript_ShowTrouble
	call_if_ge VAR_PALMERA_STORY, 2, @@_EventScript_ShowKaia
	call_if_eq VAR_PALMERA_STORY, 3, @@_EventScript_ShowNight
'''
FRAMES = '''	map_script_2 VAR_TEMP_1, 1, @@_EventScript_Night
'''
# after the arrival
CONTINUE = '''	setvar VAR_PALMERA_STORY, 1
	clearflag FLAG_TEMP_HIDE_LICHT
'''


def code():
    import lab
    say, move, WAIT, ME, UP, DOWN, LEFT, RIGHT = lab.say, lab.move, lab.WAIT, lab.ME, lab.UP, lab.DOWN, lab.LEFT, lab.RIGHT
    HEAL = lab.HEAL_HERE
    bang = '\tapplymovement %s, Common_Movement_ExclamationMark\n'
    shake = '''	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 5
	special ShakeCamera
	waitstate
'''
    away = lambda *who: ''.join('\tremoveobject %s\n' % w for w in who)
    plain = lambda *t: '\tsetspeaker SP_NAME_NONE\n' + ''.join('\tmsgbox @@_Text_%s, MSGBOX_DEFAULT\n' % x for x in t)
    return '''
@ ------------------------------ the tide at three (see tide.py)
@@_EventScript_OlderGames::
	goto_if_ge VAR_PALMERA_STORY, 1, Common_EventScript_NopReturn
	setvar VAR_PALMERA_STORY, 1
	return

@@_EventScript_ShowTrouble::
	clearflag FLAG_TEMP_HIDE_LICHT
	return

@@_EventScript_ShowKaia::
	clearflag FLAG_TEMP_HIDE_KAIA
	return

@@_EventScript_ShowNight::
	clearflag FLAG_TEMP_HIDE_TIDE
	setvar VAR_TEMP_1, 1                                @ starts the scene
	return

@@_EventScript_TideGate1::
	lockall
''' + say('LINNEA', 'OverHere') + '''	goto @@_EventScript_TurnBack

@@_EventScript_TideGate3::
	lockall
''' + plain('NotNow') + '''@@_EventScript_TurnBack::
	closemessage
''' + move(ME, 'walk_left') + WAIT + '''	releaseall
	end

@@_EventScript_Trouble::
	lockall
	playbgm MUS_TM_ENC_LICHT, FALSE
''' + plain('SolPearl') + say('KAIA', 'KaiaNever') + plain('SolNoon') + say('LINNEA', 'LinneaLeave') + say('CORVIN', 'CorvinOdds') + '\tclosemessage\n' + HEAL + bang % S1 + WAIT + plain('SolIntro') + '''	closemessage
	trainerbattle_no_intro TRAINER_PALMERA_SOL, @@_Text_SolDefeat
	lockall
''' + plain('SolAfter') + '''	closemessage
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
''' + away(S1, S2) + '''	setflag FLAG_TEMP_HIDE_LICHT
	delay 30
	fadescreen FADE_FROM_WHITE
	savebgm MUS_DUMMY
	fadedefaultbgm
''' + say('KAIA', 'KaiaThanks') + say('LINNEA', 'LinneaLeader') + say('KAIA', 'KaiaGym', 'KaiaPearl') + say('CORVIN', 'CorvinThree') + say('KAIA', 'KaiaInvites') + say('LINNEA', 'LinneaRace') + '\tclosemessage\n' + \
        move(L2, *['walk_fast_right'] * 5) + '\tdelay 40\n' + say('CORVIN', 'CorvinSighs') + '\tclosemessage\n' + move(C2, *['walk_right'] * 5) + WAIT + away(L2, C2) + HEAL + '''	setvar VAR_PALMERA_STORY, 2
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
''' + away(K) + '''	clearflag FLAG_TEMP_HIDE_KAIA
	addobject %s
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end
''' % KF + '''
@ ------------------------------ KAIA at the camp fire
@@_EventScript_Kaia::
	lock
	faceplayer
	goto_if_ge VAR_PALMERA_STORY, 4, @@_EventScript_KaiaDay
	goto_if_eq VAR_PALMERA_STORY, 3, @@_EventScript_KaiaAgain
	setspeaker SP_NAME_KAIA
	msgbox @@_Text_KaiaWait, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_KaiaLater
''' + say('KAIA', 'KaiaSit') + '''	closemessage
	setvar VAR_PALMERA_STORY, 3
	fadescreen FADE_TO_BLACK
	delay 60
	warpsilent MAP_PALMERA_BEACH, %d, %d
	waitstate
	end

@@_EventScript_KaiaLater::
''' % SEAT + say('KAIA', 'KaiaLater') + '''	release
	end

@@_EventScript_KaiaDay::
''' + say('KAIA', 'KaiaDay') + '''	release
	end

@@_EventScript_KaiaAgain::
	setspeaker SP_NAME_KAIA
	msgbox @@_Text_KaiaAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_KaiaBreath
	closemessage
	fadescreen FADE_TO_BLACK
	warpsilent MAP_PALMERA_BEACH, %d, %d
	waitstate
	end

@@_EventScript_KaiaBreath::
''' % SEAT + say('KAIA', 'KaiaBreath') + '''	release
	end

@@_EventScript_NightLinnea::
	lock
	faceplayer
''' + say('LINNEA', 'NightLinnea') + '''	release
	end

@@_EventScript_ToTheFire::
	fadescreen FADE_TO_BLACK
	warpsilent MAP_PALMERA_BEACH, 26, 31
	waitstate
	end

@@_EventScript_NightCorvin::
	lock
	faceplayer
''' + say('CORVIN', 'NightCorvin') + '''	release
	end

@ ------------------------------ three o'clock
@@_EventScript_Night::
	lockall
	setvar VAR_TEMP_1, 2
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, %d, @@_EventScript_ToTheFire     @ comes from elsewhere
	goto_if_ne VAR_0x8005, %d, @@_EventScript_ToTheFire
	goto_if_set FLAG_TIDE_TRIED, @@_EventScript_TideRises
''' % SEAT + move(ME, DOWN) + WAIT + say('LINNEA', 'NightNoodles') + say('CORVIN', 'NightClock') + say('KAIA', 'NightTide') + '''	closemessage
	delay 40
@@_EventScript_TideRises::
	setflag FLAG_TIDE_TRIED
	fadeoutbgm 2
''' + shake + plain('SeaGone') + say('KAIA', 'NightNow') + '''	closemessage
	playse SE_M_WHIRLPOOL
	fadescreen FADE_TO_BLACK
	clearflag FLAG_TEMP_HIDE_TOTEM
	addobject %s
	delay 30
	fadescreen FADE_FROM_BLACK
	playbgm MUS_TM_NIGHTMARE, FALSE
	playmoncry SPECIES_JELLICENT, CRY_MODE_ENCOUNTER
''' % JELLY + plain('JellyRises') + '\twaitmoncry\n' + say('LINNEA', 'NightPearl') + say('KAIA', 'NightFight') + '''	closemessage
	setvar VAR_0x8004, TOTEM_TIDE
	special Tourmaline_StartTotemBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishTotem
	goto_if_eq VAR_RESULT, FALSE, @@_EventScript_TideWins
	lockall
	playmoncry SPECIES_JELLICENT, CRY_MODE_NORMAL
''' + plain('JellyCalm') + '''	waitmoncry
	closemessage
	playmoncry SPECIES_ETERNATUS, CRY_MODE_FAINT
	delay 30
''' + plain('PearlBreaks') + '''	waitmoncry
	closemessage
	playse SE_M_WHIRLPOOL
	fadescreen FADE_TO_BLACK
''' + away(JELLY) + '''	setflag FLAG_TEMP_HIDE_TOTEM
	delay 20
	fadescreen FADE_FROM_BLACK
	savebgm MUS_DUMMY
	fadedefaultbgm
''' + move(ME, UP) + WAIT + say('KAIA', 'AfterSea') + say('CORVIN', 'AfterSecond') + say('LINNEA', 'AfterRibbon') + say('CORVIN', 'AfterEternity') + say('KAIA', 'AfterForest', 'AfterGym') + '''	closemessage
	giveitem ITEM_WAVE_INCENSE
	closemessage
''' + say('LINNEA', 'AfterSunrise') + '\tclosemessage\n' + HEAL + '''	setvar VAR_PALMERA_STORY, 4
	fadescreen FADE_TO_BLACK
	delay 60
	warpsilent MAP_PALMERA_BEACH, %d, %d
	waitstate
	end

@@_EventScript_TideWins::
	lockall
	fadescreen FADE_TO_BLACK
''' % SEAT + away(JELLY) + '''	setflag FLAG_TEMP_HIDE_TOTEM
	delay 20
	fadescreen FADE_FROM_BLACK
	savebgm MUS_DUMMY
	fadedefaultbgm
''' + say('KAIA', 'TideLost') + HEAL + '''	releaseall
	end
'''


TEXTS = [
    ('OverHere', "{PLAYER}! Over here! We need you!", "{PLAYER}! Hierher! Wir brauchen dich!"),
    ('NotNow', "You can't leave now. The others are waiting at the water!", "Du kannst jetzt nicht gehen. Die anderen warten am Wasser!"),
    ('Scream', "A white flash lights up the dunes. Somebody is shouting!", "Ein weißer Blitz leuchtet über den Dünen auf. Jemand ruft laut!"),
    ('LinneaFlash', "I know that light! TEAM LICHT! They're here before us!\\pCome on, quickly!", "Das Licht kenne ich! TEAM LICHT! Die sind vor uns hier!\\pLos, schnell!"),
    ('CorvinFlash', "Northeast, behind the dunes. I'm with her. Don't dawdle, {PLAYER}!", "Im Nordosten, hinter den Dünen. Ich bleibe bei ihr. Trödel nicht, {PLAYER}!"),
    ('SolPearl', "SOL: For the last time, hand over the TIDE PEARL. It gleams, so it belongs to the light!", "SOL: Zum letzten Mal, her mit der GEZEITENPERLE. Sie leuchtet, also gehört sie dem Licht!"),
    ('KaiaNever', "It belongs to the sea! For a hundred years, it has kept the tide off PALMERA. And you want to put it in a lamp?!", "Sie gehört dem Meer! Seit hundert Jahren hält sie die Flut von PALMERA fern. Und ihr wollt sie in eine Lampe stecken?!"),
    ('SolNoon', "SOL: When it's noon forever, nobody will need a tide any more. And no grumpy people with flowers in their hair, either!", "SOL: Wenn erst für immer Mittag ist, braucht kein Mensch mehr eine Flut. Und auch keine bockigen Leute mit Blumen im Haar!"),
    ('LinneaLeave', "Leave her alone! {PLAYER} has already switched off your lighthouse. Your beach lamp is nothing in comparison!", "Lasst sie in Ruhe! {PLAYER} hat euch schon den Leuchtturm ausgeknipst. Da ist eure Strandlampe ein Klacks!"),
    ('CorvinOdds', "Two of them, four of us. That's unfair.\\pLINNEA and I will take the one at the back. {PLAYER}, you get the loud one. Here, for your team.", "Die sind zu zweit, wir zu viert. Das ist unfair.\\pLINNEA und ich nehmen die hintere Person. {PLAYER}, du bekommst den Lauten. Hier, für dein Team."),
    ('SolIntro', "SOL: The sun always rises in the east! And today it rises on your head!", "SOL: Die Sonne geht immer im Osten auf! Und heute geht sie dir auf den Kopf!"),
    ('SolDefeat', "Clouds! Nothing but clouds!", "Wolken! Nichts als Wolken!"),
    ('SolAfter', "SOL: Keep your pearl! It already has a black spot, anyway! LUMEN doesn't want anything with spots!", "SOL: Behaltet eure Perle! Die hat sowieso schon einen schwarzen Fleck! Sachen mit Flecken will LUMEN gar nicht haben!"),
    ('KaiaThanks', "Phew! You've got guts. And you've got good timing!\\pI'm KAIA. I lead the GYM of PALMERA. That is, when it isn't full of water.", "Puh! Ihr habt Mumm. Und ihr kommt genau richtig!\\pIch bin KAIA. Ich leite die ARENA von PALMERA. Also, wenn sie nicht gerade voll Wasser steht."),
    ('LinneaLeader', "A GYM LEADER! {PLAYER}, we've just saved a GYM LEADER! In sandals!", "Eine ARENALEITERIN! {PLAYER}, wir haben gerade eine ARENALEITERIN gerettet! In Sandalen!"),
    ('KaiaGym', "For seven nights now, the sea has been rising. Always at three o'clock sharp, always a bit higher. First it took the doorstep of my GYM, then the whole hall.",
     "Seit sieben Nächten steigt das Meer. Immer um Punkt drei, immer ein Stück höher. Erst hat es die Türschwelle meiner ARENA geholt, dann die ganze Halle."),
    ('KaiaPearl', "The TIDE PEARL should prevent that. But look: there's a black spot in it, and it grows every night.\\pAs if somebody was breathing on it from the other side.", "Die GEZEITENPERLE müsste das verhindern. Aber seht mal: Da ist ein schwarzer Fleck drin, und er wächst jede Nacht.\\pAls würde jemand von der anderen Seite dagegenhauchen."),
    ('CorvinThree', "Three o'clock. {PLAYER}, LINNEA… Three o'clock.", "Um drei. {PLAYER}, LINNEA… Um drei."),
    ('KaiaInvites', "You know something about it? Then keep watch with me tonight! I'll be at the camp fire in the middle of the beach.\\pHave a look at PALMERA first, if you like. The noodles at the market are world-famous. In PALMERA.",
     "Ihr wisst etwas darüber? Dann haltet heute Nacht mit mir Wache! Ich sitze am Lagerfeuer mitten am Strand.\\pSchaut euch ruhig erst PALMERA an. Die Nudeln am Markt sind weltberühmt. In PALMERA."),
    ('KaiaWait', "There you are! The fire is ready. Shall we wait for the night together?", "Da bist du ja! Das Feuer steht bereit. Wollen wir zusammen auf die Nacht warten?"),
    ('KaiaSit', "Then sit down. I'll get the other two, they're still arguing about noodles.", "Dann setz dich. Ich hole die anderen zwei, die streiten noch über Nudeln."),
    ('KaiaLater', "No hurry. The sea always comes at three. It's very punctual, unfortunately.", "Keine Eile. Das Meer kommt immer um drei. Leider ist es sehr pünktlich."),
    ('NightNoodles', "…and then CORVIN put so much chilli on them that SCORBUNNY would have cried!", "…und dann hat CORVIN so viel Chili draufgemacht, dass sogar ein FLEMMLI geweint hätte!"),
    ('NightClock', "I had calculated the amount. The chilli hadn't.\\p…Two fifty-nine.", "Ich hatte die Menge berechnet. Das Chili nicht.\\p…Zwei Uhr neunundfünfzig."),
    ('NightTide', "When I was little, my grandma said: “The sea has dreams, too. Good ones make shells. Bad ones make waves.”\\pI thought that was only a story for bedtime.", "Als ich klein war, sagte meine Oma: “Auch das Meer träumt. Aus guten Träumen werden Muscheln. Aus bösen werden Wellen.”\\pIch dachte, das ist nur eine Geschichte zum Einschlafen."),
    ('SeaGone', "The sea holds its breath. Then the water draws back, far out, without a sound.", "Das Meer hält den Atem an. Dann zieht sich das Wasser zurück, weit hinaus, ohne einen Laut."),
    ('NightNow', "Three o'clock. It's coming back!", "Drei Uhr. Es kommt zurück!"),
    ('JellyRises', "With the wave, a mighty JELLICENT rises from the water! Its eyes are empty, as if it were asleep.", "Mit der Welle steigt ein mächtiges APOQUALLYP aus dem Wasser! Seine Augen sind leer, als würde es schlafen."),
    ('NightPearl', "On its forehead! A black pearl! Like the one in the well of MOSSGROVE!", "Da, an seiner Stirn! Eine schwarze Perle! Wie die im Brunnen von MOOSHAIN!"),
    ('NightFight', "It isn't evil, it's dreaming! Wake it up, {PLAYER}! We'll hold back the water!", "Es ist nicht böse, es träumt! Weck es auf, {PLAYER}! Wir halten das Wasser zurück!"),
    ('TideLost', "Everybody still here? Good. It has only drawn back. Breathe, drink something, and then talk to me again!", "Alle noch da? Gut. Es hat sich nur zurückgezogen. Atme durch, trink was, und dann sprich mich wieder an!"),
    ('KaiaAgain', "The sea is holding its breath again. Are you ready, {PLAYER}?", "Das Meer hält schon wieder den Atem an. Bist du bereit, {PLAYER}?"),
    ('KaiaBreath', "Take your time. ELECTRIC and GRASS attacks wake it up best!", "Lass dir Zeit. Am besten wecken es ELEKTRO- und PFLANZEN-Attacken!"),
    ('NightLinnea', "My feet are wet, my noodles are wet, and I'm not running away. So there!", "Meine Füße sind nass, meine Nudeln sind nass, und ich laufe trotzdem nicht weg. So!"),
    ('NightCorvin', "The wave comes every three minutes now. We have exactly until then.", "Die Welle kommt jetzt alle drei Minuten. Genau so lange haben wir."),
    ('JellyCalm', "JELLICENT: Jeeelli…\\pIt blinks. Its eyes slowly turn blue again, and the water around it begins to glow.", "APOQUALLYP: Quaaaa…\\pEs blinzelt. Seine Augen werden langsam wieder blau, und das Wasser um es herum beginnt zu leuchten."),
    ('PearlBreaks', "The black pearl drops into the sand and crumbles to dust. At the same moment, the spot in the TIDE PEARL disappears.", "Die schwarze Perle fällt in den Sand und zerbröselt zu Staub. Im selben Moment verschwindet der Fleck in der GEZEITENPERLE."),
    ('AfterSea', "Look at that… The water is going back! A hand's breadth, two…\\pSeven nights I was afraid of it. And it just had a bad dream.", "Schaut euch das an… Das Wasser geht zurück! Eine Handbreit, zwei…\\pSieben Nächte hatte ich Angst vor ihm. Dabei hat es nur schlecht geträumt."),
    ('AfterSecond', "The second black pearl. First MISDREAVUS, now this. Somebody is handing them out.", "Die zweite schwarze Perle. Erst TRAUNFUGIL, jetzt das hier. Die verteilt jemand."),
    ('AfterRibbon', "Here in the sand! A little ribbon, black as the night. A circle that bites its own tail…", "Hier im Sand! Ein Bändchen, schwarz wie die Nacht. Ein Kreis, der sich in den Schwanz beißt…"),
    ('AfterEternity', "TEAM ETERNITY. They send bad dreams to strong POKéMON. And every dream makes HIM stronger.\\pThen the other TOTEMS are in danger, too.", "TEAM ETERNITY. Sie schicken starken POKéMON böse Träume. Und jeder Traum macht IHN stärker.\\pDann sind auch die anderen TOTEMS in Gefahr."),
    ('AfterForest', "TOTEMS? One of them lives in the big rain forest in the south. For days, something has been glowing blue there at night.\\pBut the bridge has been washed away. We have to repair it first.", "TOTEMS? Eins davon lebt im großen Regenwald im Süden. Seit Tagen leuchtet dort nachts etwas blau.\\pAber die Brücke ist weggespült. Die müssen wir erst reparieren."),
    ('AfterGym', "And I'll have to pump out my GYM. As soon as it's dry, the first battle belongs to you three. I promise!\\pTake this, {PLAYER}. It smells of the sea on a good day.", "Und ich muss meine ARENA auspumpen. Sobald sie trocken ist, gehört der erste Kampf euch dreien. Versprochen!\\pNimm das, {PLAYER}. Es riecht nach dem Meer an einem guten Tag."),
    ('AfterSunrise', "Look, it's getting light! Our first morning on the mainland!\\p…CORVIN? CORVIN has fallen asleep. Shhh!", "Schaut, es wird hell! Unser erster Morgen auf dem Festland!\\p…CORVIN? CORVIN ist eingeschlafen. Pssst!"),
    ('KaiaDay', "The sea has slept through two nights now. Me, too!\\pI'm pumping out the GYM, and the others are working on the bridge. Until then: train well. In my water, nobody has ever stayed dry!", "Das Meer schläft wieder durch. Und ich auch!\\pWir pumpen gerade die ARENA leer, und die anderen arbeiten an der Brücke. Trainier so lange gut. In meinem Wasser ist noch keiner trocken geblieben!"),
]
TEXTS = [(a, b.replace('SCORBUNNY', 'a TORCHIC'), c) for a, b, c in TEXTS]
