CoraliaIsle_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CoraliaIsle_OnFrame
	.byte 0

CoraliaIsle_OnTransition:
	setflag FLAG_VISITED_CORALIA_ISLE
	call CoraliaIsle_EventScript_CheckRoutes
	call CoraliaIsle_Lab_EventScript_SetRivals
	end

CoraliaIsle_OnFrame:
	map_script_2 VAR_CORALIA_LAB, 0, CoraliaIsle_EventScript_LinneaCalls
	.2byte 0

CoraliaIsle_EventScript_LinneaCalls::
	call CoraliaIsle_Lab_EventScript_CheckOldGame
	goto_if_ne VAR_CORALIA_LAB, 0, CoraliaIsle_EventScript_NoScene
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 11, CoraliaIsle_EventScript_NotAtTheDoor
	goto_if_ne VAR_0x8005, 9, CoraliaIsle_EventScript_NotAtTheDoor
	lockall
	clearflag FLAG_TEMP_HIDE_LINNEA
	addobject LOCALID_CORALIA_LINNEA
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_ENCOUNTER_MAY, FALSE
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M0
	waitmovement 0
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_M1
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaGreets, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaCorvin, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaWay, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M2
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_M3
	waitmovement 0
	removeobject LOCALID_CORALIA_LINNEA
	setflag FLAG_TEMP_HIDE_LINNEA
	setvar VAR_CORALIA_LAB, 1
	fadedefaultbgm
	releaseall
	end

@ a game that was saved somewhere else in the village
CoraliaIsle_EventScript_NotAtTheDoor::
	setvar VAR_CORALIA_LAB, 1
CoraliaIsle_EventScript_NoScene::
	end

CoraliaIsle_Movement_M0:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	step_end

CoraliaIsle_Movement_M1:
	walk_in_place_faster_down
	step_end

CoraliaIsle_Movement_M2:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

CoraliaIsle_Movement_M3:
	delay_16
	delay_16
	walk_in_place_faster_right
	step_end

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

CoraliaIsle_EventScript_SignLab::
	msgbox CoraliaIsle_Text_SignLab, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_Mailbox::
	msgbox CoraliaIsle_Text_Mailbox, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_Fountain::
	msgbox CoraliaIsle_Text_Fountain, MSGBOX_SIGN
	end

CoraliaIsle_Text_LinneaGreets:
	tm_de 490
	.string "{PLAYER}! There you are! Did you\n"
	.string "oversleep again?\p"
	.string "Today's the big day! PROF. CEDAR\n"
	.string "came with the night boat and has\l"
	.string "opened the LAB!$"

CoraliaIsle_Text_LinneaCorvin:
	tm_de 489
	.string "There's a POKéMON for each of us:\n"
	.string "one for you, one for me… and one\l"
	.string "for CORVIN.\p"
	.string "I bet he's been standing at the\n"
	.string "door since sunrise!$"

CoraliaIsle_Text_LinneaWay:
	tm_de 491
	.string "The LAB is the white house with the\n"
	.string "dome, south of the fountain.\p"
	.string "Come on, the last one there is a\n"
	.string "SLOWPOKE!$"

CoraliaIsle_Text_SignLab:
	tm_de 495
	.string "PROF. CEDAR's LAB\p"
	.string "“Curious? Come in!”$"

CoraliaIsle_Text_NoPokemonYet:
	tm_de 493
	.string "Something rustled in the tall grass\n"
	.string "ahead…\p"
	.string "It's too dangerous without a\n"
	.string "POKéMON! PROF. CEDAR has one for\l"
	.string "you.\p"
	.string "The LAB is the white house with the\n"
	.string "dome, south of the fountain.$"

CoraliaIsle_Text_Girl:
	tm_de 488
	.string "SKITTY always chases its own tail!\n"
	.string "It has never caught it, though.$"

CoraliaIsle_Text_Skitty:
	tm_de 498
	.string "{TM_NAME}SKITTY: Meeow?$"

CoraliaIsle_Text_Woman:
	tm_de 499
	.string "Every house here has flowers at its\n"
	.string "windows. The whole village smells\l"
	.string "of them in summer!$"

CoraliaIsle_Text_Gardener:
	tm_de 487
	.string "We have a beach to the west and one\n"
	.string "to the south. At the southern one,\l"
	.string "they light a camp fire every\l"
	.string "evening!$"

CoraliaIsle_Text_Boy:
	tm_de 485
	.string "To the east, the path follows the\n"
	.string "coast to the lighthouse. To the\l"
	.string "north, it leads through the woods\l"
	.string "to MOSSGROVE.\p"
	.string "I've never made it that far. The\n"
	.string "TRAINERS on the way are too strong!$"

CoraliaIsle_Text_SignVillage:
	tm_de 497
	.string "CORALIA ISLE\p"
	.string "“Where the waves sing you to\n"
	.string "sleep.”$"

CoraliaIsle_Text_SignTrail:
	tm_de 496
	.string "NORTH: INLAND PATH to MOSSGROVE\p"
	.string "Wild POKéMON! Please take one of\n"
	.string "your own with you.$"

CoraliaIsle_Text_SignCoast:
	tm_de 494
	.string "EAST: LIGHTHOUSE WAY\p"
	.string "Wild POKéMON! Please take one of\n"
	.string "your own with you.$"

CoraliaIsle_Text_Mailbox:
	tm_de 492
	.string "{PLAYER}'s family$"

CoraliaIsle_Text_Fountain:
	tm_de 486
	.string "The water is crystal clear. Coins\n"
	.string "glitter at the bottom.\p"
	.string "People make a wish here.$"
