"""Tourmaline: who lives on the north western corner of the mainland: the beach where the boat arrives and PALMERA with its nine huts. The world itself is in
   mainland_world.py. The GYM, the TRAINERS' SCHOOL and the roads to the south and to the east are still closed: see the signs and the barriers.
   Imported by routes.py. VAR_CORALIA_TOWER 15: on the way over the sea, 16: arrived"""
import os
import tm_shops
import mainland_world as land
from mainland_world import BEACH, TOWN, DOORS, SIGNS, FIGHTERS
from mapkit import *
import lab
import dream
import wild
import tide

HOUSES = ['Palmera_House%d' % i for i in range(1, 10)]
PC1, PC2, MART = 'Palmera_PokemonCenter_1F', 'Palmera_PokemonCenter_2F', 'Palmera_Mart'
IDS.update({BEACH: 'MAP_PALMERA_BEACH', TOWN: 'MAP_PALMERA'})
IDS.update({n: 'MAP_PALMERA_HOUSE%d' % (i + 1) for i, n in enumerate(HOUSES)})
IDS.update({PC1: 'MAP_PALMERA_POKEMON_CENTER_1F', PC2: 'MAP_PALMERA_POKEMON_CENTER_2F', MART: 'MAP_PALMERA_MART'})
MUSIC_BEACH, MUSIC_TOWN = 'MUS_TM_PALMERA_BEACH', 'MUS_TM_PALMERA'
px, py = land.PIER[:2]
LANDING = (px + 1, py + 6)                              # where the boat puts the player down
L, C = 'LOCALID_PALMERA_BEACH_LINNEA', 'LOCALID_PALMERA_BEACH_CORVIN'
FACE = {(1, 0): 'FACE_RIGHT', (-1, 0): 'FACE_LEFT', (0, 1): 'FACE_DOWN', (0, -1): 'FACE_UP'}


def beach(R, on):
    many, mon, fighter = R.many, R.mon, R.fighter
    gfx = dict(Leni='TUBER_F', Rico='SWIMMER_M', Marisol='BEAUTY', Pedro='FISHERMAN', Jaro='MAN_3')
    fx, fy = land.FIRE
    R.outdoor(BEACH, [
        obj('SAILOR', px + 2, py + 7, 'FACE_UP', '@Sailor', local='LOCALID_PALMERA_SAILOR'),
        obj('MR_BRINEYS_BOAT', px + land.PIER[2], py + 7, 'FACE_LEFT', '0x0', local='LOCALID_PALMERA_BOAT', z=1),
        obj('LINNEA', px + 1, py + 3, 'FACE_DOWN', '0x0', 'FLAG_TEMP_HIDE_LINNEA', L), obj('CORVIN', px + 2, py + 3, 'FACE_DOWN', '0x0', 'FLAG_TEMP_HIDE_CORVIN', C)] +
        [fighter(gfx[n], *c, FACE[d], '@' + n, s) for n, (c, d, s) in FIGHTERS.items()] + [
        obj('CAMPER', 15, 30, 'LOOK_AROUND', '@Lifeguard'),
        obj('LITTLE_BOY', 16, 19, 'FACE_LEFT', '@Boy'),
        obj('WOMAN_2', 30, 17, 'FACE_LEFT', '@Customer'),
        mon('SLOWPOKE', 24, 31, 'FACE_DOWN', '@Slowpoke'), mon('PELIPPER', 12, 25, 'LOOK_AROUND', '@Pelipper'),
        *tide.objects(),
        ball(10, 28, 'ITEM_BIG_PEARL', 'FLAG_ITEM_PALMERA_BEACH_1'), ball(37, 40, 'ITEM_NET_BALL', 'FLAG_ITEM_PALMERA_BEACH_2'), ball(36, 13, 'ITEM_MYSTIC_WATER', 'FLAG_ITEM_PALMERA_BEACH_3')], [
        sign(*SIGNS['pier'], '@SignPier'), sign(*SIGNS['beach'], '@SignBeach')] +
        many([(x, 16) for x in range(27, 31)], '@Stand') + many([(22, 18), (23, 18), (15, 31), (16, 31), (33, 14), (34, 14)], '@Lounger') + many([(14, 18), (15, 18)], '@Castle') +
        many([(21, 30), (22, 30), (23, 30)], '@Canoe') + many([(fx, fy), (fx - 1, fy), (fx + 1, fy)], '@Fire'),
        coords=tide.triggers(on[3]), section='MAPSEC_PALMERA_BEACH', music=MUSIC_BEACH, on=on)
    say, move, WAIT, ME = lab.say, lab.move, lab.WAIT, lab.ME
    away = ['walk_up'] * 7
    x0, y0 = R.mw.MAPS[R.SOUTH][:2]
    sail = ''.join('\tcall_if_eq VAR_CORALIA_BOAT, %d, @@_EventScript_Sail%d\n' % (i, i) for i in (2, 3, 4))
    arrival = '''
@@_EventScript_Arrival::
	lockall
	delay 30
''' + move(L, 'jump_in_place_down', 'delay_16') + WAIT + say('LINNEA', 'LinneaArrived') + say('CORVIN', 'CorvinArrived') + sail + '''	closemessage
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	delay 20
	fadescreen FADE_FROM_WHITE
	setspeaker SP_NAME_NONE
	msgbox @@_Text_Scream, MSGBOX_DEFAULT
''' + say('LINNEA', 'LinneaFlash') + '\tclosemessage\n' + \
        move(L, *['walk_fast_up'] * 7) + '\tdelay 40\n' + say('CORVIN', 'CorvinFlash') + '\tclosemessage\n' + move(C, *away) + WAIT + '''	removeobject %s
	removeobject %s
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_CORVIN
	setvar VAR_CORALIA_TOWER, 16
''' + tide.CONTINUE + '''	releaseall
	end
'''
    arrival = arrival.replace('%s', L, 1).replace('%s', C, 1)
    write_scripts(BEACH, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, @@_OnFrame
	.byte 0

@@_OnTransition:
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_CORVIN
	call_if_eq VAR_CORALIA_TOWER, 15, @@_EventScript_ShowRivals
''' + tide.TRANSITION + r'''	end

@@_EventScript_ShowRivals::
	clearflag FLAG_TEMP_HIDE_LINNEA
	clearflag FLAG_TEMP_HIDE_CORVIN
	return

@@_OnFrame:
	map_script_2 VAR_CORALIA_TOWER, 15, @@_EventScript_Arrival
''' + tide.FRAMES + r'''	.2byte 0
''' + arrival + ''.join('\n@@_EventScript_Sail%d::\n' % i + say('LINNEA', 'Sail%d' % i) + '\treturn\n' for i in (2, 3, 4)) + tide.code() + lab.movements() + r'''
@@_EventScript_Sailor::
	lock
	faceplayer
	goto_if_eq VAR_PALMERA_STORY, 3, @@_EventScript_SailorNight
	msgbox @@_Text_BackHome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_StayHere
	msgbox @@_Text_AllAboard, MSGBOX_DEFAULT
	closemessage
	call CoraliaIsle_EventScript_ShipSounds
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, %d
	setvar VAR_0x8006, %d
	special Tourmaline_StartCrossing
	waitstate
	end

@@_EventScript_SailorNight::
	msgbox @@_Text_SailorNight, MSGBOX_DEFAULT
	release
	end

@@_EventScript_StayHere::
	msgbox @@_Text_StayHere, MSGBOX_DEFAULT
	release
	end

@@_EventScript_Lounger::
	lockall
	msgbox CoraliaIsle_SouthBeach_Text_LieDown, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_NoRest
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox CoraliaIsle_SouthBeach_Text_Rested, MSGBOX_DEFAULT
@@_EventScript_NoRest::
	releaseall
	end
''' % (R.mw.PIER[0] + 1 - x0, R.mw.PIER[1] + 6 - y0) + ''.join(battle(R, n) for n in FIGHTERS if n != 'Pedro') + R.angler('Pedro', 'PEDRO', 'GOOD').replace('TRAINER_ISLE_', 'TRAINER_PALMERA_') + R.shop('Stand', ('FRESH_WATER', 'SODA_POP', 'LEMONADE', 'MOOMOO_MILK', 'CASTELIACONE'), False) +
        R.talk('Lifeguard', 'Boy', 'Customer') + R.cry('Slowpoke', 'SLOWPOKE') + R.cry('Pelipper', 'PELIPPER') + R.read('SignPier', 'SignBeach', 'Castle', 'Canoe', 'Fire'), tide.TEXTS + [
        ('SailorNight', "At night, with that sea? Not for all the pearls in the world!", "Nachts, bei der See? Nicht für alle Perlen der Welt!"),
        ('Sail2', "Look, the people on the beach are waving! They're pointing at our flower!", "Schaut, die Leute am Strand winken! Sie zeigen auf unsere Blume!"),
        ('Sail3', "Look, the people on the beach are waving! They're pointing at our star!", "Schaut, die Leute am Strand winken! Sie zeigen auf unseren Stern!"),
        ('Sail4', "Look, the people on the beach are waving! They're pointing at our lighthouse!", "Schaut, die Leute am Strand winken! Sie zeigen auf unseren Leuchtturm!"),
        ('LinneaArrived', "Land ho! {PLAYER}, that's it! The mainland of ETERNIA!\\pSmell that! Salt, coconut and… fried noodles!", "Land in Sicht! {PLAYER}, das ist es! Das Festland von ETERNIA!\\pRiech mal! Salz, Kokosnuss und… gebratene Nudeln!"),
        ('CorvinArrived', "The village behind the beach is PALMERA. According to my notes, it has the second GYM.\\pAnd according to my notes, LINNEA was seasick for exactly forty minutes.",
         "Das Dorf hinter dem Strand ist PALMERA. Laut meinen Notizen steht dort die zweite ARENA.\\pUnd laut meinen Notizen war LINNEA genau vierzig Minuten lang seekrank."),
        ('LinneaRace', "World-famous noodles? Then what are we waiting for?!\\pThe last one at the GYM pays for the noodles!", "Weltberühmte Nudeln? Worauf warten wir dann noch?!\\pWer als Letzter an der ARENA ist, zahlt die Nudeln!"),
        ('CorvinSighs', "…I don't race.\\p…But I'm certainly not paying for the noodles, either.", "…Ich mache kein Wettrennen.\\p…Aber die Nudeln zahle ich ganz sicher auch nicht."),
        ('BackHome', "Ahoy, {PLAYER}! Are you homesick?\\pShall I take you back to CORALIA ISLE?", "Ahoi, {PLAYER}! Hast du Heimweh?\\pSoll ich dich zurück zur INSEL CORALIA bringen?"),
        ('AllAboard', "All aboard! Cast off!", "Alle Mann an Bord! Leinen los!"),
        ('StayHere', "All right. The boat stays here.", "Alles klar. Das Boot bleibt hier."),
        ('LeniIntro', "This is my beach! Whoever wants to cross it has to battle!", "Das ist mein Strand! Wer drüber will, muss kämpfen!"),
        ('LeniDefeat', "Boo! You trampled my castle!", "Buh! Du hast meine Burg zertrampelt!"),
        ('LeniAfter', "Okay, you may use my beach. But only the left half!", "Na gut, du darfst meinen Strand benutzen. Aber nur die linke Hälfte!"),
        ('RicoIntro', "I swam here from CORALIA ISLE! And I still have breath for a battle!", "Ich bin von der INSEL CORALIA hergeschwommen! Und für einen Kampf reicht die Puste auch noch!"),
        ('RicoDefeat', "…Now I'm out of breath.", "…Jetzt ist die Puste weg."),
        ('RicoAfter', "Next time I'll take the boat. Don't tell anyone!", "Nächstes Mal nehme ich das Boot. Verrat es bloß keinem!"),
        ('MarisolIntro', "I dance with my POKéMON at every sunset. You're a bit early, but let's dance!", "Ich tanze bei jedem Sonnenuntergang mit meinen POKéMON. Du bist etwas früh dran, aber bitte, tanzen wir!"),
        ('MarisolDefeat', "You're stepping on my toes!", "Du trittst mir auf die Füße!"),
        ('MarisolAfter', "ORICORIO changes its dance with every nectar. Mine likes the fiery one best.", "CHOREOGEL tanzt mit jedem Nektar anders. Meins mag den feurigen am liebsten."),
        ('PedroIntro', "Everything that bites here is poisonous, armed or a dragon. Want to see?", "Was hier anbeißt, ist giftig, bewaffnet oder ein Drache. Willst du mal sehen?"),
        ('PedroDefeat', "And you're a big fish, too!", "Und du bist auch ein dicker Fisch!"),
        ('PedroRod', "Whoever reels ME in has earned something better than a stick with a string. Here, my good one! It gets deeper down.", "Wer MICH an Land zieht, hat etwas Besseres verdient als einen Stock mit Schnur. Hier, meine gute! Damit kommst du tiefer."),
        ('PedroAfter', "In the evening we light the fire and I tell them how big it was. It gets bigger every evening.", "Abends machen wir Feuer, und ich erzähle, wie groß er war. Er wird jeden Abend größer."),
        ('JaroIntro', "On your way to the GYM? Then you have to get past me first. I've been training here for weeks!", "Du willst zur ARENA? Dann musst du erst an mir vorbei. Ich trainiere hier seit Wochen!"),
        ('JaroDefeat', "Weeks! All those weeks!", "Wochen! All die Wochen!"),
        ('JaroAfter', "Doesn't matter. The GYM is closed at the moment, anyway. I have time to get better!", "Macht nichts. Die ARENA hat im Moment sowieso zu. Da bleibt mir Zeit, besser zu werden!"),
        ('Lifeguard', "You can see the lighthouse of CORALIA from up there at night. It's been burning brightly again since yesterday!", "Nachts sieht man von da oben den Leuchtturm von CORALIA. Seit gestern brennt er wieder richtig hell!"),
        ('Boy', "I'm digging for a treasure! So far I've found: a spoon, a KRABBY, the same KRABBY again.", "Ich grabe nach einem Schatz! Bis jetzt habe ich gefunden: einen Löffel, ein KRABBY, noch mal dasselbe KRABBY."),
        ('Customer', "In the tall grass between the dunes, POKéMON are roaming that you won't find on your isle!", "Im hohen Gras zwischen den Dünen streifen POKéMON herum, die es auf eurer Insel nicht gibt!"),
        ('Slowpoke', "SLOWPOKE: …\\p…\\p…Slow?", "FLEGMON: …\\p…\\p…Fleg?"),
        ('Pelipper', "PELIPPER: Peliii!\\pSomething is moving inside its beak.", "PELIPPER: Peliii!\\pIn seinem Schnabel bewegt sich etwas."),
        ('Stand', "Ice cream and cold drinks! What would you like?", "Eis und kalte Getränke! Was darf es denn sein?"),
        ('SignPier', "PIER OF PALMERA\\pBoats to CORALIA ISLE", "STEG VON PALMERA\\pBoote zur INSEL CORALIA"),
        ('SignBeach', "PALMERA BEACH\\pEAST: PALMERA", "PALMERA-STRAND\\pOSTEN: PALMERA"),
        ('Castle', "A sand castle with a tiny flag. On it, it says: “LENI's castle! Hands off!”", "Eine Sandburg mit einer winzigen Fahne. Darauf steht: “LENIS Burg! Finger weg!”"),
        ('Canoe', "A canoe, carved from a single trunk. Yellow shells shine along its side.", "Ein Kanu, aus einem einzigen Stamm geschnitzt. An der Seite leuchten gelbe Muscheln."),
        ('Fire', "The ashes are still warm. It smells of grilled fish.", "Die Asche ist noch warm. Es riecht nach gegrilltem Fisch."),
    ])


def battle(R, n):
    return R.battle(n, n.upper()).replace('TRAINER_ISLE_', 'TRAINER_PALMERA_')


def town(R, on):
    many, mon = R.many, R.mon
    D = DOORS
    order = ['center', 'mart'] + ['house%d' % i for i in range(1, 10)]
    inside = [PC1, MART] + HOUSES
    ex, ey = land.EAST
    sx, sy = land.SOUTH
    fountain = [(x, y) for y in (24, 25, 26) for x in (64, 65, 66) if (x, y) != (65, 25)]
    R.outdoor(TOWN, [
        obj('LINNEA', 69, 20, 'FACE_RIGHT', '@Linnea', 'FLAG_TEMP_HIDE_LINNEA'), obj('CORVIN', 72, 20, 'FACE_LEFT', '@Corvin', 'FLAG_TEMP_HIDE_LINNEA'),
        obj('HIKER', ex - 1, ey, 'FACE_LEFT', '@EastWorker'), obj('MAN_5', sx, sy - 1, 'FACE_UP', '@SouthWorker'),
        obj('OLD_WOMAN', 54, 31, 'WANDER_LEFT_AND_RIGHT', '@Granny', rx=2), obj('LITTLE_GIRL', 61, 27, 'LOOK_AROUND', '@Girl'), obj('SCHOOL_KID_M', 78, 30, 'FACE_UP', '@Pupil'),
        obj('WOMAN_5', 57, 41, 'WANDER_AROUND', '@Woman', rx=2, ry=1), obj('POKEFAN_M', 73, 40, 'LOOK_AROUND', '@Man'),
        mon('COMFEY', 68, 28, 'WANDER_AROUND', '@Comfey', 1, 1), mon('PIKIPEK', 83, 22, 'LOOK_AROUND', '@Pikipek'),
        R.light(60, 23), R.light(70, 27), R.light(60, 33), R.light(66, 33),
        ball(84, 14, 'ITEM_HEART_SCALE', 'FLAG_ITEM_PALMERA_1'), ball(47, 43, 'ITEM_SUPER_POTION', 'FLAG_ITEM_PALMERA_2')], [
        sign(*SIGNS['village'], '@SignVillage'), sign(*SIGNS['arena'], '@SignArena'), sign(*SIGNS['school'], '@SignSchool'), sign(*SIGNS['south'], '@SignSouth'), sign(*SIGNS['east'], '@SignEast'), sign(*land.SCHOOL, '@School')] +
        many(land.GATE, '@Gate') + many(fountain, '@Fountain') + many([(sx, sy), (sx + 1, sy)], '@South') + many([(ex, ey), (ex, ey + 1)], '@East'),
        [warp(*D[n], m, 0) for n, m in zip(order, inside)], section='MAPSEC_PALMERA', music=MUSIC_TOWN, kind='TOWN', on=on)
    say = lab.say
    write_scripts(TOWN, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	.byte 0

@@_OnTransition:
	setflag FLAG_VISITED_PALMERA
	call_if_le VAR_PALMERA_STORY, 1, @@_EventScript_StillOnTheBeach
	end

@ they are with KAIA (see tide.py)
@@_EventScript_StillOnTheBeach::
	setflag FLAG_TEMP_HIDE_LINNEA
	return
''' + ''.join('\n@@_EventScript_%s::\n\tlock\n\tfaceplayer\n' % n.title() + (dream.GIVE_BAND if n == 'LINNEA' else '') + say(n, n.title()) + '\tclosemessage\n\tapplymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection\n\twaitmovement 0\n\trelease\n\tend\n' for n in ('LINNEA', 'CORVIN')) +
        R.talk('EastWorker', 'SouthWorker', 'Granny', 'Girl', 'Pupil', 'Woman', 'Man') + R.cry('Comfey', 'COMFEY') + R.cry('Pikipek', 'PIKIPEK') +
        R.read('SignVillage', 'SignArena', 'SignSchool', 'SignSouth', 'SignEast', 'School', 'Gate', 'Fountain', 'South', 'East'), [
        ('Linnea', "I was first! And what do I get for it? A closed door!\\pThe GYM is under water, it says. Under water! Do you think that's part of it?\\pI'm going to look at every single hut first. They're made of palm leaves, {PLAYER}! Palm leaves!",
         "Ich war Erste! Und was habe ich davon? Eine verschlossene Tür!\\pDie ARENA steht unter Wasser, heißt es. Unter Wasser! Ob das so gehört?\\pIch schaue mir erst mal jede einzelne Hütte an. Die sind aus Palmblättern, {PLAYER}! Aus Palmblättern!"),
        ('Corvin', "Closed. I planned for everything: tactics, order, weather. Not for a padlock.\\pI'll use the time and train on the beach. You should do the same.\\p…And yes, I paid for the noodles.",
         "Geschlossen. Ich hatte alles eingeplant: Taktik, Reihenfolge, Wetter. Nur kein Vorhängeschloss.\\pIch nutze die Zeit und trainiere am Strand. Das solltest du auch tun.\\p…Und ja, ich habe die Nudeln bezahlt."),
        ('EastWorker', "Stop! The road to the east is closed. Last night's storm has knocked the trees over like matches.\\pWe're clearing them away. It'll take a while yet!", "Halt! Der Weg nach Osten ist gesperrt. Der Sturm letzte Nacht hat die Bäume umgeknickt wie Streichhölzer.\\pWir räumen schon auf. Aber das dauert noch!"),
        ('SouthWorker', "No way through to the south. The bridge has been washed away!\\pUntil the new one is finished, everybody stays in PALMERA. There are worse things!", "Nach Süden geht es nicht weiter. Die Brücke ist weggespült!\\pBis die neue steht, bleiben alle in PALMERA. Es gibt Schlimmeres!"),
        ('Granny', "Nine huts, nine families. We rethatch the roofs together every spring. One hut a day, and on the tenth day we have a feast!", "Neun Hütten, neun Familien. Jedes Frühjahr decken wir gemeinsam die Dächer neu. Jeden Tag eine Hütte, und am zehnten Tag wird gefeiert!"),
        ('Girl', "The people in white were here, too! They asked where the sun rises the brightest.\\pI said: “In the east.” They really wrote that down!", "Die Leute in Weiß waren auch hier! Sie haben gefragt, wo die Sonne am hellsten aufgeht.\\pIch habe gesagt: “Im Osten.” Das haben die wirklich aufgeschrieben!"),
        ('Pupil', "The TRAINERS' SCHOOL is still closed. Holidays!\\p…I'm only standing here to make sure it stays that way.", "Die TRAINERSCHULE hat noch zu. Ferien!\\p…Ich stehe nur hier, um sicherzugehen, dass das so bleibt."),
        ('Woman', "In a hammock, you sleep like on the waves. You just mustn't turn over!", "In der Hängematte schläft man wie auf den Wellen. Nur umdrehen darf man sich nicht!"),
        ('Man', "When the torches burn in the evening, the whole village smells of coconut oil. I wouldn't want to live anywhere else!", "Wenn abends die Fackeln brennen, riecht das ganze Dorf nach Kokosöl. Ich möchte nirgendwo sonst wohnen!"),
        ('Comfey', "COMFEY: Fiii!\\pIt puts a flower behind your ear.", "CURELEI: Leiii!\\pEs steckt dir eine Blüte hinters Ohr."),
        ('Pikipek', "PIKIPEK: Pek-pek-pek!\\pIt's knocking on the barrier as if it wanted to come in.", "PEPPECK: Peck-peck-peck!\\pEs klopft überall an, als wollte es hereingebeten werden."),
        ('SignVillage', "PALMERA\\p“Nine huts, one sea, no worries.”", "PALMERA\\p“Neun Hütten, ein Meer, keine Sorgen.”"),
        ('SignArena', "POKéMON GYM OF PALMERA\\p“Closed! The tide was higher than our doorstep. We're still pumping.”", "POKéMON-ARENA VON PALMERA\\p“Geschlossen! Die Flut war höher als unsere Türschwelle. Wir pumpen noch.”"),
        ('SignSchool', "TRAINERS' SCHOOL\\p“Closed for the holidays. Enjoy the sea!”", "TRAINERSCHULE\\p“Ferien! Genießt das Meer!”"),
        ('SignSouth', "SOUTH: closed\\p“Bridge washed away”", "SÜDEN: gesperrt\\p“Brücke weggespült”"),
        ('SignEast', "EAST: closed\\p“Storm damage”", "OSTEN: gesperrt\\p“Sturmschäden”"),
        ('School', "A wooden bar lies across the door. Through the window, you can see chairs on the tables.", "Vor der Tür liegt ein Holzbalken. Durchs Fenster sieht man Stühle auf den Tischen stehen."),
        ('Gate', "A big padlock hangs on the door. Something gurgles behind it.\\pThe GYM isn't open yet.", "An der Tür hängt ein dickes Vorhängeschloss. Dahinter gluckert es.\\pDie ARENA hat noch nicht geöffnet."),
        ('Fountain', "Fresh water from the hills. Somebody has let flowers float in it.", "Frisches Wasser aus den Hügeln. Jemand hat Blüten darin schwimmen lassen."),
        ('South', "The road is closed.", "Die Straße ist gesperrt."), ('East', "The road is closed.", "Die Straße ist gesperrt."),
    ])


# whatever EEVEE and others need to evolve
STONES = ('FIRE_STONE', 'WATER_STONE', 'THUNDER_STONE', 'LEAF_STONE', 'ICE_STONE', 'DUSK_STONE', 'METAL_COAT', 'DRAGON_SCALE',
          'HARD_STONE', 'SOFT_SAND', 'SILVER_POWDER', 'BLACK_SLUDGE', 'THROAT_SPRAY', 'SHARP_BEAK')
COLLECTOR = '''
@@_EventScript_Collector::
	lock
	faceplayer
	msgbox @@_Text_Collector, MSGBOX_DEFAULT
	goto @@_EventScript_Stones
	end
'''


def rooms(R):
    many, mon, talk, cry, present = R.many, R.mon, R.talk, R.cry, R.present
    INSIDE = dict(section='MAPSEC_PALMERA')
    write_map(PC1, 'LAYOUT_TM_GROVE_CENTER', [warp(7, 9, TOWN, 0), warp(6, 9, TOWN, 0), warp(12, 1, PC2, 0)], [
        obj('NURSE', 7, 2, 'FACE_DOWN', '@Nurse', local='LOCALID_PALMERA_NURSE'),
        obj('SWIMMER_F', 2, 3, 'FACE_UP', '@Swimmer'), obj('POKEFAN_F', 10, 6, 'FACE_RIGHT', '@Fan')],
              [sign(10, 1, 'EventScript_PC')] + many([(1, 2), (2, 2)], '@Fireplace') + many([(11, 6), (12, 6), (13, 6), (11, 7)], 'Mossgrove_PokemonCenter_1F_EventScript_Planter'), music='MUS_POKE_CENTER', **INSIDE)
    write_scripts(PC1, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

@@_OnTransition:
	setrespawn HEAL_LOCATION_PALMERA
	end

@@_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_PALMERA_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end
''' + talk('Swimmer', 'Fan') + R.read('Fireplace'), [
        ('Swimmer', "A fireplace at the beach? You wouldn't believe how cold you are after three hours in the sea!", "Ein Kamin am Strand? Du glaubst gar nicht, wie kalt einem nach drei Stunden im Meer ist!"),
        ('Fan', "The carpenters came from MOSSGROVE, across the sea. That's why it smells of the forest in here!", "Die Zimmerleute kamen übers Meer aus MOOSHAIN. Darum riecht es hier drin nach Wald!"),
        ('Fireplace', "Wet swimming trunks are drying above the fire.", "Über dem Feuer trocknen nasse Badehosen.")])
    raw = open('dev_scripts/tourmaline/island/pokemon_center_2f.json').read().replace('@TOWN@', 'PALMERA').replace('@Town@', 'Palmera')
    os.makedirs(M + PC2, exist_ok=True)
    open(M + PC2 + '/map.json', 'w').write(raw)
    write_scripts(PC2, open(M + 'Mossgrove_PokemonCenter_2F/scripts.inc').read().replace('Mossgrove_PokemonCenter_2F', '@@'), [])
    write_map(MART, 'LAYOUT_TM_GROVE_MART', [warp(3, 8, TOWN, 1), warp(4, 8, TOWN, 1)], [
        obj('MART_EMPLOYEE', 1, 3, 'FACE_RIGHT', '@Clerk'), obj('TUBER_M', 5, 5, 'FACE_RIGHT', '@Tuber'), obj('GIRL_3', 9, 4, 'WANDER_UP_AND_DOWN', '@Girl', ry=1),
        obj('SCIENTIST_1', 8, 7, 'FACE_UP', '@TmFists'), obj('SCIENTIST_2', 10, 7, 'FACE_UP', '@TmMinds')],
              many([(x, 2) for x in range(6, 12)] + [(6, 5), (7, 5), (8, 5)], '@Shelf') + many([(11, y) for y in (4, 5, 6)], '@Barrel'), music='MUS_POKE_MART', **INSIDE)
    write_scripts(MART, '\n@@_MapScripts::\n\t.byte 0\n' + R.shop('Clerk', ('POKE_BALL', 'GREAT_BALL', 'NET_BALL', 'DIVE_BALL', 'POTION', 'SUPER_POTION', 'ANTIDOTE', 'PARALYZE_HEAL', 'AWAKENING', 'BURN_HEAL', 'ICE_HEAL', 'REVIVE', 'REPEL', 'SUPER_REPEL', 'ESCAPE_ROPE', 'WISHING_PIECE'))
                  .replace('@@_Text_Clerk', 'gText_HowMayIServeYou') + R.shop('TmFists', tm_shops.items(tm_shops.PALMERA_1)) + R.shop('TmMinds', tm_shops.items(tm_shops.PALMERA_2)) + talk('Tuber', 'Girl') + R.read('Shelf', 'Barrel'), [
        ('TmFists', "Claws, fists, teeth! I sell TMs for POKéMON that like to get close.", "Krallen, Fäuste, Zähne! Ich verkaufe TMs für POKéMON, die gern nah rangehen."),
        ('TmMinds', "Beams, blasts and clever tricks: my TMs are for POKéMON with brains.", "Strahlen, Explosionen und schlaue Tricks: Meine TMs sind für POKéMON mit Köpfchen."),
        ('Shelf', "Sun cream, NET BALLS, more sun cream.", "Sonnencreme, NETZBÄLLE, noch mehr Sonnencreme."),
        ('Barrel', "A barrel full of fruit. It smells of holidays.", "Ein Fass voller Früchte. Es duftet nach Ferien."),
        ('Tuber', "NET BALLS are best for WATER and BUG POKéMON. I tried it on my brother, too. It doesn't work.", "NETZBÄLLE sind am besten für WASSER- und KÄFER-POKéMON. Bei meinem Bruder habe ich es auch probiert. Klappt nicht."),
        ('Girl', "Everybody is buying supplies for the big journey. And then the roads are closed!", "Alle kaufen Proviant für die große Reise. Und dann sind die Straßen gesperrt!")])

    def house(i, room, objects, code, texts):
        n = HOUSES[i - 1]
        write_map(n, 'LAYOUT_TM_PALM_HUT%d' % room, [warp(3, 7, TOWN, i + 1), warp(4, 7, TOWN, i + 1)], objects, **INSIDE, music='MUS_TM_PALMERA_HOME')
        write_scripts(n, '\n@@_MapScripts::\n\t.byte 0\n' + code, texts)
    house(1, 1, [obj('WOMAN_4', 2, 4, 'FACE_RIGHT', '@Mother'), obj('LITTLE_BOY', 6, 6, 'LOOK_AROUND', '@Child')], talk('Mother', 'Child'), [
        ('Mother', "Welcome to PALMERA! Our door is always open. Well… it doesn't have a lock.", "Willkommen in PALMERA! Unsere Tür steht immer offen. Na ja… sie hat gar kein Schloss."),
        ('Child', "When it rains, it drips exactly onto my brother's bed. I chose mine first!", "Wenn es regnet, tropft es genau auf das Bett von meinem Bruder. Ich durfte mir meins zuerst aussuchen!")])
    house(2, 2, [obj('FISHERMAN', 4, 4, 'FACE_DOWN', '@Fisher'), mon('CRABRAWLER', 6, 5, 'LOOK_AROUND', '@Crab')], present('Fisher', 'FLAG_RECEIVED_PALMERA_1', 'ITEM_SHELL_BELL', 1) + cry('Crab', 'CRABRAWLER'), [
        ('Fisher', "You came from CORALIA ISLE, across the open sea? Respect!\\pI made this out of the shells from my nets. It's for you!", "Du kommst von der INSEL CORALIA, übers offene Meer? Respekt!\\pDas hier habe ich aus den Muscheln in meinen Netzen gemacht. Für dich!"),
        ('FisherAfter', "If a POKéMON holds the SHELL BELL, it recovers a little whenever it lands a hit.", "Trägt ein POKéMON die MUSCHELGLOCKE, erholt es sich ein wenig, sobald es einen Treffer landet."),
        ('Crab', "CRABRAWLER: Krraa!\\pIt's shadow-boxing with the barrel. The barrel is winning.", "KRABBOX: Krraa!\\pEs übt Boxen gegen das Fass. Das Fass gewinnt.")])
    house(3, 3, [obj('BOY_2', 5, 6, 'FACE_LEFT', '@Surfer'), obj('GIRL_2', 2, 4, 'FACE_UP', '@Waxing')], talk('Surfer', 'Waxing'), [
        ('Surfer', "Red for small waves, green for big ones. And blue for the ones we only talk about.", "Rot für kleine Wellen, Grün für große. Und Blau für die, von denen wir nur erzählen."),
        ('Waxing', "I'm waxing the boards. He's “thinking about the sea”. That's how we divide our work.", "Ich wachse die Bretter. Er “denkt übers Meer nach”. So teilen wir uns die Arbeit.")])
    house(4, 1, [obj('EXPERT_M', 2, 5, 'FACE_RIGHT', '@Sage'), mon('SLOWPOKE', 7, 5, 'FACE_LEFT', '@Slowpoke')], present('Sage', 'FLAG_RECEIVED_PALMERA_2', 'ITEM_KINGS_ROCK', 1) + cry('Slowpoke', 'SLOWPOKE'), [
        ('Sage', "Can you hear that? No? That's just it. Silence!\\pYou young people are always in a hurry. Whoever goes slowly finds things like this one here. Take it!", "Hörst du das? Nein? Eben. Stille!\\pIhr jungen Leute habt es immer eilig. Wer langsam geht, findet so etwas wie das hier. Nimm es ruhig!"),
        ('SageAfter', "SLOWPOKE sat on that stone for a whole year. If it wears it while growing, something royal happens.", "Auf dem Stein hat FLEGMON ein ganzes Jahr gesessen. Trägt es ihn beim Trainieren, passiert etwas Königliches."),
        ('Slowpoke', "SLOWPOKE has been about to yawn since this morning.", "FLEGMON will schon seit heute Morgen gähnen.")])
    house(5, 2, [obj('COOK', 4, 5, 'LOOK_AROUND', '@Cook'), obj('FAT_MAN', 7, 5, 'FACE_LEFT', '@Guest')], talk('Cook', 'Guest'), [
        ('Cook', "Fried noodles with coconut, the best on the whole coast! A boy with notes has just paid for three portions. He looked rather grumpy.", "Gebratene Nudeln mit Kokos, die besten an der ganzen Küste! Gerade hat ein Junge mit Notizen drei Portionen bezahlt. Er sah ziemlich griesgrämig aus."),
        ('Guest', "I only wanted to try them. That was four plates ago.", "Ich wollte nur mal probieren. Das war vor vier Tellern.")])
    house(6, 3, [obj('MANIAC', 5, 6, 'FACE_RIGHT', '@Collector'), obj('TWIN', 2, 4, 'LOOK_AROUND', '@Twin')], COLLECTOR + R.shop('Stones', STONES).replace('@@_Text_Stones', '@@_Text_CollectorOffer') + talk('Twin'), [
        ('CollectorOffer', "But I'll sell some to a real TRAINER. Even an EEVEE could make eighteen different things out of them!", "Aber einem richtigen TRAINER verkaufe ich welche. Allein ein EVOLI könnte achtzehn verschiedene Sachen daraus machen!"),
        ('Collector', "I collect stones that react to POKéMON. The day before yesterday, a man wanted to buy all of them. “For the eternal light”, he said.\\pI threw him out!", "Ich sammle Steine, die auf POKéMON reagieren. Vorgestern wollte mir ein Mann alle abkaufen. “Für das ewige Licht”, hat er gesagt.\\pRausgeworfen habe ich ihn!"),
        ('Twin', "Dad's stones hum at night. I hum along!", "Papas Steine summen nachts. Ich summe mit!")])
    house(7, 1, [obj('OLD_MAN', 2, 4, 'FACE_RIGHT', '@Roofer'), obj('MAN_1', 6, 6, 'FACE_UP', '@Son')], talk('Roofer', 'Son'), [
        ('Roofer', "Eighty palm leaves to a square, tied with a double knot. My roofs withstand every storm!", "Achtzig Palmblätter auf den Quadratmeter, mit doppeltem Knoten. Meine Dächer halten jedem Sturm stand!"),
        ('Son', "Every storm except last night's. But we don't mention that.", "Jedem Sturm bis auf den von letzter Nacht. Aber darüber sprechen wir nicht.")])
    house(8, 3, [obj('BLACK_BELT', 2, 5, 'FACE_UP', '@Belt'), mon('BUIZEL', 6, 4, 'WANDER_AROUND', '@Buizel', 1, 1)], present('Belt', 'FLAG_RECEIVED_PALMERA_3', 'ITEM_RARE_CANDY', 2) + cry('Buizel', 'BUIZEL'), [
        ('Belt', "A hundred push-ups on the surfboard, every morning! In the surf!\\pYou want to challenge the GYM? Then you'll need this!", "Hundert Liegestütze auf dem Surfbrett, jeden Morgen! In der Brandung!\\pDu willst die ARENA herausfordern? Dann brauchst du das hier!"),
        ('BeltAfter', "I've never eaten one of those myself. That would be cheating!", "Selbst habe ich so eins noch nie gegessen. Das wäre ja geschummelt!"),
        ('Buizel', "BUIZEL: Bui-bui!\\pIts tails spin like a propeller.", "BAMELIN: Bam-bam!\\pSeine Schweife drehen sich wie ein Propeller.")])
    house(9, 2, [obj('SAILOR', 4, 4, 'FACE_DOWN', '@Sailor'), obj('OLD_WOMAN', 6, 5, 'FACE_LEFT', '@Wife')], talk('Sailor', 'Wife'), [
        ('Sailor', "To the south, the big rainforest begins. To the east, the hills. ETERNIA is much bigger than you'd think from the sea!", "Im Süden beginnt der große Regenwald. Im Osten kommen die Hügel. ETERNIA ist viel größer, als man vom Meer aus denkt!"),
        ('Wife', "He's been telling every guest about his travels for forty years. I know them all by heart. And I still like listening.", "Seit vierzig Jahren erzählt er jedem Gast von seinen Reisen. Ich kenne alle auswendig. Und höre trotzdem gern zu.")])


def write(R):
    w = land.main()
    walk, far = w.check()
    on = land.mw, w, far, walk
    if any(c[0] > tide.GATE_X for c in w.reach((14, 41), closed={(t['x'], t['y']) for t in tide.triggers(walk)})):
        R.problems.append('there is a way past KAIA')
    beach(R, on)
    town(R, on)
    rooms(R)
    wild.write()
