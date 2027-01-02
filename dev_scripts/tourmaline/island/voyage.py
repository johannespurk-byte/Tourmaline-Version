"""Tourmaline: A BOAT FOR THREE, the chapter between the stolen chart and the last evening on CORALIA ISLE.
   Imported by routes.py, finale.py, gym.py and lighthouse.py. VAR_CORALIA_TOWER is 14 and VAR_CORALIA_BOAT counts:
     0: the sailor at the southern pier has bad news, 1: the boat needs a sail (SERICA in her GYM), an anchor (the tide pool on the LIGHTHOUSE WAY,
     OLE knows about it) and its compass (PHARUS of TEAM LICHT, in the bare circle on the INLAND PATH), in any order;
     2, 3, 4: it is ready, with a flower, a star or the lighthouse on its sail. Then LINNEA waits at the camp fire (stories.py).
   Games in which the last evening (VAR_CORALIA_NIGHT) has begun skip all this. The battle in the tide pool: src/data/tourmaline/totems/anchor.h"""
from mapkit import *

V = 'VAR_CORALIA_BOAT'
PARTS = ('SAIL', 'ANCHOR', 'COMPASS')
PHARUS_AT = (46, 32)                                     # south of the bare circle
PH = 'LOCALID_TRAIL_PHARUS'
PICTURES = (("A flower", "Eine Blume"), ("A star", "Einen Stern"), ("The lighthouse", "Den Leuchtturm"))
SILKS = (("The red silk", "Die rote Seide"), ("The blue silk", "Die blaue Seide"), ("The golden silk", "Die goldene Seide"))
RIGHT_SILK = 2


def lab_():
    import lab
    return lab


def own(code, name):
    """gives the movements of this chapter names of their own: the map has others already"""
    return (code + lab_().movements()).replace('@@_Movement_M', '@@_Movement_' + name)


def choices(name, answers):
    return ''.join('\n@@_Text_%s%d:\n\t.string "{TM_DE}%s$%s$"\n' % (name, i, en, de) for i, (en, de) in enumerate(answers))


def ask(name, n):
    return ''.join('\tdynmultipush @@_Text_%s%d, %d\n' % (name, i, i) for i in range(n)) + '\tdynmultistack 0, 0, FALSE, %d, FALSE, 0, DYN_MULTICHOICE_CB_NONE\n' % n


def got(part, text):
    return '''	playfanfare MUS_OBTAIN_ITEM
	message @@_Text_%s
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	setflag FLAG_BOAT_%s
''' % (text, part)

# ------------------------------------------------------------------ the pier


def pier_code(x0, y0, pier):
    bx, by = pier[:2]
    lab = lab_()
    say, move, WAIT, ME = lab.say, lab.move, lab.WAIT, lab.ME
    L, C, S = 'LOCALID_PIER_LINNEA', 'LOCALID_PIER_CORVIN', 'LOCALID_CORALIA_SAILOR'
    bang = '\tapplymovement %s, Common_Movement_ExclamationMark\n'
    show = '''	fadescreen FADE_TO_BLACK
	addobject %s
	addobject %s
	setobjectxy %s, %d, %d
	setobjectxy %s, %d, %d
	turnobject %s, DIR_EAST
	turnobject %s, DIR_EAST
	delay 20
	fadescreen FADE_FROM_BLACK
''' % (L, C, L, bx - x0, by + 5 - y0, C, bx - x0, by + 6 - y0, L, C)
    hide = '''	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject %s
	removeobject %s
	delay 20
''' % (L, C)
    return own('''
@ ------------------------------ the boat (see voyage.py)
@@_EventScript_Boat::
	goto_if_ge VAR_CORALIA_NIGHT, 1, Common_EventScript_NopReturn
	goto_if_ge VAR_CORALIA_BOAT, 2, @@_EventScript_BoatReady
	goto_if_eq VAR_CORALIA_BOAT, 1, @@_EventScript_BoatParts
''' + bang % S + WAIT + '''	msgbox @@_Text_BoatRuined, MSGBOX_DEFAULT
	closemessage
''' + show + bang % L + WAIT + say('LINNEA', 'BoatLinnea') + say('CORVIN', 'BoatCorvin') + '''	setspeaker SP_NAME_NONE
	msgbox @@_Text_BoatNeeds, MSGBOX_DEFAULT
''' + say('LINNEA', 'BoatHelp') + say('CORVIN', 'BoatPlanks') + hide + '''	setvar VAR_CORALIA_BOAT, 1
	fadescreen FADE_FROM_BLACK
	release
	end

@@_EventScript_BoatParts::
	goto_if_unset FLAG_BOAT_SAIL, @@_EventScript_BoatMissing
	goto_if_unset FLAG_BOAT_ANCHOR, @@_EventScript_BoatMissing
	goto_if_unset FLAG_BOAT_COMPASS, @@_EventScript_BoatMissing
	msgbox @@_Text_BoatAll, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_M_ROCK_THROW
	delay 40
	playse SE_M_ROCK_THROW
	delay 40
	playse SE_SHIP
	delay 40
''' + show.split('\n', 1)[1] + say('CORVIN', 'BoatHolds') + say('LINNEA', 'BoatWhite') + '''	setspeaker SP_NAME_LINNEA
	message @@_Text_BoatPaint
	waitmessage
''' + ask('Picture', 3) + '''	goto_if_eq VAR_RESULT, 1, @@_EventScript_PaintStar
	goto_if_eq VAR_RESULT, 2, @@_EventScript_PaintTower
	setvar VAR_CORALIA_BOAT, 2
''' + say('LINNEA', 'PaintFlower') + '''	goto @@_EventScript_BoatNamed

@@_EventScript_PaintStar::
	setvar VAR_CORALIA_BOAT, 3
''' + say('LINNEA', 'PaintStar') + '''	goto @@_EventScript_BoatNamed

@@_EventScript_PaintTower::
	setvar VAR_CORALIA_BOAT, 4
''' + say('LINNEA', 'PaintTower') + '''@@_EventScript_BoatNamed::
	setspeaker SP_NAME_NONE
	msgbox @@_Text_BoatNamed, MSGBOX_DEFAULT
	closemessage
''' + move(L, 'emote_heart') + WAIT + say('LINNEA', 'BoatTonight') + say('CORVIN', 'BoatWood') + hide + '''	clearflag FLAG_TEMP_HIDE_PARTY
	fadescreen FADE_FROM_BLACK
	msgbox @@_Text_BoatGift, MSGBOX_DEFAULT
	giveitem ITEM_DIVE_BALL, 5
	release
	end

@@_EventScript_BoatMissing::
	msgbox @@_Text_BoatMissing, MSGBOX_DEFAULT
	call_if_unset FLAG_BOAT_SAIL, @@_EventScript_NoSail
	call_if_unset FLAG_BOAT_ANCHOR, @@_EventScript_NoAnchor
	call_if_unset FLAG_BOAT_COMPASS, @@_EventScript_NoCompass
	release
	end

@@_EventScript_NoSail::
	msgbox @@_Text_NoSail, MSGBOX_DEFAULT
	return

@@_EventScript_NoAnchor::
	msgbox @@_Text_NoAnchor, MSGBOX_DEFAULT
	return

@@_EventScript_NoCompass::
	msgbox @@_Text_NoCompass, MSGBOX_DEFAULT
	return

@@_EventScript_BoatReady::
	msgbox @@_Text_BoatReady, MSGBOX_DEFAULT
	release
	end
''', 'Boat') + choices('Picture', PICTURES)


PIER_TEXTS = [
    ('BoatRuined', "{PLAYER}! Don't come any closer, you'll step on… well, on what's left of my sail.\\pPeople in white were here last night. A flash, and whoosh! It was burning. They cut the anchor, and one of them ran off with my compass!",
     "{PLAYER}! Bleib stehen, sonst trittst du auf… na ja, auf das, was von meinem Segel übrig ist.\\pHeute Nacht waren Leute in Weiß hier. Ein Blitz, und wusch! Da hat es gebrannt. Den Anker haben sie gekappt, und einer ist mit meinem Kompass weggerannt!"),
    ('BoatLinnea', "No, no, no! Our boat! They don't want us to come after them!", "Nein, nein, nein! Unser Boot! Die wollen nicht, dass wir ihnen folgen!"),
    ('BoatCorvin', "Then they're afraid of us. That's the first good news today.", "Dann haben sie Angst vor uns. Das ist die erste gute Nachricht heute."),
    ('BoatNeeds', "The hull is sound. But without these three things, nobody is going to ETERNIA:\\pA sail that doesn't burn. SERICA weaves the best cloth on the isle.\\pAn anchor. OLE once told me about an old one, somewhere on the LIGHTHOUSE WAY.\\pAnd my compass. The fellow in white ran to the INLAND PATH with it.",
     "Der Rumpf ist heil. Aber ohne diese drei Dinge fährt hier niemand nach ETERNIA:\\pEin Segel, das nicht brennt. SERICA webt das beste Tuch der Insel.\\pEinen Anker. OLE hat mir mal von einem alten erzählt, irgendwo am LEUCHTTURMWEG.\\pUnd meinen Kompass. Der Kerl in Weiß ist damit zum INSELPFAD gerannt."),
    ('BoatHelp', "We can do it! {PLAYER}, you're the fastest of us. CORVIN and I will patch up the boat in the meantime!", "Das schaffen wir! {PLAYER}, du bist von uns am schnellsten. CORVIN und ich flicken so lange das Boot!"),
    ('BoatPlanks', "I'll do the patching. You hold the nails.", "Ich flicke. Du hältst die Nägel."),
    ('BoatMissing', "LINNEA sings, CORVIN hammers, and somehow the boat is getting better. But something is still missing.", "LINNEA singt, CORVIN hämmert, und irgendwie wird das Boot dabei besser. Aber es fehlt noch etwas."),
    ('NoSail', "The sail! SERICA in the GYM of MOSSGROVE can surely weave one.", "Das Segel! SERICA in der ARENA von MOOSHAIN kann bestimmt eins weben."),
    ('NoAnchor', "The anchor! It must be somewhere on the LIGHTHOUSE WAY. Ask OLE in the lighthouse, he knows more.", "Der Anker! Er muss irgendwo am LEUCHTTURMWEG liegen. Frag OLE im Leuchtturm, der weiß mehr."),
    ('NoCompass', "The compass! The fellow in white has run to the INLAND PATH with it.", "Der Kompass! Der Kerl in Weiß ist damit zum INSELPFAD gerannt."),
    ('BoatAll', "A sail of gold, the anchor of the old HEDDA and my good compass! I'm getting something in my eye. Must be the salt.\\pCome on, hands on! In an hour she'll be afloat!",
     "Ein Segel aus Gold, der Anker der alten HEDDA und mein guter Kompass! Ich habe da was im Auge. Ist bestimmt das Salz.\\pLos, alle Mann anpacken! In einer Stunde schwimmt sie wieder!"),
    ('BoatHolds', "It holds. I calculated every nail.\\p…LINNEA only hit my thumb four times.", "Es hält. Ich habe jeden Nagel berechnet.\\p…LINNEA hat nur viermal meinen Daumen getroffen."),
    ('BoatWhite', "And look how the sail shines! But something's missing in the middle. Everybody over there should see where we come from!", "Und schau, wie das Segel glänzt! Aber in der Mitte fehlt noch was. Da drüben soll jeder sehen, woher wir kommen!"),
    ('BoatPaint', "What shall I paint on it, {PLAYER}?", "Was soll ich daraufmalen, {PLAYER}?"),
    ('PaintFlower', "A flower! Like the ones of the king in your dream. I'll make it bloom!", "Eine Blume! Wie die von dem König aus deinem Traum. Ich lasse sie richtig blühen!"),
    ('PaintStar', "A star! So that it's never quite dark, wherever we sail!", "Ein Stern! Damit es nie ganz dunkel ist, egal, wohin wir fahren!"),
    ('PaintTower', "The lighthouse! So that we always find our way home. OLE is going to cry!", "Der Leuchtturm! Damit wir immer nach Hause finden. OLE wird weinen!"),
    ('BoatNamed', "And a new name belongs on the bow. SEA FOAM I has sunk, SEA FOAM II never sails…\\pI hereby christen you: SEA FOAM III!", "Und an den Bug gehört ein neuer Name. MEERSCHAUM I ist gesunken, MEERSCHAUM II läuft nie aus…\\pHiermit taufe ich dich: MEERSCHAUM III!"),
    ('BoatTonight', "We really have a boat! And tonight, the whole isle is coming to the camp fire to celebrate!\\pI'll be over there, {PLAYER}. Come when you're ready!", "Wir haben wirklich ein Boot! Und heute Abend kommt die ganze Insel ans Lagerfeuer und feiert mit uns!\\pIch bin da drüben, {PLAYER}. Komm, wenn du so weit bist!"),
    ('BoatWood', "There's wood left over. Exactly enough for a fire of four hours and ten minutes.", "Es ist Holz übrig. Genau genug für ein Feuer von vier Stunden und zehn Minuten."),
    ('BoatGift', "You've given me back my boat, {PLAYER}. Take these, they were lying in the hold. They're best under water!", "Du hast mir mein Boot zurückgegeben, {PLAYER}. Nimm die hier, die lagen noch im Laderaum. Unter Wasser sind sie am besten!"),
    ('BoatReady', "SEA FOAM III is ready! Tomorrow morning, we cast off.\\pBut tonight we celebrate. LINNEA is waiting at the camp fire for you!", "Die MEERSCHAUM III ist bereit! Morgen früh legen wir ab.\\pAber heute Abend wird gefeiert. LINNEA wartet am Lagerfeuer auf dich!"),
]

# ------------------------------------------------------------------ the sail: SERICA in the GYM

GYM_ASK = '''	call_if_eq VAR_CORALIA_BOAT, 1, @@_EventScript_SailAsk
'''


def gym_code():
    say = lab_().say
    return '''
@ ------------------------------ a sail for the boat (see voyage.py)
@@_EventScript_SailAsk::
	goto_if_set FLAG_BOAT_SAIL, Common_EventScript_NopReturn
''' + say('SERICA', 'SailHello', 'SailSilks') + '''@@_EventScript_SailChoose::
	setspeaker SP_NAME_SERICA
	message @@_Text_SailWhich
	waitmessage
''' + ask('Silk', 3) + '''	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, @@_EventScript_SailLater
	goto_if_eq VAR_RESULT, %d, @@_EventScript_SailRight
	playse SE_FAILURE
''' % RIGHT_SILK + say('SERICA', 'SailWrong') + '''	goto @@_EventScript_SailChoose

@@_EventScript_SailRight::
	playse SE_SUCCESS
''' + say('SERICA', 'SailRight') + '''	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_M_STRING_SHOT
	delay 50
	playse SE_M_STRING_SHOT2
	delay 50
	fadescreen FADE_FROM_BLACK
	setspeaker SP_NAME_NONE
''' + got('SAIL', 'GotSail') + say('SERICA', 'SailDone') + '''	release
	end

@@_EventScript_SailLater::
''' + say('SERICA', 'SailLater') + '''	release
	end
''' + choices('Silk', SILKS)


GYM_TEXTS = [
    ('SailHello', "A sail burnt by light? So they fear you more than I thought.\\pMy WEBBLES have been spinning since you came through the door. They always know before I do.",
     "Ein Segel, das vom Licht verbrannt wurde? Dann fürchten sie euch mehr, als ich dachte.\\pMeine Fäden zittern schon, seit du zur Tür hereingekommen bist. Sie wissen es immer vor mir."),
    ('SailSilks', "I have three kinds of silk. The red one keeps warmth in. The blue one doesn't let a drop of water through. The golden one throws back every ray that touches it.\\pThink of how your sail was lost, {PLAYER}.",
     "Ich habe drei Sorten Seide. Die rote hält die Wärme fest. Die blaue lässt keinen Tropfen Wasser durch. Die goldene wirft jeden Strahl zurück, der sie berührt.\\pDenk daran, wie ihr euer Segel verloren habt, {PLAYER}."),
    ('SailWhich', "Which silk shall I weave?", "Welche Seide soll ich weben?"),
    ('SailWrong', "It would be a beautiful sail. Until the next flash.\\pWhat burnt the old one?", "Das gäbe ein schönes Segel. Bis zum nächsten Blitz.\\pWas hat das alte verbrannt?"),
    ('SailRight', "Just so. Whoever comes with light shall get it back.\\pChildren! Everybody to the looms!", "Genau. Wer mit Licht kommt, soll es zurückbekommen.\\pKinder! Alle an die Webstühle!"),
    ('GotSail', "{PLAYER} received a SAIL of golden silk!", "{PLAYER} erhält ein SEGEL aus goldener Seide!"),
    ('SailDone', "Six pairs of hands, one thread. Not one knot in it.\\pWhen it fills with wind, think of us. That's what we wove into it.", "Sechs Paar Hände, ein Faden. Und kein einziger Knoten.\\pWenn der Wind hineinfährt, denk an uns. Das haben wir mit hineingewebt."),
    ('SailLater', "Take your time. Silk is patient.", "Lass dir Zeit. Seide ist geduldig."),
]
GYM_TEXTS[0] = (GYM_TEXTS[0][0], GYM_TEXTS[0][1].replace("My WEBBLES have been spinning", "My threads have been trembling"), GYM_TEXTS[0][2])

# ------------------------------------------------------------------ the anchor: OLE and the tide pool

OLE_ASK = '''	call_if_eq VAR_CORALIA_BOAT, 1, @@_EventScript_OleAnchor
'''


def ole_code():
    say = lab_().say
    return '''
@@_EventScript_OleAnchor::
	goto_if_set FLAG_BOAT_ANCHOR, @@_EventScript_OleAnchorFound
''' + say('OLE', 'OleAnchor', 'OleAnchorWalks') + '''	return

@@_EventScript_OleAnchorFound::
''' + say('OLE', 'OleAnchorFound') + '''	return
'''


OLE_TEXTS = [
    ('OleAnchor', "An anchor for your boat? There is one! It belonged to HEDDA, the first keeper. When SEA FOAM I went down, only the anchor was washed ashore.\\pIt lies in the TIDE POOL on the LIGHTHOUSE WAY, south of here.",
     "Ein Anker für euer Boot? Den gibt es! Er hat HEDDA gehört, der ersten Wärterin. Als MEERSCHAUM I gesunken ist, wurde nur der Anker an Land gespült.\\pEr liegt im GEZEITENBECKEN am LEUCHTTURMWEG, südlich von hier."),
    ('OleAnchorWalks', "Nobody has ever been able to lift it, though. And some nights, it lies in a different place than the evening before…\\pHEDDA used to say: “An anchor only lets go if you're stronger than its memories.”",
     "Nur hat ihn noch nie jemand hochbekommen. Und manchmal liegt er morgens woanders als am Abend davor…\\pHEDDA sagte immer: “Ein Anker lässt nur los, wenn du stärker bist als seine Erinnerungen.”"),
    ('OleAnchorFound', "You've got HEDDA's anchor?! Then it may finally go to sea again. She'd have liked you, {PLAYER}!", "Du hast HEDDAS Anker?! Dann darf er endlich wieder aufs Meer. Sie hätte dich gemocht, {PLAYER}!"),
]


def pool(code):
    """code: what the tide pool does otherwise"""
    head = '@@_EventScript_TidePool::\n\tlockall\n'
    assert head in code
    return code.replace(head, head + '\tcall_if_eq VAR_CORALIA_BOAT, 1, @@_EventScript_Anchor\n') + '''
@ ------------------------------ HEDDA's anchor (see voyage.py)
@@_EventScript_Anchor::
	goto_if_set FLAG_BOAT_ANCHOR, Common_EventScript_NopReturn
	msgbox @@_Text_AnchorSee, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_AnchorLater
	closemessage
	fadeoutbgm 1
	playse SE_M_ROCK_THROW
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	playmoncry SPECIES_DHELMISE, CRY_MODE_ENCOUNTER
	message @@_Text_AnchorWakes
	waitmessage
	waitmoncry
	waitbuttonpress
	closemessage
	setvar VAR_0x8004, TOTEM_ANCHOR
	special Tourmaline_StartTotemBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishTotem
	goto_if_eq VAR_RESULT, FALSE, @@_EventScript_AnchorHolds
	lockall
	playmoncry SPECIES_DHELMISE, CRY_MODE_NORMAL
	msgbox @@_Text_AnchorCalm, MSGBOX_DEFAULT
	waitmoncry
''' + got('ANCHOR', 'GotAnchor') + '''	fadedefaultbgm
	releaseall
	end

@@_EventScript_AnchorHolds::
	lockall
	fadedefaultbgm
	msgbox @@_Text_AnchorHolds, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
@@_EventScript_AnchorLater::
	releaseall
	end
'''


POOL_TEXTS = [
    ('AnchorSee', "A rusty anchor lies at the bottom of the tide pool. Thick seaweed is wrapped around it.\\pThe seaweed is moving, although the water is still.\\pPull out the anchor?",
     "Am Grund vom Gezeitenbecken liegt ein rostiger Anker. Dicker Tang hat sich darum gewickelt.\\pDer Tang bewegt sich, obwohl das Wasser ganz still ist.\\pDen Anker herausziehen?"),
    ('AnchorWakes', "The seaweed grabs the anchor and rises from the pool!", "Der Tang packt den Anker und erhebt sich aus dem Becken!"),
    ('AnchorCalm', "DHELMISE: …Helm.\\pThe seaweed lets go, strand by strand. Something had been caught in it: an old captain's whistle with the letter H.\\pDHELMISE takes the whistle, gives you the anchor and sinks back into the deep.",
     "MORUDA: …Ruda.\\pDer Tang lässt los, Strang für Strang. Darin hing etwas fest: eine alte Kapitänspfeife mit dem Buchstaben H.\\pMORUDA nimmt die Pfeife, überlässt dir den Anker und sinkt zurück in die Tiefe."),
    ('GotAnchor', "{PLAYER} received HEDDA's ANCHOR!", "{PLAYER} erhält HEDDAS ANKER!"),
    ('AnchorHolds', "The anchor crashes back into the pool. The seaweed closes over it again.\\pBut the water around your feet feels warm. It gives your team its strength back.", "Der Anker kracht zurück ins Becken. Der Tang schließt sich wieder darüber.\\pDoch das Wasser um deine Füße fühlt sich warm an. Es gibt deinem Team die Kraft zurück."),
]

# ------------------------------------------------------------------ the compass: PHARUS in the bare circle

TRAIL_TRANSITION = '''	setflag FLAG_TEMP_HIDE_LICHT
	call_if_eq VAR_CORALIA_BOAT, 1, @@_EventScript_PharusIsHere
'''


def trail_objects():
    return [obj('LICHT_GRUNT_M', *PHARUS_AT, 'LOOK_AROUND', '@Pharus', 'FLAG_TEMP_HIDE_LICHT', PH)]


def trail_code():
    lab = lab_()
    move, WAIT = lab.move, lab.WAIT
    return own('''
@ ------------------------------ PHARUS has the compass (see voyage.py)
@@_EventScript_PharusIsHere::
	goto_if_set FLAG_BOAT_COMPASS, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_LICHT
	return

@@_EventScript_Pharus::
	lock
	msgbox @@_Text_PharusLost, MSGBOX_DEFAULT
	closemessage
	applymovement %s, Common_Movement_ExclamationMark
	waitmovement 0
	faceplayer
	playbgm MUS_TM_ENC_LICHT, FALSE
	msgbox @@_Text_PharusIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_LICHT_5, @@_Text_PharusDefeat
	lock
	faceplayer
	msgbox @@_Text_PharusTells, MSGBOX_DEFAULT
	closemessage
''' % PH + got('COMPASS', 'GotCompass') + '''	savebgm MUS_DUMMY
	fadedefaultbgm
	msgbox @@_Text_PharusGoes, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject %s
	setflag FLAG_TEMP_HIDE_LICHT
	delay 20
	fadescreen FADE_FROM_BLACK
	release
	end
''' % PH, 'Pharus')


TRAIL_TEXTS = [
    ('PharusLost', "North… no, there. No, THERE! Why is this thing turning round and round?\\pI've been standing in this circle for three hours. And it's humming. Why is the ground humming?",
     "Norden… nein, da. Nein, DA! Warum dreht sich das Ding im Kreis?\\pIch stehe seit drei Stunden in diesem Kreis. Und er summt. Warum summt der Boden?"),
    ('PharusIntro', "You! You're the one from the lighthouse! Stay away! TEAM LICHT never loses its way!\\p…Well, almost never!", "Du! Du warst das am Leuchtturm! Bleib weg! TEAM LICHT verirrt sich nie!\\p…Na ja, fast nie!"),
    ('PharusDefeat', "Now I don't even know where up is…", "Jetzt weiß ich nicht mal mehr, wo oben ist…"),
    ('PharusTells', "All right, all right! Take it. I only wanted to sleep, you know?\\pFor months, I dreamed of something with a hundred eyes. Then LUMEN came and said: “Where there's always light, nobody has to dream.” That sounded so… good.\\pBut a sail that belongs to an old man? I didn't join for that.",
     "Schon gut, schon gut! Nimm ihn. Ich wollte doch nur schlafen, weißt du?\\pMonatelang habe ich von etwas mit hundert Augen geträumt. Dann kam LUMEN und sagte: “Wo immer Licht ist, muss niemand träumen.” Das klang so… gut.\\pAber einem alten Mann das Segel verbrennen? Dafür bin ich nicht dabei."),
    ('GotCompass', "{PLAYER} got back the COMPASS!", "{PLAYER} hat den KOMPASS zurück!"),
    ('PharusGoes', "Something with a hundred eyes… You know it, too, don't you? I can see it in your face.\\pIf you ever find out how to get rid of it without burning away the night: tell me.\\p…South is that way, right?",
     "Etwas mit hundert Augen… Du kennst es auch, oder? Ich sehe es dir an.\\pFalls du je herausfindest, wie man es loswird, ohne gleich die Nacht zu verbrennen: Sag es mir.\\p…Süden ist doch da lang, oder?"),
]
