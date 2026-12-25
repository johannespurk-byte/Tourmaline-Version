CoraliaIsle_House3_MapScripts::
	.byte 0

CoraliaIsle_House3_EventScript_Giver::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_CORALIA_ISLE_CHARM, CoraliaIsle_House3_EventScript_After
	msgbox CoraliaIsle_House3_Text_Gift, MSGBOX_DEFAULT
	giveitem ITEM_SOOTHE_BELL, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_CORALIA_ISLE_CHARM
	msgbox CoraliaIsle_House3_Text_After, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_House3_EventScript_After::
	msgbox CoraliaIsle_House3_Text_After, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_House3_EventScript_Other::
	msgbox CoraliaIsle_House3_Text_Other, MSGBOX_NPC
	end

CoraliaIsle_House3_Text_Gift:
	tm_de 392
	.string "A bad dream? Then take this little\n"
	.string "bell with you. Its sound calms\l"
	.string "people and POKéMON alike.$"

CoraliaIsle_House3_Text_After:
	tm_de 391
	.string "Whoever is kind to POKéMON has\n"
	.string "nothing to fear in the dark.$"

CoraliaIsle_House3_Text_Other:
	tm_de 393
	.string "Your DAD taught me how to throw a\n"
	.string "ball! I always hit the lamp.$"
