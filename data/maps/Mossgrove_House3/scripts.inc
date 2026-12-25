Mossgrove_House3_MapScripts::
	.byte 0

Mossgrove_House3_EventScript_Granny::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_MOSSGROVE_LEFTOVERS, Mossgrove_House3_EventScript_GrannyAfter
	msgbox Mossgrove_House3_Text_Granny, MSGBOX_DEFAULT
	giveitem ITEM_LEFTOVERS, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MOSSGROVE_LEFTOVERS
	msgbox Mossgrove_House3_Text_GrannyAfter, MSGBOX_DEFAULT
	release
	end

Mossgrove_House3_EventScript_GrannyAfter::
	msgbox Mossgrove_House3_Text_GrannyAfter, MSGBOX_DEFAULT
	release
	end

Mossgrove_House3_EventScript_Munchlax::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MUNCHLAX, CRY_MODE_NORMAL
	msgbox Mossgrove_House3_Text_Munchlax, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Mossgrove_House3_Text_Granny:
	tm_de 2408
	.string "Have you walked all the way from\n"
	.string "the coast? Oh dear, you must be\l"
	.string "starving!\p"
	.string "I've cooked for twelve, as always.\n"
	.string "Take the rest with you!$"

Mossgrove_House3_Text_GrannyAfter:
	tm_de 2409
	.string "If a POKéMON holds the LEFTOVERS,\n"
	.string "it nibbles at them during the whole\l"
	.string "battle.$"

Mossgrove_House3_Text_Munchlax:
	tm_de 2410
	.string "{TM_NAME}MUNCHLAX: Munch, munch!\p"
	.string "It looks at the LEFTOVERS with sad\n"
	.string "eyes.$"
