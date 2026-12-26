Palmera_House2_MapScripts::
	.byte 0

Palmera_House2_EventScript_Fisher::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_PALMERA_1, Palmera_House2_EventScript_FisherAfter
	msgbox Palmera_House2_Text_Fisher, MSGBOX_DEFAULT
	giveitem ITEM_SHELL_BELL, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_PALMERA_1
	msgbox Palmera_House2_Text_FisherAfter, MSGBOX_DEFAULT
	release
	end

Palmera_House2_EventScript_FisherAfter::
	msgbox Palmera_House2_Text_FisherAfter, MSGBOX_DEFAULT
	release
	end

Palmera_House2_EventScript_Crab::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CRABRAWLER, CRY_MODE_NORMAL
	msgbox Palmera_House2_Text_Crab, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Palmera_House2_Text_Fisher:
	tm_de 2926
	.string "You came from CORALIA ISLE, across\n"
	.string "the open sea? Respect!\p"
	.string "I made this out of the shells from\n"
	.string "my nets. It's for you!$"

Palmera_House2_Text_FisherAfter:
	tm_de 2927
	.string "If a POKéMON holds the SHELL BELL,\n"
	.string "it recovers a little whenever it\l"
	.string "lands a hit.$"

Palmera_House2_Text_Crab:
	tm_de 2925
	.string "CRABRAWLER: Krraa!\p"
	.string "It's shadow-boxing with the barrel.\n"
	.string "The barrel is winning.$"
