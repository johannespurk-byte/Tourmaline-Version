"""Tourmaline: the sleeping village, the chapter between totem LILLIGANT and the GYM, and the bare circle on the way to MOSSGROVE.
   Imported by routes.py, gym.py, trial.py, make_maps.py and finale.py.

   THE BARE CIRCLE: VAR_CORALIA_CIRCLE 0: CORVIN waits on the INLAND PATH, 1: the flowers are back.
   THE SLEEPING VILLAGE: VAR_CORALIA_DREAM
     0: not yet, 1: the totem is beaten and MOSSGROVE lies in the mist, 2: the player has seen it, 3: SERICA needs a ring of wood (RABAN) and
     a feather (HOOTHOOT), 4: the dreamcatcher is ready, something is in the well, 5: everybody is awake again and the GYM is open.
   Whoever has the badge already (older games) goes straight to 5. The battle in the well: src/data/tourmaline/totems/nightmare.h"""
import make_world as mw
from lab import say, move, movements, WAIT, HEAL_HERE, ME, LEFT, RIGHT, UP, DOWN

BANG = '\tapplymovement %s, Common_Movement_ExclamationMark\n'
SHAKE = '''	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
'''

# ------------------------------------------------------------------ the friendship band of LINNEA

BAND_CODE = '''
@ LINNEA has braided it; also called later on for games that were past the fountain already
CoraliaIsle_EventScript_LinneaBand::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaBand, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_FRIENDSHIP_BAND
	setflag FLAG_RECEIVED_FRIENDSHIP_BAND
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaBandHow, MSGBOX_DEFAULT
	return
'''
GIVE_BAND = '\tcall_if_unset FLAG_RECEIVED_FRIENDSHIP_BAND, CoraliaIsle_EventScript_LinneaBand\n'
BAND_TEXTS = [
    ('LinneaBand', "Oh, and hold out your hand! I've braided something for you. It took me three evenings, and SKITTY ate the first one.\\pIt's a FRIENDSHIP BAND!",
     "Ach ja, und halt mal deine Hand auf! Ich habe etwas für dich geflochten. Drei Abende lang, und das erste hat ENECO gefressen.\\pEs ist ein FREUNDSCHAFTSBAND!"),
    ('LinneaBandHow', "Tie it around a POKéMON for a moment, and it'll love you with all its heart. As often as you like, for as many as you like!\\pMy grandma says some POKéMON only evolve when they're really happy.",
     "Bind es einem POKéMON kurz um, dann hat es dich von ganzem Herzen lieb. So oft du willst und bei so vielen du willst!\\pMeine Oma sagt, manche POKéMON entwickeln sich nur, wenn sie richtig glücklich sind."),
]

# ------------------------------------------------------------------ the bare circle on the INLAND PATH

MIDDLE, CORVIN_AT, STOP, ROW = (46, 30), (48, 30), (45, 32), 40
LANE = range(42, 48)                                     # nobody gets past these cells of ROW on the way north
TC = 'LOCALID_TRAIL_CORVIN'
TRAIL_TRANSITION = '''	setflag FLAG_TEMP_HIDE_CORVIN
	call_if_ge VAR_CORALIA_LAB, 4, @@_EventScript_NoCircle
	call_if_eq VAR_CORALIA_CIRCLE, 0, @@_EventScript_CorvinAtCircle
'''


def circle_cells():
    return [(x, y) for y in range(MIDDLE[1] - 1, MIDDLE[1] + 2) for x in range(MIDDLE[0] - 1, MIDDLE[0] + 2)]


def circle_triggers():
    return [dict(type='trigger', x=x, y=ROW, elevation=3, var='VAR_CORALIA_CIRCLE', var_value='0', script='@Circle%d' % x) for x in LANE]


def trail_code(world, ids):
    """ids: metatiles of the flowerbeds"""
    x0, y0 = mw.MAPS['CoraliaIsle_Trail'][:2]
    cells = [c for c in circle_cells() if c != MIDDLE]
    for c in circle_cells() + [CORVIN_AT]:
        assert world.kind[c[1]][c[0]] == mw.GRASS and not world.used[c[1]][c[0]] and c not in world.ground, c
    grow = lambda some: ''.join('\tsetmetatile %d, %d, 0x%X, FALSE\n' % (x - x0, y - y0, ids[i % len(ids)]) for i, (x, y) in enumerate(cells) if i % 2 == some)
    s = '''
@@_OnLoad:
	call_if_ge VAR_CORALIA_CIRCLE, 1, @@_EventScript_Flowers
	end

@@_EventScript_Flowers::
	call @@_EventScript_Flowers1
	call @@_EventScript_Flowers2
	return

@@_EventScript_Flowers1::
''' + grow(0) + '''	return

@@_EventScript_Flowers2::
''' + grow(1) + '''	return

@ games that have been to MOSSGROVE already
@@_EventScript_NoCircle::
	setvar VAR_CORALIA_CIRCLE, 1
	return

@@_EventScript_CorvinAtCircle::
	clearflag FLAG_TEMP_HIDE_CORVIN
	return
'''
    for x in LANE:
        side = STOP[0] - x
        s += '\n@@_EventScript_Circle%d::\n\tlockall\n' % x + BANG % TC + '\tplayse SE_PIN\n' + WAIT + say('CORVIN', 'CircleHere') + '\tclosemessage\n' + \
            move(ME, *['walk_right' if side > 0 else 'walk_left'] * abs(side) + ['walk_up'] * (ROW - STOP[1]) + ['walk_right', UP]) + WAIT + '\tgoto @@_EventScript_Circle\n\tend\n'
    s += '''
@@_EventScript_Circle::
''' + say('CORVIN', 'CircleGrey', 'CircleMeasure') + '\tclosemessage\n' + '''	delay 20
	call_if_eq VAR_STARTER_MON, 0, @@_EventScript_CryGrass
	call_if_eq VAR_STARTER_MON, 1, @@_EventScript_CryFire
	call_if_eq VAR_STARTER_MON, 2, @@_EventScript_CryWater
	msgbox @@_Text_CircleStarter, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	call @@_EventScript_Flowers1
	special DrawWholeMapView
	fadescreen FADE_FROM_WHITE
	delay 20
	playse SE_M_PETAL_DANCE
	call @@_EventScript_Flowers2
	special DrawWholeMapView
	delay 40
''' + BANG % TC + WAIT + say('CORVIN', 'CircleBloom', 'CircleKing') + '\tclosemessage\n' + move(TC, DOWN, 'delay_16', 'delay_16', LEFT) + WAIT + say('CORVIN', 'CircleSecret') + '''	closemessage
	giveitem ITEM_FULL_HEAL, 2
	closemessage
''' + move(TC, *['walk_fast_right'] * 8) + WAIT + '''	removeobject %s
	setflag FLAG_TEMP_HIDE_CORVIN
	setvar VAR_CORALIA_CIRCLE, 1
	releaseall
	end
''' % TC + ''.join('\n@@_EventScript_Cry%s::\n\tplaymoncry SPECIES_%s, CRY_MODE_NORMAL\n\treturn\n' % c for c in (('Grass', 'FERNAWN'), ('Fire', 'KINDLUP'), ('Water', 'GILLKIN')))
    return s + movements()


TRAIL_TEXTS = [
    ('CircleHere', "{PLAYER}! Come here. And watch where you step.", "{PLAYER}! Komm her. Und pass auf, wo du hintrittst."),
    ('CircleGrey', "Look at the grass. In this circle, not a single flower is left. No beetle, no blossom, not even the wind goes in.\\pThe girl from the village says there were flowers here yesterday.",
     "Schau dir das Gras an. In diesem Kreis ist keine Blume mehr übrig. Kein Käfer, keine Blüte, nicht einmal der Wind geht hinein.\\pDas Mädchen aus dem Dorf sagt, gestern standen hier noch Blumen."),
    ('CircleMeasure', "Three steps across, perfectly round. As if something had stood here and looked down at the village.\\pAt three o'clock, I bet.",
     "Drei Schritte breit, kreisrund. Als hätte hier etwas gestanden und auf das Dorf hinuntergeschaut.\\pUm drei Uhr nachts, wette ich."),
    ('CircleStarter', "Your POKéMON sniffs at the bare grass, trembles… and then steps right into the middle!", "Dein POKéMON schnuppert am kahlen Gras, zittert… und geht dann mitten hinein!"),
    ('CircleBloom', "…What?\\pThey're blooming. All of them. At once.", "…Was?\\pSie blühen. Alle. Auf einmal."),
    ('CircleKing', "A king with flowers around him, you said in the LAB. I thought you had made that up.\\pI don't think so any more.",
     "Ein König mit Blumen um sich herum, hast du im LABOR gesagt. Ich dachte, das hättest du dir ausgedacht.\\pJetzt denke ich das nicht mehr."),
    ('CircleSecret', "Don't tell LINNEA, all right? She'd be frightened, and then she'd pretend she wasn't.\\pTake these. If whatever stood here comes back, I want you to be awake.",
     "Sag LINNEA nichts davon, ja? Sie bekäme Angst, und dann würde sie so tun, als hätte sie keine.\\pNimm die hier. Falls das, was hier stand, zurückkommt, sollst du hellwach sein."),
]

# ------------------------------------------------------------------ the sleeping village

SE_, GH = 'LOCALID_GROVE_SERICA', 'LOCALID_GROVE_NIGHTMARE'
GL, GC = 'LOCALID_MOSSGROVE_LINNEA', 'LOCALID_MOSSGROVE_CORVIN'
SERICA_AT, CORVIN_BY, LINNEA_BY, GHOST_AT = (115, 29), (113, 28), (111, 28), (116, 29)
WANDER = ('GIRL', 'BOY', 'OLDMAN', 'WOMAN', 'SHROOMISH')    # stand still while they sleep
SLEEPERS = ('Boy', 'OldMan', 'Woman', 'Sister', 'Father', 'ArenaGuide', 'Berries', 'Shroomish')
TRANSITION = '''	call @@_EventScript_CheckDream
'''
FRAME = '	map_script_2 VAR_CORALIA_DREAM, 1, @@_EventScript_VillageSleeps\n'
CALL = '\tplaymoncry SPECIES_HOOTHOOT, CRY_MODE_NORMAL\n'


def missing(flag, text):
    return '\tcall_if_unset %s, @@_EventScript_%s\n' % (flag, text)


def owl():
    """HOOTHOOT only gives a feather to those who answer its call"""
    s = '''
@@_EventScript_SleepHoothoot::
	lock
	goto_if_eq VAR_CORALIA_DREAM, 0, @@_EventScript_Hoothoot
	goto_if_ge VAR_CORALIA_DREAM, 5, @@_EventScript_Hoothoot
	faceplayer
	goto_if_ne VAR_CORALIA_DREAM, 3, @@_EventScript_OwlStares
	goto_if_set FLAG_DREAM_FEATHER, @@_EventScript_OwlStares
''' + CALL + '''	msgbox @@_Text_OwlAwake, MSGBOX_YESNO
	waitmoncry
	goto_if_eq VAR_RESULT, NO, @@_EventScript_OwlLater
'''
    for r, right in enumerate((1, 2)):
        s += '@@_EventScript_OwlRound%d::\n' % r + CALL + '\tmessage @@_Text_OwlCall%d\n\twaitmessage\n\twaitmoncry\n' % r + ''.join('\tdynmultipush @@_Text_Owl%d_%d, %d\n' % (r, i, i) for i in range(3)) + \
            '\tdynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE\n\tgoto_if_eq VAR_RESULT, MULTI_B_PRESSED, @@_EventScript_OwlLater\n\tgoto_if_ne VAR_RESULT, %d, @@_EventScript_OwlWrong\n\tplayse SE_SUCCESS\n' % right
    return s + CALL + '''	msgbox @@_Text_OwlFeather, MSGBOX_DEFAULT
	waitmoncry
	playfanfare MUS_OBTAIN_ITEM
	message @@_Text_GotFeather
	waitmessage
	waitfanfare
	setflag FLAG_DREAM_FEATHER
@@_EventScript_OwlLater::
	closemessage
	release
	end

@@_EventScript_OwlWrong::
	playse SE_FAILURE
	msgbox @@_Text_OwlWrong, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, @@_EventScript_OwlRound0
	goto @@_EventScript_OwlLater

@@_EventScript_OwlStares::
	msgbox @@_Text_OwlStares, MSGBOX_DEFAULT
	release
	end
'''


def grove_code():
    x0, y0 = mw.MAPS['Mossgrove'][:2]
    at = lambda who, c: '\tsetobjectxyperm %s, %d, %d\n' % (who, c[0] - x0, c[1] - y0)
    still = lambda who, way: '\tsetobjectmovementtype %s, MOVEMENT_TYPE_FACE_%s\n' % (who, way)
    s = '''
@@_EventScript_CheckDream::
	setflag FLAG_TEMP_HIDE_SERICA
	setflag FLAG_TEMP_HIDE_NIGHTMARE
	goto_if_set FLAG_BADGE01_GET, @@_EventScript_DreamIsOver
	goto_if_ge VAR_CORALIA_DREAM, 5, Common_EventScript_NopReturn
	goto_if_lt VAR_CORALIA_TRIAL, 4, Common_EventScript_NopReturn
	call_if_eq VAR_CORALIA_DREAM, 0, @@_EventScript_DreamBegins
	setweather WEATHER_FOG_HORIZONTAL
	setflag FLAG_TEMP_HIDE_CORVIN_2
	clearflag FLAG_TEMP_HIDE_CORVIN
	clearflag FLAG_TEMP_HIDE_LINNEA
	clearflag FLAG_TEMP_HIDE_SERICA
''' + at(GC, CORVIN_BY) + at(GL, LINNEA_BY) + still(GC, 'DOWN') + still(GL, 'DOWN') + ''.join(still('LOCALID_MOSSGROVE_' + n, 'DOWN') for n in WANDER) + '''	return

@@_EventScript_DreamBegins::
	setvar VAR_CORALIA_DREAM, 1
	return

@@_EventScript_DreamIsOver::
	setvar VAR_CORALIA_DREAM, 5
	return

@@_EventScript_VillageSleeps::
	lockall
	fadedefaultbgm
	delay 30
	msgbox @@_Text_VillageQuiet, MSGBOX_DEFAULT
	closemessage
''' + move(ME, 'emote_question_mark') + WAIT + say('CORVIN', 'CorvinShouts') + '''	closemessage
	setvar VAR_CORALIA_DREAM, 2
	releaseall
	end

@ LINNEA and CORVIN also stand here before and after this chapter (see lab.py)
@@_EventScript_AskLinnea::
	goto_if_eq VAR_CORALIA_DREAM, 0, @@_EventScript_Rivals
	goto_if_ge VAR_CORALIA_DREAM, 5, @@_EventScript_Rivals
	lock
''' + say('LINNEA', 'LinneaSleeps') + '''	release
	end

@@_EventScript_AskCorvin::
	goto_if_eq VAR_CORALIA_DREAM, 0, @@_EventScript_Rivals
	goto_if_ge VAR_CORALIA_DREAM, 5, @@_EventScript_Rivals
	lock
	goto_if_eq VAR_CORALIA_DREAM, 4, @@_EventScript_CorvinSleeps
	faceplayer
''' + say('CORVIN', 'CorvinCounts') + '''	release
	end

@@_EventScript_CorvinSleeps::
''' + say('CORVIN', 'CorvinAsleep') + '''	release
	end

@@_EventScript_Serica::
	lock
	faceplayer
	goto_if_eq VAR_CORALIA_DREAM, 4, @@_EventScript_SericaWell
	goto_if_eq VAR_CORALIA_DREAM, 3, @@_EventScript_SericaWaits
''' + say('SERICA', 'SericaHello', 'SericaMist', 'SericaMint') + BANG % GC + WAIT + say('CORVIN', 'CorvinHelp') + say('SERICA', 'SericaTask') + '''	setvar VAR_CORALIA_DREAM, 3
''' + HEAL_HERE + say('SERICA', 'SericaHurry') + '''	release
	end

@@_EventScript_SericaWaits::
	goto_if_unset FLAG_DREAM_FEATHER, @@_EventScript_SericaMissing
	goto_if_unset FLAG_DREAM_RING, @@_EventScript_SericaMissing
''' + say('SERICA', 'SericaWeaves') + '''	closemessage
	lockall
	fadescreen FADE_TO_BLACK
	playse SE_M_STRING_SHOT
	delay 50
	playse SE_M_STRING_SHOT2
	delay 50
	fadescreen FADE_FROM_BLACK
	playfanfare MUS_OBTAIN_ITEM
	message @@_Text_Dreamcatcher
	waitmessage
	waitfanfare
''' + say('SERICA', 'SericaThreads') + '\tclosemessage\n' + move(SE_, RIGHT) + WAIT + say('SERICA', 'SericaBoy') + BANG % GC + WAIT + say('CORVIN', 'CorvinGoes') + '''	closemessage
	setvar VAR_CORALIA_DREAM, 4
	releaseall
	end

@@_EventScript_SericaMissing::
''' + missing('FLAG_DREAM_RING', 'SericaRing') + missing('FLAG_DREAM_FEATHER', 'SericaFeather') + HEAL_HERE + '''	release
	end

@@_EventScript_SericaRing::
''' + say('SERICA', 'SericaRing') + '''	return

@@_EventScript_SericaFeather::
''' + say('SERICA', 'SericaFeather') + '''	return

@@_EventScript_SericaWell::
''' + say('SERICA', 'SericaWell') + HEAL_HERE + '''	release
	end

@ ------------------------------ the voice in the well
@@_EventScript_DreamWell::
	goto_if_eq VAR_QUEST_HIDE, 4, @@_EventScript_WellGame
	goto_if_eq VAR_CORALIA_DREAM, 0, @@_EventScript_Well
	goto_if_ge VAR_CORALIA_DREAM, 5, @@_EventScript_Well
	lockall
	goto_if_eq VAR_CORALIA_DREAM, 4, @@_EventScript_CallIntoWell
	msgbox @@_Text_WellSobs, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_CallIntoWell::
	msgbox @@_Text_WellAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_WellLater
	msgbox @@_Text_WellAnswers, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	delay 20
''' + SHAKE + '''	playse SE_M_NIGHTMARE
	fadescreen FADE_TO_BLACK
	clearflag FLAG_TEMP_HIDE_NIGHTMARE
	addobject ''' + GH + '''
	delay 20
	fadescreen FADE_FROM_BLACK
	playmoncry SPECIES_MISDREAVUS, CRY_MODE_ENCOUNTER
	message @@_Text_Nightmare
	waitmessage
	waitmoncry
	waitbuttonpress
	closemessage
	setvar VAR_0x8004, TOTEM_NIGHTMARE
	special Tourmaline_StartTotemBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishTotem
	goto_if_eq VAR_RESULT, FALSE, @@_EventScript_NightmareWins
	lockall
	setvar VAR_CORALIA_DREAM, 5
	playmoncry SPECIES_MISDREAVUS, CRY_MODE_NORMAL
	msgbox @@_Text_Calm, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playmoncry SPECIES_ETERNATUS, CRY_MODE_FAINT
	delay 30
	msgbox @@_Text_BlackPearl, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setweather WEATHER_SUNNY
	doweather
	fadedefaultbgm
	delay 60
''' + BANG % GL + BANG % GC + WAIT + move(SE_, RIGHT) + move(GC, RIGHT) + move(GL, RIGHT) + WAIT + say('LINNEA', 'LinneaWakes') + say('CORVIN', 'CorvinWakes') + say('SERICA', 'SericaPearl', 'SericaJourney') + \
        '\tclosemessage\n' + move(GC, 'delay_16', LEFT) + WAIT + say('CORVIN', 'CorvinAsks') + '\tclosemessage\n' + move(GL, DOWN, 'delay_16', 'delay_16') + WAIT + say('LINNEA', 'LinneaLies') + say('SERICA', 'SericaThanks') + '''	closemessage
	giveitem ITEM_DREAM_BALL, 3
	closemessage
''' + say('SERICA', 'SericaOpens') + say('CORVIN', 'CorvinAfterYou') + say('LINNEA', 'LinneaTrains') + '\tclosemessage\n' + HEAL_HERE + '''	getplayerxy VAR_0x8006, VAR_0x8007
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	delay 40
	warpsilent MAP_MOSSGROVE, VAR_0x8006, VAR_0x8007
	waitstate
	end

@@_EventScript_NightmareWins::
	lockall
	playse SE_M_NIGHTMARE
	fadescreen FADE_TO_BLACK
	removeobject ''' + GH + '''
	setflag FLAG_TEMP_HIDE_NIGHTMARE
	delay 20
	fadescreen FADE_FROM_BLACK
	fadedefaultbgm
''' + say('SERICA', 'NightmareLost') + HEAL_HERE + '''@@_EventScript_WellLater::
	closemessage
	releaseall
	end
''' + owl()
    return (s + ''.join('''
@@_EventScript_Sleep%(n)s::
	lock
	goto_if_eq VAR_CORALIA_DREAM, 0, @@_EventScript_%(n)s
	goto_if_ge VAR_CORALIA_DREAM, 5, @@_EventScript_%(n)s
	msgbox @@_Text_Sleep%(n)s, MSGBOX_DEFAULT
	release
	end
''' % dict(n=n) for n in SLEEPERS) + movements()).replace('@@_Movement_M', '@@_Movement_Dream')     # rivals_grove() has written its own already


OWL = [(("Hoo-hoot. Hoooo.", "Huu-hu. Huuuu."), [("Hoooo. Hoo-hoot.", "Huuuu. Huu-hu."), ("Hoo-hoot. Hoooo.", "Huu-hu. Huuuu."), ("Hoo-hoot. Hoo-hoot.", "Huu-hu. Huu-hu.")]),
       (("Hoooo. Hoo. Hoo-hoot. Hoo.", "Huuuu. Hu. Huu-hu. Hu."), [("Hoooo. Hoo-hoot. Hoo. Hoo.", "Huuuu. Huu-hu. Hu. Hu."), ("Hoo. Hoooo. Hoo-hoot. Hoo.", "Hu. Huuuu. Huu-hu. Hu."), ("Hoooo. Hoo. Hoo-hoot. Hoo.", "Huuuu. Hu. Huu-hu. Hu.")])]
assert OWL[0][1][1] == OWL[0][0] and OWL[1][1][2] == OWL[1][0]


def grove_choices():
    """the answers stand in a menu: both languages in one text"""
    return ''.join('\n@@_Text_Owl%d_%d:\n\t.string "{TM_DE}%s$%s$"\n' % (r, i, en, de) for r, (_, answers) in enumerate(OWL) for i, (en, de) in enumerate(answers))


GROVE_TEXTS = [
    ('VillageQuiet', "Mist lies over MOSSGROVE. No voice, no birdsong…\\pThe people are standing around as always. But their eyes are closed. The whole village is asleep, in broad daylight!",
     "Nebel liegt über MOOSHAIN. Keine Stimme, kein Vogel…\\pDie Leute stehen da wie immer. Aber ihre Augen sind zu. Das ganze Dorf schläft, am helllichten Tag!"),
    ('CorvinShouts', "{PLAYER}?! You're awake! Over here, at the well! Quick!", "{PLAYER}?! Du bist wach! Hierher, zum Brunnen! Schnell!"),
    ('LinneaSleeps', "Zzz… No, CORVIN, strawberry… the BIG one… Zzz…\\p…Go away… Stop looking at me like that… Zzz…", "Zzz… Nein, CORVIN, Erdbeere… die GROSSE… Zzz…\\p…Geh weg… Schau mich nicht so an… Zzz…"),
    ('CorvinCounts', "LINNEA fell asleep in the middle of a word. I'm staying awake because I'm counting. Four hundred and twelve. Four hundred and thirteen…\\pPlease hurry. I'm running out of numbers I like.",
     "LINNEA ist mitten im Wort eingeschlafen. Ich bleibe wach, weil ich zähle. Vierhundertzwölf. Vierhundertdreizehn…\\pBeeil dich bitte. Mir gehen die Zahlen aus, die ich mag."),
    ('CorvinAsleep', "Zzz… I'm not asleep… I'm only thinking… with my eyes closed… Zzz…", "Zzz… Ich schlafe nicht… Ich denke nur nach… mit geschlossenen Augen… Zzz…"),
    ('SericaHello', "You're awake, and you smell of dew and dream mint. So it was you LILLIGANT danced for.\\pI'm SERICA. I lead the GYM here. I felt all the threads of my village go slack at once, so I walked through the night to get home.",
     "Du bist wach, und du duftest nach Tau und Traumminze. Für dich hat DRESSELLA also getanzt.\\pIch bin SERICA. Mir gehört die ARENA hier. Ich habe gespürt, wie alle Fäden meines Dorfs auf einmal schlaff wurden. Da bin ich die ganze Nacht nach Hause gelaufen."),
    ('SericaMist', "This is no ordinary mist. It's made of dreams. Bad ones.\\pThose who sat behind closed shutters are awake. All the others are caught in it, and nobody can wake them.",
     "Das ist kein gewöhnlicher Nebel. Er besteht aus Träumen. Aus schlechten.\\pWer hinter geschlossenen Fensterläden saß, ist wach. Alle anderen hängen darin fest, und niemand kann sie wecken."),
    ('SericaMint', "“The MINT awakens sleepy minds.” Isn't that how SILVAN's rhyme goes? The scent of the offering is still on you. That's why the mist can't harm you.",
     "“Die MINZE weckt, was schlafen lässt.” So geht doch SILVANS Spruch? Der Duft der Opfergabe hängt noch an dir. Darum kann dir der Nebel nichts anhaben."),
    ('CorvinHelp', "Five hundred and three… What do you need? {PLAYER} will get it. I'd go myself, but I can no longer feel my feet.", "Fünfhundertdrei… Was brauchst du? {PLAYER} holt es. Ich würde ja selbst gehen, aber ich spüre meine Füße nicht mehr."),
    ('SericaTask', "I'll weave a DREAMCATCHER. The silk I have. But I need two more things.\\pA RING of wood that has seen many stories: ask the old carver in the house in the NORTH WEST, next to my GYM.\\pAnd the FEATHER of somebody whom no dream can catch.",
     "Ich webe einen TRAUMFÄNGER. Seide habe ich. Aber zwei Dinge fehlen mir.\\pEin RING aus Holz, das viele Geschichten kennt: Frag den alten Schnitzer im Haus im NORDWESTEN, neben meiner ARENA.\\pUnd die FEDER von jemandem, den kein Traum fangen kann."),
    ('SericaHurry', "There's still one in the village who is wide awake by nature. Listen for it in the SOUTH EAST!", "Es gibt noch jemanden im Dorf, der von Natur aus hellwach ist. Hör dich im SÜDOSTEN um!"),
    ('SericaRing', "I still need the RING. The old carver lives in the NORTH WEST, next to the GYM. His shutters were closed, so he should be awake.", "Mir fehlt noch der RING. Der alte Schnitzer wohnt im NORDWESTEN, neben der ARENA. Seine Läden waren zu, er müsste also wach sein."),
    ('SericaFeather', "I still need the FEATHER. HOOTHOOT never sleeps when it doesn't want to. It's sitting in the SOUTH EAST of the village.", "Mir fehlt noch die FEDER. Ein HOOTHOOT schläft nie, wenn es nicht will. Es sitzt im SÜDOSTEN des Dorfs."),
    ('SericaWeaves', "The RING… I know this wood. It's from the chair between whose legs I wove my very first net.\\pAnd a FEATHER that has never missed a night. Hold the mist off me for a moment!",
     "Der RING… Dieses Holz kenne ich. Es ist von dem Stuhl, zwischen dessen Beinen ich mein allererstes Netz gewebt habe.\\pUnd eine FEDER, die noch keine Nacht verpasst hat. Halt mir einen Moment den Nebel vom Leib!"),
    ('Dreamcatcher', "SERICA has woven a DREAMCATCHER!", "SERICA hat einen TRAUMFÄNGER gewebt!"),
    ('SericaThreads', "Look, the threads are moving! Every nightmare has a beginning. And they're all pointing the same way…", "Schau, die Fäden bewegen sich! Jeder Albtraum hat einen Anfang. Und sie zeigen alle in dieselbe Richtung…"),
    ('SericaBoy', "…to the WELL. The boy next to it is talking in his sleep: “It says something different today…”\\pSomebody is sitting down there. And it's crying.",
     "…zum BRUNNEN. Der Junge daneben redet im Schlaf: “Heute sagt er etwas anderes…”\\pDa unten sitzt jemand. Und es weint."),
    ('CorvinGoes', "Nine hundred and ninety-nine… one thousand. Finished.\\pYour turn, {PLAYER}. I'm just… going to close… one eye…", "Neunhundertneunundneunzig… eintausend. Fertig.\\pDu bist dran, {PLAYER}. Ich mache nur mal kurz… ein Auge… zu…"),
    ('SericaWell', "Call into the WELL. I'll hold the DREAMCATCHER so that it can't slip away.\\pNORMAL attacks go right through a ghost. DARK ones tear its aura open. Let me strengthen your team!",
     "Ruf in den BRUNNEN. Ich halte den TRAUMFÄNGER, damit es nicht entwischt.\\pNORMALE Attacken gehen durch einen Geist hindurch. UNLICHT reißt seine Aura auf. Komm, ich stärke dein Team!"),
    ('WellSobs', "Black mist creeps over the edge of the well. Somebody is sobbing, deep down below.", "Schwarzer Nebel kriecht über den Brunnenrand. Tief unten schluchzt jemand."),
    ('WellAsk', "The mist comes from here! Call into the well?", "Hier kommt der Nebel her! In den Brunnen rufen?"),
    ('WellAnswers', "“Hello?”\\p…\\p“…so full… so many… can't swallow any more…”", "“Hallo?”\\p…\\p“…so voll… so viele… kann nicht mehr schlucken…”"),
    ('Nightmare', "A MISDREAVUS, bloated with nightmares, rises from the well!", "Ein TRAUNFUGIL steigt aus dem Brunnen, ganz aufgebläht von Albträumen!"),
    ('NightmareLost', "It has slipped back into the well. Breathe deeply, {PLAYER}! It isn't evil, it's only frightened.\\pI'll heal your team. Then try again!",
     "Es ist zurück in den Brunnen geschlüpft. Tief durchatmen, {PLAYER}! Es ist nicht böse, es hat nur Angst.\\pIch heile dein Team. Dann versuch es noch einmal!"),
    ('Calm', "MISDREAVUS: Dreeea…\\pIt looks at you with wet eyes. The DREAMCATCHER glows, and one nightmare after another gets caught in its threads.",
     "TRAUNFUGIL: Trauuun…\\pEs schaut dich mit nassen Augen an. Der TRAUMFÄNGER leuchtet, und ein Albtraum nach dem anderen bleibt in den Fäden hängen."),
    ('BlackPearl', "The last one falls out of its necklace: a pearl as black as ink. It bursts. For a heartbeat, a giant shadow looks at you…\\p…and is gone.",
     "Der letzte fällt aus seiner Kette: eine Perle, schwarz wie Tinte. Sie zerspringt. Einen Herzschlag lang schaut dich ein riesiger Schatten an…\\p…dann ist er weg."),
    ('LinneaWakes', "…and THAT's why strawberry is better! …Huh? Why are you all looking at me like that?", "…und DARUM ist Erdbeere besser! …Hä? Warum schaut ihr mich alle so an?"),
    ('CorvinWakes', "I wasn't asleep.", "Ich habe nicht geschlafen."),
    ('SericaPearl', "MISDREAVUS lives on frights. For nights, it has been swallowing the nightmares of the village so that the children could sleep.\\pUntil one came that was too big for it. Nobody dreams something like that by accident. Somebody SENDS it.",
     "TRAUNFUGIL ernährt sich vom Erschrecken. Nächtelang hat es die Albträume des Dorfs geschluckt, damit die Kinder schlafen können.\\pBis einer kam, der ihm zu groß war. So etwas träumt niemand aus Versehen. Jemand SCHICKT es."),
    ('SericaJourney', "That's why I was away. I was on the mainland, with other LEADERS. It's the same everywhere: at three o'clock at night, people start up from their sleep.\\pAnd none of them wants to talk about it.",
     "Deshalb war ich fort. Ich war auf dem Festland, bei anderen ARENALEITERN. Es ist überall dasselbe: Um drei Uhr nachts schrecken die Leute hoch.\\pUnd niemand will darüber reden."),
    ('CorvinAsks', "LINNEA. You talked in your sleep. Somebody was looking at you.\\pWho?", "LINNEA. Du hast im Schlaf geredet. Jemand hat dich angeschaut.\\pWer?"),
    ('LinneaLies', "Me? Oh, that… That was just SKITTY! Because of the ice cream! Hahaha!\\p…Haha.", "Mich? Ach, das… Das war nur ENECO! Wegen dem Eis! Hahaha!\\p…Haha."),
    ('SericaThanks', "{PLAYER}, you've untangled a whole village today. MISDREAVUS may stay in the well, and the DREAMCATCHER will hang above it. That way, it never has to swallow alone again.\\pThese are for you. They're made for gentle dreams.",
     "{PLAYER}, du hast heute ein ganzes Dorf entwirrt. TRAUNFUGIL darf im Brunnen bleiben, und der TRAUMFÄNGER hängt darüber. So muss es nie wieder allein schlucken.\\pDie hier sind für dich. Sie sind für sanfte Träume gemacht."),
    ('SericaOpens', "And now I'll open my GYM. LILLIGANT's dance, and now this: you've earned a real battle.\\pBut don't expect any gratitude in there. In my web, everybody is only a guest!",
     "Und jetzt öffne ich meine ARENA. Erst der Tanz mit DRESSELLA und nun das: Du hast dir einen richtigen Kampf verdient.\\pAber erwarte da drin keine Dankbarkeit. In meinem Netz ist jeder nur ein Gast!"),
    ('CorvinAfterYou', "You go first. I have to look for something in my notes. A circle. And a time of day.", "Geh du zuerst. Ich muss etwas in meinen Notizen nachsehen. Einen Kreis. Und eine Uhrzeit."),
    ('LinneaTrains', "And I'll go and train! I'm so well rested, I could uproot a tree! But wait, first your POKéMON!", "Und ich gehe trainieren! Ich bin so ausgeschlafen, ich könnte einen Baum ausreißen! Aber warte, erst noch deine POKéMON!"),
    ('OwlAwake', "HOOTHOOT: HOOT!\\pIt's wide awake. It tilts its head and waits. Does it want you to answer? Listen closely?", "HOOTHOOT: HUUU!\\pEs ist hellwach. Es legt den Kopf schief und wartet. Will es, dass du antwortest? Genau hinhören?"),
    ('OwlCall0', "“%s”\\pHow do you answer?" % OWL[0][0][0], "“%s”\\pWie antwortest du?" % OWL[0][0][1]),
    ('OwlCall1', "It hops from one leg to the other. Once more!\\p“%s”" % OWL[1][0][0], "Es hüpft von einem Bein aufs andere. Noch einmal!\\p“%s”" % OWL[1][0][1]),
    ('OwlWrong', "HOOTHOOT turns its head all the way round. That wasn't it…\\pTry again?", "HOOTHOOT dreht den Kopf einmal ganz herum. Das war es nicht…\\pNoch einmal versuchen?"),
    ('OwlFeather', "HOOTHOOT: Hoo-hoo-hoot!\\pIt flaps its wings with joy. Finally somebody it can talk to! A single feather sails down.",
     "HOOTHOOT: Huu-hu-huuu!\\pEs flattert vor Freude. Endlich jemand, mit dem man reden kann! Eine einzelne Feder segelt herunter."),
    ('GotFeather', "{PLAYER} received the FEATHER of HOOTHOOT!", "{PLAYER} erhält die FEDER von HOOTHOOT!"),
    ('OwlStares', "HOOTHOOT: Hoot.\\pIt stares into the mist with huge eyes. It alone isn't asleep.", "HOOTHOOT: Huuu.\\pEs starrt mit riesigen Augen in den Nebel. Als Einziges schläft es nicht."),
    ('SleepBoy', "Zzz… It says… something different today… Zzz…", "Zzz… Heute sagt er… etwas anderes… Zzz…"),
    ('SleepOldMan', "Zzz… Don't fell it… it's still telling stories… Zzz…", "Zzz… Nicht fällen… er erzählt doch noch… Zzz…"),
    ('SleepWoman', "Zzz… Bitter… more honey… MORE honey… Zzz…", "Zzz… Bitter… mehr Honig… MEHR Honig… Zzz…"),
    ('SleepSister', "Zzz… The lamp… she isn't waving back… Zzz…", "Zzz… Die Lampe… sie winkt nicht zurück… Zzz…"),
    ('SleepFather', "Zzz… Just five more minutes… Zzz…", "Zzz… Nur noch fünf Minuten… Zzz…"),
    ('SleepArenaGuide', "Zzz… A splendid GYM… why is it so dark in there… Zzz…", "Zzz… Prächtige ARENA… warum ist es so dunkel da drin… Zzz…"),
    ('SleepBerries', "Zzz… The berries have eyes… Zzz…\\pNow is probably not the time to take any.", "Zzz… Die Beeren haben Augen… Zzz…\\pJetzt ist wohl nicht der Moment, sich welche zu nehmen."),
    ('SleepShroomish', "SHROOMISH: Shroooom… Zzz…", "KNILZ: Knillllz… Zzz…"),
]

# ------------------------------------------------------------------ the carver, who later turns out to be RABAN

CARVER = '''	goto_if_eq VAR_CORALIA_DREAM, 0, @@_EventScript_CarverJustCarves
	goto_if_eq VAR_CORALIA_DREAM, 5, @@_EventScript_CarverChair
	goto_if_ne VAR_CORALIA_DREAM, 3, @@_EventScript_CarverShutters
	goto_if_set FLAG_DREAM_RING, @@_EventScript_CarverHurry
	msgbox @@_Text_CarverRing, MSGBOX_DEFAULT
	closemessage
	playse SE_M_CUT
	delay 40
	playse SE_M_CUT
	delay 40
	playfanfare MUS_OBTAIN_ITEM
	message @@_Text_GotRing
	waitmessage
	waitfanfare
	setflag FLAG_DREAM_RING
@@_EventScript_CarverHurry::
	msgbox @@_Text_CarverHurry, MSGBOX_DEFAULT
	release
	end

@@_EventScript_CarverShutters::
	msgbox @@_Text_CarverShutters, MSGBOX_DEFAULT
	release
	end

@@_EventScript_CarverChair::
	msgbox @@_Text_CarverChair, MSGBOX_DEFAULT
	release
	end

@@_EventScript_CarverJustCarves::
'''
CARVER_TEXTS = [
    ('CarverShutters', "Close the door, quickly! The mist mustn't get in!\\pMy bones told me this morning: close the shutters. I always listen to my bones.", "Tür zu, schnell! Der Nebel darf nicht herein!\\pMeine Knochen haben es mir heute früh gesagt: Mach die Läden zu. Ich höre immer auf meine Knochen."),
    ('CarverRing', "A ring of wood that knows many stories? For SERICA?\\pThen it has to be this one. She wove her very first net between the legs of this chair, you know. I was sitting on it.\\pHm. I can stand, too.",
     "Ein Ring aus Holz, das viele Geschichten kennt? Für SERICA?\\pDann muss es der hier sein. Zwischen den Beinen dieses Stuhls hat sie ihr allererstes Netz gewebt, weißt du. Ich saß drauf.\\pHm. Ich kann auch stehen."),
    ('GotRing', "{PLAYER} received a RING of old wood!", "{PLAYER} erhält einen RING aus altem Holz!"),
    ('CarverHurry', "Tell me… is there a boy out there with a face as if he'd bitten into a lemon? Is he still standing?\\pOf course he is. He's as stubborn as I am. Hurry!",
     "Sag mal… steht da draußen ein Junge, der schaut, als hätte er in eine Zitrone gebissen? Hält er sich noch auf den Beinen?\\pNatürlich tut er das. Er ist genauso stur wie ich. Beeil dich!"),
    ('CarverChair', "I'm carving a new chair. The one over there was supposed to be a TORCHIC, but it's quite comfortable.\\pAt night, there's humming from the well now. A lullaby. I've never slept so well.",
     "Ich schnitze einen neuen Stuhl. Das da drüben sollte ein FLEMMLI werden, aber es sitzt sich ganz gut darauf.\\pNachts summt es jetzt aus dem Brunnen. Ein Schlaflied. Ich habe noch nie so gut geschlafen."),
]
