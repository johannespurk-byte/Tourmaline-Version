CoraliaIsle_House1_MapScripts::
	.byte 0

CoraliaIsle_House1_EventScript_Giver::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_CORALIA_ISLE_BERRIES, CoraliaIsle_House1_EventScript_After
	msgbox CoraliaIsle_House1_Text_Gift, MSGBOX_DEFAULT
	giveitem ITEM_ORAN_BERRY, 5
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_CORALIA_ISLE_BERRIES
	msgbox CoraliaIsle_House1_Text_After, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_House1_EventScript_After::
	msgbox CoraliaIsle_House1_Text_After, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_House1_EventScript_Other::
	msgbox CoraliaIsle_House1_Text_Other, MSGBOX_NPC
	end

CoraliaIsle_House1_Text_Gift:
	tm_de 418
	.string "Oh, {PLAYER}! You're setting out\n"
	.string "today, aren't you? I picked these\l"
	.string "for you.$"

CoraliaIsle_House1_Text_After:
	tm_de 417
	.string "If a POKéMON holds an ORAN BERRY,\n"
	.string "it eats it when it feels weak.$"

CoraliaIsle_House1_Text_Other:
	tm_de 419
	.string "Grandma says I may leave the isle\n"
	.string "when I'm as tall as the lighthouse!$"
