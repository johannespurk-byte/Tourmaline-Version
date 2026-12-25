CoraliaIsle_Lab_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_Lab_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CoraliaIsle_Lab_OnFrame
	.byte 0

CoraliaIsle_Lab_OnTransition:
	call CoraliaIsle_Lab_EventScript_SetRivals
	call_if_eq VAR_CORALIA_LAB, 0, CoraliaIsle_Lab_EventScript_AllHere
	call_if_eq VAR_CORALIA_LAB, 1, CoraliaIsle_Lab_EventScript_AllHere
	call_if_eq VAR_CORALIA_LAB, 2, CoraliaIsle_Lab_EventScript_AllHere
	end

CoraliaIsle_Lab_EventScript_AllHere::
	clearflag FLAG_TEMP_HIDE_LINNEA
	clearflag FLAG_TEMP_HIDE_CORVIN
	clearflag FLAG_TEMP_HIDE_BALLS
	return

@ A game that left the isle before there was a laboratory gets its POKéMON in LITTLEROOT (or has got it already)
CoraliaIsle_Lab_EventScript_CheckOldGame::
	goto_if_ne VAR_CORALIA_LAB, 0, Common_EventScript_NopReturn
	goto_if_set FLAG_SYS_POKEMON_GET, CoraliaIsle_Lab_EventScript_OldGame
	goto_if_lt VAR_CORALIA_STATE, 3, Common_EventScript_NopReturn
CoraliaIsle_Lab_EventScript_OldGame::
	setvar VAR_CORALIA_LAB, 9
	return

@ Who is where: called when a map of the isle is entered. The temporary flags are cleared with every map.
CoraliaIsle_Lab_EventScript_SetRivals::
	call CoraliaIsle_Lab_EventScript_CheckOldGame
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_CORVIN
	setflag FLAG_TEMP_HIDE_CORVIN_2
	setflag FLAG_TEMP_HIDE_BALLS
	call_if_ge VAR_CORALIA_STATE, 3, CoraliaIsle_Lab_EventScript_ZederLeft
	return

CoraliaIsle_Lab_EventScript_ZederLeft::
	setflag FLAG_TEMP_HIDE_ZEDER
	return

CoraliaIsle_Lab_OnFrame:
	map_script_2 VAR_CORALIA_LAB, 0, CoraliaIsle_Lab_EventScript_Welcome
	map_script_2 VAR_CORALIA_LAB, 1, CoraliaIsle_Lab_EventScript_Welcome
	.2byte 0

CoraliaIsle_Lab_EventScript_Welcome::
	lockall
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M0
	waitmovement 0
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M1
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M2
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_LinneaThere, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M3
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M4
	waitmovement 0
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_Welcome, MSGBOX_DEFAULT
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_AboutYou, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_CorvinHurry, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M5
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_LinneaPatience, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M6
	waitmovement 0
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_ThreePokemon, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M7
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_CorvinFine, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M8
	waitmovement 0
	setvar VAR_CORALIA_LAB, 2
	releaseall
	end

CoraliaIsle_Lab_EventScript_Leave::
	lockall
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_DontLeave, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M9
	waitmovement 0
	releaseall
	end

CoraliaIsle_Lab_EventScript_NotYours::
	releaseall
	end

CoraliaIsle_Lab_EventScript_FromTheFront::
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_FromTheFront, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lab_EventScript_TakeYourTime::
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_TakeYourTime, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lab_EventScript_BallGrass::
	lockall
	goto_if_ne VAR_CORALIA_LAB, 2, CoraliaIsle_Lab_EventScript_NotYours
	goto_if_eq VAR_FACING, DIR_SOUTH, CoraliaIsle_Lab_EventScript_FromTheFront
	bufferspeciesname STR_VAR_1, SPECIES_FERNAWN
	showmonpic SPECIES_FERNAWN, 10, 3
	playmoncry SPECIES_FERNAWN, CRY_MODE_NORMAL
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_ChooseGrass, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lab_EventScript_TakeYourTime
	setvar VAR_STARTER_MON, 0
	removeobject LOCALID_CORALIA_LAB_BALL_GRASS
	givemon SPECIES_FERNAWN, 5
	goto CoraliaIsle_Lab_EventScript_Received
	end

CoraliaIsle_Lab_EventScript_BallFire::
	lockall
	goto_if_ne VAR_CORALIA_LAB, 2, CoraliaIsle_Lab_EventScript_NotYours
	goto_if_eq VAR_FACING, DIR_SOUTH, CoraliaIsle_Lab_EventScript_FromTheFront
	bufferspeciesname STR_VAR_1, SPECIES_KINDLUP
	showmonpic SPECIES_KINDLUP, 10, 3
	playmoncry SPECIES_KINDLUP, CRY_MODE_NORMAL
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_ChooseFire, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lab_EventScript_TakeYourTime
	setvar VAR_STARTER_MON, 1
	removeobject LOCALID_CORALIA_LAB_BALL_FIRE
	givemon SPECIES_KINDLUP, 5
	goto CoraliaIsle_Lab_EventScript_Received
	end

CoraliaIsle_Lab_EventScript_BallWater::
	lockall
	goto_if_ne VAR_CORALIA_LAB, 2, CoraliaIsle_Lab_EventScript_NotYours
	goto_if_eq VAR_FACING, DIR_SOUTH, CoraliaIsle_Lab_EventScript_FromTheFront
	bufferspeciesname STR_VAR_1, SPECIES_GILLKIN
	showmonpic SPECIES_GILLKIN, 10, 3
	playmoncry SPECIES_GILLKIN, CRY_MODE_NORMAL
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_ChooseWater, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lab_EventScript_TakeYourTime
	setvar VAR_STARTER_MON, 2
	removeobject LOCALID_CORALIA_LAB_BALL_WATER
	givemon SPECIES_GILLKIN, 5
	goto CoraliaIsle_Lab_EventScript_Received
	end

CoraliaIsle_Lab_EventScript_Received::
	setflag FLAG_SYS_POKEMON_GET
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message CoraliaIsle_Lab_Text_Received
	waitmessage
	waitfanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lab_EventScript_RivalsChoose
	setvar VAR_0x8004, 0
	call Common_EventScript_NameReceivedPartyMon
	lockall
CoraliaIsle_Lab_EventScript_RivalsChoose::
	closemessage
	call_if_eq VAR_STARTER_MON, 0, CoraliaIsle_Lab_EventScript_CorvinTakesFire
	call_if_eq VAR_STARTER_MON, 1, CoraliaIsle_Lab_EventScript_CorvinTakesWater
	call_if_eq VAR_STARTER_MON, 2, CoraliaIsle_Lab_EventScript_CorvinTakesGrass
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_CorvinTook, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_STARTER_MON, 0, CoraliaIsle_Lab_EventScript_LinneaTakesWater
	call_if_eq VAR_STARTER_MON, 1, CoraliaIsle_Lab_EventScript_LinneaTakesGrass
	call_if_eq VAR_STARTER_MON, 2, CoraliaIsle_Lab_EventScript_LinneaTakesFire
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_LinneaTook, MSGBOX_DEFAULT
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_Partners, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_BRENDAN, FALSE
	applymovement LOCALID_CORALIA_LAB_CORVIN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M10
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M11
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M12
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_CorvinChallenge, MSGBOX_DEFAULT
	closemessage
	trainerbattle_earlyrival TRAINER_ISLE_CORVIN_1, RIVAL_BATTLE_HEAL_AFTER, CoraliaIsle_Lab_Text_CorvinDefeat, CoraliaIsle_Lab_Text_CorvinVictory
	special HealPlayerParty
	call_if_eq VAR_RESULT, TRUE, CoraliaIsle_Lab_EventScript_CorvinWon
	call_if_eq VAR_RESULT, FALSE, CoraliaIsle_Lab_EventScript_CorvinLost
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_LinneaWow, MSGBOX_DEFAULT
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M13
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M14
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M15
	waitmovement 0
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_WhatABattle, MSGBOX_DEFAULT
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_Pokedex, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message CoraliaIsle_Lab_Text_ReceivedPokedex
	waitmessage
	waitfanfare
	call CoraliaIsle_Lab_EventScript_StartAdventure
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_ExplainPokedex, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_POKE_BALL, 10
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_GoAndExplore, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M16
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_CorvinLeaves, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M17
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M18
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_CORALIA_LAB_CORVIN
	delay 20
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M19
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M20
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_LinneaLeaves, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_POTION, 3
	closemessage
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M21
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M22
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_CORALIA_LAB_LINNEA
	setvar VAR_CORALIA_LAB, 3
	releaseall
	end

CoraliaIsle_Lab_EventScript_CorvinWon::
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_CorvinWon, MSGBOX_DEFAULT
	return

CoraliaIsle_Lab_EventScript_CorvinLost::
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_CorvinLost, MSGBOX_DEFAULT
	return

@ Everything the first POKéMON, the rescue on ROUTE 101 and the POKéDEX in LITTLEROOT changed before
CoraliaIsle_Lab_EventScript_StartAdventure::
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	setflag FLAG_HIDE_ROUTE_101_ZIGZAGOON
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	clearflag FLAG_HIDE_ROUTE_101_BOY
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setflag FLAG_BIRCH_AIDE_MET
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setflag FLAG_ADVENTURE_STARTED
	setvar VAR_CABLE_CLUB_TUTORIAL_STATE, 1
	setvar VAR_ROUTE101_STATE, 3
	setvar VAR_BIRCH_LAB_STATE, 5
	setvar VAR_OLDALE_TOWN_STATE, 1
	setvar VAR_LITTLEROOT_TOWN_STATE, 4
	setvar VAR_CORALIA_ROUTES, 2
	return

CoraliaIsle_Lab_EventScript_Zeder::
	lock
	faceplayer
	goto_if_eq VAR_CORALIA_LAB, 2, CoraliaIsle_Lab_EventScript_ZederChoose
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_ZederRest, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_ZederSeeYou, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Lab_EventScript_ZederChoose::
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_TakeYourTime, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Lab_EventScript_Linnea::
	lock
	faceplayer
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_LinneaChoose, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Lab_EventScript_Corvin::
	lock
	faceplayer
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_CorvinChoose, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Lab_EventScript_Aide::
	lock
	faceplayer
	goto_if_ge VAR_CORALIA_STATE, 3, CoraliaIsle_Lab_EventScript_AideAlone
	msgbox CoraliaIsle_Lab_Text_Aide, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Lab_EventScript_AideAlone::
	msgbox CoraliaIsle_Lab_Text_AideAlone, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Lab_EventScript_Books::
	msgbox CoraliaIsle_Lab_Text_Books, MSGBOX_SIGN
	end

CoraliaIsle_Lab_EventScript_Machine::
	msgbox CoraliaIsle_Lab_Text_Machine, MSGBOX_SIGN
	end

CoraliaIsle_Lab_EventScript_Map::
	msgbox CoraliaIsle_Lab_Text_Map, MSGBOX_SIGN
	end

CoraliaIsle_Lab_EventScript_Glass::
	msgbox CoraliaIsle_Lab_Text_Glass, MSGBOX_SIGN
	end

CoraliaIsle_Lab_EventScript_Computer::
	msgbox CoraliaIsle_Lab_Text_Computer, MSGBOX_SIGN
	end

CoraliaIsle_Lab_EventScript_Tubes::
	msgbox CoraliaIsle_Lab_Text_Tubes, MSGBOX_SIGN
	end

CoraliaIsle_Lab_EventScript_Globe::
	msgbox CoraliaIsle_Lab_Text_Globe, MSGBOX_SIGN
	end

CoraliaIsle_Lab_EventScript_CorvinTakesGrass::
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M23
	waitmovement 0
	removeobject LOCALID_CORALIA_LAB_BALL_GRASS
	bufferspeciesname STR_VAR_1, SPECIES_FERNAWN
	playmoncry SPECIES_FERNAWN, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M24
	waitmovement 0
	return

CoraliaIsle_Lab_EventScript_LinneaTakesGrass::
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M25
	waitmovement 0
	removeobject LOCALID_CORALIA_LAB_BALL_GRASS
	bufferspeciesname STR_VAR_1, SPECIES_FERNAWN
	playmoncry SPECIES_FERNAWN, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M26
	waitmovement 0
	return

CoraliaIsle_Lab_EventScript_CorvinTakesFire::
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M27
	waitmovement 0
	removeobject LOCALID_CORALIA_LAB_BALL_FIRE
	bufferspeciesname STR_VAR_1, SPECIES_KINDLUP
	playmoncry SPECIES_KINDLUP, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M28
	waitmovement 0
	return

CoraliaIsle_Lab_EventScript_LinneaTakesFire::
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M29
	waitmovement 0
	removeobject LOCALID_CORALIA_LAB_BALL_FIRE
	bufferspeciesname STR_VAR_1, SPECIES_KINDLUP
	playmoncry SPECIES_KINDLUP, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M30
	waitmovement 0
	return

CoraliaIsle_Lab_EventScript_CorvinTakesWater::
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M31
	waitmovement 0
	removeobject LOCALID_CORALIA_LAB_BALL_WATER
	bufferspeciesname STR_VAR_1, SPECIES_GILLKIN
	playmoncry SPECIES_GILLKIN, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M32
	waitmovement 0
	return

CoraliaIsle_Lab_EventScript_LinneaTakesWater::
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M33
	waitmovement 0
	removeobject LOCALID_CORALIA_LAB_BALL_WATER
	bufferspeciesname STR_VAR_1, SPECIES_GILLKIN
	playmoncry SPECIES_GILLKIN, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M34
	waitmovement 0
	return

CoraliaIsle_Lab_Movement_M0:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

CoraliaIsle_Lab_Movement_M1:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lab_Movement_M2:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lab_Movement_M3:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M4:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M5:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lab_Movement_M6:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M7:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lab_Movement_M8:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M9:
	walk_up
	step_end

CoraliaIsle_Lab_Movement_M10:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lab_Movement_M11:
	walk_down
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lab_Movement_M12:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lab_Movement_M13:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M14:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M15:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M16:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lab_Movement_M17:
	walk_down
	walk_down
	walk_down
	walk_left
	walk_down
	step_end

CoraliaIsle_Lab_Movement_M18:
	delay_16
	walk_in_place_faster_right
	delay_16
	delay_16
	walk_in_place_faster_down
	step_end

CoraliaIsle_Lab_Movement_M19:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lab_Movement_M20:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lab_Movement_M21:
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_down
	step_end

CoraliaIsle_Lab_Movement_M22:
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_down
	step_end

CoraliaIsle_Lab_Movement_M23:
	walk_left
	walk_left
	walk_left
	walk_up
	delay_16
	step_end

CoraliaIsle_Lab_Movement_M24:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M25:
	walk_right
	walk_up
	delay_16
	step_end

CoraliaIsle_Lab_Movement_M26:
	walk_down
	walk_left
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M27:
	walk_left
	walk_left
	walk_up
	delay_16
	step_end

CoraliaIsle_Lab_Movement_M28:
	walk_down
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M29:
	walk_right
	walk_right
	walk_up
	delay_16
	step_end

CoraliaIsle_Lab_Movement_M30:
	walk_down
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M31:
	walk_left
	walk_up
	delay_16
	step_end

CoraliaIsle_Lab_Movement_M32:
	walk_down
	walk_right
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M33:
	walk_right
	walk_right
	walk_right
	walk_up
	delay_16
	step_end

CoraliaIsle_Lab_Movement_M34:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Text_LinneaThere:
	tm_de 443
	.string "There you are! We've been waiting\n"
	.string "for you!$"

CoraliaIsle_Lab_Text_Welcome:
	tm_de 455
	.string "Ah, {PLAYER}! Now we're all here.\n"
	.string "Welcome to my LAB!\p"
	.string "I'm CEDAR. All of ETERNIA calls me\n"
	.string "the POKéMON PROFESSOR.$"

CoraliaIsle_Lab_Text_AboutYou:
	tm_de 416
	.string "The three of you grew up on this\n"
	.string "isle. LINNEA knows every flower\l"
	.string "here and CORVIN knows every type\l"
	.string "chart by heart.\p"
	.string "And you, {PLAYER}… Your DAD told me\n"
	.string "about your dream. A light that\l"
	.string "drives away the darkness! That's a\l"
	.string "good sign.$"

CoraliaIsle_Lab_Text_CorvinHurry:
	tm_de 428
	.string "Yes, yes, a dream. Can we finally\n"
	.string "get to the POKéMON, PROF?$"

CoraliaIsle_Lab_Text_LinneaPatience:
	tm_de 442
	.string "CORVIN! Don't be so impatient!$"

CoraliaIsle_Lab_Text_ThreePokemon:
	tm_de 453
	.string "Ho, ho! That's how I was at your\n"
	.string "age.\p"
	.string "There are three POKéMON on the\n"
	.string "table. They all come from ETERNIA\l"
	.string "and have been looking forward to\l"
	.string "you.\p"
	.string "{PLAYER}, you go first. Step up to\n"
	.string "the table and take your time!$"

CoraliaIsle_Lab_Text_CorvinFine:
	tm_de 427
	.string "Hmpf. Fine by me. I'll just take\n"
	.string "the one that beats yours.$"

CoraliaIsle_Lab_Text_DontLeave:
	tm_de 434
	.string "Hold on, {PLAYER}! Your partner is\n"
	.string "still waiting on the table.$"

CoraliaIsle_Lab_Text_FromTheFront:
	tm_de 436
	.string "Do come around to the front of the\n"
	.string "table, please.$"

CoraliaIsle_Lab_Text_TakeYourTime:
	tm_de 452
	.string "Take your time. A choice like this\n"
	.string "is only made once.$"

CoraliaIsle_Lab_Text_ChooseGrass:
	tm_de 421
	.string "This is {STR_VAR_1}, the GRASS\n"
	.string "POKéMON. It's gentle and never\l"
	.string "gives up.\p"
	.string "Shall it be your partner?$"

CoraliaIsle_Lab_Text_ChooseFire:
	tm_de 420
	.string "This is {STR_VAR_1}, the FIRE\n"
	.string "POKéMON. It's brave and has a warm\l"
	.string "heart.\p"
	.string "Shall it be your partner?$"

CoraliaIsle_Lab_Text_ChooseWater:
	tm_de 422
	.string "This is {STR_VAR_1}, the WATER\n"
	.string "POKéMON. It's cheerful and always\l"
	.string "curious.\p"
	.string "Shall it be your partner?$"

CoraliaIsle_Lab_Text_Received:
	tm_de 450
	.string "{PLAYER} received {STR_VAR_1} from\n"
	.string "PROF. CEDAR!$"

CoraliaIsle_Lab_Text_CorvinTook:
	tm_de 431
	.string "{STR_VAR_1}. Just as I planned.\p"
	.string "You should have learned the type\n"
	.string "chart, {PLAYER}.$"

CoraliaIsle_Lab_Text_LinneaTook:
	tm_de 444
	.string "Then you belong to me! Hello,\n"
	.string "{STR_VAR_1}!\p"
	.string "Oh, look! It winked at me!$"

CoraliaIsle_Lab_Text_Partners:
	tm_de 448
	.string "Splendid! Three TRAINERS, three\n"
	.string "partners. From today on, you'll\l"
	.string "grow together.$"

CoraliaIsle_Lab_Text_CorvinChallenge:
	tm_de 424
	.string "Growing is for flowers. I want to\n"
	.string "win.\p"
	.string "{PLAYER}! Let's see right now which\n"
	.string "of us chose better!$"

CoraliaIsle_Lab_Text_CorvinDefeat:
	tm_de 426
	.string "What? But I had the better type!$"

CoraliaIsle_Lab_Text_CorvinVictory:
	tm_de 432
	.string "Exactly as I calculated.$"

CoraliaIsle_Lab_Text_CorvinWon:
	tm_de 433
	.string "See? Preparation is everything.\p"
	.string "But… you didn't give up. Not bad.$"

CoraliaIsle_Lab_Text_CorvinLost:
	tm_de 430
	.string "So there's more to it than the type\n"
	.string "chart…\p"
	.string "Enjoy it. That won't happen a\n"
	.string "second time.$"

CoraliaIsle_Lab_Text_LinneaWow:
	tm_de 445
	.string "Wow! That was so exciting! I forgot\n"
	.string "to breathe!$"

CoraliaIsle_Lab_Text_WhatABattle:
	tm_de 456
	.string "What a first battle! Don't worry,\n"
	.string "your POKéMON are already fit again.$"

CoraliaIsle_Lab_Text_Pokedex:
	tm_de 449
	.string "Now for my request. ETERNIA is full\n"
	.string "of POKéMON nobody has ever\l"
	.string "described.\p"
	.string "Take this POKéDEX with you, all\n"
	.string "three of you!$"

CoraliaIsle_Lab_Text_ReceivedPokedex:
	tm_de 451
	.string "{PLAYER} received the POKéDEX!$"

CoraliaIsle_Lab_Text_ExplainPokedex:
	tm_de 435
	.string "It records every POKéMON you meet.\n"
	.string "If you catch one, it learns much\l"
	.string "more.\p"
	.string "And for that you'll need these!$"

CoraliaIsle_Lab_Text_GoAndExplore:
	tm_de 439
	.string "The ways to the lighthouse and to\n"
	.string "MOSSGROVE are open to you now.\p"
	.string "When you've seen enough, take the\n"
	.string "boat to LITTLEROOT TOWN. My big LAB\l"
	.string "is there.$"

CoraliaIsle_Lab_Text_CorvinLeaves:
	tm_de 429
	.string "I'm going to MOSSGROVE. There's a\n"
	.string "GYM there.\p"
	.string "Try to keep up, {PLAYER}.$"

CoraliaIsle_Lab_Text_LinneaLeaves:
	tm_de 441
	.string "He means it nicely. I think.\p"
	.string "I'm going to the lighthouse, you\n"
	.string "can see the whole coast from there.\l"
	.string "Drop by!\p"
	.string "Oh, and take these with you!$"

CoraliaIsle_Lab_Text_LinneaChoose:
	tm_de 440
	.string "I like all three of them! How are\n"
	.string "you supposed to choose?$"

CoraliaIsle_Lab_Text_CorvinChoose:
	tm_de 425
	.string "Grass beats water, water beats\n"
	.string "fire, fire beats grass. So choose\l"
	.string "wisely.$"

CoraliaIsle_Lab_Text_ZederRest:
	tm_de 457
	.string "Back already, {PLAYER}? Let your\n"
	.string "POKéMON rest for a moment.$"

CoraliaIsle_Lab_Text_ZederSeeYou:
	tm_de 458
	.string "All fit! As soon as you set sail,\n"
	.string "I'll go to LITTLEROOT as well.\p"
	.string "We'll meet there in my big LAB!$"

CoraliaIsle_Lab_Text_Aide:
	tm_de 417
	.string "The PROFESSOR hasn't slept all\n"
	.string "night. And why? Because of the\l"
	.string "anticipation!$"

CoraliaIsle_Lab_Text_AideAlone:
	tm_de 418
	.string "PROF. CEDAR has gone back to\n"
	.string "LITTLEROOT TOWN.\p"
	.string "I look after the LAB here. And\n"
	.string "after the biscuits.$"

CoraliaIsle_Lab_Text_Books:
	tm_de 419
	.string "“The Legend of the Tourmaline”,\n"
	.string "“Light and Shadow”, “1000 Kinds of\l"
	.string "Moss”…\p"
	.string "There's a cedar leaf between the\n"
	.string "pages.$"

CoraliaIsle_Lab_Text_Machine:
	tm_de 446
	.string "A machine with a lot of little\n"
	.string "lamps. It hums softly to itself.$"

CoraliaIsle_Lab_Text_Map:
	tm_de 447
	.string "A map of CORALIA ISLE. Somebody has\n"
	.string "marked the lighthouse with a red\l"
	.string "cross.\p"
	.string "“Measured strange light at night!”$"

CoraliaIsle_Lab_Text_Glass:
	tm_de 437
	.string "A little forest behind glass.\n"
	.string "Something is asleep under the\l"
	.string "leaves.$"

CoraliaIsle_Lab_Text_Tubes:
	tm_de 454
	.string "Something bubbles in the glass\n"
	.string "tubes. The label says: “Moon water.\l"
	.string "Do not drink!”$"

CoraliaIsle_Lab_Text_Globe:
	tm_de 438
	.string "A globe. ETERNIA is so small on it\n"
	.string "that your thumb covers it\l"
	.string "completely.$"

CoraliaIsle_Lab_Text_Computer:
	tm_de 423
	.string "“Dear colleague, the shadow has\n"
	.string "been seen again…”\p"
	.string "Better not read any further.$"
