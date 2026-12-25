CoraliaIsle_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CoraliaIsle_OnFrame
	.byte 0

CoraliaIsle_OnTransition:
	setflag FLAG_VISITED_CORALIA_ISLE
	call CoraliaIsle_EventScript_CheckRoutes
	call CoraliaIsle_Lab_EventScript_SetRivals
	call_if_eq VAR_CORALIA_LAB, 0, CoraliaIsle_EventScript_GirlStands
	end

@ out of the way of LINNEA and the player
CoraliaIsle_EventScript_GirlStands::
	setobjectmovementtype LOCALID_CORALIA_GIRL, MOVEMENT_TYPE_LOOK_AROUND
	return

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
	msgbox CoraliaIsle_Text_LinneaDream, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M2
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_M3
	waitmovement 0
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M4
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_M5
	waitmovement 0
	delay 20
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaShadow, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M6
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_M7
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaWish, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M8
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_M9
	waitmovement 0
	delay 30
	playse SE_PUDDLE
	delay 50
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M10
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaSecret, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M11
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_M12
	waitmovement 0
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M13
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaHere, MSGBOX_DEFAULT
	closemessage
	opendoor 25, 30
	waitdooranim
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M14
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_M15
	waitmovement 0
	hideplayer
	closedoor 25, 30
	waitdooranim
	setvar VAR_CORALIA_LAB, 1
	warpsilent MAP_CORALIA_ISLE_LAB, 6, 10
	waitstate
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
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	step_end

CoraliaIsle_Movement_M3:
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	step_end

CoraliaIsle_Movement_M4:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Movement_M5:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Movement_M6:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Movement_M7:
	walk_in_place_faster_down
	step_end

CoraliaIsle_Movement_M8:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Movement_M9:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Movement_M10:
	emote_heart
	delay_16
	delay_16
	step_end

CoraliaIsle_Movement_M11:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

CoraliaIsle_Movement_M12:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

CoraliaIsle_Movement_M13:
	delay_16
	walk_in_place_faster_left
	step_end

CoraliaIsle_Movement_M14:
	walk_up
	set_invisible
	step_end

CoraliaIsle_Movement_M15:
	walk_right
	walk_up
	step_end

@ VAR_CORALIA_ROUTES  0: saved on the old isle (see Tourmaline_LeaveOldIsland), 1: no POKéMON yet, 2: both routes are open,
@ 3: only the way to the lighthouse is open, LINNEA is waiting there
CoraliaIsle_EventScript_CheckRoutes::
	setvar VAR_CORALIA_ROUTES, 1
	call_if_set FLAG_SYS_POKEMON_GET, CoraliaIsle_EventScript_OpenRoutes
	goto_if_ne VAR_CORALIA_LAB, 3, Common_EventScript_NopReturn
	goto_if_defeated TRAINER_ISLE_LINNEA, Common_EventScript_NopReturn
	setvar VAR_CORALIA_ROUTES, 3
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

CoraliaIsle_EventScript_LinneaFirst::
	lockall
	msgbox CoraliaIsle_Text_LinneaFirst, MSGBOX_DEFAULT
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
	tm_de 513
	.string "{PLAYER}! There you are! I've been\n"
	.string "standing here since nine!\p"
	.string "PROF. CEDAR came with the night\n"
	.string "boat and has opened the LAB. Today\l"
	.string "we're getting our first POKéMON!$"

CoraliaIsle_Text_LinneaDream:
	tm_de 511
	.string "But you look tired… A nightmare?\p"
	.string "Tell me about it on the way. Come\n"
	.string "on, let's go together!$"

CoraliaIsle_Text_LinneaShadow:
	tm_de 516
	.string "A giant shadow? And then a king,\n"
	.string "and everything around him was in\l"
	.string "bloom?\p"
	.string "That sounds like an old fairy tale!$"

CoraliaIsle_Text_LinneaWish:
	tm_de 517
	.string "You know what? Let's make a wish at\n"
	.string "the fountain. That helps against\l"
	.string "bad dreams!$"

CoraliaIsle_Text_LinneaSecret:
	tm_de 515
	.string "I won't tell you what I wished for.\n"
	.string "Otherwise it won't come true!\p"
	.string "And now quickly to the LAB!$"

CoraliaIsle_Text_LinneaHere:
	tm_de 514
	.string "Here we are! CORVIN is surely\n"
	.string "inside already. He can never wait.\p"
	.string "Are you ready? I'm so nervous!$"

CoraliaIsle_Text_SignLab:
	tm_de 521
	.string "PROF. CEDAR's LAB\p"
	.string "“Curious? Come in!”$"

CoraliaIsle_Text_NoPokemonYet:
	tm_de 519
	.string "Something rustled in the tall grass\n"
	.string "ahead…\p"
	.string "It's too dangerous without a\n"
	.string "POKéMON! PROF. CEDAR has one for\l"
	.string "you.\p"
	.string "The LAB is the white house with the\n"
	.string "dome, south of the fountain.$"

CoraliaIsle_Text_LinneaFirst:
	tm_de 512
	.string "Wait! LINNEA is waiting for you at\n"
	.string "the lighthouse, and you promised to\l"
	.string "drop by!\p"
	.string "The way there leads east, along the\n"
	.string "coast. Afterwards, there's still\l"
	.string "time for the INLAND PATH.$"

CoraliaIsle_Text_Girl:
	tm_de 510
	.string "SKITTY always chases its own tail!\n"
	.string "It has never caught it, though.$"

CoraliaIsle_Text_Skitty:
	tm_de 524
	.string "{TM_NAME}SKITTY: Meeow?$"

CoraliaIsle_Text_Woman:
	tm_de 525
	.string "Every house here has flowers at its\n"
	.string "windows. The whole village smells\l"
	.string "of them in summer!$"

CoraliaIsle_Text_Gardener:
	tm_de 509
	.string "We have a beach to the west and one\n"
	.string "to the south. At the southern one,\l"
	.string "they light a camp fire every\l"
	.string "evening!$"

CoraliaIsle_Text_Boy:
	tm_de 507
	.string "To the east, the path follows the\n"
	.string "coast to the lighthouse. To the\l"
	.string "north, it leads through the woods\l"
	.string "to MOSSGROVE.\p"
	.string "I've never made it that far. The\n"
	.string "TRAINERS on the way are too strong!$"

CoraliaIsle_Text_SignVillage:
	tm_de 523
	.string "CORALIA ISLE\p"
	.string "“Where the waves sing you to\n"
	.string "sleep.”$"

CoraliaIsle_Text_SignTrail:
	tm_de 522
	.string "NORTH: INLAND PATH to MOSSGROVE\p"
	.string "Wild POKéMON! Please take one of\n"
	.string "your own with you.$"

CoraliaIsle_Text_SignCoast:
	tm_de 520
	.string "EAST: LIGHTHOUSE WAY\p"
	.string "Wild POKéMON! Please take one of\n"
	.string "your own with you.$"

CoraliaIsle_Text_Mailbox:
	tm_de 518
	.string "{PLAYER}'s family$"

CoraliaIsle_Text_Fountain:
	tm_de 508
	.string "The water is crystal clear. Coins\n"
	.string "glitter at the bottom.\p"
	.string "People make a wish here.$"
