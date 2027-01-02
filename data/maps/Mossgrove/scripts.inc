Mossgrove_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Mossgrove_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, Mossgrove_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Mossgrove_OnFrame
	.byte 0

Mossgrove_OnTransition:
	setflag FLAG_VISITED_MOSSGROVE
	call Mossgrove_EventScript_ShowRivals
	call Mossgrove_EventScript_LinneaAfterGym
	call_if_ge VAR_CORALIA_TRIAL, 1, Mossgrove_EventScript_OpenWoods
	call Mossgrove_EventScript_CheckDream
	end

Mossgrove_EventScript_LinneaAfterGym::
	goto_if_ne VAR_CORALIA_TOWER, 0, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE01_GET, Common_EventScript_NopReturn
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_gt VAR_0x8009, 13, Common_EventScript_NopReturn
	goto_if_lt VAR_0x8009, 12, Common_EventScript_NopReturn
	goto_if_lt VAR_0x8008, 20, Common_EventScript_NopReturn
	goto_if_gt VAR_0x8008, 21, Common_EventScript_NopReturn
	setvar VAR_CORALIA_TOWER, 1
	clearflag FLAG_TEMP_HIDE_LINNEA
	setobjectxyperm LOCALID_MOSSGROVE_LINNEA, VAR_0x8008, 19
	setobjectmovementtype LOCALID_MOSSGROVE_LINNEA, MOVEMENT_TYPE_FACE_UP
	return

Mossgrove_OnFrame:
	map_script_2 VAR_CORALIA_DREAM, 1, Mossgrove_EventScript_VillageSleeps
	map_script_2 VAR_CORALIA_TOWER, 1, Mossgrove_EventScript_LinneaRuns
	.2byte 0

Mossgrove_EventScript_LinneaRuns::
	lockall
	delay 20
	playbgm MUS_TM_ENC_LINNEA, FALSE
	applymovement LOCALID_MOSSGROVE_LINNEA, Mossgrove_Movement_M0
	applymovement LOCALID_PLAYER, Mossgrove_Movement_M1
	waitmovement 0
	applymovement LOCALID_MOSSGROVE_LINNEA, Common_Movement_ExclamationMark
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaBadge, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaLight, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaComes, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MOSSGROVE_LINNEA, Mossgrove_Movement_M2
	waitmovement 0
	removeobject LOCALID_MOSSGROVE_LINNEA
	setflag FLAG_TEMP_HIDE_LINNEA
	setvar VAR_CORALIA_TOWER, 2
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

Mossgrove_EventScript_ShowRivals::
	call CoraliaIsle_Lab_EventScript_SetRivals
	goto_if_lt VAR_CORALIA_LAB, 3, Common_EventScript_NopReturn
	goto_if_unset FLAG_SYS_POKEMON_GET, Common_EventScript_NopReturn
	call_if_not_defeated TRAINER_ISLE_CORVIN_2, Mossgrove_EventScript_RivalsAtEntrance
	call_if_defeated TRAINER_ISLE_CORVIN_2, Mossgrove_EventScript_CorvinAtArena
	return

Mossgrove_EventScript_RivalsAtEntrance::
	clearflag FLAG_TEMP_HIDE_CORVIN
	clearflag FLAG_TEMP_HIDE_LINNEA
	return

Mossgrove_EventScript_CorvinAtArena::
	clearflag FLAG_TEMP_HIDE_CORVIN_2
	return

@ The whole width of the way: nobody gets past them

Mossgrove_EventScript_RivalsTrigger0::
	lockall
	setvar VAR_0x8008, 0
	goto Mossgrove_EventScript_RivalsStop
	end

Mossgrove_EventScript_RivalsTrigger1::
	lockall
	setvar VAR_0x8008, 1
	goto Mossgrove_EventScript_RivalsStop
	end

Mossgrove_EventScript_RivalsTrigger2::
	lockall
	setvar VAR_0x8008, 2
	goto Mossgrove_EventScript_RivalsStop
	end

Mossgrove_EventScript_RivalsTrigger3::
	lockall
	setvar VAR_0x8008, 3
	goto Mossgrove_EventScript_RivalsStop
	end

Mossgrove_EventScript_RivalsTrigger4::
	lockall
	setvar VAR_0x8008, 4
	goto Mossgrove_EventScript_RivalsStop
	end

Mossgrove_EventScript_RivalsTrigger5::
	lockall
	setvar VAR_0x8008, 5
	goto Mossgrove_EventScript_RivalsStop
	end

Mossgrove_EventScript_RivalsStop::
	playse SE_PIN
	applymovement LOCALID_MOSSGROVE_LINNEA, Common_Movement_ExclamationMark
	applymovement LOCALID_MOSSGROVE_CORVIN, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_TM_ENC_LINNEA, FALSE
	call_if_eq VAR_0x8008, 0, Mossgrove_EventScript_RivalsRow0
	call_if_eq VAR_0x8008, 1, Mossgrove_EventScript_RivalsRow1
	call_if_eq VAR_0x8008, 2, Mossgrove_EventScript_RivalsRow2
	call_if_eq VAR_0x8008, 3, Mossgrove_EventScript_RivalsRow3
	call_if_eq VAR_0x8008, 4, Mossgrove_EventScript_RivalsRow4
	call_if_eq VAR_0x8008, 5, Mossgrove_EventScript_RivalsRow5
	applymovement LOCALID_MOSSGROVE_LINNEA, Mossgrove_Movement_M9
	applymovement LOCALID_MOSSGROVE_CORVIN, Mossgrove_Movement_M10
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaIntro, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinWaits, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MOSSGROVE_LINNEA, Mossgrove_Movement_M11
	applymovement LOCALID_MOSSGROVE_CORVIN, Mossgrove_Movement_M12
	waitmovement 0
	goto Mossgrove_EventScript_CorvinFights
	end

Mossgrove_EventScript_RivalsRow0::
	applymovement LOCALID_PLAYER, Mossgrove_Movement_M3
	return

Mossgrove_EventScript_RivalsRow1::
	applymovement LOCALID_PLAYER, Mossgrove_Movement_M4
	return

Mossgrove_EventScript_RivalsRow2::
	applymovement LOCALID_PLAYER, Mossgrove_Movement_M5
	return

Mossgrove_EventScript_RivalsRow3::
	applymovement LOCALID_PLAYER, Mossgrove_Movement_M6
	return

Mossgrove_EventScript_RivalsRow4::
	applymovement LOCALID_PLAYER, Mossgrove_Movement_M7
	return

Mossgrove_EventScript_RivalsRow5::
	applymovement LOCALID_PLAYER, Mossgrove_Movement_M8
	return

@ In games from the time before the laboratory, the two wait here but do not stop anybody
Mossgrove_EventScript_Rivals::
	lockall
	applymovement LOCALID_MOSSGROVE_LINNEA, Common_Movement_FacePlayer
	applymovement LOCALID_MOSSGROVE_CORVIN, Common_Movement_FacePlayer
	waitmovement 0
Mossgrove_EventScript_CorvinFights::
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinHeals, MSGBOX_DEFAULT
	closemessage
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	playbgm MUS_TM_ENC_CORVIN, FALSE
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_CORVIN_2, Mossgrove_Text_CorvinDefeat
	lockall
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinAfter, MSGBOX_DEFAULT
	call_if_unset FLAG_RECEIVED_POKE_VIAL, Mossgrove_EventScript_GiveVial
	call_if_unset FLAG_RECEIVED_FRIENDSHIP_BAND, CoraliaIsle_EventScript_LinneaBand
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaTalk, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinTalk, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaGoodbye, MSGBOX_DEFAULT
	closemessage
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MOSSGROVE_LINNEA
	removeobject LOCALID_MOSSGROVE_CORVIN
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_CORVIN
	clearflag FLAG_TEMP_HIDE_CORVIN_2
	addobject LOCALID_MOSSGROVE_CORVIN_2
	call_if_eq VAR_CORALIA_LAB, 3, Mossgrove_EventScript_RivalsDone
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

Mossgrove_EventScript_RivalsDone::
	setvar VAR_CORALIA_LAB, 4
	return

@ the prize for the victory
Mossgrove_EventScript_GiveVial::
	checkitem ITEM_POKE_VIAL
	goto_if_eq VAR_RESULT, TRUE, Mossgrove_EventScript_HasVial
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaVial, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_POKE_VIAL
	closemessage
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaVialHow, MSGBOX_DEFAULT
Mossgrove_EventScript_HasVial::
	setflag FLAG_RECEIVED_POKE_VIAL
	return

@ for games in which the two were beaten before they had the prize
Mossgrove_EventScript_CorvinGivesVial::
	checkitem ITEM_POKE_VIAL
	goto_if_eq VAR_RESULT, TRUE, Mossgrove_EventScript_HasVial
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinVial, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_POKE_VIAL
	closemessage
	setflag FLAG_RECEIVED_POKE_VIAL
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinTalk, MSGBOX_DEFAULT
	return

Mossgrove_EventScript_CorvinArena::
	lock
	faceplayer
	call_if_unset FLAG_RECEIVED_POKE_VIAL, Mossgrove_EventScript_CorvinGivesVial
	goto_if_ge VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_CorvinArenaOpen
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinArena, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MOSSGROVE_CORVIN_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

Mossgrove_EventScript_CorvinArenaOpen::
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinArenaOpen, MSGBOX_DEFAULT
	release
	end

Mossgrove_Movement_M0:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

Mossgrove_Movement_M1:
	walk_in_place_faster_down
	step_end

Mossgrove_Movement_M2:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Mossgrove_Movement_M3:
	walk_down
	walk_down
	walk_right
	step_end

Mossgrove_Movement_M4:
	walk_down
	walk_right
	step_end

Mossgrove_Movement_M5:
	walk_right
	step_end

Mossgrove_Movement_M6:
	walk_up
	walk_right
	step_end

Mossgrove_Movement_M7:
	walk_up
	walk_up
	walk_right
	step_end

Mossgrove_Movement_M8:
	walk_up
	walk_up
	walk_up
	walk_right
	step_end

Mossgrove_Movement_M9:
	walk_left
	walk_left
	walk_left
	step_end

Mossgrove_Movement_M10:
	walk_left
	walk_left
	walk_left
	step_end

Mossgrove_Movement_M11:
	walk_up
	walk_in_place_faster_down
	step_end

Mossgrove_Movement_M12:
	walk_up
	walk_left
	step_end

Mossgrove_EventScript_CheckDream::
	setflag FLAG_TEMP_HIDE_SERICA
	setflag FLAG_TEMP_HIDE_NIGHTMARE
	goto_if_set FLAG_BADGE01_GET, Mossgrove_EventScript_DreamIsOver
	goto_if_ge VAR_CORALIA_DREAM, 5, Common_EventScript_NopReturn
	goto_if_lt VAR_CORALIA_TRIAL, 4, Common_EventScript_NopReturn
	call_if_eq VAR_CORALIA_DREAM, 0, Mossgrove_EventScript_DreamBegins
	setweather WEATHER_FOG_HORIZONTAL
	setflag FLAG_TEMP_HIDE_CORVIN_2
	clearflag FLAG_TEMP_HIDE_CORVIN
	clearflag FLAG_TEMP_HIDE_LINNEA
	clearflag FLAG_TEMP_HIDE_SERICA
	setobjectxyperm LOCALID_MOSSGROVE_CORVIN, 17, 20
	setobjectxyperm LOCALID_MOSSGROVE_LINNEA, 15, 20
	setobjectmovementtype LOCALID_MOSSGROVE_CORVIN, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_MOSSGROVE_LINNEA, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_MOSSGROVE_GIRL, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_MOSSGROVE_BOY, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_MOSSGROVE_OLDMAN, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_MOSSGROVE_WOMAN, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_MOSSGROVE_SHROOMISH, MOVEMENT_TYPE_FACE_DOWN
	return

Mossgrove_EventScript_DreamBegins::
	setvar VAR_CORALIA_DREAM, 1
	return

Mossgrove_EventScript_DreamIsOver::
	setvar VAR_CORALIA_DREAM, 5
	return

Mossgrove_EventScript_VillageSleeps::
	lockall
	fadedefaultbgm
	delay 30
	msgbox Mossgrove_Text_VillageQuiet, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Mossgrove_Movement_Dream0
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinShouts, MSGBOX_DEFAULT
	closemessage
	setvar VAR_CORALIA_DREAM, 2
	releaseall
	end

@ LINNEA and CORVIN also stand here before and after this chapter (see lab.py)
Mossgrove_EventScript_AskLinnea::
	goto_if_eq VAR_CORALIA_DREAM, 0, Mossgrove_EventScript_Rivals
	goto_if_ge VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_Rivals
	lock
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaSleeps, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_AskCorvin::
	goto_if_eq VAR_CORALIA_DREAM, 0, Mossgrove_EventScript_Rivals
	goto_if_ge VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_Rivals
	lock
	goto_if_eq VAR_CORALIA_DREAM, 4, Mossgrove_EventScript_CorvinSleeps
	faceplayer
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinCounts, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_CorvinSleeps::
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinAsleep, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_Serica::
	lock
	faceplayer
	goto_if_eq VAR_CORALIA_DREAM, 4, Mossgrove_EventScript_SericaWell
	goto_if_eq VAR_CORALIA_DREAM, 3, Mossgrove_EventScript_SericaWaits
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Text_SericaHello, MSGBOX_DEFAULT
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Text_SericaMist, MSGBOX_DEFAULT
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Text_SericaMint, MSGBOX_DEFAULT
	applymovement LOCALID_MOSSGROVE_CORVIN, Common_Movement_ExclamationMark
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinHelp, MSGBOX_DEFAULT
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Text_SericaTask, MSGBOX_DEFAULT
	setvar VAR_CORALIA_DREAM, 3
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Text_SericaHurry, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_SericaWaits::
	goto_if_unset FLAG_DREAM_FEATHER, Mossgrove_EventScript_SericaMissing
	goto_if_unset FLAG_DREAM_RING, Mossgrove_EventScript_SericaMissing
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Text_SericaWeaves, MSGBOX_DEFAULT
	closemessage
	lockall
	fadescreen FADE_TO_BLACK
	playse SE_M_STRING_SHOT
	delay 50
	playse SE_M_STRING_SHOT2
	delay 50
	fadescreen FADE_FROM_BLACK
	playfanfare MUS_OBTAIN_ITEM
	message Mossgrove_Text_Dreamcatcher
	waitmessage
	waitfanfare
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Text_SericaThreads, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GROVE_SERICA, Mossgrove_Movement_Dream1
	waitmovement 0
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Text_SericaBoy, MSGBOX_DEFAULT
	applymovement LOCALID_MOSSGROVE_CORVIN, Common_Movement_ExclamationMark
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinGoes, MSGBOX_DEFAULT
	closemessage
	setvar VAR_CORALIA_DREAM, 4
	releaseall
	end

Mossgrove_EventScript_SericaMissing::
	call_if_unset FLAG_DREAM_RING, Mossgrove_EventScript_SericaRing
	call_if_unset FLAG_DREAM_FEATHER, Mossgrove_EventScript_SericaFeather
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	release
	end

Mossgrove_EventScript_SericaRing::
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Text_SericaRing, MSGBOX_DEFAULT
	return

Mossgrove_EventScript_SericaFeather::
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Text_SericaFeather, MSGBOX_DEFAULT
	return

Mossgrove_EventScript_SericaWell::
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Text_SericaWell, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	release
	end

@ ------------------------------ the voice in the well
Mossgrove_EventScript_DreamWell::
	goto_if_eq VAR_QUEST_HIDE, 4, Mossgrove_EventScript_WellGame
	goto_if_eq VAR_CORALIA_DREAM, 0, Mossgrove_EventScript_Well
	goto_if_ge VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_Well
	lockall
	goto_if_eq VAR_CORALIA_DREAM, 4, Mossgrove_EventScript_CallIntoWell
	msgbox Mossgrove_Text_WellSobs, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_EventScript_CallIntoWell::
	msgbox Mossgrove_Text_WellAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Mossgrove_EventScript_WellLater
	msgbox Mossgrove_Text_WellAnswers, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	delay 20
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	playse SE_M_NIGHTMARE
	fadescreen FADE_TO_BLACK
	clearflag FLAG_TEMP_HIDE_NIGHTMARE
	addobject LOCALID_GROVE_NIGHTMARE
	delay 20
	fadescreen FADE_FROM_BLACK
	playmoncry SPECIES_MISDREAVUS, CRY_MODE_ENCOUNTER
	message Mossgrove_Text_Nightmare
	waitmessage
	waitmoncry
	waitbuttonpress
	closemessage
	setvar VAR_0x8004, TOTEM_NIGHTMARE
	special Tourmaline_StartTotemBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishTotem
	goto_if_eq VAR_RESULT, FALSE, Mossgrove_EventScript_NightmareWins
	lockall
	setvar VAR_CORALIA_DREAM, 5
	playmoncry SPECIES_MISDREAVUS, CRY_MODE_NORMAL
	msgbox Mossgrove_Text_Calm, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playmoncry SPECIES_ETERNATUS, CRY_MODE_FAINT
	delay 30
	msgbox Mossgrove_Text_BlackPearl, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setweather WEATHER_SUNNY
	doweather
	fadedefaultbgm
	delay 60
	applymovement LOCALID_MOSSGROVE_LINNEA, Common_Movement_ExclamationMark
	applymovement LOCALID_MOSSGROVE_CORVIN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_GROVE_SERICA, Mossgrove_Movement_Dream2
	applymovement LOCALID_MOSSGROVE_CORVIN, Mossgrove_Movement_Dream3
	applymovement LOCALID_MOSSGROVE_LINNEA, Mossgrove_Movement_Dream4
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaWakes, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinWakes, MSGBOX_DEFAULT
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Text_SericaPearl, MSGBOX_DEFAULT
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Text_SericaJourney, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MOSSGROVE_CORVIN, Mossgrove_Movement_Dream5
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinAsks, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MOSSGROVE_LINNEA, Mossgrove_Movement_Dream6
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaLies, MSGBOX_DEFAULT
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Text_SericaThanks, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_DREAM_BALL, 3
	closemessage
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Text_SericaOpens, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinAfterYou, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaTrains, MSGBOX_DEFAULT
	closemessage
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	getplayerxy VAR_0x8006, VAR_0x8007
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	delay 40
	warpsilent MAP_MOSSGROVE, VAR_0x8006, VAR_0x8007
	waitstate
	end

Mossgrove_EventScript_NightmareWins::
	lockall
	playse SE_M_NIGHTMARE
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_GROVE_NIGHTMARE
	setflag FLAG_TEMP_HIDE_NIGHTMARE
	delay 20
	fadescreen FADE_FROM_BLACK
	fadedefaultbgm
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Text_NightmareLost, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
Mossgrove_EventScript_WellLater::
	closemessage
	releaseall
	end

Mossgrove_EventScript_SleepHoothoot::
	lock
	goto_if_eq VAR_CORALIA_DREAM, 0, Mossgrove_EventScript_Hoothoot
	goto_if_ge VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_Hoothoot
	faceplayer
	goto_if_ne VAR_CORALIA_DREAM, 3, Mossgrove_EventScript_OwlStares
	goto_if_set FLAG_DREAM_FEATHER, Mossgrove_EventScript_OwlStares
	playmoncry SPECIES_HOOTHOOT, CRY_MODE_NORMAL
	msgbox Mossgrove_Text_OwlAwake, MSGBOX_YESNO
	waitmoncry
	goto_if_eq VAR_RESULT, NO, Mossgrove_EventScript_OwlLater
Mossgrove_EventScript_OwlRound0::
	playmoncry SPECIES_HOOTHOOT, CRY_MODE_NORMAL
	message Mossgrove_Text_OwlCall0
	waitmessage
	waitmoncry
	dynmultipush Mossgrove_Text_Owl0_0, 0
	dynmultipush Mossgrove_Text_Owl0_1, 1
	dynmultipush Mossgrove_Text_Owl0_2, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Mossgrove_EventScript_OwlLater
	goto_if_ne VAR_RESULT, 1, Mossgrove_EventScript_OwlWrong
	playse SE_SUCCESS
Mossgrove_EventScript_OwlRound1::
	playmoncry SPECIES_HOOTHOOT, CRY_MODE_NORMAL
	message Mossgrove_Text_OwlCall1
	waitmessage
	waitmoncry
	dynmultipush Mossgrove_Text_Owl1_0, 0
	dynmultipush Mossgrove_Text_Owl1_1, 1
	dynmultipush Mossgrove_Text_Owl1_2, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Mossgrove_EventScript_OwlLater
	goto_if_ne VAR_RESULT, 2, Mossgrove_EventScript_OwlWrong
	playse SE_SUCCESS
	playmoncry SPECIES_HOOTHOOT, CRY_MODE_NORMAL
	msgbox Mossgrove_Text_OwlFeather, MSGBOX_DEFAULT
	waitmoncry
	playfanfare MUS_OBTAIN_ITEM
	message Mossgrove_Text_GotFeather
	waitmessage
	waitfanfare
	setflag FLAG_DREAM_FEATHER
Mossgrove_EventScript_OwlLater::
	closemessage
	release
	end

Mossgrove_EventScript_OwlWrong::
	playse SE_FAILURE
	msgbox Mossgrove_Text_OwlWrong, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Mossgrove_EventScript_OwlRound0
	goto Mossgrove_EventScript_OwlLater

Mossgrove_EventScript_OwlStares::
	msgbox Mossgrove_Text_OwlStares, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_SleepBoy::
	lock
	goto_if_eq VAR_CORALIA_DREAM, 0, Mossgrove_EventScript_Boy
	goto_if_ge VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_Boy
	msgbox Mossgrove_Text_SleepBoy, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_SleepOldMan::
	lock
	goto_if_eq VAR_CORALIA_DREAM, 0, Mossgrove_EventScript_OldMan
	goto_if_ge VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_OldMan
	msgbox Mossgrove_Text_SleepOldMan, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_SleepWoman::
	lock
	goto_if_eq VAR_CORALIA_DREAM, 0, Mossgrove_EventScript_Woman
	goto_if_ge VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_Woman
	msgbox Mossgrove_Text_SleepWoman, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_SleepSister::
	lock
	goto_if_eq VAR_CORALIA_DREAM, 0, Mossgrove_EventScript_Sister
	goto_if_ge VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_Sister
	msgbox Mossgrove_Text_SleepSister, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_SleepFather::
	lock
	goto_if_eq VAR_CORALIA_DREAM, 0, Mossgrove_EventScript_Father
	goto_if_ge VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_Father
	msgbox Mossgrove_Text_SleepFather, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_SleepArenaGuide::
	lock
	goto_if_eq VAR_CORALIA_DREAM, 0, Mossgrove_EventScript_ArenaGuide
	goto_if_ge VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_ArenaGuide
	msgbox Mossgrove_Text_SleepArenaGuide, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_SleepBerries::
	lock
	goto_if_eq VAR_CORALIA_DREAM, 0, Mossgrove_EventScript_Berries
	goto_if_ge VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_Berries
	msgbox Mossgrove_Text_SleepBerries, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_SleepShroomish::
	lock
	goto_if_eq VAR_CORALIA_DREAM, 0, Mossgrove_EventScript_Shroomish
	goto_if_ge VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_Shroomish
	msgbox Mossgrove_Text_SleepShroomish, MSGBOX_DEFAULT
	release
	end

Mossgrove_Movement_Dream0:
	emote_question_mark
	step_end

Mossgrove_Movement_Dream1:
	walk_in_place_faster_right
	step_end

Mossgrove_Movement_Dream2:
	walk_in_place_faster_right
	step_end

Mossgrove_Movement_Dream3:
	walk_in_place_faster_right
	step_end

Mossgrove_Movement_Dream4:
	walk_in_place_faster_right
	step_end

Mossgrove_Movement_Dream5:
	delay_16
	walk_in_place_faster_left
	step_end

Mossgrove_Movement_Dream6:
	walk_in_place_faster_down
	delay_16
	delay_16
	step_end

@ The woods in the east: two TANGELA of SILVAN block the way until he has been beaten
Mossgrove_EventScript_Tangela::
	lockall
	playmoncry SPECIES_TANGELA, CRY_MODE_NORMAL
	msgbox Mossgrove_Text_Tangela, MSGBOX_DEFAULT
	waitmoncry
	releaseall
	end

Mossgrove_EventScript_OpenWoods::
	setflag FLAG_TEMP_HIDE_TANGELA
	return


@ The GYM opens after the first totem trial and the mist (see dream.py): before, the two cells of its door cannot be entered
Mossgrove_OnLoad:
	call_if_lt VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_LockArena
	end

Mossgrove_EventScript_LockArena::
	setmetatile 20, 11, 0x2EF, TRUE
	setmetatile 20, 12, 0x2F1, TRUE
	setmetatile 21, 11, 0x2F0, TRUE
	setmetatile 21, 12, 0x2F2, TRUE
	return

Mossgrove_EventScript_ArenaDoor::
	lockall
	goto_if_ge VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_ArenaDoorOpen
	playse SE_PIN
	msgbox Mossgrove_Text_ArenaDoor, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_EventScript_ArenaDoorOpen::
	msgbox Mossgrove_Text_ArenaDoorOpen, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_EventScript_SignArena::
	lockall
	goto_if_ge VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_SignArenaOpen
	msgbox Mossgrove_Text_SignArena, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_EventScript_SignArenaOpen::
	msgbox Mossgrove_Text_SignArenaOpen, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_EventScript_ArenaGuide::
	lock
	faceplayer
	goto_if_defeated TRAINER_ISLE_SERICA, Mossgrove_EventScript_ArenaGuideBeaten
	goto_if_ge VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_ArenaGuideOpen
	msgbox Mossgrove_Text_ArenaGuide, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_ArenaGuideOpen::
	msgbox Mossgrove_Text_ArenaGuideOpen, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_ArenaGuideBeaten::
	msgbox Mossgrove_Text_ArenaGuideBeaten, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_Berries::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_MOSSGROVE_BERRIES, Mossgrove_EventScript_BerriesTomorrow
	msgbox Mossgrove_Text_Berries, MSGBOX_DEFAULT
	random 3
	call_if_eq VAR_RESULT, 0, Mossgrove_EventScript_Oran
	call_if_eq VAR_RESULT, 1, Mossgrove_EventScript_Pecha
	call_if_eq VAR_RESULT, 2, Mossgrove_EventScript_Leppa
	giveitem VAR_0x8006, 2
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_MOSSGROVE_BERRIES
Mossgrove_EventScript_BerriesTomorrow::
	msgbox Mossgrove_Text_BerriesTomorrow, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_Oran::
	setvar VAR_0x8006, ITEM_ORAN_BERRY
	return

Mossgrove_EventScript_Pecha::
	setvar VAR_0x8006, ITEM_PECHA_BERRY
	return

Mossgrove_EventScript_Leppa::
	setvar VAR_0x8006, ITEM_LEPPA_BERRY
	return

Mossgrove_EventScript_Boy::
	lock
	faceplayer
	goto_if_lt VAR_CORALIA_DREAM, 5, Mossgrove_EventScript_BoyEcho
	goto_if_eq VAR_QUEST_HIDE, 0, Mossgrove_EventScript_BoyPlays
	goto_if_eq VAR_QUEST_HIDE, 1, Mossgrove_EventScript_Rhyme1
	goto_if_eq VAR_QUEST_HIDE, 2, Mossgrove_EventScript_Rhyme2
	goto_if_eq VAR_QUEST_HIDE, 3, Mossgrove_EventScript_Rhyme3
	goto_if_eq VAR_QUEST_HIDE, 4, Mossgrove_EventScript_BoyWell
	msgbox Mossgrove_Text_BoyAfterGame, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_BoyEcho::
	msgbox Mossgrove_Text_Boy, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_BoyWell::
	msgbox Mossgrove_Text_BoyWell, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_BoyPlays::
	msgbox Mossgrove_Text_BoyPlays, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Mossgrove_EventScript_BoyPity
	setvar VAR_QUEST_HIDE, 1
	playmoncry SPECIES_MISDREAVUS, CRY_MODE_NORMAL
	msgbox Mossgrove_Text_BoyCounts, MSGBOX_DEFAULT
	waitmoncry
Mossgrove_EventScript_Rhyme1::
	msgbox Mossgrove_Text_Rhyme1, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_Rhyme2::
	msgbox Mossgrove_Text_Rhyme2, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_Rhyme3::
	msgbox Mossgrove_Text_Rhyme3, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_BoyPity::
	msgbox Mossgrove_Text_BoyPity, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_SignWoods::
	lockall
	goto_if_eq VAR_QUEST_HIDE, 3, Mossgrove_EventScript_Found
	msgbox Mossgrove_Text_SignWoods, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_EventScript_Found::
	msgbox Mossgrove_Text_Giggles, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MISDREAVUS, CRY_MODE_ENCOUNTER
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Mossgrove_Text_Found, MSGBOX_DEFAULT
	waitmoncry
	playse SE_SUCCESS
	setvar VAR_QUEST_HIDE, 4
	msgbox Mossgrove_Text_NextRound, MSGBOX_DEFAULT
	releaseall
	end

@ the last hiding place is the first one
Mossgrove_EventScript_WellGame::
	lockall
	playse SE_M_NIGHTMARE
	fadescreen FADE_TO_BLACK
	clearflag FLAG_TEMP_HIDE_NIGHTMARE
	addobject LOCALID_GROVE_NIGHTMARE
	delay 20
	fadescreen FADE_FROM_BLACK
	playmoncry SPECIES_MISDREAVUS, CRY_MODE_NORMAL
	msgbox Mossgrove_Text_GameOver, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_SPELL_TAG
	goto_if_eq VAR_RESULT, FALSE, Mossgrove_EventScript_GameBagFull
	setvar VAR_QUEST_HIDE, 5
	msgbox Mossgrove_Text_GameThanks, MSGBOX_DEFAULT
	goto Mossgrove_EventScript_GhostLeaves

Mossgrove_EventScript_GameBagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
Mossgrove_EventScript_GhostLeaves::
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_GROVE_NIGHTMARE
	setflag FLAG_TEMP_HIDE_NIGHTMARE
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

Mossgrove_EventScript_OldMan::
	msgbox Mossgrove_Text_OldMan, MSGBOX_NPC
	end

Mossgrove_EventScript_Woman::
	msgbox Mossgrove_Text_Woman, MSGBOX_NPC
	end

Mossgrove_EventScript_Sister::
	msgbox Mossgrove_Text_Sister, MSGBOX_NPC
	end

Mossgrove_EventScript_Father::
	msgbox Mossgrove_Text_Father, MSGBOX_NPC
	end

Mossgrove_EventScript_Shroomish::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SHROOMISH, CRY_MODE_NORMAL
	msgbox Mossgrove_Text_Shroomish, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Mossgrove_EventScript_Hoothoot::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_HOOTHOOT, CRY_MODE_NORMAL
	msgbox Mossgrove_Text_Hoothoot, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Mossgrove_EventScript_SignVillage::
	msgbox Mossgrove_Text_SignVillage, MSGBOX_SIGN
	end

Mossgrove_EventScript_Well::
	lockall
	goto_if_set FLAG_KEEPER_PAGE_3, Mossgrove_EventScript_WellEmpty
	msgbox Mossgrove_Text_Page3Here, MSGBOX_DEFAULT
	setflag FLAG_KEEPER_PAGE_3
	playfanfare MUS_OBTAIN_ITEM
	message Mossgrove_Text_Page3Found
	waitmessage
	waitfanfare
	msgbox Mossgrove_Text_Page3, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_EventScript_WellEmpty::
	msgbox Mossgrove_Text_Well, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_Text_Owl0_0:
	.string "{TM_DE}Hoooo. Hoo-hoot.$Huuuu. Huu-hu.$"

Mossgrove_Text_Owl0_1:
	.string "{TM_DE}Hoo-hoot. Hoooo.$Huu-hu. Huuuu.$"

Mossgrove_Text_Owl0_2:
	.string "{TM_DE}Hoo-hoot. Hoo-hoot.$Huu-hu. Huu-hu.$"

Mossgrove_Text_Owl1_0:
	.string "{TM_DE}Hoooo. Hoo-hoot. Hoo. Hoo.$Huuuu. Huu-hu. Hu. Hu.$"

Mossgrove_Text_Owl1_1:
	.string "{TM_DE}Hoo. Hoooo. Hoo-hoot. Hoo.$Hu. Huuuu. Huu-hu. Hu.$"

Mossgrove_Text_Owl1_2:
	.string "{TM_DE}Hoooo. Hoo. Hoo-hoot. Hoo.$Huuuu. Hu. Huu-hu. Hu.$"

Mossgrove_Text_BoyPlays:
	tm_de 1137
	.string "The one in the well isn't an echo\n"
	.string "at all, it's MISDREAVUS! It wants\l"
	.string "to play hide-and-seek. But all the\l"
	.string "others run away as soon as it says\l"
	.string "boo.\p"
	.string "I'm not allowed to go into the\n"
	.string "forest alone. Will you play with\l"
	.string "it?$"

Mossgrove_Text_BoyCounts:
	tm_de 1135
	.string "Hurray! Close your eyes! Eighteen,\n"
	.string "seventeen… Don't peek! …two, one!\p"
	.string "It has left us a rhyme for every\n"
	.string "hiding place. I've learned them by\l"
	.string "heart!$"

Mossgrove_Text_BoyPity:
	tm_de 1136
	.string "Pity. It's humming so sadly again…$"

Mossgrove_Text_Rhyme1:
	tm_de 1190
	.string "Hiding place number 1! The rhyme\n"
	.string "goes like this:\p"
	.string "“Round and brown, and full to the\n"
	.string "brim, where berries sleep, I'm\l"
	.string "hiding therein!”$"

Mossgrove_Text_Rhyme2:
	tm_de 1191
	.string "Hiding place number 2! The rhyme\n"
	.string "goes like this:\p"
	.string "“Where the tired are made fit\n"
	.string "again, there's something green, and\l"
	.string "I'm sitting right in!”$"

Mossgrove_Text_Rhyme3:
	tm_de 1192
	.string "Hiding place number 3! The rhyme\n"
	.string "goes like this:\p"
	.string "“Where the village comes to an end,\n"
	.string "look at the board, my clever\l"
	.string "friend!”$"

Mossgrove_Text_BoyWell:
	tm_de 1138
	.string "Three times found! It said:\n"
	.string "“Whoever finds me three times may\l"
	.string "come and visit me.”\p"
	.string "It has to be sitting in its WELL!$"

Mossgrove_Text_BoyAfterGame:
	tm_de 1134
	.string "Now we play every evening! When it\n"
	.string "says boo, I say boo back. Then it\l"
	.string "gets a fright and laughs.$"

Mossgrove_Text_Giggles:
	tm_de 1162
	.string "EAST: BLOSSOM WOODS\p"
	.string "…The sign is giggling.$"

Mossgrove_Text_Found:
	tm_de 1159
	.string "MISDREAVUS: Dreee-BOO!!\p"
	.string "You've got it! It was hiding flat\n"
	.string "behind the board.$"

Mossgrove_Text_NextRound:
	tm_de 1177
	.string "It turns a somersault for joy and\n"
	.string "floats off, towards the middle of\l"
	.string "the village.$"

Mossgrove_Text_GameOver:
	tm_de 1160
	.string "MISDREAVUS: Dreeea!\p"
	.string "It spins around you, and this time\n"
	.string "nobody runs away. You laugh\l"
	.string "together until the well echoes.\p"
	.string "It takes something out of its\n"
	.string "necklace.$"

Mossgrove_Text_GameThanks:
	tm_de 1161
	.string "A slip of paper with a crooked\n"
	.string "drawing: the two of you, hand in\l"
	.string "ribbon.\p"
	.string "Below it, there's something small\n"
	.string "and black. A shadow with one eye.\l"
	.string "It's crossed out, seven times.$"

Mossgrove_Text_Page3Here:
	tm_de 1189
	.string "A little bottle hangs on a string\n"
	.string "in the well. There's a page inside!$"

Mossgrove_Text_Page3Found:
	tm_de 1188
	.string "{PLAYER} found page 3 of an old LOG\n"
	.string "BOOK!$"

Mossgrove_Text_Page3:
	tm_de 1187
	.string "“LOG BOOK, tenth night. I no longer\n"
	.string "dare to sleep. As soon as I close\l"
	.string "my eyes, a shadow looks at me. It's\l"
	.string "searching for the light.\p"
	.string "“I found a splinter of it on the\n"
	.string "beach, small as a fingernail. When\l"
	.string "I hold it, the shadow can't find\l"
	.string "me.”$"

Mossgrove_Text_LinneaIntro:
	tm_de 1168
	.string "{PLAYER}! You've made it through\n"
	.string "the woods! Isn't it lovely here?\p"
	.string "CORVIN and I made a bet: if he\n"
	.string "beats you, he may choose the ice\l"
	.string "cream. I bet on you!$"

Mossgrove_Text_CorvinWaits:
	tm_de 1155
	.string "I didn't bet. I only said that I'd\n"
	.string "win.$"

Mossgrove_Text_CorvinHeals:
	tm_de 1149
	.string "Wait. I don't want a win against a\n"
	.string "tired team.\p"
	.string "Here, heal your POKéMON first.$"

Mossgrove_Text_CorvinIntro:
	tm_de 1151
	.string "Since the LAB, I've been thinking\n"
	.string "about every single move, {PLAYER}.\l"
	.string "This time I'm prepared!$"

Mossgrove_Text_CorvinDefeat:
	tm_de 1147
	.string "That… wasn't part of my plan.$"

Mossgrove_Text_CorvinAfter:
	tm_de 1140
	.string "Hmpf. You're getting better. That\n"
	.string "annoys me.\p"
	.string "My grandfather was the LEADER of\n"
	.string "the GYM here. One day, my name will\l"
	.string "be on the sign.\p"
	.string "I'll go and have a look at it now.$"

Mossgrove_Text_LinneaVial:
	tm_de 1174
	.string "I've won! That means ice cream with\n"
	.string "strawberries!\p"
	.string "And whoever wins my bet for me gets\n"
	.string "a prize, too. My grandma always\l"
	.string "takes this one along on her hikes.$"

Mossgrove_Text_LinneaVialHow:
	tm_de 1175
	.string "That's a POKéVIAL! Use it from your\n"
	.string "BAG, and your whole team is healthy\l"
	.string "again. Anywhere, and as often as\l"
	.string "you like!$"

Mossgrove_Text_LinneaTalk:
	tm_de 1172
	.string "Now have a good look around\n"
	.string "MOSSGROVE! You should talk to\l"
	.string "EVERYBODY here. The people know a\l"
	.string "lot, and some of them even have\l"
	.string "presents!$"

Mossgrove_Text_CorvinTalk:
	tm_de 1153
	.string "Go into the houses, too. Especially\n"
	.string "into the one in the far SOUTH EAST.\p"
	.string "Somebody called SILVAN lives there.\n"
	.string "He knows about POKéMON that are\l"
	.string "stronger than all the others.$"

Mossgrove_Text_CorvinVial:
	tm_de 1154
	.string "You again. LINNEA left something\n"
	.string "for you, and I'm supposed to hand\l"
	.string "it over: a POKéVIAL. It heals your\l"
	.string "whole team, as often as you like.$"

Mossgrove_Text_LinneaGoodbye:
	tm_de 1167
	.string "And when you have the BADGE of this\n"
	.string "GYM, it's my turn! I've been\l"
	.string "training in secret. I won't tell\l"
	.string "you what!\p"
	.string "But first, let me heal your POKéMON\n"
	.string "once more!$"

Mossgrove_Text_CorvinArenaOpen:
	tm_de 1143
	.string "SERICA is back. She once learned\n"
	.string "everything from my grandfather.\p"
	.string "I'm not going in until my team is\n"
	.string "perfect. You go first. Then I'll at\l"
	.string "least know what to look out for!$"

Mossgrove_Text_CorvinArena:
	tm_de 1142
	.string "Closed. Of all days.\p"
	.string "Then I'll train in the woods until\n"
	.string "it opens. And you'll still be my\l"
	.string "first opponent!$"

Mossgrove_Text_LinneaBadge:
	tm_de 1165
	.string "{PLAYER}! The SILK BADGE! You've\n"
	.string "really done it! I knew it!\p"
	.string "Oh, but I didn't run all the way\n"
	.string "through the forest for that.\l"
	.string "Something's wrong at the\l"
	.string "lighthouse!$"

Mossgrove_Text_LinneaLight:
	tm_de 1170
	.string "The light has been burning since\n"
	.string "yesterday. In the middle of the\l"
	.string "day! And so bright that the WINGULL\l"
	.string "fly in circles.\p"
	.string "Even the HOOTHOOT can't sleep any\n"
	.string "more.$"

Mossgrove_Text_LinneaComes:
	tm_de 1166
	.string "I'm running ahead and I'll wait for\n"
	.string "you at the door. The way is east of\l"
	.string "our village, along the coast.\p"
	.string "Hurry up, okay?$"

Mossgrove_Text_Tangela:
	tm_de 1222
	.string "TANGELA: Tangel!\p"
	.string "Their vines are knotted across the\n"
	.string "whole way. Nobody gets through\l"
	.string "here!\p"
	.string "A note hangs on them: “Trial\n"
	.string "closed. Please see SILVAN first, in\l"
	.string "the house in the SOUTH EAST.”$"

Mossgrove_Text_SignWoods:
	tm_de 1212
	.string "EAST: BLOSSOM WOODS\p"
	.string "Place of the totem trial. Only with\n"
	.string "SILVAN's permission!$"

Mossgrove_Text_Sister:
	tm_de 1213
	.string "SILVAN talks to plants. And the\n"
	.string "plants answer him!\p"
	.string "He lives in the house in the SOUTH\n"
	.string "EAST, right at the edge of the\l"
	.string "woods.$"

Mossgrove_Text_Father:
	tm_de 1158
	.string "I look after the GYM's garden.\n"
	.string "Every morning there are new webs\l"
	.string "between the flowers. With dew on\l"
	.string "them, they look like jewellery!$"

Mossgrove_Text_ArenaDoor:
	tm_de 1125
	.string "The door is locked. Fine threads of\n"
	.string "silk hang across it.\p"
	.string "“SERICA is on a journey. The GYM\n"
	.string "opens when LILLIGANT dances again!”$"

Mossgrove_Text_ArenaDoorOpen:
	tm_de 1126
	.string "The door is open!$"

Mossgrove_Text_SignArena:
	tm_de 1209
	.string "MOSSGROVE GYM\p"
	.string "LEADER: SERICA\p"
	.string "…There's a note on it:\p"
	.string "“Closed until the TRIAL OF THE\n"
	.string "GRASS has been passed.”$"

Mossgrove_Text_SignArenaOpen:
	tm_de 1210
	.string "MOSSGROVE GYM\p"
	.string "LEADER: SERICA\p"
	.string "“She who holds the threads.”$"

Mossgrove_Text_ArenaGuide:
	tm_de 1127
	.string "A GYM in the middle of the woods,\n"
	.string "isn't it splendid?\p"
	.string "Unfortunately, it's still closed.\n"
	.string "SERICA, the LEADER, will only be\l"
	.string "back when somebody has passed the\l"
	.string "trial in the BLOSSOM WOODS. SILVAN\l"
	.string "knows more about it, his house is\l"
	.string "in the south east.$"

Mossgrove_Text_ArenaGuideOpen:
	tm_de 1129
	.string "She's back! And I must have nodded\n"
	.string "off for a moment, standing up. At\l"
	.string "my age! SERICA has already hung up\l"
	.string "new webs.\p"
	.string "Go in, the GYM is open!$"

Mossgrove_Text_ArenaGuideBeaten:
	tm_de 1128
	.string "You're wearing the SILK BADGE!\n"
	.string "You're the first one in years.\l"
	.string "MOSSGROVE is proud of you!$"

Mossgrove_Text_VillageQuiet:
	tm_de 1223
	.string "Mist lies over MOSSGROVE. No voice,\n"
	.string "no birdsong…\p"
	.string "The people are standing around as\n"
	.string "always. But their eyes are closed.\l"
	.string "The whole village is asleep, in\l"
	.string "broad daylight!$"

Mossgrove_Text_CorvinShouts:
	tm_de 1152
	.string "{PLAYER}?! You're awake! Over here,\n"
	.string "at the well! Quick!$"

Mossgrove_Text_LinneaSleeps:
	tm_de 1171
	.string "Zzz… No, CORVIN, strawberry… the\n"
	.string "BIG one… Zzz…\p"
	.string "…Go away… Stop looking at me like\n"
	.string "that… Zzz…$"

Mossgrove_Text_CorvinCounts:
	tm_de 1146
	.string "LINNEA fell asleep in the middle of\n"
	.string "a word. I'm staying awake because\l"
	.string "I'm counting. Four hundred and\l"
	.string "twelve. Four hundred and thirteen…\p"
	.string "Please hurry. I'm running out of\n"
	.string "numbers I like.$"

Mossgrove_Text_CorvinAsleep:
	tm_de 1145
	.string "Zzz… I'm not asleep… I'm only\n"
	.string "thinking… with my eyes closed… Zzz…$"

Mossgrove_Text_SericaHello:
	tm_de 1195
	.string "You're awake, and you smell of dew\n"
	.string "and dream mint. So it was you\l"
	.string "LILLIGANT danced for.\p"
	.string "I'm SERICA. I lead the GYM here. I\n"
	.string "felt all the threads of my village\l"
	.string "go slack at once, so I walked\l"
	.string "through the night to get home.$"

Mossgrove_Text_SericaMist:
	tm_de 1199
	.string "This is no ordinary mist. It's made\n"
	.string "of dreams. Bad ones.\p"
	.string "Those who sat behind closed\n"
	.string "shutters are awake. All the others\l"
	.string "are caught in it, and nobody can\l"
	.string "wake them.$"

Mossgrove_Text_SericaMint:
	tm_de 1198
	.string "“The MINT awakens sleepy minds.”\n"
	.string "Isn't that how SILVAN's rhyme goes?\l"
	.string "The scent of the offering is still\l"
	.string "on you. That's why the mist can't\l"
	.string "harm you.$"

Mossgrove_Text_CorvinHelp:
	tm_de 1150
	.string "Five hundred and three… What do you\n"
	.string "need? {PLAYER} will get it. I'd go\l"
	.string "myself, but I can no longer feel my\l"
	.string "feet.$"

Mossgrove_Text_SericaTask:
	tm_de 1203
	.string "I'll weave a DREAMCATCHER. The silk\n"
	.string "I have. But I need two more things.\p"
	.string "A RING of wood that has seen many\n"
	.string "stories: ask the old carver in the\l"
	.string "house in the NORTH WEST, next to my\l"
	.string "GYM.\p"
	.string "And the FEATHER of somebody whom no\n"
	.string "dream can catch.$"

Mossgrove_Text_SericaHurry:
	tm_de 1196
	.string "There's still one in the village\n"
	.string "who is wide awake by nature. Listen\l"
	.string "for it in the SOUTH EAST!$"

Mossgrove_Text_SericaRing:
	tm_de 1202
	.string "I still need the RING. The old\n"
	.string "carver lives in the NORTH WEST,\l"
	.string "next to the GYM. His shutters were\l"
	.string "closed, so he should be awake.$"

Mossgrove_Text_SericaFeather:
	tm_de 1194
	.string "I still need the FEATHER. HOOTHOOT\n"
	.string "never sleeps when it doesn't want\l"
	.string "to. It's sitting in the SOUTH EAST\l"
	.string "of the village.$"

Mossgrove_Text_SericaWeaves:
	tm_de 1206
	.string "The RING… I know this wood. It's\n"
	.string "from the chair between whose legs I\l"
	.string "wove my very first net.\p"
	.string "And a FEATHER that has never missed\n"
	.string "a night. Hold the mist off me for a\l"
	.string "moment!$"

Mossgrove_Text_Dreamcatcher:
	tm_de 1157
	.string "SERICA has woven a DREAMCATCHER!$"

Mossgrove_Text_SericaThreads:
	tm_de 1205
	.string "Look, the threads are moving! Every\n"
	.string "nightmare has a beginning. And\l"
	.string "they're all pointing the same way…$"

Mossgrove_Text_SericaBoy:
	tm_de 1193
	.string "…to the WELL. The boy next to it is\n"
	.string "talking in his sleep: “It says\l"
	.string "something different today…”\p"
	.string "Somebody is sitting down there. And\n"
	.string "it's crying.$"

Mossgrove_Text_CorvinGoes:
	tm_de 1148
	.string "Nine hundred and ninety-nine… one\n"
	.string "thousand. Finished.\p"
	.string "Your turn, {PLAYER}. I'm just…\n"
	.string "going to close… one eye…$"

Mossgrove_Text_SericaWell:
	tm_de 1207
	.string "Call into the WELL. I'll hold the\n"
	.string "DREAMCATCHER so that it can't slip\l"
	.string "away.\p"
	.string "NORMAL attacks go right through a\n"
	.string "ghost. DARK ones tear its aura\l"
	.string "open. Let me strengthen your team!$"

Mossgrove_Text_WellSobs:
	tm_de 1227
	.string "Black mist creeps over the edge of\n"
	.string "the well. Somebody is sobbing, deep\l"
	.string "down below.$"

Mossgrove_Text_WellAsk:
	tm_de 1226
	.string "The mist comes from here! Call into\n"
	.string "the well?$"

Mossgrove_Text_WellAnswers:
	tm_de 1225
	.string "“Hello?”\p"
	.string "…\p"
	.string "“…so full… so many… can't swallow\n"
	.string "any more…”$"

Mossgrove_Text_Nightmare:
	tm_de 1178
	.string "A MISDREAVUS, bloated with\n"
	.string "nightmares, rises from the well!$"

Mossgrove_Text_NightmareLost:
	tm_de 1179
	.string "It has slipped back into the well.\n"
	.string "Breathe deeply, {PLAYER}! It isn't\l"
	.string "evil, it's only frightened.\p"
	.string "I'll heal your team. Then try\n"
	.string "again!$"

Mossgrove_Text_Calm:
	tm_de 1139
	.string "MISDREAVUS: Dreeea…\p"
	.string "It looks at you with wet eyes. The\n"
	.string "DREAMCATCHER glows, and one\l"
	.string "nightmare after another gets caught\l"
	.string "in its threads.$"

Mossgrove_Text_BlackPearl:
	tm_de 1132
	.string "The last one falls out of its\n"
	.string "necklace: a pearl as black as ink.\l"
	.string "It bursts. For a heartbeat, a giant\l"
	.string "shadow looks at you…\p"
	.string "…and is gone.$"

Mossgrove_Text_LinneaWakes:
	tm_de 1176
	.string "…and THAT's why strawberry is\n"
	.string "better! …Huh? Why are you all\l"
	.string "looking at me like that?$"

Mossgrove_Text_CorvinWakes:
	tm_de 1156
	.string "I wasn't asleep.$"

Mossgrove_Text_SericaPearl:
	tm_de 1201
	.string "MISDREAVUS lives on frights. For\n"
	.string "nights, it has been swallowing the\l"
	.string "nightmares of the village so that\l"
	.string "the children could sleep.\p"
	.string "Until one came that was too big for\n"
	.string "it. Nobody dreams something like\l"
	.string "that by accident. Somebody SENDS\l"
	.string "it.$"

Mossgrove_Text_SericaJourney:
	tm_de 1197
	.string "That's why I was away. I was on the\n"
	.string "mainland, with other LEADERS. It's\l"
	.string "the same everywhere: at three\l"
	.string "o'clock at night, people start up\l"
	.string "from their sleep.\p"
	.string "And none of them wants to talk\n"
	.string "about it.$"

Mossgrove_Text_CorvinAsks:
	tm_de 1144
	.string "LINNEA. You talked in your sleep.\n"
	.string "Somebody was looking at you.\p"
	.string "Who?$"

Mossgrove_Text_LinneaLies:
	tm_de 1169
	.string "Me? Oh, that… That was just SKITTY!\n"
	.string "Because of the ice cream! Hahaha!\p"
	.string "…Haha.$"

Mossgrove_Text_SericaThanks:
	tm_de 1204
	.string "{PLAYER}, you've untangled a whole\n"
	.string "village today. MISDREAVUS may stay\l"
	.string "in the well, and the DREAMCATCHER\l"
	.string "will hang above it. That way, it\l"
	.string "never has to swallow alone again.\p"
	.string "These are for you. They're made for\n"
	.string "gentle dreams.$"

Mossgrove_Text_SericaOpens:
	tm_de 1200
	.string "And now I'll open my GYM.\n"
	.string "LILLIGANT's dance, and now this:\l"
	.string "you've earned a real battle.\p"
	.string "But don't expect any gratitude in\n"
	.string "there. In my web, everybody is only\l"
	.string "a guest!$"

Mossgrove_Text_CorvinAfterYou:
	tm_de 1141
	.string "You go first. I have to look for\n"
	.string "something in my notes. A circle.\l"
	.string "And a time of day.$"

Mossgrove_Text_LinneaTrains:
	tm_de 1173
	.string "And I'll go and train! I'm so well\n"
	.string "rested, I could uproot a tree! But\l"
	.string "wait, first your POKéMON!$"

Mossgrove_Text_OwlAwake:
	tm_de 1181
	.string "{TM_NAME}HOOTHOOT: HOOT!\p"
	.string "It's wide awake. It tilts its head\n"
	.string "and waits. Does it want you to\l"
	.string "answer? Listen closely?$"

Mossgrove_Text_OwlCall0:
	tm_de 1182
	.string "“Hoo-hoot. Hoooo.”\p"
	.string "How do you answer?$"

Mossgrove_Text_OwlCall1:
	tm_de 1183
	.string "It hops from one leg to the other.\n"
	.string "Once more!\p"
	.string "“Hoooo. Hoo. Hoo-hoot. Hoo.”$"

Mossgrove_Text_OwlWrong:
	tm_de 1186
	.string "HOOTHOOT turns its head all the way\n"
	.string "round. That wasn't it…\p"
	.string "Try again?$"

Mossgrove_Text_OwlFeather:
	tm_de 1184
	.string "{TM_NAME}HOOTHOOT: Hoo-hoo-hoot!\p"
	.string "It flaps its wings with joy.\n"
	.string "Finally somebody it can talk to! A\l"
	.string "single feather sails down.$"

Mossgrove_Text_GotFeather:
	tm_de 1163
	.string "{PLAYER} received the FEATHER of\n"
	.string "HOOTHOOT!$"

Mossgrove_Text_OwlStares:
	tm_de 1185
	.string "{TM_NAME}HOOTHOOT: Hoot.\p"
	.string "It stares into the mist with huge\n"
	.string "eyes. It alone isn't asleep.$"

Mossgrove_Text_SleepBoy:
	tm_de 1216
	.string "Zzz… It says… something different\n"
	.string "today… Zzz…$"

Mossgrove_Text_SleepOldMan:
	tm_de 1218
	.string "Zzz… Don't fell it… it's still\n"
	.string "telling stories… Zzz…$"

Mossgrove_Text_SleepWoman:
	tm_de 1221
	.string "Zzz… Bitter… more honey… MORE\n"
	.string "honey… Zzz…$"

Mossgrove_Text_SleepSister:
	tm_de 1220
	.string "Zzz… The lamp… she isn't waving\n"
	.string "back… Zzz…$"

Mossgrove_Text_SleepFather:
	tm_de 1217
	.string "Zzz… Just five more minutes… Zzz…$"

Mossgrove_Text_SleepArenaGuide:
	tm_de 1214
	.string "Zzz… A splendid GYM… why is it so\n"
	.string "dark in there… Zzz…$"

Mossgrove_Text_SleepBerries:
	tm_de 1215
	.string "Zzz… The berries have eyes… Zzz…\p"
	.string "Now is probably not the time to\n"
	.string "take any.$"

Mossgrove_Text_SleepShroomish:
	tm_de 1219
	.string "{TM_NAME}SHROOMISH: Shroooom… Zzz…$"

Mossgrove_Text_Boy:
	tm_de 1133
	.string "If you call into the well, somebody\n"
	.string "answers!\p"
	.string "…It always says the same as me,\n"
	.string "though.$"

Mossgrove_Text_OldMan:
	tm_de 1180
	.string "Our grandparents built MOSSGROVE\n"
	.string "without cutting down a single\l"
	.string "healthy tree.\p"
	.string "The forest has never forgotten\n"
	.string "that.$"

Mossgrove_Text_Woman:
	tm_de 1228
	.string "Have you been to the herb shop? The\n"
	.string "tea there is bitter, but you'll be\l"
	.string "able to climb trees afterwards!$"

Mossgrove_Text_Berries:
	tm_de 1130
	.string "The forest gives us more berries\n"
	.string "than we can eat. Take some!$"

Mossgrove_Text_BerriesTomorrow:
	tm_de 1131
	.string "New ones will be ripe tomorrow.\n"
	.string "Drop by again!$"

Mossgrove_Text_Shroomish:
	tm_de 1208
	.string "{TM_NAME}SHROOMISH: Shroo…\p"
	.string "It's hiding between the mushrooms.\n"
	.string "It thinks nobody can see it.$"

Mossgrove_Text_Hoothoot:
	tm_de 1164
	.string "{TM_NAME}HOOTHOOT: Hoo-hoot.\p"
	.string "It stands on one leg. Is it asleep?$"

Mossgrove_Text_SignVillage:
	tm_de 1211
	.string "MOSSGROVE\p"
	.string "“The village the trees keep watch\n"
	.string "over.”$"

Mossgrove_Text_Well:
	tm_de 1224
	.string "Cool, clear water. The moss on the\n"
	.string "stones is soft as a pillow.$"
