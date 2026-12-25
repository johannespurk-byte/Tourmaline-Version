CoraliaIsle_Lighthouse_Hall_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_Lighthouse_Hall_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, CoraliaIsle_Lighthouse_Hall_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CoraliaIsle_Lighthouse_Hall_OnFrame
	.byte 0

CoraliaIsle_Lighthouse_Hall_OnTransition:
	setflag FLAG_TEMP_HIDE_LINNEA
	call_if_lt VAR_CORALIA_LIGHT, 5, CoraliaIsle_Lighthouse_Hall_EventScript_LinneaIsHere
	call_if_ge VAR_CORALIA_LIGHT, 5, CoraliaIsle_Lighthouse_Hall_EventScript_OleIsAwake
	end

CoraliaIsle_Lighthouse_Hall_EventScript_LinneaIsHere::
	clearflag FLAG_TEMP_HIDE_LINNEA
	return

CoraliaIsle_Lighthouse_Hall_EventScript_OleIsAwake::
	setobjectmovementtype LOCALID_LIGHT_OLE, MOVEMENT_TYPE_LOOK_AROUND
	return

CoraliaIsle_Lighthouse_Hall_OnLoad:
	call_if_lt VAR_CORALIA_LIGHT, 3, CoraliaIsle_Lighthouse_Hall_EventScript_CloseGate
	end

CoraliaIsle_Lighthouse_Hall_EventScript_CloseGate::
	setmetatile 12, 2, 0x200, TRUE
	setmetatile 12, 3, 0x202, TRUE
	return

CoraliaIsle_Lighthouse_Hall_OnFrame:
	map_script_2 VAR_CORALIA_LIGHT, 0, CoraliaIsle_Lighthouse_Hall_EventScript_OleSleeps
	map_script_2 VAR_CORALIA_LIGHT, 1, CoraliaIsle_Lighthouse_Hall_EventScript_OleSleeps
	.2byte 0

CoraliaIsle_Lighthouse_Hall_EventScript_OleSleeps::
	lockall
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Hall_Movement_M0
	waitmovement 0
	applymovement LOCALID_LIGHT_LINNEA, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LIGHT_LINNEA, CoraliaIsle_Lighthouse_Hall_Movement_M1
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Hall_Movement_M2
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Hall_Text_OleSleeps, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LIGHT_LINNEA, CoraliaIsle_Lighthouse_Hall_Movement_M3
	waitmovement 0
	delay 30
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Hall_Text_OleDreams, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LIGHT_LINNEA, CoraliaIsle_Lighthouse_Hall_Movement_M4
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Hall_Movement_M5
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Hall_Text_LikeYourDream, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_VOLBEAT, CRY_MODE_NORMAL
	applymovement LOCALID_LIGHT_VOLBEAT, CoraliaIsle_Lighthouse_Hall_Movement_M6
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Hall_Movement_M7
	waitmovement 0
	msgbox CoraliaIsle_Lighthouse_Hall_Text_VolbeatWorried, MSGBOX_DEFAULT
	waitmoncry
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Hall_Movement_M8
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Hall_Text_LinneaPlan, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Hall_Text_LinneaStays, MSGBOX_DEFAULT
	closemessage
	setvar VAR_CORALIA_LIGHT, 2
	releaseall
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Linnea::
	lock
	faceplayer
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Hall_Text_LinneaHeals, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	call_if_eq VAR_CORALIA_LIGHT, 2, CoraliaIsle_Lighthouse_Hall_EventScript_HintCellar
	call_if_ge VAR_CORALIA_LIGHT, 3, CoraliaIsle_Lighthouse_Hall_EventScript_HintUp
	closemessage
	applymovement LOCALID_LIGHT_LINNEA, CoraliaIsle_Lighthouse_Hall_Movement_M9
	waitmovement 0
	release
	end

CoraliaIsle_Lighthouse_Hall_EventScript_HintCellar::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Hall_Text_HintCellar, MSGBOX_DEFAULT
	return

CoraliaIsle_Lighthouse_Hall_EventScript_HintUp::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Hall_Text_HintUp, MSGBOX_DEFAULT
	return

CoraliaIsle_Lighthouse_Hall_EventScript_Ole::
	lock
	goto_if_ge VAR_CORALIA_LIGHT, 5, CoraliaIsle_Lighthouse_Hall_EventScript_OleAwake
	msgbox CoraliaIsle_Lighthouse_Hall_Text_OleAsleep, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Lighthouse_Hall_EventScript_OleAwake::
	faceplayer
	goto_if_set FLAG_RECEIVED_OLE_LENS, CoraliaIsle_Lighthouse_Hall_EventScript_OleTea
	call CoraliaIsle_Lighthouse_Lamp_EventScript_OleGives
	release
	end

CoraliaIsle_Lighthouse_Hall_EventScript_OleTea::
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Hall_Text_OleTea, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	release
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Volbeat::
	lock
	faceplayer
	playmoncry SPECIES_VOLBEAT, CRY_MODE_NORMAL
	goto_if_ge VAR_CORALIA_LIGHT, 5, CoraliaIsle_Lighthouse_Hall_EventScript_VolbeatHappy
	msgbox CoraliaIsle_Lighthouse_Hall_Text_VolbeatWorried, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_Lighthouse_Hall_EventScript_VolbeatHappy::
	msgbox CoraliaIsle_Lighthouse_Hall_Text_VolbeatHappy, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Gate::
	lockall
	goto_if_ge VAR_CORALIA_LIGHT, 3, CoraliaIsle_Lighthouse_Hall_EventScript_GateOpen
	playse SE_PIN
	msgbox CoraliaIsle_Lighthouse_Hall_Text_GateClosed, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Hall_EventScript_GateOpen::
	msgbox CoraliaIsle_Lighthouse_Hall_Text_GateOpen, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Manual::
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Manual, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Stove::
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Stove, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Table::
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Table, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Barrels::
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Barrels, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Hall_EventScript_Ship::
	msgbox CoraliaIsle_Lighthouse_Hall_Text_Ship, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Hall_Movement_M0:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M1:
	walk_in_place_faster_down
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M2:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M3:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M4:
	walk_in_place_faster_down
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M5:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M6:
	jump_in_place_down
	jump_in_place_down
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M7:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M8:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lighthouse_Hall_Movement_M9:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lighthouse_Hall_Text_OleSleeps:
	tm_de 507
	.string "That's OLE! He's breathing quite\n"
	.string "calmly… but he just won't wake up!$"

CoraliaIsle_Lighthouse_Hall_Text_OleDreams:
	tm_de 506
	.string "…No… the shadow… let go of me…$"

CoraliaIsle_Lighthouse_Hall_Text_LikeYourDream:
	tm_de 500
	.string "A shadow? {PLAYER}, that sounds\n"
	.string "exactly like your nightmare!$"

CoraliaIsle_Lighthouse_Hall_Text_VolbeatWorried:
	tm_de 513
	.string "VOLBEAT: Volbee! Volbee!\p"
	.string "It flutters around its sleeping\n"
	.string "friend and points to the stairs\l"
	.string "again and again.$"

CoraliaIsle_Lighthouse_Hall_Text_LinneaPlan:
	tm_de 502
	.string "I bet it's because of that violet\n"
	.string "light! Somebody has to go up and\l"
	.string "put it out.\p"
	.string "But the gate in front of the stairs\n"
	.string "is closed, and without power, it\l"
	.string "won't open. The generator is down\l"
	.string "in the cellar.$"

CoraliaIsle_Lighthouse_Hall_Text_LinneaStays:
	tm_de 503
	.string "I'm staying with OLE. He shouldn't\n"
	.string "be alone when he dreams so badly.\p"
	.string "There's a manual on the wall. And\n"
	.string "if your POKéMON get tired, come to\l"
	.string "me!$"

CoraliaIsle_Lighthouse_Hall_Text_LinneaHeals:
	tm_de 501
	.string "There you are! Show me your team. A\n"
	.string "little care, and they're fit again!$"

CoraliaIsle_Lighthouse_Hall_Text_HintCellar:
	tm_de 498
	.string "The stairs on the left lead to the\n"
	.string "cellar. I've heard steps down\l"
	.string "there. Take care of yourself!$"

CoraliaIsle_Lighthouse_Hall_Text_HintUp:
	tm_de 499
	.string "The gate is open! The violet light\n"
	.string "comes from the very top. OLE is\l"
	.string "relying on you. And so am I!$"

CoraliaIsle_Lighthouse_Hall_Text_OleAsleep:
	tm_de 505
	.string "The keeper of the lighthouse is\n"
	.string "fast asleep. His forehead is\l"
	.string "covered in sweat.$"

CoraliaIsle_Lighthouse_Hall_Text_OleTea:
	tm_de 508
	.string "Come in, come in! For you, there's\n"
	.string "always a cup of tea here. Drink it\l"
	.string "while it's hot!\p"
	.string "Your POKéMON get some, too.$"

CoraliaIsle_Lighthouse_Hall_Text_VolbeatHappy:
	tm_de 512
	.string "VOLBEAT: Volbeee!\p"
	.string "Its tail shines as golden as the\n"
	.string "lamp up there.$"

CoraliaIsle_Lighthouse_Hall_Text_GateClosed:
	tm_de 496
	.string "A heavy gate. Its electric lock is\n"
	.string "dead.\p"
	.string "There's no power.$"

CoraliaIsle_Lighthouse_Hall_Text_GateOpen:
	tm_de 497
	.string "The way up is open!$"

CoraliaIsle_Lighthouse_Hall_Text_Manual:
	tm_de 504
	.string "“HOW TO START THE MACHINES”\p"
	.string "“First the PUMP. Without water,\n"
	.string "everything gets too hot.”\p"
	.string "“Then the BOILER. Without steam,\n"
	.string "nothing turns.”\p"
	.string "“The GENERATOR comes last. And\n"
	.string "after that, a cup of tea!”$"

CoraliaIsle_Lighthouse_Hall_Text_Stove:
	tm_de 510
	.string "The fire has almost burned down. A\n"
	.string "tea kettle is still warm.$"

CoraliaIsle_Lighthouse_Hall_Text_Table:
	tm_de 511
	.string "A half-written letter: “Dear\n"
	.string "granddaughter, last night the light\l"
	.string "was so strange…”\p"
	.string "It breaks off in the middle of the\n"
	.string "sentence.$"

CoraliaIsle_Lighthouse_Hall_Text_Barrels:
	tm_de 495
	.string "Barrels full of lamp oil. They\n"
	.string "haven't been needed since there's\l"
	.string "been electricity.$"

CoraliaIsle_Lighthouse_Hall_Text_Ship:
	tm_de 509
	.string "A model of the SEA FOAM I. There's\n"
	.string "a little sign on it:\p"
	.string "“She found her way home.”$"
