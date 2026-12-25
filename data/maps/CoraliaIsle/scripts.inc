CoraliaIsle_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_OnTransition
	.byte 0

CoraliaIsle_OnTransition:
	setflag FLAG_VISITED_CORALIA_ISLE
	call CoraliaIsle_EventScript_CheckRoutes
	end

@ VAR_CORALIA_ROUTES  0: saved on the old isle (see Tourmaline_LeaveOldIsland), 1: no POKéMON yet, 2: both routes are open
CoraliaIsle_EventScript_CheckRoutes::
	setvar VAR_CORALIA_ROUTES, 1
	call_if_set FLAG_SYS_POKEMON_GET, CoraliaIsle_EventScript_OpenRoutes
	return

CoraliaIsle_EventScript_OpenRoutes::
	setvar VAR_CORALIA_ROUTES, 2
	return

CoraliaIsle_EventScript_NotNorth::
	lockall
	msgbox CoraliaIsle_Text_NoPokemonYet, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_Down
	waitmovement 0
	releaseall
	end

CoraliaIsle_EventScript_NotEast::
	lockall
	msgbox CoraliaIsle_Text_NoPokemonYet, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_Left
	waitmovement 0
	releaseall
	end

CoraliaIsle_Movement_Down:
	walk_down
	step_end

CoraliaIsle_Movement_Left:
	walk_left
	step_end

CoraliaIsle_EventScript_Girl::
	msgbox CoraliaIsle_Text_Girl, MSGBOX_NPC
	end

CoraliaIsle_EventScript_Woman::
	msgbox CoraliaIsle_Text_Woman, MSGBOX_NPC
	end

CoraliaIsle_EventScript_Gardener::
	msgbox CoraliaIsle_Text_Gardener, MSGBOX_NPC
	end

CoraliaIsle_EventScript_Boy::
	msgbox CoraliaIsle_Text_Boy, MSGBOX_NPC
	end

CoraliaIsle_EventScript_Skitty::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
	msgbox CoraliaIsle_Text_Skitty, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_EventScript_SignVillage::
	msgbox CoraliaIsle_Text_SignVillage, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_SignTrail::
	msgbox CoraliaIsle_Text_SignTrail, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_SignCoast::
	msgbox CoraliaIsle_Text_SignCoast, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_Mailbox::
	msgbox CoraliaIsle_Text_Mailbox, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_Fountain::
	msgbox CoraliaIsle_Text_Fountain, MSGBOX_SIGN
	end

CoraliaIsle_Text_NoPokemonYet:
	tm_de 442
	.string "Something rustled in the tall grass\n"
	.string "ahead…\p"
	.string "It's too dangerous without a\n"
	.string "POKéMON! PROF. BIRCH in LITTLEROOT\l"
	.string "TOWN has one for you.\p"
	.string "The sailor waits at the pier in the\n"
	.string "south.$"

CoraliaIsle_Text_Girl:
	tm_de 440
	.string "SKITTY always chases its own tail!\n"
	.string "It has never caught it, though.$"

CoraliaIsle_Text_Skitty:
	tm_de 446
	.string "SKITTY: Meeow?$"

CoraliaIsle_Text_Woman:
	tm_de 447
	.string "Every house here has flowers at its\n"
	.string "windows. The whole village smells\l"
	.string "of them in summer!$"

CoraliaIsle_Text_Gardener:
	tm_de 439
	.string "We have a beach to the west and one\n"
	.string "to the south. At the southern one,\l"
	.string "they light a camp fire every\l"
	.string "evening!$"

CoraliaIsle_Text_Boy:
	tm_de 437
	.string "To the east, the path follows the\n"
	.string "coast to the lighthouse. To the\l"
	.string "north, it leads through the woods\l"
	.string "to MOSSGROVE.\p"
	.string "I've never made it that far. The\n"
	.string "TRAINERS on the way are too strong!$"

CoraliaIsle_Text_SignVillage:
	tm_de 445
	.string "CORALIA ISLE\p"
	.string "“Where the waves sing you to\n"
	.string "sleep.”$"

CoraliaIsle_Text_SignTrail:
	tm_de 444
	.string "NORTH: INLAND PATH to MOSSGROVE\p"
	.string "Wild POKéMON! Please take one of\n"
	.string "your own with you.$"

CoraliaIsle_Text_SignCoast:
	tm_de 443
	.string "EAST: LIGHTHOUSE WAY\p"
	.string "Wild POKéMON! Please take one of\n"
	.string "your own with you.$"

CoraliaIsle_Text_Mailbox:
	tm_de 441
	.string "{PLAYER}'s family$"

CoraliaIsle_Text_Fountain:
	tm_de 438
	.string "The water is crystal clear. Coins\n"
	.string "glitter at the bottom.\p"
	.string "People make a wish here.$"
