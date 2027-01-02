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
	.2byte ITEM_WISHING_PIECE
	pokemartlistend

Mossgrove_Mart_EventScript_TmSeller::
	lock
	faceplayer
	message Mossgrove_Mart_Text_TmSeller
	waitmessage
	pokemart Mossgrove_Mart_TmSeller_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Mossgrove_Mart_TmSeller_Items:
	.2byte ITEM_TM_WATER_PULSE
	.2byte ITEM_TM_ROAR
	.2byte ITEM_TM_SNOWSCAPE
	.2byte ITEM_TM_BULLET_SEED
	.2byte ITEM_TM_SUNNY_DAY
	.2byte ITEM_TM_TAUNT
	.2byte ITEM_TM_LIGHT_SCREEN
	.2byte ITEM_TM_PROTECT
	.2byte ITEM_TM_RAIN_DANCE
	.2byte ITEM_TM_DIG
	.2byte ITEM_TM_BRICK_BREAK
	.2byte ITEM_TM_SUBSTITUTE
	.2byte ITEM_TM_REFLECT
	.2byte ITEM_TM_SANDSTORM
	.2byte ITEM_TM_ROCK_TOMB
	.2byte ITEM_TM_AERIAL_ACE
	.2byte ITEM_TM_FACADE
	.2byte ITEM_TM_REST
	.2byte ITEM_TM_U_TURN
	.2byte ITEM_TM_FALSE_SWIPE
	.2byte ITEM_TM_VOLT_SWITCH
	.2byte ITEM_TM_THUNDER_WAVE
	.2byte ITEM_TM_WILL_O_WISP
	.2byte ITEM_TM_FROST_WISP
	.2byte ITEM_TM_ACROBATICS
	.2byte ITEM_TM_SHADOW_CLAW
	.2byte ITEM_TM_AGILITY
	.2byte ITEM_TM_HEX
	.2byte ITEM_TM_GRASS_KNOT
	.2byte ITEM_TM_FLIP_TURN
	.2byte ITEM_TM_TOXIC
	.2byte ITEM_TM_BODY_SLAM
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
	tm_de 1113
	.string "A barrel full of fresh berries.\n"
	.string "Your stomach growls.\p"
	.string "…The barrel growls back. Then it\n"
	.string "giggles.$"

Mossgrove_Mart_Text_Found:
	tm_de 1112
	.string "MISDREAVUS: Dreee-BOO!!\p"
	.string "Berries roll across the floor.\n"
	.string "Found!$"

Mossgrove_Mart_Text_NextRound:
	tm_de 1114
	.string "It licks juice from its necklace\n"
	.string "and disappears through the wall.\p"
	.string "The boy at the well knows the next\n"
	.string "rhyme!$"

Mossgrove_Mart_Text_TmSeller:
	tm_de 1116
	.string "TMs! One disc, and your whole team\n"
	.string "learns the trick. They never break,\l"
	.string "either!$"

Mossgrove_Mart_Text_Shelf:
	tm_de 1115
	.string "POKé BALLS, medicine and berry jam.\n"
	.string "All the shelves are made of\l"
	.string "windfallen wood.$"

Mossgrove_Mart_Text_Barrel:
	tm_de 1109
	.string "A barrel full of fresh berries.\n"
	.string "Your stomach growls.$"

Mossgrove_Mart_Text_Camper:
	tm_de 1110
	.string "I bought far too many of these. You\n"
	.string "can see the POKéMON on our isle\l"
	.string "anyway! Here, have some.$"

Mossgrove_Mart_Text_CamperAfter:
	tm_de 1111
	.string "Off the isle, most POKéMON hide in\n"
	.string "the grass. That's where a REPEL is\l"
	.string "worth its money.$"

Mossgrove_Mart_Text_Woman:
	tm_de 1117
	.string "NEST BALLS are made for young\n"
	.string "POKéMON. Just right for our woods!$"
