"""Tourmaline: the first totem trial. SILVAN lives in the house in the south east of MOSSGROVE and leads it; the BLOSSOM WOODS
   east of the village are its place. Imported by routes.py, the landscape is in make_world.py (trial_woods).
   VAR_CORALIA_TRIAL  0: the woods are closed, 1: has beaten SILVAN, 2: knows the task, 3: the offering is ready, the totem can be called, 4: has beaten the totem
   While it is 2 or 3 nobody leaves the woods without being asked: who goes gives the BASKET back and starts again (Tourmaline_ResetTrial in
   src/tourmaline/trial.c). A lost battle leads back to SILVAN. After the trial the ingredients are gone.
   Six ingredients have to go into the bowl on the altar in the order of the rhyme; NETTLE and ROOT are wrong ones."""
import make_world as mw
from mapkit import *
from lab import say, move, movements, WAIT, HEAL_HERE, ME, LEFT, RIGHT, UP, DOWN

WOODS = 'Mossgrove_TrialWoods'
#        flag, in the right order: name (English, German)
PARTS = (('DEW', 'MORNING DEW', 'MORGENTAU'), ('GLOWCAP', 'GLOWCAP', 'LEUCHTPILZ'), ('HONEY', 'WILD HONEY', 'WALDHONIG'),
         ('RESIN', 'AMBER RESIN', 'GOLDHARZ'), ('MINT', 'DREAM MINT', 'TRAUMMINZE'), ('PETAL', 'SUN PETAL', 'SONNENBLÜTE'),
         ('NETTLE', 'STINGNETTLE', 'BRENNNESSEL'), ('ROOT', 'BITTERROOT', 'BITTERWURZ'))
S, SA, TOTEM, EGG = 'LOCALID_TRIAL_SILVAN', 'LOCALID_TRIAL_SILVAN_ALTAR', 'LOCALID_TRIAL_TOTEM', 'LOCALID_TRIAL_EGG'


def got(i):
    f, en, de = PARTS[i]
    return '''
@@_EventScript_Got%s::
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message @@_Text_Got%s
	waitmessage
	waitfanfare
	setflag FLAG_TRIAL_%s
	call @@_EventScript_CheckBasket
	return
''' % (f, f, f)


def gives(name, trainer, part):
    """a trainer who hands over an ingredient after the battle"""
    return '''
@@_EventScript_%(n)s::
	trainerbattle_single TRAINER_ISLE_%(t)s, @@_Text_%(n)sIntro, @@_Text_%(n)sDefeat, @@_EventScript_%(n)sGives
@@_EventScript_%(n)sGives::
	lock
	faceplayer
	goto_if_ge VAR_CORALIA_TRIAL, 4, @@_EventScript_%(n)sAfter
	goto_if_set FLAG_TRIAL_%(p)s, @@_EventScript_%(n)sAfter
	msgbox @@_Text_%(n)sGives, MSGBOX_DEFAULT
	call @@_EventScript_Got%(p)s
@@_EventScript_%(n)sAfter::
	msgbox @@_Text_%(n)sAfter, MSGBOX_DEFAULT
	release
	end
''' % dict(n=name, t=trainer, p=part)


def ambush(name, species):
    return '''
@@_EventScript_%(n)s::
	lockall
	msgbox @@_Text_%(n)s, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_%(s)s, CRY_MODE_ENCOUNTER
	msgbox @@_Text_Ambush, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_%(s)s, 10
	dowildbattle
	releaseall
	end
''' % dict(n=name, s=species)


# ------------------------------------------------------------------ the house: SILVAN explains the totems and wants to battle

def house(R):
    write_map(R.G4, 'LAYOUT_HOUSE3', [warp(3, 7, R.GROVE, 6), warp(4, 7, R.GROVE, 6)],
              [obj('SILVAN', 7, 4, 'FACE_DOWN', '@Silvan', 'FLAG_TEMP_HIDE_SILVAN', 'LOCALID_MOSSGROVE_SILVAN')], music='MUS_TM_MOSSGROVE_HOME', **R.INSIDE)
    H = 'LOCALID_MOSSGROVE_SILVAN'
    write_scripts(R.G4, r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	.byte 0

@ While the trial is open, he waits in the woods
@@_OnTransition:
	call_if_ge VAR_CORALIA_TRIAL, 1, @@_EventScript_SilvanAway
	call_if_ge VAR_CORALIA_TRIAL, 4, @@_EventScript_SilvanBack
	end

@@_EventScript_SilvanAway::
	setflag FLAG_TEMP_HIDE_SILVAN
	return

@@_EventScript_SilvanBack::
	clearflag FLAG_TEMP_HIDE_SILVAN
	return

@@_EventScript_Silvan::
	lock
	faceplayer
	goto_if_ge VAR_CORALIA_TRIAL, 4, @@_EventScript_SilvanLater
	goto_if_set FLAG_TRIAL_MET_SILVAN, @@_EventScript_SilvanAsks
''' + say('SILVAN', 'Welcome', 'Totems', 'TheTrial') + r'''	setflag FLAG_TRIAL_MET_SILVAN
@@_EventScript_SilvanAsks::
	setspeaker SP_NAME_SILVAN
	msgbox @@_Text_Challenge, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_SilvanWaits
''' + say('SILVAN', 'Begin') + r'''	closemessage
	trainerbattle_no_intro TRAINER_ISLE_SILVAN, @@_Text_Defeat
	lock
''' + say('SILVAN', 'Passed') + HEAL_HERE + say('SILVAN', 'Follow') + r'''	closemessage
	setvar VAR_CORALIA_TRIAL, 1
	fadescreen FADE_TO_BLACK
	removeobject ''' + H + r'''
	setflag FLAG_TEMP_HIDE_SILVAN
	playse SE_EXIT
	delay 30
	fadescreen FADE_FROM_BLACK
	release
	end

@@_EventScript_SilvanWaits::
''' + say('SILVAN', 'Waits') + r'''	release
	end

@@_EventScript_SilvanLater::
	call_if_unset FLAG_RECEIVED_TOTEM_EGG, @@_EventScript_SilvanHasEgg
	goto_if_lt VAR_CORALIA_DREAM, 5, @@_EventScript_SilvanMist
''' + say('SILVAN', 'Later') + HEAL_HERE + '	release\n	end\n\n@@_EventScript_SilvanMist::\n' + say('SILVAN', 'Mist') + HEAL_HERE + '	release\n	end\n' + r'''
@@_EventScript_SilvanHasEgg::
''' + say('SILVAN', 'KeptEgg') + r'''	closemessage
	call Mossgrove_TrialWoods_EventScript_GetEgg
	return
''' + movements(), [
    ('Welcome', "Quiet… Do you hear that? The moss is growing.\\pAh, a visitor! And your POKéMON smell of sun and salt. I'm SILVAN.",
     "Leise… Hörst du das? Das Moos wächst.\\pAh, Besuch! Und deine POKéMON duften nach Sonne und Salz. Ich bin SILVAN."),
    ('Totems', "Do you know the TOTEM POKéMON?\\pSome POKéMON watch over a whole forest or a whole lake. They are bigger and stronger than the others, and a glowing aura surrounds them.\\pIn battle, they call their friends for help. And no TOTEM lets itself be caught!",
     "Kennst du die TOTEM-POKéMON?\\pManche POKéMON wachen über einen ganzen Wald oder einen ganzen See. Sie sind größer und stärker als die anderen, und eine leuchtende Aura umgibt sie.\\pIm Kampf rufen sie ihre Freunde zu Hilfe. Und kein TOTEM lässt sich fangen!"),
    ('TheTrial', "There are eighteen great TOTEMS in ETERNIA, one for each type, and each one has its own trial. Only one of them lives on our isle: the TRIAL OF THE GRASS is mine to keep.\\pIt takes place in the BLOSSOM WOODS, right to the east of the village. But I only let strong TRAINERS in there!",
     "In ETERNIA gibt es achtzehn große TOTEMS, eins für jeden Typ, und jedes hat seine eigene Prüfung. Auf unserer Insel lebt nur ein einziges: Die PFLANZEN-PRÜFUNG hüte ich.\\pSie findet im BLÜTENWALD statt, gleich östlich vom Dorf. Aber dort lasse ich nur starke TRAINER hinein!"),
    ('Challenge', "So first, you'll have to beat me and my GRASS POKéMON. Are you ready?", "Deshalb musst du zuerst mich und meine PFLANZEN-POKéMON besiegen. Bist du bereit?"),
    ('Begin', "Then let's see how deep your roots go!", "Dann zeig mir, wie tief eure Wurzeln reichen!"),
    ('Waits', "Take your time. A tree isn't in a hurry, either.", "Lass dir Zeit. Ein Baum hat es auch nicht eilig."),
    ('Defeat', "You've blown away all my leaves!", "Du hast mir alle Blätter weggepustet!"),
    ('Passed', "Wonderful! You and your team have grown together like ivy and oak.\\pLet me take care of your POKéMON.", "Wunderbar! Du und dein Team, ihr seid zusammengewachsen wie Efeu und Eiche.\\pLass mich deine POKéMON versorgen."),
    ('Follow', "The way is open: my two TANGELA are leaving the entrance in the EAST right now.\\pI'll go ahead. Meet me in the BLOSSOM WOODS!", "Der Weg ist frei: Meine beiden TANGELA geben gerade den Eingang im OSTEN frei.\\pIch gehe schon vor. Wir treffen uns im BLÜTENWALD!"),
    ('KeptEgg', "Good to see you! I've been looking after something for you: the egg LILLIGANT has left. It belongs to you!", "Schön, dass du da bist! Ich habe auf etwas für dich aufgepasst: das Ei, das DRESSELLA zurückgelassen hat. Es gehört dir!"),
    ('Mist', "Quick, close the door! The mist out there… One of my TANGELA lay down in it and began to snore.\\pBut you're still on your feet! It's the scent of the offering that protects you. Look for SERICA at the WELL. I'll heal your team until then.",
     "Schnell, Tür zu! Dieser Nebel da draußen… Eins meiner TANGELA hat sich hineingelegt und gleich geschnarcht.\\pAber du bist noch auf den Beinen! Der Duft der Opfergabe schützt dich. Such SERICA am BRUNNEN. Ich heile noch schnell dein Team."),
    ('Later', "LILLIGANT still dances through the woods at dawn. I think it's thinking of you.\\pThe GYM in the village has opened again, by the way. SERICA only lets in who has passed my trial. And now hold still, I'll heal your team.",
     "DRESSELLA tanzt noch immer jeden Morgen durch den Wald. Ich glaube, es denkt an dich.\\pÜbrigens: Die ARENA im Dorf hat wieder geöffnet. SERICA lässt nur hinein, wer meine Prüfung bestanden hat. Und jetzt stillhalten, ich heile dein Team."),
])


# ------------------------------------------------------------------ the BLOSSOM WOODS

def woods(R):
    ax, ay = mw.ALTAR
    hx, hy = mw.HONEY_TREE
    F = mw.TRIAL_FIGHTERS
    face = {(1, 0): 'FACE_RIGHT', (-1, 0): 'FACE_LEFT'}
    x0, y0 = mw.MAPS[WOODS][:2]
    combee = ['LOCALID_TRIAL_COMBEE_%d' % i for i in (1, 2, 3)]
    R.outdoor(WOODS, [
        obj('SILVAN', 140, 27, 'FACE_LEFT', '@Silvan', 'FLAG_TEMP_HIDE_SILVAN', S),
        obj('SILVAN', ax + 1, ay + 8, 'FACE_UP', '0x0', 'FLAG_TEMP_HIDE_SILVAN_ALTAR', SA),
        R.mon('SPECIES_LILLIGANT'[8:], ax + 1, ay - 1, 'FACE_DOWN', '0x0', local=TOTEM, flag='FLAG_TEMP_HIDE_TOTEM'),
        obj('TM_TOTEM_EGG', ax + 1, ay, 'FACE_DOWN', '0x0', 'FLAG_TEMP_HIDE_EGG', EGG)] + [
        R.fighter(g, *F[n][0], face[F[n][1]], '@' + n, F[n][2]) for n, g in (('Flora', 'WOMAN_2'), ('Till', 'BUG_CATCHER'), ('Runa', 'PICNICKER'))] + [
        R.mon('COMBEE', x, y, m, '@Combee', local=l, flag='FLAG_TEMP_HIDE_COMBEE') for (x, y, m), l in zip(((hx - 1, hy + 3, 'FACE_RIGHT'), (hx + 2, hy + 3, 'FACE_LEFT'), (hx + 1, hy + 4, 'WALK_IN_PLACE_DOWN')), combee)] + [
        R.mon('ODDISH', 164, 26, 'LOOK_AROUND', '@Oddish1', local='LOCALID_TRIAL_ODDISH_1', flag='FLAG_TEMP_HIDE_ODDISH_1'),
        R.mon('ODDISH', 180, 18, 'LOOK_AROUND', '@Oddish2', local='LOCALID_TRIAL_ODDISH_2', flag='FLAG_TEMP_HIDE_ODDISH_2'),
        R.mon('ODDISH', 146, 14, 'LOOK_AROUND', '@Oddish3', local='LOCALID_TRIAL_ODDISH_3', flag='FLAG_TEMP_HIDE_ODDISH_3'),
        ball(178, 15, 'ITEM_SUPER_POTION', 'FLAG_ITEM_TRIAL_SUPER_POTION'), ball(170, 43, 'ITEM_FRIEND_BALL', 'FLAG_ITEM_TRIAL_FRIEND_BALL')], [
        sign(*mw.SIGNS['trial'], '@SignTrial'), sign(*mw.SIGNS['recipe'], '@SignRecipe'), sign(*mw.STUMP, '@Stump'), sign(*mw.NETTLE, '@Nettle'),
        sign(*mw.LILIES[0], '@DryLily'), sign(*mw.LILIES[1], '@DryLily'), sign(*mw.LILIES[2], '@DewLily'),
        sign(*mw.FUNGI[0], '@RedFungi'), sign(*mw.FUNGI[1], '@GoldFungi'), sign(*mw.FUNGI[2], '@Glowcap')] +
        R.many([(hx, hy + 1), (hx + 1, hy + 1), (hx, hy + 2), (hx + 1, hy + 2)], '@HoneyTree') +
        [dict(sign(ax + i, ay + 1, '@Altar'), player_facing_dir='BG_EVENT_PLAYER_FACING_NORTH') for i in range(3)],
        coords=[dict(type='trigger', x=138, y=28 + i, elevation=3, var='VAR_CORALIA_TRIAL', var_value='1', script='@Arrive%d' % i) for i in (0, 1)] +
        [dict(type='trigger', x=137, y=28 + i, elevation=3, var='VAR_CORALIA_TRIAL', var_value=str(v), script='@Leave') for i in (0, 1) for v in (2, 3)],
        section='MAPSEC_BLOSSOM_WOODS', music='MUS_TM_BLOSSOM_WOODS')
    missing = ''.join('\tcall_if_unset FLAG_TRIAL_%s, @@_EventScript_CountMissing\n' % p[0] for p in PARTS[:6])
    pushes = ''.join('\tcall_if_le VAR_0x8009, %d, @@_EventScript_Push%s\n' % (i, p[0]) for i, p in enumerate(PARTS[:6]))
    code = r'''
@@_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, @@_OnTransition
	.byte 0

@@_OnTransition:
	setflag FLAG_TEMP_HIDE_SILVAN_ALTAR
	setflag FLAG_TEMP_HIDE_TOTEM
	setflag FLAG_TEMP_HIDE_ODDISH_1
	setflag FLAG_TEMP_HIDE_ODDISH_2
	setflag FLAG_TEMP_HIDE_ODDISH_3
	setflag FLAG_TEMP_HIDE_EGG
	call_if_unset FLAG_TRIAL_MINT, @@_EventScript_ShowOddish
	call_if_set FLAG_TRIAL_HONEY, @@_EventScript_HideCombee
	call_if_eq VAR_CORALIA_TRIAL, 2, @@_EventScript_StayHere
	call_if_eq VAR_CORALIA_TRIAL, 3, @@_EventScript_StayHere
	call_if_ge VAR_CORALIA_TRIAL, 4, @@_EventScript_TrialOver
	end

@ who loses a battle during the trial wakes up next to SILVAN, not in the village
@@_EventScript_StayHere::
	setrespawn HEAL_LOCATION_BLOSSOM_WOODS
	return

@@_EventScript_ShowOddish::
	clearflag FLAG_TEMP_HIDE_ODDISH_1
	return

@@_EventScript_HideCombee::
	setflag FLAG_TEMP_HIDE_COMBEE
	return

@@_EventScript_TrialOver::
	setflag FLAG_TEMP_HIDE_SILVAN
	setflag FLAG_TEMP_HIDE_ODDISH_1
	setflag FLAG_TEMP_HIDE_COMBEE
	return

@ ---------------------------------------------------------------- the task

@@_EventScript_Arrive0::
	lockall
''' + move(S, 'walk_down', LEFT) + WAIT + r'''	goto @@_EventScript_Explain
	end

@@_EventScript_Arrive1::
	lockall
''' + move(S, 'walk_down', 'walk_down', LEFT) + WAIT + r'''	goto @@_EventScript_Explain
	end

@@_EventScript_Explain::
''' + move(ME, RIGHT) + WAIT + '	goto_if_set FLAG_TRIAL_RESTARTED, @@_EventScript_ExplainAgain\n' + say('SILVAN', 'Here', 'Task') + r'''	goto @@_EventScript_Basket
	end

@@_EventScript_ExplainAgain::
''' + say('SILVAN', 'Again') + r'''@@_EventScript_Basket::
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message @@_Text_GotBasket
	waitmessage
	waitfanfare
''' + say('SILVAN', 'Rhyme0', 'Rhyme', 'Advice') + r'''	closemessage
	setvar VAR_CORALIA_TRIAL, 2
	setrespawn HEAL_LOCATION_BLOSSOM_WOODS
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8005, 20, @@_EventScript_SilvanAside0
	call_if_eq VAR_0x8005, 21, @@_EventScript_SilvanAside1
	releaseall
	end

@@_EventScript_SilvanAside0::
''' + move(S, 'walk_up', LEFT) + WAIT + '\treturn\n\n@@_EventScript_SilvanAside1::\n' + move(S, 'walk_up', 'walk_up', LEFT) + WAIT + r'''	return

@ ---------------------------------------------------------------- nobody just walks out of the trial

@@_EventScript_Leave::
	lockall
''' + move(ME, 'walk_in_place_faster_right') + WAIT + r'''	setspeaker SP_NAME_SILVAN
	msgbox @@_Text_LeaveAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, @@_EventScript_LeaveNow
''' + say('SILVAN', 'LeaveNo') + '	closemessage\n' + move(ME, 'walk_right') + WAIT + r'''	releaseall
	end

@@_EventScript_LeaveNow::
''' + say('SILVAN', 'LeaveYes') + r'''	closemessage
	special Tourmaline_ResetTrial
	warp MAP_MOSSGROVE, 37, 20
	waitstate
	releaseall
	end

@@_EventScript_Silvan::
	lock
	faceplayer
	goto_if_eq VAR_CORALIA_TRIAL, 3, @@_EventScript_SilvanReady
	special Tourmaline_BufferTrialBasket
	msgbox gStringVar4, MSGBOX_DEFAULT
	setspeaker SP_NAME_SILVAN
	msgbox @@_Text_AskRhyme, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, @@_EventScript_SayRhyme
''' + say('SILVAN', 'Heals') + HEAL_HERE + r'''	release
	end

@@_EventScript_SayRhyme::
''' + say('SILVAN', 'Rhyme', 'Hints') + r'''	return

@@_EventScript_SilvanReady::
''' + say('SILVAN', 'Ready') + HEAL_HERE + r'''	release
	end

@@_EventScript_CountMissing::
	addvar VAR_0x8008, 1
	return

@@_EventScript_CheckBasket::
	setvar VAR_0x8008, 0
''' + missing + r'''	goto_if_ne VAR_0x8008, 0, Common_EventScript_NopReturn
	msgbox @@_Text_BasketFull, MSGBOX_DEFAULT
	return
''' + ''.join(got(i) for i in range(8)) + r'''
@ ---------------------------------------------------------------- the ingredients: found, ...

@@_EventScript_DewLily::
	lockall
	goto_if_ge VAR_CORALIA_TRIAL, 4, @@_EventScript_LilyEmpty
	goto_if_set FLAG_TRIAL_DEW, @@_EventScript_LilyEmpty
	msgbox @@_Text_DewLily, MSGBOX_DEFAULT
	call @@_EventScript_GotDEW
	releaseall
	end

@@_EventScript_LilyEmpty::
@@_EventScript_DryLily::
	lockall
	msgbox @@_Text_DryLily, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_Glowcap::
	lockall
	goto_if_ge VAR_CORALIA_TRIAL, 4, @@_EventScript_GlowcapRest
	goto_if_set FLAG_TRIAL_GLOWCAP, @@_EventScript_GlowcapRest
	msgbox @@_Text_Glowcap, MSGBOX_DEFAULT
	call @@_EventScript_GotGLOWCAP
	releaseall
	end

@@_EventScript_GlowcapRest::
	msgbox @@_Text_GlowcapRest, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_Stump::
	lockall
	goto_if_ge VAR_CORALIA_TRIAL, 4, @@_EventScript_StumpEmpty
	goto_if_set FLAG_TRIAL_ROOT, @@_EventScript_StumpEmpty
	msgbox @@_Text_Stump, MSGBOX_DEFAULT
	call @@_EventScript_GotROOT
	releaseall
	end

@@_EventScript_StumpEmpty::
	msgbox @@_Text_StumpEmpty, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_Nettle::
	lockall
	goto_if_ge VAR_CORALIA_TRIAL, 4, @@_EventScript_NettleEmpty
	goto_if_set FLAG_TRIAL_NETTLE, @@_EventScript_NettleEmpty
	msgbox @@_Text_Nettle, MSGBOX_DEFAULT
	call @@_EventScript_GotNETTLE
	releaseall
	end

@@_EventScript_NettleEmpty::
	msgbox @@_Text_NettleEmpty, MSGBOX_DEFAULT
	releaseall
	end

@ ... guarded by POKéMON, ...
''' + ambush('RedFungi', 'SHROOMISH') + ambush('GoldFungi', 'FOONGUS') + r'''
@@_EventScript_HoneyTree::
@@_EventScript_Combee::
	lockall
	goto_if_ge VAR_CORALIA_TRIAL, 4, @@_EventScript_HoneyTreeEmpty
	goto_if_set FLAG_TRIAL_HONEY, @@_EventScript_HoneyTreeEmpty
	playmoncry SPECIES_COMBEE, CRY_MODE_ENCOUNTER
	msgbox @@_Text_Combee, MSGBOX_YESNO
	waitmoncry
	goto_if_eq VAR_RESULT, NO, @@_EventScript_LeaveCombee
	closemessage
	setwildbattle SPECIES_COMBEE, 12, ITEM_HONEY
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, @@_EventScript_CombeeBeaten
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, @@_EventScript_CombeeBeaten
@@_EventScript_LeaveCombee::
	releaseall
	end

@@_EventScript_CombeeBeaten::
	lockall
	msgbox @@_Text_CombeeBeaten, MSGBOX_DEFAULT
	call @@_EventScript_GotHONEY
	closemessage
	fadescreen FADE_TO_BLACK
''' + ''.join('\tremoveobject %s\n' % c for c in combee) + r'''	setflag FLAG_TEMP_HIDE_COMBEE
	fadescreen FADE_FROM_BLACK
	releaseall
	end

@@_EventScript_HoneyTreeEmpty::
	msgbox @@_Text_HoneyTreeEmpty, MSGBOX_DEFAULT
	releaseall
	end

@ ... carried away by an ODDISH that wants to be chased ...
''' + ''.join(r'''
@@_EventScript_Oddish%(n)d::
	lock
	faceplayer
	playmoncry SPECIES_ODDISH, CRY_MODE_NORMAL
	msgbox @@_Text_Oddish%(n)d, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_FLEE
%(m)s	removeobject LOCALID_TRIAL_ODDISH_%(n)d
	setflag FLAG_TEMP_HIDE_ODDISH_%(n)d
	clearflag FLAG_TEMP_HIDE_ODDISH_%(k)d
	release
	end
''' % dict(n=n, k=n + 1, m=move('LOCALID_TRIAL_ODDISH_%d' % n, 'jump_in_place_' + way, *['walk_fast_' + way] * 4) + WAIT) for n, way in ((1, 'right'), (2, 'up'))) + r'''
@@_EventScript_Oddish3::
	lock
	faceplayer
	playmoncry SPECIES_ODDISH, CRY_MODE_NORMAL
	msgbox @@_Text_Oddish3, MSGBOX_DEFAULT
	waitmoncry
	call_if_unset FLAG_TRIAL_MINT, @@_EventScript_GotMINT
	msgbox @@_Text_OddishHappy, MSGBOX_DEFAULT
	release
	end

@ ... and won from TRAINERS
''' + gives('Flora', 'FLORA', 'PETAL') + gives('Till', 'TILL', 'RESIN') + R.battle('Runa', 'RUNA') + R.read('SignTrial') + r'''
@@_EventScript_SignRecipe::
	lockall
	msgbox @@_Text_SignRecipe, MSGBOX_DEFAULT
	msgbox @@_Text_Rhyme, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- the altar

@@_EventScript_Altar::
	lockall
	goto_if_ge VAR_CORALIA_TRIAL, 4, @@_EventScript_AltarDone
	goto_if_eq VAR_CORALIA_TRIAL, 3, @@_EventScript_CallAgain
	setvar VAR_0x8008, 0
''' + missing + r'''	goto_if_ne VAR_0x8008, 0, @@_EventScript_AltarMissing
	msgbox @@_Text_AltarAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_AltarLeave
@@_EventScript_Brew::
	setvar VAR_0x8009, 0
@@_EventScript_NextPart::
	message @@_Text_WhatNext
	waitmessage
''' + pushes + r'''	call_if_set FLAG_TRIAL_NETTLE, @@_EventScript_PushNETTLE
	call_if_set FLAG_TRIAL_ROOT, @@_EventScript_PushROOT
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, @@_EventScript_AltarLeave
	goto_if_ne VAR_RESULT, VAR_0x8009, @@_EventScript_WrongPart
	addvar VAR_0x8009, 1
	playse SE_PUDDLE
	call_if_eq VAR_0x8009, 1, @@_EventScript_Step1
	call_if_eq VAR_0x8009, 2, @@_EventScript_Step2
	call_if_eq VAR_0x8009, 3, @@_EventScript_Step3
	call_if_eq VAR_0x8009, 4, @@_EventScript_Step4
	call_if_eq VAR_0x8009, 5, @@_EventScript_Step5
	goto_if_lt VAR_0x8009, 6, @@_EventScript_NextPart
	msgbox @@_Text_Step6, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_OBTAIN_TMHM
	waitfanfare
	setvar VAR_CORALIA_TRIAL, 3
	msgbox @@_Text_ScentHeals, MSGBOX_DEFAULT
''' + HEAL_HERE + r'''	goto @@_EventScript_TotemComes
	end
''' + ''.join('\n@@_EventScript_Step%d::\n\tmsgbox @@_Text_Step%d, MSGBOX_DEFAULT\n\treturn\n' % (i, i) for i in range(1, 6)) + \
        ''.join('\n@@_EventScript_Push%s::\n\tdynmultipush @@_Text_Name%s, %d\n\treturn\n' % (p[0], p[0], i) for i, p in enumerate(PARTS)) + r'''
@@_EventScript_WrongPart::
	playse SE_FAILURE
	msgbox @@_Text_WrongPart, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, @@_EventScript_Brew
@@_EventScript_AltarLeave::
	closemessage
	releaseall
	end

@@_EventScript_AltarMissing::
	msgbox @@_Text_AltarMissing, MSGBOX_DEFAULT
	special Tourmaline_BufferTrialBasket
	msgbox gStringVar4, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_AltarDone::
	msgbox @@_Text_AltarDone, MSGBOX_DEFAULT
	releaseall
	end

@@_EventScript_CallAgain::
	msgbox @@_Text_CallAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, @@_EventScript_AltarLeave
	goto @@_EventScript_TotemComes
	end

@ The scent rises, the earth trembles, petals gather behind the altar, and the totem leaps out of them
@@_EventScript_TotemComes::
	closemessage
	getplayerxy VAR_0x8006, VAR_0x8007
	call_if_eq VAR_0x8006, %(l)d, @@_EventScript_StepRight
	call_if_eq VAR_0x8006, %(r)d, @@_EventScript_StepLeft
	fadeoutbgm 1
	delay 20
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 4
	playse SE_M_EARTHQUAKE
	special ShakeCamera
	waitstate
	msgbox @@_Text_Rustling, MSGBOX_DEFAULT
	closemessage
	playse SE_M_PETAL_DANCE
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 28
	special Tourmaline_TrialPetals
	waitstate
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	clearflag FLAG_TEMP_HIDE_TOTEM
	addobject LOCALID_TRIAL_TOTEM
	delay 10
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 36
	special Tourmaline_TrialPetals
	fadescreen FADE_FROM_WHITE
''' % dict(l=ax - x0, r=ax + 2 - x0) + move(TOTEM, *[t for _ in range(3) for t in (LEFT, UP, RIGHT, DOWN)]) + WAIT + r'''	playse SE_LEDGE
''' + move(TOTEM, 'jump_2_down') + WAIT + r'''	playmoncry SPECIES_LILLIGANT, CRY_MODE_ENCOUNTER
	message @@_Text_TotemAppears
	waitmessage
	waitmoncry
	waitbuttonpress
	closemessage
	setvar VAR_0x8004, TOTEM_LILLIGANT
	special Tourmaline_StartTotemBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishTotem
	goto_if_eq VAR_RESULT, FALSE, @@_EventScript_TotemLost
	lockall
	setvar VAR_CORALIA_TRIAL, 4
	setrespawn HEAL_LOCATION_MOSSGROVE
	setflag FLAG_TEMP_HIDE_SILVAN
	removeobject LOCALID_TRIAL_SILVAN
	playmoncry SPECIES_LILLIGANT, CRY_MODE_NORMAL
	msgbox @@_Text_TotemBeaten, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	clearflag FLAG_TEMP_HIDE_EGG
	addobject LOCALID_TRIAL_EGG
	call @@_EventScript_TotemLeaves
	clearflag FLAG_TEMP_HIDE_SILVAN_ALTAR
	addobject LOCALID_TRIAL_SILVAN_ALTAR
''' + move(SA, *['walk_up'] * 5) + move(ME, 'delay_16', 'delay_16', 'delay_16', DOWN) + WAIT + say('SILVAN', 'YouDidIt') + r'''	closemessage
	giveitem ITEM_LEAF_STONE
	closemessage
''' + say('SILVAN', 'BasketBack') + r'''	closemessage
	playse SE_RG_BAG_POCKET
	special Tourmaline_EndTrial
	msgbox @@_Text_BasketGone, MSGBOX_DEFAULT
	closemessage
	applymovement ''' + SA + r''', Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
''' + move(ME, UP) + WAIT + say('SILVAN', 'AnEgg') + r'''	closemessage
	playse SE_BIKE_HOP
''' + move(EGG, 'jump_in_place_down') + WAIT + r'''	msgbox @@_Text_EggMoves, MSGBOX_DEFAULT
	closemessage
	removeobject LOCALID_TRIAL_EGG
	setflag FLAG_TEMP_HIDE_EGG
	call Mossgrove_TrialWoods_EventScript_GetEgg
''' + move(ME, DOWN) + WAIT + say('SILVAN', 'EggGift', 'Farewell') + r'''	closemessage
''' + move(SA, *['walk_down'] * 6) + WAIT + r'''	removeobject LOCALID_TRIAL_SILVAN_ALTAR
	setflag FLAG_TEMP_HIDE_SILVAN_ALTAR
	releaseall
	end

@ the egg that the totem has left; SILVAN keeps it as long as there is no room for it (also called in his house)
@@_EventScript_GetEgg::
	special Tourmaline_GiveTotemEgg
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, @@_EventScript_EggNoRoom
	setflag FLAG_RECEIVED_TOTEM_EGG
	playfanfare MUS_OBTAIN_ITEM
	message @@_Text_GotEgg
	waitmessage
	waitfanfare
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Common_EventScript_NopReturn
	msgbox @@_Text_EggToPC, MSGBOX_DEFAULT
	return

@@_EventScript_EggNoRoom::
	setspeaker SP_NAME_SILVAN
	msgbox @@_Text_EggNoRoom, MSGBOX_DEFAULT
	return

@@_EventScript_TotemLost::
	lockall
	msgbox @@_Text_TotemLost, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	call @@_EventScript_TotemLeaves
	releaseall
	end

@@_EventScript_TotemLeaves::
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 60
	playse SE_M_PETAL_DANCE
	special Tourmaline_TrialPetals
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_TRIAL_TOTEM
	setflag FLAG_TEMP_HIDE_TOTEM
	fadescreen FADE_FROM_WHITE
	fadeinbgm 1
	delay 30
	return

@@_EventScript_StepRight::
''' + move(ME, 'walk_right', UP) + WAIT + '\treturn\n\n@@_EventScript_StepLeft::\n' + move(ME, 'walk_left', UP) + WAIT + '\treturn\n' + movements() + \
        ''.join('\n@@_Text_Name%s:\n\t.string "{TM_DE}%s$%s$"\n' % p for p in PARTS)
    write_scripts(WOODS, code, TEXTS)


TEXTS = [
    ('Here', "There you are! Welcome to the BLOSSOM WOODS. Take a deep breath… Doesn't it smell wonderful?\\pThe TOTEM of these woods is LILLIGANT, the queen of the flowers. But it is shy. It only comes if it is called with the right scent.",
     "Da bist du ja! Willkommen im BLÜTENWALD. Atme tief ein… Duftet es nicht herrlich?\\pDas TOTEM dieses Waldes ist DRESSELLA, die Königin der Blumen. Aber es ist scheu. Es kommt nur, wenn man es mit dem richtigen Duft ruft."),
    ('Task', "That's your trial: find SIX ingredients and put them into the bowl on the altar in the north, in the right order.\\pSome grow here, some belong to POKéMON, and some are in the pockets of TRAINERS. Take this for them!",
     "Das ist deine Prüfung: Finde SECHS Zutaten und leg sie im Norden in die Schale auf dem ALTAR, und zwar in der richtigen Reihenfolge.\\pManche wachsen hier, manche gehören POKéMON, und manche stecken in den Taschen von TRAINERN. Nimm das hier dafür!"),
    ('Again', "There you are again! The woods have come to rest, and everything grows in its old place.\\pA new try, a new BASKET. You already know how it works!",
     "Da bist du ja wieder! Der Wald ist zur Ruhe gekommen, und alles wächst wieder an seinem Platz.\\pNeuer Versuch, neuer KORB. Wie es geht, weißt du ja schon!"),
    ('LeaveAsk', "Wait! During the trial, nobody may leave the BLOSSOM WOODS.\\pIf you go now, you have to give me back the BASKET with all the ingredients, and the trial starts again from the beginning. Do you really want to leave?",
     "Halt! Während der Prüfung darf niemand den BLÜTENWALD verlassen.\\pGehst du jetzt, musst du mir den KORB mit allen Zutaten zurückgeben, und die Prüfung beginnt noch mal ganz von vorn. Möchtest du wirklich gehen?"),
    ('LeaveNo', "Good! LILLIGANT likes people who don't give up.", "Gut so! DRESSELLA mag Leute, die nicht aufgeben."),
    ('LeaveYes', "All right. I'll take the BASKET and put everything back where it belongs.\\pCome back when you're ready. I'll wait here!", "In Ordnung. Ich nehme den KORB und bringe alles wieder dorthin, wo es hingehört.\\pKomm wieder, wenn du bereit bist. Ich warte hier!"),
    ('GotBasket', "{PLAYER} received the BASKET!", "{PLAYER} erhält den KORB!"),
    ('Rhyme0', "And now listen carefully. This old rhyme tells you what you need, and in which order:", "Und jetzt hör gut zu. Dieser alte Spruch verrät dir, was du brauchst und in welcher Reihenfolge:"),
    ('Rhyme', "“First comes the DEW, so clear and bright, then stir the GLOWCAP's gentle light.\\p“The HONEY's sweet, the RESIN binds, the MINT awakens sleepy minds.\\p“The SUN PETAL goes last of all and lets the TOTEM hear your call.”",
     "“Zuerst der MORGENTAU, ganz rein, dann rühr den LEUCHTPILZ mit hinein.\\p“Der HONIG süßt, das HARZ hält fest, die MINZE weckt, was schlafen lässt.\\p“Die SONNENBLÜTE kommt zum Schluss und schickt dem TOTEM einen Gruß.”"),
    ('Advice', "Not everything that grows here belongs in the bowl. So look closely!\\pI'll stay here. Come to me if you want to hear the rhyme again or if your team needs a rest.",
     "Nicht alles, was hier wächst, gehört in die Schale. Also schau genau hin!\\pIch bleibe hier. Komm zu mir, wenn du den Spruch noch einmal hören willst oder dein Team eine Pause braucht."),
    ('AskRhyme', "Shall I tell you the rhyme again, and where to look?", "Soll ich dir den Spruch noch einmal sagen und wo du suchen kannst?"),
    ('Hints', "The DEW lies in a lily at the pond in the south east. The GLOWCAP grows in the clearing in the south.\\pThe HONEY hangs in the tree in the north west. An ODDISH in the middle of the woods loves the MINT.\\pAnd FLORA at the pond and TILL in the north east only give something away if you beat them.",
     "Der TAU liegt in einer Lilie am Teich im Südosten. Der LEUCHTPILZ wächst auf der Lichtung im Süden.\\pDer HONIG hängt im Baum im Nordwesten. Die MINZE liebt ein MYRAPLA mitten im Wald.\\pUnd FLORA am Teich und TILL im Nordosten geben nur etwas her, wenn du sie besiegst."),
    ('Heals', "And now a little rest for your team!", "Und jetzt eine kleine Pause für dein Team!"),
    ('Ready', "I can smell it from here! The offering is perfect.\\pGo to the ALTAR and call LILLIGANT. It fights with GRASS, and strong gusts of wind tear its aura open. I'll heal your team once more!",
     "Das riecht man ja bis hierher! Der Duft ist perfekt.\\pGeh zum ALTAR und ruf DRESSELLA. Es kämpft mit PFLANZEN-Attacken, und FLUG-Attacken reißen seine Aura auf. Ich heile noch einmal dein Team!"),
    ('BasketFull', "All six ingredients are in the BASKET! Now to the ALTAR in the north!", "Alle sechs Zutaten sind im KORB! Jetzt aber zum ALTAR im Norden!")] + [
    ('Got' + p[0], "{PLAYER} put the %s into the BASKET!" % p[1], "{PLAYER} legt %s in den KORB!" % a) for p, a in zip(PARTS, (
        'den MORGENTAU', 'den LEUCHTPILZ', 'den WALDHONIG', 'das GOLDHARZ', 'die TRAUMMINZE', 'die SONNENBLÜTE', 'die BRENNNESSEL', 'die BITTERWURZ'))] + [
    ('DewLily', "This lily stands in the shade. Clear MORNING DEW still sparkles in its blossom!", "Diese Lilie steht im Schatten. In ihrer Blüte glitzert noch klarer MORGENTAU!"),
    ('DryLily', "A white lily. The sun has dried it completely.", "Eine weiße Lilie. Die Sonne hat sie ganz ausgetrocknet."),
    ('Glowcap', "These mushrooms give off a soft blue light. They must be GLOWCAPS!", "Diese Pilze leuchten in sanftem Blau. Das müssen LEUCHTPILZE sein!"),
    ('GlowcapRest', "The other GLOWCAPS should go on glowing here.", "Die anderen LEUCHTPILZE sollen hier weiterleuchten."),
    ('RedFungi', "Red mushrooms. They don't glow. One of them is… blinking?", "Rote Pilze. Sie leuchten nicht. Einer davon… blinzelt?"),
    ('GoldFungi', "Golden mushrooms! Do they glow, or is that only the sun? You reach out your hand…", "Goldene Pilze! Leuchten sie, oder ist das nur die Sonne? Du streckst die Hand aus…"),
    ('Ambush', "Those aren't mushrooms at all!", "Das sind gar keine Pilze!"),
    ('Stump', "A gnarled root grows out of the stump. It smells very bitter.", "Aus dem Baumstumpf wächst eine knorrige Wurzel. Sie riecht furchtbar bitter."),
    ('StumpEmpty', "There's nothing left on the stump but moss.", "An dem Baumstumpf wächst nur noch Moos."),
    ('Nettle', "A bush full of nettles. Ouch! One leaf sticks to your sleeve.", "Ein Busch voller Brennnesseln. Autsch! Ein Blatt bleibt an deinem Ärmel hängen."),
    ('NettleEmpty', "Nettles. Once was enough.", "Brennnesseln. Einmal reicht."),
    ('Combee', "COMBEE: Bzzzz!\\pThe swarm is guarding the honey in the tree. Do you want to take on the strongest one?", "WADRIBIE: Bssssss!\\pDer Schwarm bewacht den Honig im Baum. Möchtest du gegen das stärkste antreten?"),
    ('CombeeBeaten', "The swarm is impressed! It leaves a piece of honeycomb for you.", "Der Schwarm ist beeindruckt! Er lässt dir ein Stück Honigwabe da."),
    ('HoneyTreeEmpty', "It smells sweet here. The COMBEE have flown on to the next flowers.", "Hier duftet es süß. Die WADRIBIE sind zu den nächsten Blumen weitergeflogen."),
    ('Oddish1', "ODDISH: Oddish!\\pIt has a sprig of mint in its mouth! It giggles and runs away to the EAST.", "MYRAPLA: Myra!\\pEs hat einen Zweig Minze im Mund! Es kichert und rennt nach OSTEN davon."),
    ('Oddish2', "ODDISH: Odd-odd-oddish!\\pIt wants to play tag! And off it goes, to the honey tree in the NORTH WEST.", "MYRAPLA: Myra-myra!\\pEs will Fangen spielen! Und schon flitzt es weiter, zum Honigbaum im NORDWESTEN."),
    ('Oddish3', "ODDISH: Oddiii…\\pIt's completely out of breath. You've won! It gives you its mint as a prize.", "MYRAPLA: Myraaa…\\pEs ist völlig außer Atem. Du hast gewonnen! Als Preis gibt es dir seine Minze."),
    ('OddishHappy', "ODDISH rubs against your leg. It's happy!", "MYRAPLA schmiegt sich an dein Bein. Es ist glücklich!"),
    ('FloraIntro', "You're looking for something bright and yellow, aren't you? You'll have to earn it!", "Du suchst etwas Gelbes, das leuchtet, nicht wahr? Das musst du dir verdienen!"),
    ('FloraDefeat', "My garden is wilting!", "Mein Garten welkt dahin!"),
    ('FloraGives', "You've got a green thumb for battles! Here, a petal of my most beautiful sunflower.", "Du hast ja einen grünen Daumen fürs Kämpfen! Hier, ein Blatt von meiner schönsten Sonnenblume."),
    ('FloraAfter', "The lilies here close when the sun shines on them. Only the one in the shade on the other side of the pond still has dew.", "Die Lilien hier trocknen in der Sonne aus. Nur die im Schatten am anderen Ufer hat noch Tau."),
    ('TillIntro', "I've found something golden! You'll only get it if you beat my bugs!", "Ich habe etwas Goldenes gefunden! Das kriegst du nur, wenn du meine Käfer besiegst!"),
    ('TillDefeat', "Squashed!", "Platt gemacht!"),
    ('TillGives', "A promise is a promise. This RESIN comes from the oldest tree in the woods. It sticks to everything!", "Versprochen ist versprochen. Dieses HARZ kommt vom ältesten Baum im Wald. Es klebt an allem!"),
    ('TillAfter', "My hand is still stuck to my net. Oh well.", "Meine Hand klebt immer noch am Kescher. Na ja."),
    ('RunaIntro', "Halt! The ALTAR lies ahead. I make sure that nobody wakes the TOTEM just for fun!", "Halt! Dort vorn liegt der ALTAR. Ich passe auf, dass niemand das TOTEM nur zum Spaß weckt!"),
    ('RunaDefeat', "You're serious about it!", "Du meinst es wirklich ernst!"),
    ('RunaAfter', "The rhyme is carved into the sign next to the ALTAR. If you mix something up, simply start again.", "Der Spruch steht auch auf dem Schild neben dem ALTAR. Wenn du etwas verwechselst, fang einfach noch mal an."),
    ('SignTrial', "BLOSSOM WOODS\\pPlace of the first totem trial\\pNORTH EAST: ALTAR\\pSOUTH EAST: POND", "BLÜTENWALD\\pOrt der ersten Totem-Prüfung\\pNORDOSTEN: ALTAR\\pSÜDOSTEN: TEICH"),
    ('SignRecipe', "An old rhyme is carved into the wood:", "In das Holz ist ein alter Spruch geschnitzt:"),
    ('AltarMissing', "An altar covered in moss, with an empty bowl on top.\\pSomething is still missing…", "Ein moosbedeckter Altar mit einer leeren Schale.\\pEs fehlt noch etwas…"),
    ('AltarAsk', "The bowl on the altar is empty. You have everything you need.\\pDo you want to put the ingredients in?", "Die Schale auf dem ALTAR ist leer. Du hast alles, was du brauchst.\\pMöchtest du die Zutaten hineingeben?"),
    ('WhatNext', "What goes into the bowl?", "Was kommt in die Schale?"),
    ('Step1', "Clear drops collect at the bottom of the bowl.", "Klare Tropfen sammeln sich am Boden der Schale."),
    ('Step2', "The water begins to glow!", "Das Wasser beginnt zu leuchten!"),
    ('Step3', "It smells sweet. A few leaves start to rustle.", "Es duftet süß. Ein paar Blätter fangen an zu rascheln."),
    ('Step4', "The brew turns thick and golden.", "Der Sud wird dickflüssig und golden."),
    ('Step5', "A fresh breeze blows through the clearing.", "Ein frischer Windhauch weht über die Lichtung."),
    ('Step6', "The petal melts like sunlight. The scent rises and fills the whole forest!", "Die Blüte schmilzt wie Sonnenlicht. Der Duft steigt auf und erfüllt den ganzen Wald!"),
    ('WrongPart', "Pffft! The brew hisses and turns grey. That was wrong!\\pLuckily, there's enough left in the BASKET. Start again?", "Pffft! Der Sud zischt und wird grau. Das war falsch!\\pZum Glück ist im KORB noch genug übrig. Noch mal von vorn?"),
    ('ScentHeals', "The scent gives your POKéMON new strength!", "Der Duft gibt deinen POKéMON neue Kraft!"),
    ('CallAgain', "The scent still hangs in the air.\\pDo you want to call the TOTEM POKéMON?", "Der Duft hängt noch immer in der Luft.\\pMöchtest du das TOTEM-POKéMON rufen?"),
    ('Rustling', "The ground trembles… Petals are flying in from everywhere!", "Der Boden bebt… Von überall her fliegen Blüten heran!"),
    ('TotemAppears', "TOTEM LILLIGANT dances out of the sea of blossoms and challenges you!", "TOTEM-DRESSELLA tanzt aus dem Blütenmeer und fordert dich heraus!"),
    ('TotemBeaten', "LILLIGANT curtsies to you. You have passed its trial!", "DRESSELLA macht einen Knicks vor dir. Du hast seine Prüfung bestanden!"),
    ('TotemLost', "LILLIGANT turns away and vanishes among the blossoms.\\pBut the scent still hangs in the air. It wraps your POKéMON and gives them new strength!", "DRESSELLA wendet sich ab und verschwindet zwischen den Blüten.\\pDoch der Duft hängt noch in der Luft. Er hüllt deine POKéMON ein und gibt ihnen neue Kraft!"),
    ('YouDidIt', "I saw everything! LILLIGANT hasn't danced like that for years!\\p{PLAYER}, you've passed the TRIAL OF THE GRASS! Please take this. It was lying among the petals.",
     "Ich habe alles gesehen! So hat DRESSELLA seit Jahren nicht mehr getanzt!\\p{PLAYER}, du hast die PFLANZEN-PRÜFUNG bestanden! Nimm das hier. Es lag zwischen den Blütenblättern."),
    ('BasketBack', "The BASKET and what is left of the ingredients stay here with me. The woods will need them for the next one who comes.", "Den KORB und die restlichen Zutaten bekomme ich zurück. Die braucht der Wald für den Nächsten, der kommt."),
    ('BasketGone', "{PLAYER} gave back the BASKET with all the ingredients.", "{PLAYER} gibt den KORB mit allen Zutaten zurück."),
    ('AnEgg', "Wait… There, in the bowl on the ALTAR! That's an EGG!\\pLILLIGANT has left it there. I've never seen it do that before!", "Warte… Da, in der Schale auf dem ALTAR! Das ist ja ein EI!\\pDRESSELLA hat es zurückgelassen. Das hat es noch nie getan!"),
    ('EggMoves', "The EGG wobbles. It glitters strangely in the light.", "Das EI wackelt. Es glitzert seltsam im Licht."),
    ('GotEgg', "{PLAYER} received the TOTEM's EGG!", "{PLAYER} erhält das EI des TOTEMS!"),
    ('EggToPC', "Your team is full. The EGG was sent to a BOX in the PC.", "Dein Team ist voll. Das EI wurde in eine BOX im PC geschickt."),
    ('EggNoRoom', "Oh, you have no room for it, neither in your team nor in your BOXES. I'll keep the EGG warm at my place. Come and get it!", "Oh, du hast ja gar keinen Platz, weder im Team noch in den BOXEN. Ich halte das EI bei mir zu Hause warm. Hol es dir dort ab!"),
    ('EggGift', "It has entrusted its child to you. Carry it with you, then it'll hatch some day. Something very special must be in there!", "Es hat dir sein Kind anvertraut. Trag es bei dir, dann schlüpft es eines Tages. Da steckt bestimmt etwas ganz Besonderes drin!"),
    ('Farewell', "And one more thing: SERICA, the LEADER of the GYM in MOSSGROVE, only opens her door to those who have passed this trial. So to you! She must be on her way home by now.\\pHm… Can you feel that? The wind from the village smells of nothing at all. How strange. I'm going home to close my shutters. You're always welcome at my place!",
     "Und noch etwas: SERICA, die LEITERIN der ARENA von MOOSHAIN, öffnet ihre Tür nur denen, die diese Prüfung bestanden haben. Also dir! Sie müsste schon auf dem Heimweg sein.\\pHm… Merkst du das? Der Wind vom Dorf her riecht nach gar nichts. Wie seltsam. Ich gehe nach Hause und mache die Läden zu. Bei mir bist du immer willkommen!"),
    ('AltarDone', "The bowl is empty. A single petal lies in it. It smells of summer.", "Die Schale ist leer. Nur ein einzelnes Blütenblatt liegt darin. Es duftet nach Sommer."),
]
GATE_SCRIPT = r'''
@ The woods in the east: two TANGELA of SILVAN block the way until he has been beaten
@@_EventScript_Tangela::
	lockall
	playmoncry SPECIES_TANGELA, CRY_MODE_NORMAL
	msgbox @@_Text_Tangela, MSGBOX_DEFAULT
	waitmoncry
	releaseall
	end

@@_EventScript_OpenWoods::
	setflag FLAG_TEMP_HIDE_TANGELA
	return
'''
GATE_TEXTS = [
    ('Tangela', "TANGELA: Tangel!\\pTheir vines are knotted across the whole way. Nobody gets through here!\\pA note hangs on them: “Trial closed. Please see SILVAN first, in the house in the SOUTH EAST.”",
     "TANGELA: Tang!\\pIhre Ranken sind quer über den ganzen Weg verknotet. Hier kommt niemand durch!\\pEin Zettel hängt daran: “Prüfung gesperrt. Bitte erst zu SILVAN, ins Haus ganz unten rechts im Dorf.”"),
    ('SignWoods', "EAST: BLOSSOM WOODS\\pPlace of the totem trial. Only with SILVAN's permission!", "OSTEN: BLÜTENWALD\\pOrt der Totem-Prüfung. Zutritt nur mit Erlaubnis von SILVAN!"),
    ('Sister', "SILVAN talks to plants. And the plants answer him!\\pHe lives in the house in the SOUTH EAST, right at the edge of the woods.", "SILVAN redet mit Pflanzen. Und die Pflanzen antworten ihm!\\pEr wohnt im Haus ganz unten rechts, direkt am Waldrand."),
    ('Father', "I look after the GYM's garden. Every morning there are new webs between the flowers. With dew on them, they look like jewellery!", "Ich kümmere mich um den Garten der ARENA. Jeden Morgen hängen neue Netze zwischen den Blumen. Mit Tau darauf sehen sie aus wie Schmuck!"),
]
