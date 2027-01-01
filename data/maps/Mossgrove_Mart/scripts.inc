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

Mossgrove_Mart_EventScript_Shelf::
	msgbox Mossgrove_Mart_Text_Shelf, MSGBOX_SIGN
	end

Mossgrove_Mart_EventScript_Barrel::
	lockall
	goto_if_eq VAR_QUEST_HIDE, 1, Mossgrove_Mart_EventScript_Found
	msgbox Mossgrove_Mart_Text_Barrel, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_Mart_EventScript_Found::
	msgbox Mossgrove_Mart_Text_Giggles, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MISDREAVUS, CRY_MODE_ENCOUNTER
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Mossgrove_Mart_Text_Found, MSGBOX_DEFAULT
	waitmoncry
	playse SE_SUCCESS
	setvar VAR_QUEST_HIDE, 2
	msgbox Mossgrove_Mart_Text_NextRound, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_Mart_Text_Giggles:
	tm_de 779
	.string "A barrel full of fresh berries.\n"
	.string "Your stomach growls.\p"
	.string "…The barrel growls back. Then it\n"
	.string "giggles.$"

Mossgrove_Mart_Text_Found:
	tm_de 778
	.string "MISDREAVUS: Dreee-BOO!!\p"
	.string "Berries roll across the floor.\n"
	.string "Found!$"

Mossgrove_Mart_Text_NextRound:
	tm_de 780
	.string "It licks juice from its necklace\n"
	.string "and disappears through the wall.\p"
	.string "The boy at the well knows the next\n"
	.string "rhyme!$"

Mossgrove_Mart_Text_Shelf:
	tm_de 781
	.string "POKé BALLS, medicine and berry jam.\n"
	.string "All the shelves are made of\l"
	.string "windfallen wood.$"

Mossgrove_Mart_Text_Barrel:
	tm_de 775
	.string "A barrel full of fresh berries.\n"
	.string "Your stomach growls.$"

Mossgrove_Mart_Text_Camper:
	tm_de 776
	.string "I bought far too many of these. You\n"
	.string "can see the POKéMON on our isle\l"
	.string "anyway! Here, have some.$"

Mossgrove_Mart_Text_CamperAfter:
	tm_de 777
	.string "Off the isle, most POKéMON hide in\n"
	.string "the grass. That's where a REPEL is\l"
	.string "worth its money.$"

Mossgrove_Mart_Text_Woman:
	tm_de 782
	.string "NEST BALLS are made for young\n"
	.string "POKéMON. Just right for our woods!$"
