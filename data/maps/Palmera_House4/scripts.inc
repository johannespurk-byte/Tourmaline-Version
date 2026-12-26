Palmera_House4_MapScripts::
	.byte 0

Palmera_House4_EventScript_Sage::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_PALMERA_2, Palmera_House4_EventScript_SageAfter
	msgbox Palmera_House4_Text_Sage, MSGBOX_DEFAULT
	giveitem ITEM_KINGS_ROCK, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_PALMERA_2
	msgbox Palmera_House4_Text_SageAfter, MSGBOX_DEFAULT
	release
	end

Palmera_House4_EventScript_SageAfter::
	msgbox Palmera_House4_Text_SageAfter, MSGBOX_DEFAULT
	release
	end

Palmera_House4_EventScript_Slowpoke::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	msgbox Palmera_House4_Text_Slowpoke, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Palmera_House4_Text_Sage:
	tm_de 2930
	.string "Can you hear that? No? That's just\n"
	.string "it. Silence!\p"
	.string "You young people are always in a\n"
	.string "hurry. Whoever goes slowly finds\l"
	.string "things like this one here. Take it!$"

Palmera_House4_Text_SageAfter:
	tm_de 2931
	.string "SLOWPOKE sat on that stone for a\n"
	.string "whole year. If it wears it while\l"
	.string "growing, something royal happens.$"

Palmera_House4_Text_Slowpoke:
	tm_de 2932
	.string "SLOWPOKE has been about to yawn\n"
	.string "since this morning.$"
