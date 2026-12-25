Mossgrove_Mart_MapScripts::
	.byte 0

Mossgrove_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Mossgrove_Mart_Clerk_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Mossgrove_Mart_Clerk_Items:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_NEST_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_ESCAPE_ROPE
	pokemartlistend

Mossgrove_Mart_EventScript_Camper::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_MOSSGROVE_REPEL, Mossgrove_Mart_EventScript_CamperAfter
	msgbox Mossgrove_Mart_Text_Camper, MSGBOX_DEFAULT
	giveitem ITEM_REPEL, 2
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MOSSGROVE_REPEL
	msgbox Mossgrove_Mart_Text_CamperAfter, MSGBOX_DEFAULT
	release
	end

Mossgrove_Mart_EventScript_CamperAfter::
	msgbox Mossgrove_Mart_Text_CamperAfter, MSGBOX_DEFAULT
	release
	end

Mossgrove_Mart_EventScript_Woman::
	msgbox Mossgrove_Mart_Text_Woman, MSGBOX_NPC
	end

Mossgrove_Mart_Text_Camper:
	tm_de 2205
	.string "I bought far too many of these. You\n"
	.string "can see the POKéMON on our isle\l"
	.string "anyway! Here, have some.$"

Mossgrove_Mart_Text_CamperAfter:
	tm_de 2206
	.string "Off the isle, most POKéMON hide in\n"
	.string "the grass. That's where a REPEL is\l"
	.string "worth its money.$"

Mossgrove_Mart_Text_Woman:
	tm_de 2207
	.string "NEST BALLS are made for young\n"
	.string "POKéMON. Just right for our woods!$"
