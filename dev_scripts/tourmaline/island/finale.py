"""Tourmaline: the end of the story on CORALIA ISLE, after the lighthouse: the stolen sea chart, the farewell at the pier and the boat to the mainland.
   Imported by routes.py and lab.py. VAR_CORALIA_TOWER goes on where lighthouse.py stops:
   11: OLE is free, the PROFESSOR waits in the LAB, 12: the sea chart is gone, CORVIN has caught the thieves at the western beach, 13: the chart is back,
   14: everybody waits at the pier, 15: CORVIN is beaten, the boat to PALMERA is ready, 16: arrived on the mainland (mainland.py)"""
from mapkit import *

# who stands where on the pier after the last battle (cells of the world)
WHO = [('MOM', 43, 97, 'MOM', '@Mom', 'RIGHT', 43, 98), ('LINNEA', 44, 97, 'LINNEA', '@Linnea', 'LEFT', 46, 98), ('CORVIN', 45, 97, 'CORVIN', '@Corvin', 'LEFT', 46, 99), ('DAD', 46, 97, 'NORMAN', '@Dad', 'RIGHT', 43, 99)]
ID = {w[0]: 'LOCALID_PIER_' + w[0] for w in WHO}
FIRST_ROW = 95                                          # of the pier


def moves():
    import lab
    return lab

# ------------------------------------------------------------------ the LAB


def lab_transition():
    return '''	call_if_ge VAR_CORALIA_TOWER, 11, @@_EventScript_ZederIsBack
	call_if_eq VAR_CORALIA_TOWER, 11, @@_EventScript_LinneaIsBack
	call_if_eq VAR_CORALIA_TOWER, 12, @@_EventScript_LinneaIsBack
	call_if_eq VAR_CORALIA_TOWER, 13, @@_EventScript_BothAreBack
'''


LAB_FRAMES = '''	map_script_2 VAR_CORALIA_TOWER, 11, @@_EventScript_ChartIsGone
	map_script_2 VAR_CORALIA_TOWER, 13, @@_EventScript_ChartIsBack
'''


def lab_code():
    import lab
    say, move, WAIT, ME, Z, L, C, LEFT, RIGHT, UP, DOWN = lab.say, lab.move, lab.WAIT, lab.ME, lab.Z, lab.L, lab.C, lab.LEFT, lab.RIGHT, lab.UP, lab.DOWN
    bang = '\tapplymovement %s, Common_Movement_ExclamationMark\n'
    return r'''
@ in older games, the PROFESSOR has long been in HOENN; he comes back for this
@@_EventScript_ZederIsBack::
	clearflag FLAG_TEMP_HIDE_ZEDER
	return

@@_EventScript_BothAreBack::
	clearflag FLAG_TEMP_HIDE_CORVIN
@@_EventScript_LinneaIsBack::
	clearflag FLAG_TEMP_HIDE_LINNEA
	return

@@_EventScript_ChartIsGone::
	lockall
''' + move(ME, *['walk_up'] * 4) + WAIT + bang % Z + bang % L + WAIT + move(L, RIGHT) + WAIT + say('LINNEA', 'RobbedLinnea') + say('CEDAR', 'RobbedCedar', 'RobbedChart') + move(L, UP) + WAIT + say('LINNEA', 'RobbedCorvin') + say('CEDAR', 'RobbedGo') + \
        '\tclosemessage\n' + lab.HEAL + r'''	setvar VAR_CORALIA_TOWER, 12
	releaseall
	end

@@_EventScript_ChartIsBack::
	lockall
''' + move(ME, *['walk_up'] * 4) + WAIT + say('CORVIN', 'BackCorvin') + say('CEDAR', 'BackCedar') + '\tclosemessage\n\tplayse SE_PIN\n\tdelay 20\n' + move(L, RIGHT) + move(C, LEFT) + WAIT + say('CEDAR', 'BackLights', 'BackShadow') + \
        say('LINNEA', 'BackLinnea') + say('CEDAR', 'BackPalmera') + r'''	call @@_EventScript_GiveMap
''' + bang % L + WAIT + say('LINNEA', 'BackTogether') + say('CORVIN', 'BackAlone') + '\tclosemessage\n' + move(C, 'walk_down', 'walk_down', 'walk_down', 'walk_left', 'walk_down') + move(ME, 'delay_16', RIGHT, 'delay_16', 'delay_16', DOWN) + WAIT + \
        '\tplayse SE_EXIT\n\tremoveobject %s\n' % C + move(ME, LEFT) + WAIT + say('LINNEA', 'BackPier') + '\tclosemessage\n' + move(L, 'walk_down', 'walk_down', 'walk_down', 'walk_right', 'walk_right', 'walk_down') + move(ME, 'delay_16', 'delay_16', 'delay_16', DOWN) + WAIT + \
        '\tplayse SE_EXIT\n\tremoveobject %s\n' % L + r'''	setvar VAR_CORALIA_TOWER, 14
	releaseall
	end

@@_EventScript_GiveMap::
	goto_if_set FLAG_RECEIVED_CEDAR_MAP, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_CEDAR_MAP
	checkitem ITEM_TOWN_MAP
	call_if_eq VAR_RESULT, FALSE, @@_EventScript_TownMap
	giveitem ITEM_ULTRA_BALL, 5
	return

@@_EventScript_TownMap::
	giveitem ITEM_TOWN_MAP
	return

@@_EventScript_ZederStory::
	call_if_eq VAR_CORALIA_TOWER, 0, @@_EventScript_ZederDream
	call_if_eq VAR_CORALIA_TOWER, 12, @@_EventScript_ZederChart
	call_if_eq VAR_CORALIA_TOWER, 14, @@_EventScript_ZederPier
	call_if_eq VAR_CORALIA_TOWER, 15, @@_EventScript_ZederPier
	return

@@_EventScript_ZederDream::
	goto_if_ge VAR_CORALIA_DREAM, 5, @@_EventScript_ZederMist
	goto_if_ge VAR_CORALIA_CIRCLE, 1, @@_EventScript_ZederCircle
	return

@@_EventScript_ZederMist::
''' + say('CEDAR', 'CedarMist') + '''	return

@@_EventScript_ZederCircle::
''' + say('CEDAR', 'CedarCircle') + '''	return

@@_EventScript_ZederChart::
''' + say('CEDAR', 'RobbedGo') + '\treturn\n\n@@_EventScript_ZederPier::\n\tgoto_if_lt VAR_CORALIA_NIGHT, 3, @@_EventScript_ZederParty\n' + say('CEDAR', 'CedarNight', 'CedarPier') + r'''	return

@@_EventScript_ZederParty::
	goto_if_ge VAR_CORALIA_TOWER, 15, @@_EventScript_ZederOnlyPier
	goto_if_ge VAR_CORALIA_NIGHT, 1, @@_EventScript_ZederFeast
	goto_if_lt VAR_CORALIA_BOAT, 2, @@_EventScript_ZederBoat
@@_EventScript_ZederFeast::
''' + say('CEDAR', 'CedarParty') + r'''	return

@@_EventScript_ZederBoat::
''' + say('CEDAR', 'CedarBoat') + r'''	return

@ games in which CORVIN was beaten before the last night existed
@@_EventScript_ZederOnlyPier::
''' + say('CEDAR', 'CedarPier') + r'''	return

@@_EventScript_LinneaChart::
''' + say('LINNEA', 'RobbedStay') + '''	release
	end
'''


LAB_TEXTS = [
    ('CedarMist', "A mist made of nightmares, and a black pearl?! My machine jumped off the table at that very moment!\\pThe reading was the same as on the night of your dream, {PLAYER}. Something is searching for us. Or… for something that is here.",
     "Ein Nebel aus Albträumen und eine schwarze Perle?! Genau in dem Moment ist mir die Maschine vom Tisch gehüpft!\\pEs war derselbe Ausschlag wie in der Nacht deines Traums, {PLAYER}. Irgendetwas sucht nach uns. Oder… nach etwas, das hier ist."),
    ('CedarCircle', "A bare circle on the INLAND PATH? And flowers that come back when your POKéMON touches them?\\pMy measuring stick is shaking. No, wait, that's my hand. Tell me about everything strange you see, {PLAYER}!",
     "Ein kahler Kreis auf dem INSELPFAD? Und Blumen, die zurückkommen, wenn dein POKéMON sie berührt?\\pMein Messstab zittert. Nein, halt, das ist meine Hand. Erzähl mir alles Seltsame, das du siehst, {PLAYER}!"),
    ('RobbedLinnea', "{PLAYER}! We've come too late! They've already been here!", "{PLAYER}! Wir sind zu spät! Sie waren schon hier!"),
    ('RobbedCedar', "Two people in white. So polite! They praised my biscuits, and then there was a flash…\\pWhen I could see again, there was only a pale spot left on the wall.",
     "Zwei Leute in Weiß. So höflich! Sie haben meine Kekse gelobt, und dann hat es geblitzt…\\pAls ich wieder sehen konnte, war an der Wand nur noch ein heller Fleck."),
    ('RobbedChart', "The old sea chart! It shows the only route from our isle to ETERNIA, and eighteen strange signs over there. It's older than this village.\\pWhat does TEAM LICHT want with it? Nothing good, that's for sure!",
     "Die alte Seekarte! Sie zeigt den einzigen Weg von unserer Insel nach ETERNIA und dazu achtzehn seltsame Zeichen. Sie ist älter als dieses Dorf.\\pWas will TEAM LICHT damit? Nichts Gutes, so viel steht fest!"),
    ('RobbedCorvin', "CORVIN ran after them right away! Without saying a word. As always!", "CORVIN ist ihnen sofort hinterhergerannt! Ohne ein Wort. Typisch!"),
    ('RobbedGo', "They ran towards the BEACH IN THE WEST. That's where they must have their boat!\\pHurry, {PLAYER}! CORVIN is all on his own!",
     "Sie sind zum STRAND IM WESTEN gelaufen. Dort muss ihr Boot liegen!\\pBeeil dich, {PLAYER}! CORVIN ist ganz allein!"),
    ('RobbedStay', "I'm keeping an eye on the PROF. He's already on his third pot of tea.\\pPlease help CORVIN! The BEACH IN THE WEST!", "Ich passe auf den PROF auf. Er ist schon bei der dritten Kanne Tee.\\pBitte hilf CORVIN! Der STRAND IM WESTEN!"),
    ('BackCorvin', "Here's your chart, PROF. A bit sandy.\\p{PLAYER} helped. A little.", "Hier ist Ihre Karte, PROF. Ein bisschen sandig.\\p{PLAYER} hat geholfen. Ein wenig."),
    ('BackCedar', "Ho, ho! You three are priceless! Let me hang it up right away…", "Ho, ho! Ihr drei seid unbezahlbar! Die hänge ich gleich wieder auf…"),
    ('BackLights', "Look: our isle lies all alone out here in the sea, with its one little lighthouse. And over there is the mainland, ETERNIA.\\pEighteen signs are drawn on the chart, one for each type. The leaf stands for our BLOSSOM WOODS. The other seventeen are scattered all over the mainland!",
     "Seht her: Unsere Insel liegt ganz allein hier draußen im Meer, mit ihrem einen kleinen Leuchtturm. Und da drüben ist das Festland, ETERNIA.\\pAuf der Karte sind achtzehn Zeichen, eins für jeden Typ. Das Blatt steht für unseren BLÜTENWALD. Die anderen siebzehn sind übers ganze Festland verstreut!"),
    ('BackShadow', "And here, in the corner: a crystal, broken into a bright half and a dark one. An old legend calls it the TOURMALINE.\\pTEAM LICHT wants its light. And your nightmare, {PLAYER}, smells of its shadow. I'm certain that the two belong together. But I'll only find out over there, on the mainland.",
     "Und hier, in der Ecke: ein Kristall, zerbrochen in eine helle und eine dunkle Hälfte. Eine alte Sage nennt ihn den TURMALIN.\\pTEAM LICHT will sein Licht. Und dein Albtraum, {PLAYER}, riecht nach seinem Schatten. Ich bin sicher, dass beides zusammengehört. Aber herausfinden kann ich das nur drüben, auf dem Festland."),
    ('BackLinnea', "The mainland! PROF, let us go! We've beaten SERICA, and we aren't afraid of people in white!", "Das Festland! PROF, lassen Sie uns gehen! Wir haben SERICA besiegt, und vor Leuten in Weiß haben wir keine Angst!"),
    ('BackPalmera', "I was hoping you'd say that. The boat at the SOUTHERN BEACH goes to PALMERA, a village by the sea with a GYM of its own.\\pTake this with you, {PLAYER}. So that you always find your way home!",
     "Ich hatte gehofft, dass ihr das sagt. Das Boot am SÜDSTRAND fährt nach PALMERA, in ein Dorf am Meer mit einer eigenen ARENA.\\pNimm das hier mit, {PLAYER}. Damit du immer nach Hause findest!"),
    ('BackTogether', "All three of us, together, over the sea! I have to pack! Do I need a pillow? I need a pillow!", "Wir drei, zusammen, übers Meer! Ich muss packen! Brauche ich ein Kissen? Ich brauche ein Kissen!"),
    ('BackAlone', "Together. Hmpf. We merely happen to be taking the same boat.\\p…I'm going to stack the wood for tonight. Otherwise she'll do it.",
     "Zusammen. Hmpf. Wir nehmen nur zufällig dasselbe Boot.\\p…Ich gehe das Holz für heute Nacht stapeln. Sonst macht sie es."),
    ('BackPier', "He's looking forward to it, you can tell by his ears!\\pTonight, the whole isle is coming to the camp fire at the SOUTHERN BEACH, to say goodbye to us!\\pBut first we have to tell the sailor at the pier that we're coming. I'll run ahead!",
     "Er freut sich, das sieht man an seinen Ohren!\\pHeute Nacht kommt die ganze Insel ans Lagerfeuer am SÜDSTRAND, um uns zu verabschieden!\\pAber erst müssen wir dem Seemann am Steg Bescheid sagen, dass wir mitfahren. Ich laufe schon mal vor!"),
    ('CedarBoat', "The boat at the SOUTHERN BEACH? Talk to the sailor at the end of the pier, {PLAYER}!\\pWithout a sail, an anchor and a compass, nobody finds the way to ETERNIA. I know, I tried it once. In a washtub.", "Das Boot am SÜDSTRAND? Sprich mit dem Seemann am Ende vom Steg, {PLAYER}!\\pOhne Segel, Anker und Kompass findet keiner den Weg nach ETERNIA. Ich weiß es, ich habe es mal versucht. In einem Waschzuber."),
    ('CedarParty', "A farewell party at the camp fire on the SOUTHERN BEACH! LINNEA is already collecting wood there.\\pI'm bringing the biscuits. Those TEAM LICHT hasn't eaten.", "Ein Abschiedsfest am Lagerfeuer am SÜDSTRAND! LINNEA sammelt dort schon Holz.\\pIch bringe die Kekse mit. Die, die TEAM LICHT übrig gelassen hat."),
    ('CedarNight', "All three of you? The same dream? And then CALYREX himself?!\\pEighteen colours in eighteen TOTEMS… That's what the signs on the chart mean! {PLAYER}, you have to go to the mainland, the sooner the better!", "Ihr alle drei? Derselbe Traum? Und dann CORONOSPA persönlich?!\\pAchtzehn Farben in achtzehn TOTEMS… Das bedeuten also die Zeichen auf der Karte! {PLAYER}, ihr müsst aufs Festland, je eher, desto besser!"),
    ('CedarPier', "The others are surely waiting at the pier on the SOUTHERN BEACH already.\\pI'll follow you with the next boat. I still have to find my hat!", "Die anderen warten bestimmt schon am Steg am SÜDSTRAND.\\pIch komme mit dem nächsten Boot nach. Ich muss nur noch meinen Hut finden!"),
]

# ------------------------------------------------------------------ the western beach: nobody gets past the castle

def west_objects():
    return [obj('LICHT_GRUNT_M', 12, 68, 'FACE_UP', '@Thieves', 'FLAG_TEMP_HIDE_LICHT', 'LOCALID_WEST_LICHT_M'), obj('LICHT_GRUNT_F', 14, 68, 'FACE_UP', '@Thieves', 'FLAG_TEMP_HIDE_LICHT', 'LOCALID_WEST_LICHT_F'),
            obj('CORVIN', 13, 70, 'FACE_UP', '@Thieves', 'FLAG_TEMP_HIDE_CORVIN', 'LOCALID_WEST_CORVIN')]


def west_code():
    import lab
    say, move, WAIT, UP, DOWN, LEFT = lab.say, lab.move, lab.WAIT, lab.UP, lab.DOWN, lab.LEFT
    M_, F_, C = 'LOCALID_WEST_LICHT_M', 'LOCALID_WEST_LICHT_F', 'LOCALID_WEST_CORVIN'
    return r'''
@@_OnTransition:
	call CoraliaIsle_Lab_EventScript_SetRivals
	setflag FLAG_TEMP_HIDE_LICHT
	goto_if_ne VAR_CORALIA_TOWER, 12, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_LICHT
	clearflag FLAG_TEMP_HIDE_CORVIN
	end

@@_EventScript_Thieves::
	lockall
	applymovement %s, Common_Movement_FacePlayer
	waitmovement 0
''' % C + say('CORVIN', 'CorvinHere') + '\tclosemessage\n\twaitse\n\tplaymoncry SPECIES_PALOSSAND, CRY_MODE_NORMAL\n' + move('LOCALID_WEST_PALOSSAND', 'jump_in_place_down') + WAIT + \
        '\tmsgbox @@_Text_CastleGrowls, MSGBOX_DEFAULT\n\twaitmoncry\n\tclosemessage\n' + move(M_, 'walk_in_place_faster_right', 'walk_in_place_faster_left', UP) + move(F_, 'walk_in_place_faster_left', 'walk_in_place_faster_right', UP) + WAIT + '\tmsgbox @@_Text_ThiefSand, MSGBOX_DEFAULT\n' + \
        say('CORVIN', 'CorvinPlan') + '\tclosemessage\n' + lab.HEAL + '\tapplymovement %s, Common_Movement_FacePlayer\n' % F_ + WAIT + r'''	playbgm MUS_TM_ENC_LICHT, FALSE
	msgbox @@_Text_ThiefIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_LICHT_4, @@_Text_ThiefDefeat
	lockall
	msgbox @@_Text_ThiefAfter, MSGBOX_DEFAULT
	closemessage
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	removeobject %s
	removeobject %s
	setflag FLAG_TEMP_HIDE_LICHT
	delay 30
	fadescreen FADE_FROM_WHITE
	setvar VAR_CORALIA_TOWER, 13
	savebgm MUS_DUMMY
	fadedefaultbgm
	applymovement %s, Common_Movement_FacePlayer
	waitmovement 0
''' % (M_, F_, C) + say('CORVIN', 'CorvinChart', 'CorvinThanks') + r'''	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject %s
	setflag FLAG_TEMP_HIDE_CORVIN
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end
''' % C


WEST_TEXTS = [
    ('CorvinHere', "{PLAYER}. You took your time.\\pDon't worry, those two aren't going anywhere. Their boat is behind the castle. And the castle has something against it.",
     "{PLAYER}. Das hat ja gedauert.\\pKeine Sorge, die zwei kommen nicht weit. Ihr Boot liegt hinter der Burg. Und die Burg hat etwas dagegen."),
    ('CastleGrowls', "PALOSSAND: Saaaand!\\pThe castle spreads its arms. Nobody gets past it!", "COLOSSAND: Saaaaand!\\pDie Burg breitet die Arme aus. An ihr kommt keiner vorbei!"),
    ('ThiefSand', "TEAM LICHT: The beach is looking at us! STELLA, do something! There's sand in my light!", "TEAM LICHT: Der Strand schaut uns an! STELLA, tu doch was! Ich habe Sand in der Lampe!"),
    ('CorvinPlan', "I'll take the one with the lamp, you take the other one.\\pHere, for your team. I don't need any excuses afterwards.", "Ich nehme den mit der Lampe, du nimmst die andere.\\pHier, für dein Team. Ich will hinterher keine Ausreden hören."),
    ('ThiefIntro', "The chart belongs to the light! And we don't let children in front of the sun!", "Die Karte gehört dem Licht! Und vor die Sonne lassen wir keine Kinder!"),
    ('ThiefDefeat', "Sunset…", "Sonnenuntergang…"),
    ('ThiefAfter', "TEAM LICHT: Then take your old rag! LUMEN has long since had a copy made!\\p…I wasn't supposed to say that.", "TEAM LICHT: Dann nehmt euren alten Lappen! LUMEN hat doch längst eine Kopie!\\p…Das sollte ich nicht sagen."),
    ('CorvinChart', "Flash and gone. But they dropped the chart.\\pMine was finished after two moves, by the way.", "Blitz und weg. Aber die Karte haben sie fallen lassen.\\pMeiner war übrigens nach zwei Zügen fertig."),
    ('CorvinThanks', "…The lighthouse. LINNEA told me what you did up there.\\pNot bad. I would have done it faster, but… not bad.\\pI'm bringing the chart to the LAB. Come along!",
     "…Der Leuchtturm. LINNEA hat mir erzählt, was du da oben gemacht hast.\\pNicht schlecht. Ich wäre schneller gewesen, aber… nicht schlecht.\\pIch bringe die Karte ins LABOR. Komm mit!"),
]

# ------------------------------------------------------------------ the pier: farewell

def pier_objects():
    return [obj(g, x, y, 'FACE_UP', s, 'FLAG_TEMP_HIDE_FAREWELL', ID[n]) for n, x, y, g, s, d, x2, y2 in WHO]


def pier_triggers(x0):
    return [dict(type='trigger', x=x, y=FIRST_ROW, elevation=3, var='VAR_CORALIA_NIGHT', var_value='3', script='@Farewell%d' % i) for i, x in enumerate(range(x0, x0 + 4))]


def pier_code(x0, y0):
    """x0, y0: where the map lies in the world; the player walks to the cell in front of CORVIN"""
    import lab
    say, move, WAIT, ME, UP, DOWN, LEFT, RIGHT = lab.say, lab.move, lab.WAIT, lab.ME, lab.UP, lab.DOWN, lab.LEFT, lab.RIGHT
    M_, L, C, D = (ID[n] for n in ('MOM', 'LINNEA', 'CORVIN', 'DAD'))
    places = ''.join('\tsetobjectxy%%s %s, %d, %d\n' % (ID[n], x2 - x0, y2 - y0) for n, x, y, g, s, d, x2, y2 in WHO)
    turn = ''.join('\tsetobjectmovementtype %s, MOVEMENT_TYPE_FACE_%s\n' % (ID[n], d) for n, x, y, g, s, d, x2, y2 in WHO)
    s = r'''
@@_EventScript_ShowFarewell::
	setflag FLAG_TEMP_HIDE_FAREWELL
	goto_if_lt VAR_CORALIA_TOWER, 14, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_BOAT
	goto_if_ge VAR_CORALIA_TOWER, 16, Common_EventScript_NopReturn
	goto_if_eq VAR_CORALIA_TOWER, 14, @@_EventScript_BeforeFarewell
	clearflag FLAG_TEMP_HIDE_FAREWELL
''' + places.replace('%s', 'perm') + turn + '''	return

@ the farewell comes in the morning after the last night (see stories.py)
@@_EventScript_BeforeFarewell::
	goto_if_ge VAR_CORALIA_NIGHT, 3, @@_EventScript_Morning
	goto_if_ge VAR_CORALIA_NIGHT, 1, @@_EventScript_ShowParty
	goto_if_ge VAR_CORALIA_BOAT, 2, @@_EventScript_ShowParty      @ see voyage.py
	return

@@_EventScript_Morning::
	clearflag FLAG_TEMP_HIDE_FAREWELL
	return
'''
    for i in range(4):
        d = 2 - i
        s += '\n@@_EventScript_Farewell%d::\n\tlockall\n' % i + (move(ME, *['walk_right' if d > 0 else 'walk_left'] * abs(d) + [DOWN]) + WAIT if d else '') + '\tgoto @@_EventScript_Farewell\n\tend\n'
    return s + '''
@@_EventScript_Farewell::
''' + move(ME, DOWN) + WAIT + say('MOM', 'MomPacked') + say('DAD', 'DadProud') + r'''	call @@_EventScript_MomGives
''' + say('LINNEA', 'LinneaReady') + '\tclosemessage\n\tplaybgm MUS_TM_ENC_CORVIN, FALSE\n' + move(C, 'walk_in_place_faster_down', 'delay_16', UP) + WAIT + say('CORVIN', 'CorvinStop', 'CorvinWhy') + '\tclosemessage\n' + lab.HEAL + say('CORVIN', 'CorvinGo') + r'''	closemessage
	trainerbattle_no_intro TRAINER_ISLE_CORVIN_3, @@_Text_CorvinDefeat
	lockall
''' + say('CORVIN', 'CorvinAfter') + move(L, RIGHT) + WAIT + say('LINNEA', 'LinneaHug') + move(C, LEFT) + WAIT + say('CORVIN', 'CorvinNoHug') + r'''	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	setvar VAR_CORALIA_TOWER, 15
	setvar VAR_CORALIA_NIGHT, 4
	fadescreen FADE_TO_BLACK
''' + places.replace('%s', '') + ''.join('\tturnobject %s, DIR_%s\n' % (ID[n], {'LEFT': 'WEST', 'RIGHT': 'EAST'}[d]) for n, x, y, g, s_, d, x2, y2 in WHO) + r'''	savebgm MUS_DUMMY
	fadedefaultbgm
	delay 20
	fadescreen FADE_FROM_BLACK
''' + say('MOM', 'MomGoodbye') + r'''	releaseall
	end

@@_EventScript_MomGives::
	goto_if_set FLAG_RECEIVED_MOM_COIN, Common_EventScript_NopReturn
''' + say('MOM', 'MomGives') + r'''	giveitem ITEM_AMULET_COIN
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_MOM_COIN
	return

@@_EventScript_Mom::
	lock
	faceplayer
	call @@_EventScript_MomGives
''' + say('MOM', 'MomGoodbye') + '\trelease\n\tend\n' + ''.join('\n@@_EventScript_%s::\n\tlock\n\tfaceplayer\n' % n + say(who, t) + '\trelease\n\tend\n' for n, who, t in (('Dad', 'DAD', 'DadGoodbye'), ('Linnea', 'LINNEA', 'LinneaBoat'), ('Corvin', 'CORVIN', 'CorvinBoat')))


PIER_TEXTS = [
    ('MomPacked', "There you are, my darling! LINNEA has told us everything. All of it! The lighthouse, the people in white…\\pI've packed you sandwiches for three days. And socks!",
     "Da bist du ja, mein Schatz! LINNEA hat uns alles erzählt. Wirklich alles! Der Leuchtturm, die Leute in Weiß…\\pIch habe dir Brote für drei Tage eingepackt. Und Socken!"),
    ('DadProud', "When I was your age, I stood on this very pier, too. My knees were shaking.\\pYours aren't. I'm proud of you, {PLAYER}.", "In deinem Alter stand ich auch auf diesem Steg. Mir haben die Knie geschlottert.\\pDeine schlottern nicht. Ich bin stolz auf dich, {PLAYER}."),
    ('MomGives', "And this has brought our family luck for ages. Let a POKéMON hold it, then you'll never go hungry!", "Und das hier bringt unserer Familie seit jeher Glück. Gib es einem POKéMON, dann musst du nie hungern!"),
    ('LinneaReady', "I have my pillow, my swimsuit and eleven kinds of biscuits. We can go!", "Ich habe mein Kissen, meinen Badeanzug und elf Sorten Kekse. Wir können los!"),
    ('CorvinStop', "Wait. Nobody boards this boat yet.", "Halt. Noch steigt hier niemand ein."),
    ('CorvinWhy', "Last night, you weren't afraid. I was. In the LAB, I lost. In MOSSGROVE, I lost. My team was right, my moves were right.\\pSo it has to be me. I don't want to take that over the sea with me, {PLAYER}!\\pBattle me one last time on this isle. Both of us at full strength!",
     "Heute Nacht hattest du keine Angst. Ich schon. Im LABOR habe ich verloren. In MOOSHAIN habe ich verloren. Mein Team stimmte, meine Züge stimmten.\\pAlso liegt es an mir. Und das will ich nicht mit übers Meer nehmen, {PLAYER}!\\pKämpf noch ein letztes Mal auf dieser Insel gegen mich. Beide in Bestform!"),
    ('CorvinGo', "No calculations today. Today I'm simply battling!", "Heute rechne ich nichts aus. Heute kämpfe ich einfach!"),
    ('CorvinDefeat', "…And yet that was my best battle.", "…Und trotzdem war das mein bester Kampf."),
    ('CorvinAfter', "Strange. I've lost, and I'm not even angry.\\pMy grandfather always said: “A rival is a friend who doesn't let you sleep.” I thought that was nonsense.",
     "Seltsam. Ich habe verloren und bin nicht einmal wütend.\\pMein Großvater sagte immer: “Ein Rivale ist ein Freund, der dich nicht schlafen lässt.” Ich hielt das für Unsinn."),
    ('LinneaHug', "CORVIN! Did you just say “friend”? Come here, I have to hug you!", "CORVIN! Hast du gerade “Freund” gesagt? Komm her, ich muss dich drücken!"),
    ('CorvinNoHug', "I was quoting! That was a quotation!", "Das war ein Zitat! Ich habe nur zitiert!"),
    ('MomGoodbye', "Write to us from time to time! And come home whenever you like. Your bed is always made.\\pThe sailor is waiting at the end of the pier!", "Schreib uns ab und zu! Und komm nach Hause, wann immer du magst. Dein Bett ist gemacht.\\pDer Seemann wartet am Ende vom Steg!"),
    ('DadGoodbye', "If the sea gets rough, look at the light behind you. It'll be burning for you every night.", "Wenn die See rau wird, schau zurück zum Licht. Es brennt jede Nacht für dich."),
    ('LinneaBoat', "Look, WINGULL are flying ahead of us! Come on, {PLAYER}, talk to the sailor!", "Schau, die WINGULL fliegen schon voraus! Los, {PLAYER}, sprich mit dem Seemann!"),
    ('CorvinBoat', "There's a GYM in PALMERA. I'll be the first one in, just so you know.", "In PALMERA gibt es eine ARENA. Ich gehe als Erster hinein, nur damit du es weißt."),
]
