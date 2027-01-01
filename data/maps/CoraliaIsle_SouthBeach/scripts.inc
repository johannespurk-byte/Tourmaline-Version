CoraliaIsle_SouthBeach_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_SouthBeach_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CoraliaIsle_SouthBeach_OnResume
	.byte 0

CoraliaIsle_SouthBeach_OnTransition:
	setflag FLAG_VISITED_CORALIA_ISLE
	call CoraliaIsle_EventScript_CheckRoutes
	setflag FLAG_TEMP_HIDE_PARTY
	clearflag FLAG_TEMP_HIDE_GULL
	call_if_eq VAR_QUEST_SHOVEL, 2, CoraliaIsle_SouthBeach_EventScript_GullIsGone
	special Tourmaline_SetCampfire
	call_if_lt VAR_CORALIA_STATE, 3, CoraliaIsle_SouthBeach_EventScript_NoBoat
	call CoraliaIsle_SouthBeach_EventScript_ShowFarewell
	end

@ The boat comes at the end of the story (see finale.py); games that left the isle with an older version always have it
CoraliaIsle_SouthBeach_EventScript_NoBoat::
	setflag FLAG_TEMP_HIDE_BOAT
	return

CoraliaIsle_SouthBeach_OnResume:
	end

@ The fire burns from the evening until the morning, see src/tourmaline_island.c
CoraliaIsle_SouthBeach_EventScript_Fire::
CoraliaIsle_SouthBeach_EventScript_Firewood::
	lockall
	goto_if_unset FLAG_CORALIA_FIRE_OUT, CoraliaIsle_SouthBeach_EventScript_FireBurns
	msgbox CoraliaIsle_SouthBeach_Text_FireOut, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_SouthBeach_EventScript_FireBurns::
	msgbox CoraliaIsle_SouthBeach_Text_FireBurns, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_SouthBeach_EventScript_Seat::
	lock
	goto_if_eq VAR_LAST_TALKED, LOCALID_CORALIA_LISTENER, CoraliaIsle_SouthBeach_EventScript_Listener
	random 3
	goto_if_eq VAR_RESULT, 0, CoraliaIsle_SouthBeach_EventScript_Story1
	goto_if_eq VAR_RESULT, 1, CoraliaIsle_SouthBeach_EventScript_Story2
	msgbox CoraliaIsle_SouthBeach_Text_Story3, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_Story1::
	msgbox CoraliaIsle_SouthBeach_Text_Story1, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_Story2::
	msgbox CoraliaIsle_SouthBeach_Text_Story2, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_Listener::
	msgbox CoraliaIsle_SouthBeach_Text_Listener, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_Lounger::
	lockall
	msgbox CoraliaIsle_SouthBeach_Text_LieDown, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_SouthBeach_EventScript_NoRest
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox CoraliaIsle_SouthBeach_Text_Rested, MSGBOX_DEFAULT
CoraliaIsle_SouthBeach_EventScript_NoRest::
	releaseall
	end

CoraliaIsle_SouthBeach_EventScript_Beachcomber::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_CORALIA_BEACHCOMBER, CoraliaIsle_SouthBeach_EventScript_BeachcomberTomorrow
	msgbox CoraliaIsle_SouthBeach_Text_Beachcomber, MSGBOX_DEFAULT
	random 5
	call_if_eq VAR_RESULT, 0, CoraliaIsle_SouthBeach_EventScript_FindPearl
	call_if_eq VAR_RESULT, 1, CoraliaIsle_SouthBeach_EventScript_FindStardust
	call_if_eq VAR_RESULT, 2, CoraliaIsle_SouthBeach_EventScript_FindShell
	call_if_eq VAR_RESULT, 3, CoraliaIsle_SouthBeach_EventScript_FindScale
	call_if_eq VAR_RESULT, 4, CoraliaIsle_SouthBeach_EventScript_FindDiveBall
	giveitem VAR_0x8006
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_CORALIA_BEACHCOMBER
CoraliaIsle_SouthBeach_EventScript_BeachcomberTomorrow::
	msgbox CoraliaIsle_SouthBeach_Text_BeachcomberTomorrow, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_FindPearl::
	setvar VAR_0x8006, ITEM_PEARL
	return

CoraliaIsle_SouthBeach_EventScript_FindStardust::
	setvar VAR_0x8006, ITEM_STARDUST
	return

CoraliaIsle_SouthBeach_EventScript_FindShell::
	setvar VAR_0x8006, ITEM_SHOAL_SHELL
	return

CoraliaIsle_SouthBeach_EventScript_FindScale::
	setvar VAR_0x8006, ITEM_HEART_SCALE
	return

CoraliaIsle_SouthBeach_EventScript_FindDiveBall::
	setvar VAR_0x8006, ITEM_DIVE_BALL
	return

CoraliaIsle_SouthBeach_EventScript_Sailor::
	lock
	faceplayer
	call_if_ge VAR_CORALIA_TOWER, 15, CoraliaIsle_SouthBeach_EventScript_AskPalmera
	goto CoraliaIsle_SouthBeach_EventScript_StayHere

CoraliaIsle_SouthBeach_EventScript_AskPalmera::
	msgbox CoraliaIsle_SouthBeach_Text_Palmera, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Common_EventScript_NopReturn
	msgbox CoraliaIsle_SouthBeach_Text_AllAboard, MSGBOX_DEFAULT
	closemessage
	call CoraliaIsle_EventScript_ShipSounds
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 14
	setvar VAR_0x8006, 41
	special Tourmaline_StartCrossing
	waitstate
	end

CoraliaIsle_SouthBeach_EventScript_StayHere::
	msgbox CoraliaIsle_SouthBeach_Text_StayHere, MSGBOX_DEFAULT
	release
	end

@ the waves carry the boat away
CoraliaIsle_EventScript_ShipSounds::
	playse SE_SHIP
	fadescreen FADE_TO_BLACK
	delay 60
	return


CoraliaIsle_SouthBeach_EventScript_ShowFarewell::
	setflag FLAG_TEMP_HIDE_FAREWELL
	goto_if_lt VAR_CORALIA_TOWER, 14, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_BOAT
	goto_if_ge VAR_CORALIA_TOWER, 16, Common_EventScript_NopReturn
	goto_if_eq VAR_CORALIA_TOWER, 14, CoraliaIsle_SouthBeach_EventScript_BeforeFarewell
	clearflag FLAG_TEMP_HIDE_FAREWELL
	setobjectxyperm LOCALID_PIER_MOM, 43, 16
	setobjectxyperm LOCALID_PIER_LINNEA, 46, 16
	setobjectxyperm LOCALID_PIER_CORVIN, 46, 17
	setobjectxyperm LOCALID_PIER_DAD, 43, 17
	setobjectmovementtype LOCALID_PIER_MOM, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype LOCALID_PIER_LINNEA, MOVEMENT_TYPE_FACE_LEFT
	setobjectmovementtype LOCALID_PIER_CORVIN, MOVEMENT_TYPE_FACE_LEFT
	setobjectmovementtype LOCALID_PIER_DAD, MOVEMENT_TYPE_FACE_RIGHT
	return

@ the farewell comes in the morning after the last night (see stories.py)
CoraliaIsle_SouthBeach_EventScript_BeforeFarewell::
	goto_if_lt VAR_CORALIA_NIGHT, 3, CoraliaIsle_SouthBeach_EventScript_ShowParty
	clearflag FLAG_TEMP_HIDE_FAREWELL
	return

CoraliaIsle_SouthBeach_EventScript_Farewell0::
	lockall
	applymovement LOCALID_PLAYER, CoraliaIsle_SouthBeach_Movement_M0
	waitmovement 0
	goto CoraliaIsle_SouthBeach_EventScript_Farewell
	end

CoraliaIsle_SouthBeach_EventScript_Farewell1::
	lockall
	applymovement LOCALID_PLAYER, CoraliaIsle_SouthBeach_Movement_M1
	waitmovement 0
	goto CoraliaIsle_SouthBeach_EventScript_Farewell
	end

CoraliaIsle_SouthBeach_EventScript_Farewell2::
	lockall
	goto CoraliaIsle_SouthBeach_EventScript_Farewell
	end

CoraliaIsle_SouthBeach_EventScript_Farewell3::
	lockall
	applymovement LOCALID_PLAYER, CoraliaIsle_SouthBeach_Movement_M2
	waitmovement 0
	goto CoraliaIsle_SouthBeach_EventScript_Farewell
	end

CoraliaIsle_SouthBeach_EventScript_Farewell::
	applymovement LOCALID_PLAYER, CoraliaIsle_SouthBeach_Movement_M3
	waitmovement 0
	setspeaker SP_NAME_MOM
	msgbox CoraliaIsle_SouthBeach_Text_MomPacked, MSGBOX_DEFAULT
	setspeaker SP_NAME_DAD
	msgbox CoraliaIsle_SouthBeach_Text_DadProud, MSGBOX_DEFAULT
	call CoraliaIsle_SouthBeach_EventScript_MomGives
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_SouthBeach_Text_LinneaReady, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_TM_ENC_CORVIN, FALSE
	applymovement LOCALID_PIER_CORVIN, CoraliaIsle_SouthBeach_Movement_M4
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_SouthBeach_Text_CorvinStop, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_SouthBeach_Text_CorvinWhy, MSGBOX_DEFAULT
	closemessage
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_SouthBeach_Text_CorvinGo, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_CORVIN_3, CoraliaIsle_SouthBeach_Text_CorvinDefeat
	lockall
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_SouthBeach_Text_CorvinAfter, MSGBOX_DEFAULT
	applymovement LOCALID_PIER_LINNEA, CoraliaIsle_SouthBeach_Movement_M5
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_SouthBeach_Text_LinneaHug, MSGBOX_DEFAULT
	applymovement LOCALID_PIER_CORVIN, CoraliaIsle_SouthBeach_Movement_M6
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_SouthBeach_Text_CorvinNoHug, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	setvar VAR_CORALIA_TOWER, 15
	setvar VAR_CORALIA_NIGHT, 4
	fadescreen FADE_TO_BLACK
	setobjectxy LOCALID_PIER_MOM, 43, 16
	setobjectxy LOCALID_PIER_LINNEA, 46, 16
	setobjectxy LOCALID_PIER_CORVIN, 46, 17
	setobjectxy LOCALID_PIER_DAD, 43, 17
	turnobject LOCALID_PIER_MOM, DIR_EAST
	turnobject LOCALID_PIER_LINNEA, DIR_WEST
	turnobject LOCALID_PIER_CORVIN, DIR_WEST
	turnobject LOCALID_PIER_DAD, DIR_EAST
	savebgm MUS_DUMMY
	fadedefaultbgm
	delay 20
	fadescreen FADE_FROM_BLACK
	setspeaker SP_NAME_MOM
	msgbox CoraliaIsle_SouthBeach_Text_MomGoodbye, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_SouthBeach_EventScript_MomGives::
	goto_if_set FLAG_RECEIVED_MOM_COIN, Common_EventScript_NopReturn
	setspeaker SP_NAME_MOM
	msgbox CoraliaIsle_SouthBeach_Text_MomGives, MSGBOX_DEFAULT
	giveitem ITEM_AMULET_COIN
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_MOM_COIN
	return

CoraliaIsle_SouthBeach_EventScript_Mom::
	lock
	faceplayer
	call CoraliaIsle_SouthBeach_EventScript_MomGives
	setspeaker SP_NAME_MOM
	msgbox CoraliaIsle_SouthBeach_Text_MomGoodbye, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_Dad::
	lock
	faceplayer
	setspeaker SP_NAME_DAD
	msgbox CoraliaIsle_SouthBeach_Text_DadGoodbye, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_Linnea::
	lock
	faceplayer
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_SouthBeach_Text_LinneaBoat, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_Corvin::
	lock
	faceplayer
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_SouthBeach_Text_CorvinBoat, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_ShowParty::
	clearflag FLAG_TEMP_HIDE_PARTY
	return

CoraliaIsle_SouthBeach_EventScript_PartyLinnea::
	lock
	faceplayer
	call_if_unset FLAG_RECEIVED_FRIENDSHIP_BAND, CoraliaIsle_EventScript_LinneaBand
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_SouthBeach_Text_PartyFire, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_SouthBeach_Text_PartyAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_SouthBeach_EventScript_PartyLater
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_SouthBeach_Text_PartyYes, MSGBOX_DEFAULT
	closemessage
	setvar VAR_CORALIA_NIGHT, 0
	fadescreen FADE_TO_BLACK
	delay 60
	warpsilent MAP_CORALIA_ISLE_NIGHT_BEACH, 45, 11
	waitstate
	end

CoraliaIsle_SouthBeach_EventScript_PartyLater::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_SouthBeach_Text_PartyLater, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_Race::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_KRABBY_RACE, CoraliaIsle_SouthBeach_EventScript_RaceTomorrow
	msgbox CoraliaIsle_SouthBeach_Text_RaceWelcome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_SouthBeach_EventScript_RaceLater
CoraliaIsle_SouthBeach_EventScript_RaceChoose::
	setvar VAR_0x8004, 0
	msgbox CoraliaIsle_SouthBeach_Text_RaceAsk0, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, CoraliaIsle_SouthBeach_EventScript_RaceStarts
	setvar VAR_0x8004, 1
	msgbox CoraliaIsle_SouthBeach_Text_RaceAsk1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, CoraliaIsle_SouthBeach_EventScript_RaceStarts
	setvar VAR_0x8004, 2
	msgbox CoraliaIsle_SouthBeach_Text_RaceAsk2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, CoraliaIsle_SouthBeach_EventScript_RaceStarts
	msgbox CoraliaIsle_SouthBeach_Text_RaceAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, CoraliaIsle_SouthBeach_EventScript_RaceChoose
CoraliaIsle_SouthBeach_EventScript_RaceLater::
	msgbox CoraliaIsle_SouthBeach_Text_RaceLater, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_RaceStarts::
	setflag FLAG_DAILY_KRABBY_RACE
	random 3
	copyvar VAR_0x8005, VAR_RESULT
	msgbox CoraliaIsle_SouthBeach_Text_RaceReady, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_RACE_HOST, DIR_SOUTH
	applymovement LOCALID_PLAYER, CoraliaIsle_SouthBeach_Movement_M7
	waitmovement 0
	playse SE_PIN
	delay 40
	playmoncry SPECIES_KRABBY, CRY_MODE_NORMAL
	call_if_eq VAR_0x8005, 0, CoraliaIsle_SouthBeach_EventScript_RaceRun0
	call_if_eq VAR_0x8005, 1, CoraliaIsle_SouthBeach_EventScript_RaceRun1
	call_if_eq VAR_0x8005, 2, CoraliaIsle_SouthBeach_EventScript_RaceRun2
	playse SE_SUCCESS
	call_if_eq VAR_0x8005, 0, CoraliaIsle_SouthBeach_EventScript_RaceName0
	call_if_eq VAR_0x8005, 1, CoraliaIsle_SouthBeach_EventScript_RaceName1
	call_if_eq VAR_0x8005, 2, CoraliaIsle_SouthBeach_EventScript_RaceName2
	msgbox CoraliaIsle_SouthBeach_Text_RaceWinner, MSGBOX_DEFAULT
	goto_if_eq VAR_0x8004, VAR_0x8005, CoraliaIsle_SouthBeach_EventScript_RaceWon
	msgbox CoraliaIsle_SouthBeach_Text_RaceLost, MSGBOX_DEFAULT
	giveitem ITEM_FRESH_WATER
	goto CoraliaIsle_SouthBeach_EventScript_RaceEnds

CoraliaIsle_SouthBeach_EventScript_RaceWon::
	msgbox CoraliaIsle_SouthBeach_Text_RaceWon, MSGBOX_DEFAULT
	giveitem ITEM_EXP_CANDY_S, 3
CoraliaIsle_SouthBeach_EventScript_RaceEnds::
	closemessage
	applymovement LOCALID_RACER_0, CoraliaIsle_SouthBeach_Movement_M8
	applymovement LOCALID_RACER_1, CoraliaIsle_SouthBeach_Movement_M9
	applymovement LOCALID_RACER_2, CoraliaIsle_SouthBeach_Movement_M10
	waitmovement 0
CoraliaIsle_SouthBeach_EventScript_RaceTomorrow::
	msgbox CoraliaIsle_SouthBeach_Text_RaceTomorrow, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_RaceRun0::
	applymovement LOCALID_RACER_0, CoraliaIsle_SouthBeach_Movement_M11
	applymovement LOCALID_RACER_1, CoraliaIsle_SouthBeach_Movement_M12
	applymovement LOCALID_RACER_2, CoraliaIsle_SouthBeach_Movement_M13
	waitmovement 0
	return

CoraliaIsle_SouthBeach_EventScript_RaceName0::
	bufferstring STR_VAR_1, CoraliaIsle_SouthBeach_Text_RacerName0
	return

CoraliaIsle_SouthBeach_EventScript_RaceRun1::
	applymovement LOCALID_RACER_1, CoraliaIsle_SouthBeach_Movement_M14
	applymovement LOCALID_RACER_2, CoraliaIsle_SouthBeach_Movement_M15
	applymovement LOCALID_RACER_0, CoraliaIsle_SouthBeach_Movement_M16
	waitmovement 0
	return

CoraliaIsle_SouthBeach_EventScript_RaceName1::
	bufferstring STR_VAR_1, CoraliaIsle_SouthBeach_Text_RacerName1
	return

CoraliaIsle_SouthBeach_EventScript_RaceRun2::
	applymovement LOCALID_RACER_2, CoraliaIsle_SouthBeach_Movement_M17
	applymovement LOCALID_RACER_0, CoraliaIsle_SouthBeach_Movement_M18
	applymovement LOCALID_RACER_1, CoraliaIsle_SouthBeach_Movement_M19
	waitmovement 0
	return

CoraliaIsle_SouthBeach_EventScript_RaceName2::
	bufferstring STR_VAR_1, CoraliaIsle_SouthBeach_Text_RacerName2
	return

CoraliaIsle_SouthBeach_EventScript_Racer0::
	lock
	waitse
	playmoncry SPECIES_KRABBY, CRY_MODE_NORMAL
	msgbox CoraliaIsle_SouthBeach_Text_Racer0, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_SouthBeach_EventScript_Racer1::
	lock
	waitse
	playmoncry SPECIES_KRABBY, CRY_MODE_NORMAL
	msgbox CoraliaIsle_SouthBeach_Text_Racer1, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_SouthBeach_EventScript_Racer2::
	lock
	waitse
	playmoncry SPECIES_KRABBY, CRY_MODE_NORMAL
	msgbox CoraliaIsle_SouthBeach_Text_Racer2, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_SouthBeach_Movement_M0:
	walk_right
	walk_right
	walk_in_place_faster_down
	step_end

CoraliaIsle_SouthBeach_Movement_M1:
	walk_right
	walk_in_place_faster_down
	step_end

CoraliaIsle_SouthBeach_Movement_M2:
	walk_left
	walk_in_place_faster_down
	step_end

CoraliaIsle_SouthBeach_Movement_M3:
	walk_in_place_faster_down
	step_end

CoraliaIsle_SouthBeach_Movement_M4:
	walk_in_place_faster_down
	delay_16
	walk_in_place_faster_up
	step_end

CoraliaIsle_SouthBeach_Movement_M5:
	walk_in_place_faster_right
	step_end

CoraliaIsle_SouthBeach_Movement_M6:
	walk_in_place_faster_left
	step_end

CoraliaIsle_SouthBeach_Movement_M7:
	walk_in_place_faster_down
	step_end

CoraliaIsle_SouthBeach_Movement_M8:
	face_down
	lock_facing_direction
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	unlock_facing_direction
	step_end

CoraliaIsle_SouthBeach_Movement_M9:
	face_down
	lock_facing_direction
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	unlock_facing_direction
	step_end

CoraliaIsle_SouthBeach_Movement_M10:
	face_down
	lock_facing_direction
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	unlock_facing_direction
	step_end

CoraliaIsle_SouthBeach_Movement_M11:
	face_down
	lock_facing_direction
	walk_right
	walk_slow_right
	walk_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	unlock_facing_direction
	jump_in_place_down
	step_end

CoraliaIsle_SouthBeach_Movement_M12:
	face_down
	lock_facing_direction
	walk_fast_right
	walk_fast_right
	walk_right
	walk_right
	walk_slow_right
	walk_right
	unlock_facing_direction
	step_end

CoraliaIsle_SouthBeach_Movement_M13:
	face_down
	lock_facing_direction
	walk_fast_right
	walk_right
	walk_slow_right
	walk_right
	walk_slow_right
	walk_slow_right
	unlock_facing_direction
	step_end

CoraliaIsle_SouthBeach_Movement_M14:
	face_down
	lock_facing_direction
	walk_right
	walk_slow_right
	walk_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	unlock_facing_direction
	jump_in_place_down
	step_end

CoraliaIsle_SouthBeach_Movement_M15:
	face_down
	lock_facing_direction
	walk_fast_right
	walk_fast_right
	walk_right
	walk_right
	walk_slow_right
	walk_right
	unlock_facing_direction
	step_end

CoraliaIsle_SouthBeach_Movement_M16:
	face_down
	lock_facing_direction
	walk_fast_right
	walk_right
	walk_slow_right
	walk_right
	walk_slow_right
	walk_slow_right
	unlock_facing_direction
	step_end

CoraliaIsle_SouthBeach_Movement_M17:
	face_down
	lock_facing_direction
	walk_right
	walk_slow_right
	walk_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	unlock_facing_direction
	jump_in_place_down
	step_end

CoraliaIsle_SouthBeach_Movement_M18:
	face_down
	lock_facing_direction
	walk_fast_right
	walk_fast_right
	walk_right
	walk_right
	walk_slow_right
	walk_right
	unlock_facing_direction
	step_end

CoraliaIsle_SouthBeach_Movement_M19:
	face_down
	lock_facing_direction
	walk_fast_right
	walk_right
	walk_slow_right
	walk_right
	walk_slow_right
	walk_slow_right
	unlock_facing_direction
	step_end

CoraliaIsle_SouthBeach_EventScript_Stand::
	lockall
	message CoraliaIsle_SouthBeach_Text_Stand
	waitmessage
	pokemart CoraliaIsle_SouthBeach_Stand_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	releaseall
	end

	.align 2
CoraliaIsle_SouthBeach_Stand_Items:
	.2byte ITEM_FRESH_WATER
	.2byte ITEM_SODA_POP
	.2byte ITEM_LEMONADE
	.2byte ITEM_MOOMOO_MILK
	.2byte ITEM_CASTELIACONE
	pokemartlistend

CoraliaIsle_SouthBeach_EventScript_NotEast::
	lockall
	msgbox CoraliaIsle_Text_NoPokemonYet, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_Left
	waitmovement 0
	releaseall
	end

CoraliaIsle_SouthBeach_EventScript_Krabby1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KRABBY, CRY_MODE_NORMAL
	msgbox CoraliaIsle_SouthBeach_Text_Krabby1, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_SouthBeach_EventScript_Krabby2::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KRABBY, CRY_MODE_NORMAL
	msgbox CoraliaIsle_SouthBeach_Text_Krabby2, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_SouthBeach_EventScript_Krabby3::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KRABBY, CRY_MODE_NORMAL
	msgbox CoraliaIsle_SouthBeach_Text_Krabby3, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_SouthBeach_EventScript_GullIsGone::
	setflag FLAG_TEMP_HIDE_GULL
	return

CoraliaIsle_SouthBeach_EventScript_Wingull::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	goto_if_eq VAR_QUEST_SHOVEL, 1, CoraliaIsle_SouthBeach_EventScript_GullFlees
	msgbox CoraliaIsle_SouthBeach_Text_Wingull, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_SouthBeach_EventScript_GullFlees::
	msgbox CoraliaIsle_SouthBeach_Text_GullFlees, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_M_FLY
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_CORALIA_GULL
	setflag FLAG_TEMP_HIDE_GULL
	setvar VAR_QUEST_SHOVEL, 2
	delay 20
	fadescreen FADE_FROM_BLACK
	msgbox CoraliaIsle_SouthBeach_Text_GullGone, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_PlayerOne::
	msgbox CoraliaIsle_SouthBeach_Text_PlayerOne, MSGBOX_NPC
	end

CoraliaIsle_SouthBeach_EventScript_PlayerTwo::
	msgbox CoraliaIsle_SouthBeach_Text_PlayerTwo, MSGBOX_NPC
	end

CoraliaIsle_SouthBeach_EventScript_Tuber::
	msgbox CoraliaIsle_SouthBeach_Text_Tuber, MSGBOX_NPC
	end

CoraliaIsle_SouthBeach_EventScript_Lifeguard::
	msgbox CoraliaIsle_SouthBeach_Text_Lifeguard, MSGBOX_NPC
	end

CoraliaIsle_SouthBeach_EventScript_Customer::
	msgbox CoraliaIsle_SouthBeach_Text_Customer, MSGBOX_NPC
	end

CoraliaIsle_SouthBeach_EventScript_Gentleman::
	msgbox CoraliaIsle_SouthBeach_Text_Gentleman, MSGBOX_NPC
	end

CoraliaIsle_SouthBeach_EventScript_SignPier::
	msgbox CoraliaIsle_SouthBeach_Text_SignPier, MSGBOX_SIGN
	end

CoraliaIsle_SouthBeach_EventScript_Castle::
	msgbox CoraliaIsle_SouthBeach_Text_Castle, MSGBOX_SIGN
	end

CoraliaIsle_SouthBeach_Text_MomPacked:
	tm_de 531
	.string "There you are, my darling! LINNEA\n"
	.string "has told us everything. All of it!\l"
	.string "The lighthouse, the people in\l"
	.string "white…\p"
	.string "I've packed you sandwiches for\n"
	.string "three days. And socks!$"

CoraliaIsle_SouthBeach_Text_DadProud:
	tm_de 514
	.string "When I was your age, I stood on\n"
	.string "this very pier, too. My knees were\l"
	.string "shaking.\p"
	.string "Yours aren't. I'm proud of you,\n"
	.string "{PLAYER}.$"

CoraliaIsle_SouthBeach_Text_MomGives:
	tm_de 529
	.string "And this has brought our family\n"
	.string "luck for ages. Let a POKéMON hold\l"
	.string "it, then you'll never go hungry!$"

CoraliaIsle_SouthBeach_Text_LinneaReady:
	tm_de 527
	.string "I have my pillow, my swimsuit and\n"
	.string "eleven kinds of biscuits. We can\l"
	.string "go!$"

CoraliaIsle_SouthBeach_Text_CorvinStop:
	tm_de 510
	.string "Wait. Nobody boards this boat yet.$"

CoraliaIsle_SouthBeach_Text_CorvinWhy:
	tm_de 511
	.string "Last night, you weren't afraid. I\n"
	.string "was. In the LAB, I lost. In\l"
	.string "MOSSGROVE, I lost. My team was\l"
	.string "right, my moves were right.\p"
	.string "So it has to be me. I don't want to\n"
	.string "take that over the sea with me,\l"
	.string "{PLAYER}!\p"
	.string "Battle me one last time on this\n"
	.string "isle. Both of us at full strength!$"

CoraliaIsle_SouthBeach_Text_CorvinGo:
	tm_de 508
	.string "No calculations today. Today I'm\n"
	.string "simply battling!$"

CoraliaIsle_SouthBeach_Text_CorvinDefeat:
	tm_de 507
	.string "…And yet that was my best battle.$"

CoraliaIsle_SouthBeach_Text_CorvinAfter:
	tm_de 505
	.string "Strange. I've lost, and I'm not\n"
	.string "even angry.\p"
	.string "My grandfather always said: “A\n"
	.string "rival is a friend who doesn't let\l"
	.string "you sleep.” I thought that was\l"
	.string "nonsense.$"

CoraliaIsle_SouthBeach_Text_LinneaHug:
	tm_de 526
	.string "CORVIN! Did you just say “friend”?\n"
	.string "Come here, I have to hug you!$"

CoraliaIsle_SouthBeach_Text_CorvinNoHug:
	tm_de 509
	.string "I was quoting! That was a\n"
	.string "quotation!$"

CoraliaIsle_SouthBeach_Text_MomGoodbye:
	tm_de 530
	.string "Write to us from time to time! And\n"
	.string "come home whenever you like. Your\l"
	.string "bed is always made.\p"
	.string "The sailor is waiting at the end of\n"
	.string "the pier!$"

CoraliaIsle_SouthBeach_Text_DadGoodbye:
	tm_de 513
	.string "If the sea gets rough, look at the\n"
	.string "light behind you. It'll be burning\l"
	.string "for you every night.$"

CoraliaIsle_SouthBeach_Text_LinneaBoat:
	tm_de 525
	.string "Look, WINGULL are flying ahead of\n"
	.string "us! Come on, {PLAYER}, talk to the\l"
	.string "sailor!$"

CoraliaIsle_SouthBeach_Text_CorvinBoat:
	tm_de 506
	.string "There's a GYM in PALMERA. I'll be\n"
	.string "the first one in, just so you know.$"

CoraliaIsle_SouthBeach_Text_PartyFire:
	tm_de 534
	.string "{PLAYER}! Look, I've been\n"
	.string "collecting wood all afternoon! And\l"
	.string "CORVIN has stacked it. By size.\p"
	.string "Tonight the whole isle is coming to\n"
	.string "say goodbye to us!$"

CoraliaIsle_SouthBeach_Text_PartyAsk:
	tm_de 533
	.string "Shall we wait here together until\n"
	.string "it gets dark?$"

CoraliaIsle_SouthBeach_Text_PartyYes:
	tm_de 536
	.string "Hurray! I'll light the fire, and\n"
	.string "you count the stars!$"

CoraliaIsle_SouthBeach_Text_PartyLater:
	tm_de 535
	.string "All right, but don't be late! We\n"
	.string "won't start without you.$"

CoraliaIsle_SouthBeach_Text_RacerName0:
	tm_de 553
	.string "SCHERO$"

CoraliaIsle_SouthBeach_Text_RacerName1:
	tm_de 554
	.string "BLUBBER$"

CoraliaIsle_SouthBeach_Text_RacerName2:
	tm_de 555
	.string "FLITZ$"

CoraliaIsle_SouthBeach_Text_RaceWelcome:
	tm_de 547
	.string "Welcome to the great KRABBY RACE of\n"
	.string "CORALIA! Once a day, three stars\l"
	.string "run for fame and seaweed.\p"
	.string "Guess who wins, and you get a\n"
	.string "prize. It doesn't cost a thing! Are\l"
	.string "you in?$"

CoraliaIsle_SouthBeach_Text_RaceAsk0:
	tm_de 540
	.string "In the top lane: SCHERO! Claws like\n"
	.string "garden shears, legs like a coffee\l"
	.string "table.\p"
	.string "Are you cheering for SCHERO?$"

CoraliaIsle_SouthBeach_Text_RaceAsk1:
	tm_de 541
	.string "In the middle: BLUBBER! It breathes\n"
	.string "bubbles and dreams of the finish\l"
	.string "line.\p"
	.string "Are you cheering for BLUBBER?$"

CoraliaIsle_SouthBeach_Text_RaceAsk2:
	tm_de 542
	.string "And at the bottom: FLITZ! Its name\n"
	.string "is its programme. Usually.\p"
	.string "Are you cheering for FLITZ?$"

CoraliaIsle_SouthBeach_Text_RaceAgain:
	tm_de 539
	.string "You're hard to please! Shall I\n"
	.string "introduce them again?$"

CoraliaIsle_SouthBeach_Text_RaceLater:
	tm_de 543
	.string "What a pity! The stars will be here\n"
	.string "all day.$"

CoraliaIsle_SouthBeach_Text_RaceReady:
	tm_de 545
	.string "Claws in the starting position!\n"
	.string "Ready… set… SIDEWAYS!$"

CoraliaIsle_SouthBeach_Text_RaceWinner:
	tm_de 548
	.string "And the winner is… {STR_VAR_1}!$"

CoraliaIsle_SouthBeach_Text_RaceWon:
	tm_de 549
	.string "You've got an eye for champions!\n"
	.string "Here's your prize!$"

CoraliaIsle_SouthBeach_Text_RaceLost:
	tm_de 544
	.string "So close! Cheering makes you\n"
	.string "thirsty, so here's a consolation\l"
	.string "prize.$"

CoraliaIsle_SouthBeach_Text_RaceTomorrow:
	tm_de 546
	.string "Now the stars have to rest and eat\n"
	.string "seaweed. The next race is tomorrow!$"

CoraliaIsle_SouthBeach_Text_Racer0:
	tm_de 550
	.string "SCHERO: Kookie, kook!\p"
	.string "It snaps its claws. An autograph?$"

CoraliaIsle_SouthBeach_Text_Racer1:
	tm_de 551
	.string "BLUBBER: Blub.\p"
	.string "It's staring at the finish line.\n"
	.string "It's completely focused. Or asleep.$"

CoraliaIsle_SouthBeach_Text_Racer2:
	tm_de 552
	.string "FLITZ: Kook!\p"
	.string "It's hopping from one leg to the\n"
	.string "other. That takes a while with so\l"
	.string "many legs.$"

CoraliaIsle_SouthBeach_Text_GullFlees:
	tm_de 518
	.string "{TM_NAME}WINGULL: Gull?\p"
	.string "There's a little red shovel\n"
	.string "sticking out of its beak! It looks\l"
	.string "at you. You look at it…$"

CoraliaIsle_SouthBeach_Text_GullGone:
	tm_de 519
	.string "It flew off! To the EAST, towards\n"
	.string "the lighthouse, with the shovel.$"

CoraliaIsle_SouthBeach_Text_Palmera:
	tm_de 532
	.string "Ahoy, {PLAYER}! The sea is calm,\n"
	.string "and the wind is blowing towards the\l"
	.string "mainland.\p"
	.string "Shall we sail to PALMERA?$"

CoraliaIsle_SouthBeach_Text_AllAboard:
	tm_de 501
	.string "All aboard! Cast off!$"

CoraliaIsle_SouthBeach_Text_StayHere:
	tm_de 559
	.string "Enjoy the sun a bit longer. I'm not\n"
	.string "going anywhere.$"

CoraliaIsle_SouthBeach_Text_FireOut:
	tm_de 516
	.string "A camp fire, neatly stacked. Only\n"
	.string "cold ashes are left from last\l"
	.string "night.\p"
	.string "It will be lit again in the\n"
	.string "evening.$"

CoraliaIsle_SouthBeach_Text_FireBurns:
	tm_de 515
	.string "The camp fire crackles. It's cosy\n"
	.string "and warm here.\p"
	.string "Sparks rise up to the stars.$"

CoraliaIsle_SouthBeach_Text_Story1:
	tm_de 560
	.string "…and then the GASTLY said: “I'm not\n"
	.string "scary at all. I'm only looking for\l"
	.string "my hat!”\p"
	.string "Hahaha! And since that night, a hat\n"
	.string "has been hanging in the lighthouse.$"

CoraliaIsle_SouthBeach_Text_Story2:
	tm_de 561
	.string "They say a mighty dragon of the sea\n"
	.string "sleeps in the lake in the woods.\p"
	.string "It left its stone high above the\n"
	.string "waterfall. Only those who climb the\l"
	.string "water will ever hold it.$"

CoraliaIsle_SouthBeach_Text_Story3:
	tm_de 562
	.string "At night, the big PALOSSAND on the\n"
	.string "west beach tells the little ones a\l"
	.string "bedtime story.\p"
	.string "You don't believe me? Then listen\n"
	.string "to the wind!$"

CoraliaIsle_SouthBeach_Text_Listener:
	tm_de 528
	.string "My marshmallow is on fire!\p"
	.string "…I like them best that way.$"

CoraliaIsle_SouthBeach_Text_LieDown:
	tm_de 523
	.string "A sun lounger with a soft towel.\p"
	.string "Do you want to lie down for a\n"
	.string "while?$"

CoraliaIsle_SouthBeach_Text_Rested:
	tm_de 556
	.string "Sun, sea and the sound of the\n"
	.string "waves…\p"
	.string "You and your POKéMON feel\n"
	.string "wonderful!$"

CoraliaIsle_SouthBeach_Text_Beachcomber:
	tm_de 502
	.string "Every morning, the sea leaves\n"
	.string "something new on the beach. My eyes\l"
	.string "aren't what they used to be, but I\l"
	.string "still find everything!\p"
	.string "Look what I have today. It's yours!$"

CoraliaIsle_SouthBeach_Text_BeachcomberTomorrow:
	tm_de 503
	.string "Come back tomorrow! The sea never\n"
	.string "sleeps.$"

CoraliaIsle_SouthBeach_Text_Stand:
	tm_de 558
	.string "Ice cream and cold drinks! What\n"
	.string "would you like?$"

CoraliaIsle_SouthBeach_Text_Krabby1:
	tm_de 520
	.string "{TM_NAME}KRABBY: Kookie, kook!\p"
	.string "It raises its claws and blows\n"
	.string "bubbles.$"

CoraliaIsle_SouthBeach_Text_Krabby2:
	tm_de 521
	.string "KRABBY pinches your shoelace… and\n"
	.string "runs away sideways!$"

CoraliaIsle_SouthBeach_Text_Krabby3:
	tm_de 522
	.string "KRABBY carries a shell. It looks\n"
	.string "very busy. Better not disturb it!$"

CoraliaIsle_SouthBeach_Text_Wingull:
	tm_de 564
	.string "{TM_NAME}WINGULL: Pihyoh!\p"
	.string "It's staring at your BAG. Does it\n"
	.string "smell the ice cream?$"

CoraliaIsle_SouthBeach_Text_PlayerOne:
	tm_de 537
	.string "24 to 23 for me! One more point and\n"
	.string "she has to buy the ice cream!$"

CoraliaIsle_SouthBeach_Text_PlayerTwo:
	tm_de 538
	.string "He's been saying that for an hour.\n"
	.string "A KRABBY keeps running off with our\l"
	.string "ball!$"

CoraliaIsle_SouthBeach_Text_Tuber:
	tm_de 563
	.string "I'm building a castle! A KRABBY\n"
	.string "lives in it. It's the king!$"

CoraliaIsle_SouthBeach_Text_Lifeguard:
	tm_de 524
	.string "I keep an eye on the swimmers. The\n"
	.string "KRABBY keep an eye on me.\p"
	.string "They're harmless, by the way.\n"
	.string "Nobody battles them here. That's an\l"
	.string "old custom!$"

CoraliaIsle_SouthBeach_Text_Customer:
	tm_de 512
	.string "Lemonade or ice cream? Lemonade or\n"
	.string "ice cream…\p"
	.string "Oh, I'll take both!$"

CoraliaIsle_SouthBeach_Text_Gentleman:
	tm_de 517
	.string "I came here for a week. That was\n"
	.string "eleven years ago.$"

CoraliaIsle_SouthBeach_Text_SignPier:
	tm_de 557
	.string "PIER\p"
	.string "Fishing allowed. No running, the\n"
	.string "planks are wet!$"

CoraliaIsle_SouthBeach_Text_Castle:
	tm_de 504
	.string "There's a tiny crown on the highest\n"
	.string "tower.$"
