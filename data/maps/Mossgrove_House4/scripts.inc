Mossgrove_House4_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Mossgrove_House4_OnTransition
	.byte 0

@ While the trial is open, he waits in the woods
Mossgrove_House4_OnTransition:
	call_if_ge VAR_CORALIA_TRIAL, 1, Mossgrove_House4_EventScript_SilvanAway
	call_if_ge VAR_CORALIA_TRIAL, 4, Mossgrove_House4_EventScript_SilvanBack
	end

Mossgrove_House4_EventScript_SilvanAway::
	setflag FLAG_TEMP_HIDE_SILVAN
	return

Mossgrove_House4_EventScript_SilvanBack::
	clearflag FLAG_TEMP_HIDE_SILVAN
	return

Mossgrove_House4_EventScript_Silvan::
	lock
	faceplayer
	goto_if_ge VAR_CORALIA_TRIAL, 4, Mossgrove_House4_EventScript_SilvanLater
	goto_if_set FLAG_TRIAL_MET_SILVAN, Mossgrove_House4_EventScript_SilvanAsks
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_House4_Text_Welcome, MSGBOX_DEFAULT
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_House4_Text_Totems, MSGBOX_DEFAULT
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_House4_Text_TheTrial, MSGBOX_DEFAULT
	setflag FLAG_TRIAL_MET_SILVAN
Mossgrove_House4_EventScript_SilvanAsks::
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_House4_Text_Challenge, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Mossgrove_House4_EventScript_SilvanWaits
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_House4_Text_Begin, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_SILVAN, Mossgrove_House4_Text_Defeat
	lock
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_House4_Text_Passed, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_House4_Text_Follow, MSGBOX_DEFAULT
	closemessage
	setvar VAR_CORALIA_TRIAL, 1
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MOSSGROVE_SILVAN
	setflag FLAG_TEMP_HIDE_SILVAN
	playse SE_EXIT
	delay 30
	fadescreen FADE_FROM_BLACK
	release
	end

Mossgrove_House4_EventScript_SilvanWaits::
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_House4_Text_Waits, MSGBOX_DEFAULT
	release
	end

Mossgrove_House4_EventScript_SilvanLater::
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_House4_Text_Later, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	release
	end

Mossgrove_House4_Text_Welcome:
	tm_de 2289
	.string "Quiet… Do you hear that? The moss\n"
	.string "is growing.\p"
	.string "Ah, a visitor! And your POKéMON\n"
	.string "smell of sun and salt. I'm SILVAN.$"

Mossgrove_House4_Text_Totems:
	tm_de 2287
	.string "Do you know the TOTEM POKéMON?\p"
	.string "Some POKéMON watch over a whole\n"
	.string "forest or a whole lake. They are\l"
	.string "bigger and stronger than the\l"
	.string "others, and a glowing aura\l"
	.string "surrounds them.\p"
	.string "In battle, they call their friends\n"
	.string "for help. And no TOTEM lets itself\l"
	.string "be caught!$"

Mossgrove_House4_Text_TheTrial:
	tm_de 2286
	.string "A TOTEM only shows itself to those\n"
	.string "who pass its trial. I'm the keeper\l"
	.string "of the first one: the TRIAL OF THE\l"
	.string "GRASS.\p"
	.string "It takes place in the BLOSSOM\n"
	.string "WOODS, right to the east of the\l"
	.string "village. But I only let strong\l"
	.string "TRAINERS in there!$"

Mossgrove_House4_Text_Challenge:
	tm_de 2281
	.string "So first, you'll have to beat me\n"
	.string "and my GRASS POKéMON. Are you\l"
	.string "ready?$"

Mossgrove_House4_Text_Begin:
	tm_de 2280
	.string "Then let's see how deep your roots\n"
	.string "go!$"

Mossgrove_House4_Text_Waits:
	tm_de 2288
	.string "Take your time. A tree isn't in a\n"
	.string "hurry, either.$"

Mossgrove_House4_Text_Defeat:
	tm_de 2282
	.string "You've blown away all my leaves!$"

Mossgrove_House4_Text_Passed:
	tm_de 2285
	.string "Wonderful! You and your team have\n"
	.string "grown together like ivy and oak.\p"
	.string "Let me take care of your POKéMON.$"

Mossgrove_House4_Text_Follow:
	tm_de 2283
	.string "The way is open: my two TANGELA are\n"
	.string "leaving the entrance in the EAST\l"
	.string "right now.\p"
	.string "I'll go ahead. Meet me in the\n"
	.string "BLOSSOM WOODS!$"

Mossgrove_House4_Text_Later:
	tm_de 2284
	.string "LILLIGANT still dances through the\n"
	.string "woods at dawn. I think it's\l"
	.string "thinking of you.\p"
	.string "There are more TOTEM POKéMON in\n"
	.string "ETERNIA. Keep your eyes open! And\l"
	.string "now hold still, I'll heal your\l"
	.string "team.$"
