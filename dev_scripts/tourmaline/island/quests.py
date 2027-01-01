"""Tourmaline: four of the seven side stories of CORALIA ISLE. Imported by routes.py, lab.py and stories.py.
   All seven stand in the quest book of the start menu: src/tourmaline/quest_log.c.

   1 HEDDA's log book, 2 SKITTY, 3 RABAN: stories.py (they work with flags)
   4 POST FROM THE CAPTAIN  VAR_QUEST_MAIL    0: TRISTAN sits in the village, 1: four letters are on the way (FLAG_QUEST_LETTER_1-4), 2: done
   5 KING OF THE BEACH      VAR_QUEST_SHOVEL  0: the boy on the western beach, 1: WINGULL is on the southern beach, 2: it is at the lighthouse, 3: has the shovel, 4: done
   6 HIDE-AND-SEEK          VAR_QUEST_HIDE    0: the boy in MOSSGROVE (after the sleeping village), 1-3: MISDREAVUS hides in the MART, the POKéMON CENTER, at the sign
                                              of the woods, 4: back to the well, 5: done
   7 BLACK TRACES           VAR_QUEST_TRACES  0: the assistant in the LAB, 1: three places have to be measured (FLAG_QUEST_TRACE_1-3), 2: the trace leads back to the LAB, 3: done
   Who has finished all seven throws a coin into the fountain of the village (FLAG_QUEST_ALL_DONE)."""
from mapkit import *

FOUND = '\tplayfanfare MUS_OBTAIN_ITEM\n\tmessage @@_Text_%s\n\twaitmessage\n\twaitfanfare\n'


def gives(item, flagline, n=1):
    return '''	giveitem ITEM_%s, %d
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
%s''' % (item, n, flagline)


def text(name, end='\trelease\n\tend\n'):
    return '\tmsgbox @@_Text_%s, MSGBOX_DEFAULT\n%s' % (name, end)

# ------------------------------------------------------------------ 4: the post


def letter(n, var='VAR_QUEST_MAIL'):
    """the first line of somebody who gets letter n"""
    return '\tcall_if_eq VAR_QUEST_MAIL, 1, @@_EventScript_Letter%d\n' % n


def letter_code(n):
    f = 'FLAG_QUEST_LETTER_%d' % n
    return '''
@@_EventScript_Letter%d::
	goto_if_set %s, Common_EventScript_NopReturn
	msgbox @@_Text_LetterHere, MSGBOX_DEFAULT
	playse SE_BALL_TRAY_ENTER
	msgbox @@_Text_Letter, MSGBOX_DEFAULT
	setflag %s
	msgbox @@_Text_LetterThanks, MSGBOX_DEFAULT
	return
''' % (n, f, f)


def with_letter(name, n):
    """somebody who only talks and gets a letter"""
    return '\n@@_EventScript_%s::\n\tlock\n\tfaceplayer\n' % name + letter(n) + text(name) + letter_code(n)


POSTMAN = 53, 72
MAIL_CODE = '''
@@_EventScript_Tristan::
	lock
	faceplayer
	goto_if_eq VAR_QUEST_MAIL, 2, @@_EventScript_TristanDone
	goto_if_eq VAR_QUEST_MAIL, 1, @@_EventScript_TristanWaits
	goto_if_lt VAR_CORALIA_LAB, 3, @@_EventScript_TristanRests
	msgbox @@_Text_TristanAsks, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_TristanLater
''' + FOUND % 'GotLetters' + '''	setvar VAR_QUEST_MAIL, 1
''' + text('TristanRiddles') + '''
@@_EventScript_TristanRests::
''' + text('TristanRests') + '''
@@_EventScript_TristanLater::
''' + text('TristanLater') + '''
@@_EventScript_TristanWaits::
	setvar VAR_0x8004, 0
''' + ''.join('\tcall_if_set FLAG_QUEST_LETTER_%d, @@_EventScript_CountLetter\n' % n for n in (1, 2, 3, 4)) + '''	goto_if_eq VAR_0x8004, 4, @@_EventScript_TristanThanks
	buffernumberstring STR_VAR_1, VAR_0x8004
''' + text('TristanSome', '') + text('TristanRiddles') + '''
@@_EventScript_CountLetter::
	addvar VAR_0x8004, 1
	return

@@_EventScript_TristanThanks::
''' + text('TristanThanks', '') + '\tplayse SE_BALL_TRAY_ENTER\n' + text('CaptainLetter', '') + gives('NEVER_MELT_ICE', '\tgiveitem ITEM_RARE_CANDY\n\tsetvar VAR_QUEST_MAIL, 2\n') + '''@@_EventScript_TristanDone::
''' + text('TristanDone') + '''
@@_EventScript_PostBird::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PELIPPER, CRY_MODE_NORMAL
''' + text('PostBird', '\twaitmoncry\n\trelease\n\tend\n')
MAIL_TEXTS = [
    ('TristanRests', "Ow… Give me a minute. I'm TRISTAN, the postman. The storm blew me and PELIPPER straight into your fountain.", "Autsch… Einen Moment noch. Ich bin TRISTAN, der Postbote. Der Sturm hat mich und PELIPPER geradewegs in euren Brunnen geweht."),
    ('TristanAsks', "I'm TRISTAN, the postman. The storm blew us straight into the fountain. PELIPPER has a sore wing, and I've got a sore everything.\\pThere are four letters left in the bag. All from the same captain! But the ink of the names has run, only the back is still legible.\\pWould you deliver them for me?",
     "Ich bin TRISTAN, der Postbote. Der Sturm hat uns geradewegs in den Brunnen geweht. PELIPPER tut der Flügel weh, und mir tut alles weh.\\pIn der Tasche sind noch vier Briefe. Alle von demselben Kapitän! Nur ist die Tinte der Namen verlaufen, bloß die Rückseite kann man noch lesen.\\pTrägst du sie für mich aus?"),
    ('GotLetters', "{PLAYER} received four damp LETTERS!", "{PLAYER} erhält vier feuchte BRIEFE!"),
    ('TristanRiddles', "This is what it says on the back:\\p“For the one whose flowers only get up at night.”\\p“For the one who has been waiting for the same wave for three years.”\\p“For the one who paints a tower that never keeps still.”\\p“For the one whose medicine is as bitter as his laugh is sweet.”\\pThey all live here on the isle!",
     "Auf der Rückseite steht:\\p“Für die, deren Blumen erst nachts aufstehen.”\\p“Für den, der seit drei Jahren auf dieselbe Welle wartet.”\\p“Für die, die einen Turm malt, der nie stillhält.”\\p“Für den, dessen Medizin so bitter ist wie sein Lachen süß.”\\pSie leben alle hier auf der Insel!"),
    ('TristanLater', "No problem. Letters are patient. That's the best thing about them.", "Kein Problem. Briefe sind geduldig. Das ist das Beste an ihnen."),
    ('TristanSome', "Delivered so far: {STR_VAR_1} of 4! Shall I read you the backs again?", "Schon zugestellt: {STR_VAR_1} von 4! Ich lese dir die Rückseiten noch mal vor."),
    ('TristanThanks', "All four? With THOSE addresses? You should wear my cap!\\pLook what was stuck to the bottom of the bag. A fifth one! It says: “For whoever carries my letters.” So it's yours!",
     "Alle vier? Bei DEN Adressen? Eigentlich gehört dir meine Mütze!\\pSchau mal, was ganz unten in der Tasche klebte. Ein fünfter! Darauf steht: “An alle, die meine Briefe tragen.” Also ist er für dich!"),
    ('CaptainLetter', "“Dear stranger! I'm JONTE, and this is my home isle. I left it on the back of my LAPRAS.\\p“Remember the star that fell into the sea? I dived for it. It was no star. It was black, and it hummed, like somebody crying in their sleep.\\p“LAPRAS froze the sea around it so that it couldn't drift away. A piece of that ice is in the envelope. It hasn't melted to this day.\\p“If you should ever sail to the mainland: at three o'clock at night, don't look into the water. JONTE.”",
     "“Hallo, wer auch immer du bist! Ich bin JONTE, und das hier ist meine Heimatinsel. Ich habe sie auf dem Rücken meines LAPRAS verlassen.\\p“Weißt du noch, der Stern, der ins Meer fiel? Ich bin nach ihm getaucht. Es war kein Stern. Er war schwarz, und er summte, wie jemand, der im Schlaf weint.\\p“LAPRAS hat das Meer um ihn herum eingefroren, damit er nicht forttreibt. Ein Stück von dem Eis liegt im Umschlag. Es ist bis heute nicht geschmolzen.\\p“Falls du je aufs Festland fährst: Schau um drei Uhr nachts nicht ins Wasser. JONTE.”"),
    ('TristanDone', "PELIPPER is flapping again! One more day, and we'll fly. Until then, I'll enjoy your fountain. From the outside.", "PELIPPER flattert schon wieder! Noch ein Tag, dann fliegen wir los. Bis dahin genieße ich euren Brunnen. Von außen."),
    ('PostBird', "PELIPPER: Pelii!\\pIt opens its beak. There's a stamp stuck to its tongue.", "PELIPPER: Peliii!\\pEs macht den Schnabel auf. Auf der Zunge klebt eine Briefmarke."),
]
VILLAGE_LETTER = [
    ('LetterHere', "My flowers only get up at night, that's right. Evening primroses! …A letter? For me?", "Meine Blumen stehen erst nachts auf, das stimmt. Nachtkerzen! …Ein Brief? Für mich?"),
    ('Letter', "“Dear sister! Do you still talk to your flowers? Tell them something from me: I've seen a coast where a whole forest hums at night.\\p“I'm collecting the seeds. The house will be too small for them. JONTE.”",
     "“Liebe Schwester! Redest du noch mit deinen Blumen? Bestell ihnen etwas von mir: Ich habe eine Küste gesehen, an der nachts ein ganzer Wald summt.\\p“Ich sammle dir die Samen. Dein Haus wird dafür zu klein sein. JONTE.”"),
    ('LetterThanks', "JONTE… My little brother. I've watered his room for eleven years, so to speak.\\pThank you, my dear. He's alive! He's ALIVE!", "JONTE… Mein kleiner Bruder. Seit elf Jahren halte ich sein Zimmer bereit.\\pDanke dir. Er lebt! Er LEBT!"),
]
WEST_LETTER = [
    ('LetterHere', "The same wave for three years, that's me! What's that? A letter? It smells of the open sea!", "Drei Jahre dieselbe Welle, das bin ich! Was ist das? Ein Brief? Der riecht nach hoher See!"),
    ('Letter', "“Hey, sandbank! I've met your wave. Green, as high as a house, with a white beard. It says hello and that it's taking the long way round.\\p“Stay where you are! JONTE.”", "“He, du Sandbank! Ich habe deine Welle getroffen. Grün, hoch wie ein Haus, mit weißem Bart. Sie lässt grüßen, sie nimmt den langen Weg.\\p“Bleib, wo du bist! JONTE.”"),
    ('LetterThanks', "I KNEW it! Three years, and they all laughed at me!\\pNow I only have to learn how to surf.", "Ich WUSSTE es! Drei Jahre, und alle haben mich ausgelacht!\\pJetzt muss ich nur noch surfen lernen."),
]
COAST_LETTER = [
    ('LetterHere', "A tower that never keeps still? Oh, that must be mine! A letter for me?", "Ein Turm, der nie stillhält? Oh, das ist wohl meiner! Ein Brief für mich?"),
    ('Letter', "“Dear painter! Your picture hangs in my cabin. When I can't see the light any more, I look at yours.\\p“Lately, it flickers. Every night at three. Yes, the painted one! JONTE.”", "“Liebe Malerin! Dein Bild hängt in meiner Kajüte. Wenn ich das Licht nicht mehr sehe, schaue ich deins an.\\p“Seit Kurzem flackert es. Jede Nacht um drei. Ja, das gemalte! JONTE.”"),
    ('LetterThanks', "A painted light that flickers? He's been at sea for too long.\\p…Then again, I used blue paint with splinters of glass from the lamp in it. Hm.", "Ein gemaltes Licht, das flackert? Er ist zu lange auf See.\\p…Andererseits habe ich Farbe mit Glassplittern aus der Lampe benutzt. Hm."),
]
HERB_LETTER = [
    ('LetterHere', "Bitter medicine, sweet laugh? Hahaha! That can only be me! Give me that letter!", "Bittere Medizin, süßes Lachen? Hahaha! Das kann nur ich sein! Her mit dem Brief!"),
    ('Letter', "“Old friend! LAPRAS had a cough. I gave it your powder. It hasn't coughed since. It hasn't looked at me since, either.\\p“Please send another kilo. JONTE.”", "“Alter Freund! LAPRAS hatte Husten. Ich habe ihm dein Pulver gegeben. Seitdem hustet es nicht mehr. Seitdem schaut es mich auch nicht mehr an.\\p“Schick bitte noch ein Kilo. JONTE.”"),
    ('LetterThanks', "Hahaha! That's how it has to be! If they're offended, they're healthy!", "Hahaha! So muss das sein! Wer beleidigt ist, ist gesund!"),
]

# ------------------------------------------------------------------ 5: the shovel of SANDYGAST

GULL_COAST = 92, 86
JUMP = ['LOCALID_WEST_PALOSSAND', 'LOCALID_WEST_SANDYGAST_1', 'LOCALID_WEST_SANDYGAST_5']


def shovel_west():
    from lab import move, WAIT
    dance = ''.join(move(who, 'jump_in_place_down', 'jump_in_place_down') for who in JUMP) + WAIT
    return '''
@@_EventScript_Boy::
	lock
	faceplayer
	goto_if_lt VAR_CORALIA_LAB, 3, @@_EventScript_BoyCounts
	goto_if_eq VAR_QUEST_SHOVEL, 0, @@_EventScript_BoyAsks
	goto_if_eq VAR_QUEST_SHOVEL, 3, @@_EventScript_BoyShovel
	goto_if_eq VAR_QUEST_SHOVEL, 4, @@_EventScript_BoyHappy
''' + text('BoyWaits') + '''
@@_EventScript_BoyCounts::
''' + text('Boy') + '''
@@_EventScript_BoyHappy::
''' + text('BoyHappy') + '''
@@_EventScript_BoyAsks::
	playmoncry SPECIES_SANDYGAST, CRY_MODE_WEAK
''' + text('BoyAsks', '\twaitmoncry\n') + '''	setvar VAR_QUEST_SHOVEL, 1
''' + text('BoyWaits') + '''
@@_EventScript_BoyShovel::
''' + text('BoyShovel', '\tclosemessage\n') + '''	playse SE_M_SAND_ATTACK
	delay 30
	playmoncry SPECIES_SANDYGAST, CRY_MODE_NORMAL
''' + dance + '''	waitmoncry
	playmoncry SPECIES_PALOSSAND, CRY_MODE_NORMAL
''' + dance + text('CastleThanks', '\twaitmoncry\n') + gives('SOFT_SAND', '') + '''	setvar VAR_QUEST_SHOVEL, 4
	msgbox @@_Text_SmallOneAsks, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_SmallOneStays
	givemon SPECIES_SANDYGAST, 10
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, @@_EventScript_SmallOneStays
''' + FOUND % 'SmallOneComes' + text('BoyHappy') + '''
@@_EventScript_SmallOneStays::
''' + text('SmallOneStays')


WEST_TEXTS = [
    ('BoyAsks', "One, two, three… six. SIX SANDYGAST have a shovel on their heads. The seventh is crying!\\pWithout a shovel it isn't a sand castle, it says. Only a heap.\\pA WINGULL stole it! It flew to the beach in the SOUTH. Please get it back!",
     "Eins, zwei, drei… sechs. SECHS SANKABUH haben eine Schaufel auf dem Kopf. Das siebte weint!\\pOhne Schaufel ist es keine Burg, sagt es. Nur ein Haufen.\\pEin WINGULL hat sie geklaut! Es ist zum Strand im SÜDEN geflogen. Bitte hol sie zurück!"),
    ('BoyWaits', "I'm staying with the little one. It's building itself up again and again, and then it crumbles.\\pThe WINGULL with the red shovel must be somewhere on the coast!", "Ich bleibe bei dem Kleinen. Es baut sich immer wieder auf, und dann bröckelt es.\\pDas WINGULL mit der roten Schaufel muss irgendwo an der Küste sein!"),
    ('BoyShovel', "The red shovel! You've got it! Quick, put it on! No, the other way round! Yes!", "Die rote Schaufel! Du hast sie! Schnell, setz sie ihm auf! Nein, andersherum! Ja!"),
    ('CastleThanks', "PALOSSAND: SAAAAND!\\pThe big castle bows its tower down to the ground in front of you. From one of its windows trickles something soft.", "COLOSSAND: SAAAAAND!\\pDie große Burg neigt ihren Turm vor dir bis auf den Boden. Aus einem ihrer Fenster rieselt etwas Weiches."),
    ('SmallOneAsks', "The little SANDYGAST with the red shovel hops around your feet. It wants to see other beaches!\\pTake it with you?", "Das kleine SANKABUH mit der roten Schaufel hüpft um deine Füße. Es will andere Strände sehen!\\pNimmst du es mit?"),
    ('SmallOneComes', "SANDYGAST with the red shovel joins {PLAYER}!", "SANKABUH mit der roten Schaufel schließt sich {PLAYER} an!"),
    ('SmallOneStays', "It thinks for a moment and settles down next to the big castle. Here it's prince, after all!", "Es überlegt kurz und kuschelt sich an die große Burg. Hier ist es schließlich Prinz!"),
    ('BoyHappy', "The big castle has counted them, too. All shovels are there!\\pThe King of the Beach has knighted you. That's what the bow means.", "Die große Burg hat auch nachgezählt. Alle Schaufeln sind da!\\pDer König vom Strand hat dich zum Ritter geschlagen. Das bedeutet nämlich die Verbeugung."),
]
SOUTH_TRANSITION = '''	clearflag FLAG_TEMP_HIDE_GULL
	call_if_eq VAR_QUEST_SHOVEL, 2, @@_EventScript_GullIsGone
'''
SOUTH_CODE = '''
@@_EventScript_GullIsGone::
	setflag FLAG_TEMP_HIDE_GULL
	return

@@_EventScript_Wingull::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	goto_if_eq VAR_QUEST_SHOVEL, 1, @@_EventScript_GullFlees
''' + text('Wingull', '\twaitmoncry\n\trelease\n\tend\n') + '''
@@_EventScript_GullFlees::
''' + text('GullFlees', '\twaitmoncry\n\tclosemessage\n') + '''	playse SE_M_FLY
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_CORALIA_GULL
	setflag FLAG_TEMP_HIDE_GULL
	setvar VAR_QUEST_SHOVEL, 2
	delay 20
	fadescreen FADE_FROM_BLACK
''' + text('GullGone')
SOUTH_TEXTS = [
    ('GullFlees', "WINGULL: Gull?\\pThere's a little red shovel sticking out of its beak! It looks at you. You look at it…", "WINGULL: Guuull?\\pAus seinem Schnabel ragt eine kleine rote Schaufel! Es schaut dich an. Du schaust es an…"),
    ('GullGone', "It flew off! To the EAST, towards the lighthouse, with the shovel.", "Weg ist es! Nach OSTEN, Richtung Leuchtturm, samt Schaufel."),
]
COAST_TRANSITION = '''	setflag FLAG_TEMP_HIDE_GULL
	call_if_eq VAR_QUEST_SHOVEL, 2, @@_EventScript_GullIsHere
'''
COAST_CODE = '''
@@_EventScript_GullIsHere::
	clearflag FLAG_TEMP_HIDE_GULL
	return

@@_EventScript_Gull::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_ENCOUNTER
''' + text('GullDefends', '\twaitmoncry\n\tclosemessage\n') + '''	setwildbattle SPECIES_WINGULL, 9, ITEM_NONE
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, @@_EventScript_GullLaughs
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, @@_EventScript_GullLaughs
	goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, @@_EventScript_GullLaughs
	setvar VAR_QUEST_SHOVEL, 3
	removeobject LOCALID_COAST_GULL
	setflag FLAG_TEMP_HIDE_GULL
''' + FOUND % 'GotShovel' + text('ShovelBack') + '''
@@_EventScript_GullLaughs::
''' + text('GullLaughs')
COAST_TEXTS = [
    ('GullDefends', "WINGULL: Guuuull!\\pIt has built itself a nest out of driftwood, bottle tops and one red shovel. It isn't going to give it back without a fight!", "WINGULL: Guuuull!\\pEs hat sich ein Nest gebaut, aus Treibholz, Kronkorken und einer roten Schaufel. Kampflos gibt es die nicht wieder her!"),
    ('GullLaughs', "WINGULL: Gull, gull, gull!\\pIt's laughing. It's definitely laughing.", "WINGULL: Guck, guck, guck!\\pEs lacht. Es lacht eindeutig."),
    ('GotShovel', "{PLAYER} got the little RED SHOVEL back!", "{PLAYER} hat die kleine ROTE SCHAUFEL zurück!"),
    ('ShovelBack', "Somebody on the beach in the WEST is waiting for it!", "Am Strand im WESTEN wartet jemand darauf!"),
]

# ------------------------------------------------------------------ 6: hide-and-seek with MISDREAVUS


def hide_grove():
    import dream
    return '''
@@_EventScript_Boy::
	lock
	faceplayer
	goto_if_lt VAR_CORALIA_DREAM, 5, @@_EventScript_BoyEcho
	goto_if_eq VAR_QUEST_HIDE, 0, @@_EventScript_BoyPlays
	goto_if_eq VAR_QUEST_HIDE, 1, @@_EventScript_Rhyme1
	goto_if_eq VAR_QUEST_HIDE, 2, @@_EventScript_Rhyme2
	goto_if_eq VAR_QUEST_HIDE, 3, @@_EventScript_Rhyme3
	goto_if_eq VAR_QUEST_HIDE, 4, @@_EventScript_BoyWell
''' + text('BoyAfterGame') + '''
@@_EventScript_BoyEcho::
''' + text('Boy') + '''
@@_EventScript_BoyWell::
''' + text('BoyWell') + '''
@@_EventScript_BoyPlays::
	msgbox @@_Text_BoyPlays, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_BoyPity
	setvar VAR_QUEST_HIDE, 1
	playmoncry SPECIES_MISDREAVUS, CRY_MODE_NORMAL
''' + text('BoyCounts', '\twaitmoncry\n') + ''.join('@@_EventScript_Rhyme%d::\n' % i + text('Rhyme%d' % i) + '\n' for i in (1, 2, 3)) + '''@@_EventScript_BoyPity::
''' + text('BoyPity') + found('SignWoods', 3) + '''
@ the last hiding place is the first one
@@_EventScript_WellGame::
	lockall
	playse SE_M_NIGHTMARE
	fadescreen FADE_TO_BLACK
	clearflag FLAG_TEMP_HIDE_NIGHTMARE
	addobject ''' + dream.GH + '''
	delay 20
	fadescreen FADE_FROM_BLACK
	playmoncry SPECIES_MISDREAVUS, CRY_MODE_NORMAL
''' + text('GameOver', '\twaitmoncry\n') + '''	giveitem ITEM_SPELL_TAG
	goto_if_eq VAR_RESULT, FALSE, @@_EventScript_GameBagFull
	setvar VAR_QUEST_HIDE, 5
''' + text('GameThanks', '') + '''	goto @@_EventScript_GhostLeaves

@@_EventScript_GameBagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
@@_EventScript_GhostLeaves::
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject ''' + dream.GH + '''
	setflag FLAG_TEMP_HIDE_NIGHTMARE
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end
'''


def found(sign, n):
    """a sign or a piece of furniture where MISDREAVUS hides in round n"""
    return '''
@@_EventScript_%(s)s::
	lockall
	goto_if_eq VAR_QUEST_HIDE, %(n)d, @@_EventScript_Found
	msgbox @@_Text_%(s)s, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_Found::
	msgbox @@_Text_Giggles, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MISDREAVUS, CRY_MODE_ENCOUNTER
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox @@_Text_Found, MSGBOX_DEFAULT
	waitmoncry
	playse SE_SUCCESS
	setvar VAR_QUEST_HIDE, %(m)d
	msgbox @@_Text_NextRound, MSGBOX_DEFAULT
	releaseall
	end
''' % dict(s=sign, n=n, m=n + 1)


RHYMES = [("“Round and brown, and full to the brim, where berries sleep, I'm hiding therein!”", "“Rund und voll und süß und rot, hier riecht es nach Beerenbrot!”"),
          ("“Where the tired are made fit again, there's something green, and I'm sitting right in!”", "“Wo man müde Freunde heilt, hab ich still im Grün verweilt!”"),
          ("“Where the village comes to an end, look at the board, my clever friend!”", "“Wo das Dorf zu Ende geht, sitz ich dort, wo etwas steht!”")]
HIDE_TEXTS = [
    ('BoyPlays', "The one in the well isn't an echo at all, it's MISDREAVUS! It wants to play hide-and-seek. But all the others run away as soon as it says boo.\\pI'm not allowed to go into the forest alone. Will you play with it?",
     "Das im Brunnen ist gar kein Echo, das ist TRAUNFUGIL! Es will Verstecken spielen. Aber alle anderen rennen weg, sobald es Buh macht.\\pUnd ich darf nicht allein an den Waldrand. Spielst du mit ihm?"),
    ('BoyCounts', "Hurray! Close your eyes! Eighteen, seventeen… Don't peek! …two, one!\\pIt has left us a rhyme for every hiding place. I've learned them by heart!", "Juhu! Augen zu! Achtzehn, siebzehn… Nicht schummeln! …zwei, eins!\\pZu jedem Versteck hat es uns einen Reim gesagt. Ich kann sie alle auswendig!"),
    ('BoyPity', "Pity. It's humming so sadly again…", "Schade. Es summt schon wieder so traurig…"),
] + [('Rhyme%d' % (i + 1), "Hiding place number %d! The rhyme goes like this:\\p%s" % (i + 1, en), "Versteck Nummer %d! Der Reim geht so:\\p%s" % (i + 1, de)) for i, (en, de) in enumerate(RHYMES)] + [
    ('BoyWell', "Three times found! It said: “Whoever finds me three times may come and visit me.”\\pIt has to be sitting in its WELL!", "Dreimal gefunden! Es hat gesagt: “Wer mich dreimal findet, darf mich besuchen.”\\pBestimmt sitzt es in seinem BRUNNEN!"),
    ('BoyAfterGame', "Now we play every evening! When it says boo, I say boo back. Then it gets a fright and laughs.", "Jetzt spielen wir jeden Abend! Wenn es Buh macht, mache ich auch Buh. Dann erschrickt es und lacht."),
    ('Giggles', "EAST: BLOSSOM WOODS\\p…The sign is giggling.", "OSTEN: BLÜTENWALD\\p…Das Schild kichert."),
    ('Found', "MISDREAVUS: Dreee-BOO!!\\pYou've got it! It was hiding flat behind the board.", "TRAUNFUGIL: Traun-BUUUH!!\\pErwischt! Es hatte sich ganz flach hinter dem Brett versteckt."),
    ('NextRound', "It turns a somersault for joy and floats off, towards the middle of the village.", "Es schlägt vor Freude einen Purzelbaum und schwebt davon, zur Mitte des Dorfs."),
    ('GameOver', "MISDREAVUS: Dreeea!\\pIt spins around you, and this time nobody runs away. You laugh together until the well echoes.\\pIt takes something out of its necklace.", "TRAUNFUGIL: Trauuun!\\pEs wirbelt um dich herum, und diesmal rennt niemand weg. Ihr lacht zusammen, bis der Brunnen hallt.\\pEs nimmt etwas aus seiner Kette."),
    ('GameThanks', "A slip of paper with a crooked drawing: the two of you, hand in ribbon.\\pBelow it, there's something small and black. A shadow with one eye. It's crossed out, seven times.", "Ein Zettel mit einer krakeligen Zeichnung: ihr beide, Hand in Band.\\pDarunter ist etwas Kleines, Schwarzes. Ein Schatten mit einem Auge. Es ist durchgestrichen, siebenmal."),
]
MART_TEXTS = [
    ('Giggles', "A barrel full of fresh berries. Your stomach growls.\\p…The barrel growls back. Then it giggles.", "Ein Fass voller frischer Beeren. Dir knurrt der Magen.\\p…Das Fass knurrt zurück. Dann kichert es."),
    ('Found', "MISDREAVUS: Dreee-BOO!!\\pBerries roll across the floor. Found!", "TRAUNFUGIL: Traun-BUUUH!!\\pBeeren kullern über den Boden. Gefunden!"),
    ('NextRound', "It licks juice from its necklace and disappears through the wall.\\pThe boy at the well knows the next rhyme!", "Es leckt sich den Saft von der Kette und verschwindet durch die Wand.\\pDer Junge am Brunnen kennt den nächsten Reim!"),
]
CENTER_TEXTS = [
    ('Giggles', "Berry bushes. A little sign says: “For hungry POKéMON”\\p…Somebody has written “AND GHOSTS” underneath.", "Beerensträucher. Auf einem Schildchen steht: “Für hungrige POKéMON”\\p…Darunter hat jemand “UND GEISTER” gekritzelt."),
    ('Found', "MISDREAVUS: Dreee-BOO!!\\pThe NURSE drops a tray. Found!", "TRAUNFUGIL: Traun-BUUUH!!\\pHinter dir fällt der SCHWESTER ein Tablett herunter. Gefunden!"),
    ('NextRound', "It bows to the NURSE as an apology and floats through the ceiling.\\pThe boy at the well knows the last rhyme!", "Es verbeugt sich zur Entschuldigung vor der SCHWESTER und schwebt durch die Decke.\\pDer Junge am Brunnen kennt den letzten Reim!"),
]

# ------------------------------------------------------------------ 7: black traces


def trace(script, n, then=None):
    """a place that can be measured, else it says what it always says"""
    return '''
@@_EventScript_%(s)s::
	lockall
	goto_if_ne VAR_QUEST_TRACES, 1, %(t)s
	goto_if_set FLAG_QUEST_TRACE_%(n)d, %(t)s
	playse SE_PIN
	delay 20
	playse SE_PIN
	delay 20
	playse SE_PIN
	msgbox @@_Text_Trace, MSGBOX_DEFAULT
	setflag FLAG_QUEST_TRACE_%(n)d
	goto_if_unset FLAG_QUEST_TRACE_1, @@_EventScript_%(s)sMore
	goto_if_unset FLAG_QUEST_TRACE_2, @@_EventScript_%(s)sMore
	goto_if_unset FLAG_QUEST_TRACE_3, @@_EventScript_%(s)sMore
	setvar VAR_QUEST_TRACES, 2
	playse SE_NOT_EFFECTIVE
	msgbox CoraliaIsle_Text_TraceAll, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_%(s)sMore::
	msgbox CoraliaIsle_Text_TraceMore, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_%(s)sText::
	msgbox @@_Text_%(s)s, MSGBOX_DEFAULT
	releaseall
	end
''' % dict(s=script, n=n, t=then or '@@_EventScript_%sText' % script)


FOUNTAIN_CODE = trace('Fountain', 1, '@@_EventScript_FountainWish') + '''
@ all seven stories have been told
@@_EventScript_FountainWish::
	goto_if_set FLAG_QUEST_ALL_DONE, @@_EventScript_FountainLights
	goto_if_unset FLAG_RECEIVED_KEEPER_GIFT, @@_EventScript_FountainText
	goto_if_unset FLAG_RECEIVED_SKITTY_GIFT, @@_EventScript_FountainText
	goto_if_unset FLAG_RECEIVED_RABAN_GIFT, @@_EventScript_FountainText
	goto_if_lt VAR_QUEST_MAIL, 2, @@_EventScript_FountainText
	goto_if_lt VAR_QUEST_SHOVEL, 4, @@_EventScript_FountainText
	goto_if_lt VAR_QUEST_HIDE, 5, @@_EventScript_FountainText
	goto_if_lt VAR_QUEST_TRACES, 3, @@_EventScript_FountainText
	msgbox @@_Text_WishCoin, MSGBOX_DEFAULT
	closemessage
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	delay 40
	fadescreen FADE_FROM_WHITE
	msgbox @@_Text_WishLights, MSGBOX_DEFAULT
	giveitem ITEM_LUCKY_EGG
	goto_if_eq VAR_RESULT, FALSE, @@_EventScript_WishBagFull
	setflag FLAG_QUEST_ALL_DONE
	msgbox @@_Text_WishDone, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_WishBagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_FountainLights::
	msgbox @@_Text_FountainLights, MSGBOX_DEFAULT
	releaseall
	end
'''
FOUNTAIN_TEXTS = [
    ('Trace', "The METER beeps! Down at the bottom, between the coins, lies a black crumb. The water around it is ice-cold.\\p“Reading 1: three o'clock at night. Fell from above.”", "Das MESSGERÄT piept! Unten am Grund, zwischen den Münzen, liegt ein schwarzer Krümel. Das Wasser drumherum ist eiskalt.\\p“Messung: drei Uhr nachts. Von oben gefallen.”"),
    ('TraceMore', "The needle is still trembling. There must be more places like this!", "Die Nadel zittert noch. Es muss noch mehr solche Orte geben!"),
    ('TraceAll', "Three places, three readings! The needle spins once all the way round…\\p…and points to the village. Straight at the LAB of PROF. CEDAR!", "Drei Orte, drei Messungen! Die Nadel dreht sich einmal ganz im Kreis…\\p…und zeigt zum Dorf. Genau auf das LABOR von PROF. ZEDER!"),
    ('WishCoin', "Seven stories, and you know how each of them ends.\\pYou throw a coin into the fountain.", "Sieben Geschichten, und du weißt von jeder, wie sie ausgeht.\\pDu wirfst eine Münze in den Brunnen."),
    ('WishLights', "Seven little lights rise from the water! One smells of ink, one of sand, one giggles…\\pFor a moment, they stand above the village like stars. Something floats on the water.", "Sieben kleine Lichter steigen aus dem Wasser! Eins riecht nach Tinte, eins nach Sand, eins kichert…\\pEinen Moment lang stehen sie wie Sterne über dem Dorf. Auf dem Wasser schwimmt etwas."),
    ('WishDone', "HEDDA, the first keeper, came to an isle where nobody lived.\\pToday, everybody here knows your name.", "HEDDA, die erste Wärterin, kam auf eine Insel, auf der niemand wohnte.\\pHeute kennt hier jeder deinen Namen."),
    ('FountainLights', "Among the coins, seven of them glow a little.", "Zwischen all den Münzen leuchten sieben ein kleines bisschen."),
]
STUMP_TEXTS = [('Trace', "The METER beeps! The rings of the tree are all light. Only the outermost one is black as coal.\\p“Reading: the tree was still growing when it happened. Then it stopped within one night.”", "Das MESSGERÄT piept! Alle Ringe des Baums sind hell. Nur der äußerste ist schwarz wie Kohle.\\p“Messung: Der Baum wuchs noch, als es geschah. Dann blieb er in einer einzigen Nacht stehen.”")]
POOL_TEXTS = [('Trace', "The METER beeps! The tiny STARYU is holding its arms protectively around something. Its core is flashing.\\pA black crumb! As soon as the light of STARYU falls on it, it turns to dust.\\p“Reading: light helps.”", "Das MESSGERÄT piept! Das winzige STERNDU hält schützend die Arme um etwas. Sein Kern blinkt.\\pEin schwarzer Krümel! Sobald das Licht von STERNDU darauf fällt, zerfällt er zu Staub.\\p“Messung: Licht hilft.”")]

LAB_CODE = '''
@@_EventScript_AideQuest::
	goto_if_ge VAR_QUEST_TRACES, 3, Common_EventScript_NopReturn
	goto_if_lt VAR_CORALIA_LAB, 3, Common_EventScript_NopReturn
	goto_if_eq VAR_QUEST_TRACES, 2, @@_EventScript_AideHears
	goto_if_eq VAR_QUEST_TRACES, 1, @@_EventScript_AideWaits
	msgbox @@_Text_AideAsks, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_AideLater
''' + FOUND % 'GotMeter' + '''	setvar VAR_QUEST_TRACES, 1
@@_EventScript_AideWaits::
''' + text('AideWaits') + '''
@@_EventScript_AideLater::
''' + text('AideLater') + '''
@@_EventScript_AideHears::
''' + text('AideHears', '\tclosemessage\n') + '''	playse SE_M_BITE
	delay 30
	playse SE_M_BITE
	delay 30
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playmoncry SPECIES_SABLEYE, CRY_MODE_ENCOUNTER
''' + text('EaterFound', '\twaitmoncry\n\tclosemessage\n') + '''	setwildbattle SPECIES_SABLEYE, 11, ITEM_NONE
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, @@_EventScript_EaterEats
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, @@_EventScript_EaterEats
	goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, @@_EventScript_EaterEats
	call_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, @@_EventScript_EaterGoes
''' + text('EaterMark', '') + text('AideThanks', '') + gives('SCOPE_LENS', '\tsetvar VAR_QUEST_TRACES, 3\n') + text('AideTells') + '''
@@_EventScript_EaterGoes::
''' + text('EaterGoes', '\treturn\n') + '''
@@_EventScript_EaterEats::
''' + text('EaterEats')
LAB_TEXTS = [
    ('AideAsks', "Psst! {PLAYER}! The PROFESSOR mustn't know about this yet. Since that night, black crumbs have been lying all over the isle. They're cold, and they hum!\\pI've built a METER. But I can't leave the LAB alone. Would you measure three places for me?",
     "Pssst! {PLAYER}! Der PROFESSOR soll das noch nicht wissen. Seit jener Nacht liegen überall auf der Insel schwarze Krümel. Sie sind kalt, und sie summen!\\pIch habe ein MESSGERÄT gebaut. Aber ich kann das LABOR nicht allein lassen. Würdest du für mich an drei Orten messen?"),
    ('GotMeter', "{PLAYER} received a rattling METER!", "{PLAYER} erhält ein klapperndes MESSGERÄT!"),
    ('AideWaits', "Three places where people saw something fall:\\pThe FOUNTAIN here in the village, the old tree STUMP on the INLAND PATH, right in front of MOSSGROVE, and a TIDE POOL on the LIGHTHOUSE WAY.\\pJust hold it there. It'll beep. If it smokes, let go.",
     "Drei Orte, an denen jemand etwas fallen sah:\\pDer BRUNNEN hier im Dorf, der alte BAUMSTUMPF auf dem INSELPFAD, kurz vor MOOSHAIN, und ein GEZEITENBECKEN am LEUCHTTURMWEG.\\pEinfach hinhalten. Es piept dann. Wenn es qualmt, loslassen."),
    ('AideLater', "Pity! Then I'll go myself. Some day. When I'm no longer so scared.", "Schade! Dann gehe ich eben selbst. Irgendwann. Wenn ich mich traue."),
    ('AideHears', "All three measured? And the needle points HERE? That can't be. There's nothing black in here except the coffee…\\p…Do you hear that, too? That crunching?", "Alle drei gemessen? Und die Nadel zeigt HIERHER? Das kann nicht sein. Hier ist nichts schwarz außer dem Kaffee…\\p…Hörst du das auch? Dieses Knuspern?"),
    ('EaterFound', "Behind the glass case, two gems light up. No, they're eyes!\\pA SABLEYE is eating the crumbs from the sample drawer, one by one, like biscuits!", "Hinter der Glasvitrine leuchten zwei Edelsteine auf. Nein, das sind Augen!\\pEin ZOBIRIS futtert die Krümel aus der Probenschublade, einen nach dem anderen, wie Kekse!"),
    ('EaterEats', "It has crept back behind the glass case and goes on crunching as if nothing had happened.", "Es ist zurück hinter die Vitrine gekrochen und knuspert weiter, als wäre nichts gewesen."),
    ('EaterGoes', "SABLEYE sinks into its own shadow and is gone. Only a dark patch remains on the floor.", "ZOBIRIS versinkt in seinem eigenen Schatten und ist weg. Nur ein dunkler Fleck bleibt am Boden."),
    ('EaterMark', "It has lost something: a small ribbon, as black as the night, with a sign on it. A circle that bites its own tail.", "Es hat etwas verloren: ein Bändchen, schwarz wie die Nacht, mit einem Zeichen darauf. Ein Kreis, der sich selbst in den Schwanz beißt."),
    ('AideThanks', "Wild POKéMON don't wear ribbons. Somebody SENT it. To collect the crumbs!\\pI don't need the METER any more, I'd rather not measure anything for a while. The lens in it is good, though. Take it!", "Wilde POKéMON tragen keine Bändchen. Jemand hat es GESCHICKT. Um die Krümel einzusammeln!\\pDas MESSGERÄT brauche ich nicht mehr, ich messe jetzt erst mal lieber gar nichts. Aber die Linse darin ist gut. Nimm sie!"),
    ('AideTells', "A circle without an end. ETERNITY… I'll have to tell the PROFESSOR after all.", "Ein Kreis ohne Ende. EWIGKEIT… Ich muss es dem PROFESSOR wohl doch erzählen."),
]
