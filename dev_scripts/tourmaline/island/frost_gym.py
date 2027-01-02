"""Tourmaline: the GYM of FIRNHEIM, where EINAR leads (ELECTRIC). Imported by frost.py; the room is in frost_rooms.py, the three fields in frost_halls.json.
   Three fields of glass tiles lie between the door and EINAR. Under most of them, there is current: who steps on one gets a shock and slides back to
   the edge. The switch before every field lets the northern lights shine through the safe tiles for a moment; one has to remember the way.
   VAR_TEMP_1 is 1 as soon as EINAR is beaten: then all the tiles shine and the current is off."""
import json
from mapkit import *
import frost
from lab import move, movements, WAIT, ME, UP

GYM = frost.GYM
TRAINERS = (('Emil', 'YOUNGSTER', 1, 30, 'FACE_RIGHT', 4), ('Jule', 'LASS', 11, 22, 'FACE_LEFT', 4), ('Falk', 'MAN_3', 1, 23, 'FACE_RIGHT', 4), ('Smilla', 'WOMAN_5', 11, 14, 'FACE_LEFT', 4))


def tiles(cells, lit):
    return ''.join('\tsetmetatile %d, %d, 0x%X, FALSE\n' % (x, y, b if lit else a) for x, y, a, b in cells)


def write(R):
    G = frost.HALLS['gym']
    fields = [(f['y'], {tuple(c) for c in f['way']}, tuple(f['switch']), G['cells']['field%d' % i]) for i, f in enumerate(G['fields'])]
    coords, signs = [], []
    code = r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, @@_OnLoad
	.byte 0

@@_OnTransition:
	setvar VAR_TEMP_1, 0
	call_if_defeated TRAINER_ISLE_EINAR, @@_EventScript_CurrentOff
	end

@@_EventScript_CurrentOff::
	setvar VAR_TEMP_1, 1
	return

@@_OnLoad:
	call_if_defeated TRAINER_ISLE_EINAR, @@_EventScript_AllShine
	end

@@_EventScript_AllShine::
''' + ''.join(tiles(c, True) for _, _, _, c in fields) + '\treturn\n'
    for i, (y0, way, switch, cells) in enumerate(fields):
        signs.append(sign(*switch, '@Switch%d' % i, 0))
        for y in range(y0, y0 + 5):
            for x in range(3, 10):
                if (x, y) not in way:
                    coords.append(dict(type='trigger', x=x, y=y, elevation=3, var='VAR_TEMP_1', var_value='0', script='@Shock%d' % (y0 + 5 - y)))
        code += '''
@@_EventScript_Switch%(i)d::
	lockall
	goto_if_eq VAR_TEMP_1, 1, @@_EventScript_SwitchRests
	msgbox @@_Text_Switch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_Release
	closemessage
	playse SE_CLICK
	delay 10
%(lit)s	special DrawWholeMapView
	playse SE_M_MORNING_SUN
	delay 150
%(dark)s	special DrawWholeMapView
	playse SE_CLICK
	releaseall
	end
''' % dict(i=i, lit=tiles(cells, True), dark=tiles(cells, False))
    for n in range(1, 6):
        code += '''
@@_EventScript_Shock%d::
	lockall
	playse SE_M_THUNDERBOLT
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
''' % n + move(ME, 'lock_facing_direction', *['slide_down'] * n, 'unlock_facing_direction') + WAIT + '''	releaseall
	end
'''
    for n, *_ in TRAINERS:
        code += R.battle(n, n.upper())
    code += r'''
@@_EventScript_SwitchRests::
	msgbox @@_Text_SwitchRests, MSGBOX_DEFAULT
@@_EventScript_Release::
	releaseall
	end

@@_EventScript_Einar::
	setspeaker SP_NAME_EINAR
	trainerbattle_single TRAINER_ISLE_EINAR, @@_Text_EinarIntro, @@_Text_EinarDefeat, @@_EventScript_EinarBeaten, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_TM_WILD_CHARGE, @@_EventScript_GiveTM
	setspeaker SP_NAME_EINAR
	msgbox @@_Text_EinarAfter, MSGBOX_DEFAULT
	release
	end

@@_EventScript_EinarBeaten::
	setflag FLAG_BADGE02_GET
	setvar VAR_TEMP_1, 1
	call_if_le VAR_FROST_STORY, 6, @@_EventScript_StoryOn
	message @@_Text_GotBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setspeaker SP_NAME_EINAR
	msgbox @@_Text_BadgeInfo, MSGBOX_DEFAULT
	closemessage
	playse SE_M_MORNING_SUN
	call @@_EventScript_AllShine
	special DrawWholeMapView
	delay 30
@@_EventScript_GiveTM::
	setspeaker SP_NAME_EINAR
	msgbox @@_Text_TakeThis, MSGBOX_DEFAULT
	giveitem ITEM_TM_WILD_CHARGE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_WILD_CHARGE
	setspeaker SP_NAME_EINAR
	msgbox @@_Text_ExplainTM, MSGBOX_DEFAULT
	release
	end

@@_EventScript_StoryOn::
	setvar VAR_FROST_STORY, 7
	return

@@_EventScript_Guide::
	lock
	faceplayer
	goto_if_defeated TRAINER_ISLE_EINAR, @@_EventScript_GuideAfter
	msgbox @@_Text_Guide, MSGBOX_DEFAULT
	release
	end

@@_EventScript_GuideAfter::
	msgbox @@_Text_GuideAfter, MSGBOX_DEFAULT
	release
	end

@@_EventScript_Statue::
	lockall
	goto_if_defeated TRAINER_ISLE_EINAR, @@_EventScript_StatueBeaten
	msgbox @@_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_StatueBeaten::
	msgbox @@_Text_StatueBeaten, MSGBOX_DEFAULT
	releaseall
	end
''' + R.read('Crystal') + movements()
    write_map(GYM, 'LAYOUT_TM_FROST_GYM', [warp(6, 33, frost.TOWN, 7)], [
        obj('EINAR', 6, 4, 'FACE_DOWN', '@Einar', local='LOCALID_FIRNHEIM_EINAR'), obj('MAN_2', 8, 32, 'FACE_LEFT', '@Guide')] +
              [R.fighter(g, x, y, f, '@' + n, s) for n, g, x, y, f, s in TRAINERS],
              signs + R.many([(4, 31), (8, 31)], '@Statue') + R.many([(1, 2), (11, 2), (1, 6), (11, 6), (1, 31), (11, 31)], '@Crystal'), coords=coords, music='MUS_GYM', section='MAPSEC_FIRNHEIM')
    write_scripts(GYM, code, [
        ('Switch', "A big switch. “LOOK. REMEMBER. WALK.”, it says above it.\\pFlip it?", "Ein großer Schalter. “SCHAUEN. MERKEN. GEHEN.”, steht darüber.\\pUmlegen?"),
        ('SwitchRests', "The current is off. All the tiles are glowing peacefully.", "Der Strom ist aus. Alle Platten leuchten friedlich."),
        ('Crystal', "A crystal as tall as a person. It crackles when you come near.", "Ein mannshoher Kristall. Er knistert, wenn man ihm nahe kommt."),
        ('Guide', "Hey, future CHAMPION! Welcome to the GYM of FIRNHEIM! Careful with the floor!\\pThere's current under the glass tiles. Flip the switch before each field, and the safe way lights up for a moment. Remember it, then walk it!\\pEINAR uses ELECTRIC POKéMON. GROUND is immune to them, and nothing is faster than his MANECTRIC.",
         "He, zukünftiger CHAMP! Willkommen in der ARENA von FIRNHEIM! Vorsicht mit dem Boden!\\pUnter den Glasplatten fließt Strom. Leg vor jedem Feld den Schalter um, dann leuchtet kurz der sichere Weg auf. Merk ihn dir und lauf los!\\pEINAR setzt auf ELEKTRO-POKéMON. BODEN ist dagegen immun, und nichts ist schneller als sein VOLTENSO."),
        ('GuideAfter', "Your hair is still standing on end, future CHAMPION! But the AURORA BADGE suits you!", "Dir stehen immer noch die Haare zu Berge, zukünftiger CHAMP! Aber der NORDLICHT-ORDEN steht dir gut!"),
        ('Statue', "FIRNHEIM GYM\\pLEADER: EINAR\\p“The lightning in the snow.”", "ARENA VON FIRNHEIM\\pLEITUNG: EINAR\\p“Der Blitz im Schnee.”"),
        ('StatueBeaten', "FIRNHEIM GYM\\pLEADER: EINAR\\pEINAR'S WINNING TRAINERS:\\n{PLAYER}", "ARENA VON FIRNHEIM\\pLEITUNG: EINAR\\pSIEGREICHE TRAINER:\\n{PLAYER}"),
        ('EmilIntro', "Bzzt! Did you get a shock? I did! Seven times today!", "Bzzt! Hast du auch eine gewischt bekommen? Ich schon! Heute siebenmal!"),
        ('EmilDefeat', "Eight times.", "Achtmal."),
        ('EmilAfter', "Always look at the whole way first, and only then walk. I always walk first.", "Immer erst den ganzen Weg anschauen und dann losgehen. Ich gehe immer erst los."),
        ('JuleIntro', "Rub a balloon on your hair, and it sticks to the ceiling. Rub me the wrong way, and you stick to the ceiling!", "Reibt man einen Ballon an den Haaren, klebt er an der Decke. Reibt man sich an mir, klebt man selbst dort!"),
        ('JuleDefeat', "Pop!", "Peng!"),
        ('JuleAfter', "You can draw the way in the air with your finger while it's glowing. That helps!", "Mal den Weg mit dem Finger in die Luft, solange er leuchtet. Das hilft!"),
        ('FalkIntro', "I check the wiring here. Yours seems to be a bit loose. Let's test it!", "Ich prüfe hier die Leitungen. Deine scheint etwas locker zu sein. Machen wir mal einen Test!"),
        ('FalkDefeat', "Short circuit…", "Kurzschluss…"),
        ('FalkAfter', "The whole village gets its electricity from this GYM. If EINAR sneezes, the lights flicker.", "Das ganze Dorf bekommt seinen Strom aus dieser ARENA. Wenn EINAR niest, flackern die Lampen."),
        ('SmillaIntro', "This is the last field before EINAR, and I'm the last TRAINER. Don't think I'm only decoration!", "Das ist das letzte Feld vor EINAR, und ich bin der letzte Kampf davor. Ich stehe hier nicht zur Dekoration!"),
        ('SmillaDefeat', "The lights have gone out…", "Jetzt gehen bei mir die Lichter aus…"),
        ('SmillaAfter', "EINAR's MANECTRIC is fast. By the time you hear the thunder, it's already over.", "EINARS VOLTENSO ist schnell. Wenn du den Donner hörst, ist es schon vorbei."),
        ('EinarIntro', "…Did you see it last night? Green with a violet edge. I knew immediately that somebody was coming.\\pMy sister says you stood in front of GLALIE and didn't sway. She says I should be careful. She has never said that before.\\pI'm EINAR. The northern lights are just lightning that takes its time. My POKéMON are the other kind. Look closely, or you'll miss it!",
         "…Hast du es letzte Nacht gesehen? Grün mit einem violetten Rand. Da wusste ich sofort, dass jemand kommt.\\pMeine Schwester sagt, du hast vor FIRNONTOR gestanden und nicht gewackelt. Sie sagt, ich soll mich in Acht nehmen. Das hat sie noch nie gesagt.\\pIch bin EINAR. Das Nordlicht ist nur ein Blitz, der sich Zeit lässt. Meine POKéMON sind von der anderen Sorte. Schau genau hin, sonst verpasst du es!"),
        ('EinarDefeat', "So bright… and so quiet. Just like up there!", "So hell… und so still. Genau wie da oben!"),
        ('GotBadge', "{PLAYER} received the AURORA BADGE from EINAR.", "{PLAYER} erhält von EINAR den NORDLICHT-ORDEN."),
        ('BadgeInfo', "The AURORA BADGE. In the dark, it glows in all the colours that I've seen up there.\\pWith it, you may use FLASH outside of battle. It brings light into every cave. And now nobody needs to be afraid of my floor any more.",
         "Der NORDLICHT-ORDEN. Im Dunkeln leuchtet er in allen Farben, die ich da oben gesehen habe.\\pMit ihm darfst du außerhalb von Kämpfen BLITZ einsetzen. Das bringt Licht in jede Höhle. Und jetzt muss auch niemand mehr Angst vor meinem Boden haben."),
        ('TakeThis', "Take this, too. It's loud. But sometimes one has to be loud.", "Nimm das auch noch. Es ist laut. Aber manchmal muss man laut sein."),
        ('ExplainTM', "TM34 contains WILD CHARGE. Your POKéMON wraps itself in lightning and runs. It hurts the one who runs a little, too.\\pCourage always costs something. But you know that already.",
         "TM34 enthält STROMSTOSS. Dein POKéMON hüllt sich in Blitze und rennt los. Ein bisschen tut es auch dem weh, der rennt.\\pMut kostet immer etwas. Aber das weißt du ja längst."),
        ('EinarAfter', "Two badges from our isle. The next one is waiting on the mainland, far away from here.\\pBut if you look up at night, no matter where you are: that's the same sky. Say hello to it from me.",
         "Zwei Orden von unserer Insel. Der nächste wartet auf dem Festland, weit weg von hier.\\pAber wenn du nachts nach oben schaust, egal, wo du bist: Es ist derselbe Himmel. Grüß ihn von mir."),
    ])
