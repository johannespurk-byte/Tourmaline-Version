"""Tourmaline: the last night on CORALIA ISLE and the small stories between the big ones. Imported by routes.py, make_maps.py, lighthouse.py and finale.py.

   THE LAST NIGHT (main story): VAR_CORALIA_TOWER is 14 and VAR_CORALIA_NIGHT counts:
     0: the whole isle celebrates at the camp fire. LINNEA stands there by day and takes the player to the night (a map of its own with the same land),
     1: only the three friends are left: the dream, TEAM ETERNITY and CALYREX, 2: wakes up in the own bed, 3: everybody waits at the pier, 4: CORVIN is beaten
   KEEPER'S LOG: four pages of the first keeper lie on the isle, OLE collects them.   SKITTY has run away from the village to the INLAND PATH.
   KRABBY RACE: once a day on the southern beach.   RABAN, the grandfather of CORVIN, carves in MOSSGROVE and battles after the first badge."""
from mapkit import *
import dream
import voyage
import quests

NIGHT = 'CoraliaIsle_NightBeach'
IDS_NIGHT = 'MAP_CORALIA_ISLE_NIGHT_BEACH'
PAGES = ('FLAG_KEEPER_PAGE_1', 'FLAG_KEEPER_PAGE_2', 'FLAG_KEEPER_PAGE_3', 'FLAG_KEEPER_PAGE_4')


def lab_():
    import lab
    return lab

# ------------------------------------------------------------------ the pages of the first keeper


def page(script, n, text):
    """a place that hides page n (1-4) and afterwards only shows its old text"""
    return '''
@@_EventScript_%(s)s::
	lockall
	goto_if_set %(f)s, @@_EventScript_%(s)sEmpty
	msgbox @@_Text_Page%(n)dHere, MSGBOX_DEFAULT
	setflag %(f)s
	playfanfare MUS_OBTAIN_ITEM
	message @@_Text_Page%(n)dFound
	waitmessage
	waitfanfare
	msgbox @@_Text_Page%(n)d, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_%(s)sEmpty::
	msgbox @@_Text_%(t)s, MSGBOX_DEFAULT
	releaseall
	end
''' % dict(s=script, n=n, f=PAGES[n - 1], t=text)


def page_texts(n, here, text):
    return [('Page%dHere' % n, *here), ('Page%dFound' % n, "{PLAYER} found page %d of an old LOG BOOK!" % n, "{PLAYER} findet Seite %d aus einem alten LOGBUCH!" % n), ('Page%d' % n, *text)]


PAGE_1 = page_texts(1, ("Something is stuck between the driftwood. A page, wrapped in oilcloth!", "Zwischen dem Treibholz klemmt etwas. Eine Seite, in Öltuch gewickelt!"), (
    "“LOG BOOK, first night. I'm HEDDA. My boat broke on this isle. It lies all alone in the sea, and nobody lives here.\\p“Tonight, a light fell from the sky. It burst above the water into two halves. One was bright, the other was as black as ink.”",
    "“LOGBUCH, erste Nacht. Ich heiße HEDDA. Mein Boot ist an dieser Insel zerschellt. Sie liegt ganz allein im Meer, und niemand wohnt hier.\\p“Heute Nacht fiel ein Licht vom Himmel. Über dem Wasser zersprang es in zwei Hälften. Eine war hell, die andere schwarz wie Tinte.”"))
PAGE_2 = page_texts(2, ("There's a hole between the roots of the stump. And in the hole, there's a page!", "Zwischen den Wurzeln des Baumstumpfs ist ein Loch. Und im Loch steckt eine Seite!"), (
    "“LOG BOOK, third night. From the crack between the halves, colours came flying. I counted eighteen of them.\\p“One stayed. It's green, and it sank into the woods. This morning, everything there is in bloom, in the middle of winter.\\p“The other seventeen flew across the sea.”",
    "“LOGBUCH, dritte Nacht. Aus dem Riss zwischen den Hälften kamen Farben geflogen. Ich habe achtzehn gezählt.\\p“Eine ist geblieben. Sie ist grün und sank in den Wald. Heute Morgen blüht dort alles, mitten im Winter.\\p“Die anderen siebzehn flogen übers Meer davon.”"))
PAGE_3 = page_texts(3, ("A little bottle hangs on a string in the well. There's a page inside!", "Im Brunnen hängt an einer Schnur ein Fläschchen. Darin steckt eine Seite!"), (
    "“LOG BOOK, tenth night. I no longer dare to sleep. As soon as I close my eyes, a shadow looks at me. It's searching for the light.\\p“I found a splinter of it on the beach, small as a fingernail. When I hold it, the shadow can't find me.”",
    "“LOGBUCH, zehnte Nacht. Ich wage nicht mehr zu schlafen. Sobald ich die Augen schließe, schaut mich ein Schatten an. Er sucht das Licht.\\p“Am Strand fand ich einen Splitter davon, klein wie ein Fingernagel. Halte ich ihn, findet der Schatten mich nicht.”"))
PAGE_4 = page_texts(4, ("Under the bench of the boat, somebody has nailed down a page!", "Unter der Sitzbank des Bootes hat jemand eine Seite festgenagelt!"), (
    "“LOG BOOK, hundredth night. I've built a tower and set the splinter in glass. Now its light shines for everybody who is afraid at night.\\p“People saw it and came. They bring children, seeds and SKITTY. I believe this is going to be a village.\\p“Whoever looks after the light after me: never let it burn by day. Even a light has to dream.”",
    "“LOGBUCH, hundertste Nacht. Ich habe einen Turm gebaut und den Splitter in Glas gefasst. Jetzt leuchtet er für alle, die sich nachts fürchten.\\p“Die Leute sahen ihn und kamen. Sie bringen Kinder, Saatgut und ENECO mit. Ich glaube, das wird ein Dorf.\\p“Wer nach mir das Licht hütet: Lass es niemals am Tag brennen. Auch ein Licht muss träumen.”"))

OLE_CODE = '''
@ the pages of the first keeper (see stories.py)
@@_EventScript_OlePages::
	goto_if_set FLAG_RECEIVED_KEEPER_GIFT, Common_EventScript_NopReturn
	setvar VAR_0x8004, 0
''' + ''.join('\tcall_if_set %s, @@_EventScript_CountPage\n' % f for f in PAGES) + '''	goto_if_eq VAR_0x8004, 0, @@_EventScript_OleSearches
	goto_if_eq VAR_0x8004, 4, @@_EventScript_OleHasAll
	buffernumberstring STR_VAR_1, VAR_0x8004
	setspeaker SP_NAME_OLE
	msgbox @@_Text_OleSomePages, MSGBOX_DEFAULT
	return

@@_EventScript_OleSearches::
	setspeaker SP_NAME_OLE
	msgbox @@_Text_OleNoPages, MSGBOX_DEFAULT
	return

@@_EventScript_CountPage::
	addvar VAR_0x8004, 1
	return

@@_EventScript_OleHasAll::
	setspeaker SP_NAME_OLE
	msgbox @@_Text_OleAllPages, MSGBOX_DEFAULT
	giveitem ITEM_SHELL_BELL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_KEEPER_GIFT
	setspeaker SP_NAME_OLE
	msgbox @@_Text_OlePagesDone, MSGBOX_DEFAULT
	return
'''
OLE_TEXTS = [
    ('OleNoPages', "By the way, the first pages of my log book are missing. HEDDA wrote them, the very first keeper. She hid them all over the isle, four of them.\\pOne where the sea brings its wood, one where a tree once stood, one where it's deep and wet, and one in a boat that never sails. If you find them, I'd love to read them!",
     "Übrigens: In meinem Logbuch fehlen die ersten Seiten. HEDDA hat sie geschrieben, die allererste Wärterin. Sie hat sie auf der Insel versteckt, vier Stück.\\pEine, wo das Meer sein Holz hinlegt, eine, wo mal ein Baum stand, eine, wo es tief und nass ist, und eine in einem Boot, das nie ausläuft. Wenn du sie findest, würde ich sie zu gern lesen!"),
    ('OleSomePages', "Is that HEDDA's handwriting?! You've already found {STR_VAR_1} of the four pages!\\pBring me all of them, then we'll read them together with a cup of tea.",
     "Ist das HEDDAS Handschrift?! Du hast schon {STR_VAR_1} von den vier Seiten gefunden!\\pBring mir alle, dann lesen wir sie zusammen bei einer Tasse Tee."),
    ('OleAllPages', "All four! Let's see… A light that broke in two. Eighteen colours. And a shadow that was looking for it…\\pSo that's what has been sitting in my lamp all these years: a splinter of the TOURMALINE! And I dusted it off with a feather duster!\\p{PLAYER}, HEDDA would have liked you. This belonged to her. It hung on her boat.",
     "Alle vier! Lass mal sehen… Ein Licht, das in zwei Hälften zerbrach. Achtzehn Farben. Und ein Schatten, der es suchte…\\pDas also steckt all die Jahre in meiner Lampe: ein Splitter vom TURMALIN! Und ich habe ihn mit dem Staubwedel geputzt!\\p{PLAYER}, HEDDA hätte dich gemocht. Das hier hat ihr gehört. Es hing an ihrem Boot."),
    ('OlePagesDone', "“Even a light has to dream.” I'm going to write that above the door!", "“Auch ein Licht muss träumen.” Das schreibe ich mir über die Tür!"),
]

# ------------------------------------------------------------------ SKITTY has run away

SKITTY_AT = 49, 21                                       # on the INLAND PATH, behind the stump
VILLAGE_TRANSITION = '''	setflag FLAG_TEMP_HIDE_SKITTY
	call_if_lt VAR_CORALIA_LAB, 3, @@_EventScript_SkittyIsHere
	call_if_set FLAG_SKITTY_FOUND, @@_EventScript_SkittyIsHere
'''
VILLAGE_CODE = '''
@@_EventScript_SkittyIsHere::
	clearflag FLAG_TEMP_HIDE_SKITTY
	return

@@_EventScript_Girl::
	lock
	faceplayer
	goto_if_lt VAR_CORALIA_LAB, 3, @@_EventScript_GirlPlays
	goto_if_unset FLAG_SKITTY_FOUND, @@_EventScript_GirlCries
	goto_if_set FLAG_RECEIVED_SKITTY_GIFT, @@_EventScript_GirlHappy
	msgbox @@_Text_GirlThanks, MSGBOX_DEFAULT
	giveitem ITEM_SILK_SCARF
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SKITTY_GIFT
@@_EventScript_GirlHappy::
	msgbox @@_Text_GirlHappy, MSGBOX_DEFAULT
	release
	end

@@_EventScript_GirlPlays::
	msgbox @@_Text_Girl, MSGBOX_DEFAULT
	release
	end

@@_EventScript_GirlCries::
	msgbox @@_Text_GirlCries, MSGBOX_DEFAULT
	release
	end
''' + ''.join('''
@@_EventScript_%(n)s::
	lock
	faceplayer
%(q)s%(c)s	msgbox @@_Text_%(n)s, MSGBOX_DEFAULT
	release
	end
''' % dict(n=n, q=quests.letter(1) if n == 'Gardener' else '', c=''.join('\tgoto_if_ge %s, @@_EventScript_%s%s\n' % (v, n, k) for v, k in stages) + ''.join('\tgoto_if_set %s, @@_EventScript_%s%s\n' % (v, n, k) for v, k in flags)) +
    ''.join('''
@@_EventScript_%(n)s%(k)s::
	msgbox @@_Text_%(n)s%(k)s, MSGBOX_DEFAULT
	release
	end
''' % dict(n=n, k=k) for _, k in stages + flags) for n, stages, flags in (
    ('Woman', [('VAR_CORALIA_NIGHT, 3', 'Farewell'), ('VAR_CORALIA_TOWER, 9', 'Dark')], [('FLAG_BADGE01_GET', 'Bright')]),
    ('Gardener', [('VAR_CORALIA_NIGHT, 3', 'Farewell'), ('VAR_CORALIA_TOWER, 14', 'Party')], [('FLAG_BADGE01_GET', 'Bright')]),
    ('Boy', [('VAR_CORALIA_NIGHT, 3', 'Farewell'), ('VAR_CORALIA_TOWER, 9', 'Dark')], [('FLAG_BADGE01_GET', 'Bright')])))
VILLAGE_TEXTS = [
    ('GirlCries', "SKITTY is gone! It was chasing its tail, faster and faster, and then it simply ran away!\\pUp north, to the INLAND PATH. I'm not allowed to go there without a POKéMON…\\pPlease, {PLAYER}! It's afraid of big trees!",
     "ENECO ist weg! Es hat seinen Schwanz gejagt, immer schneller, und dann ist es einfach davongerannt!\\pNach Norden, zum INSELPFAD. Ohne POKéMON darf ich da nicht hin…\\pBitte, {PLAYER}! Es hat Angst vor großen Bäumen!"),
    ('GirlThanks', "SKITTY!! It came home all by itself and smells of moss!\\pThat was you, right? Thank you, {PLAYER}! This is its favourite scarf. It says you may have it!",
     "ENECO!! Es kam ganz allein nach Hause und riecht nach Moos!\\pDas warst du, oder? Danke, {PLAYER}! Das ist sein Lieblingsschal. Es sagt, du darfst ihn haben!"),
    ('GirlHappy', "SKITTY has caught its tail! And now it doesn't know what to do with it.", "ENECO hat seinen Schwanz erwischt! Und jetzt weiß es nicht, was es damit machen soll."),
    ('WomanBright', "Three curtains, one on top of the other, and it's still bright in my bedroom! Since yesterday, the lighthouse has been shining right through the wall.\\pNobody in the village has slept a wink.",
     "Drei Vorhänge übereinander, und in meinem Schlafzimmer ist es immer noch hell! Seit gestern scheint der Leuchtturm glatt durch die Wand.\\pIm ganzen Dorf hat keiner ein Auge zugemacht."),
    ('WomanDark', "I slept until noon! How lovely the dark is. You only notice that when it's gone.", "Ich habe bis zum Mittag geschlafen! Wie schön die Dunkelheit ist, merkt man erst, wenn sie fehlt."),
    ('WomanFarewell', "I've put flowers at your window, too. They'll be there until you come back.", "Ich habe auch an dein Fenster Blumen gestellt. Die bleiben da, bis du wiederkommst."),
    ('GardenerBright', "My evening primroses won't open any more! They're waiting for the night, and it isn't coming.", "Meine Nachtkerzen gehen nicht mehr auf! Sie warten auf die Nacht, und die kommt nicht."),
    ('GardenerParty', "Tonight the whole isle meets at the southern beach! I'm bringing potato salad. Eleven kilos of it!", "Heute Nacht trifft sich die ganze Insel am Südstrand! Ich bringe Kartoffelsalat mit. Elf Kilo!"),
    ('GardenerFarewell', "At three o'clock, all my evening primroses opened at the same time. In the middle of the storm wind!\\pIn sixty years, I've never seen anything like that.", "Um drei Uhr sind alle meine Nachtkerzen auf einmal aufgegangen. Mitten im Sturmwind!\\pSo etwas habe ich in sechzig Jahren nicht gesehen."),
    ('BoyBright', "The WINGULL are flying in circles, they no longer know where they are! Somebody should go to the lighthouse in the east.\\pSomebody with a BADGE, for example!", "Die WINGULL fliegen im Kreis, sie wissen gar nicht mehr, wo sie sind! Jemand müsste mal zum Leuchtturm im Osten.\\pJemand mit einem ORDEN zum Beispiel!"),
    ('BoyDark', "You were up on the lighthouse?! With real villains?! Tell me everything! No, wait, I'll get my friends first!", "Du warst oben auf dem Leuchtturm?! Mit echten Schurken?! Erzähl mir alles! Nein, warte, ich hole erst meine Freunde!"),
    ('BoyFarewell', "There are eighteen GYMS in ETERNIA. Ours is the only one on the isle, all the others are over there.\\pWhen you have all the BADGES, will you show them to me?", "In ETERNIA gibt es achtzehn ARENEN. Unsere ist die einzige auf der Insel, alle anderen sind drüben.\\pWenn du alle ORDEN hast, zeigst du sie mir dann?"),
]
TRAIL_CODE = '''
@@_OnTransition:
''' + dream.TRAIL_TRANSITION + voyage.TRAIL_TRANSITION + '''	call_if_ge VAR_FROST_STORY, 1, @@_EventScript_JostAway
''' + '''	setflag FLAG_TEMP_HIDE_SKITTY
	goto_if_lt VAR_CORALIA_LAB, 3, Common_EventScript_NopReturn
	goto_if_set FLAG_SKITTY_FOUND, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_SKITTY
	end

@@_EventScript_Skitty::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
	msgbox @@_Text_SkittyLost, MSGBOX_YESNO
	waitmoncry
	goto_if_eq VAR_RESULT, NO, @@_EventScript_SkittyStays
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
	applymovement LOCALID_TRAIL_SKITTY, @@_Movement_SkittyJumps
	waitmovement 0
	msgbox @@_Text_SkittyGoes, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_FLEE
	removeobject LOCALID_TRAIL_SKITTY
	setflag FLAG_TEMP_HIDE_SKITTY
	setflag FLAG_SKITTY_FOUND
	delay 30
	fadescreen FADE_FROM_BLACK
@@_EventScript_SkittyStays::
	release
	end

@@_Movement_SkittyJumps:
	emote_heart
	jump_in_place_down
	jump_in_place_down
	step_end
'''
TRAIL_TEXTS = [
    ('SkittyLost', "SKITTY: Meeeow…\\pIt's pressing itself against the stump and trembling. All around it, there's nothing but huge trees!\\pShow it the way home?", "ENECO: Miiiau…\\pEs drückt sich zitternd an den Baumstumpf. Ringsherum gibt es nichts als riesige Bäume!\\pZeigst du ihm den Weg nach Hause?"),
    ('SkittyGoes', "SKITTY: Meow!\\pYour POKéMON sniffs at it and shows it the path. SKITTY dashes off towards the village, after its own tail!", "ENECO: Miau!\\pDein POKéMON schnuppert an ihm und zeigt ihm den Pfad. ENECO flitzt los, Richtung Dorf, immer seinem Schwanz hinterher!"),
]

# ------------------------------------------------------------------ the KRABBY race: once a day on the southern beach

START, GOAL, LANES, HOST = 18, 24, (93, 94, 95), (21, 91)
RACERS = ('SCHERO', 'BLUBBER', 'FLITZ')
RACER_ID = ['LOCALID_RACER_%d' % i for i in range(3)]


def race_objects(R):
    return [obj('POKEFAN_M', *HOST, 'FACE_DOWN', '@Race', local='LOCALID_RACE_HOST')] + [R.mon('KRABBY', START, y, 'FACE_DOWN', '@Racer%d' % i, local=RACER_ID[i]) for i, y in enumerate(LANES)]


def race_code():
    lab = lab_()
    n = GOAL - START
    run = dict(first=['walk_right', 'walk_slow_right', 'walk_right', 'walk_fast_right', 'walk_fast_right', 'walk_fast_right'],         # 80 frames
               second=['walk_fast_right', 'walk_fast_right', 'walk_right', 'walk_right', 'walk_slow_right', 'walk_right'],             # 96
               third=['walk_fast_right', 'walk_right', 'walk_slow_right', 'walk_right', 'walk_slow_right', 'walk_slow_right'])         # 136
    assert all(len(r) == n for r in run.values())
    s = '''
@@_EventScript_Race::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_KRABBY_RACE, @@_EventScript_RaceTomorrow
	msgbox @@_Text_RaceWelcome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_RaceLater
@@_EventScript_RaceChoose::
''' + ''.join('''	setvar VAR_0x8004, %d
	msgbox @@_Text_RaceAsk%d, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, @@_EventScript_RaceStarts
''' % (i, i) for i in range(3)) + '''	msgbox @@_Text_RaceAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, @@_EventScript_RaceChoose
@@_EventScript_RaceLater::
	msgbox @@_Text_RaceLater, MSGBOX_DEFAULT
	release
	end

@@_EventScript_RaceStarts::
	setflag FLAG_DAILY_KRABBY_RACE
	random 3
	copyvar VAR_0x8005, VAR_RESULT
	msgbox @@_Text_RaceReady, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_RACE_HOST, DIR_SOUTH
''' + lab.move('LOCALID_PLAYER', lab.DOWN) + lab.WAIT + '''	playse SE_PIN
	delay 40
	playmoncry SPECIES_KRABBY, CRY_MODE_NORMAL
''' + ''.join('\tcall_if_eq VAR_0x8005, %d, @@_EventScript_RaceRun%d\n' % (i, i) for i in range(3)) + '''	playse SE_SUCCESS
	call_if_eq VAR_0x8005, 0, @@_EventScript_RaceName0
	call_if_eq VAR_0x8005, 1, @@_EventScript_RaceName1
	call_if_eq VAR_0x8005, 2, @@_EventScript_RaceName2
	msgbox @@_Text_RaceWinner, MSGBOX_DEFAULT
	goto_if_eq VAR_0x8004, VAR_0x8005, @@_EventScript_RaceWon
	msgbox @@_Text_RaceLost, MSGBOX_DEFAULT
	giveitem ITEM_FRESH_WATER
	goto @@_EventScript_RaceEnds

@@_EventScript_RaceWon::
	msgbox @@_Text_RaceWon, MSGBOX_DEFAULT
	giveitem ITEM_EXP_CANDY_S, 3
@@_EventScript_RaceEnds::
	closemessage
''' + ''.join(lab.move(i, 'face_down', 'lock_facing_direction', *['walk_fast_left'] * n, 'unlock_facing_direction') for i in RACER_ID) + lab.WAIT + '''@@_EventScript_RaceTomorrow::
	msgbox @@_Text_RaceTomorrow, MSGBOX_DEFAULT
	release
	end
'''
    for w in range(3):
        order = [w, (w + 1) % 3, (w + 2) % 3]
        s += '\n@@_EventScript_RaceRun%d::\n' % w + ''.join(lab.move(RACER_ID[i], 'face_down', 'lock_facing_direction', *run[k], 'unlock_facing_direction', *(['jump_in_place_down'] if k == 'first' else [])) for i, k in zip(order, run)) + \
            lab.WAIT + '\treturn\n\n@@_EventScript_RaceName%d::\n\tbufferstring STR_VAR_1, @@_Text_RacerName%d\n\treturn\n' % (w, w)
    return s + ''.join('\n@@_EventScript_Racer%d::\n\tlock\n\twaitse\n\tplaymoncry SPECIES_KRABBY, CRY_MODE_NORMAL\n\tmsgbox @@_Text_Racer%d, MSGBOX_DEFAULT\n\twaitmoncry\n\trelease\n\tend\n' % (i, i) for i in range(3))


RACE_TEXTS = [('RacerName%d' % i, n, n) for i, n in enumerate(RACERS)] + [
    ('RaceWelcome', "Welcome to the great KRABBY RACE of CORALIA! Once a day, three stars run for fame and seaweed.\\pGuess who wins, and you get a prize. It doesn't cost a thing! Are you in?",
     "Willkommen beim großen KRABBY-RENNEN von CORALIA! Einmal am Tag laufen drei Stars um Ruhm und Seetang.\\pRate, wer gewinnt, dann bekommst du einen Preis. Es kostet nichts! Machst du mit?"),
    ('RaceAsk0', "In the top lane: SCHERO! Claws like garden shears, legs like a coffee table.\\pAre you cheering for SCHERO?", "Auf der oberen Bahn: SCHERO! Scheren wie im Garten, Beine wie ein Couchtisch.\\pFeuerst du SCHERO an?"),
    ('RaceAsk1', "In the middle: BLUBBER! It breathes bubbles and dreams of the finish line.\\pAre you cheering for BLUBBER?", "In der Mitte: BLUBBER! Es atmet Blasen und träumt vom Ziel.\\pFeuerst du BLUBBER an?"),
    ('RaceAsk2', "And at the bottom: FLITZ! Its name is its programme. Usually.\\pAre you cheering for FLITZ?", "Und ganz unten: FLITZ! Der Name ist Programm. Meistens.\\pFeuerst du FLITZ an?"),
    ('RaceAgain', "You're hard to please! Shall I introduce them again?", "Du bist aber wählerisch! Soll ich sie noch einmal vorstellen?"),
    ('RaceLater', "What a pity! The stars will be here all day.", "Wie schade! Die Stars sind den ganzen Tag hier."),
    ('RaceReady', "Claws in the starting position! Ready… set… SIDEWAYS!", "Scheren in Startposition! Auf die Plätze… fertig… SEITWÄRTS!"),
    ('RaceWinner', "And the winner is… {STR_VAR_1}!", "Und gewonnen hat… {STR_VAR_1}!"),
    ('RaceWon', "You've got an eye for champions! Here's your prize!", "Du hast ein Auge für Champions! Hier ist dein Preis!"),
    ('RaceLost', "So close! Cheering makes you thirsty, so here's a consolation prize.", "Knapp daneben! Anfeuern macht durstig, darum gibt es einen Trostpreis."),
    ('RaceTomorrow', "Now the stars have to rest and eat seaweed. The next race is tomorrow!", "Jetzt müssen die Stars ruhen und Seetang essen. Das nächste Rennen ist morgen!"),
    ('Racer0', "SCHERO: Kookie, kook!\\pIt snaps its claws. An autograph?", "SCHERO: Kuki, kuki!\\pEs klappert mit den Scheren. Ein Autogramm?"),
    ('Racer1', "BLUBBER: Blub.\\pIt's staring at the finish line. It's completely focused. Or asleep.", "BLUBBER: Blubb.\\pEs starrt zum Ziel. Es ist hoch konzentriert. Oder es schläft."),
    ('Racer2', "FLITZ: Kook!\\pIt's hopping from one leg to the other. That takes a while with so many legs.", "FLITZ: Kuk!\\pEs tippelt von einem Bein aufs andere. Bei so vielen Beinen dauert das."),
]

# ------------------------------------------------------------------ RABAN, the grandfather of CORVIN


def raban_code():
    lab = lab_()
    say = lab.say
    return '''
@@_EventScript_Carver::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE01_GET, @@_EventScript_CarverCarves
	goto_if_defeated TRAINER_ISLE_RABAN, @@_EventScript_RabanBeaten
''' + say('RABAN', 'RabanBadge', 'RabanSerica') + '''	setspeaker SP_NAME_RABAN
	msgbox @@_Text_RabanAsks, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_RabanWaits
''' + say('RABAN', 'RabanBegins') + '''	closemessage
	trainerbattle_no_intro TRAINER_ISLE_RABAN, @@_Text_RabanDefeat
	lock
''' + say('RABAN', 'RabanSecret') + lab.HEAL_HERE + '''@@_EventScript_RabanBeaten::
	call_if_unset FLAG_RECEIVED_RABAN_GIFT, @@_EventScript_RabanGives
	goto_if_ge VAR_CORALIA_NIGHT, 4, @@_EventScript_RabanProud
''' + say('RABAN', 'RabanAfter') + '''	release
	end

@@_EventScript_RabanGives::
''' + say('RABAN', 'RabanGives') + '''	giveitem ITEM_SHARP_BEAK
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_RABAN_GIFT
	return

@@_EventScript_RabanProud::
''' + say('RABAN', 'RabanProud') + '''	release
	end

@@_EventScript_RabanWaits::
''' + say('RABAN', 'RabanWaits') + '''	release
	end

@@_EventScript_CarverCarves::
''' + dream.CARVER + '''	msgbox @@_Text_Carver, MSGBOX_DEFAULT
	release
	end
'''


RABAN_TEXTS = [
    ('RabanBadge', "Is that the SILK BADGE? Let me see…\\pMine were made of wood. I carved them myself, back when I was still the LEADER of this GYM. I'm RABAN. CORVIN is my grandson.",
     "Ist das der SEIDEN-ORDEN? Zeig mal her…\\pMeine waren aus Holz. Selbst geschnitzt, damals, als ich noch ARENALEITER hier war. Ich bin RABAN. CORVIN ist mein Enkel."),
    ('RabanSerica', "SERICA learned from me. She wove her very first net between my chair legs. I was sitting on the chair.\\pETERNIA has eighteen GYMS, one for each type. I've seen them all. Only this one lies out here in the middle of the sea.",
     "SERICA hat bei mir gelernt. Ihr allererstes Netz hat sie zwischen meine Stuhlbeine gewebt. Ich saß auf dem Stuhl.\\pETERNIA hat achtzehn ARENEN, für jeden Typ eine. Ich habe sie alle gesehen. Aber nur diese hier liegt weit draußen mitten im Meer."),
    ('RabanAsks', "My old birds haven't flown in years. They keep looking at you, though.\\pWould you do an old man the favour of a battle?", "Meine alten Vögel sind seit Jahren nicht geflogen. Aber sie schauen dich die ganze Zeit an.\\pTust du einem alten Mann den Gefallen und kämpfst gegen mich?"),
    ('RabanBegins', "Then open the window, my child! It's going to get windy in here!", "Dann mach mal das Fenster auf! Jetzt wird es windig hier drin!"),
    ('RabanDefeat', "Hahaha! I had almost forgotten how good that feels!", "Hahaha! Ich hatte fast vergessen, wie gut sich das anfühlt!"),
    ('RabanSecret', "CORVIN believes I never lost a battle. That's why he thinks he mustn't lose, either.\\pThe truth is: I lost two hundred and twelve times. I carved a notch for each one. Up there, on the beam!\\pI've never told him. I was too proud. An old fool, that's what I am.",
     "CORVIN glaubt, ich hätte nie einen Kampf verloren. Darum denkt er, dass er auch nicht verlieren darf.\\pDie Wahrheit ist: Ich habe zweihundertzwölf Mal verloren. Für jedes Mal habe ich eine Kerbe geschnitzt. Da oben, im Balken!\\pIch habe es ihm nie gesagt. Ich war zu stolz. Ein alter Narr bin ich."),
    ('RabanGives', "Take this. It belonged to my very first bird. It lost with me two hundred and twelve times and never complained once.", "Nimm das hier. Es gehörte meinem allerersten Vogel. Er hat zweihundertzwölf Mal mit mir verloren und sich nie beschwert."),
    ('RabanAfter', "A rival is a friend who doesn't let you sleep. Look after my grandson, will you?\\pAnd now I'm going to write him a letter. It'll be a long one.", "Ein Rivale ist ein Freund, der dich nicht schlafen lässt. Pass mir auf meinen Enkel auf, ja?\\pUnd jetzt schreibe ich ihm einen Brief. Es wird ein langer."),
    ('RabanProud', "CORVIN was here before he left. He looked at the beam for a long time and counted all the notches.\\pThen he carved three of his own next to them. And he laughed, {PLAYER}. He laughed!", "CORVIN war vor der Abfahrt noch hier. Er hat lange den Balken angeschaut und alle Kerben gezählt.\\pDann hat er drei eigene daneben geschnitzt. Und er hat gelacht, {PLAYER}. Gelacht!"),
    ('RabanWaits', "Come back when you have time. I'll oil the hinges of my SKARMORY until then.", "Komm wieder, wenn du Zeit hast. Bis dahin öle ich meinem PANZAERON die Scharniere."),
]

# ------------------------------------------------------------------ the last night

GUESTS = [('CEDAR', 'PROF_BIRCH', 51, 90, 'DOWN'), ('OLE', 'OLD_MAN', 49, 91, 'RIGHT'), ('SILVAN', 'SILVAN', 55, 90, 'LEFT'), ('SERICA', 'SERICA', 56, 91, 'LEFT'), ('MOM', 'MOM', 55, 93, 'LEFT'), ('DAD', 'NORMAN', 56, 93, 'LEFT')]
L, C, NYX, G1_, G2_, KING, FIRE = ('LOCALID_NIGHT_' + n for n in ('LINNEA', 'CORVIN', 'NYX', 'GRUNT_1', 'GRUNT_2', 'CALYREX', 'FIRE'))
ENTRY, SEAT = (45, 93), (52, 93)                         # where the player comes to the fire and where they sit at it


def beach_objects():
    """LINNEA by day"""
    return [obj('LINNEA', 54, 90, 'LOOK_AROUND', '@PartyLinnea', 'FLAG_TEMP_HIDE_PARTY', 'LOCALID_BEACH_LINNEA')]


def beach_code(y0):
    lab = lab_()
    say = lab.say
    return '''
@@_EventScript_ShowParty::
	clearflag FLAG_TEMP_HIDE_PARTY
	return

@@_EventScript_PartyLinnea::
	lock
	faceplayer
''' + dream.GIVE_BAND + say('LINNEA', 'PartyFire') + '''	setspeaker SP_NAME_LINNEA
	msgbox @@_Text_PartyAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_PartyLater
''' + say('LINNEA', 'PartyYes') + '''	closemessage
	setvar VAR_CORALIA_NIGHT, 0
	fadescreen FADE_TO_BLACK
	delay 60
	warpsilent %s, %d, %d
	waitstate
	end

@@_EventScript_PartyLater::
''' % (IDS_NIGHT, ENTRY[0], ENTRY[1] - y0) + say('LINNEA', 'PartyLater') + '''	release
	end
'''


BEACH_TEXTS = [
    ('PartyFire', "{PLAYER}! Look, I've been collecting wood all afternoon! And CORVIN has stacked it. By size.\\pTonight the whole isle is coming to say goodbye to us!",
     "{PLAYER}! Schau, ich habe den ganzen Nachmittag Holz gesammelt! Und CORVIN hat es gestapelt. Nach Größe.\\pHeute Nacht kommt die ganze Insel, um sich von uns zu verabschieden!"),
    ('PartyAsk', "Shall we wait here together until it gets dark?", "Wollen wir hier zusammen warten, bis es dunkel wird?"),
    ('PartyYes', "Hurray! I'll light the fire, and you count the stars!", "Hurra! Ich zünde das Feuer an, und du zählst die Sterne!"),
    ('PartyLater', "All right, but don't be late! We won't start without you.", "Na gut, aber komm nicht zu spät! Ohne dich fangen wir nicht an."),
]


def night_code(y0):
    lab = lab_()
    say, move, WAIT, ME, UP, DOWN, LEFT, RIGHT = lab.say, lab.move, lab.WAIT, lab.ME, lab.UP, lab.DOWN, lab.LEFT, lab.RIGHT
    bang = '\tapplymovement %s, Common_Movement_ExclamationMark\n'
    shake = '''	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
'''
    all_ = lambda *steps: move(ME, *steps) + move(L, *steps) + move(C, *steps) + WAIT
    return '''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, @@_OnFrame
	.byte 0

@ It is always night on this map: see Tourmaline_IsAlwaysNight in src/tourmaline_island.c
@@_OnTransition:
	setflag FLAG_TEMP_HIDE_ETERNITY
	setflag FLAG_TEMP_HIDE_CALYREX
	call_if_eq VAR_CORALIA_NIGHT, 1, @@_EventScript_OnlyThree
	end

@@_EventScript_OnlyThree::
	setflag FLAG_TEMP_HIDE_PARTY
	setflag FLAG_TEMP_HIDE_FOLLOWER
	return

@@_OnFrame:
	map_script_2 VAR_CORALIA_NIGHT, 1, @@_EventScript_Dream
	map_script_2 VAR_TEMP_1, 0, @@_EventScript_Welcome
	.2byte 0

@@_EventScript_Welcome::
	lockall
	setvar VAR_TEMP_1, 1
''' + move(ME, 'walk_right', 'walk_right') + WAIT + bang % L + WAIT + say('LINNEA', 'WelcomeLinnea') + say('CORVIN', 'WelcomeCorvin') + '''	releaseall
	end
''' + ''.join('\n@@_EventScript_%s::\n\tlock\n\tfaceplayer\n' % n.capitalize() + say(n, 'Night' + n.capitalize()) + '\trelease\n\tend\n' for n, *_ in GUESTS) + '''
@@_EventScript_Corvin::
	lock
	faceplayer
''' + say('CORVIN', 'NightCorvin') + '''	release
	end

@@_EventScript_Fire::
	msgbox @@_Text_Fire, MSGBOX_SIGN
	end

@@_EventScript_Linnea::
	lock
	faceplayer
	setspeaker SP_NAME_LINNEA
	msgbox @@_Text_SitDown, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_NotYet
''' + say('LINNEA', 'GoodNight') + '''	closemessage
	setvar VAR_CORALIA_NIGHT, 1
	fadescreen FADE_TO_BLACK
	delay 60
	warpsilent %s, %d, %d
	waitstate
	end

@@_EventScript_NotYet::
''' % (IDS_NIGHT, SEAT[0], SEAT[1] - y0) + say('LINNEA', 'NotYet') + '''	release
	end

@ ------------------------------ the three at the fire
@@_EventScript_Dream::
	lockall
''' + move(ME, UP) + WAIT + '\tdelay 40\n' + say('LINNEA', 'DreamQuiet', 'DreamShadow') + '\tclosemessage\n' + bang % C + WAIT + say('CORVIN', 'DreamEyes') + '\tclosemessage\n' + bang % L + WAIT + say('LINNEA', 'DreamYouToo') + \
        say('CORVIN', 'DreamThree') + move(L, 'walk_in_place_faster_right') + WAIT + say('LINNEA', 'DreamPlayer') + '''	closemessage
	fadeoutbgm 4
	delay 30
	playse SE_M_GUST
	delay 30
	fadescreen FADE_TO_BLACK
	removeobject %s
	setflag FLAG_TEMP_FIRE_OUT
	delay 20
	fadescreen FADE_FROM_BLACK
''' % FIRE + all_('emote_exclamation_mark') + '''	msgbox @@_Text_FireOut, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_TM_NIGHTMARE, FALSE
	playmoncry SPECIES_ETERNATUS, CRY_MODE_ENCOUNTER
''' + shake + '''	waitmoncry
''' + move(L, 'walk_in_place_faster_left', 'delay_16', 'walk_in_place_faster_right') + move(C, 'walk_in_place_faster_right', 'delay_16', 'walk_in_place_faster_left') + WAIT + say('LINNEA', 'WhatWasThat') + '''	closemessage
	playse SE_M_NIGHTMARE
	fadescreen FADE_TO_BLACK
	clearflag FLAG_TEMP_HIDE_ETERNITY
	addobject %s
	addobject %s
	addobject %s
	delay 30
	fadescreen FADE_FROM_BLACK
	playbgm MUS_TM_ENC_ETERNITY, FALSE
''' % (NYX, G1_, G2_) + say('NYX', 'NyxNoLight') + '\tclosemessage\n' + all_('emote_exclamation_mark') + move(ME, DOWN) + move(L, DOWN) + move(C, DOWN) + WAIT + say('NYX', 'NyxMorning') + say('CORVIN', 'WhoAreYou') + \
        say('NYX', 'NyxEternity', 'NyxTourmaline') + say('LINNEA', 'NotPlayer') + say('CORVIN', 'TwoAreOurs') + say('NYX', 'NyxBegins') + '''	closemessage
	trainerbattle_earlyrival TRAINER_ISLE_NYX, RIVAL_BATTLE_HEAL_AFTER, @@_Text_NyxDefeat, @@_Text_NyxVictory
	lockall
	goto_if_eq VAR_RESULT, FALSE, @@_EventScript_NyxLost
''' + say('NYX', 'NyxWon') + '''	goto @@_EventScript_HeComes

@@_EventScript_NyxLost::
''' + say('NYX', 'NyxBeaten') + '''@@_EventScript_HeComes::
	closemessage
	playbgm MUS_TM_NIGHTMARE, FALSE
	playmoncry SPECIES_ETERNATUS, CRY_MODE_ENCOUNTER
''' + shake + '''	waitmoncry
	msgbox @@_Text_SeaIsBlack, MSGBOX_DEFAULT
''' + say('ETERNATUS', 'HeSpeaks') + '''	closemessage
	fadeoutbgm 4
	delay 30
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	removeobject %s
	removeobject %s
	removeobject %s
	setflag FLAG_TEMP_HIDE_ETERNITY
	clearflag FLAG_TEMP_HIDE_CALYREX
	addobject %s
	addobject %s
	clearflag FLAG_TEMP_FIRE_OUT
	turnobject LOCALID_PLAYER, DIR_NORTH
	turnobject %s, DIR_EAST
	turnobject %s, DIR_WEST
	delay 60
	playbgm MUS_TM_BLOSSOM_WOODS, FALSE
	fadescreen FADE_FROM_WHITE
	playmoncry SPECIES_CALYREX_ICE, CRY_MODE_NORMAL
	msgbox @@_Text_Flowers, MSGBOX_DEFAULT
	waitmoncry
''' % (NYX, G1_, G2_, KING, FIRE, L, C) + say('CALYREX', 'KingFear', 'KingColours', 'KingTotems', 'KingGyms') + say('CORVIN', 'EighteenTimesTwo') + say('CALYREX', 'KingHalves', 'KingFarewell') + '''	closemessage
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	removeobject %s
	setflag FLAG_TEMP_HIDE_CALYREX
	delay 40
	fadescreen FADE_FROM_WHITE
	call_if_unset FLAG_RECEIVED_NIGHT_GIFT, @@_EventScript_Pollen
''' % KING + say('LINNEA', 'PromiseLinnea') + say('CORVIN', 'PromiseCorvin') + '\tclosemessage\n' + move(L, 'emote_heart') + WAIT + say('LINNEA', 'PromiseThree') + '''	closemessage
	setvar VAR_CORALIA_NIGHT, 2
	fadescreen FADE_TO_BLACK
	delay 60
	warpsilent MAP_CORALIA_ISLE_HOME_ROOM, 1, 3
	waitstate
	end

@@_EventScript_Pollen::
	msgbox @@_Text_Pollen, MSGBOX_DEFAULT
	giveitem ITEM_BRIGHT_POWDER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_NIGHT_GIFT
	return
'''


NIGHT_TEXTS = [
    ('WelcomeLinnea', "There you are! The whole isle is here! Well, all those who aren't asleep yet.\\pGo and say hello to everybody. And then come back to me, okay?", "Da bist du ja! Die ganze Insel ist hier! Na ja, alle, die noch nicht schlafen.\\pSag allen Hallo. Und dann komm zu mir, ja?"),
    ('WelcomeCorvin', "The fire burns for four hours and ten minutes. I calculated it.", "Das Feuer brennt vier Stunden und zehn Minuten. Ich habe es ausgerechnet."),
    ('NightCorvin', "You can see seventeen lights over there, on the horizon. If you know where to look.\\pI know where to look.", "Da drüben am Horizont sieht man siebzehn Lichter. Wenn man weiß, wo man hinschauen muss.\\pIch weiß es."),
    ('NightCedar', "Ho, ho! I've studied the chart again. Eighteen signs, eighteen types!\\pETERNIA has a GYM for each of them, and a great TOTEM TRIAL as well. Our little isle has only one of each. You've already passed both of them!",
     "Ho, ho! Ich habe die Karte noch einmal studiert. Achtzehn Zeichen, achtzehn Typen!\\pFür jeden davon hat ETERNIA eine ARENA und dazu eine große TOTEM-PRÜFUNG. Auf unserer kleinen Insel gibt es von beidem nur je eine. Die habt ihr beide schon geschafft!"),
    ('NightOle', "Look over there: my light! It turns gently, just as it should. The only one far and wide.\\pOut there, there's nothing but water for days. That's exactly why it has to burn.", "Schau, da drüben: mein Licht! Es dreht sich ganz sanft, so wie es sein soll. Das einzige weit und breit.\\pDa draußen ist tagelang nur Wasser. Genau deshalb muss es brennen."),
    ('NightSilvan', "The egg LILLIGANT gave you… At night, it glowed green. I didn't tell anybody.\\pThe forest whispers that seventeen other TOTEMS carry such a glow. Each one has its own colour.", "Das EI, das DRESSELLA dir gab… Nachts hat es grün geleuchtet. Ich habe es niemandem erzählt.\\pDer Wald flüstert, dass siebzehn weitere TOTEMS so ein Leuchten in sich tragen. Jedes in seiner eigenen Farbe."),
    ('NightSerica', "Over there, seventeen GYM LEADERS are waiting for you. None of them is as patient as I am.\\pTie a thread to every place you visit. Then you'll always find your way back.", "Drüben warten siebzehn ARENALEITER auf dich. Keiner von ihnen ist so geduldig wie ich.\\pKnüpfe an jeden Ort, den du besuchst, einen Faden. Dann findest du immer zurück."),
    ('NightMom', "Not too close to the fire, my darling! And have you eaten? There's potato salad. There's an awful lot of potato salad.", "Nicht so nah ans Feuer, mein Schatz! Und hast du schon gegessen? Es gibt Kartoffelsalat. Es gibt furchtbar viel Kartoffelsalat."),
    ('NightDad', "I asked your MOM to marry me at this very fire. A KRABBY pinched me while I was on my knees. She thought I was crying with joy.", "An genau diesem Feuer habe ich deine MAMA gefragt, ob sie mich heiratet. Beim Knien hat mich ein KRABBY gezwickt. Sie dachte, ich weine vor Glück."),
    ('Fire', "The camp fire crackles. Sparks rise up to the stars, and somebody hums a song everybody on the isle knows.", "Das Lagerfeuer knistert. Funken steigen zu den Sternen auf, und jemand summt ein Lied, das hier auf der Insel alle kennen."),
    ('SitDown', "It's getting late… The three of us could stay a bit longer, though. Just us and the fire.\\pI have to tell you something, too. Have you said hello to everybody?", "Es wird spät… Aber wir drei könnten noch ein bisschen bleiben. Nur wir und das Feuer.\\pIch muss euch auch etwas erzählen. Hast du allen Hallo gesagt?"),
    ('NotYet', "Take your time! I'll guard the last marshmallow for you.", "Lass dir Zeit! Ich bewache so lange den letzten Marshmallow für dich."),
    ('GoodNight', "Good night, everybody! We'll put the fire out later. Promise!", "Gute Nacht zusammen! Wir machen das Feuer nachher aus. Versprochen!"),
    ('DreamQuiet', "Now they're all in bed. Only the sea is still awake.\\p… … …", "Jetzt sind alle im Bett. Nur das Meer ist noch wach.\\p… … …"),
    ('DreamShadow', "I haven't slept well lately. I keep having the same dream. I'm falling, and something is there. It's so big that I can't see where it ends.", "Ich schlafe in letzter Zeit schlecht. Ich träume immer dasselbe. Ich falle, und da ist etwas. Es ist so groß, dass ich nicht sehen kann, wo es aufhört."),
    ('DreamEyes', "…And it has eyes. Everywhere.", "…Und es hat Augen. Überall."),
    ('DreamYouToo', "CORVIN! You, too?!", "CORVIN! Du auch?!"),
    ('DreamThree', "Every night, at three o'clock on the dot. I made a table of it. I didn't tell you because… because there's no formula for it.", "Jede Nacht, Punkt drei Uhr. Ich habe eine Tabelle dazu. Ich habe nichts gesagt, weil… weil es dafür keine Formel gibt."),
    ('DreamPlayer', "But that's {PLAYER}'s nightmare! All three of us have the same dream!\\p…What time is it now?", "Aber das ist doch der Albtraum von {PLAYER}! Wir träumen alle drei denselben Traum!\\p…Wie spät ist es jetzt?"),
    ('FireOut', "The fire has gone out. From one moment to the next, without the slightest breeze.\\pEven the lighthouse is dark.", "Das Feuer ist aus. Von einem Moment auf den anderen, ohne den kleinsten Windhauch.\\pSogar der Leuchtturm ist dunkel."),
    ('WhatWasThat', "That was… that was no WAILORD, was it?", "Das war… das war kein WAILORD, oder?"),
    ('NyxNoLight', "No light, please. It's finally beautiful here.", "Bitte kein Licht. Endlich ist es schön hier."),
    ('NyxMorning', "TEAM LICHT wants a world without a night. How loud. How tiring.\\pWe want one without a morning.", "TEAM LICHT will eine Welt ohne Nacht. Wie laut. Wie anstrengend.\\pWir wollen eine ohne Morgen."),
    ('WhoAreYou', "Who are you? And how did you get here? There's no boat at the pier.", "Wer seid ihr? Und wie seid ihr hierhergekommen? Am Steg liegt kein Boot."),
    ('NyxEternity', "We are TEAM ETERNITY. We don't need a boat, only a shadow. My name is NYX.\\pHE sleeps, deep down. And as long as HE sleeps, we wander through HIS dreams. You've already met HIM, all three of you.", "Wir sind TEAM ETERNITY. Wir brauchen kein Boot, nur einen Schatten. Ich heiße NYX.\\pER schläft, tief unten. Und solange ER schläft, wandern wir durch SEINE Träume. Ihr seid IHM schon begegnet, alle drei."),
    ('NyxTourmaline', "When HE wakes up, the night will never end. All HE needs for that is the TOURMALINE.\\pAnd its light clings to you, {PLAYER}. That's why HE called you first. Give it to us, and you may sleep on in peace.", "Wenn ER erwacht, endet die Nacht nie wieder. Dazu fehlt IHM nur der TURMALIN.\\pUnd dessen Licht klebt an dir, {PLAYER}. Darum hat ER dich zuerst gerufen. Gib es uns, dann darfst du in Ruhe weiterschlafen."),
    ('NotPlayer', "You won't get anything from {PLAYER}! And you put out our fire! Do you know how long I collected wood for that?!", "Von {PLAYER} bekommt ihr gar nichts! Und ihr habt unser Feuer ausgemacht! Wisst ihr, wie lange ich dafür Holz gesammelt habe?!"),
    ('TwoAreOurs', "LINNEA, you take the left one, I'll take the right one. {PLAYER}…\\pThe one in the middle is yours.", "LINNEA, du die linke, ich die rechte. {PLAYER}…\\pDie in der Mitte gehört dir."),
    ('NyxBegins', "Brave children. Then close your eyes!", "Tapfere Kinder. Dann schließt die Augen!"),
    ('NyxDefeat', "How bright you are…", "Wie hell du bist…"),
    ('NyxVictory', "Shhh… Go to sleep.", "Schhh… Schlaf ein."),
    ('NyxWon', "So little light. Hardly worth the trip.\\pBut HE wants to see you for HIMSELF.", "So wenig Licht. Kaum die Reise wert.\\pAber ER will dich SELBST sehen."),
    ('NyxBeaten', "So it's true. The light doesn't just cling to you. It protects you.\\pAEON won't like that. But it no longer matters. HE has woken up. Just for a moment. Just for you.", "Es stimmt also. Das Licht klebt nicht nur an dir. Es beschützt dich.\\pAEON wird das nicht gefallen. Aber das ist jetzt egal. ER ist wach geworden. Nur kurz. Nur deinetwegen."),
    ('SeaIsBlack', "The sea has turned black as ink. No star is reflected in it any more.\\pAnd then, down in the deep, eyes open. Hundreds of them.", "Das Meer ist schwarz geworden wie Tinte. Kein Stern spiegelt sich mehr darin.\\pUnd dann öffnen sich unten in der Tiefe Augen. Hunderte."),
    ('HeSpeaks', "Child of the isle… You've brought friends.\\pThen I'll take three lights tonight!", "Kind der Insel… Du hast Freunde mitgebracht.\\pDann nehme ich heute Nacht drei Lichter!"),
    ('Flowers', "The fire is burning again! And all around it, flowers are blooming in the middle of the sand.\\pCALYREX, the King of Bountiful Harvest, stands behind the flames on his white steed!", "Das Feuer brennt wieder! Und ringsherum blühen mitten im Sand Blumen.\\pHinter den Flammen steht auf seinem weißen Ross CORONOSPA, der König der Fülle!"),
    ('KingFear', "Don't be afraid, children of the isle. Where three friends share a fire, he has no power tonight.", "Habt keine Angst, Kinder der Insel. Wo drei Freunde ein Feuer teilen, hat er heute Nacht keine Macht."),
    ('KingColours', "Listen well. The TOURMALINE once shone in eighteen colours, one for each type of POKéMON.\\pETERNATUS wanted to devour them. So the stone broke, into a half of light and a half of shadow. And its colours fled.", "Hört gut zu. Einst leuchtete der TURMALIN in achtzehn Farben, eine für jeden Typ von POKéMON.\\pENDYNALOS wollte sie verschlingen. Da zerbrach der Stein in eine Hälfte aus Licht und eine aus Schatten. Und seine Farben flohen."),
    ('KingTotems', "Eighteen mighty POKéMON took them in. You call them the great TOTEMS.\\pThe first colour, that of the GRASS, has already chosen you, {PLAYER}. It slept in an egg. Seventeen more are waiting beyond the sea.", "Achtzehn mächtige POKéMON nahmen sie auf. Ihr nennt sie die großen TOTEMS.\\pDie erste Farbe, die der PFLANZE, hat dich schon erwählt, {PLAYER}. Sie schlief in einem EI. Siebzehn weitere warten jenseits des Meeres."),
    ('KingGyms', "And so that no weak heart breaks under them, eighteen people test the strength of all who come.\\pYou call them GYM LEADERS. Their BADGES open the way to the trials.", "Und damit kein schwaches Herz an ihnen zerbricht, prüfen achtzehn Menschen die Kraft aller, die kommen.\\pIhr nennt sie ARENALEITER. Ihre ORDEN öffnen den Weg zu den Prüfungen."),
    ('EighteenTimesTwo', "Eighteen GYMS and eighteen trials. Two are done.\\p…Thirty-four to go. I need a bigger notebook.", "Achtzehn ARENEN und achtzehn Prüfungen. Zwei sind geschafft.\\p…Bleiben vierunddreißig. Ich brauche ein größeres Notizbuch."),
    ('KingHalves', "Those in white are looking for the half of light. Those in purple serve the shadow. Neither may ever hold the whole stone in their hands!\\pGather the colours. Find the halves. Only in your hands may they become one again.", "Die in Weiß suchen die Hälfte aus Licht. Die in Violett dienen dem Schatten. Keiner von ihnen darf je den ganzen Stein in Händen halten!\\pSammelt die Farben. Findet die Hälften. Nur in euren Händen dürfen sie wieder eins werden."),
    ('KingFarewell', "I'm holding his dream shut for as long as I can. But I'm growing tired…\\pHurry, {PLAYER}. And never go alone.", "Ich halte seinen Traum verschlossen, solange ich kann. Doch ich werde müde…\\pBeeil dich, {PLAYER}. Und geh niemals allein."),
    ('Pollen', "Where the king stood, golden pollen glitters in the sand.", "Wo der König stand, glitzert goldener Blütenstaub im Sand."),
    ('PromiseLinnea', "Did you… did you see that, too? Please say you saw that, too!\\pI'm trembling all over. But I'm not afraid any more. Isn't that strange?", "Habt ihr… habt ihr das auch gesehen? Bitte sagt, dass ihr das auch gesehen habt!\\pIch zittere am ganzen Körper. Aber ich habe keine Angst mehr. Ist das nicht komisch?"),
    ('PromiseCorvin', "I have no formula for that, either.\\p…Good. Then we'll do it without one. We won't tell our parents. Only the PROF. And nobody goes alone. Agreed?", "Dafür habe ich auch keine Formel.\\p…Gut. Dann eben ohne. Unseren Eltern sagen wir nichts. Nur dem PROF. Und niemand geht allein. Abgemacht?"),
    ('PromiseThree', "Agreed! All three of us. No matter how dark it gets!\\pAnd now off to bed. Tomorrow, we're sailing!", "Abgemacht! Alle drei. Egal, wie dunkel es wird!\\pUnd jetzt ab ins Bett. Morgen fahren wir!"),
]

ROOM_CODE = '''
@@_EventScript_AfterTheNight::
	lockall
	delay 60
	msgbox @@_Text_NoDream, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_LEDGE
	applymovement LOCALID_PLAYER, @@_Movement_JumpOutOfBed
	waitmovement 0
	msgbox @@_Text_ToThePier, MSGBOX_DEFAULT
	closemessage
	setvar VAR_CORALIA_NIGHT, 3
	releaseall
	end
'''
ROOM_TEXTS = [
    ('NoDream', "… … …\\pYou slept without a dream. For the first time in ages.\\pWas all that real? The fire, the purple cloaks, the king…\\pThere's a petal on your pillow.", "… … …\\pDu hast traumlos geschlafen. Zum ersten Mal seit Langem.\\pWar das alles echt? Das Feuer, die violetten Umhänge, der König…\\pAuf deinem Kissen liegt ein Blütenblatt."),
    ('ToThePier', "Today is the day! MOM and DAD must be at the pier on the SOUTHERN BEACH already!", "Heute geht es los! MAMA und PAPA sind bestimmt schon am Steg am SÜDSTRAND!"),
]


def write_night(R):
    x0, y0, w, h, _, layout = R.mw.MAPS[R.SOUTH]
    assert x0 == 0
    fx, fy = R.mw.FIRE
    at = lambda g, x, y, *a, **k: (R.problems.append('%s: %s at %s' % (NIGHT, g, (x, y))) if (x, y) not in R.far and (x, y) != (fx, fy) else None) or obj(g, x, y - y0, *a, **k)
    people = [at('LINNEA', fx - 2, fy, 'FACE_RIGHT', '@Linnea', local=L), at('CORVIN', fx + 2, fy, 'FACE_LEFT', '@Corvin', local=C),
              at('TM_CAMPFIRE', fx, fy, 'WALK_IN_PLACE_DOWN', '@Fire', local=FIRE), at('LIGHT_SPRITE', fx, fy, 'NONE', '0x0')] + \
        [at(g, x, y, 'FACE_' + d, '@' + n.capitalize(), 'FLAG_TEMP_HIDE_PARTY') for n, g, x, y, d in GUESTS] + \
        [at('ETERNITY_GRUNT_M', fx, fy + 3, 'FACE_UP', '0x0', 'FLAG_TEMP_HIDE_ETERNITY', NYX), at('ETERNITY_GRUNT_F', fx - 1, fy + 3, 'FACE_UP', '0x0', 'FLAG_TEMP_HIDE_ETERNITY', G1_),
         at('ETERNITY_GRUNT_F', fx + 1, fy + 3, 'FACE_UP', '0x0', 'FLAG_TEMP_HIDE_ETERNITY', G2_), at('OBJ_EVENT_GFX_SPECIES(CALYREX_ICE)', fx, fy - 2, 'FACE_DOWN', '0x0', 'FLAG_TEMP_HIDE_CALYREX', KING)]
    for c in (ENTRY, SEAT):
        if c not in R.far:
            R.problems.append('%s: the player at %s' % (NIGHT, c))
    write_map(NIGHT, layout, [], people, [sign(x, y - y0, '@Fire') for x in (fx - 1, fx, fx + 1) for y in (fy - 1, fy)], True, 'MUS_TM_CORALIA_NIGHT', 'MAPSEC_CORALIA_BEACH', 'ROUTE')
    write_scripts(NIGHT, night_code(y0) + lab_().movements(), NIGHT_TEXTS)
