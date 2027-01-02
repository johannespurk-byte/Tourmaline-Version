"""Tourmaline: the FROSTHORN, the mountain in the north of CORALIA ISLE: its slopes, the snowfield, the summit with the ICE HALL (the second
   totem trial) and the village FIRNHEIM. Imported by routes.py, the landscape is in frost_world.py, the GYM in frost_gym.py.
   VAR_FROST_STORY  0: nothing yet
                    1: knows about the drift ice before the pier, the tunnel is open
                    2: has beaten EIRA, the keeper of the second totem, in the HUT
                    3: TEAM LICHT has left the summit, the sun catcher is off, the ICE HALL is open
                    4: knows the task of the trial,  5: all four fires burn, GLALIE can be called,  6: has beaten the totem, the way to FIRNHEIM is open
                    7: has the AURORA BADGE,  8: has beaten LINNEA before the GYM,  9: the sailor has seen that the ice is gone
   VAR_FROST_FLAMES how many of the four fires burn in the right order (only in the ICE HALL)
   VAR_FROST_SPHEAL 0: nobody looks for it, 1: summit, 2: snowfield, 3: slope, 4: caught
   Nine small quests: FLAG_FROST_Qn_OPEN and FLAG_FROST_Qn_DONE, they are listed in src/tourmaline/quest_log.c."""
import json
import os
import frost_world as fw
import make_world as mw
import tm_shops
from mapkit import *
from lab import say, move, movements, WAIT, HEAL_HERE, ME, LEFT, RIGHT, UP, DOWN
from quests import FOUND, gives, text

SLOPE, FIELD, PEAK, TOWN = fw.SLOPE, fw.FIELD, fw.PEAK, fw.TOWN
HUT, HALL = 'Frosthorn_Hut', 'Frosthorn_IceHall'
PC1, PC2, MART, BATH = 'Firnheim_PokemonCenter_1F', 'Firnheim_PokemonCenter_2F', 'Firnheim_Mart', 'Firnheim_BathHouse'
H1, H2, H3, H4 = ('Firnheim_House%d' % i for i in (1, 2, 3, 4))
GYM = 'Firnheim_Gym'
NAMES = {SLOPE: 'MAP_FROSTHORN', FIELD: 'MAP_FROSTHORN_SNOWFIELD', PEAK: 'MAP_FROSTHORN_SUMMIT', TOWN: 'MAP_FIRNHEIM', HUT: 'MAP_FROSTHORN_HUT', HALL: 'MAP_FROSTHORN_ICE_HALL',
         PC1: 'MAP_FIRNHEIM_POKEMON_CENTER_1F', PC2: 'MAP_FIRNHEIM_POKEMON_CENTER_2F', MART: 'MAP_FIRNHEIM_MART', BATH: 'MAP_FIRNHEIM_BATH_HOUSE',
         H1: 'MAP_FIRNHEIM_HOUSE1', H2: 'MAP_FIRNHEIM_HOUSE2', H3: 'MAP_FIRNHEIM_HOUSE3', H4: 'MAP_FIRNHEIM_HOUSE4', GYM: 'MAP_FIRNHEIM_GYM'}
HOME_MUSIC = 'MUS_TM_FIRNHEIM'
FREE = []                                                       # the cells people may stand on, see start()


def at(x, y):
    """the free cell next to x, y where somebody can stand without closing a way"""
    far, used = FREE
    for r in range(12):
        for c in sorted(((x + i, y + j) for i in range(-r, r + 1) for j in range(-r, r + 1) if max(abs(i), abs(j)) == r), key=lambda c: (abs(c[0] - x) + abs(c[1] - y), c)):
            if c in far and c not in used and fw.map_of(*c) == fw.map_of(x, y) and sum((c[0] + i, c[1] + j) in far for i in (-1, 0, 1) for j in (-1, 0, 1)) >= 8:
                used.add(c)
                return c
    raise SystemExit('no room near %d, %d' % (x, y))


def once(script, flag, item, n=1):
    """somebody with a present; the texts X and XAfter"""
    return '''
@@_EventScript_%(s)s::
	lock
	faceplayer
	goto_if_set %(f)s, @@_EventScript_%(s)sAfter
	msgbox @@_Text_%(s)s, MSGBOX_DEFAULT
	giveitem ITEM_%(i)s, %(n)d
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag %(f)s
@@_EventScript_%(s)sAfter::
	msgbox @@_Text_%(s)sAfter, MSGBOX_DEFAULT
	release
	end
''' % dict(s=script, f=flag, i=item, n=n)


def quest(script, n, ready, item, count=1, yes=True):
    """Somebody with quest n: texts X (asks), XThanks (agreed), XNo, XWaits (not yet done), XDone (gets the reward), XAfter.
       ready: script lines that leave VAR_0x8009 at 0 when everything is done"""
    return '''
@@_EventScript_%(s)s::
	lock
	faceplayer
	goto_if_set FLAG_FROST_Q%(n)d_DONE, @@_EventScript_%(s)sAfter
	goto_if_set FLAG_FROST_Q%(n)d_OPEN, @@_EventScript_%(s)sCheck
	msgbox @@_Text_%(s)s, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_%(s)sNo
	setflag FLAG_FROST_Q%(n)d_OPEN
	playse SE_SUCCESS
	msgbox @@_Text_%(s)sThanks, MSGBOX_DEFAULT
	release
	end

@@_EventScript_%(s)sNo::
	msgbox @@_Text_%(s)sNo, MSGBOX_DEFAULT
	release
	end

@@_EventScript_%(s)sCheck::
	setvar VAR_0x8009, 0
%(r)s	goto_if_ne VAR_0x8009, 0, @@_EventScript_%(s)sWaits
	msgbox @@_Text_%(s)sDone, MSGBOX_DEFAULT
	giveitem ITEM_%(i)s, %(c)d
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_FROST_Q%(n)d_DONE
@@_EventScript_%(s)sAfter::
	msgbox @@_Text_%(s)sAfter, MSGBOX_DEFAULT
	release
	end

@@_EventScript_%(s)sWaits::
	buffernumberstring STR_VAR_1, VAR_0x8009
	msgbox @@_Text_%(s)sWaits, MSGBOX_DEFAULT
	release
	end
''' % dict(s=script, n=n, r=ready, i=item, c=count)


def missing(*flags):
    return ''.join('\tcall_if_unset %s, Frosthorn_EventScript_OneMissing\n' % f for f in flags)


def find(script, flag, local):
    """a thing of a quest that lies around; it can also be found before anybody asks for it"""
    return '''
@@_EventScript_%(s)s::
	lockall
	playfanfare MUS_OBTAIN_ITEM
	message @@_Text_%(s)s
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	setflag %(f)s
	removeobject %(l)s
	releaseall
	end
''' % dict(s=script, f=flag, l=local)


def thing(script, x, y, flag, local):
    return obj('ITEM_BALL', *at(x, y), 'FACE_DOWN', '@' + script, flag, local)


BELL = lambda en, de: (en, "A little sleigh bell! It rings as clear as ice.\\p" + en, "Ein Schlittenglöckchen! Es klingt so klar wie Eis.\\p" + de)[1:]


# ------------------------------------------------------------------ the isle: JOST before the tunnel, the sailor and the drift ice

def gate_objects():
    x, y = mw.MOUNTAIN_DOOR[0]
    return [obj('HIKER', x, y + 1, 'FACE_DOWN', '@Jost', 'FLAG_TEMP_HIDE_JOST', 'LOCALID_TRAIL_JOST'),
            obj('OBJ_EVENT_GFX_SPECIES(MACHOP)', x + 1, y + 1, 'FACE_DOWN', '@JostMachop', 'FLAG_TEMP_HIDE_JOST', 'LOCALID_TRAIL_MACHOP')]


def gate_warps():
    return [dict(x=x, y=y, elevation=0, dest_map=NAMES[SLOPE], dest_warp_id=str(i)) for i, (x, y) in enumerate(mw.MOUNTAIN_DOOR)]


GATE_CODE = '''
@ ------------------------------ the tunnel to the FROSTHORN (see frost.py)
@@_EventScript_JostAway::
	setflag FLAG_TEMP_HIDE_JOST
	return

@@_EventScript_Jost::
	lock
	faceplayer
	goto_if_ge VAR_CORALIA_TOWER, 14, @@_EventScript_JostOpens
	msgbox @@_Text_Jost, MSGBOX_DEFAULT
	release
	end

@@_EventScript_JostOpens::
''' + say('JOST', 'JostOpens') + '''	closemessage
	setvar VAR_FROST_STORY, 1
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject LOCALID_TRAIL_JOST
	removeobject LOCALID_TRAIL_MACHOP
	setflag FLAG_TEMP_HIDE_JOST
	delay 30
	fadescreen FADE_FROM_BLACK
	release
	end

@@_EventScript_JostMachop::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MACHOP, CRY_MODE_NORMAL
	msgbox @@_Text_JostMachop, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@@_EventScript_SignTunnel::
	msgbox @@_Text_SignTunnel, MSGBOX_SIGN
	end
'''
GATE_TEXTS = [
    ('Jost', "Stop right there! Behind this tunnel lies the FROSTHORN, and up there, a snowstorm has been raging for days.\\pI'm JOST of the mountain rescue. Until I know what's wrong with the weather, nobody gets through. Come back when the lighthouse down at the coast works properly again. Without its light, I can't even find my own feet up there.",
     "Halt, keinen Schritt weiter! Hinter diesem Tunnel liegt das FROSTHORN, und da oben tobt seit Tagen ein Schneesturm.\\pIch bin JOST von der Bergwacht. Solange ich nicht weiß, was mit dem Wetter los ist, kommt hier niemand durch. Komm wieder, wenn der Leuchtturm unten an der Küste wieder richtig leuchtet. Ohne sein Licht finde ich da oben nicht mal meine eigenen Füße."),
    ('JostOpens', "You're the one who got the lighthouse back from TEAM LICHT? Then you're exactly who I need!\\pFirst the light of the tower goes mad, then the FROSTHORN does. That's no coincidence. Ice is breaking off up there and drifting all the way down to the pier!\\pMy colleague EIRA is waiting in the HUT, halfway up. I'll go ahead and keep the fire burning. Put on something warm!",
     "Du hast den Leuchtturm von TEAM LICHT zurückgeholt? Dann bist du genau die Hilfe, die ich brauche!\\pErst spielt das Licht im Turm verrückt, dann das FROSTHORN. Das ist kein Zufall. Da oben bricht Eis ab und treibt bis hinunter zum Steg!\\pEIRA wartet auf halber Höhe in der BERGHÜTTE. Ich gehe schon vor und halte das Feuer am Brennen. Zieh dir was Warmes an!"),
    ('JostMachop', "MACHOP: Ma-chop!\\pIt's wearing a red cross on its chest and a very serious face.", "MACHOLLO: Ma-chollo!\\pEs trägt ein rotes Kreuz auf der Brust und macht ein sehr ernstes Gesicht."),
    ('SignTunnel', "FROSTHORN TUNNEL\\pNORTH: FROSTHORN, MOUNTAIN HUT, FIRNHEIM\\pPlease shake the snow off your boots on the way back.", "FROSTHORN-TUNNEL\\pNORDEN: FROSTHORN, BERGHÜTTE, FIRNHEIM\\pAuf dem Rückweg bitte den Schnee von den Stiefeln klopfen."),
]


def floes():
    bx, by, bw, bh = mw.PIER
    return [obj('OBJ_EVENT_GFX_SPECIES(BERGMITE)', x, y, 'FACE_' + d, '0x0', 'FLAG_TEMP_HIDE_FROST_FLOES', z=1)
            for x, y, d in ((bx - 2, by + 5, 'RIGHT'), (bx + bw + 1, by + 4, 'LEFT'), (bx + bw + 3, by + 7, 'DOWN'), (bx - 3, by + 8, 'DOWN'))]


PIER_TRANSITION = '''	setflag FLAG_TEMP_HIDE_FROST_FLOES
	call @@_EventScript_CheckFloes
'''
# the first line of the sailor when VAR_CORALIA_TOWER is 14
PIER_FIRST = '''	goto_if_ge VAR_CORALIA_NIGHT, 1, @@_EventScript_NoIce
	goto_if_ge VAR_CORALIA_BOAT, 1, @@_EventScript_NoIce
	goto_if_ge VAR_FROST_STORY, 9, @@_EventScript_NoIce
	goto_if_eq VAR_FROST_STORY, 8, @@_EventScript_IceGone
	goto_if_ge VAR_FROST_STORY, 6, @@_EventScript_IceMelts
	goto_if_ge VAR_FROST_STORY, 1, @@_EventScript_IceStill
	msgbox @@_Text_Ice, MSGBOX_DEFAULT
	setvar VAR_FROST_STORY, 1
	release
	end

@@_EventScript_IceStill::
	msgbox @@_Text_IceStill, MSGBOX_DEFAULT
	release
	end

@@_EventScript_IceMelts::
	msgbox @@_Text_IceMelts, MSGBOX_DEFAULT
	release
	end

@@_EventScript_IceGone::
	msgbox @@_Text_IceGone, MSGBOX_DEFAULT
	setvar VAR_FROST_STORY, 9
@@_EventScript_NoIce::
'''
PIER_CODE = '''
@ ------------------------------ ice in summer (see frost.py)
@@_EventScript_CheckFloes::
	goto_if_ne VAR_CORALIA_TOWER, 14, Common_EventScript_NopReturn
	goto_if_ge VAR_CORALIA_NIGHT, 1, Common_EventScript_NopReturn
	goto_if_ge VAR_CORALIA_BOAT, 1, Common_EventScript_NopReturn
	goto_if_ge VAR_FROST_STORY, 9, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_FROST_FLOES
	return
'''
PIER_TEXTS = [
    ('Ice', "Thirty-five years at sea, and I've never seen anything like it. Look at the water! Ice! In the middle of summer!\\pBERGMITE are drifting past my pier as if they were on holiday. I can't bring any boat out like this, it would be crushed like a nut.\\pThe ice comes from the FROSTHORN, the mountain in the north of the isle. There's a tunnel at the INLAND PATH, JOST of the mountain rescue guards it. If somebody finds out what's going on up there, we can think about sailing again.",
     "Fünfunddreißig Jahre auf See, und so etwas habe ich noch nie gesehen. Schau dir das Wasser an! Eis! Mitten im Sommer!\\pDa treiben ARKTIP an meinem Steg vorbei, als hätten sie Urlaub. So kriege ich kein Boot hinaus, das wird zerdrückt wie eine Nuss.\\pDas Eis kommt vom FROSTHORN, dem Berg im Norden der Insel. Am INSELPFAD gibt es einen Tunnel, den JOST von der Bergwacht bewacht. Wenn jemand herausfindet, was da oben los ist, können wir wieder ans Auslaufen denken."),
    ('IceStill', "Ice, ice, nothing but ice. Have you already been on the FROSTHORN? The tunnel is at the INLAND PATH, in the north of the big clearing.", "Eis, Eis, nichts als Eis. Warst du schon auf dem FROSTHORN? Der Tunnel ist am INSELPFAD, im Norden der großen Lichtung."),
    ('IceMelts', "The floes are getting smaller! Something has calmed down up there, hasn't it? But it will take a while until the last one has melted.\\pUntil then, have a look at FIRNHEIM. They have a GYM there and the best bath on the isle. My back can tell you all about it.",
     "Die Schollen werden kleiner! Da oben hat sich wohl etwas beruhigt, was? Aber es dauert noch, bis die letzte geschmolzen ist.\\pSchau dir bis dahin FIRNHEIM an. Dort gibt es eine ARENA und das beste Bad der Insel. Mein Rücken kann ein Lied davon singen."),
    ('IceGone', "{PLAYER}! It's gone! This morning there was a crack, and then the sun came out, and every single floe melted away!\\pThe last BERGMITE even waved at me. So that was you, up there on the FROSTHORN? Well, then. Now we can talk about your big journey!",
     "{PLAYER}! Es ist weg! Heute Morgen hat es einmal geknackt, dann kam die Sonne heraus, und jede einzelne Scholle ist geschmolzen!\\pDas letzte ARKTIP hat mir sogar gewinkt. Das warst also du, da oben auf dem FROSTHORN? Na dann. Jetzt können wir über deine große Reise reden!"),
]

# ------------------------------------------------------------------ the slope

FACE = {(-1, 0): 'FACE_LEFT', (1, 0): 'FACE_RIGHT', (0, -1): 'FACE_UP', (0, 1): 'FACE_DOWN'}
GFX = dict(Anton='HIKER', Berta='PICNICKER', Gernot='CAMPER', Milo='YOUNGSTER', Jette='LASS', Lasse='RUNNING_TRIATHLETE_M', Svea='GIRL_3', Ivo='MANIAC', Greta='EXPERT_F', Nils='BOY_3',
           Runar='BLACK_BELT', Alma='HEX_MANIAC')


def fighters(R, name):
    return [R.fighter(GFX[n], *c, FACE[d], '@' + n, s) for n, (c, d, s) in fw.FIGHTERS.items() if fw.map_of(*c) == name]


def battles(R, name):
    return ''.join(R.battle(n, n.upper()) for n, (c, d, s) in fw.FIGHTERS.items() if fw.map_of(*c) == name)


SHARED = '''
@ adds one to what is still missing (for all quests up here)
Frosthorn_EventScript_OneMissing::
	addvar VAR_0x8009, 1
	return
'''


def spheal(local, n, last):
    """quest 3: it rolls away twice; the third time it can be caught"""
    return '''
@@_EventScript_Spheal::
	lock
	faceplayer
	playmoncry SPECIES_SPHEAL_ETERNIA, CRY_MODE_NORMAL
	msgbox @@_Text_Spheal, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_BIKE_HOP
''' + move(local, 'jump_in_place_down', 'jump_in_place_down') + WAIT + ('''	playfanfare MUS_OBTAIN_ITEM
	message @@_Text_SphealCaught
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
''' if last else '''	playse SE_FALL
''' + move(local, *['walk_faster_left', 'walk_faster_down', 'walk_faster_left', 'walk_faster_down'][:3]) + WAIT + '''	msgbox @@_Text_SphealAway, MSGBOX_DEFAULT
	closemessage
''') + '''	removeobject %s
	setvar VAR_FROST_SPHEAL, %d
	setflag FLAG_TEMP_HIDE_SPHEAL
	release
	end

@@_EventScript_ShowSpheal::
	clearflag FLAG_TEMP_HIDE_SPHEAL
	return
''' % (local, n + 1)


def show_spheal(n):
    return '	setflag FLAG_TEMP_HIDE_SPHEAL\n	call_if_eq VAR_FROST_SPHEAL, %d, @@_EventScript_ShowSpheal\n' % n


def pole(i):
    return '''
@@_EventScript_Pole%(i)d::
	lockall
	goto_if_set FLAG_FROST_POLE_%(i)d, @@_EventScript_PoleNew
	goto_if_unset FLAG_FROST_Q4_OPEN, @@_EventScript_PoleOld
	playse SE_M_STRING_SHOT
	delay 20
	setflag FLAG_FROST_POLE_%(i)d
	msgbox @@_Text_PoleTied, MSGBOX_DEFAULT
	releaseall
	end
''' % dict(i=i) + ('''
@@_EventScript_PoleNew::
	msgbox @@_Text_PoleNew, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_PoleOld::
	msgbox @@_Text_PoleOld, MSGBOX_DEFAULT
	releaseall
	end
''' if i in (1, 3) else '')


POLE_TEXTS = [
    ('PoleTied', "You tie one of JOST's new flags to the pole. Now it can be seen from far away!", "Du bindest eine von JOSTs neuen Fahnen an die Stange. Jetzt sieht man sie schon von Weitem!"),
    ('PoleNew', "A brand new flag flutters in the wind.", "Eine nagelneue Fahne flattert im Wind."),
    ('PoleOld', "Little flags on a pole show the way when everything is white. The storm has torn them to shreds.", "Kleine Fahnen an einer Stange zeigen den Weg, wenn alles weiß ist. Der Sturm hat sie ganz zerfetzt.")]


def soup(name, i):
    """quest 5: somebody freezing who gets a bowl of soup"""
    return '''
@@_EventScript_%(n)s::
	lock
	faceplayer
	goto_if_set FLAG_FROST_SOUP_%(i)d, @@_EventScript_%(n)sAfter
	msgbox @@_Text_%(n)s, MSGBOX_DEFAULT
	goto_if_unset FLAG_FROST_Q5_OPEN, @@_EventScript_%(n)sEnd
	playse SE_RG_BAG_POCKET
	msgbox @@_Text_%(n)sSoup, MSGBOX_DEFAULT
	setflag FLAG_FROST_SOUP_%(i)d
@@_EventScript_%(n)sAfter::
	msgbox @@_Text_%(n)sAfter, MSGBOX_DEFAULT
@@_EventScript_%(n)sEnd::
	release
	end
''' % dict(n=name, i=i)


def slope(R, on):
    lady = 'LOCALID_FROSTHORN_LADY'
    R.outdoor(SLOPE, fighters(R, SLOPE) + [
        obj('RUNNING_TRIATHLETE_F', *at(40, 101), 'LOOK_AROUND', '@Runner'),
        R.mon('SWINUB', *at(12, 104), 'WANDER_AROUND', '@Swinub', 1, 1), R.mon('SWINUB', *at(15, 102), 'WANDER_AROUND', '@Swinub', 1, 1),
        R.mon('STANTLER', *at(42, 115), 'LOOK_AROUND', '@Stantler'),
        R.mon('FROSLASS', *at(14, 84), 'FACE_DOWN', '@Lady', flag='FLAG_TEMP_HIDE_FROSLASS', local=lady),
        R.mon('SPHEAL_ETERNIA', *at(48, 104), 'FACE_DOWN', '@Spheal', flag='FLAG_TEMP_HIDE_SPHEAL', local='LOCALID_FROSTHORN_SPHEAL'),
        thing('Bell1', 9, 98, 'FLAG_FROST_BELL_1', 'LOCALID_FROSTHORN_BELL'), thing('Coal', 52, 98, 'FLAG_FROST_SNOWMAN_2', 'LOCALID_FROSTHORN_COAL'),
        ball(*at(50, 114), 'ITEM_HEAT_ROCK', 'FLAG_ITEM_FROST_1'), ball(*at(7, 109), 'ITEM_GREAT_BALL', 'FLAG_ITEM_FROST_2'), ball(*at(46, 82), 'ITEM_HYPER_POTION', 'FLAG_ITEM_FROST_3'),
        ball(*at(52, 88), 'ITEM_NEVER_MELT_ICE', 'FLAG_ITEM_FROST_4'), ball(*at(30, 104), 'ITEM_CHARCOAL', 'FLAG_ITEM_FROST_5')], [
        sign(*fw.SIGNS['foot'], '@SignFoot'), sign(*fw.SIGNS['hut'], '@SignHut'), sign(51, 102, '@Logs'), sign(43, 100, '@Sled'),
        hidden(*at(17, 110), 'ITEM_STAR_PIECE', 'FLAG_HIDDEN_ITEM_FROST_1'), hidden(*at(38, 116), 'ITEM_PP_UP', 'FLAG_HIDDEN_ITEM_FROST_2')],
              [warp(x, y, R.TRAIL, i) for i, (x, y) in enumerate(fw.ENTRY)] + [warp(*fw.HUT, HUT, 0)],
              section='MAPSEC_FROSTHORN', music='MUS_TM_FROSTHORN', on=on)
    write_scripts(SLOPE, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	.byte 0

@@_OnTransition:
	setflag FLAG_TEMP_HIDE_FROSLASS
	call_if_set FLAG_FROST_Q8_OPEN, @@_EventScript_ShowLady
''' + show_spheal(3) + '	end\n' + SHARED + r'''
@@_EventScript_ShowLady::
	goto_if_set FLAG_FROST_GIFT_6, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_FROSLASS
	return

@ quest 8: the white lady
@@_EventScript_Lady::
	lockall
	msgbox @@_Text_Lady, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_FROSLASS, CRY_MODE_ENCOUNTER
''' + move(lady, LEFT, UP, RIGHT, DOWN) + WAIT + r'''	msgbox @@_Text_LadyTurns, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_FROSLASS, 23, ITEM_SPELL_TAG
	dowildbattle
	setflag FLAG_FROST_GIFT_6
	setflag FLAG_TEMP_HIDE_FROSLASS
	removeobject LOCALID_FROSTHORN_LADY
	msgbox @@_Text_LadyGone, MSGBOX_DEFAULT
	releaseall
	end
''' + spheal('LOCALID_FROSTHORN_SPHEAL', 3, True) + soup('Runner', 1) + find('Bell1', 'FLAG_FROST_BELL_1', 'LOCALID_FROSTHORN_BELL') + find('Coal', 'FLAG_FROST_SNOWMAN_2', 'LOCALID_FROSTHORN_COAL') +
                  battles(R, SLOPE) + R.cry('Swinub', 'SWINUB') + R.cry('Stantler', 'STANTLER') + R.read('SignFoot', 'SignHut', 'Logs', 'Sled') + movements(), [
        ('Lady', "A figure in white stands between the trees. The snow around it makes no sound.\\pIt is humming a song.", "Zwischen den Bäumen steht eine Gestalt in Weiß. Der Schnee um sie herum macht kein Geräusch.\\pSie summt ein Lied."),
        ('LadyTurns', "It turns around. It isn't a lady. It's a FROSLASS, and it doesn't like being disturbed while singing!", "Sie dreht sich um. Es ist gar keine Frau. Es ist ein FROSDEDJE, und es mag nicht, wenn man es beim Singen stört!"),
        ('LadyGone', "Only a few snow crystals are left in the air, and the last note of the song.\\pThe people of FIRNHEIM should hear about this!", "Nur ein paar Schneekristalle bleiben in der Luft und der letzte Ton des Liedes.\\pDas sollten die Leute in FIRNHEIM erfahren!"),
        ('Spheal', "SPHEAL: Spheal, spheal!\\pThere it is, the runaway! It claps its flippers and looks at you expectantly.", "SEEMOPS: Mops, mops!\\pDa ist ja der Ausreißer! Es klatscht in die Flossen und schaut dich erwartungsvoll an."),
        ('SphealCaught', "SPHEAL rolls right into your arms! Time to bring it home to FIRNHEIM.", "SEEMOPS rollt dir direkt in die Arme! Zeit, es nach FIRNHEIM nach Hause zu bringen."),
        ('Runner', "B-b-brr! I run up the FROSTHORN every day. But t-t-today I can't feel my toes any more!", "B-b-brr! Ich laufe jeden Tag das FROSTHORN hinauf. Aber h-h-heute spüre ich meine Zehen nicht mehr!"),
        ('RunnerSoup', "Soup? From the HUT? You're an angel!\\pSluuurp… Ahh! It goes right down into my toes!", "Suppe? Aus der HÜTTE? Du bist ein Engel!\\pSchlüüürf… Ahh! Die wärmt bis in die Zehen!"),
        ('RunnerAfter', "Ten, nine, eight… all my toes are back! Off I go!", "Zehn, neun, acht… Alle Zehen wieder da! Und weiter geht es!"),
        ('Bell1', *BELL("It was hanging on a branch.", "Es hing an einem Zweig.")),
        ('Coal', "Two round lumps of coal! They look just like a pair of eyes.", "Zwei runde Kohlestücke! Sie sehen aus wie zwei Augen."),
        ('Swinub', "SWINUB: Swiii!\\pIt sniffs at your pockets and sneezes.", "QUIEKEL: Quiiik!\\pEs schnuppert an deinen Taschen und niest."),
        ('Stantler', "STANTLER: Rrruh!\\pThe longer you look at its antlers, the more the trees begin to dance…", "DAMHIRPLEX: Rrruh!\\pJe länger du auf sein Geweih schaust, desto mehr tanzen die Bäume…"),
        ('SignFoot', "FROSTHORN, 1204 metres\\pNORTH: MOUNTAIN HUT, SNOWFIELD\\pSOUTH: TUNNEL TO THE INLAND PATH", "FROSTHORN, 1204 Meter\\pNORDEN: BERGHÜTTE, SCHNEEFELD\\pSÜDEN: TUNNEL ZUM INSELPFAD"),
        ('SignHut', "MOUNTAIN HUT\\pHot soup, warm stove, mountain rescue. Come in!", "BERGHÜTTE\\pHeiße Suppe, warmer Ofen, Bergwacht. Herein!"),
        ('Logs', "Firewood for a whole winter. Somebody has carved a face into every log.", "Brennholz für einen ganzen Winter. In jedes Scheit hat jemand ein Gesicht geschnitzt."),
        ('Sled', "A rescue sled. “DO NOT RACE!”, it says. Somebody has crossed out the NOT.", "Ein Rettungsschlitten. “KEINE RENNEN!”, steht darauf. Das KEINE hat jemand durchgestrichen."),
        ('AntonIntro', "Ho! Nobody climbs the FROSTHORN without warming up first!", "Ho! Keiner steigt aufs FROSTHORN, ohne sich vorher aufzuwärmen!"),
        ('AntonDefeat', "Now I'm warm. Very warm!", "Jetzt ist mir warm. Sehr warm!"),
        ('AntonAfter', "There's a HUT halfway up. EIRA makes sure that nobody has to sleep outside in this weather.", "Auf halber Höhe steht eine HÜTTE. EIRA sorgt dafür, dass bei dem Wetter niemand draußen schlafen muss."),
        ('BertaIntro', "My thermos is empty, my hands are cold. What helps against that? A battle!", "Meine Thermoskanne ist leer, meine Hände sind kalt. Was hilft dagegen? Ein Kampf!"),
        ('BertaDefeat', "And now my feet are cold, too!", "Und jetzt habe ich auch noch kalte Füße!"),
        ('BertaAfter', "You're going to the HUT? The soup there is famous. I've had three bowls, and that was only breakfast.", "Du willst zur HÜTTE? Die Suppe dort ist berühmt. Ich hatte drei Teller, und das war erst das Frühstück."),
        ('GernotIntro', "I've pitched my tent here. It flew away. So now I've got time for you!", "Hier habe ich mein Zelt aufgeschlagen. Es ist weggeflogen. Also habe ich jetzt Zeit für dich!"),
        ('GernotDefeat', "Blown away, just like my tent…", "Weggepustet, genau wie mein Zelt…"),
        ('GernotAfter', "If you see a green tent flying past: it's mine!", "Falls ein grünes Zelt an dir vorbeifliegt: Das ist meins!"),
        ('MiloIntro', "The stairs here have 88 steps. I counted them twice, because I lost count at 61!", "Die Treppen hier haben 88 Stufen. Ich habe zweimal gezählt, weil ich bei 61 durcheinandergekommen bin!"),
        ('MiloDefeat', "I've lost count again!", "Jetzt habe ich mich schon wieder verzählt!"),
        ('MiloAfter', "Up there it's snowing. Down there it isn't. I'm standing exactly in between, with one foot in the winter!", "Da oben schneit es. Da unten nicht. Ich stehe genau dazwischen, mit einem Fuß im Winter!"),
        ('JetteIntro', "Snowball fight! Oh, you have POKéMON? Even better!", "Schneeballschlacht! Oh, du hast POKéMON? Noch besser!"),
        ('JetteDefeat', "Direct hit!", "Volltreffer!"),
        ('JetteAfter', "The snow starts right behind me. ICE POKéMON live up there. Bring something fiery!", "Gleich hinter mir fängt der Schnee an. Da oben leben EIS-POKéMON. Nimm etwas Feuriges mit!"),
    ])


# ------------------------------------------------------------------ the snowfield

def field(R, on):
    G = fw.GATE
    R.outdoor(FIELD, fighters(R, FIELD) + [
        R.mon('AVALUGG', *G[0], 'FACE_LEFT', '@Wall', flag='FLAG_TEMP_HIDE_FROST_WALL', local='LOCALID_SNOWFIELD_WALL_1'),
        R.mon('BERGMITE', *G[1], 'FACE_LEFT', '@Wall', flag='FLAG_TEMP_HIDE_FROST_WALL', local='LOCALID_SNOWFIELD_WALL_2'),
        obj('FISHERMAN', 24, 48, 'FACE_LEFT', '@Fisher'),
        R.mon('DELIBIRD', *at(54, 57), 'LOOK_AROUND', '@Delibird'), R.mon('SNORUNT', *at(14, 60), 'WANDER_AROUND', '@Snorunt', 1, 1), R.mon('SNORUNT', *at(17, 58), 'WANDER_AROUND', '@Snorunt', 1, 1),
        R.mon('SPHEAL_ETERNIA', *at(30, 57), 'FACE_DOWN', '@Spheal', flag='FLAG_TEMP_HIDE_SPHEAL', local='LOCALID_SNOWFIELD_SPHEAL'),
        thing('Bell2', 8, 44, 'FLAG_FROST_BELL_2', 'LOCALID_SNOWFIELD_BELL_1'), thing('Bell3', 54, 42, 'FLAG_FROST_BELL_3', 'LOCALID_SNOWFIELD_BELL_2'),
        ball(*at(10, 38), 'ITEM_ICY_ROCK', 'FLAG_ITEM_FROST_6'), ball(*at(28, 50), 'ITEM_ICE_STONE', 'FLAG_ITEM_FROST_7'), ball(*at(50, 60), 'ITEM_ULTRA_BALL', 'FLAG_ITEM_FROST_8'),
        ball(*at(8, 56), 'ITEM_SNOWBALL', 'FLAG_ITEM_FROST_9'), ball(*at(44, 70), 'ITEM_FULL_HEAL', 'FLAG_ITEM_FROST_10')], [
        sign(*fw.SIGNS['field'], '@SignField'), sign(*fw.SIGNS['fork'], '@SignFork'), sign(*fw.SIGNS['lake'], '@SignLake'), sign(23, 47, '@Hole'),
        sign(22, 62, '@Pole1'), sign(44, 42, '@Pole2'),
        hidden(*at(18, 36), 'ITEM_PEARL_STRING', 'FLAG_HIDDEN_ITEM_FROST_3'), hidden(*at(52, 54), 'ITEM_RARE_CANDY', 'FLAG_HIDDEN_ITEM_FROST_4')],
              section='MAPSEC_FROSTHORN_SNOW', music='MUS_TM_FROSTHORN_SNOW', on=on, weather='SNOW')
    write_scripts(FIELD, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	.byte 0

@@_OnTransition:
	call_if_ge VAR_FROST_STORY, 6, @@_EventScript_NoWall
''' + show_spheal(2) + r'''	end

@@_EventScript_NoWall::
	setflag FLAG_TEMP_HIDE_FROST_WALL
	return

@ the way to the village is closed until GLALIE has calmed down
@@_EventScript_Wall::
	lockall
	waitse
	playmoncry SPECIES_AVALUGG, CRY_MODE_NORMAL
	msgbox @@_Text_Wall, MSGBOX_DEFAULT
	waitmoncry
	goto_if_ge VAR_FROST_STORY, 2, @@_EventScript_WallKnown
	releaseall
	end

@@_EventScript_WallKnown::
	msgbox @@_Text_WallKnown, MSGBOX_DEFAULT
	releaseall
	end

@ quest 6: the giant under the ice. And he is one of those who wait for soup (quest 5)
@@_EventScript_Fisher::
	lock
	faceplayer
	call_if_set FLAG_FROST_Q5_OPEN, @@_EventScript_FisherSoup
	goto_if_set FLAG_FROST_Q6_DONE, @@_EventScript_FisherAfter
	goto_if_set FLAG_FROST_GIFT_5, @@_EventScript_FisherDone
	goto_if_set FLAG_FROST_Q6_OPEN, @@_EventScript_FisherAgain
	msgbox @@_Text_Fisher, MSGBOX_DEFAULT
	setflag FLAG_FROST_Q6_OPEN
@@_EventScript_FisherAgain::
	msgbox @@_Text_FisherAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_FisherNo
	closemessage
	playse SE_RG_BAG_POCKET
	delay 60
	msgbox @@_Text_FisherWaits, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 4
	playse SE_M_EARTHQUAKE
	special ShakeCamera
	waitstate
	playmoncry SPECIES_CETITAN, CRY_MODE_ENCOUNTER
	msgbox @@_Text_FisherGiant, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_CETITAN, 25, ITEM_NEVER_MELT_ICE
	dowildbattle
	setflag FLAG_FROST_GIFT_5
@@_EventScript_FisherDone::
	msgbox @@_Text_FisherDone, MSGBOX_DEFAULT
	giveitem ITEM_MYSTIC_WATER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_FROST_Q6_DONE
@@_EventScript_FisherAfter::
	msgbox @@_Text_FisherAfter, MSGBOX_DEFAULT
	release
	end

@@_EventScript_FisherNo::
	msgbox @@_Text_FisherNo, MSGBOX_DEFAULT
	release
	end

@@_EventScript_FisherSoup::
	goto_if_set FLAG_FROST_SOUP_2, Common_EventScript_NopReturn
	playse SE_RG_BAG_POCKET
	msgbox @@_Text_FisherSoup, MSGBOX_DEFAULT
	setflag FLAG_FROST_SOUP_2
	return
''' + pole(1) + pole(2) + spheal('LOCALID_SNOWFIELD_SPHEAL', 2, False) + find('Bell2', 'FLAG_FROST_BELL_2', 'LOCALID_SNOWFIELD_BELL_1') + find('Bell3', 'FLAG_FROST_BELL_3', 'LOCALID_SNOWFIELD_BELL_2') + battles(R, FIELD) +
                  R.cry('Delibird', 'DELIBIRD') + R.cry('Snorunt', 'SNORUNT') + R.read('SignField', 'SignFork', 'SignLake', 'Hole') + movements(), POLE_TEXTS + [
        ('Wall', "AVALUGG: Grrrummm…\\pA huge AVALUGG and its little one have lain down right across the way to FIRNHEIM. They don't move an inch.", "ARKTILAS: Grrrummm…\\pEin riesiges ARKTILAS und sein Kleines haben sich quer über den Weg nach FIRNHEIM gelegt. Sie bewegen sich keinen Zentimeter."),
        ('WallKnown', "They're guarding the village from the storm! They will only leave when GLALIE has calmed down.", "Sie beschützen das Dorf vor dem Sturm! Sie gehen wohl erst, wenn FIRNONTOR sich beruhigt hat."),
        ('Fisher', "Psst! Not so loud! There's something under the ice.\\pFor three weeks I've been sitting at this hole. Something keeps eating my bait, my hook and yesterday even my sandwich. It must be gigantic!", "Psst! Nicht so laut! Unter dem Eis ist etwas.\\pSeit drei Wochen sitze ich an diesem Loch. Irgendetwas frisst mir den Köder weg, den Haken und gestern sogar mein Butterbrot. Es muss gigantisch sein!"),
        ('FisherAsk', "My arms are tired. Would you hold the line for a moment?\\pBut be warned: if it bites, it bites!", "Meine Arme sind müde. Hältst du mal kurz die Schnur?\\pAber sei gewarnt: Wenn es beißt, dann beißt es!"),
        ('FisherNo', "I understand. I'm a bit scared myself.", "Das verstehe ich. Ich habe selbst ein bisschen Angst."),
        ('FisherWaits', "You hold the line…\\p…\\p… …\\pNothing. Or wait… the ice is humming!", "Du hältst die Schnur…\\p…\\p… …\\pNichts. Oder warte… Das Eis brummt!"),
        ('FisherGiant', "The ice bursts open! A CETITAN, as big as a boat, comes up out of the deep!", "Das Eis birst! Ein KOLOWAL, so groß wie ein Boot, kommt aus der Tiefe herauf!"),
        ('FisherDone', "Did you see that? DID YOU SEE THAT? So it was a CETITAN who ate my sandwich!\\pNobody at home is going to believe me. This was hanging on the hook afterwards. It's yours!", "Hast du das gesehen? HAST DU DAS GESEHEN? Ein KOLOWAL hat also mein Butterbrot gefressen!\\pDas glaubt mir zu Hause kein Mensch. Das hier hing danach am Haken. Es gehört dir!"),
        ('FisherAfter', "Since then, I always throw a second sandwich into the hole. We're friends now.", "Seitdem werfe ich immer ein zweites Butterbrot ins Loch. Wir sind jetzt Freunde."),
        ('FisherSoup', "Wait, what smells so good? Soup from the HUT! For me?\\pSluuurp… Now I can sit here for another three weeks!", "Moment, was riecht denn hier so gut? Suppe aus der HÜTTE! Für mich?\\pSchlüüürf… Jetzt halte ich noch mal drei Wochen durch!"),
        ('Spheal', "SPHEAL: Spheal!\\pIt rolled all the way down here! It seems to think this is a game.", "SEEMOPS: Mops!\\pEs ist bis hier herunter gerollt! Es hält das Ganze wohl für ein Spiel."),
        ('SphealAway', "And off it rolls again, across the field and down the SLOPE!", "Und schon rollt es wieder davon, quer über das Feld und den HANG hinunter!"),
        ('Bell2', *BELL("It was stuck in a snowdrift.", "Es steckte in einer Schneewehe.")),
        ('Bell3', *BELL("It lay behind a boulder.", "Es lag hinter einem Felsbrocken.")),
        ('Delibird', "DELIBIRD: Deli, deli!\\pIt rummages in its sack and finds… a used handkerchief.", "BOTOGEL: Boto, boto!\\pEs wühlt in seinem Sack und findet… ein benutztes Taschentuch."),
        ('Snorunt', "SNORUNT: Brrr! Brrr!\\pIt's trembling, but it's smiling. It likes the cold.", "SCHNEPPKE: Brrr! Brrr!\\pEs bibbert, aber es lächelt. Es mag die Kälte."),
        ('SignField', "SNOWFIELD\\pNORTH: SUMMIT\\pEAST: FIRNHEIM\\pSOUTH: MOUNTAIN HUT", "SCHNEEFELD\\pNORDEN: GIPFEL\\pOSTEN: FIRNHEIM\\pSÜDEN: BERGHÜTTE"),
        ('SignFork', "EAST: FIRNHEIM, the village in the snow\\p“A warm bath for cold feet!”", "OSTEN: FIRNHEIM, das Dorf im Schnee\\p“Ein warmes Bad für kalte Füße!”"),
        ('SignLake', "MIRROR LAKE\\pWho steps onto the ice slides until something stops them. Don't blame the lake!", "SPIEGELSEE\\pWer aufs Eis tritt, rutscht, bis ihn etwas aufhält. Der See kann nichts dafür!"),
        ('Hole', "A round hole in the ice. Something down there is breathing…", "Ein rundes Loch im Eis. Da unten atmet etwas…"),
        ('LasseIntro', "I run through the snow barefoot! Well, almost. In socks. Two pairs.", "Ich laufe barfuß durch den Schnee! Na ja, fast. In Socken. Zwei Paar."),
        ('LasseDefeat', "My socks are wet!", "Meine Socken sind nass!"),
        ('LasseAfter', "If you keep moving, you don't freeze. That's true for battles, too!", "Wer in Bewegung bleibt, friert nicht. Das gilt auch für Kämpfe!"),
        ('SveaIntro', "Every snowflake is unique. So is every defeat. Would you like one?", "Jede Schneeflocke ist einzigartig. Jede Niederlage auch. Möchtest du eine?"),
        ('SveaDefeat', "This one was mine, then.", "Dann war die hier wohl für mich."),
        ('SveaAfter', "I draw snowflakes. Nineteen hundred so far. They hold very still, until they melt.", "Ich zeichne Schneeflocken. Bisher neunzehnhundert. Sie halten ganz still, bis sie schmelzen."),
        ('IvoIntro', "I'm looking for the lost TENT of the mountain. It's green, and it's said to appear only in a storm!", "Ich suche das verschollene ZELT des Berges. Es ist grün, und es erscheint nur bei Sturm!"),
        ('IvoDefeat', "A riddle more, a victory less.", "Ein Rätsel mehr, ein Sieg weniger."),
        ('IvoAfter', "What do you mean, it belongs to a camper down there? You've just ruined my life's work!", "Wie, das gehört einem Camper da unten? Du hast gerade mein Lebenswerk zerstört!"),
        ('GretaIntro', "I was already skating on this lake when your grandma was still in nappies. Come here, little one!", "Ich bin auf diesem See schon Schlittschuh gelaufen, als deine Oma noch in den Windeln lag. Komm nur her!"),
        ('GretaDefeat', "Well, well. Good footwork!", "Sieh an, sieh an. Gute Beinarbeit!"),
        ('GretaAfter', "In all my years, the FROSTHORN has never been as angry as now. Somebody has woken it up, and not gently.", "In all den Jahren war das FROSTHORN nie so wütend wie jetzt. Irgendwer hat es geweckt, und zwar nicht gerade sanft."),
    ] + [
        ('NilsIntro', "I built a snow fort! Whoever wants to get past has to battle the king!", "Ich habe eine Schneeburg gebaut! Wer vorbei will, muss gegen den König kämpfen!"),
        ('NilsDefeat', "The fort has fallen!", "Die Burg ist gefallen!"),
        ('NilsAfter', "People in white coats went up to the summit. They didn't even look at my fort. How rude!", "Leute in weißen Mänteln sind zum Gipfel hinauf. Sie haben meine Burg nicht mal angeschaut. Unverschämt!"),
    ])


# ------------------------------------------------------------------ the summit: TEAM LICHT and the sun catcher

def summit(R, on):
    mx, my = fw.MACHINE
    so, e = 'LOCALID_SUMMIT_SOLARA', 'LOCALID_SUMMIT_EIRA'
    x0, y0 = fw.MAPS[PEAK][:2]
    cells = [(x, fw.CAVE_DOOR[0][1] + 1) for x, _ in fw.CAVE_DOOR]
    sx, sy = mx + 1, my + 3
    R.outdoor(PEAK, fighters(R, PEAK) + [
        obj('LICHT_ADMIN_F', sx, sy, 'FACE_UP', '@Solara', 'FLAG_TEMP_HIDE_FROST_LICHT', so),
        *[dict(R.fighter(g, *at(x, y), f, '@Grunt%d' % i, 3), flag='FLAG_TEMP_HIDE_FROST_LICHT', local_id='LOCALID_SUMMIT_GRUNT_%d' % i)
          for i, g, x, y, f in ((1, 'LICHT_GRUNT_M', mx + 5, my + 3, 'FACE_DOWN'), (2, 'LICHT_GRUNT_F', mx - 2, my + 5, 'FACE_RIGHT'))],
        obj('EIRA', sx + 1, sy, 'FACE_LEFT', '0x0', 'FLAG_TEMP_HIDE_EIRA', e),
        obj('CAMERAMAN', *at(44, 9), 'FACE_UP', '@Photographer'), obj('SCIENTIST_1', *at(22, 9), 'FACE_UP', '@Astronomer'),
        R.mon('SPHEAL_ETERNIA', *at(40, 26), 'FACE_DOWN', '@Spheal', flag='FLAG_TEMP_HIDE_SPHEAL', local='LOCALID_SUMMIT_SPHEAL'),
        R.mon('CRYOGONAL', *at(46, 7), 'WALK_IN_PLACE_DOWN', '@Cryogonal'),
        thing('Bell4', 24, 5, 'FLAG_FROST_BELL_4', 'LOCALID_SUMMIT_BELL'),
        ball(*at(18, 12), 'ITEM_LIGHT_BALL', 'FLAG_ITEM_FROST_11'), ball(*at(48, 5), 'ITEM_FOCUS_SASH', 'FLAG_ITEM_FROST_12'), ball(*at(28, 27), 'ITEM_MAX_REVIVE', 'FLAG_ITEM_FROST_13')], [
        sign(*fw.SIGNS['summit'], '@SignSummit'), sign(27, 24, '@Pole3'),
        hidden(*at(17, 15), 'ITEM_COMET_SHARD', 'FLAG_HIDDEN_ITEM_FROST_5')] +
              R.many([(mx + i, my + j) for i in range(3) for j in (1, 2)], '@Machine') + R.many([(29, 7), (30, 7), (33, 7), (34, 7)], '@Gate'),
              [warp(x, y, HALL, 0) for x, y in fw.CAVE_DOOR],
              coords=[dict(type='trigger', x=x, y=y, elevation=3, var='VAR_FROST_STORY', var_value=str(v), script='@Closed') for x, y in cells for v in (0, 1, 2)],
              section='MAPSEC_FROSTHORN_SNOW', music='MUS_TM_FROSTHORN_SNOW', on=on, weather='SNOW')
    grunts = ''.join('''
@@_EventScript_Grunt%(i)d::
	trainerbattle_single TRAINER_ISLE_LICHT_%(n)d, @@_Text_Grunt%(i)dIntro, @@_Text_Grunt%(i)dDefeat
	msgbox @@_Text_Grunt%(i)dAfter, MSGBOX_AUTOCLOSE
	end
''' % dict(i=i, n=n) for i, n in ((1, GRUNTS[0]), (2, GRUNTS[1])))
    write_scripts(PEAK, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	.byte 0

@@_OnTransition:
	setflag FLAG_TEMP_HIDE_FROST_LICHT
	setflag FLAG_TEMP_HIDE_EIRA
	call_if_le VAR_FROST_STORY, 2, @@_EventScript_ShowLicht
''' + show_spheal(1) + r'''	end

@@_EventScript_ShowLicht::
	clearflag FLAG_TEMP_HIDE_FROST_LICHT
	return

@ the ICE HALL stays closed as long as the machine is running
@@_EventScript_Closed::
	lockall
	playse SE_M_GUST2
	msgbox @@_Text_Closed, MSGBOX_DEFAULT
	closemessage
''' + move(ME, 'walk_down') + WAIT + r'''	releaseall
	end
''' + grunts + r'''
@@_EventScript_Solara::
	lock
	faceplayer
	goto_if_le VAR_FROST_STORY, 1, @@_EventScript_SolaraBusy
''' + say('SOLARA', 'SolaraSees', 'SolaraPlan') + r'''	closemessage
	trainerbattle_no_intro TRAINER_ISLE_SOLARA_2, @@_Text_SolaraDefeat
	lockall
''' + say('SOLARA', 'SolaraAfter') + r'''	closemessage
	playse SE_EXIT
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SUMMIT_SOLARA
	removeobject LOCALID_SUMMIT_GRUNT_1
	removeobject LOCALID_SUMMIT_GRUNT_2
	setflag FLAG_TEMP_HIDE_FROST_LICHT
	clearflag FLAG_TEMP_HIDE_EIRA
	addobject LOCALID_SUMMIT_EIRA
	delay 30
	fadescreen FADE_FROM_BLACK
''' + say('EIRA', 'EiraHere') + r'''	closemessage
''' + move(e, UP) + move(ME, UP) + WAIT + r'''	playse SE_CLICK
	delay 20
	playse SE_ICE_BREAK
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	setvar VAR_FROST_STORY, 3
	msgbox @@_Text_MachineOff, MSGBOX_DEFAULT
''' + move(e, LEFT) + WAIT + say('EIRA', 'EiraHall') + HEAL_HERE + say('EIRA', 'EiraGoes') + r'''	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject LOCALID_SUMMIT_EIRA
	setflag FLAG_TEMP_HIDE_EIRA
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

@@_EventScript_SolaraBusy::
''' + say('SOLARA', 'SolaraBusy') + r'''	release
	end

@@_EventScript_Machine::
	lockall
	goto_if_ge VAR_FROST_STORY, 3, @@_EventScript_MachineRests
	msgbox @@_Text_Machine, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_MachineRests::
	msgbox @@_Text_MachineRests, MSGBOX_DEFAULT
	releaseall
	end

@ quest 7: the northern lights. They can only be seen at night
@@_EventScript_Astronomer::
	lock
	faceplayer
	goto_if_set FLAG_FROST_Q7_DONE, @@_EventScript_AstronomerAfter
	goto_if_set FLAG_FROST_Q7_OPEN, @@_EventScript_AstronomerCheck
	msgbox @@_Text_Astronomer, MSGBOX_DEFAULT
	setflag FLAG_FROST_Q7_OPEN
@@_EventScript_AstronomerCheck::
	gettimeofday
	goto_if_ge VAR_0x8000, TIME_EVENING, @@_EventScript_Aurora
	msgbox @@_Text_AstronomerDay, MSGBOX_DEFAULT
	release
	end

@@_EventScript_Aurora::
	msgbox @@_Text_AstronomerNight, MSGBOX_DEFAULT
	closemessage
''' + move(ME, UP) + WAIT + r'''	fadeoutbgm 1
	delay 40
	playse SE_M_MORNING_SUN
	fadescreenspeed FADE_TO_WHITE, 4
	delay 30
	fadescreenspeed FADE_FROM_WHITE, 4
	msgbox @@_Text_Aurora, MSGBOX_DEFAULT
	closemessage
	fadeinbgm 1
	faceplayer
	msgbox @@_Text_AstronomerDone, MSGBOX_DEFAULT
	giveitem ITEM_SHINY_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_FROST_Q7_DONE
@@_EventScript_AstronomerAfter::
	msgbox @@_Text_AstronomerAfter, MSGBOX_DEFAULT
	release
	end
''' + soup('Photographer', 3) + pole(3) + spheal('LOCALID_SUMMIT_SPHEAL', 1, False) + find('Bell4', 'FLAG_FROST_BELL_4', 'LOCALID_SUMMIT_BELL') + battles(R, PEAK) + R.cry('Cryogonal', 'CRYOGONAL') + R.read('SignSummit', 'Gate') + movements(), POLE_TEXTS + [
        ('Closed', "A wall of icy wind shoots out of the gate and pushes you back!\\pAs long as the machine over there is running, nobody gets in.", "Eine Wand aus eisigem Wind schießt aus dem Tor und drückt dich zurück!\\pSolange die Maschine da drüben läuft, kommt hier niemand hinein."),
        ('SolaraBusy', "Not now! Who let you up here? Go back down and get warm, little one.", "Jetzt nicht! Wer hat dich denn hier heraufgelassen? Geh wieder runter und wärm dich auf."),
        ('SolaraSees', "…More mirrors to the north, I said! …You?!\\pThe child from the lighthouse! Do you have nothing better to do than standing in our light?", "…Mehr Spiegel nach Norden, habe ich gesagt! …Du?!\\pDas Kind vom Leuchtturm! Hast du nichts Besseres zu tun, als uns im Licht zu stehen?"),
        ('SolaraPlan', "This is the SUN CATCHER. Snow throws back every ray of light, and up here there's more snow than anywhere else. We collect it all: a light that never sets!\\pThe mountain gets colder because of it, that's true. And its GLALIE is a little upset. But what's a bit of frost compared to eternal day?\\pYou won't ruin this for me a second time!",
         "Das ist der SONNENFÄNGER. Schnee wirft jeden Lichtstrahl zurück, und nirgends gibt es mehr Schnee als hier oben. Wir sammeln alles ein: ein Licht, das niemals untergeht!\\pDer Berg wird dadurch kälter, das stimmt. Und sein FIRNONTOR ist ein bisschen verärgert. Aber was ist schon ein wenig Frost gegen den ewigen Tag?\\pEin zweites Mal verdirbst du mir das nicht!"),
        ('SolaraDefeat', "Blinded… again?!", "Geblendet… schon wieder?!"),
        ('SolaraAfter', "Fine. Keep your shadows and your cold feet. We've already collected more than enough light here.\\pThe mainland is big, and so is our plan. HELIO is already waiting. Come on, everybody, back to the ship!",
         "Na schön. Behalt deine Schatten und deine kalten Füße. Wir haben hier schon mehr als genug Licht gesammelt.\\pDas Festland ist groß, und unser Plan ist es auch. HELIO wartet schon. Los, Leute, zurück zum Schiff!"),
        ('EiraHere', "I heard the battle all the way down at the MIRROR LAKE! You've really chased them away, all on your own.\\pNow let's get rid of this thing. One, two…", "Den Kampf habe ich bis hinunter zum SPIEGELSEE gehört! Du hast sie wirklich verjagt, ganz allein.\\pUnd jetzt weg mit diesem Ding. Eins, zwei…"),
        ('MachineOff', "Click! The mirrors of the SUN CATCHER fold up. The humming stops.\\pBehind you, the ice before the great gate breaks and falls into the snow!", "Klack! Die Spiegel des SONNENFÄNGERS klappen ein. Das Brummen verstummt.\\pHinter dir bricht das Eis vor dem großen Tor und fällt in den Schnee!"),
        ('EiraHall', "The ICE HALL is open. But listen… GLALIE is still raging. The machine is off, but its anger isn't.\\pOnly the trial can calm it down now. Let me warm up your team.", "Die EISHALLE ist offen. Aber hör mal… FIRNONTOR tobt noch immer. Die Maschine ist aus, seine Wut aber nicht.\\pJetzt kann es nur noch die Prüfung beruhigen. Lass mich dein Team aufwärmen."),
        ('EiraGoes', "I'll wait for you inside.", "Ich warte drinnen auf dich."),
        ('Machine', "Mirrors, cables and a great glass eye that looks into the sun. It hums. The snow around it is as hard as stone.", "Spiegel, Kabel und ein großes Glasauge, das in die Sonne schaut. Es brummt. Der Schnee ringsum ist hart wie Stein."),
        ('MachineRests', "The SUN CATCHER is off. A family of SNORUNT has hung its washing on the mirrors.", "Der SONNENFÄNGER ist aus. Eine SCHNEPPKE-Familie hat ihre Wäsche an die Spiegel gehängt."),
        ('Gate', "A gate of blue ice, older than any village. A face is carved into it: GLALIE.", "Ein Tor aus blauem Eis, älter als jedes Dorf. Ein Gesicht ist hineingemeißelt: FIRNONTOR."),
        ('Grunt1Intro', "Stop! No shadows beyond this point! You're bringing your own, I can see it exactly!", "Halt! Ab hier sind Schatten verboten! Du hast einen dabei, das sehe ich genau!"),
        ('Grunt1Defeat', "I've been overshadowed!", "Ich wurde in den Schatten gestellt!"),
        ('Grunt1After', "White coats in the snow. Great idea. I've already lost two colleagues, we just can't find them!", "Weiße Mäntel im Schnee. Tolle Idee. Zwei Kollegen sind schon weg, wir finden sie einfach nicht mehr!"),
        ('Grunt2Intro', "Do you know how many lamps I had to carry up here? Somebody is going to pay for that. You!", "Weißt du, wie viele Lampen ich hier heraufschleppen musste? Dafür muss jetzt jemand büßen. Du!"),
        ('Grunt2Defeat', "My fuse has blown!", "Mir ist die Sicherung durchgebrannt!"),
        ('Grunt2After', "The brochure said “a bright future”. It didn't say anything about minus twenty degrees.", "In der Broschüre stand “eine strahlende Zukunft”. Von minus zwanzig Grad stand da nichts."),
        ('Astronomer', "Welcome to the highest seat in the whole isle! I study the northern lights.\\pSome say they're the dreams of the POKéMON that sleep under the snow. I say they're particles from the sun. My grandma's version is prettier.", "Willkommen auf dem höchsten Sitzplatz der Insel! Ich erforsche das Nordlicht.\\pManche sagen, es sind die Träume der POKéMON, die unter dem Schnee schlafen. Ich sage, es sind Teilchen von der Sonne. Die Version von meiner Oma ist schöner."),
        ('AstronomerDay', "By day there's nothing to see, of course. Come back in the evening or at night, when it's dark!", "Am Tag sieht man natürlich nichts. Komm am Abend oder in der Nacht wieder, wenn es dunkel ist!"),
        ('AstronomerNight', "You've come at exactly the right time. Look up. And be quiet…", "Du kommst genau im richtigen Moment. Schau nach oben. Und sei ganz leise…"),
        ('Aurora', "Green ribbons of light drift across the sky. Then violet ones, then pink.\\pAll your POKéMON have come out to watch. Nobody says a word.", "Grüne Bänder aus Licht ziehen über den Himmel. Dann violette, dann rosafarbene.\\pAlle deine POKéMON sind herausgekommen und schauen zu. Niemand sagt ein Wort."),
        ('AstronomerDone', "…Every time, I forget to take notes.\\pThis stone fell into the snow on a night like this. It still glows a little. Take it, as a memory!", "…Jedes Mal vergesse ich, mir etwas aufzuschreiben.\\pDieser Stein ist in so einer Nacht in den Schnee gefallen. Er leuchtet noch ein wenig. Nimm ihn, zur Erinnerung!"),
        ('AstronomerAfter', "EINAR, the GYM LEADER of FIRNHEIM, comes up here almost every night. He says the lights tell him how to battle.", "EINAR, der ARENALEITER von FIRNHEIM, kommt fast jede Nacht hier herauf. Er sagt, das Licht verrät ihm, wie man kämpft."),
        ('Photographer', "One more picture… My finger is frozen to the shutter button. Click. Click. Click. I can't stop!", "Nur noch ein Bild… Mein Finger ist am Auslöser festgefroren. Klick. Klick. Klick. Ich kann nicht aufhören!"),
        ('PhotographerSoup', "Is that soup? Hold the bowl against my finger, please!\\p…It's loose! And now give it to me. Sluuurp!", "Ist das Suppe? Halt die Schüssel mal an meinen Finger, bitte!\\p…Er ist los! Und jetzt her damit. Schlüüürf!"),
        ('PhotographerAfter', "4218 pictures of the same mountain. One of them has to be good!", "4218 Bilder vom selben Berg. Eins davon muss ja gut sein!"),
        ('Spheal', "SPHEAL: Spheal?\\pA SPHEAL with a red ribbon around its belly. That's the runaway from FIRNHEIM!", "SEEMOPS: Mops?\\pEin SEEMOPS mit einer roten Schleife um den Bauch. Das ist der Ausreißer aus FIRNHEIM!"),
        ('SphealAway', "It takes a run-up and rolls down the stairs, all the way to the SNOWFIELD!", "Es nimmt Anlauf und rollt die Treppe hinunter, bis aufs SCHNEEFELD!"),
        ('Bell4', *BELL("The wind has carried it all the way up here.", "Der Wind hat es bis hier oben getragen.")),
        ('Cryogonal', "CRYOGONAL: Kriii…\\pIt hangs in the air like a frozen star and mirrors your face six times.", "FRIGOMETRI: Kriii…\\pEs schwebt in der Luft wie ein gefrorener Stern und spiegelt dein Gesicht sechsmal."),
        ('SignSummit', "FROSTHORN SUMMIT\\pNORTH: ICE HALL, home of the totem\\pPlease be quiet. The mountain is listening.", "GIPFEL DES FROSTHORNS\\pNORDEN: EISHALLE, Heimat des Totems\\pBitte leise sein. Der Berg hört zu."),
        ('RunarIntro', "I punch ice. Ice punches back. That's how I've become strong!", "Ich schlage Eis. Eis schlägt zurück. So bin ich stark geworden!"),
        ('RunarDefeat', "Cracked!", "Geknackt!"),
        ('RunarAfter', "Those people in white have brought a machine. I punched it. My hand still hurts.", "Diese Leute in Weiß haben eine Maschine mitgebracht. Ich habe draufgehauen. Meine Hand tut immer noch weh."),
        ('AlmaIntro', "I saw you coming. In the ice. Three days ago. You were wearing the same hat.", "Ich habe dich kommen sehen. Im Eis. Vor drei Tagen. Du hattest dieselbe Mütze auf."),
        ('AlmaDefeat', "I saw that coming, too. I just didn't want to believe it.", "Auch das habe ich kommen sehen. Ich wollte es nur nicht glauben."),
        ('AlmaAfter', "The mountain dreams of four fires. HARE, BEAR, WHALE, STAR. I don't know what it means. Maybe you will.", "Der Berg träumt von vier Feuern. HASE, BÄR, WAL, STERN. Ich weiß nicht, was das heißt. Du vielleicht bald."),
    ])


GRUNTS = (6, 7)                                                 # which TRAINER_ISLE_LICHT_n stand at the machine


# ------------------------------------------------------------------ the HUT

def hut(R):
    e, j = 'LOCALID_HUT_EIRA', 'LOCALID_HUT_JOST'
    write_map(HUT, 'LAYOUT_TM_FROST_CHALET1', [warp(4, 7, SLOPE, 2)], [
        obj('EIRA', 4, 3, 'FACE_DOWN', '@Eira', 'FLAG_TEMP_HIDE_EIRA', e), obj('HIKER', 2, 5, 'FACE_RIGHT', '@Jost', local=j),
        obj('COOK', 5, 2, 'FACE_LEFT', '@Cook'), R.mon('MACHOP', 1, 4, 'FACE_UP', '@Machop')],
              [sign(1, 2, '@Fire', 0), sign(2, 2, '@Fire', 0), sign(6, 4, '@Table', 0), sign(6, 5, '@Table', 0)], section='MAPSEC_FROSTHORN', music=HOME_MUSIC)
    write_scripts(HUT, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	.byte 0

@ EIRA waits here until the machine is off; after the trial she lives in the village
@@_OnTransition:
	setrespawn HEAL_LOCATION_FROST_HUT
	call_if_ge VAR_FROST_STORY, 3, @@_EventScript_EiraAway
	end

@@_EventScript_EiraAway::
	setflag FLAG_TEMP_HIDE_EIRA
	return

@@_EventScript_Eira::
	lock
	faceplayer
	goto_if_ge VAR_FROST_STORY, 2, @@_EventScript_EiraWaits
	goto_if_set FLAG_FROST_MET_EIRA, @@_EventScript_EiraAsks
''' + say('EIRA', 'EiraHello', 'EiraTotem', 'EiraWhy') + r'''	setflag FLAG_FROST_MET_EIRA
@@_EventScript_EiraAsks::
	setspeaker SP_NAME_EIRA
	msgbox @@_Text_EiraAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_EiraNo
''' + HEAL_HERE + say('EIRA', 'EiraBegin') + r'''	closemessage
	trainerbattle_no_intro TRAINER_ISLE_EIRA, @@_Text_EiraDefeat
	lock
	setvar VAR_FROST_STORY, 2
''' + say('EIRA', 'EiraPassed') + HEAL_HERE + say('JOST', 'JostLight') + say('EIRA', 'EiraSummit') + r'''	release
	end

@@_EventScript_EiraNo::
''' + say('EIRA', 'EiraNo') + r'''	release
	end

@@_EventScript_EiraWaits::
''' + say('EIRA', 'EiraWaits') + HEAL_HERE + r'''	release
	end
''' + quest('Jost', 4, missing('FLAG_FROST_POLE_1', 'FLAG_FROST_POLE_2', 'FLAG_FROST_POLE_3'), 'FOCUS_BAND') +
                  quest('Soup', 5, missing('FLAG_FROST_SOUP_1', 'FLAG_FROST_SOUP_2', 'FLAG_FROST_SOUP_3'), 'DAMP_ROCK') + r'''
@ the cook also has the nose of the snowman (quest 2)
@@_EventScript_Cook::
	goto_if_unset FLAG_FROST_Q2_OPEN, @@_EventScript_Soup
	goto_if_set FLAG_FROST_SNOWMAN_1, @@_EventScript_Soup
	lock
	faceplayer
	msgbox @@_Text_Carrot, MSGBOX_DEFAULT
''' + FOUND % 'GotCarrot' + r'''	waitbuttonpress
	setflag FLAG_FROST_SNOWMAN_1
	release
	end
''' + R.cry('Machop', 'MACHOP') + R.read('Fire', 'Table') + movements(), [
        ('EiraHello', "Quick, close the door! …Oh, you're so small, and you've come all the way up here? Respect.\\pI'm EIRA. JOST has told me about you and the lighthouse.", "Schnell, Tür zu! …Oh, du bist ganz allein bis hier heraufgekommen? Respekt.\\pIch bin EIRA. JOST hat mir von dir und dem Leuchtturm erzählt."),
        ('EiraTotem', "You've already passed SILVAN's trial in the BLOSSOM WOODS, haven't you? He and I, we do the same work. He keeps the totem of the GRASS, and I keep the totem of the ICE.\\pSILVAN always says there's only one totem on the isle. He's still offended that mine is bigger.",
         "Du hast SILVANs Prüfung im BLÜTENWALD bestanden, stimmt es? Er und ich, wir haben denselben Beruf. Er hütet das Totem der PFLANZEN, ich hüte das Totem des EISES.\\pSILVAN erzählt gern, auf der Insel gäbe es nur ein einziges Totem. Er ist immer noch beleidigt, weil meins größer ist."),
        ('EiraWhy', "My totem is GLALIE. It lives in the ICE HALL below the summit, and normally it's as calm as a glacier. But for a week now, it has been raging. Storm, drift ice, and the way to FIRNHEIM is blocked!\\pSomething up there is hurting it. I want to take a look, but not with somebody who falls over in the first gust of wind.",
         "Mein Totem ist FIRNONTOR. Es lebt in der EISHALLE unter dem Gipfel, und normalerweise ist es ruhig wie ein Gletscher. Aber seit einer Woche tobt es. Sturm, Treibeis, und der Weg nach FIRNHEIM ist versperrt!\\pIrgendetwas da oben quält es. Ich will nachsehen, aber nicht mit jemandem, der beim ersten Windstoß umfällt."),
        ('EiraAsk', "So show me how you stand in the storm! A battle against my ICE POKéMON. Are you ready?", "Also zeig mir, wie du im Sturm stehst! Ein Kampf gegen meine EIS-POKéMON. Bist du bereit?"),
        ('EiraNo', "Warm up first. The soup is good. The fire is, too.", "Wärm dich erst mal auf. Die Suppe ist gut. Das Feuer auch."),
        ('EiraBegin', "Then hold on to your hat!", "Dann halt deine Mütze fest!"),
        ('EiraDefeat', "You didn't even sway!", "Du hast nicht mal gewackelt!"),
        ('EiraPassed', "That's settled, then. You don't fall over. Not even when I push.\\pCome here, by the fire, all of you.", "Damit ist das geklärt. Du fällst nicht um. Nicht mal, wenn ich schubse.\\pKommt her, ans Feuer, ihr alle."),
        ('JostLight', "EIRA, one more thing. I've seen lights on the summit. Not northern lights. Lamps! And people in white coats.", "EIRA, noch etwas. Ich habe Lichter auf dem Gipfel gesehen. Kein Nordlicht. Lampen! Und Leute in weißen Mänteln."),
        ('EiraSummit', "White coats? Then you know them better than I do, {PLAYER}.\\pGo up to the summit, across the SNOWFIELD and up the stairs in the north. I'll gather my gear and follow you!", "Weiße Mäntel? Dann kennst du sie besser als ich, {PLAYER}.\\pGeh zum Gipfel, über das SCHNEEFELD und im Norden die Treppe hinauf. Ich packe meine Ausrüstung und komme nach!"),
        ('EiraWaits', "Across the SNOWFIELD and up the stairs in the north, that's how you get to the summit.\\pI'm still looking for my second glove. Warm up in the meantime!", "Über das SCHNEEFELD und im Norden die Treppe hinauf, so kommst du zum Gipfel.\\pIch suche noch meinen zweiten Handschuh. Wärm dich solange auf!"),
        ('Jost', "I've got a problem. Whoever gets caught in a storm up here follows the little flags. But the storm has torn them to shreds!\\pThree poles need new ones: two on the SNOWFIELD and one on the SUMMIT. Would you do that for me?", "Ich habe ein Problem. Wer hier oben in den Sturm gerät, folgt den kleinen Fahnen. Aber der Sturm hat sie völlig zerfetzt!\\pDrei Stangen brauchen neue: zwei auf dem SCHNEEFELD und eine auf dem GIPFEL. Übernimmst du das für mich?"),
        ('JostThanks', "Great! Here are the flags. Just tie them on, double knot. Your mum will be proud of you.", "Klasse! Hier sind die Fahnen. Einfach anbinden, mit doppeltem Knoten. Deine Mama wird stolz auf dich sein."),
        ('JostNo', "No problem. But look where you're going!", "Kein Problem. Aber pass auf, wo du hintrittst!"),
        ('JostWaits', "Poles that still need a flag: {STR_VAR_1}.\\pTwo are on the SNOWFIELD, one is on the SUMMIT.", "Stangen, denen noch eine Fahne fehlt: {STR_VAR_1}.\\pZwei stehen auf dem SCHNEEFELD, eine auf dem GIPFEL."),
        ('JostDone', "All three? I can see the red of the first one from my window! You've just saved somebody's life, we only don't know whose yet.\\pThat's why you get this, the band of the mountain rescue.", "Alle drei? Das Rot der ersten sehe ich sogar von meinem Fenster aus! Du hast gerade jemandem das Leben gerettet, wir wissen nur noch nicht, wem.\\pDafür bekommst du das hier, das Band der Bergwacht."),
        ('JostAfter', "A POKéMON with the FOCUS BAND sometimes holds on when everybody else would fall. Just like us.", "Ein POKéMON mit dem FOKUS-BAND hält manchmal durch, wo alle anderen umfallen. Genau wie wir."),
        ('Soup', "Soup! Hot soup! And nobody is here to eat it, because they're all out there freezing.\\pA runner on the SLOPE, a fisherman at the MIRROR LAKE and a photographer on the SUMMIT. Would you take a bowl to each of them?", "Suppe! Heiße Suppe! Und keiner ist da, der sie isst, weil alle da draußen frieren.\\pEine Läuferin am HANG, ein Angler am SPIEGELSEE und jemand mit Kamera auf dem GIPFEL. Bringst du allen eine Schüssel?"),
        ('SoupThanks', "Three bowls, well wrapped. Don't spill anything! And don't you dare to nibble at it.", "Drei Schüsseln, gut eingewickelt. Nichts verschütten! Und wehe, du naschst davon."),
        ('SoupNo', "Then at least have a bowl yourself. …What do you mean, you're not hungry?!", "Dann iss wenigstens selbst einen Teller. …Was heißt hier, du hast keinen Hunger?!"),
        ('SoupWaits', "Bowls that still have to be delivered: {STR_VAR_1}. Hurry, before it turns into ice cream!", "Schüsseln, die noch fehlen: {STR_VAR_1}. Beeil dich, bevor Eiscreme daraus wird!"),
        ('SoupDone', "All empty, and licked clean! That's the nicest compliment for a cook.\\pThis stone has always been lying in my soup pot. I think you need it more than my soup does.", "Alles leer, und sogar ausgeleckt! Das ist das schönste Lob, wenn man kocht.\\pDieser Stein lag schon immer in meinem Suppentopf. Ich glaube, du brauchst ihn dringender als meine Suppe."),
        ('SoupAfter', "The secret of my soup? Three onions, two carrots and one story for every bowl.", "Das Geheimnis meiner Suppe? Drei Zwiebeln, zwei Karotten und zu jedem Teller eine Geschichte."),
        ('Carrot', "A carrot? For a snowman? Listen, carrots are for SOUP!\\p…He has no nose at all? Oh. Well, that's different, of course. Here.", "Eine Karotte? Für einen Schneemann? Hör mal, Karotten gehören in die SUPPE!\\p…Er hat gar keine Nase? Oh. Na, das ist natürlich etwas anderes. Hier."),
        ('GotCarrot', "{PLAYER} received the longest CARROT of the HUT!", "{PLAYER} erhält die längste KAROTTE der HÜTTE!"),
        ('Machop', "MACHOP: Ma-chop!\\pIt's drying its feet at the fire, one toe at a time.", "MACHOLLO: Ma-chollo!\\pEs trocknet seine Füße am Feuer, einen Zeh nach dem anderen."),
        ('Fire', "The fire crackles. It smells of resin and onion soup.", "Das Feuer knistert. Es riecht nach Harz und Zwiebelsuppe."),
        ('Table', "A map of the mountain. Somebody has drawn a big red question mark on the summit.", "Eine Karte vom Berg. Auf den Gipfel hat jemand ein großes rotes Fragezeichen gemalt."),
    ])


# ------------------------------------------------------------------ the ICE HALL: the second totem trial

#            name, index of the bowl in frost_halls.json; in the right order
BOWLS = (('Hare', 3), ('Bear', 0), ('Whale', 2), ('Star', 1))


def cells(i, lit):
    return ''.join('\tsetmetatile %d, %d, 0x%X, TRUE\n' % (x, y, b if lit else a) for x, y, a, b in HALLS['hall']['cells']['bowl%d' % i])


HALLS = {}


def load():
    d = json.load(open('dev_scripts/tourmaline/island/frost_halls.json'))
    HALLS.update(d)


def hall(R):
    e, t = 'LOCALID_HALL_EIRA', 'LOCALID_HALL_TOTEM'
    guards = dict(Whale=('CUBCHOO', 'FLAG_FROST_GUARD_1'), Star=('CRYOGONAL', 'FLAG_FROST_GUARD_2'))
    lamps = [HALLS['hall']['lamps'][b] for _, b in BOWLS]
    write_map(HALL, 'LAYOUT_TM_FROST_HALL', [warp(14, 29, PEAK, 0), warp(15, 29, PEAK, 1)], [
        obj('EIRA', 13, 26, 'FACE_DOWN', '@Eira', 'FLAG_TEMP_HIDE_EIRA', e), R.mon('GLALIE', 14, 5, 'FACE_DOWN', '0x0', flag='FLAG_TEMP_HIDE_FROST_TOTEM', local=t),
        R.mon('SNORUNT', 3, 25, 'LOOK_AROUND', '@Snorunt'), R.mon('SNORUNT', 26, 25, 'LOOK_AROUND', '@Snorunt'),
        ball(2, 5, 'ITEM_MAX_ETHER', 'FLAG_ITEM_FROST_14'), ball(27, 5, 'ITEM_TWISTED_SPOON', 'FLAG_ITEM_FROST_15')],
              [sign(x, y, '@' + n, 0) for (n, _), (x, y) in zip(BOWLS, lamps)] + [sign(x, 6, '@Altar', 0) for x in range(12, 18)],
              coords=[dict(type='trigger', x=x, y=25, elevation=3, var='VAR_FROST_STORY', var_value='3', script='@Explain') for x in (14, 15)],
              section='MAPSEC_FROSTHORN_SNOW', music='MUS_TM_FROST_CAVE')
    code = r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, @@_OnLoad
	.byte 0

@@_OnTransition:
	setflag FLAG_TEMP_HIDE_FROST_TOTEM
	setrespawn HEAL_LOCATION_FROST_HALL
	call_if_le VAR_FROST_STORY, 4, @@_EventScript_NewTry
	call_if_ge VAR_FROST_STORY, 6, @@_EventScript_Over
	end

@ whoever leaves the hall before all four fires burn starts again
@@_EventScript_NewTry::
	setvar VAR_FROST_FLAMES, 0
	return

@@_EventScript_Over::
	setrespawn HEAL_LOCATION_FIRNHEIM
	setflag FLAG_TEMP_HIDE_EIRA
	return

@@_OnLoad:
	call @@_EventScript_DrawFires
	end

@@_EventScript_DrawFires::
'''
    for i, (n, b) in enumerate(BOWLS):
        code += '	call_if_ge VAR_FROST_FLAMES, %d, @@_EventScript_%sLit\n' % (i + 1, n)
    code += '	return\n'
    for n, b in BOWLS:
        code += '\n@@_EventScript_%sLit::\n%s\treturn\n' % (n, cells(b, True))
    code += '\n@@_EventScript_AllOut::\n' + ''.join(cells(b, False) for _, b in BOWLS) + '\treturn\n'
    for i, (n, b) in enumerate(BOWLS):
        g = guards.get(n)
        code += '''
@@_EventScript_%(n)s::
	lockall
	msgbox @@_Text_%(n)s, MSGBOX_DEFAULT
	goto_if_le VAR_FROST_STORY, 3, @@_EventScript_BowlNotYet
	goto_if_ge VAR_FROST_FLAMES, %(next)d, @@_EventScript_BowlBurns
%(g)s	msgbox @@_Text_BowlAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_HallRelease
	closemessage
	playse SE_M_FLAMETHROWER
	goto_if_ne VAR_FROST_FLAMES, %(i)d, @@_EventScript_WrongFire
	call @@_EventScript_%(n)sLit
	goto @@_EventScript_RightFire
	end
''' % dict(n=n, i=i, next=i + 1, g='' if not g else '	call_if_unset %s, @@_EventScript_Guard%s\n' % (g[1], n))
        if g:
            code += '''
@@_EventScript_Guard%(n)s::
	closemessage
	playmoncry SPECIES_%(s)s, CRY_MODE_ENCOUNTER
	msgbox @@_Text_Guard%(n)s, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_%(s)s, 22
	dowildbattle
	setflag %(f)s
	return
''' % dict(n=n, s=g[0], f=g[1])
    code += r'''
@@_EventScript_BowlNotYet::
	msgbox @@_Text_BowlNotYet, MSGBOX_DEFAULT
@@_EventScript_HallRelease::
	releaseall
	end

@@_EventScript_BowlBurns::
	msgbox @@_Text_BowlBurns, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_RightFire::
	addvar VAR_FROST_FLAMES, 1
	special DrawWholeMapView
	delay 30
	goto_if_eq VAR_FROST_FLAMES, 4, @@_EventScript_AllBurn
	playse SE_SUCCESS
	msgbox @@_Text_RightFire, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_AllBurn::
	setvar VAR_FROST_STORY, 5
	playfanfare MUS_OBTAIN_TMHM
	message @@_Text_AllBurn
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	releaseall
	end

@ the wrong fire: a gust of wind blows out everything, and a SNORUNT laughs at it
@@_EventScript_WrongFire::
	delay 30
	playse SE_M_GUST2
	setvar VAR_FROST_FLAMES, 0
	call @@_EventScript_AllOut
	special DrawWholeMapView
	delay 30
	playmoncry SPECIES_SNORUNT, CRY_MODE_ENCOUNTER
	msgbox @@_Text_WrongFire, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_SNORUNT, 21
	dowildbattle
	releaseall
	end

@@_EventScript_Explain::
	lockall
''' + move(ME, 'walk_in_place_faster_down') + move(e, RIGHT) + WAIT + say('EIRA', 'Welcome', 'Task', 'Rhyme', 'Advice') + r'''	setvar VAR_FROST_STORY, 4
	setrespawn HEAL_LOCATION_FROST_HALL
''' + HEAL_HERE + r'''	releaseall
	end

@@_EventScript_Eira::
	lock
	faceplayer
	goto_if_eq VAR_FROST_STORY, 3, @@_EventScript_EiraExplains
	goto_if_ge VAR_FROST_STORY, 5, @@_EventScript_EiraReady
	setspeaker SP_NAME_EIRA
	msgbox @@_Text_AskRhyme, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_EiraHeals
''' + say('EIRA', 'Rhyme') + r'''@@_EventScript_EiraHeals::
''' + say('EIRA', 'Warm') + HEAL_HERE + r'''	release
	end

@@_EventScript_EiraExplains::
''' + say('EIRA', 'Welcome', 'Task', 'Rhyme', 'Advice') + r'''	setvar VAR_FROST_STORY, 4
''' + HEAL_HERE + r'''	release
	end

@@_EventScript_EiraReady::
''' + say('EIRA', 'Ready') + HEAL_HERE + r'''	release
	end

@ ---------------------------------------------------------------- the totem

@@_EventScript_Altar::
	lockall
	goto_if_ge VAR_FROST_STORY, 6, @@_EventScript_AltarAfter
	goto_if_eq VAR_FROST_STORY, 5, @@_EventScript_Call
	msgbox @@_Text_Altar, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_AltarAfter::
	msgbox @@_Text_AltarAfter, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_Call::
	msgbox @@_Text_CallAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_HallRelease
	closemessage
	fadeoutbgm 1
	delay 20
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 4
	playse SE_M_EARTHQUAKE
	special ShakeCamera
	waitstate
	msgbox @@_Text_Rumbling, MSGBOX_DEFAULT
	closemessage
	playse SE_ICE_BREAK
	fadescreen FADE_TO_WHITE
	clearflag FLAG_TEMP_HIDE_FROST_TOTEM
	addobject LOCALID_HALL_TOTEM
	delay 20
	playse SE_M_ICY_WIND
	fadescreen FADE_FROM_WHITE
''' + move(t, LEFT, UP, RIGHT, DOWN, LEFT, UP, RIGHT, DOWN, 'jump_in_place_down') + WAIT + r'''	playmoncry SPECIES_GLALIE, CRY_MODE_ENCOUNTER
	message @@_Text_TotemAppears
	waitmessage
	waitmoncry
	waitbuttonpress
	closemessage
	setvar VAR_0x8004, TOTEM_GLALIE
	special Tourmaline_StartTotemBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishTotem
	goto_if_eq VAR_RESULT, FALSE, @@_EventScript_TotemLost
	lockall
	setvar VAR_FROST_STORY, 6
	setrespawn HEAL_LOCATION_FIRNHEIM
	playmoncry SPECIES_GLALIE, CRY_MODE_NORMAL
	msgbox @@_Text_TotemBeaten, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_HALL_TOTEM
	setflag FLAG_TEMP_HIDE_FROST_TOTEM
	getplayerxy VAR_0x8006, VAR_0x8007
	addvar VAR_0x8007, 1
	setobjectxy LOCALID_HALL_EIRA, VAR_0x8006, VAR_0x8007
	delay 30
	fadescreen FADE_FROM_WHITE
	fadeinbgm 1
''' + move(ME, DOWN) + move(e, UP) + WAIT + say('EIRA', 'Quiet', 'Stone') + r'''	closemessage
	giveitem ITEM_GLALITITE
	closemessage
''' + say('EIRA', 'StoneInfo', 'Village') + HEAL_HERE + say('EIRA', 'Goodbye') + r'''	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject LOCALID_HALL_EIRA
	setflag FLAG_TEMP_HIDE_EIRA
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

@@_EventScript_TotemLost::
	lockall
	msgbox @@_Text_TotemLost, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_HALL_TOTEM
	setflag FLAG_TEMP_HIDE_FROST_TOTEM
	fadescreen FADE_FROM_WHITE
	fadeinbgm 1
	releaseall
	end
''' + R.cry('Snorunt', 'SNORUNT') + movements()
    write_scripts(HALL, code, [
        ('Welcome', "There you are. Watch your step, the floor is as smooth as a mirror.\\pThis is the ICE HALL. GLALIE sleeps in the ice behind the altar. Well, it used to sleep.", "Da bist du ja. Pass auf, der Boden ist glatt wie ein Spiegel.\\pDas ist die EISHALLE. Hinter dem Altar schläft FIRNONTOR im Eis. Also, früher hat es geschlafen."),
        ('Task', "The TRIAL OF THE ICE goes like this: four bowls stand in the hall, each with a picture. Light a fire in all four, in the right order. Then the cold loses its temper, and GLALIE comes out.\\pIf you light the wrong one, the wind blows out all of them. And the SNORUNT think that's very funny.",
         "Die EIS-PRÜFUNG geht so: In der Halle stehen vier Schalen, jede mit einem Bild. Entzünde in allen vieren ein Feuer, in der richtigen Reihenfolge. Dann verliert die Kälte die Geduld, und FIRNONTOR kommt heraus.\\pErwischst du die falsche, bläst der Wind alle wieder aus. Und die SCHNEPPKE finden das sehr lustig."),
        ('Rhyme', "The order is in the old rhyme:\\p“The HARE is up before the day,\\pthe BEAR then wakes and wants to play.\\pThe WHALE sings when the light sinks low,\\pthe STAR comes last and starts to glow.”",
         "Die Reihenfolge steckt im alten Reim:\\p“Der HASE hoppelt vor dem Tag,\\pder BÄR steht auf, wenn er es mag.\\pDer WAL singt, wenn das Licht verweht,\\pbis hell der STERN am Himmel steht.”"),
        ('Advice', "On the ice you slide until something stops you. The heaps of snow will help you.\\pIf you get cold, come back to me. Good luck, {PLAYER}!", "Auf dem Eis rutschst du, bis dich etwas aufhält. Die Schneehaufen helfen dir dabei.\\pWenn dir kalt wird, komm zu mir zurück. Viel Glück, {PLAYER}!"),
        ('AskRhyme', "Shall I say the rhyme again?", "Soll ich den Reim noch einmal aufsagen?"),
        ('Warm', "Come here, warm your hands. And your POKéMON, too.", "Komm her, wärm dir die Hände. Und deine POKéMON auch."),
        ('Ready', "All four fires are burning! Do you hear the ice singing? Step up to the altar in the north. And trust your team!", "Alle vier Feuer brennen! Hörst du, wie das Eis singt? Tritt an den Altar im Norden. Und vertrau deinem Team!"),
        ('Hare', "A stone bowl. A HARE is carved into it. It seems to be in a hurry.", "Eine Schale aus Stein. Ein HASE ist hineingemeißelt. Er hat es wohl eilig."),
        ('Bear', "A stone bowl. A BEAR is carved into it. It's yawning.", "Eine Schale aus Stein. Ein BÄR ist hineingemeißelt. Er gähnt."),
        ('Whale', "A stone bowl. A WHALE is carved into it. Little notes rise above its head.", "Eine Schale aus Stein. Ein WAL ist hineingemeißelt. Über seinem Kopf steigen kleine Noten auf."),
        ('Star', "A stone bowl. A STAR is carved into it. It has exactly six points.", "Eine Schale aus Stein. Ein STERN ist hineingemeißelt. Er hat genau sechs Zacken."),
        ('BowlNotYet', "The wood in it is frozen. Better talk to EIRA first.", "Das Holz darin ist gefroren. Sprich lieber erst mit EIRA."),
        ('BowlAsk', "Light the fire?", "Das Feuer entzünden?"),
        ('BowlBurns', "The fire burns brightly. You warm your fingers.", "Das Feuer brennt hell. Du wärmst dir die Finger."),
        ('RightFire', "The flames turn blue and stand perfectly still. That was right!", "Die Flammen werden blau und stehen ganz still. Das war richtig!"),
        ('AllBurn', "All four fires are burning! The whole hall glows, and something is stirring behind the ALTAR…", "Alle vier Feuer brennen! Die ganze Halle leuchtet, und hinter dem ALTAR regt sich etwas…"),
        ('WrongFire', "Whoosh! A gust of wind blows out all the fires!\\pSNORUNT: Snoo-hoo-hoo! It laughs at you!", "Wusch! Ein Windstoß bläst alle Feuer aus!\\pSCHNEPPKE: Schnepp-hi-hi! Es lacht dich aus!"),
        ('GuardWhale', "A CUBCHOO has fallen asleep behind the bowl. It wakes up, sneezes and gets terribly angry!", "Hinter der Schale ist ein PETZNIEF eingeschlafen. Es wacht auf, niest und wird furchtbar wütend!"),
        ('GuardStar', "The star on the bowl moves! It wasn't a picture, it was a CRYOGONAL!", "Der Stern auf der Schale bewegt sich! Davor hing gar kein Bild, sondern ein FRIGOMETRI!"),
        ('Altar', "An altar of clear ice. Behind it, deep in the wall, two blue eyes are glowing.\\pThey are not looking at you. Not yet.", "Ein Altar aus klarem Eis. Dahinter, tief in der Wand, glühen zwei blaue Augen.\\pSie schauen dich nicht an. Noch nicht."),
        ('AltarAfter', "An altar of clear ice. Behind it, GLALIE sleeps, as calm as a glacier. It's snoring a little.", "Ein Altar aus klarem Eis. Dahinter schläft FIRNONTOR, ruhig wie ein Gletscher. Es schnarcht ein bisschen."),
        ('CallAsk', "The two blue eyes in the ice are looking at you now.\\pDo you want to call the TOTEM?", "Jetzt schauen dich die beiden blauen Augen im Eis an.\\pWillst du das TOTEM rufen?"),
        ('Rumbling', "The mountain groans. A crack runs through the ice wall, from the floor to the ceiling…", "Der Berg stöhnt. Ein Riss läuft durch die Eiswand, vom Boden bis zur Decke…"),
        ('TotemAppears', "The TOTEM POKéMON breaks out of the ice: GLALIE, the heart of the FROSTHORN!", "Das TOTEM-POKéMON bricht aus dem Eis: FIRNONTOR, das Herz des FROSTHORNS!"),
        ('TotemBeaten', "GLALIE closes its eyes. The anger melts away from its face, drop by drop.\\pOutside, the storm falls silent.", "FIRNONTOR schließt die Augen. Die Wut schmilzt ihm Tropfen für Tropfen vom Gesicht.\\pDraußen verstummt der Sturm."),
        ('TotemLost', "GLALIE blows once, and you slide back to the altar. It waits until your team has recovered, then it disappears into the ice.", "FIRNONTOR pustet einmal, und du rutschst zurück vor den Altar. Es wartet, bis dein Team sich erholt hat, dann verschwindet es im Eis."),
        ('Quiet', "Listen… Nothing. Do you hear how beautiful that is? Nothing at all!\\pThe FROSTHORN is asleep. You've done it, {PLAYER}!", "Hör mal… Nichts. Hörst du, wie schön das ist? Überhaupt nichts!\\pDas FROSTHORN schläft. Du hast es geschafft, {PLAYER}!"),
        ('Stone', "And look what lies on the altar. GLALIE has never left anything like that for anybody!", "Und schau, was auf dem Altar liegt. So etwas hat FIRNONTOR noch nie für jemanden dagelassen!"),
        ('StoneInfo', "GLALITITE! With it, a GLALIE can open its mouth so wide that the air itself freezes. You've just seen it up close.", "Ein FIRNONTORNIT! Damit reißt ein FIRNONTOR sein Maul so weit auf, dass sogar die Luft gefriert. Du hast es ja gerade aus der Nähe gesehen."),
        ('Village', "The AVALUGG on the SNOWFIELD will have woken up now. So the way to FIRNHEIM is open again!\\pThere's a GYM in the village. Its leader is my brother EINAR. He's nice, but electrifying.", "Das ARKTILAS auf dem SCHNEEFELD ist jetzt bestimmt aufgewacht. Der Weg nach FIRNHEIM ist also wieder frei!\\pIm Dorf gibt es eine ARENA. Sie gehört meinem Bruder EINAR. Er ist nett, aber man bekommt leicht einen Schlag."),
        ('Goodbye', "I'll go ahead and tell everybody. And then I'm going straight into the bathhouse!", "Ich gehe schon vor und erzähle es allen. Und danach geht es direkt ins Badehaus!"),
        ('Snorunt', "SNORUNT: Snoo-hoo!\\pIt breathes on your shoe. Now your shoe is frozen to the floor.", "SCHNEPPKE: Schnepp-hi!\\pEs haucht deinen Schuh an. Jetzt ist dein Schuh am Boden festgefroren."),
    ])


# ------------------------------------------------------------------ FIRNHEIM

def town(R, on):
    L = 'LOCALID_FIRNHEIM_LINNEA'
    D = fw.DOORS
    ax, ay = fw.ARENA_DOOR[0]
    x0, y0 = fw.MAPS[TOWN][:2]
    R.outdoor(TOWN, [
        obj('LINNEA', ax + 1, ay + 5, 'FACE_UP', '@Linnea', 'FLAG_TEMP_HIDE_FROST_RIVALS', L),
        obj('EXPERT_M', *at(73, 65), 'FACE_LEFT', '@Elder'), obj('LITTLE_BOY', 92, 69, 'FACE_UP', '@SnowBoy'),
        obj('GENTLEMAN', *at(90, 43), 'FACE_DOWN', '@ArenaGuide'), obj('WOMAN_4', *at(81, 62), 'WANDER_AROUND', '@Walker', rx=1, ry=1),
        obj('TWIN', *at(97, 47), 'FACE_UP', '@Skater'), obj('OLD_MAN', *at(101, 62), 'LOOK_AROUND', '@Bather'), obj('MAN_3', *at(88, 57), 'FACE_RIGHT', '@Shoveler'),
        R.mon('SNOVER', *at(86, 64), 'LOOK_AROUND', '@Snover'), R.mon('SNOM', *at(79, 48), 'LOOK_AROUND', '@Snom'),
        ball(*at(71, 46), 'ITEM_DAWN_STONE', 'FLAG_ITEM_FROST_16'), ball(*at(108, 67), 'ITEM_HEAVY_DUTY_BOOTS', 'FLAG_ITEM_FROST_17')], [
        sign(*fw.SIGNS['town'], '@SignTown'), sign(*fw.SIGNS['arena'], '@SignArena'), sign(*fw.SIGNS['bath'], '@SignBath'), sign(93, 68, '@Snowman'), sign(82, 69, '@Snowman2'),
        hidden(*at(80, 70), 'ITEM_NUGGET', 'FLAG_HIDDEN_ITEM_FROST_6'), hidden(*at(106, 47), 'ITEM_HEART_SCALE', 'FLAG_HIDDEN_ITEM_FROST_7')] +
              R.many([(fw.SPRING[0] + i, fw.SPRING[1] + j) for i in range(4) for j in range(3) if j != 1 or i == 3], '@Spring'),
              [warp(*D[n], d, 0) for n, d in (('center', PC1), ('mart', MART), ('bath', BATH), ('house1', H1), ('house2', H2), ('house3', H3), ('house4', H4))] + [warp(*c, GYM, 0) for c in fw.ARENA_DOOR],
              coords=[dict(type='trigger', x=x, y=ay + 1, elevation=3, var='VAR_FROST_STORY', var_value='7', script='@LinneaComes%d' % i) for i, (x, _) in enumerate(fw.ARENA_DOOR)],
              section='MAPSEC_FIRNHEIM', music='MUS_TM_FIRNHEIM', kind='TOWN', on=on, weather='SNOW')
    write_scripts(TOWN, r"""
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	.byte 0

@@_OnTransition:
	setflag FLAG_VISITED_FIRNHEIM
	setflag FLAG_TEMP_HIDE_FROST_RIVALS
	end

@ LINNEA has seen the GYM battle through the window
@@_EventScript_LinneaComes0::
	lockall
	call @@_EventScript_LinneaAppears
""" + move(L, *['walk_fast_up'] * 4, LEFT) + move(ME, DOWN, 'delay_16', 'delay_16', RIGHT) + WAIT + r"""	goto @@_EventScript_LinneaScene
	end

@@_EventScript_LinneaComes1::
	lockall
	call @@_EventScript_LinneaAppears
""" + move(L, *['walk_fast_up'] * 3) + move(ME, DOWN) + WAIT + r"""	goto @@_EventScript_LinneaScene
	end

@@_EventScript_LinneaAppears::
	clearflag FLAG_TEMP_HIDE_FROST_RIVALS
	addobject LOCALID_FIRNHEIM_LINNEA
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	return

@@_EventScript_LinneaScene::
""" + say('LINNEA', 'LinneaHey', 'LinneaCold') + HEAL_HERE + say('LINNEA', 'LinneaBattle') + r"""	closemessage
	playbgm MUS_TM_ENC_LINNEA, FALSE
	trainerbattle_no_intro TRAINER_ISLE_LINNEA_2, @@_Text_LinneaDefeat
	lockall
	setvar VAR_FROST_STORY, 8
""" + say('LINNEA', 'LinneaAfter', 'LinneaCorvin') + r"""	closemessage
	giveitem ITEM_MOOMOO_MILK
	closemessage
""" + say('LINNEA', 'LinneaBye') + r"""	closemessage
""" + move(L, *['walk_fast_down'] * 4) + WAIT + r"""	playse SE_EXIT
	removeobject LOCALID_FIRNHEIM_LINNEA
	setflag FLAG_TEMP_HIDE_FROST_RIVALS
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

@@_EventScript_Linnea::
	end

@@_EventScript_Elder::
	lock
	faceplayer
	goto_if_set FLAG_FROST_INTRO_TOWN, @@_EventScript_ElderAfter
	msgbox @@_Text_Elder, MSGBOX_DEFAULT
	giveitem ITEM_LAVA_COOKIE, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_FROST_INTRO_TOWN
@@_EventScript_ElderAfter::
	msgbox @@_Text_ElderAfter, MSGBOX_DEFAULT
	release
	end

@@_EventScript_ArenaGuide::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, @@_EventScript_ArenaGuideAfter
	msgbox @@_Text_ArenaGuide, MSGBOX_DEFAULT
	release
	end

@@_EventScript_ArenaGuideAfter::
	msgbox @@_Text_ArenaGuideAfter, MSGBOX_DEFAULT
	release
	end

@@_EventScript_Snowman::
	lockall
	goto_if_set FLAG_FROST_Q2_DONE, @@_EventScript_SnowmanDone
	msgbox @@_Text_Snowman, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_SnowmanDone::
	msgbox @@_Text_SnowmanDone, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_Spring::
	lockall
	msgbox @@_Text_Spring, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_SpringNo
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox @@_Text_SpringRested, MSGBOX_DEFAULT
@@_EventScript_SpringNo::
	releaseall
	end
""" + quest('SnowBoy', 2, missing('FLAG_FROST_SNOWMAN_1', 'FLAG_FROST_SNOWMAN_2', 'FLAG_FROST_SNOWMAN_3'), 'ICE_STONE') + R.talk('Walker', 'Skater', 'Bather', 'Shoveler') + R.cry('Snover', 'SNOVER') + R.cry('Snom', 'SNOM') +
                  R.read('SignTown', 'SignArena', 'SignBath', 'Snowman2') + movements(), [
        ('LinneaHey', "HEY! {PLAYER}! Up here! No, down here! I've been standing in front of the window the whole time!", "HEY! {PLAYER}! Hier oben! Nein, hier unten! Ich stand die ganze Zeit draußen am Fenster!"),
        ('LinneaCold', "I saw every single second of your battle against EINAR. And my nose is frozen to the glass. Ow.\\pThe sailor told me where you are. Ice in summer, a raging totem, and you don't say a word to me?! We promised to do everything together!\\pBut first, your team needs a rest.", "Ich habe jede einzelne Sekunde von deinem Kampf gegen EINAR gesehen. Und dabei ist mir die Nase an der Scheibe festgefroren. Aua.\\pDer Seemann hat mir verraten, wo du steckst. Eis im Sommer, ein tobendes Totem, und du sagst mir kein Wort?! Wir wollten doch alles zusammen machen!\\pAber erst mal braucht dein Team eine Pause."),
        ('LinneaBattle', "And now I need to get warm. You know how that works best, don't you?\\pShow me what you've learned up here!", "Und jetzt muss mir warm werden. Du weißt ja, wie das am besten geht, oder?\\pZeig mir, was du hier oben gelernt hast!"),
        ('LinneaDefeat', "Now I'm warm! Too warm!", "Jetzt ist mir warm! Viel zu warm!"),
        ('LinneaAfter', "You've become so strong… On the way up here, I thought: if I run fast enough, I'll catch up with you. But you're always already one mountain ahead.\\pThat's okay, you know. Somebody has to show me where it goes.", "Du bist so stark geworden… Auf dem Weg hier herauf dachte ich: Wenn ich schnell genug renne, hole ich dich ein. Aber du bist immer schon einen Berg weiter.\\pDas ist in Ordnung, weißt du. Irgendwer muss mir ja zeigen, wo es langgeht."),
        ('LinneaCorvin', "CORVIN wanted to come, too. He got as far as the tunnel, then he said his notes would get wet. I think he's simply afraid of slipping.\\pOh, I almost forgot! I brought you something from home. It was hot this morning.", "CORVIN wollte auch mitkommen. Bis zum Tunnel hat er es geschafft, dann meinte er, seine Notizen werden nass. Ich glaube, er hat einfach Angst auszurutschen.\\pOh, das hätte ich fast vergessen! Ich habe dir etwas von zu Hause mitgebracht. Heute Morgen war es noch heiß."),
        ('LinneaBye', "The ice at the pier is almost gone, by the way! The sailor wants to talk to you about your journey.\\pLast one down has to carry the sled up again! Ready, steady…", "Das Eis am Steg ist übrigens fast weg! Der Seemann will mit dir über deine Reise reden.\\pWer zuletzt unten ist, muss den Schlitten wieder hochtragen! Auf die Plätze, fertig…"),
        ('Elder', "A guest! A real guest! The first one since the storm began!\\pFor a whole week, nobody has come in and nobody has gone out. We've been living on cookies. Here, please take some. PLEASE.", "Ein Gast! Ein richtiger Gast! Der erste, seit der Sturm angefangen hat!\\pEine ganze Woche lang kam keiner rein und keiner raus. Wir haben nur noch von Keksen gelebt. Hier, nimm welche. BITTE."),
        ('ElderAfter', "FIRNHEIM is older than the lighthouse. Our grandparents built it around the warm spring, and nobody ever wanted to leave again.\\pYou'll see why, once you've been in the bathhouse.", "FIRNHEIM ist älter als der Leuchtturm. Unsere Großeltern haben es um die warme Quelle herum gebaut, und dann wollte niemand mehr weg.\\pDu wirst verstehen, warum, wenn du erst mal im Badehaus warst."),
        ('ArenaGuide', "The second GYM of the isle! EINAR wins with lightning. In the snow! Nobody expects that.\\pGROUND POKéMON would be a good idea. Or a very thick pair of rubber boots.", "Die zweite ARENA der Insel! EINAR siegt mit Blitzen. Im Schnee! Damit rechnet keiner.\\pBODEN-POKéMON wären eine gute Idee. Oder ein Paar sehr dicke Gummistiefel."),
        ('ArenaGuideAfter', "The AURORA BADGE! It glows in the dark. Practical if you have to go to the toilet at night!", "Der NORDLICHT-ORDEN! Er leuchtet im Dunkeln. Praktisch, wenn man nachts mal raus muss!"),
        ('SnowBoy', "I built the biggest snowman in the world! But he can't see anything. And he can't smell anything. And he's cold!\\pHe needs a nose, two eyes and a scarf. Will you help me?", "Ich habe den größten Schneemann der Welt gebaut! Aber er sieht nichts. Und er riecht nichts. Und ihm ist kalt!\\pEr braucht eine Nase, zwei Augen und einen Schal. Hilfst du mir?"),
        ('SnowBoyThanks', "Hooray! The cook in the HUT has carrots. I lost the coal on the SLOPE. And in the bathhouse, somebody always forgets a scarf!", "Hurra! In der Küche der HÜTTE gibt es Karotten. Die Kohlen habe ich am HANG verloren. Und im Badehaus vergisst immer jemand einen Schal!"),
        ('SnowBoyNo', "Then he'll just stay blind. Poor ROLF.", "Dann bleibt er eben blind. Armer ROLF."),
        ('SnowBoyWaits', "Things that ROLF still needs: {STR_VAR_1}!\\pNose: HUT. Eyes: SLOPE. Scarf: bathhouse!", "Sachen, die ROLF noch braucht: {STR_VAR_1}!\\pNase: HÜTTE. Augen: HANG. Schal: Badehaus!"),
        ('SnowBoyDone', "A nose! Eyes! And what a scarf! Look, ROLF, this is {PLAYER}! He's smiling!\\pI found this in the snow while building. It's far too cold for ROLF. Do you want it?", "Eine Nase! Augen! Und so ein toller Schal! Guck mal, ROLF, das ist {PLAYER}! Er lächelt!\\pDas habe ich beim Bauen im Schnee gefunden. Für ROLF ist es viel zu kalt. Willst du es haben?"),
        ('SnowBoyAfter', "At night, ROLF watches over the village. This morning, he was standing a bit further to the left. Honest!", "Nachts passt ROLF auf das Dorf auf. Heute Morgen stand er ein Stückchen weiter links. Ehrlich!"),
        ('Snowman', "A huge snowman without a face. It looks a little lonely.", "Ein riesiger Schneemann ohne Gesicht. Er wirkt ein bisschen einsam."),
        ('SnowmanDone', "ROLF, the biggest snowman in the world! He has a carrot, coal eyes and a red scarf. And he's smiling at you.", "ROLF, der größte Schneemann der Welt! Er hat eine Karotte, Kohleaugen und einen roten Schal. Und er lächelt dich an."),
        ('Snowman2', "A small snowman with a saucepan on its head. “DO NOT EAT”, a sign says.", "Ein kleiner Schneemann mit einem Kochtopf auf dem Kopf. “NICHT ESSEN”, steht auf einem Schild."),
        ('Walker', "The northern lights are at their brightest right above our roofs. Children who are born under them never get cold feet, they say.", "Über unseren Dächern ist das Nordlicht am hellsten. Wer darunter geboren wird, bekommt nie kalte Füße, heißt es."),
        ('Skater', "I can do a triple spin! Not on purpose, but I can do it!", "Ich kann eine dreifache Drehung! Nicht mit Absicht, aber ich kann sie!"),
        ('Bather', "First the hot water, then the cold snow, then the hot water again. I'm 94. Any questions?", "Erst ins heiße Wasser, dann in den kalten Schnee, dann wieder ins heiße Wasser. Ich bin 94. Noch Fragen?"),
        ('Shoveler', "I clear the snow from the left to the right. Then it snows, and I clear it from the right to the left. It never gets boring!", "Ich schaufle den Schnee von links nach rechts. Dann schneit es, und ich schaufle ihn von rechts nach links. Langweilig wird es nie!"),
        ('Snover', "SNOVER: Snooo…\\pChildren have hung paper stars on it. It's trying very hard not to move.", "SHNEBEDECK: Shneee…\\pKinder haben Papiersterne an ihm aufgehängt. Es gibt sich große Mühe, stillzuhalten."),
        ('Snom', "SNOM: …\\pIt's eating snow. Very, very slowly.", "SNOMNOM: …\\pEs isst Schnee. Ganz, ganz langsam."),
        ('SignTown', "FIRNHEIM, the village under the northern lights\\p“Cold outside, warm inside.”", "FIRNHEIM, das Dorf unter dem Nordlicht\\p“Draußen kalt, drinnen warm.”"),
        ('SignArena', "FIRNHEIM GYM\\pLEADER: EINAR\\p“The lightning in the snow.”", "ARENA VON FIRNHEIM\\pLEITUNG: EINAR\\p“Der Blitz im Schnee.”"),
        ('SignBath', "BATHHOUSE “ZUM WARMEN FUSS”\\pMaster of the bath: BERTHOLD", "BADEHAUS “ZUM WARMEN FUSS”\\pBademeister: BERTHOLD"),
        ('Spring', "A spring of hot water steams in the middle of the snow. Do you want to hold your feet into it for a moment?", "Mitten im Schnee dampft eine heiße Quelle. Willst du kurz die Füße hineinhalten?"),
        ('SpringRested', "Aaah… Your whole team feels wonderful again!", "Aaah… Deinem ganzen Team geht es wieder wunderbar!"),
    ])


def rooms(R):
    INSIDE = dict(section='MAPSEC_FIRNHEIM')
    write_map(PC1, 'LAYOUT_TM_GROVE_CENTER', [warp(7, 9, TOWN, 0), warp(6, 9, TOWN, 0), warp(12, 1, PC2, 0)], [
        obj('NURSE', 7, 2, 'FACE_DOWN', '@Nurse', local='LOCALID_FIRNHEIM_NURSE'), obj('MAN_5', 2, 3, 'FACE_UP', '@Warmer'), obj('WOMAN_3', 10, 6, 'FACE_RIGHT', '@Knitter')],
              [sign(10, 1, 'EventScript_PC')] + R.many([(1, 2), (2, 2)], '@Fireplace') + R.many([(11, 6), (12, 6), (13, 6), (11, 7)], 'Mossgrove_PokemonCenter_1F_EventScript_Planter'), music='MUS_POKE_CENTER', **INSIDE)
    write_scripts(PC1, r"""
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

@@_OnTransition:
	setrespawn HEAL_LOCATION_FIRNHEIM
	end

@@_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_FIRNHEIM_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end
""" + R.talk('Warmer', 'Knitter') + R.read('Fireplace'), [
        ('Warmer', "Five more minutes. I've been saying that since breakfast.", "Nur noch fünf Minuten. Das sage ich seit dem Frühstück."),
        ('Knitter', "I knit socks for POKéMON. MANECTRIC needs four, GLALIE needs none at all. That one is easy!", "Ich stricke Socken für POKéMON. VOLTENSO braucht vier, FIRNONTOR gar keine. Das ist einfach!"),
        ('Fireplace', "Eleven pairs of gloves are drying at the fire. And one single one.", "Am Feuer trocknen elf Paar Handschuhe. Und ein einzelner.")])
    os.makedirs(M + PC2, exist_ok=True)
    open(M + PC2 + '/map.json', 'w').write(open('dev_scripts/tourmaline/island/pokemon_center_2f.json').read().replace('@TOWN@', 'FIRNHEIM').replace('@Town@', 'Firnheim'))
    write_scripts(PC2, open(M + 'Mossgrove_PokemonCenter_2F/scripts.inc').read().replace('Mossgrove_PokemonCenter_2F', '@@'), [])
    write_map(MART, 'LAYOUT_TM_GROVE_MART', [warp(3, 8, TOWN, 1), warp(4, 8, TOWN, 1)], [
        obj('MART_EMPLOYEE', 1, 3, 'FACE_RIGHT', '@Clerk'), obj('SCIENTIST_2', 10, 7, 'FACE_UP', '@TmSeller'), obj('CAMPER', 5, 5, 'FACE_RIGHT', '@Camper'), obj('BEAUTY', 9, 4, 'WANDER_UP_AND_DOWN', '@Beauty', ry=1)],
              R.many([(x, 2) for x in range(6, 12)] + [(6, 5), (7, 5), (8, 5)], '@Shelf') + R.many([(11, y) for y in (4, 5, 6)], '@Barrel'), music='MUS_POKE_MART', **INSIDE)
    write_scripts(MART, '\n@@_MapScripts::\n\t.byte 0\n' + R.shop('Clerk', ('POKE_BALL', 'GREAT_BALL', 'ULTRA_BALL', 'DUSK_BALL', 'QUICK_BALL', 'SUPER_POTION', 'HYPER_POTION', 'ICE_HEAL', 'PARALYZE_HEAL', 'FULL_HEAL', 'REVIVE', 'SUPER_REPEL', 'ESCAPE_ROPE', 'WISHING_PIECE'))
                  .replace('@@_Text_Clerk', 'gText_HowMayIServeYou') + R.shop('TmSeller', tm_shops.items(tm_shops.FIRNHEIM)) + R.talk('Camper', 'Beauty') + R.read('Shelf', 'Barrel'), [
        ('TmSeller', "Lightning, ice and a little bit of magic! These TMs were written under the northern lights.", "Blitz, Eis und ein bisschen Magie! Diese TMs wurden unter dem Nordlicht geschrieben."),
        ('Camper', "DUSK BALLS are best at night and in caves. And up here, it's nearly always dark in winter!", "FINSTERBÄLLE sind nachts und in Höhlen am besten. Und im Winter ist es hier oben fast immer dunkel!"),
        ('Beauty', "I only came for the skin cream with snow algae. It tingles so nicely!", "Ich bin nur wegen der Hautcreme mit Schneealgen hier. Die kribbelt so schön!"),
        ('Shelf', "Gloves, ICE HEAL, hot-water bottles. And an empty space where the cookies used to be.", "Handschuhe, EISHEILER, Wärmflaschen. Und eine leere Stelle, wo früher die Kekse lagen."),
        ('Barrel', "A barrel of pickled fish. You close the lid again. Quickly.", "Ein Fass mit eingelegtem Fisch. Du machst den Deckel wieder zu. Schnell.")])

    def house(n, i, kind, objects, code, texts, **k):
        write_map(n, 'LAYOUT_TM_FROST_CHALET%d' % kind, [warp(4, 7, TOWN, i)], objects, music=HOME_MUSIC, **INSIDE, **k)
        write_scripts(n, '\n@@_MapScripts::\n\t.byte 0\n' + code + R.read(*(('Fire',) if kind == 1 else ('Books',))), texts)
    fire = [sign(1, 2, '@Fire', 0), sign(2, 2, '@Fire', 0)]
    books = [sign(x, 2, '@Books', 0) for x in (6, 7, 8)]
    house(H1, 3, 1, [obj('OLD_WOMAN', 3, 4, 'FACE_RIGHT', '@Granny'), R.mon('SWINUB', 5, 5, 'LOOK_AROUND', '@Swinub')], quest('Granny', 1, missing(*['FLAG_FROST_BELL_%d' % b for b in (1, 2, 3, 4)]), 'RAZOR_CLAW') + R.cry('Swinub', 'SWINUB'), [
        ('Granny', "My sleigh has been silent since the storm. All four bells have been torn off, and the wind has scattered them over the whole mountain!\\pWithout bells, no sleigh ride. Without a sleigh ride, no winter festival. Would you look for them?", "Seit dem Sturm ist mein Schlitten stumm. Alle vier Glöckchen sind abgerissen, und der Wind hat sie über den ganzen Berg verstreut!\\pOhne Glöckchen keine Schlittenfahrt. Ohne Schlittenfahrt kein Winterfest. Würdest du sie suchen?"),
        ('GrannyThanks', "You're a treasure! One on the SLOPE, two on the SNOWFIELD and one on the SUMMIT, I can hear them when the wind is right.", "Du bist ein Schatz! Eins am HANG, zwei auf dem SCHNEEFELD und eins auf dem GIPFEL. Ich höre sie, wenn der Wind richtig steht."),
        ('GrannyNo', "Well, then I'll just ring with two spoons.", "Na, dann klingle ich eben mit zwei Löffeln."),
        ('GrannyWaits', "Bells that are still missing: {STR_VAR_1}.\\pOne was on the SLOPE, two on the SNOWFIELD, one on the SUMMIT.", "Glöckchen, die noch fehlen: {STR_VAR_1}.\\pEins war am HANG, zwei auf dem SCHNEEFELD, eins auf dem GIPFEL."),
        ('GrannyDone', "Kling, klang, kling, klong! All four! The last one has always been a bit out of tune. That's how I recognise it!\\pMy husband found this claw on our very first sleigh ride. It should see the world again, with you.", "Kling, klang, kling, klong! Alle vier! Das letzte war schon immer ein bisschen verstimmt. Daran erkenne ich es!\\pDiese Klaue hat mein Mann auf unserer allerersten Schlittenfahrt gefunden. Sie soll noch mal die Welt sehen, mit dir."),
        ('GrannyAfter', "On the evening of the festival, we'll ride once around the whole village. You're sitting in front!", "Am Abend des Winterfests fahren wir einmal ums ganze Dorf. Du sitzt vorn!"),
        ('Swinub', "SWINUB: Swi!\\pIt pulls the sleigh. At least it believes so.", "QUIEKEL: Quiek!\\pEs zieht den Schlitten. Zumindest glaubt es das."),
        ('Fire', "An iron pot hangs above the fire. Something is bubbling in it that smells of cinnamon.", "Über dem Feuer hängt ein Eisentopf. Darin blubbert etwas, das nach Zimt duftet.")], signs=fire)
    spheal_ready = '\tcall_if_ne VAR_FROST_SPHEAL, 4, Frosthorn_EventScript_OneMissing\n'
    house(H2, 4, 2, [obj('GIRL_1', 4, 4, 'FACE_DOWN', '@Girl'), obj('MAN_4', 3, 2, 'FACE_LEFT', '@Father')], quest('Girl', 3, spheal_ready, 'QUICK_CLAW').replace('\tsetflag FLAG_FROST_Q3_OPEN\n', '\tsetflag FLAG_FROST_Q3_OPEN\n\tsetvar VAR_FROST_SPHEAL, 1\n') + R.talk('Father'), [
        ('Girl', "KUGEL is gone! My SPHEAL! I only wanted to show it the SUMMIT. Then it saw how steep it is…\\pIt loves rolling! Could you bring it back to me?", "KUGEL ist weg! Mein SEEMOPS! Ich wollte ihm nur den GIPFEL zeigen. Dann hat es gesehen, wie steil es da ist…\\pEs liebt das Rollen! Kannst du es mir zurückbringen?"),
        ('GirlThanks', "Thank you! It must still be on the SUMMIT. It wears a red ribbon. And be careful, it thinks everything is a game!", "Danke! Es muss noch auf dem GIPFEL sein. Es trägt eine rote Schleife. Und pass auf, es hält alles für ein Spiel!"),
        ('GirlNo', "But it'll roll into the sea!", "Aber dann rollt es ins Meer!"),
        ('GirlWaits', "First the SUMMIT, then the SNOWFIELD, then the SLOPE, that's its favourite track. Have you found it?", "Erst der GIPFEL, dann das SCHNEEFELD, dann der HANG, das ist seine Lieblingsstrecke. Hast du es gefunden?"),
        ('GirlDone', "KUGEL! There you are! You're round as ever!\\pIt brought this claw with it. It always brings something. Last time, it was a tree!", "KUGEL! Da bist du ja! Und immer noch ganz rund!\\pDiese Kralle hat es mitgebracht. Es bringt immer etwas mit. Letztes Mal war es ein Baum!"),
        ('GirlAfter', "KUGEL is sleeping under my bed now. When it snores, the whole house hums.", "KUGEL schläft jetzt unter meinem Bett. Wenn es schnarcht, brummt das ganze Haus."),
        ('Father', "I've built a fence, a gate and a wall. It rolls over everything. I've given up.", "Ich habe einen Zaun gebaut, ein Tor und eine Mauer. Es rollt über alles drüber. Ich habe aufgegeben."),
        ('Books', "“SPHEAL from A to Z”. Only the page with “R for ROLLING” has been read. Very often.", "“SEEMOPS von A bis Z”. Nur die Seite mit “R wie ROLLEN” wurde gelesen. Sehr oft.")], signs=books)
    lady_ready = missing('FLAG_FROST_GIFT_6')
    house(H3, 5, 1, [obj('OLD_MAN', 5, 4, 'FACE_LEFT', '@Hunter'), obj('BOY_1', 3, 5, 'FACE_UP', '@Grandson')], quest('Hunter', 8, lady_ready, 'DUSK_STONE') + R.talk('Grandson'), [
        ('Hunter', "Sit down, and listen. Sixty years ago I got lost on the SLOPE. Everything was white. Then I heard somebody singing.\\pA lady in white walked ahead of me, all the way home. I never saw her face. And now they say she's been seen again, among the trees in the west of the SLOPE, at the stairs to the snow.\\pMy legs don't carry me that far any more. Would you have a look?",
         "Setz dich und hör zu. Vor sechzig Jahren habe ich mich am HANG verlaufen. Alles war weiß. Da hörte ich jemanden singen.\\pEine Frau in Weiß ging vor mir her, den ganzen Weg bis nach Hause. Ihr Gesicht habe ich nie gesehen. Und jetzt heißt es, man hat sie wieder gesehen, zwischen den Bäumen im Westen vom HANG, wo der Schnee anfängt.\\pMeine Beine tragen mich nicht mehr so weit. Würdest du nachsehen?"),
        ('HunterThanks', "If you meet her, tell her… No. Just listen to the song. Then tell me how it ends.", "Wenn du sie triffst, sag ihr… Nein. Hör dir einfach das Lied an. Und dann erzähl mir, wie es ausgeht."),
        ('HunterNo', "Nobody believes an old man. I understand.", "Einem alten Mann glaubt ja keiner. Ich verstehe schon."),
        ('HunterWaits', "In the west of the SLOPE, where the snow begins. You'll recognise the song when you hear it.", "Im Westen vom HANG, wo der Schnee anfängt. Du erkennst das Lied, wenn du es hörst."),
        ('HunterDone', "A FROSLASS… So that's who it was. All those years, I thought I'd dreamed it.\\pShe left this stone in my coat pocket back then. I never knew why. Maybe it was meant for you all along.", "Ein FROSDEDJE… Das war es also. All die Jahre dachte ich, ich hätte es nur geträumt.\\pDiesen Stein hatte ich damals plötzlich in der Manteltasche. Ich wusste nie, warum. Vielleicht war er die ganze Zeit für dich bestimmt."),
        ('HunterAfter', "The last note goes up, doesn't it? Not down. I always thought so. That's good. Then it's a happy song.", "Der letzte Ton geht nach oben, oder? Nicht nach unten. Das dachte ich mir immer. Gut so. Dann ist es ein fröhliches Lied."),
        ('Grandson', "Grandpa tells this story every evening. Every time, there's a little more snow in it.", "Opa erzählt die Geschichte jeden Abend. Jedes Mal liegt darin ein bisschen mehr Schnee."),
        ('Fire', "The fire has burned down to a red glow. Somebody has told many stories here.", "Das Feuer ist bis auf die rote Glut heruntergebrannt. Hier wurden schon viele Geschichten erzählt.")], signs=fire)
    house(H4, 6, 2, [obj('EIRA', 4, 3, 'FACE_DOWN', '@Eira'), obj('GIRL_2', 6, 5, 'FACE_LEFT', '@Weaver')], R.talk('Weaver') + """
@@_EventScript_Eira::
	lock
	faceplayer
	goto_if_ge VAR_FROST_STORY, 7, @@_EventScript_EiraBadge
""" + say('EIRA', 'Eira') + HEAL_HERE + """	release
	end

@@_EventScript_EiraBadge::
""" + say('EIRA', 'EiraBadge') + HEAL_HERE + """	release
	end
""", [
        ('Eira', "There you are! I've been in the bathhouse for two hours. Look, my fingers are all wrinkled!\\pMy little brother is waiting for you in the GYM. Don't tell him that I call him my little brother. Let me take care of your team.", "Da bist du ja! Ich war zwei Stunden im Badehaus. Schau, meine Finger sind ganz schrumpelig!\\pMein kleiner Bruder wartet in der ARENA auf dich. Verrat ihm nicht, dass ich ihn kleiner Bruder nenne. Komm, ich kümmere mich um dein Team."),
        ('EiraBadge', "You've beaten EINAR? Ha! Now he has to do the dishes for a month. That was our bet.\\pGLALIE is sleeping soundly, by the way. I told it about you. Hold still, I'll heal your team.", "Du hast EINAR besiegt? Ha! Dann muss er jetzt einen Monat lang abwaschen. So war es gewettet.\\pFIRNONTOR schläft übrigens tief und fest. Ich habe ihm von dir erzählt. Halt still, ich heile dein Team."),
        ('Weaver', "EIRA talks to GLALIE, EINAR talks to the northern lights. At dinner, nobody talks at all. It's very relaxing.", "EIRA redet mit FIRNONTOR, EINAR redet mit dem Nordlicht. Beim Abendessen redet keiner. Sehr erholsam."),
        ('Books', "“The eighteen totems of ETERNIA”. Next to ICE, somebody has written: “the best one”. Next to GRASS, somebody has written: “NOT TRUE! S.”", "“Die achtzehn Totems von ETERNIA”. Bei EIS hat jemand danebengeschrieben: “das beste”. Darunter steht in anderer Schrift: “STIMMT NICHT! S.”")], signs=books)
    write_map(BATH, 'LAYOUT_TM_FROST_BATH', [warp(2, 9, TOWN, 2), warp(3, 9, TOWN, 2)], [
        obj('BLACK_BELT', 2, 4, 'FACE_DOWN', '@Berthold', local='LOCALID_BATH_BERTHOLD'), obj('HOT_SPRINGS_OLD_WOMAN', 7, 5, 'FACE_DOWN', '@Old'), obj('SWIMMER_M', 10, 4, 'FACE_LEFT', '@Swimmer'),
        R.mon('SLOWPOKE', 5, 4, 'FACE_DOWN', '@Slowpoke'), obj('WOMAN_1', 8, 8, 'FACE_UP', '@Scarf')],
              R.many([(0, 4), (0, 6)], '@Bench') + R.many([(x, y) for x in range(4, 12) for y in range(3, 8) if x == 4 or y == 7], '@Water'), music=HOME_MUSIC, **INSIDE)
    write_scripts(BATH, r"""
@@_MapScripts::
	.byte 0

@ quest 9: BERTHOLD only battles against those who have the second BADGE
@@_EventScript_Berthold::
	lock
	faceplayer
	goto_if_set FLAG_FROST_Q9_DONE, @@_EventScript_BertholdAfter
	goto_if_defeated TRAINER_ISLE_BERTHOLD, @@_EventScript_BertholdPrize
	goto_if_unset FLAG_BADGE02_GET, @@_EventScript_BertholdNotYet
	setflag FLAG_FROST_Q9_OPEN
	msgbox @@_Text_BertholdAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_BertholdNo
	msgbox @@_Text_BertholdBegin, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_BERTHOLD, @@_Text_BertholdDefeat
	lock
@@_EventScript_BertholdPrize::
	msgbox @@_Text_BertholdPrize, MSGBOX_DEFAULT
	giveitem ITEM_ASSAULT_VEST
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_FROST_Q9_DONE
@@_EventScript_BertholdAfter::
	msgbox @@_Text_BertholdAfter, MSGBOX_DEFAULT
	release
	end

@@_EventScript_BertholdNo::
	msgbox @@_Text_BertholdNo, MSGBOX_DEFAULT
	release
	end

@@_EventScript_BertholdNotYet::
	msgbox @@_Text_BertholdNotYet, MSGBOX_DEFAULT
	release
	end

@@_EventScript_Water::
	lockall
	msgbox @@_Text_Water, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_WaterNo
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox @@_Text_WaterRested, MSGBOX_DEFAULT
@@_EventScript_WaterNo::
	releaseall
	end

@ the scarf of the snowman (quest 2)
@@_EventScript_Scarf::
	lock
	faceplayer
	goto_if_unset FLAG_FROST_Q2_OPEN, @@_EventScript_ScarfTalk
	goto_if_set FLAG_FROST_SNOWMAN_3, @@_EventScript_ScarfTalk
	msgbox @@_Text_ScarfGive, MSGBOX_DEFAULT
""" + FOUND % 'GotScarf' + r"""	waitbuttonpress
	setflag FLAG_FROST_SNOWMAN_3
	release
	end

@@_EventScript_ScarfTalk::
	msgbox @@_Text_ScarfTalk, MSGBOX_DEFAULT
	release
	end
""" + R.talk('Old', 'Swimmer') + R.cry('Slowpoke', 'SLOWPOKE') + R.read('Bench'), [
        ('BertholdNotYet', "Welcome to the WARM FOOT! I'm BERTHOLD, the master of this bath. The water has 41 degrees, and so do I.\\pI also battle. But only against those who have beaten EINAR. I don't want to heat up the water for nothing.", "Willkommen im WARMEN FUSS! Ich bin BERTHOLD, der Bademeister. Das Wasser hat 41 Grad, und ich auch.\\pIch kämpfe übrigens. Aber nur gegen Leute, die EINAR besiegt haben. Umsonst heize ich nicht ein."),
        ('BertholdAsk', "You wear the AURORA BADGE! Finally somebody who can take some heat!\\pFor eleven years, nobody has beaten me at the edge of this pool. Do you dare?", "Du trägst den NORDLICHT-ORDEN! Endlich jemand, der Hitze verträgt!\\pSeit elf Jahren hat mich am Rand dieses Beckens niemand besiegt. Traust du dich?"),
        ('BertholdBegin', "Then towels away, and steam on!", "Dann Handtücher weg und Dampf an!"),
        ('BertholdNo', "No rush. The water doesn't get cold.", "Keine Eile. Das Wasser wird ja nicht kalt."),
        ('BertholdDefeat', "I've been washed out!", "Du hast mich ausgespült!"),
        ('BertholdPrize', "Eleven years! And now a child comes along and pulls the plug on me. Wonderful!\\pMy vest from my time as a wrestler. It doesn't fit me any more. Too much soup.", "Elf Jahre! Und dann kommst du und ziehst mir einfach den Stöpsel. Wunderbar!\\pDas ist meine Weste aus der Zeit, als ich noch gerungen habe. Mir passt sie nicht mehr. Zu viel Suppe."),
        ('BertholdAfter', "From now on, you bathe here for free. For life! That's the custom.", "Ab heute badest du hier umsonst. Ein Leben lang! So ist es Brauch."),
        ('Water', "The water steams. It smells of spruce needles. Do you want to take a bath with your whole team?", "Das Wasser dampft. Es duftet nach Fichtennadeln. Willst du mit deinem ganzen Team baden?"),
        ('WaterRested', "Everybody is clean, warm and as fit as a fiddle!", "Alle sind sauber, warm und wieder topfit!"),
        ('Bench', "Warm towels, folded into the shape of a SPHEAL.", "Warme Handtücher, zu kleinen SEEMOPS gefaltet."),
        ('ScarfTalk', "Somebody forgets something here every day. Socks, hats, once even a husband.", "Jeden Tag lässt hier jemand etwas liegen. Socken, Mützen, einmal sogar einen Ehemann."),
        ('ScarfGive', "A scarf for a snowman? Of course! This red one has been hanging here for three years. It's time it got some fresh air.", "Ein Schal für einen Schneemann? Aber sicher! Der rote hier hängt seit drei Jahren am Haken. Es wird Zeit, dass er mal an die frische Luft kommt."),
        ('GotScarf', "{PLAYER} received a red SCARF!", "{PLAYER} erhält einen roten SCHAL!"),
        ('Old', "Come in, the water is lovely! I came in here in spring. Which month is it now?", "Komm rein, das Wasser ist herrlich! Ich bin im Frühling hineingegangen. Welchen Monat haben wir jetzt?"),
        ('Swimmer', "I'm training for the crossing to the mainland. Here. Back and forth. It's much warmer.", "Ich trainiere fürs Festland-Schwimmen. Hier. Immer hin und her. Ist viel wärmer."),
        ('Slowpoke', "SLOWPOKE has been in the water since yesterday. It hasn't noticed yet.", "FLEGMON ist seit gestern im Wasser. Es hat es noch nicht gemerkt."),
    ])


def write(R):
    import frost_gym
    load()
    w = fw.main()
    walk, far = w.check()
    for k, v in NAMES.items():
        IDS[k] = v                                               # new maps at the end: saved games know the old ones by number
    used = set(fw.ENTRY) | {c for c, _, _ in fw.FIGHTERS.values()} | set(fw.GATE)
    used |= {(x + i, y + j) for x, y in list(fw.DOORS.values()) + [fw.HUT] + list(fw.CAVE_DOOR) + list(fw.ARENA_DOOR) for i in (-1, 0, 1) for j in (0, 1, 2, 3)}
    slide = getattr(w, 'slide', set())
    FREE[:] = [{c for c in far if c not in slide}, used]
    far.add((24, 48))                                            # FISHERMAN on the ice: one slides to the cell between him and the hole
    assert (23, 48) in walk
    on = fw, w, far, walk
    slope(R, on)
    field(R, on)
    summit(R, on)
    town(R, on)
    hut(R)
    hall(R)
    rooms(R)
    frost_gym.write(R)
