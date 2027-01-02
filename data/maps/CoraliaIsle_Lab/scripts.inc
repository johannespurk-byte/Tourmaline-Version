CoraliaIsle_Lab_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_Lab_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CoraliaIsle_Lab_OnFrame
	.byte 0

CoraliaIsle_Lab_OnTransition:
	call CoraliaIsle_Lab_EventScript_SetRivals
	call_if_eq VAR_CORALIA_LAB, 0, CoraliaIsle_Lab_EventScript_AllHere
	call_if_eq VAR_CORALIA_LAB, 1, CoraliaIsle_Lab_EventScript_AllHere
	call_if_eq VAR_CORALIA_LAB, 2, CoraliaIsle_Lab_EventScript_AllHere
	call_if_ge VAR_CORALIA_TOWER, 11, CoraliaIsle_Lab_EventScript_ZederIsBack
	call_if_eq VAR_CORALIA_TOWER, 11, CoraliaIsle_Lab_EventScript_LinneaIsBack
	call_if_eq VAR_CORALIA_TOWER, 12, CoraliaIsle_Lab_EventScript_LinneaIsBack
	call_if_eq VAR_CORALIA_TOWER, 13, CoraliaIsle_Lab_EventScript_BothAreBack
	end

CoraliaIsle_Lab_EventScript_AllHere::
	clearflag FLAG_TEMP_HIDE_LINNEA
	clearflag FLAG_TEMP_HIDE_CORVIN
	clearflag FLAG_TEMP_HIDE_BALLS
	goto_if_eq VAR_CORALIA_LAB, 2, Common_EventScript_NopReturn
	setobjectxyperm LOCALID_CORALIA_LAB_ZEDER, 10, 3
	setobjectmovementtype LOCALID_CORALIA_LAB_ZEDER, MOVEMENT_TYPE_FACE_UP
	setobjectxyperm LOCALID_CORALIA_LAB_LINNEA, 7, 10
	return

@ A game from before there was a laboratory has got its POKéMON already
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
	map_script_2 VAR_CORALIA_TOWER, 11, CoraliaIsle_Lab_EventScript_ChartIsGone
	map_script_2 VAR_CORALIA_TOWER, 13, CoraliaIsle_Lab_EventScript_ChartIsBack
	.2byte 0

CoraliaIsle_Lab_EventScript_Welcome::
	lockall
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M0
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M1
	waitmovement 0
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M2
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M3
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_CorvinLate, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M4
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_LinneaLate, MSGBOX_DEFAULT
	closemessage
	playse SE_BIKE_BELL
	setvar VAR_0x8004, 0 @ the machine at the wall goes off
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 4
	special ShakeCamera
	playse SE_M_THUNDERBOLT
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	applymovement LOCALID_CORALIA_LAB_LINNEA, Common_Movement_ExclamationMark
	applymovement LOCALID_CORALIA_LAB_CORVIN, Common_Movement_ExclamationMark
	waitstate
	waitmovement 0
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M5
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M6
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M7
	waitmovement 0
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_CedarMachine, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_LAB_ZEDER, CoraliaIsle_Lab_Movement_M8
	waitmovement 0
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_CedarMeasured, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M9
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_LinneaTells, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_LAB_ZEDER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CORALIA_LAB_ZEDER, CoraliaIsle_Lab_Movement_M10
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M11
	waitmovement 0
	copyobjectxytoperm LOCALID_CORALIA_LAB_ZEDER
	copyobjectxytoperm LOCALID_CORALIA_LAB_LINNEA
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_CedarDream, MSGBOX_DEFAULT
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_CedarFlowers, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M12
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_CorvinHurry, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M13
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_LinneaPatience, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M14
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M15
	waitmovement 0
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_Welcome, MSGBOX_DEFAULT
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_ThreePokemon, MSGBOX_DEFAULT
	bufferspeciesname STR_VAR_1, SPECIES_FERNAWN
	showmonpic SPECIES_FERNAWN, 10, 3
	playmoncry SPECIES_FERNAWN, CRY_MODE_NORMAL
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_PresentGrass, MSGBOX_DEFAULT
	waitmoncry
	hidemonpic
	bufferspeciesname STR_VAR_1, SPECIES_KINDLUP
	showmonpic SPECIES_KINDLUP, 10, 3
	playmoncry SPECIES_KINDLUP, CRY_MODE_NORMAL
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_PresentFire, MSGBOX_DEFAULT
	waitmoncry
	hidemonpic
	bufferspeciesname STR_VAR_1, SPECIES_GILLKIN
	showmonpic SPECIES_GILLKIN, 10, 3
	playmoncry SPECIES_GILLKIN, CRY_MODE_NORMAL
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_PresentWater, MSGBOX_DEFAULT
	waitmoncry
	hidemonpic
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_LinneaCute, MSGBOX_DEFAULT
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_YouFirst, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M16
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_CorvinFine, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M17
	waitmovement 0
	setvar VAR_CORALIA_LAB, 2
	releaseall
	end

CoraliaIsle_Lab_EventScript_Leave::
	lockall
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_DontLeave, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M18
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
	playbgm MUS_TM_ENC_LINNEA, FALSE
	applymovement LOCALID_CORALIA_LAB_LINNEA, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M19
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M20
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M21
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_LinneaChallenge, MSGBOX_DEFAULT
	closemessage
	trainerbattle_earlyrival TRAINER_ISLE_LINNEA_LAB, RIVAL_BATTLE_HEAL_AFTER, CoraliaIsle_Lab_Text_LinneaDefeat, CoraliaIsle_Lab_Text_LinneaVictory
	call_if_eq VAR_RESULT, TRUE, CoraliaIsle_Lab_EventScript_LinneaWon
	call_if_eq VAR_RESULT, FALSE, CoraliaIsle_Lab_EventScript_LinneaLost
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M22
	waitmovement 0
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_CedarHeals, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	playbgm MUS_TM_ENC_CORVIN, FALSE
	applymovement LOCALID_CORALIA_LAB_CORVIN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M23
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_CorvinChallenge, MSGBOX_DEFAULT
	closemessage
	trainerbattle_earlyrival TRAINER_ISLE_CORVIN_1, RIVAL_BATTLE_HEAL_AFTER, CoraliaIsle_Lab_Text_CorvinDefeat, CoraliaIsle_Lab_Text_CorvinVictory
	call_if_eq VAR_RESULT, TRUE, CoraliaIsle_Lab_EventScript_CorvinWon
	call_if_eq VAR_RESULT, FALSE, CoraliaIsle_Lab_EventScript_CorvinLost
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_LinneaWow, MSGBOX_DEFAULT
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M24
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M25
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M26
	waitmovement 0
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_CedarHealsAgain, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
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
	call CoraliaIsle_Lab_EventScript_ExpShare
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_GoAndExplore, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M27
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_CorvinLeaves, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M28
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M29
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_CORALIA_LAB_CORVIN
	delay 20
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M30
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M31
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_LinneaLeaves, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_POTION, 3
	closemessage
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M32
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M33
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_CORALIA_LAB_LINNEA
	setvar VAR_CORALIA_LAB, 3
	releaseall
	end

CoraliaIsle_Lab_EventScript_LinneaWon::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_LinneaWon, MSGBOX_DEFAULT
	return

CoraliaIsle_Lab_EventScript_LinneaLost::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_LinneaLost, MSGBOX_DEFAULT
	return

CoraliaIsle_Lab_EventScript_CorvinWon::
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_CorvinWon, MSGBOX_DEFAULT
	return

CoraliaIsle_Lab_EventScript_CorvinLost::
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_CorvinLost, MSGBOX_DEFAULT
	return

@ What the engine wants to be set once the adventure has started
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

@ with the Pokedex; games from before get it when they talk to PROF. ZEDER
CoraliaIsle_Lab_EventScript_ExpShare::
	checkitem ITEM_EXP_SHARE
	goto_if_eq VAR_RESULT, TRUE, CoraliaIsle_Lab_EventScript_HasExpShare
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_ExpShare, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_EXP_SHARE
	goto_if_eq VAR_RESULT, FALSE, CoraliaIsle_Lab_EventScript_HasExpShare
	setflag FLAG_EXP_SHARE
	closemessage
CoraliaIsle_Lab_EventScript_HasExpShare::
	return

CoraliaIsle_Lab_EventScript_Zeder::
	lock
	faceplayer
	goto_if_eq VAR_CORALIA_LAB, 2, CoraliaIsle_Lab_EventScript_ZederChoose
	call CoraliaIsle_Lab_EventScript_ExpShare
	call CoraliaIsle_Lab_EventScript_ZederStory
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_ZederRest, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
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
	goto_if_ge VAR_CORALIA_TOWER, 11, CoraliaIsle_Lab_EventScript_LinneaChart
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
	call CoraliaIsle_Lab_EventScript_AideQuest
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
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M34
	waitmovement 0
	removeobject LOCALID_CORALIA_LAB_BALL_GRASS
	bufferspeciesname STR_VAR_1, SPECIES_FERNAWN
	playmoncry SPECIES_FERNAWN, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M35
	waitmovement 0
	return

CoraliaIsle_Lab_EventScript_LinneaTakesGrass::
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M36
	waitmovement 0
	removeobject LOCALID_CORALIA_LAB_BALL_GRASS
	bufferspeciesname STR_VAR_1, SPECIES_FERNAWN
	playmoncry SPECIES_FERNAWN, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M37
	waitmovement 0
	return

CoraliaIsle_Lab_EventScript_CorvinTakesFire::
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M38
	waitmovement 0
	removeobject LOCALID_CORALIA_LAB_BALL_FIRE
	bufferspeciesname STR_VAR_1, SPECIES_KINDLUP
	playmoncry SPECIES_KINDLUP, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M39
	waitmovement 0
	return

CoraliaIsle_Lab_EventScript_LinneaTakesFire::
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M40
	waitmovement 0
	removeobject LOCALID_CORALIA_LAB_BALL_FIRE
	bufferspeciesname STR_VAR_1, SPECIES_KINDLUP
	playmoncry SPECIES_KINDLUP, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M41
	waitmovement 0
	return

CoraliaIsle_Lab_EventScript_CorvinTakesWater::
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M42
	waitmovement 0
	removeobject LOCALID_CORALIA_LAB_BALL_WATER
	bufferspeciesname STR_VAR_1, SPECIES_GILLKIN
	playmoncry SPECIES_GILLKIN, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M43
	waitmovement 0
	return

CoraliaIsle_Lab_EventScript_LinneaTakesWater::
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M44
	waitmovement 0
	removeobject LOCALID_CORALIA_LAB_BALL_WATER
	bufferspeciesname STR_VAR_1, SPECIES_GILLKIN
	playmoncry SPECIES_GILLKIN, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M45
	waitmovement 0
	return

@ in older games, the PROFESSOR has long been in HOENN; he comes back for this
CoraliaIsle_Lab_EventScript_ZederIsBack::
	clearflag FLAG_TEMP_HIDE_ZEDER
	return

CoraliaIsle_Lab_EventScript_BothAreBack::
	clearflag FLAG_TEMP_HIDE_CORVIN
CoraliaIsle_Lab_EventScript_LinneaIsBack::
	clearflag FLAG_TEMP_HIDE_LINNEA
	return

CoraliaIsle_Lab_EventScript_ChartIsGone::
	lockall
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M46
	waitmovement 0
	applymovement LOCALID_CORALIA_LAB_ZEDER, Common_Movement_ExclamationMark
	applymovement LOCALID_CORALIA_LAB_LINNEA, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M47
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_RobbedLinnea, MSGBOX_DEFAULT
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_RobbedCedar, MSGBOX_DEFAULT
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_RobbedChart, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M48
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_RobbedCorvin, MSGBOX_DEFAULT
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_RobbedGo, MSGBOX_DEFAULT
	closemessage
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	setvar VAR_CORALIA_TOWER, 12
	releaseall
	end

CoraliaIsle_Lab_EventScript_ChartIsBack::
	lockall
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M49
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_BackCorvin, MSGBOX_DEFAULT
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_BackCedar, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	delay 20
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M50
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M51
	waitmovement 0
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_BackLights, MSGBOX_DEFAULT
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_BackShadow, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_BackLinnea, MSGBOX_DEFAULT
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_BackPalmera, MSGBOX_DEFAULT
	call CoraliaIsle_Lab_EventScript_GiveMap
	applymovement LOCALID_CORALIA_LAB_LINNEA, Common_Movement_ExclamationMark
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_BackTogether, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Lab_Text_BackAlone, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_LAB_CORVIN, CoraliaIsle_Lab_Movement_M52
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M53
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_CORALIA_LAB_CORVIN
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M54
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_BackPier, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_LAB_LINNEA, CoraliaIsle_Lab_Movement_M55
	applymovement LOCALID_PLAYER, CoraliaIsle_Lab_Movement_M56
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_CORALIA_LAB_LINNEA
	setvar VAR_CORALIA_TOWER, 14
	releaseall
	end

CoraliaIsle_Lab_EventScript_GiveMap::
	goto_if_set FLAG_RECEIVED_CEDAR_MAP, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_CEDAR_MAP
	checkitem ITEM_TOWN_MAP
	call_if_eq VAR_RESULT, FALSE, CoraliaIsle_Lab_EventScript_TownMap
	giveitem ITEM_ULTRA_BALL, 5
	return

CoraliaIsle_Lab_EventScript_TownMap::
	giveitem ITEM_TOWN_MAP
	return

CoraliaIsle_Lab_EventScript_ZederStory::
	call_if_eq VAR_CORALIA_TOWER, 0, CoraliaIsle_Lab_EventScript_ZederDream
	call_if_eq VAR_CORALIA_TOWER, 12, CoraliaIsle_Lab_EventScript_ZederChart
	call_if_eq VAR_CORALIA_TOWER, 14, CoraliaIsle_Lab_EventScript_ZederPier
	call_if_eq VAR_CORALIA_TOWER, 15, CoraliaIsle_Lab_EventScript_ZederPier
	return

CoraliaIsle_Lab_EventScript_ZederDream::
	goto_if_ge VAR_CORALIA_DREAM, 5, CoraliaIsle_Lab_EventScript_ZederMist
	goto_if_ge VAR_CORALIA_CIRCLE, 1, CoraliaIsle_Lab_EventScript_ZederCircle
	return

CoraliaIsle_Lab_EventScript_ZederMist::
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_CedarMist, MSGBOX_DEFAULT
	return

CoraliaIsle_Lab_EventScript_ZederCircle::
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_CedarCircle, MSGBOX_DEFAULT
	return

CoraliaIsle_Lab_EventScript_ZederChart::
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_RobbedGo, MSGBOX_DEFAULT
	return

CoraliaIsle_Lab_EventScript_ZederPier::
	goto_if_lt VAR_CORALIA_NIGHT, 3, CoraliaIsle_Lab_EventScript_ZederParty
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_CedarNight, MSGBOX_DEFAULT
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_CedarPier, MSGBOX_DEFAULT
	return

CoraliaIsle_Lab_EventScript_ZederParty::
	goto_if_ge VAR_CORALIA_TOWER, 15, CoraliaIsle_Lab_EventScript_ZederOnlyPier
	goto_if_ge VAR_CORALIA_NIGHT, 1, CoraliaIsle_Lab_EventScript_ZederFeast
	goto_if_lt VAR_CORALIA_BOAT, 2, CoraliaIsle_Lab_EventScript_ZederBoat
CoraliaIsle_Lab_EventScript_ZederFeast::
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_CedarParty, MSGBOX_DEFAULT
	return

CoraliaIsle_Lab_EventScript_ZederBoat::
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_CedarBoat, MSGBOX_DEFAULT
	return

@ games in which CORVIN was beaten before the last night existed
CoraliaIsle_Lab_EventScript_ZederOnlyPier::
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_Lab_Text_CedarPier, MSGBOX_DEFAULT
	return

CoraliaIsle_Lab_EventScript_LinneaChart::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lab_Text_RobbedStay, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Lab_EventScript_AideQuest::
	goto_if_ge VAR_QUEST_TRACES, 3, Common_EventScript_NopReturn
	goto_if_lt VAR_CORALIA_LAB, 3, Common_EventScript_NopReturn
	goto_if_eq VAR_QUEST_TRACES, 2, CoraliaIsle_Lab_EventScript_AideHears
	goto_if_eq VAR_QUEST_TRACES, 1, CoraliaIsle_Lab_EventScript_AideWaits
	msgbox CoraliaIsle_Lab_Text_AideAsks, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lab_EventScript_AideLater
	playfanfare MUS_OBTAIN_ITEM
	message CoraliaIsle_Lab_Text_GotMeter
	waitmessage
	waitfanfare
	setvar VAR_QUEST_TRACES, 1
CoraliaIsle_Lab_EventScript_AideWaits::
	msgbox CoraliaIsle_Lab_Text_AideWaits, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Lab_EventScript_AideLater::
	msgbox CoraliaIsle_Lab_Text_AideLater, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Lab_EventScript_AideHears::
	msgbox CoraliaIsle_Lab_Text_AideHears, MSGBOX_DEFAULT
	closemessage
	playse SE_M_BITE
	delay 30
	playse SE_M_BITE
	delay 30
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playmoncry SPECIES_SABLEYE, CRY_MODE_ENCOUNTER
	msgbox CoraliaIsle_Lab_Text_EaterFound, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_SABLEYE, 11, ITEM_NONE
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, CoraliaIsle_Lab_EventScript_EaterEats
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, CoraliaIsle_Lab_EventScript_EaterEats
	goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, CoraliaIsle_Lab_EventScript_EaterEats
	call_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, CoraliaIsle_Lab_EventScript_EaterGoes
	msgbox CoraliaIsle_Lab_Text_EaterMark, MSGBOX_DEFAULT
	msgbox CoraliaIsle_Lab_Text_AideThanks, MSGBOX_DEFAULT
	giveitem ITEM_SCOPE_LENS, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setvar VAR_QUEST_TRACES, 3
	msgbox CoraliaIsle_Lab_Text_AideTells, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Lab_EventScript_EaterGoes::
	msgbox CoraliaIsle_Lab_Text_EaterGoes, MSGBOX_DEFAULT
	return

CoraliaIsle_Lab_EventScript_EaterEats::
	msgbox CoraliaIsle_Lab_Text_EaterEats, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Lab_Movement_M0:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

CoraliaIsle_Lab_Movement_M1:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	step_end

CoraliaIsle_Lab_Movement_M2:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lab_Movement_M3:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lab_Movement_M4:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lab_Movement_M5:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M6:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M7:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M8:
	walk_in_place_faster_down
	delay_16
	walk_in_place_faster_up
	delay_16
	step_end

CoraliaIsle_Lab_Movement_M9:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lab_Movement_M10:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_down
	step_end

CoraliaIsle_Lab_Movement_M11:
	delay_16
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M12:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lab_Movement_M13:
	walk_in_place_faster_right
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
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M18:
	walk_up
	step_end

CoraliaIsle_Lab_Movement_M19:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lab_Movement_M20:
	walk_down
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lab_Movement_M21:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lab_Movement_M22:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M23:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lab_Movement_M24:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M25:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M26:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M27:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lab_Movement_M28:
	walk_down
	walk_down
	walk_down
	walk_left
	walk_down
	step_end

CoraliaIsle_Lab_Movement_M29:
	delay_16
	walk_in_place_faster_right
	delay_16
	delay_16
	walk_in_place_faster_down
	step_end

CoraliaIsle_Lab_Movement_M30:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lab_Movement_M31:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lab_Movement_M32:
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_down
	step_end

CoraliaIsle_Lab_Movement_M33:
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_down
	step_end

CoraliaIsle_Lab_Movement_M34:
	walk_left
	walk_left
	walk_left
	walk_up
	delay_16
	step_end

CoraliaIsle_Lab_Movement_M35:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M36:
	walk_right
	walk_up
	delay_16
	step_end

CoraliaIsle_Lab_Movement_M37:
	walk_down
	walk_left
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M38:
	walk_left
	walk_left
	walk_up
	delay_16
	step_end

CoraliaIsle_Lab_Movement_M39:
	walk_down
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M40:
	walk_right
	walk_right
	walk_up
	delay_16
	step_end

CoraliaIsle_Lab_Movement_M41:
	walk_down
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M42:
	walk_left
	walk_up
	delay_16
	step_end

CoraliaIsle_Lab_Movement_M43:
	walk_down
	walk_right
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M44:
	walk_right
	walk_right
	walk_right
	walk_up
	delay_16
	step_end

CoraliaIsle_Lab_Movement_M45:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M46:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

CoraliaIsle_Lab_Movement_M47:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lab_Movement_M48:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lab_Movement_M49:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

CoraliaIsle_Lab_Movement_M50:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lab_Movement_M51:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lab_Movement_M52:
	walk_down
	walk_down
	walk_down
	walk_left
	walk_down
	step_end

CoraliaIsle_Lab_Movement_M53:
	delay_16
	walk_in_place_faster_right
	delay_16
	delay_16
	walk_in_place_faster_down
	step_end

CoraliaIsle_Lab_Movement_M54:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lab_Movement_M55:
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_down
	step_end

CoraliaIsle_Lab_Movement_M56:
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_down
	step_end

CoraliaIsle_Lab_Text_CorvinLate:
	tm_de 281
	.string "You're late. Three minutes.$"

CoraliaIsle_Lab_Text_LinneaLate:
	tm_de 303
	.string "Three minutes are nothing at all,\n"
	.string "CORVIN! We had to make a wish\l"
	.string "first!$"

CoraliaIsle_Lab_Text_CedarMachine:
	tm_de 266
	.string "Wait, wait… Don't fall apart on me\n"
	.string "now, old thing!$"

CoraliaIsle_Lab_Text_CedarMeasured:
	tm_de 267
	.string "There! The same reading as last\n"
	.string "night! At three o'clock, it\l"
	.string "measured dark energy. Right here,\l"
	.string "above the village!$"

CoraliaIsle_Lab_Text_LinneaTells:
	tm_de 307
	.string "Last night? {PLAYER} had a\n"
	.string "nightmare then! About a giant\l"
	.string "shadow!$"

CoraliaIsle_Lab_Text_CedarDream:
	tm_de 262
	.string "A shadow? {PLAYER}, is that true?\p"
	.string "And then a light came, you say? And\n"
	.string "flowers…?$"

CoraliaIsle_Lab_Text_CedarFlowers:
	tm_de 263
	.string "Flowers, in the middle of the\n"
	.string "night. That can't be a coincidence.\p"
	.string "We have to talk about that in peace\n"
	.string "some time. Not a word to the\l"
	.string "newspaper!$"

CoraliaIsle_Lab_Text_Welcome:
	tm_de 330
	.string "Ho, ho! I was the same at your age.\n"
	.string "Forgive an old man!\p"
	.string "So then: welcome to my LAB! I'm\n"
	.string "CEDAR. All of ETERNIA calls me the\l"
	.string "POKéMON PROFESSOR.$"

CoraliaIsle_Lab_Text_CorvinHurry:
	tm_de 280
	.string "Dreams, machines… Can we finally\n"
	.string "get to the POKéMON, PROF?$"

CoraliaIsle_Lab_Text_LinneaPatience:
	tm_de 306
	.string "CORVIN! Don't be so impatient!$"

CoraliaIsle_Lab_Text_ThreePokemon:
	tm_de 328
	.string "I've brought three POKéMON for you.\n"
	.string "They all come from ETERNIA, and\l"
	.string "they're at least as nervous as you\l"
	.string "are.\p"
	.string "May I introduce them?$"

CoraliaIsle_Lab_Text_PresentGrass:
	tm_de 317
	.string "On the left, {STR_VAR_1}! A GRASS\n"
	.string "POKéMON.\p"
	.string "It slept in my hat the whole way\n"
	.string "here.$"

CoraliaIsle_Lab_Text_PresentFire:
	tm_de 316
	.string "In the middle, {STR_VAR_1}! A FIRE\n"
	.string "POKéMON.\p"
	.string "It has already burned a hole in my\n"
	.string "coat.$"

CoraliaIsle_Lab_Text_PresentWater:
	tm_de 318
	.string "And on the right, {STR_VAR_1}! A\n"
	.string "WATER POKéMON.\p"
	.string "It would have loved to swim here by\n"
	.string "itself.$"

CoraliaIsle_Lab_Text_LinneaCute:
	tm_de 301
	.string "Oh, they're all so cute!$"

CoraliaIsle_Lab_Text_YouFirst:
	tm_de 332
	.string "{PLAYER}, after a night like that,\n"
	.string "you may go first. Step up to the\l"
	.string "table and take your time!$"

CoraliaIsle_Lab_Text_CorvinFine:
	tm_de 279
	.string "Hmpf. Fine by me. I'll just take\n"
	.string "the one that beats yours.$"

CoraliaIsle_Lab_Text_DontLeave:
	tm_de 287
	.string "Hold on, {PLAYER}! Your partner is\n"
	.string "still waiting on the table.$"

CoraliaIsle_Lab_Text_FromTheFront:
	tm_de 294
	.string "Do come around to the front of the\n"
	.string "table, please.$"

CoraliaIsle_Lab_Text_TakeYourTime:
	tm_de 327
	.string "Take your time. A choice like this\n"
	.string "is only made once.$"

CoraliaIsle_Lab_Text_ChooseGrass:
	tm_de 273
	.string "This is {STR_VAR_1}, the GRASS\n"
	.string "POKéMON. It's gentle and never\l"
	.string "gives up.\p"
	.string "Shall it be your partner?$"

CoraliaIsle_Lab_Text_ChooseFire:
	tm_de 272
	.string "This is {STR_VAR_1}, the FIRE\n"
	.string "POKéMON. It's brave and has a warm\l"
	.string "heart.\p"
	.string "Shall it be your partner?$"

CoraliaIsle_Lab_Text_ChooseWater:
	tm_de 274
	.string "This is {STR_VAR_1}, the WATER\n"
	.string "POKéMON. It's cheerful and always\l"
	.string "curious.\p"
	.string "Shall it be your partner?$"

CoraliaIsle_Lab_Text_Received:
	tm_de 319
	.string "{PLAYER} received {STR_VAR_1} from\n"
	.string "PROF. CEDAR!$"

CoraliaIsle_Lab_Text_CorvinTook:
	tm_de 284
	.string "{STR_VAR_1}. Just as I planned.\p"
	.string "You should have learned the type\n"
	.string "chart, {PLAYER}.$"

CoraliaIsle_Lab_Text_LinneaTook:
	tm_de 308
	.string "Then you belong to me! Hello,\n"
	.string "{STR_VAR_1}!\p"
	.string "Oh, look! It winked at me!$"

CoraliaIsle_Lab_Text_Partners:
	tm_de 314
	.string "Splendid! Three TRAINERS, three\n"
	.string "partners. From today on, you'll\l"
	.string "grow together.$"

CoraliaIsle_Lab_Text_LinneaChallenge:
	tm_de 299
	.string "Oh, I can't wait any longer!\n"
	.string "{PLAYER}, shall we try it out right\l"
	.string "away?\p"
	.string "A real battle, just the two of us!\n"
	.string "But be nice to {STR_VAR_1}, okay?$"

CoraliaIsle_Lab_Text_LinneaDefeat:
	tm_de 302
	.string "Oh! You two were faster!$"

CoraliaIsle_Lab_Text_LinneaVictory:
	tm_de 309
	.string "We won? Really?$"

CoraliaIsle_Lab_Text_LinneaWon:
	tm_de 310
	.string "That was our very first victory!\n"
	.string "But you were so close!$"

CoraliaIsle_Lab_Text_LinneaLost:
	tm_de 305
	.string "That was great! Your two hearts are\n"
	.string "already beating in time!$"

CoraliaIsle_Lab_Text_CedarHeals:
	tm_de 264
	.string "Bravo, both of you! Now let me just\n"
	.string "get your POKéMON fit again.$"

CoraliaIsle_Lab_Text_CedarHealsAgain:
	tm_de 265
	.string "What a battle! Quickly, let me take\n"
	.string "care of your POKéMON once more.$"

CoraliaIsle_Lab_Text_CorvinChallenge:
	tm_de 276
	.string "Enough warming up. Now it's my\n"
	.string "turn.\p"
	.string "{PLAYER}! Let's see which of us\n"
	.string "chose better!$"

CoraliaIsle_Lab_Text_CorvinDefeat:
	tm_de 278
	.string "What? But I had the better type!$"

CoraliaIsle_Lab_Text_CorvinVictory:
	tm_de 285
	.string "Exactly as I calculated.$"

CoraliaIsle_Lab_Text_CorvinWon:
	tm_de 286
	.string "See? Preparation is everything.\p"
	.string "But… you didn't give up. Not bad.$"

CoraliaIsle_Lab_Text_CorvinLost:
	tm_de 283
	.string "So there's more to it than the type\n"
	.string "chart…\p"
	.string "Enjoy it. That won't happen a\n"
	.string "second time.$"

CoraliaIsle_Lab_Text_LinneaWow:
	tm_de 311
	.string "Wow! That was so exciting! I forgot\n"
	.string "to breathe!$"

CoraliaIsle_Lab_Text_WhatABattle:
	tm_de 331
	.string "Two battles, one right after the\n"
	.string "other, and that on the very first\l"
	.string "day! I haven't seen that in a long\l"
	.string "time.$"

CoraliaIsle_Lab_Text_Pokedex:
	tm_de 315
	.string "Now for my request. ETERNIA is full\n"
	.string "of POKéMON nobody has ever\l"
	.string "described.\p"
	.string "Each of you gets a POKéDEX from me.\n"
	.string "Help me fill it!$"

CoraliaIsle_Lab_Text_ReceivedPokedex:
	tm_de 320
	.string "{PLAYER} received the POKéDEX!$"

CoraliaIsle_Lab_Text_ExplainPokedex:
	tm_de 293
	.string "It records every POKéMON you meet.\n"
	.string "If you catch one, it learns much\l"
	.string "more.\p"
	.string "And for that you'll need these!$"

CoraliaIsle_Lab_Text_ExpShare:
	tm_de 292
	.string "And take this EXP. SHARE. With it,\n"
	.string "your whole team learns from every\l"
	.string "battle.\p"
	.string "Too easy for you? Then switch it\n"
	.string "off in the KEY ITEMS of your BAG.$"

CoraliaIsle_Lab_Text_GoAndExplore:
	tm_de 297
	.string "The paths of the isle are open to\n"
	.string "you now. Follow the INLAND PATH\l"
	.string "north to MOSSGROVE, there's a GYM\l"
	.string "there.\p"
	.string "And keep your eyes open. If you see\n"
	.string "a strange shadow somewhere, come to\l"
	.string "me at once!$"

CoraliaIsle_Lab_Text_CorvinLeaves:
	tm_de 282
	.string "I'm going to MOSSGROVE. There's a\n"
	.string "GYM there.\p"
	.string "Try to keep up, {PLAYER}.$"

CoraliaIsle_Lab_Text_LinneaLeaves:
	tm_de 304
	.string "He means it nicely. I think.\p"
	.string "I'll run after him so that he\n"
	.string "doesn't get lost. See you in\l"
	.string "MOSSGROVE! Always follow the INLAND\l"
	.string "PATH, north of the village.\p"
	.string "Oh, and take these with you!$"

CoraliaIsle_Lab_Text_LinneaChoose:
	tm_de 300
	.string "I like all three of them! How are\n"
	.string "you supposed to choose?$"

CoraliaIsle_Lab_Text_CorvinChoose:
	tm_de 277
	.string "Grass beats water, water beats\n"
	.string "fire, fire beats grass. So choose\l"
	.string "wisely.$"

CoraliaIsle_Lab_Text_ZederRest:
	tm_de 333
	.string "Back already, {PLAYER}? Let your\n"
	.string "POKéMON rest for a moment.$"

CoraliaIsle_Lab_Text_ZederSeeYou:
	tm_de 334
	.string "All fit! And {PLAYER}… if you ever\n"
	.string "have a dream like that again, tell\l"
	.string "me. I'm always here.$"

CoraliaIsle_Lab_Text_Aide:
	tm_de 242
	.string "The PROFESSOR hasn't slept all\n"
	.string "night. And why? Because of the\l"
	.string "anticipation!$"

CoraliaIsle_Lab_Text_AideAlone:
	tm_de 243
	.string "PROF. CEDAR is travelling.\p"
	.string "I look after the LAB here. And\n"
	.string "after the biscuits.$"

CoraliaIsle_Lab_Text_Books:
	tm_de 259
	.string "“The Legend of the Tourmaline”,\n"
	.string "“Light and Shadow”, “1000 Kinds of\l"
	.string "Moss”…\p"
	.string "There's a cedar leaf between the\n"
	.string "pages.$"

CoraliaIsle_Lab_Text_Machine:
	tm_de 312
	.string "A machine with a lot of little\n"
	.string "lamps. It hums softly to itself.$"

CoraliaIsle_Lab_Text_Map:
	tm_de 313
	.string "A map of CORALIA ISLE. Somebody has\n"
	.string "marked the lighthouse with a red\l"
	.string "cross.\p"
	.string "“Measured strange light at night!”$"

CoraliaIsle_Lab_Text_Glass:
	tm_de 295
	.string "A little forest behind glass.\n"
	.string "Something is asleep under the\l"
	.string "leaves.$"

CoraliaIsle_Lab_Text_Tubes:
	tm_de 329
	.string "Something bubbles in the glass\n"
	.string "tubes. The label says: “Moon water.\l"
	.string "Do not drink!”$"

CoraliaIsle_Lab_Text_Globe:
	tm_de 296
	.string "A globe. ETERNIA is so small on it\n"
	.string "that your thumb covers it\l"
	.string "completely.$"

CoraliaIsle_Lab_Text_Computer:
	tm_de 275
	.string "“Dear colleague, the shadow has\n"
	.string "been seen again…”\p"
	.string "Better not read any further.$"

CoraliaIsle_Lab_Text_CedarMist:
	tm_de 268
	.string "A mist made of nightmares, and a\n"
	.string "black pearl?! My machine jumped off\l"
	.string "the table at that very moment!\p"
	.string "The reading was the same as on the\n"
	.string "night of your dream, {PLAYER}.\l"
	.string "Something is searching for us. Or…\l"
	.string "for something that is here.$"

CoraliaIsle_Lab_Text_CedarCircle:
	tm_de 261
	.string "A bare circle on the INLAND PATH?\n"
	.string "And flowers that come back when\l"
	.string "your POKéMON touches them?\p"
	.string "My measuring stick is shaking. No,\n"
	.string "wait, that's my hand. Tell me about\l"
	.string "everything strange you see,\l"
	.string "{PLAYER}!$"

CoraliaIsle_Lab_Text_RobbedLinnea:
	tm_de 325
	.string "{PLAYER}! We've come too late!\n"
	.string "They've already been here!$"

CoraliaIsle_Lab_Text_RobbedCedar:
	tm_de 321
	.string "Two people in white. So polite!\n"
	.string "They praised my biscuits, and then\l"
	.string "there was a flash…\p"
	.string "When I could see again, there was\n"
	.string "only a pale spot left on the wall.$"

CoraliaIsle_Lab_Text_RobbedChart:
	tm_de 322
	.string "The old sea chart! It shows the\n"
	.string "only route from our isle to\l"
	.string "ETERNIA, and eighteen strange signs\l"
	.string "over there. It's older than this\l"
	.string "village.\p"
	.string "What does TEAM LICHT want with it?\n"
	.string "Nothing good, that's for sure!$"

CoraliaIsle_Lab_Text_RobbedCorvin:
	tm_de 323
	.string "CORVIN ran after them right away!\n"
	.string "Without saying a word. As always!$"

CoraliaIsle_Lab_Text_RobbedGo:
	tm_de 324
	.string "They ran towards the BEACH IN THE\n"
	.string "WEST. That's where they must have\l"
	.string "their boat!\p"
	.string "Hurry, {PLAYER}! CORVIN is all on\n"
	.string "his own!$"

CoraliaIsle_Lab_Text_RobbedStay:
	tm_de 326
	.string "I'm keeping an eye on the PROF.\n"
	.string "He's already on his third pot of\l"
	.string "tea.\p"
	.string "Please help CORVIN! The BEACH IN\n"
	.string "THE WEST!$"

CoraliaIsle_Lab_Text_BackCorvin:
	tm_de 252
	.string "Here's your chart, PROF. A bit\n"
	.string "sandy.\p"
	.string "{PLAYER} helped. A little.$"

CoraliaIsle_Lab_Text_BackCedar:
	tm_de 251
	.string "Ho, ho! You three are priceless!\n"
	.string "Let me hang it up right away…$"

CoraliaIsle_Lab_Text_BackLights:
	tm_de 253
	.string "Look: our isle lies all alone out\n"
	.string "here in the sea, with its one\l"
	.string "little lighthouse. And over there\l"
	.string "is the mainland, ETERNIA.\p"
	.string "Eighteen signs are drawn on the\n"
	.string "chart, one for each type. The leaf\l"
	.string "stands for our BLOSSOM WOODS. The\l"
	.string "other seventeen are scattered all\l"
	.string "over the mainland!$"

CoraliaIsle_Lab_Text_BackShadow:
	tm_de 257
	.string "And here, in the corner: a crystal,\n"
	.string "broken into a bright half and a\l"
	.string "dark one. An old legend calls it\l"
	.string "the TOURMALINE.\p"
	.string "TEAM LICHT wants its light. And\n"
	.string "your nightmare, {PLAYER}, smells of\l"
	.string "its shadow. I'm certain that the\l"
	.string "two belong together. But I'll only\l"
	.string "find out over there, on the\l"
	.string "mainland.$"

CoraliaIsle_Lab_Text_BackLinnea:
	tm_de 254
	.string "The mainland! PROF, let us go!\n"
	.string "We've beaten SERICA, and we aren't\l"
	.string "afraid of people in white!$"

CoraliaIsle_Lab_Text_BackPalmera:
	tm_de 255
	.string "I was hoping you'd say that. The\n"
	.string "boat at the SOUTHERN BEACH goes to\l"
	.string "PALMERA, a village by the sea with\l"
	.string "a GYM of its own.\p"
	.string "Take this with you, {PLAYER}. So\n"
	.string "that you always find your way home!$"

CoraliaIsle_Lab_Text_BackTogether:
	tm_de 258
	.string "All three of us, together, over the\n"
	.string "sea! I have to pack! Do I need a\l"
	.string "pillow? I need a pillow!$"

CoraliaIsle_Lab_Text_BackAlone:
	tm_de 250
	.string "Together. Hmpf. We merely happen to\n"
	.string "be taking the same boat.\p"
	.string "…I'm going to stack the wood for\n"
	.string "tonight. Otherwise she'll do it.$"

CoraliaIsle_Lab_Text_BackPier:
	tm_de 256
	.string "He's looking forward to it, you can\n"
	.string "tell by his ears!\p"
	.string "Tonight, the whole isle is coming\n"
	.string "to the camp fire at the SOUTHERN\l"
	.string "BEACH, to say goodbye to us!\p"
	.string "But first we have to tell the\n"
	.string "sailor at the pier that we're\l"
	.string "coming. I'll run ahead!$"

CoraliaIsle_Lab_Text_CedarBoat:
	tm_de 260
	.string "The boat at the SOUTHERN BEACH?\n"
	.string "Talk to the sailor at the end of\l"
	.string "the pier, {PLAYER}!\p"
	.string "Without a sail, an anchor and a\n"
	.string "compass, nobody finds the way to\l"
	.string "ETERNIA. I know, I tried it once.\l"
	.string "In a washtub.$"

CoraliaIsle_Lab_Text_CedarParty:
	tm_de 270
	.string "A farewell party at the camp fire\n"
	.string "on the SOUTHERN BEACH! LINNEA is\l"
	.string "already collecting wood there.\p"
	.string "I'm bringing the biscuits. Those\n"
	.string "TEAM LICHT hasn't eaten.$"

CoraliaIsle_Lab_Text_CedarNight:
	tm_de 269
	.string "All three of you? The same dream?\n"
	.string "And then CALYREX himself?!\p"
	.string "Eighteen colours in eighteen\n"
	.string "TOTEMS… That's what the signs on\l"
	.string "the chart mean! {PLAYER}, you have\l"
	.string "to go to the mainland, the sooner\l"
	.string "the better!$"

CoraliaIsle_Lab_Text_CedarPier:
	tm_de 271
	.string "The others are surely waiting at\n"
	.string "the pier on the SOUTHERN BEACH\l"
	.string "already.\p"
	.string "I'll follow you with the next boat.\n"
	.string "I still have to find my hat!$"

CoraliaIsle_Lab_Text_AideAsks:
	tm_de 244
	.string "Psst! {PLAYER}! The PROFESSOR\n"
	.string "mustn't know about this yet. Since\l"
	.string "that night, black crumbs have been\l"
	.string "lying all over the isle. They're\l"
	.string "cold, and they hum!\p"
	.string "I've built a METER. But I can't\n"
	.string "leave the LAB alone. Would you\l"
	.string "measure three places for me?$"

CoraliaIsle_Lab_Text_GotMeter:
	tm_de 298
	.string "{PLAYER} received a rattling METER!$"

CoraliaIsle_Lab_Text_AideWaits:
	tm_de 249
	.string "Three places where people saw\n"
	.string "something fall:\p"
	.string "The FOUNTAIN here in the village,\n"
	.string "the old tree STUMP on the INLAND\l"
	.string "PATH, right in front of MOSSGROVE,\l"
	.string "and a TIDE POOL on the LIGHTHOUSE\l"
	.string "WAY.\p"
	.string "Just hold it there. It'll beep. If\n"
	.string "it smokes, let go.$"

CoraliaIsle_Lab_Text_AideLater:
	tm_de 246
	.string "Pity! Then I'll go myself. Some\n"
	.string "day. When I'm no longer so scared.$"

CoraliaIsle_Lab_Text_AideHears:
	tm_de 245
	.string "All three measured? And the needle\n"
	.string "points HERE? That can't be. There's\l"
	.string "nothing black in here except the\l"
	.string "coffee…\p"
	.string "…Do you hear that, too? That\n"
	.string "crunching?$"

CoraliaIsle_Lab_Text_EaterFound:
	tm_de 289
	.string "Behind the glass case, two gems\n"
	.string "light up. No, they're eyes!\p"
	.string "A SABLEYE is eating the crumbs from\n"
	.string "the sample drawer, one by one, like\l"
	.string "biscuits!$"

CoraliaIsle_Lab_Text_EaterEats:
	tm_de 288
	.string "It has crept back behind the glass\n"
	.string "case and goes on crunching as if\l"
	.string "nothing had happened.$"

CoraliaIsle_Lab_Text_EaterGoes:
	tm_de 290
	.string "SABLEYE sinks into its own shadow\n"
	.string "and is gone. Only a dark patch\l"
	.string "remains on the floor.$"

CoraliaIsle_Lab_Text_EaterMark:
	tm_de 291
	.string "It has lost something: a small\n"
	.string "ribbon, as black as the night, with\l"
	.string "a sign on it. A circle that bites\l"
	.string "its own tail.$"

CoraliaIsle_Lab_Text_AideThanks:
	tm_de 248
	.string "Wild POKéMON don't wear ribbons.\n"
	.string "Somebody SENT it. To collect the\l"
	.string "crumbs!\p"
	.string "I don't need the METER any more,\n"
	.string "I'd rather not measure anything for\l"
	.string "a while. The lens in it is good,\l"
	.string "though. Take it!$"

CoraliaIsle_Lab_Text_AideTells:
	tm_de 247
	.string "A circle without an end. ETERNITY…\n"
	.string "I'll have to tell the PROFESSOR\l"
	.string "after all.$"
