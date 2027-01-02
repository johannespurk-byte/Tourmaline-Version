Mossgrove_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Mossgrove_Gym_OnLoad
	.byte 0

Mossgrove_Gym_OnLoad:
	goto_if_defeated TRAINER_ISLE_SERICA, Mossgrove_Gym_OnLoadAllOpen
	call Mossgrove_Gym_EventScript_DrawWebs
	call Mossgrove_Gym_EventScript_CountThreads
	call_if_eq VAR_0x8005, 0, Mossgrove_Gym_EventScript_OpenCurtain
	end

Mossgrove_Gym_OnLoadAllOpen:
	call Mossgrove_Gym_EventScript_OpenAll
	end

Mossgrove_Gym_EventScript_DrawWebs::
	call_if_eq VAR_TEMP_1, 0, Mossgrove_Gym_EventScript_BlueStart
	call_if_eq VAR_TEMP_1, 1, Mossgrove_Gym_EventScript_BlueTurned
	call_if_eq VAR_TEMP_2, 0, Mossgrove_Gym_EventScript_GoldStart
	call_if_eq VAR_TEMP_2, 1, Mossgrove_Gym_EventScript_GoldTurned
	call_if_eq VAR_TEMP_3, 0, Mossgrove_Gym_EventScript_RedStart
	call_if_eq VAR_TEMP_3, 1, Mossgrove_Gym_EventScript_RedTurned
	return

Mossgrove_Gym_EventScript_BlueStart::
	setmetatile 7, 14, 0x20A, FALSE
	setmetatile 7, 15, 0x20C, FALSE
	setmetatile 3, 12, 0x219, TRUE
	setmetatile 4, 12, 0x21B, TRUE
	return

Mossgrove_Gym_EventScript_BlueTurned::
	setmetatile 7, 14, 0x209, TRUE
	setmetatile 7, 15, 0x20B, TRUE
	setmetatile 3, 12, 0x21A, FALSE
	setmetatile 4, 12, 0x21C, FALSE
	return

Mossgrove_Gym_EventScript_GoldStart::
	setmetatile 7, 9, 0x201, TRUE
	setmetatile 7, 10, 0x203, TRUE
	setmetatile 14, 9, 0x206, FALSE
	setmetatile 14, 10, 0x208, FALSE
	setmetatile 14, 19, 0x216, FALSE
	setmetatile 14, 20, 0x218, FALSE
	setmetatile 17, 12, 0x21D, TRUE
	setmetatile 18, 12, 0x21F, TRUE
	return

Mossgrove_Gym_EventScript_GoldTurned::
	setmetatile 7, 9, 0x202, FALSE
	setmetatile 7, 10, 0x204, FALSE
	setmetatile 14, 9, 0x205, TRUE
	setmetatile 14, 10, 0x207, TRUE
	setmetatile 14, 19, 0x215, TRUE
	setmetatile 14, 20, 0x217, TRUE
	setmetatile 17, 12, 0x21E, FALSE
	setmetatile 18, 12, 0x220, FALSE
	return

Mossgrove_Gym_EventScript_RedStart::
	setmetatile 14, 14, 0x20D, TRUE
	setmetatile 14, 15, 0x20F, TRUE
	setmetatile 7, 19, 0x211, TRUE
	setmetatile 7, 20, 0x213, TRUE
	setmetatile 10, 17, 0x222, FALSE
	setmetatile 11, 17, 0x224, FALSE
	return

Mossgrove_Gym_EventScript_RedTurned::
	setmetatile 14, 14, 0x20E, FALSE
	setmetatile 14, 15, 0x210, FALSE
	setmetatile 7, 19, 0x212, FALSE
	setmetatile 7, 20, 0x214, FALSE
	setmetatile 10, 17, 0x221, TRUE
	setmetatile 11, 17, 0x223, TRUE
	return

Mossgrove_Gym_EventScript_OpenAll::
	setmetatile 7, 14, 0x20A, FALSE
	setmetatile 7, 15, 0x20C, FALSE
	setmetatile 3, 12, 0x21A, FALSE
	setmetatile 4, 12, 0x21C, FALSE
	setmetatile 7, 9, 0x202, FALSE
	setmetatile 7, 10, 0x204, FALSE
	setmetatile 14, 9, 0x206, FALSE
	setmetatile 14, 10, 0x208, FALSE
	setmetatile 14, 19, 0x216, FALSE
	setmetatile 14, 20, 0x218, FALSE
	setmetatile 17, 12, 0x21E, FALSE
	setmetatile 18, 12, 0x220, FALSE
	setmetatile 14, 14, 0x20E, FALSE
	setmetatile 14, 15, 0x210, FALSE
	setmetatile 7, 19, 0x212, FALSE
	setmetatile 7, 20, 0x214, FALSE
	setmetatile 10, 17, 0x222, FALSE
	setmetatile 11, 17, 0x224, FALSE
Mossgrove_Gym_EventScript_OpenCurtain::
	setmetatile 10, 7, 0x226, FALSE
	setmetatile 11, 7, 0x227, FALSE
	return

@ VAR_0x8005: how many threads still hold the curtain, one for each TRAINER
Mossgrove_Gym_EventScript_CountThreads::
	setvar VAR_0x8005, 0
	call_if_not_defeated TRAINER_ISLE_LUIS, Mossgrove_Gym_EventScript_OneThread
	call_if_not_defeated TRAINER_ISLE_ANNI, Mossgrove_Gym_EventScript_OneThread
	call_if_not_defeated TRAINER_ISLE_KURT, Mossgrove_Gym_EventScript_OneThread
	call_if_not_defeated TRAINER_ISLE_FRIEDA, Mossgrove_Gym_EventScript_OneThread
	call_if_not_defeated TRAINER_ISLE_ROSALIE, Mossgrove_Gym_EventScript_OneThread
	call_if_not_defeated TRAINER_ISLE_NADJA, Mossgrove_Gym_EventScript_OneThread
	return

Mossgrove_Gym_EventScript_OneThread::
	addvar VAR_0x8005, 1
	return

Mossgrove_Gym_EventScript_SpindleBlue::
	lockall
	goto_if_defeated TRAINER_ISLE_SERICA, Mossgrove_Gym_EventScript_SpindleRests
	msgbox Mossgrove_Gym_Text_SpindleBlue, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Mossgrove_Gym_EventScript_Release
	closemessage
	playse SE_M_STRING_SHOT
	delay 20
	call_if_eq VAR_TEMP_1, 0, Mossgrove_Gym_EventScript_BlueTurned
	call_if_eq VAR_TEMP_1, 1, Mossgrove_Gym_EventScript_BlueStart
	setvar VAR_0x8004, 1
	subvar VAR_0x8004, VAR_TEMP_1
	copyvar VAR_TEMP_1, VAR_0x8004
	special DrawWholeMapView
	playse SE_CLICK
	delay 20
	releaseall
	end

Mossgrove_Gym_EventScript_WebBlue0::
	goto_if_defeated TRAINER_ISLE_SERICA, Mossgrove_Gym_EventScript_Nothing
	goto_if_eq VAR_TEMP_1, 1, Mossgrove_Gym_EventScript_Nothing
	msgbox Mossgrove_Gym_Text_WebBlue, MSGBOX_SIGN
	end

Mossgrove_Gym_EventScript_WebBlue1::
	goto_if_defeated TRAINER_ISLE_SERICA, Mossgrove_Gym_EventScript_Nothing
	goto_if_eq VAR_TEMP_1, 0, Mossgrove_Gym_EventScript_Nothing
	msgbox Mossgrove_Gym_Text_WebBlue, MSGBOX_SIGN
	end

Mossgrove_Gym_EventScript_SpindleGold::
	lockall
	goto_if_defeated TRAINER_ISLE_SERICA, Mossgrove_Gym_EventScript_SpindleRests
	msgbox Mossgrove_Gym_Text_SpindleGold, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Mossgrove_Gym_EventScript_Release
	closemessage
	playse SE_M_STRING_SHOT
	delay 20
	call_if_eq VAR_TEMP_2, 0, Mossgrove_Gym_EventScript_GoldTurned
	call_if_eq VAR_TEMP_2, 1, Mossgrove_Gym_EventScript_GoldStart
	setvar VAR_0x8004, 1
	subvar VAR_0x8004, VAR_TEMP_2
	copyvar VAR_TEMP_2, VAR_0x8004
	special DrawWholeMapView
	playse SE_CLICK
	delay 20
	releaseall
	end

Mossgrove_Gym_EventScript_WebGold0::
	goto_if_defeated TRAINER_ISLE_SERICA, Mossgrove_Gym_EventScript_Nothing
	goto_if_eq VAR_TEMP_2, 1, Mossgrove_Gym_EventScript_Nothing
	msgbox Mossgrove_Gym_Text_WebGold, MSGBOX_SIGN
	end

Mossgrove_Gym_EventScript_WebGold1::
	goto_if_defeated TRAINER_ISLE_SERICA, Mossgrove_Gym_EventScript_Nothing
	goto_if_eq VAR_TEMP_2, 0, Mossgrove_Gym_EventScript_Nothing
	msgbox Mossgrove_Gym_Text_WebGold, MSGBOX_SIGN
	end

Mossgrove_Gym_EventScript_SpindleRed::
	lockall
	goto_if_defeated TRAINER_ISLE_SERICA, Mossgrove_Gym_EventScript_SpindleRests
	msgbox Mossgrove_Gym_Text_SpindleRed, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Mossgrove_Gym_EventScript_Release
	closemessage
	playse SE_M_STRING_SHOT
	delay 20
	call_if_eq VAR_TEMP_3, 0, Mossgrove_Gym_EventScript_RedTurned
	call_if_eq VAR_TEMP_3, 1, Mossgrove_Gym_EventScript_RedStart
	setvar VAR_0x8004, 1
	subvar VAR_0x8004, VAR_TEMP_3
	copyvar VAR_TEMP_3, VAR_0x8004
	special DrawWholeMapView
	playse SE_CLICK
	delay 20
	releaseall
	end

Mossgrove_Gym_EventScript_WebRed0::
	goto_if_defeated TRAINER_ISLE_SERICA, Mossgrove_Gym_EventScript_Nothing
	goto_if_eq VAR_TEMP_3, 1, Mossgrove_Gym_EventScript_Nothing
	msgbox Mossgrove_Gym_Text_WebRed, MSGBOX_SIGN
	end

Mossgrove_Gym_EventScript_WebRed1::
	goto_if_defeated TRAINER_ISLE_SERICA, Mossgrove_Gym_EventScript_Nothing
	goto_if_eq VAR_TEMP_3, 0, Mossgrove_Gym_EventScript_Nothing
	msgbox Mossgrove_Gym_Text_WebRed, MSGBOX_SIGN
	end

Mossgrove_Gym_EventScript_SpindleRests::
	msgbox Mossgrove_Gym_Text_SpindleRests, MSGBOX_DEFAULT
Mossgrove_Gym_EventScript_Release::
	releaseall
Mossgrove_Gym_EventScript_Nothing::
	end

Mossgrove_Gym_EventScript_Curtain::
	lockall
	call Mossgrove_Gym_EventScript_CountThreads
	goto_if_eq VAR_0x8005, 0, Mossgrove_Gym_EventScript_Release
	buffernumberstring STR_VAR_1, VAR_0x8005
	msgbox Mossgrove_Gym_Text_Curtain, MSGBOX_DEFAULT
	releaseall
	end

@ after every battle: one thread less
Mossgrove_Gym_EventScript_CutThread::
	closemessage
	playse SE_M_CUT
	delay 30
	call Mossgrove_Gym_EventScript_CountThreads
	buffernumberstring STR_VAR_1, VAR_0x8005
	goto_if_eq VAR_0x8005, 0, Mossgrove_Gym_EventScript_CutLastThread
	goto_if_eq VAR_0x8005, 1, Mossgrove_Gym_EventScript_OneLeft
	msgbox Mossgrove_Gym_Text_ThreadsLeft, MSGBOX_DEFAULT
	return

Mossgrove_Gym_EventScript_OneLeft::
	msgbox Mossgrove_Gym_Text_OneLeft, MSGBOX_DEFAULT
	return

Mossgrove_Gym_EventScript_CutLastThread::
	call Mossgrove_Gym_EventScript_OpenCurtain
	special DrawWholeMapView
	playse SE_UNLOCK
	delay 30
	msgbox Mossgrove_Gym_Text_CurtainOpens, MSGBOX_DEFAULT
	return

Mossgrove_Gym_EventScript_Luis::
	trainerbattle_single TRAINER_ISLE_LUIS, Mossgrove_Gym_Text_LuisIntro, Mossgrove_Gym_Text_LuisDefeat, Mossgrove_Gym_EventScript_LuisBeaten
	msgbox Mossgrove_Gym_Text_LuisAfter, MSGBOX_AUTOCLOSE
	end

Mossgrove_Gym_EventScript_LuisBeaten::
	msgbox Mossgrove_Gym_Text_LuisAfter, MSGBOX_DEFAULT
	call Mossgrove_Gym_EventScript_CutThread
	release
	end

Mossgrove_Gym_EventScript_Anni::
	trainerbattle_single TRAINER_ISLE_ANNI, Mossgrove_Gym_Text_AnniIntro, Mossgrove_Gym_Text_AnniDefeat, Mossgrove_Gym_EventScript_AnniBeaten
	msgbox Mossgrove_Gym_Text_AnniAfter, MSGBOX_AUTOCLOSE
	end

Mossgrove_Gym_EventScript_AnniBeaten::
	msgbox Mossgrove_Gym_Text_AnniAfter, MSGBOX_DEFAULT
	call Mossgrove_Gym_EventScript_CutThread
	release
	end

Mossgrove_Gym_EventScript_Kurt::
	trainerbattle_single TRAINER_ISLE_KURT, Mossgrove_Gym_Text_KurtIntro, Mossgrove_Gym_Text_KurtDefeat, Mossgrove_Gym_EventScript_KurtBeaten
	msgbox Mossgrove_Gym_Text_KurtAfter, MSGBOX_AUTOCLOSE
	end

Mossgrove_Gym_EventScript_KurtBeaten::
	msgbox Mossgrove_Gym_Text_KurtAfter, MSGBOX_DEFAULT
	call Mossgrove_Gym_EventScript_CutThread
	release
	end

Mossgrove_Gym_EventScript_Frieda::
	trainerbattle_single TRAINER_ISLE_FRIEDA, Mossgrove_Gym_Text_FriedaIntro, Mossgrove_Gym_Text_FriedaDefeat, Mossgrove_Gym_EventScript_FriedaBeaten
	msgbox Mossgrove_Gym_Text_FriedaAfter, MSGBOX_AUTOCLOSE
	end

Mossgrove_Gym_EventScript_FriedaBeaten::
	msgbox Mossgrove_Gym_Text_FriedaAfter, MSGBOX_DEFAULT
	call Mossgrove_Gym_EventScript_CutThread
	release
	end

Mossgrove_Gym_EventScript_Rosalie::
	trainerbattle_single TRAINER_ISLE_ROSALIE, Mossgrove_Gym_Text_RosalieIntro, Mossgrove_Gym_Text_RosalieDefeat, Mossgrove_Gym_EventScript_RosalieBeaten
	msgbox Mossgrove_Gym_Text_RosalieAfter, MSGBOX_AUTOCLOSE
	end

Mossgrove_Gym_EventScript_RosalieBeaten::
	msgbox Mossgrove_Gym_Text_RosalieAfter, MSGBOX_DEFAULT
	call Mossgrove_Gym_EventScript_CutThread
	release
	end

Mossgrove_Gym_EventScript_Nadja::
	trainerbattle_single TRAINER_ISLE_NADJA, Mossgrove_Gym_Text_NadjaIntro, Mossgrove_Gym_Text_NadjaDefeat, Mossgrove_Gym_EventScript_NadjaBeaten
	msgbox Mossgrove_Gym_Text_NadjaAfter, MSGBOX_AUTOCLOSE
	end

Mossgrove_Gym_EventScript_NadjaBeaten::
	msgbox Mossgrove_Gym_Text_NadjaAfter, MSGBOX_DEFAULT
	call Mossgrove_Gym_EventScript_CutThread
	release
	end

Mossgrove_Gym_EventScript_Serica::
	setspeaker SP_NAME_SERICA
	trainerbattle_single TRAINER_ISLE_SERICA, Mossgrove_Gym_Text_SericaIntro, Mossgrove_Gym_Text_SericaDefeat, Mossgrove_Gym_EventScript_SericaBeaten, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_TM_SILK_SNARE, Mossgrove_Gym_EventScript_GiveTM
	call_if_eq VAR_CORALIA_BOAT, 1, Mossgrove_Gym_EventScript_SailAsk
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Gym_Text_SericaAfter, MSGBOX_DEFAULT
	release
	end

Mossgrove_Gym_EventScript_SericaBeaten::
	setflag FLAG_BADGE01_GET
	message Mossgrove_Gym_Text_GotBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Gym_Text_BadgeInfo, MSGBOX_DEFAULT
	closemessage
	playse SE_M_STRING_SHOT2
	call Mossgrove_Gym_EventScript_OpenAll
	special DrawWholeMapView
	delay 30
Mossgrove_Gym_EventScript_GiveTM::
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Gym_Text_TakeThis, MSGBOX_DEFAULT
	giveitem ITEM_TM_SILK_SNARE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_SILK_SNARE
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Gym_Text_ExplainTM, MSGBOX_DEFAULT
	release
	end

Mossgrove_Gym_EventScript_Guide::
	lock
	faceplayer
	goto_if_defeated TRAINER_ISLE_SERICA, Mossgrove_Gym_EventScript_GuideAfter
	msgbox Mossgrove_Gym_Text_Guide, MSGBOX_DEFAULT
	release
	end

Mossgrove_Gym_EventScript_GuideAfter::
	msgbox Mossgrove_Gym_Text_GuideAfter, MSGBOX_DEFAULT
	release
	end

Mossgrove_Gym_EventScript_Statue::
	lockall
	goto_if_defeated TRAINER_ISLE_SERICA, Mossgrove_Gym_EventScript_StatueBeaten
	msgbox Mossgrove_Gym_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_Gym_EventScript_StatueBeaten::
	msgbox Mossgrove_Gym_Text_StatueBeaten, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_Gym_EventScript_Spinarak::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SPINARAK, CRY_MODE_NORMAL
	msgbox Mossgrove_Gym_Text_Spinarak, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Mossgrove_Gym_EventScript_Loom::
	msgbox Mossgrove_Gym_Text_Loom, MSGBOX_SIGN
	end

Mossgrove_Gym_EventScript_Wool::
	msgbox Mossgrove_Gym_Text_Wool, MSGBOX_SIGN
	end

@ ------------------------------ a sail for the boat (see voyage.py)
Mossgrove_Gym_EventScript_SailAsk::
	goto_if_set FLAG_BOAT_SAIL, Common_EventScript_NopReturn
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Gym_Text_SailHello, MSGBOX_DEFAULT
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Gym_Text_SailSilks, MSGBOX_DEFAULT
Mossgrove_Gym_EventScript_SailChoose::
	setspeaker SP_NAME_SERICA
	message Mossgrove_Gym_Text_SailWhich
	waitmessage
	dynmultipush Mossgrove_Gym_Text_Silk0, 0
	dynmultipush Mossgrove_Gym_Text_Silk1, 1
	dynmultipush Mossgrove_Gym_Text_Silk2, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Mossgrove_Gym_EventScript_SailLater
	goto_if_eq VAR_RESULT, 2, Mossgrove_Gym_EventScript_SailRight
	playse SE_FAILURE
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Gym_Text_SailWrong, MSGBOX_DEFAULT
	goto Mossgrove_Gym_EventScript_SailChoose

Mossgrove_Gym_EventScript_SailRight::
	playse SE_SUCCESS
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Gym_Text_SailRight, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_M_STRING_SHOT
	delay 50
	playse SE_M_STRING_SHOT2
	delay 50
	fadescreen FADE_FROM_BLACK
	setspeaker SP_NAME_NONE
	playfanfare MUS_OBTAIN_ITEM
	message Mossgrove_Gym_Text_GotSail
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	setflag FLAG_BOAT_SAIL
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Gym_Text_SailDone, MSGBOX_DEFAULT
	release
	end

Mossgrove_Gym_EventScript_SailLater::
	setspeaker SP_NAME_SERICA
	msgbox Mossgrove_Gym_Text_SailLater, MSGBOX_DEFAULT
	release
	end

Mossgrove_Gym_Text_Silk0:
	.string "{TM_DE}The red silk$Die rote Seide$"

Mossgrove_Gym_Text_Silk1:
	.string "{TM_DE}The blue silk$Die blaue Seide$"

Mossgrove_Gym_Text_Silk2:
	.string "{TM_DE}The golden silk$Die goldene Seide$"

Mossgrove_Gym_Text_SpindleBlue:
	tm_de 1055
	.string "A spindle with blue thread. It\n"
	.string "moves all the blue webs of the GYM.\p"
	.string "Turn it?$"

Mossgrove_Gym_Text_WebBlue:
	tm_de 1063
	.string "A web of blue thread. It's far too\n"
	.string "sticky to get through.$"

Mossgrove_Gym_Text_SpindleGold:
	tm_de 1056
	.string "A spindle with golden thread. It\n"
	.string "moves all the golden webs of the\l"
	.string "GYM.\p"
	.string "Turn it?$"

Mossgrove_Gym_Text_WebGold:
	tm_de 1064
	.string "A web of golden thread. It's far\n"
	.string "too sticky to get through.$"

Mossgrove_Gym_Text_SpindleRed:
	tm_de 1057
	.string "A spindle with red thread. It moves\n"
	.string "all the red webs of the GYM.\p"
	.string "Turn it?$"

Mossgrove_Gym_Text_WebRed:
	tm_de 1065
	.string "A web of red thread. It's far too\n"
	.string "sticky to get through.$"

Mossgrove_Gym_Text_SpindleRests:
	tm_de 1058
	.string "The spindle is empty. All the webs\n"
	.string "are open.$"

Mossgrove_Gym_Text_Curtain:
	tm_de 1020
	.string "A heavy curtain of silk. Threads\n"
	.string "that still hold it: {STR_VAR_1}.\p"
	.string "Each of the six TRAINERS of the GYM\n"
	.string "guards one of them.$"

Mossgrove_Gym_Text_ThreadsLeft:
	tm_de 1062
	.string "Snip! A thread of the silk curtain\n"
	.string "has been cut.\p"
	.string "{STR_VAR_1} more are holding it.$"

Mossgrove_Gym_Text_OneLeft:
	tm_de 1040
	.string "Snip! A thread of the silk curtain\n"
	.string "has been cut.\p"
	.string "Only one is left!$"

Mossgrove_Gym_Text_CurtainOpens:
	tm_de 1021
	.string "Snip! That was the last thread!\p"
	.string "In the north, the silk curtain\n"
	.string "glides open. The way to SERICA is\l"
	.string "clear!$"

Mossgrove_Gym_Text_Guide:
	tm_de 1028
	.string "Hey, future CHAMPION! Welcome to\n"
	.string "the GYM of MOSSGROVE!\p"
	.string "The webs here are too sticky to\n"
	.string "walk through. But turn a spindle,\l"
	.string "and all the closed webs of its\l"
	.string "colour open. The open ones close,\l"
	.string "though!\p"
	.string "A silk curtain hides SERICA. It\n"
	.string "hangs on six threads, and each of\l"
	.string "the six TRAINERS here guards one.\l"
	.string "You have to beat them all!\p"
	.string "SERICA leads BUG POKéMON. FIRE,\n"
	.string "FLYING and ROCK moves work wonders.\l"
	.string "But watch out: a STICKY WEB covers\l"
	.string "your side from the start. Whoever\l"
	.string "comes in gets slower. FLYING\l"
	.string "POKéMON don't mind!\p"
	.string "If you get lost in the webs, just\n"
	.string "go out and come in again. Then they\l"
	.string "all hang as before.$"

Mossgrove_Gym_Text_GuideAfter:
	tm_de 1029
	.string "You untangled every thread! The\n"
	.string "SILK BADGE looks great on you,\l"
	.string "future CHAMPION!$"

Mossgrove_Gym_Text_Statue:
	tm_de 1059
	.string "MOSSGROVE GYM\p"
	.string "LEADER: SERICA\p"
	.string "“She who holds the threads.”$"

Mossgrove_Gym_Text_StatueBeaten:
	tm_de 1060
	.string "MOSSGROVE GYM\p"
	.string "LEADER: SERICA\p"
	.string "SERICA'S WINNING\n"
	.string "TRAINERS:\n{PLAYER}$"

Mossgrove_Gym_Text_Spinarak:
	tm_de 1054
	.string "SPINARAK: Spiii!\p"
	.string "It winds up thread, round and\n"
	.string "round. It seems to be very proud of\l"
	.string "its work.$"

Mossgrove_Gym_Text_Loom:
	tm_de 1033
	.string "A half-finished cloth is stretched\n"
	.string "on the loom. The pattern shows a\l"
	.string "sleeping LEAVANNY.$"

Mossgrove_Gym_Text_Wool:
	tm_de 1066
	.string "Balls of silk in all colours. They\n"
	.string "are still warm from the sun.$"

Mossgrove_Gym_Text_LuisIntro:
	tm_de 1036
	.string "Got you! You walked right into my\n"
	.string "web!$"

Mossgrove_Gym_Text_LuisDefeat:
	tm_de 1035
	.string "Oh no, a hole in the net…$"

Mossgrove_Gym_Text_LuisAfter:
	tm_de 1034
	.string "I catch them with a net, but I let\n"
	.string "every second one go again. Fair's\l"
	.string "fair!$"

Mossgrove_Gym_Text_AnniIntro:
	tm_de 1018
	.string "I counted all the threads in here.\n"
	.string "There are exactly 4218! And you're\l"
	.string "about to tear one?$"

Mossgrove_Gym_Text_AnniDefeat:
	tm_de 1017
	.string "4217…$"

Mossgrove_Gym_Text_AnniAfter:
	tm_de 1016
	.string "The blue spindle in the middle does\n"
	.string "more than you think. Always look at\l"
	.string "what closes!$"

Mossgrove_Gym_Text_RosalieIntro:
	tm_de 1043
	.string "Shh! They're drying their wings.\n"
	.string "…Well, now they're awake. Then\l"
	.string "let's dance!$"

Mossgrove_Gym_Text_RosalieDefeat:
	tm_de 1042
	.string "What a graceful defeat!$"

Mossgrove_Gym_Text_RosalieAfter:
	tm_de 1041
	.string "First they're a WURMPLE, then a\n"
	.string "cocoon, and only then can they fly.\l"
	.string "Patience is worth it!$"

Mossgrove_Gym_Text_KurtIntro:
	tm_de 1032
	.string "Six legs are better than four! Do\n"
	.string "you want me to prove it?$"

Mossgrove_Gym_Text_KurtDefeat:
	tm_de 1031
	.string "Fine, it's not only about the legs.$"

Mossgrove_Gym_Text_KurtAfter:
	tm_de 1030
	.string "SERICA once untangled my whole\n"
	.string "collection. In the dark! That woman\l"
	.string "has magic hands.$"

Mossgrove_Gym_Text_FriedaIntro:
	tm_de 1025
	.string "I actually only wanted to have a\n"
	.string "picnic. But the bugs were faster!$"

Mossgrove_Gym_Text_FriedaDefeat:
	tm_de 1024
	.string "There goes my cake.$"

Mossgrove_Gym_Text_FriedaAfter:
	tm_de 1023
	.string "Since then, I always bring a second\n"
	.string "piece of cake. Now we're friends!$"

Mossgrove_Gym_Text_NadjaIntro:
	tm_de 1039
	.string "Nobody gets to SERICA before my\n"
	.string "thread is cut. And I'm the best\l"
	.string "TRAINER in this GYM!$"

Mossgrove_Gym_Text_NadjaDefeat:
	tm_de 1038
	.string "Cut clean through!$"

Mossgrove_Gym_Text_NadjaAfter:
	tm_de 1037
	.string "Heal your POKéMON before you go to\n"
	.string "SERICA. Her web is waiting for you\l"
	.string "before the battle has even begun.$"

Mossgrove_Gym_Text_SericaIntro:
	tm_de 1053
	.string "I felt every one of your steps. All\n"
	.string "the threads of this GYM run\l"
	.string "together in my hands.\p"
	.string "Outside, you're the one who woke up\n"
	.string "my village. In here, you're a guest\l"
	.string "in my web like everybody else.\p"
	.string "I weave, and I wait. My BUG POKéMON\n"
	.string "are patient, too.\p"
	.string "You're already standing in my web.\n"
	.string "Show me whether you can get free!$"

Mossgrove_Gym_Text_SericaDefeat:
	tm_de 1052
	.string "My finest thread… You didn't tear\n"
	.string "it. You untangled it!$"

Mossgrove_Gym_Text_GotBadge:
	tm_de 1026
	.string "{PLAYER} received the SILK BADGE\n"
	.string "from SERICA.$"

Mossgrove_Gym_Text_BadgeInfo:
	tm_de 1019
	.string "I've woven it into silver: the SILK\n"
	.string "BADGE. Whoever wears it never gets\l"
	.string "lost in a web again.\p"
	.string "And you may use CUT outside of\n"
	.string "battle now. But please not on my\l"
	.string "curtain!$"

Mossgrove_Gym_Text_TakeThis:
	tm_de 1061
	.string "And this one is for you, too. I\n"
	.string "wound it up myself.$"

Mossgrove_Gym_Text_ExplainTM:
	tm_de 1022
	.string "TM51 contains SILK SNARE. Sticky\n"
	.string "silk that hurts and always lowers\l"
	.string "the target's Speed.\p"
	.string "Whoever is slow has time to think.\n"
	.string "Remember that on your journey,\l"
	.string "{PLAYER}!$"

Mossgrove_Gym_Text_SericaAfter:
	tm_de 1051
	.string "ETERNIA has eighteen GYMS. Mine is\n"
	.string "the only one out here in the sea,\l"
	.string "the other seventeen are waiting on\l"
	.string "the mainland.\p"
	.string "Every journey is a thread. Yours\n"
	.string "still has many knots in front of\l"
	.string "it, and I'm looking forward to\l"
	.string "hearing about each one.$"

Mossgrove_Gym_Text_SailHello:
	tm_de 1045
	.string "A sail burnt by light? So they fear\n"
	.string "you more than I thought.\p"
	.string "My threads have been trembling\n"
	.string "since you came through the door.\l"
	.string "They always know before I do.$"

Mossgrove_Gym_Text_SailSilks:
	tm_de 1048
	.string "I have three kinds of silk. The red\n"
	.string "one keeps warmth in. The blue one\l"
	.string "doesn't let a drop of water\l"
	.string "through. The golden one throws back\l"
	.string "every ray that touches it.\p"
	.string "Think of how your sail was lost,\n"
	.string "{PLAYER}.$"

Mossgrove_Gym_Text_SailWhich:
	tm_de 1049
	.string "Which silk shall I weave?$"

Mossgrove_Gym_Text_SailWrong:
	tm_de 1050
	.string "It would be a beautiful sail. Until\n"
	.string "the next flash.\p"
	.string "What burnt the old one?$"

Mossgrove_Gym_Text_SailRight:
	tm_de 1047
	.string "Just so. Whoever comes with light\n"
	.string "shall get it back.\p"
	.string "Children! Everybody to the looms!$"

Mossgrove_Gym_Text_GotSail:
	tm_de 1027
	.string "{PLAYER} received a SAIL of golden\n"
	.string "silk!$"

Mossgrove_Gym_Text_SailDone:
	tm_de 1044
	.string "Six pairs of hands, one thread. Not\n"
	.string "one knot in it.\p"
	.string "When it fills with wind, think of\n"
	.string "us. That's what we wove into it.$"

Mossgrove_Gym_Text_SailLater:
	tm_de 1046
	.string "Take your time. Silk is patient.$"
