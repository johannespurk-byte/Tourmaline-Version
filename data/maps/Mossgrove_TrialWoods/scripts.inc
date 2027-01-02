Mossgrove_TrialWoods_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Mossgrove_TrialWoods_OnTransition
	.byte 0

Mossgrove_TrialWoods_OnTransition:
	setflag FLAG_TEMP_HIDE_SILVAN_ALTAR
	setflag FLAG_TEMP_HIDE_TOTEM
	setflag FLAG_TEMP_HIDE_ODDISH_1
	setflag FLAG_TEMP_HIDE_ODDISH_2
	setflag FLAG_TEMP_HIDE_ODDISH_3
	setflag FLAG_TEMP_HIDE_EGG
	call_if_unset FLAG_TRIAL_MINT, Mossgrove_TrialWoods_EventScript_ShowOddish
	call_if_set FLAG_TRIAL_HONEY, Mossgrove_TrialWoods_EventScript_HideCombee
	call_if_eq VAR_CORALIA_TRIAL, 2, Mossgrove_TrialWoods_EventScript_StayHere
	call_if_eq VAR_CORALIA_TRIAL, 3, Mossgrove_TrialWoods_EventScript_StayHere
	call_if_ge VAR_CORALIA_TRIAL, 4, Mossgrove_TrialWoods_EventScript_TrialOver
	end

@ who loses a battle during the trial wakes up next to SILVAN, not in the village
Mossgrove_TrialWoods_EventScript_StayHere::
	setrespawn HEAL_LOCATION_BLOSSOM_WOODS
	return

Mossgrove_TrialWoods_EventScript_ShowOddish::
	clearflag FLAG_TEMP_HIDE_ODDISH_1
	return

Mossgrove_TrialWoods_EventScript_HideCombee::
	setflag FLAG_TEMP_HIDE_COMBEE
	return

Mossgrove_TrialWoods_EventScript_TrialOver::
	setflag FLAG_TEMP_HIDE_SILVAN
	setflag FLAG_TEMP_HIDE_ODDISH_1
	setflag FLAG_TEMP_HIDE_COMBEE
	return

@ ---------------------------------------------------------------- the task

Mossgrove_TrialWoods_EventScript_Arrive0::
	lockall
	applymovement LOCALID_TRIAL_SILVAN, Mossgrove_TrialWoods_Movement_M0
	waitmovement 0
	goto Mossgrove_TrialWoods_EventScript_Explain
	end

Mossgrove_TrialWoods_EventScript_Arrive1::
	lockall
	applymovement LOCALID_TRIAL_SILVAN, Mossgrove_TrialWoods_Movement_M1
	waitmovement 0
	goto Mossgrove_TrialWoods_EventScript_Explain
	end

Mossgrove_TrialWoods_EventScript_Explain::
	applymovement LOCALID_PLAYER, Mossgrove_TrialWoods_Movement_M2
	waitmovement 0
	goto_if_set FLAG_TRIAL_RESTARTED, Mossgrove_TrialWoods_EventScript_ExplainAgain
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_Here, MSGBOX_DEFAULT
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_Task, MSGBOX_DEFAULT
	goto Mossgrove_TrialWoods_EventScript_Basket
	end

Mossgrove_TrialWoods_EventScript_ExplainAgain::
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_Again, MSGBOX_DEFAULT
Mossgrove_TrialWoods_EventScript_Basket::
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message Mossgrove_TrialWoods_Text_GotBasket
	waitmessage
	waitfanfare
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_Rhyme0, MSGBOX_DEFAULT
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_Rhyme, MSGBOX_DEFAULT
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_Advice, MSGBOX_DEFAULT
	closemessage
	setvar VAR_CORALIA_TRIAL, 2
	setrespawn HEAL_LOCATION_BLOSSOM_WOODS
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8005, 20, Mossgrove_TrialWoods_EventScript_SilvanAside0
	call_if_eq VAR_0x8005, 21, Mossgrove_TrialWoods_EventScript_SilvanAside1
	releaseall
	end

Mossgrove_TrialWoods_EventScript_SilvanAside0::
	applymovement LOCALID_TRIAL_SILVAN, Mossgrove_TrialWoods_Movement_M3
	waitmovement 0
	return

Mossgrove_TrialWoods_EventScript_SilvanAside1::
	applymovement LOCALID_TRIAL_SILVAN, Mossgrove_TrialWoods_Movement_M4
	waitmovement 0
	return

@ ---------------------------------------------------------------- nobody just walks out of the trial

Mossgrove_TrialWoods_EventScript_Leave::
	lockall
	applymovement LOCALID_PLAYER, Mossgrove_TrialWoods_Movement_M5
	waitmovement 0
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_LeaveAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Mossgrove_TrialWoods_EventScript_LeaveNow
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_LeaveNo, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Mossgrove_TrialWoods_Movement_M6
	waitmovement 0
	releaseall
	end

Mossgrove_TrialWoods_EventScript_LeaveNow::
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_LeaveYes, MSGBOX_DEFAULT
	closemessage
	special Tourmaline_ResetTrial
	warp MAP_MOSSGROVE, 37, 20
	waitstate
	releaseall
	end

Mossgrove_TrialWoods_EventScript_Silvan::
	lock
	faceplayer
	goto_if_eq VAR_CORALIA_TRIAL, 3, Mossgrove_TrialWoods_EventScript_SilvanReady
	special Tourmaline_BufferTrialBasket
	msgbox gStringVar4, MSGBOX_DEFAULT
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_AskRhyme, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Mossgrove_TrialWoods_EventScript_SayRhyme
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_Heals, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	release
	end

Mossgrove_TrialWoods_EventScript_SayRhyme::
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_Rhyme, MSGBOX_DEFAULT
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_Hints, MSGBOX_DEFAULT
	return

Mossgrove_TrialWoods_EventScript_SilvanReady::
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_Ready, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	release
	end

Mossgrove_TrialWoods_EventScript_CountMissing::
	addvar VAR_0x8008, 1
	return

Mossgrove_TrialWoods_EventScript_CheckBasket::
	setvar VAR_0x8008, 0
	call_if_unset FLAG_TRIAL_DEW, Mossgrove_TrialWoods_EventScript_CountMissing
	call_if_unset FLAG_TRIAL_GLOWCAP, Mossgrove_TrialWoods_EventScript_CountMissing
	call_if_unset FLAG_TRIAL_HONEY, Mossgrove_TrialWoods_EventScript_CountMissing
	call_if_unset FLAG_TRIAL_RESIN, Mossgrove_TrialWoods_EventScript_CountMissing
	call_if_unset FLAG_TRIAL_MINT, Mossgrove_TrialWoods_EventScript_CountMissing
	call_if_unset FLAG_TRIAL_PETAL, Mossgrove_TrialWoods_EventScript_CountMissing
	goto_if_ne VAR_0x8008, 0, Common_EventScript_NopReturn
	msgbox Mossgrove_TrialWoods_Text_BasketFull, MSGBOX_DEFAULT
	return

Mossgrove_TrialWoods_EventScript_GotDEW::
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message Mossgrove_TrialWoods_Text_GotDEW
	waitmessage
	waitfanfare
	setflag FLAG_TRIAL_DEW
	call Mossgrove_TrialWoods_EventScript_CheckBasket
	return

Mossgrove_TrialWoods_EventScript_GotGLOWCAP::
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message Mossgrove_TrialWoods_Text_GotGLOWCAP
	waitmessage
	waitfanfare
	setflag FLAG_TRIAL_GLOWCAP
	call Mossgrove_TrialWoods_EventScript_CheckBasket
	return

Mossgrove_TrialWoods_EventScript_GotHONEY::
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message Mossgrove_TrialWoods_Text_GotHONEY
	waitmessage
	waitfanfare
	setflag FLAG_TRIAL_HONEY
	call Mossgrove_TrialWoods_EventScript_CheckBasket
	return

Mossgrove_TrialWoods_EventScript_GotRESIN::
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message Mossgrove_TrialWoods_Text_GotRESIN
	waitmessage
	waitfanfare
	setflag FLAG_TRIAL_RESIN
	call Mossgrove_TrialWoods_EventScript_CheckBasket
	return

Mossgrove_TrialWoods_EventScript_GotMINT::
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message Mossgrove_TrialWoods_Text_GotMINT
	waitmessage
	waitfanfare
	setflag FLAG_TRIAL_MINT
	call Mossgrove_TrialWoods_EventScript_CheckBasket
	return

Mossgrove_TrialWoods_EventScript_GotPETAL::
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message Mossgrove_TrialWoods_Text_GotPETAL
	waitmessage
	waitfanfare
	setflag FLAG_TRIAL_PETAL
	call Mossgrove_TrialWoods_EventScript_CheckBasket
	return

Mossgrove_TrialWoods_EventScript_GotNETTLE::
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message Mossgrove_TrialWoods_Text_GotNETTLE
	waitmessage
	waitfanfare
	setflag FLAG_TRIAL_NETTLE
	call Mossgrove_TrialWoods_EventScript_CheckBasket
	return

Mossgrove_TrialWoods_EventScript_GotROOT::
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message Mossgrove_TrialWoods_Text_GotROOT
	waitmessage
	waitfanfare
	setflag FLAG_TRIAL_ROOT
	call Mossgrove_TrialWoods_EventScript_CheckBasket
	return

@ ---------------------------------------------------------------- the ingredients: found, ...

Mossgrove_TrialWoods_EventScript_DewLily::
	lockall
	goto_if_ge VAR_CORALIA_TRIAL, 4, Mossgrove_TrialWoods_EventScript_LilyEmpty
	goto_if_set FLAG_TRIAL_DEW, Mossgrove_TrialWoods_EventScript_LilyEmpty
	msgbox Mossgrove_TrialWoods_Text_DewLily, MSGBOX_DEFAULT
	call Mossgrove_TrialWoods_EventScript_GotDEW
	releaseall
	end

Mossgrove_TrialWoods_EventScript_LilyEmpty::
Mossgrove_TrialWoods_EventScript_DryLily::
	lockall
	msgbox Mossgrove_TrialWoods_Text_DryLily, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_TrialWoods_EventScript_Glowcap::
	lockall
	goto_if_ge VAR_CORALIA_TRIAL, 4, Mossgrove_TrialWoods_EventScript_GlowcapRest
	goto_if_set FLAG_TRIAL_GLOWCAP, Mossgrove_TrialWoods_EventScript_GlowcapRest
	msgbox Mossgrove_TrialWoods_Text_Glowcap, MSGBOX_DEFAULT
	call Mossgrove_TrialWoods_EventScript_GotGLOWCAP
	releaseall
	end

Mossgrove_TrialWoods_EventScript_GlowcapRest::
	msgbox Mossgrove_TrialWoods_Text_GlowcapRest, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_TrialWoods_EventScript_Stump::
	lockall
	goto_if_ge VAR_CORALIA_TRIAL, 4, Mossgrove_TrialWoods_EventScript_StumpEmpty
	goto_if_set FLAG_TRIAL_ROOT, Mossgrove_TrialWoods_EventScript_StumpEmpty
	msgbox Mossgrove_TrialWoods_Text_Stump, MSGBOX_DEFAULT
	call Mossgrove_TrialWoods_EventScript_GotROOT
	releaseall
	end

Mossgrove_TrialWoods_EventScript_StumpEmpty::
	msgbox Mossgrove_TrialWoods_Text_StumpEmpty, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_TrialWoods_EventScript_Nettle::
	lockall
	goto_if_ge VAR_CORALIA_TRIAL, 4, Mossgrove_TrialWoods_EventScript_NettleEmpty
	goto_if_set FLAG_TRIAL_NETTLE, Mossgrove_TrialWoods_EventScript_NettleEmpty
	msgbox Mossgrove_TrialWoods_Text_Nettle, MSGBOX_DEFAULT
	call Mossgrove_TrialWoods_EventScript_GotNETTLE
	releaseall
	end

Mossgrove_TrialWoods_EventScript_NettleEmpty::
	msgbox Mossgrove_TrialWoods_Text_NettleEmpty, MSGBOX_DEFAULT
	releaseall
	end

@ ... guarded by POKéMON, ...

Mossgrove_TrialWoods_EventScript_RedFungi::
	lockall
	msgbox Mossgrove_TrialWoods_Text_RedFungi, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_SHROOMISH, CRY_MODE_ENCOUNTER
	msgbox Mossgrove_TrialWoods_Text_Ambush, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_SHROOMISH, 10
	dowildbattle
	releaseall
	end

Mossgrove_TrialWoods_EventScript_GoldFungi::
	lockall
	msgbox Mossgrove_TrialWoods_Text_GoldFungi, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_FOONGUS, CRY_MODE_ENCOUNTER
	msgbox Mossgrove_TrialWoods_Text_Ambush, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_FOONGUS, 10
	dowildbattle
	releaseall
	end

Mossgrove_TrialWoods_EventScript_HoneyTree::
Mossgrove_TrialWoods_EventScript_Combee::
	lockall
	goto_if_ge VAR_CORALIA_TRIAL, 4, Mossgrove_TrialWoods_EventScript_HoneyTreeEmpty
	goto_if_set FLAG_TRIAL_HONEY, Mossgrove_TrialWoods_EventScript_HoneyTreeEmpty
	playmoncry SPECIES_COMBEE, CRY_MODE_ENCOUNTER
	msgbox Mossgrove_TrialWoods_Text_Combee, MSGBOX_YESNO
	waitmoncry
	goto_if_eq VAR_RESULT, NO, Mossgrove_TrialWoods_EventScript_LeaveCombee
	closemessage
	setwildbattle SPECIES_COMBEE, 12, ITEM_HONEY
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Mossgrove_TrialWoods_EventScript_CombeeBeaten
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Mossgrove_TrialWoods_EventScript_CombeeBeaten
Mossgrove_TrialWoods_EventScript_LeaveCombee::
	releaseall
	end

Mossgrove_TrialWoods_EventScript_CombeeBeaten::
	lockall
	msgbox Mossgrove_TrialWoods_Text_CombeeBeaten, MSGBOX_DEFAULT
	call Mossgrove_TrialWoods_EventScript_GotHONEY
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_TRIAL_COMBEE_1
	removeobject LOCALID_TRIAL_COMBEE_2
	removeobject LOCALID_TRIAL_COMBEE_3
	setflag FLAG_TEMP_HIDE_COMBEE
	fadescreen FADE_FROM_BLACK
	releaseall
	end

Mossgrove_TrialWoods_EventScript_HoneyTreeEmpty::
	msgbox Mossgrove_TrialWoods_Text_HoneyTreeEmpty, MSGBOX_DEFAULT
	releaseall
	end

@ ... carried away by an ODDISH that wants to be chased ...

Mossgrove_TrialWoods_EventScript_Oddish1::
	lock
	faceplayer
	playmoncry SPECIES_ODDISH, CRY_MODE_NORMAL
	msgbox Mossgrove_TrialWoods_Text_Oddish1, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_FLEE
	applymovement LOCALID_TRIAL_ODDISH_1, Mossgrove_TrialWoods_Movement_M7
	waitmovement 0
	removeobject LOCALID_TRIAL_ODDISH_1
	setflag FLAG_TEMP_HIDE_ODDISH_1
	clearflag FLAG_TEMP_HIDE_ODDISH_2
	release
	end

Mossgrove_TrialWoods_EventScript_Oddish2::
	lock
	faceplayer
	playmoncry SPECIES_ODDISH, CRY_MODE_NORMAL
	msgbox Mossgrove_TrialWoods_Text_Oddish2, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_FLEE
	applymovement LOCALID_TRIAL_ODDISH_2, Mossgrove_TrialWoods_Movement_M8
	waitmovement 0
	removeobject LOCALID_TRIAL_ODDISH_2
	setflag FLAG_TEMP_HIDE_ODDISH_2
	clearflag FLAG_TEMP_HIDE_ODDISH_3
	release
	end

Mossgrove_TrialWoods_EventScript_Oddish3::
	lock
	faceplayer
	playmoncry SPECIES_ODDISH, CRY_MODE_NORMAL
	msgbox Mossgrove_TrialWoods_Text_Oddish3, MSGBOX_DEFAULT
	waitmoncry
	call_if_unset FLAG_TRIAL_MINT, Mossgrove_TrialWoods_EventScript_GotMINT
	msgbox Mossgrove_TrialWoods_Text_OddishHappy, MSGBOX_DEFAULT
	release
	end

@ ... and won from TRAINERS

Mossgrove_TrialWoods_EventScript_Flora::
	trainerbattle_single TRAINER_ISLE_FLORA, Mossgrove_TrialWoods_Text_FloraIntro, Mossgrove_TrialWoods_Text_FloraDefeat, Mossgrove_TrialWoods_EventScript_FloraGives
Mossgrove_TrialWoods_EventScript_FloraGives::
	lock
	faceplayer
	goto_if_ge VAR_CORALIA_TRIAL, 4, Mossgrove_TrialWoods_EventScript_FloraAfter
	goto_if_set FLAG_TRIAL_PETAL, Mossgrove_TrialWoods_EventScript_FloraAfter
	msgbox Mossgrove_TrialWoods_Text_FloraGives, MSGBOX_DEFAULT
	call Mossgrove_TrialWoods_EventScript_GotPETAL
Mossgrove_TrialWoods_EventScript_FloraAfter::
	msgbox Mossgrove_TrialWoods_Text_FloraAfter, MSGBOX_DEFAULT
	release
	end

Mossgrove_TrialWoods_EventScript_Till::
	trainerbattle_single TRAINER_ISLE_TILL, Mossgrove_TrialWoods_Text_TillIntro, Mossgrove_TrialWoods_Text_TillDefeat, Mossgrove_TrialWoods_EventScript_TillGives
Mossgrove_TrialWoods_EventScript_TillGives::
	lock
	faceplayer
	goto_if_ge VAR_CORALIA_TRIAL, 4, Mossgrove_TrialWoods_EventScript_TillAfter
	goto_if_set FLAG_TRIAL_RESIN, Mossgrove_TrialWoods_EventScript_TillAfter
	msgbox Mossgrove_TrialWoods_Text_TillGives, MSGBOX_DEFAULT
	call Mossgrove_TrialWoods_EventScript_GotRESIN
Mossgrove_TrialWoods_EventScript_TillAfter::
	msgbox Mossgrove_TrialWoods_Text_TillAfter, MSGBOX_DEFAULT
	release
	end

Mossgrove_TrialWoods_EventScript_Runa::
	trainerbattle_single TRAINER_ISLE_RUNA, Mossgrove_TrialWoods_Text_RunaIntro, Mossgrove_TrialWoods_Text_RunaDefeat
	msgbox Mossgrove_TrialWoods_Text_RunaAfter, MSGBOX_AUTOCLOSE
	end

Mossgrove_TrialWoods_EventScript_SignTrial::
	msgbox Mossgrove_TrialWoods_Text_SignTrial, MSGBOX_SIGN
	end

Mossgrove_TrialWoods_EventScript_SignRecipe::
	lockall
	msgbox Mossgrove_TrialWoods_Text_SignRecipe, MSGBOX_DEFAULT
	msgbox Mossgrove_TrialWoods_Text_Rhyme, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- the altar

Mossgrove_TrialWoods_EventScript_Altar::
	lockall
	goto_if_ge VAR_CORALIA_TRIAL, 4, Mossgrove_TrialWoods_EventScript_AltarDone
	goto_if_eq VAR_CORALIA_TRIAL, 3, Mossgrove_TrialWoods_EventScript_CallAgain
	setvar VAR_0x8008, 0
	call_if_unset FLAG_TRIAL_DEW, Mossgrove_TrialWoods_EventScript_CountMissing
	call_if_unset FLAG_TRIAL_GLOWCAP, Mossgrove_TrialWoods_EventScript_CountMissing
	call_if_unset FLAG_TRIAL_HONEY, Mossgrove_TrialWoods_EventScript_CountMissing
	call_if_unset FLAG_TRIAL_RESIN, Mossgrove_TrialWoods_EventScript_CountMissing
	call_if_unset FLAG_TRIAL_MINT, Mossgrove_TrialWoods_EventScript_CountMissing
	call_if_unset FLAG_TRIAL_PETAL, Mossgrove_TrialWoods_EventScript_CountMissing
	goto_if_ne VAR_0x8008, 0, Mossgrove_TrialWoods_EventScript_AltarMissing
	msgbox Mossgrove_TrialWoods_Text_AltarAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Mossgrove_TrialWoods_EventScript_AltarLeave
Mossgrove_TrialWoods_EventScript_Brew::
	setvar VAR_0x8009, 0
Mossgrove_TrialWoods_EventScript_NextPart::
	message Mossgrove_TrialWoods_Text_WhatNext
	waitmessage
	call_if_le VAR_0x8009, 0, Mossgrove_TrialWoods_EventScript_PushDEW
	call_if_le VAR_0x8009, 1, Mossgrove_TrialWoods_EventScript_PushGLOWCAP
	call_if_le VAR_0x8009, 2, Mossgrove_TrialWoods_EventScript_PushHONEY
	call_if_le VAR_0x8009, 3, Mossgrove_TrialWoods_EventScript_PushRESIN
	call_if_le VAR_0x8009, 4, Mossgrove_TrialWoods_EventScript_PushMINT
	call_if_le VAR_0x8009, 5, Mossgrove_TrialWoods_EventScript_PushPETAL
	call_if_set FLAG_TRIAL_NETTLE, Mossgrove_TrialWoods_EventScript_PushNETTLE
	call_if_set FLAG_TRIAL_ROOT, Mossgrove_TrialWoods_EventScript_PushROOT
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Mossgrove_TrialWoods_EventScript_AltarLeave
	goto_if_ne VAR_RESULT, VAR_0x8009, Mossgrove_TrialWoods_EventScript_WrongPart
	addvar VAR_0x8009, 1
	playse SE_PUDDLE
	call_if_eq VAR_0x8009, 1, Mossgrove_TrialWoods_EventScript_Step1
	call_if_eq VAR_0x8009, 2, Mossgrove_TrialWoods_EventScript_Step2
	call_if_eq VAR_0x8009, 3, Mossgrove_TrialWoods_EventScript_Step3
	call_if_eq VAR_0x8009, 4, Mossgrove_TrialWoods_EventScript_Step4
	call_if_eq VAR_0x8009, 5, Mossgrove_TrialWoods_EventScript_Step5
	goto_if_lt VAR_0x8009, 6, Mossgrove_TrialWoods_EventScript_NextPart
	msgbox Mossgrove_TrialWoods_Text_Step6, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_OBTAIN_TMHM
	waitfanfare
	setvar VAR_CORALIA_TRIAL, 3
	msgbox Mossgrove_TrialWoods_Text_ScentHeals, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	goto Mossgrove_TrialWoods_EventScript_TotemComes
	end

Mossgrove_TrialWoods_EventScript_Step1::
	msgbox Mossgrove_TrialWoods_Text_Step1, MSGBOX_DEFAULT
	return

Mossgrove_TrialWoods_EventScript_Step2::
	msgbox Mossgrove_TrialWoods_Text_Step2, MSGBOX_DEFAULT
	return

Mossgrove_TrialWoods_EventScript_Step3::
	msgbox Mossgrove_TrialWoods_Text_Step3, MSGBOX_DEFAULT
	return

Mossgrove_TrialWoods_EventScript_Step4::
	msgbox Mossgrove_TrialWoods_Text_Step4, MSGBOX_DEFAULT
	return

Mossgrove_TrialWoods_EventScript_Step5::
	msgbox Mossgrove_TrialWoods_Text_Step5, MSGBOX_DEFAULT
	return

Mossgrove_TrialWoods_EventScript_PushDEW::
	dynmultipush Mossgrove_TrialWoods_Text_NameDEW, 0
	return

Mossgrove_TrialWoods_EventScript_PushGLOWCAP::
	dynmultipush Mossgrove_TrialWoods_Text_NameGLOWCAP, 1
	return

Mossgrove_TrialWoods_EventScript_PushHONEY::
	dynmultipush Mossgrove_TrialWoods_Text_NameHONEY, 2
	return

Mossgrove_TrialWoods_EventScript_PushRESIN::
	dynmultipush Mossgrove_TrialWoods_Text_NameRESIN, 3
	return

Mossgrove_TrialWoods_EventScript_PushMINT::
	dynmultipush Mossgrove_TrialWoods_Text_NameMINT, 4
	return

Mossgrove_TrialWoods_EventScript_PushPETAL::
	dynmultipush Mossgrove_TrialWoods_Text_NamePETAL, 5
	return

Mossgrove_TrialWoods_EventScript_PushNETTLE::
	dynmultipush Mossgrove_TrialWoods_Text_NameNETTLE, 6
	return

Mossgrove_TrialWoods_EventScript_PushROOT::
	dynmultipush Mossgrove_TrialWoods_Text_NameROOT, 7
	return

Mossgrove_TrialWoods_EventScript_WrongPart::
	playse SE_FAILURE
	msgbox Mossgrove_TrialWoods_Text_WrongPart, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Mossgrove_TrialWoods_EventScript_Brew
Mossgrove_TrialWoods_EventScript_AltarLeave::
	closemessage
	releaseall
	end

Mossgrove_TrialWoods_EventScript_AltarMissing::
	msgbox Mossgrove_TrialWoods_Text_AltarMissing, MSGBOX_DEFAULT
	special Tourmaline_BufferTrialBasket
	msgbox gStringVar4, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_TrialWoods_EventScript_AltarDone::
	msgbox Mossgrove_TrialWoods_Text_AltarDone, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_TrialWoods_EventScript_CallAgain::
	msgbox Mossgrove_TrialWoods_Text_CallAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Mossgrove_TrialWoods_EventScript_AltarLeave
	goto Mossgrove_TrialWoods_EventScript_TotemComes
	end

@ The scent rises, the earth trembles, petals gather behind the altar, and the totem leaps out of them
Mossgrove_TrialWoods_EventScript_TotemComes::
	closemessage
	getplayerxy VAR_0x8006, VAR_0x8007
	call_if_eq VAR_0x8006, 22, Mossgrove_TrialWoods_EventScript_StepRight
	call_if_eq VAR_0x8006, 24, Mossgrove_TrialWoods_EventScript_StepLeft
	fadeoutbgm 1
	delay 20
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 4
	playse SE_M_EARTHQUAKE
	special ShakeCamera
	waitstate
	msgbox Mossgrove_TrialWoods_Text_Rustling, MSGBOX_DEFAULT
	closemessage
	playse SE_M_PETAL_DANCE
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 28
	special Tourmaline_TrialPetals
	waitstate
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	clearflag FLAG_TEMP_HIDE_TOTEM
	addobject LOCALID_TRIAL_TOTEM
	delay 10
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 36
	special Tourmaline_TrialPetals
	fadescreen FADE_FROM_WHITE
	applymovement LOCALID_TRIAL_TOTEM, Mossgrove_TrialWoods_Movement_M9
	waitmovement 0
	playse SE_LEDGE
	applymovement LOCALID_TRIAL_TOTEM, Mossgrove_TrialWoods_Movement_M10
	waitmovement 0
	playmoncry SPECIES_LILLIGANT, CRY_MODE_ENCOUNTER
	message Mossgrove_TrialWoods_Text_TotemAppears
	waitmessage
	waitmoncry
	waitbuttonpress
	closemessage
	setvar VAR_0x8004, TOTEM_LILLIGANT
	special Tourmaline_StartTotemBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishTotem
	goto_if_eq VAR_RESULT, FALSE, Mossgrove_TrialWoods_EventScript_TotemLost
	lockall
	setvar VAR_CORALIA_TRIAL, 4
	setrespawn HEAL_LOCATION_MOSSGROVE
	setflag FLAG_TEMP_HIDE_SILVAN
	removeobject LOCALID_TRIAL_SILVAN
	playmoncry SPECIES_LILLIGANT, CRY_MODE_NORMAL
	msgbox Mossgrove_TrialWoods_Text_TotemBeaten, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	clearflag FLAG_TEMP_HIDE_EGG
	addobject LOCALID_TRIAL_EGG
	call Mossgrove_TrialWoods_EventScript_TotemLeaves
	clearflag FLAG_TEMP_HIDE_SILVAN_ALTAR
	addobject LOCALID_TRIAL_SILVAN_ALTAR
	applymovement LOCALID_TRIAL_SILVAN_ALTAR, Mossgrove_TrialWoods_Movement_M11
	applymovement LOCALID_PLAYER, Mossgrove_TrialWoods_Movement_M12
	waitmovement 0
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_YouDidIt, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_LEAF_STONE
	closemessage
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_BasketBack, MSGBOX_DEFAULT
	closemessage
	playse SE_RG_BAG_POCKET
	special Tourmaline_EndTrial
	msgbox Mossgrove_TrialWoods_Text_BasketGone, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TRIAL_SILVAN_ALTAR, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	applymovement LOCALID_PLAYER, Mossgrove_TrialWoods_Movement_M13
	waitmovement 0
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_AnEgg, MSGBOX_DEFAULT
	closemessage
	playse SE_BIKE_HOP
	applymovement LOCALID_TRIAL_EGG, Mossgrove_TrialWoods_Movement_M14
	waitmovement 0
	msgbox Mossgrove_TrialWoods_Text_EggMoves, MSGBOX_DEFAULT
	closemessage
	removeobject LOCALID_TRIAL_EGG
	setflag FLAG_TEMP_HIDE_EGG
	call Mossgrove_TrialWoods_EventScript_GetEgg
	applymovement LOCALID_PLAYER, Mossgrove_TrialWoods_Movement_M15
	waitmovement 0
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_EggGift, MSGBOX_DEFAULT
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_Farewell, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TRIAL_SILVAN_ALTAR, Mossgrove_TrialWoods_Movement_M16
	waitmovement 0
	removeobject LOCALID_TRIAL_SILVAN_ALTAR
	setflag FLAG_TEMP_HIDE_SILVAN_ALTAR
	releaseall
	end

@ the egg that the totem has left; SILVAN keeps it as long as there is no room for it (also called in his house)
Mossgrove_TrialWoods_EventScript_GetEgg::
	special Tourmaline_GiveTotemEgg
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Mossgrove_TrialWoods_EventScript_EggNoRoom
	setflag FLAG_RECEIVED_TOTEM_EGG
	playfanfare MUS_OBTAIN_ITEM
	message Mossgrove_TrialWoods_Text_GotEgg
	waitmessage
	waitfanfare
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Common_EventScript_NopReturn
	msgbox Mossgrove_TrialWoods_Text_EggToPC, MSGBOX_DEFAULT
	return

Mossgrove_TrialWoods_EventScript_EggNoRoom::
	setspeaker SP_NAME_SILVAN
	msgbox Mossgrove_TrialWoods_Text_EggNoRoom, MSGBOX_DEFAULT
	return

Mossgrove_TrialWoods_EventScript_TotemLost::
	lockall
	msgbox Mossgrove_TrialWoods_Text_TotemLost, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	call Mossgrove_TrialWoods_EventScript_TotemLeaves
	releaseall
	end

Mossgrove_TrialWoods_EventScript_TotemLeaves::
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 60
	playse SE_M_PETAL_DANCE
	special Tourmaline_TrialPetals
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_TRIAL_TOTEM
	setflag FLAG_TEMP_HIDE_TOTEM
	fadescreen FADE_FROM_WHITE
	fadeinbgm 1
	delay 30
	return

Mossgrove_TrialWoods_EventScript_StepRight::
	applymovement LOCALID_PLAYER, Mossgrove_TrialWoods_Movement_M17
	waitmovement 0
	return

Mossgrove_TrialWoods_EventScript_StepLeft::
	applymovement LOCALID_PLAYER, Mossgrove_TrialWoods_Movement_M18
	waitmovement 0
	return

Mossgrove_TrialWoods_Movement_M0:
	walk_down
	walk_in_place_faster_left
	step_end

Mossgrove_TrialWoods_Movement_M1:
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

Mossgrove_TrialWoods_Movement_M2:
	walk_in_place_faster_right
	step_end

Mossgrove_TrialWoods_Movement_M3:
	walk_up
	walk_in_place_faster_left
	step_end

Mossgrove_TrialWoods_Movement_M4:
	walk_up
	walk_up
	walk_in_place_faster_left
	step_end

Mossgrove_TrialWoods_Movement_M5:
	walk_in_place_faster_right
	step_end

Mossgrove_TrialWoods_Movement_M6:
	walk_right
	step_end

Mossgrove_TrialWoods_Movement_M7:
	jump_in_place_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Mossgrove_TrialWoods_Movement_M8:
	jump_in_place_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

Mossgrove_TrialWoods_Movement_M9:
	walk_in_place_faster_left
	walk_in_place_faster_up
	walk_in_place_faster_right
	walk_in_place_faster_down
	walk_in_place_faster_left
	walk_in_place_faster_up
	walk_in_place_faster_right
	walk_in_place_faster_down
	walk_in_place_faster_left
	walk_in_place_faster_up
	walk_in_place_faster_right
	walk_in_place_faster_down
	step_end

Mossgrove_TrialWoods_Movement_M10:
	jump_2_down
	step_end

Mossgrove_TrialWoods_Movement_M11:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

Mossgrove_TrialWoods_Movement_M12:
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_down
	step_end

Mossgrove_TrialWoods_Movement_M13:
	walk_in_place_faster_up
	step_end

Mossgrove_TrialWoods_Movement_M14:
	jump_in_place_down
	step_end

Mossgrove_TrialWoods_Movement_M15:
	walk_in_place_faster_down
	step_end

Mossgrove_TrialWoods_Movement_M16:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

Mossgrove_TrialWoods_Movement_M17:
	walk_right
	walk_in_place_faster_up
	step_end

Mossgrove_TrialWoods_Movement_M18:
	walk_left
	walk_in_place_faster_up
	step_end

Mossgrove_TrialWoods_Text_NameDEW:
	.string "{TM_DE}MORNING DEW$MORGENTAU$"

Mossgrove_TrialWoods_Text_NameGLOWCAP:
	.string "{TM_DE}GLOWCAP$LEUCHTPILZ$"

Mossgrove_TrialWoods_Text_NameHONEY:
	.string "{TM_DE}WILD HONEY$WALDHONIG$"

Mossgrove_TrialWoods_Text_NameRESIN:
	.string "{TM_DE}AMBER RESIN$GOLDHARZ$"

Mossgrove_TrialWoods_Text_NameMINT:
	.string "{TM_DE}DREAM MINT$TRAUMMINZE$"

Mossgrove_TrialWoods_Text_NamePETAL:
	.string "{TM_DE}SUN PETAL$SONNENBLÜTE$"

Mossgrove_TrialWoods_Text_NameNETTLE:
	.string "{TM_DE}STINGNETTLE$BRENNNESSEL$"

Mossgrove_TrialWoods_Text_NameROOT:
	.string "{TM_DE}BITTERROOT$BITTERWURZ$"

Mossgrove_TrialWoods_Text_Here:
	tm_de 1268
	.string "There you are! Welcome to the\n"
	.string "BLOSSOM WOODS. Take a deep breath…\l"
	.string "Doesn't it smell wonderful?\p"
	.string "The TOTEM of these woods is\n"
	.string "LILLIGANT, the queen of the\l"
	.string "flowers. But it is shy. It only\l"
	.string "comes if it is called with the\l"
	.string "right scent.$"

Mossgrove_TrialWoods_Text_Task:
	tm_de 1299
	.string "That's your trial: find SIX\n"
	.string "ingredients and put them into the\l"
	.string "bowl on the altar in the north, in\l"
	.string "the right order.\p"
	.string "Some grow here, some belong to\n"
	.string "POKéMON, and some are in the\l"
	.string "pockets of TRAINERS. Take this for\l"
	.string "them!$"

Mossgrove_TrialWoods_Text_Again:
	tm_de 1230
	.string "There you are again! The woods have\n"
	.string "come to rest, and everything grows\l"
	.string "in its old place.\p"
	.string "A new try, a new BASKET. You\n"
	.string "already know how it works!$"

Mossgrove_TrialWoods_Text_LeaveAsk:
	tm_de 1271
	.string "Wait! During the trial, nobody may\n"
	.string "leave the BLOSSOM WOODS.\p"
	.string "If you go now, you have to give me\n"
	.string "back the BASKET with all the\l"
	.string "ingredients, and the trial starts\l"
	.string "again from the beginning. Do you\l"
	.string "really want to leave?$"

Mossgrove_TrialWoods_Text_LeaveNo:
	tm_de 1272
	.string "Good! LILLIGANT likes people who\n"
	.string "don't give up.$"

Mossgrove_TrialWoods_Text_LeaveYes:
	tm_de 1273
	.string "All right. I'll take the BASKET and\n"
	.string "put everything back where it\l"
	.string "belongs.\p"
	.string "Come back when you're ready. I'll\n"
	.string "wait here!$"

Mossgrove_TrialWoods_Text_GotBasket:
	tm_de 1257
	.string "{PLAYER} received the BASKET!$"

Mossgrove_TrialWoods_Text_Rhyme0:
	tm_de 1283
	.string "And now listen carefully. This old\n"
	.string "rhyme tells you what you need, and\l"
	.string "in which order:$"

Mossgrove_TrialWoods_Text_Rhyme:
	tm_de 1282
	.string "“First comes the DEW, so clear and\n"
	.string "bright, then stir the GLOWCAP's\l"
	.string "gentle light.\p"
	.string "“The HONEY's sweet, the RESIN\n"
	.string "binds, the MINT awakens sleepy\l"
	.string "minds.\p"
	.string "“The SUN PETAL goes last of all and\n"
	.string "lets the TOTEM hear your call.”$"

Mossgrove_TrialWoods_Text_Advice:
	tm_de 1229
	.string "Not everything that grows here\n"
	.string "belongs in the bowl. So look\l"
	.string "closely!\p"
	.string "I'll stay here. Come to me if you\n"
	.string "want to hear the rhyme again or if\l"
	.string "your team needs a rest.$"

Mossgrove_TrialWoods_Text_AskRhyme:
	tm_de 1236
	.string "Shall I tell you the rhyme again,\n"
	.string "and where to look?$"

Mossgrove_TrialWoods_Text_Hints:
	tm_de 1269
	.string "The DEW lies in a lily at the pond\n"
	.string "in the south east. The GLOWCAP\l"
	.string "grows in the clearing in the south.\p"
	.string "The HONEY hangs in the tree in the\n"
	.string "north west. An ODDISH in the middle\l"
	.string "of the woods loves the MINT.\p"
	.string "And FLORA at the pond and TILL in\n"
	.string "the north east only give something\l"
	.string "away if you beat them.$"

Mossgrove_TrialWoods_Text_Heals:
	tm_de 1267
	.string "And now a little rest for your\n"
	.string "team!$"

Mossgrove_TrialWoods_Text_Ready:
	tm_de 1280
	.string "I can smell it from here! The\n"
	.string "offering is perfect.\p"
	.string "Go to the ALTAR and call LILLIGANT.\n"
	.string "It fights with GRASS, and strong\l"
	.string "gusts of wind tear its aura open.\l"
	.string "I'll heal your team once more!$"

Mossgrove_TrialWoods_Text_BasketFull:
	tm_de 1238
	.string "All six ingredients are in the\n"
	.string "BASKET! Now to the ALTAR in the\l"
	.string "north!$"

Mossgrove_TrialWoods_Text_GotDEW:
	tm_de 1258
	.string "{PLAYER} put the MORNING DEW into\n"
	.string "the BASKET!$"

Mossgrove_TrialWoods_Text_GotGLOWCAP:
	tm_de 1260
	.string "{PLAYER} put the GLOWCAP into the\n"
	.string "BASKET!$"

Mossgrove_TrialWoods_Text_GotHONEY:
	tm_de 1261
	.string "{PLAYER} put the WILD HONEY into\n"
	.string "the BASKET!$"

Mossgrove_TrialWoods_Text_GotRESIN:
	tm_de 1265
	.string "{PLAYER} put the AMBER RESIN into\n"
	.string "the BASKET!$"

Mossgrove_TrialWoods_Text_GotMINT:
	tm_de 1262
	.string "{PLAYER} put the DREAM MINT into\n"
	.string "the BASKET!$"

Mossgrove_TrialWoods_Text_GotPETAL:
	tm_de 1264
	.string "{PLAYER} put the SUN PETAL into the\n"
	.string "BASKET!$"

Mossgrove_TrialWoods_Text_GotNETTLE:
	tm_de 1263
	.string "{PLAYER} put the STINGNETTLE into\n"
	.string "the BASKET!$"

Mossgrove_TrialWoods_Text_GotROOT:
	tm_de 1266
	.string "{PLAYER} put the BITTERROOT into\n"
	.string "the BASKET!$"

Mossgrove_TrialWoods_Text_DewLily:
	tm_de 1243
	.string "This lily stands in the shade.\n"
	.string "Clear MORNING DEW still sparkles in\l"
	.string "its blossom!$"

Mossgrove_TrialWoods_Text_DryLily:
	tm_de 1244
	.string "A white lily. The sun has dried it\n"
	.string "completely.$"

Mossgrove_TrialWoods_Text_Glowcap:
	tm_de 1254
	.string "These mushrooms give off a soft\n"
	.string "blue light. They must be GLOWCAPS!$"

Mossgrove_TrialWoods_Text_GlowcapRest:
	tm_de 1255
	.string "The other GLOWCAPS should go on\n"
	.string "glowing here.$"

Mossgrove_TrialWoods_Text_RedFungi:
	tm_de 1281
	.string "Red mushrooms. They don't glow. One\n"
	.string "of them is… blinking?$"

Mossgrove_TrialWoods_Text_GoldFungi:
	tm_de 1256
	.string "Golden mushrooms! Do they glow, or\n"
	.string "is that only the sun? You reach out\l"
	.string "your hand…$"

Mossgrove_TrialWoods_Text_Ambush:
	tm_de 1234
	.string "Those aren't mushrooms at all!$"

Mossgrove_TrialWoods_Text_Stump:
	tm_de 1297
	.string "A gnarled root grows out of the\n"
	.string "stump. It smells very bitter.$"

Mossgrove_TrialWoods_Text_StumpEmpty:
	tm_de 1298
	.string "There's nothing left on the stump\n"
	.string "but moss.$"

Mossgrove_TrialWoods_Text_Nettle:
	tm_de 1274
	.string "A bush full of nettles. Ouch! One\n"
	.string "leaf sticks to your sleeve.$"

Mossgrove_TrialWoods_Text_NettleEmpty:
	tm_de 1275
	.string "Nettles. Once was enough.$"

Mossgrove_TrialWoods_Text_Combee:
	tm_de 1241
	.string "COMBEE: Bzzzz!\p"
	.string "The swarm is guarding the honey in\n"
	.string "the tree. Do you want to take on\l"
	.string "the strongest one?$"

Mossgrove_TrialWoods_Text_CombeeBeaten:
	tm_de 1242
	.string "The swarm is impressed! It leaves a\n"
	.string "piece of honeycomb for you.$"

Mossgrove_TrialWoods_Text_HoneyTreeEmpty:
	tm_de 1270
	.string "It smells sweet here. The COMBEE\n"
	.string "have flown on to the next flowers.$"

Mossgrove_TrialWoods_Text_Oddish1:
	tm_de 1276
	.string "{TM_NAME}ODDISH: Oddish!\p"
	.string "It has a sprig of mint in its\n"
	.string "mouth! It giggles and runs away to\l"
	.string "the EAST.$"

Mossgrove_TrialWoods_Text_Oddish2:
	tm_de 1277
	.string "{TM_NAME}ODDISH: Odd-odd-oddish!\p"
	.string "It wants to play tag! And off it\n"
	.string "goes, to the honey tree in the\l"
	.string "NORTH WEST.$"

Mossgrove_TrialWoods_Text_Oddish3:
	tm_de 1278
	.string "{TM_NAME}ODDISH: Oddiii…\p"
	.string "It's completely out of breath.\n"
	.string "You've won! It gives you its mint\l"
	.string "as a prize.$"

Mossgrove_TrialWoods_Text_OddishHappy:
	tm_de 1279
	.string "ODDISH rubs against your leg. It's\n"
	.string "happy!$"

Mossgrove_TrialWoods_Text_FloraIntro:
	tm_de 1253
	.string "You're looking for something bright\n"
	.string "and yellow, aren't you? You'll have\l"
	.string "to earn it!$"

Mossgrove_TrialWoods_Text_FloraDefeat:
	tm_de 1251
	.string "My garden is wilting!$"

Mossgrove_TrialWoods_Text_FloraGives:
	tm_de 1252
	.string "You've got a green thumb for\n"
	.string "battles! Here, a petal of my most\l"
	.string "beautiful sunflower.$"

Mossgrove_TrialWoods_Text_FloraAfter:
	tm_de 1250
	.string "The lilies here close when the sun\n"
	.string "shines on them. Only the one in the\l"
	.string "shade on the other side of the pond\l"
	.string "still has dew.$"

Mossgrove_TrialWoods_Text_TillIntro:
	tm_de 1303
	.string "I've found something golden! You'll\n"
	.string "only get it if you beat my bugs!$"

Mossgrove_TrialWoods_Text_TillDefeat:
	tm_de 1301
	.string "Squashed!$"

Mossgrove_TrialWoods_Text_TillGives:
	tm_de 1302
	.string "A promise is a promise. This RESIN\n"
	.string "comes from the oldest tree in the\l"
	.string "woods. It sticks to everything!$"

Mossgrove_TrialWoods_Text_TillAfter:
	tm_de 1300
	.string "My hand is still stuck to my net.\n"
	.string "Oh well.$"

Mossgrove_TrialWoods_Text_RunaIntro:
	tm_de 1286
	.string "Halt! The ALTAR lies ahead. I make\n"
	.string "sure that nobody wakes the TOTEM\l"
	.string "just for fun!$"

Mossgrove_TrialWoods_Text_RunaDefeat:
	tm_de 1285
	.string "You're serious about it!$"

Mossgrove_TrialWoods_Text_RunaAfter:
	tm_de 1284
	.string "The rhyme is carved into the sign\n"
	.string "next to the ALTAR. If you mix\l"
	.string "something up, simply start again.$"

Mossgrove_TrialWoods_Text_SignTrial:
	tm_de 1290
	.string "BLOSSOM WOODS\p"
	.string "Place of the first totem trial\p"
	.string "NORTH EAST: ALTAR\p"
	.string "SOUTH EAST: POND$"

Mossgrove_TrialWoods_Text_SignRecipe:
	tm_de 1289
	.string "An old rhyme is carved into the\n"
	.string "wood:$"

Mossgrove_TrialWoods_Text_AltarMissing:
	tm_de 1233
	.string "An altar covered in moss, with an\n"
	.string "empty bowl on top.\p"
	.string "Something is still missing…$"

Mossgrove_TrialWoods_Text_AltarAsk:
	tm_de 1231
	.string "The bowl on the altar is empty. You\n"
	.string "have everything you need.\p"
	.string "Do you want to put the ingredients\n"
	.string "in?$"

Mossgrove_TrialWoods_Text_WhatNext:
	tm_de 1307
	.string "What goes into the bowl?$"

Mossgrove_TrialWoods_Text_Step1:
	tm_de 1291
	.string "Clear drops collect at the bottom\n"
	.string "of the bowl.$"

Mossgrove_TrialWoods_Text_Step2:
	tm_de 1292
	.string "The water begins to glow!$"

Mossgrove_TrialWoods_Text_Step3:
	tm_de 1293
	.string "It smells sweet. A few leaves start\n"
	.string "to rustle.$"

Mossgrove_TrialWoods_Text_Step4:
	tm_de 1294
	.string "The brew turns thick and golden.$"

Mossgrove_TrialWoods_Text_Step5:
	tm_de 1295
	.string "A fresh breeze blows through the\n"
	.string "clearing.$"

Mossgrove_TrialWoods_Text_Step6:
	tm_de 1296
	.string "The petal melts like sunlight. The\n"
	.string "scent rises and fills the whole\l"
	.string "forest!$"

Mossgrove_TrialWoods_Text_WrongPart:
	tm_de 1308
	.string "Pffft! The brew hisses and turns\n"
	.string "grey. That was wrong!\p"
	.string "Luckily, there's enough left in the\n"
	.string "BASKET. Start again?$"

Mossgrove_TrialWoods_Text_ScentHeals:
	tm_de 1288
	.string "The scent gives your POKéMON new\n"
	.string "strength!$"

Mossgrove_TrialWoods_Text_CallAgain:
	tm_de 1240
	.string "The scent still hangs in the air.\p"
	.string "Do you want to call the TOTEM\n"
	.string "POKéMON?$"

Mossgrove_TrialWoods_Text_Rustling:
	tm_de 1287
	.string "The ground trembles… Petals are\n"
	.string "flying in from everywhere!$"

Mossgrove_TrialWoods_Text_TotemAppears:
	tm_de 1304
	.string "TOTEM LILLIGANT dances out of the\n"
	.string "sea of blossoms and challenges you!$"

Mossgrove_TrialWoods_Text_TotemBeaten:
	tm_de 1305
	.string "LILLIGANT curtsies to you. You have\n"
	.string "passed its trial!$"

Mossgrove_TrialWoods_Text_TotemLost:
	tm_de 1306
	.string "LILLIGANT turns away and vanishes\n"
	.string "among the blossoms.\p"
	.string "But the scent still hangs in the\n"
	.string "air. It wraps your POKéMON and\l"
	.string "gives them new strength!$"

Mossgrove_TrialWoods_Text_YouDidIt:
	tm_de 1309
	.string "I saw everything! LILLIGANT hasn't\n"
	.string "danced like that for years!\p"
	.string "{PLAYER}, you've passed the TRIAL\n"
	.string "OF THE GRASS! Please take this. It\l"
	.string "was lying among the petals.$"

Mossgrove_TrialWoods_Text_BasketBack:
	tm_de 1237
	.string "The BASKET and what is left of the\n"
	.string "ingredients stay here with me. The\l"
	.string "woods will need them for the next\l"
	.string "one who comes.$"

Mossgrove_TrialWoods_Text_BasketGone:
	tm_de 1239
	.string "{PLAYER} gave back the BASKET with\n"
	.string "all the ingredients.$"

Mossgrove_TrialWoods_Text_AnEgg:
	tm_de 1235
	.string "Wait… There, in the bowl on the\n"
	.string "ALTAR! That's an EGG!\p"
	.string "LILLIGANT has left it there. I've\n"
	.string "never seen it do that before!$"

Mossgrove_TrialWoods_Text_EggMoves:
	tm_de 1246
	.string "The EGG wobbles. It glitters\n"
	.string "strangely in the light.$"

Mossgrove_TrialWoods_Text_GotEgg:
	tm_de 1259
	.string "{PLAYER} received the TOTEM's EGG!$"

Mossgrove_TrialWoods_Text_EggToPC:
	tm_de 1248
	.string "Your team is full. The EGG was sent\n"
	.string "to a BOX in the PC.$"

Mossgrove_TrialWoods_Text_EggNoRoom:
	tm_de 1247
	.string "Oh, you have no room for it,\n"
	.string "neither in your team nor in your\l"
	.string "BOXES. I'll keep the EGG warm at my\l"
	.string "place. Come and get it!$"

Mossgrove_TrialWoods_Text_EggGift:
	tm_de 1245
	.string "It has entrusted its child to you.\n"
	.string "Carry it with you, then it'll hatch\l"
	.string "some day. Something very special\l"
	.string "must be in there!$"

Mossgrove_TrialWoods_Text_Farewell:
	tm_de 1249
	.string "And one more thing: SERICA, the\n"
	.string "LEADER of the GYM in MOSSGROVE,\l"
	.string "only opens her door to those who\l"
	.string "have passed this trial. So to you!\l"
	.string "She must be on her way home by now.\p"
	.string "Hm… Can you feel that? The wind\n"
	.string "from the village smells of nothing\l"
	.string "at all. How strange. I'm going home\l"
	.string "to close my shutters. You're always\l"
	.string "welcome at my place!$"

Mossgrove_TrialWoods_Text_AltarDone:
	tm_de 1232
	.string "The bowl is empty. A single petal\n"
	.string "lies in it. It smells of summer.$"
