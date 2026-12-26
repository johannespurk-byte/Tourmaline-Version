CoraliaIsle_Lighthouse_Signal_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CoraliaIsle_Lighthouse_Signal_OnLoad
	.byte 0

CoraliaIsle_Lighthouse_Signal_OnLoad:
	call_if_lt VAR_CORALIA_TOWER, 8, CoraliaIsle_Lighthouse_Signal_EventScript_CloseGate
	end

CoraliaIsle_Lighthouse_Signal_EventScript_CloseGate::
	setmetatile 4, 2, 0x210, TRUE
	setmetatile 4, 3, 0x212, TRUE
	return

CoraliaIsle_Lighthouse_Signal_EventScript_Console::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 8, CoraliaIsle_Lighthouse_Signal_EventScript_Answered
	msgbox CoraliaIsle_Lighthouse_Signal_Text_Console, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lighthouse_Signal_EventScript_Leave
	closemessage
	special Tourmaline_NewSignal
	setvar VAR_TEMP_3, 3
CoraliaIsle_Lighthouse_Signal_EventScript_ShowSignal::
	setvar VAR_TEMP_5, 0
	setvar VAR_TEMP_4, 0
	setvar VAR_0x8004, 0
	delay 40
CoraliaIsle_Lighthouse_Signal_EventScript_ShowNext::
	specialvar VAR_RESULT, Tourmaline_GetSignal
	call CoraliaIsle_Lighthouse_Signal_EventScript_Flash
	addvar VAR_0x8004, 1
	goto_if_lt VAR_0x8004, VAR_TEMP_3, CoraliaIsle_Lighthouse_Signal_EventScript_ShowNext
	setvar VAR_TEMP_5, 1
	playse SE_PIN
CoraliaIsle_Lighthouse_Signal_EventScript_Leave::
	releaseall
	end

CoraliaIsle_Lighthouse_Signal_EventScript_Answered::
	msgbox CoraliaIsle_Lighthouse_Signal_Text_Answered, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Signal_EventScript_Flash::
	call_if_eq VAR_RESULT, 0, CoraliaIsle_Lighthouse_Signal_EventScript_FlashRed
	call_if_eq VAR_RESULT, 1, CoraliaIsle_Lighthouse_Signal_EventScript_FlashBlue
	call_if_eq VAR_RESULT, 2, CoraliaIsle_Lighthouse_Signal_EventScript_FlashGreen
	call_if_eq VAR_RESULT, 3, CoraliaIsle_Lighthouse_Signal_EventScript_FlashGold
	delay 6
	return

CoraliaIsle_Lighthouse_Signal_EventScript_FlashRed::
	playse SE_NOTE_C
	setmetatile 5, 8, 0x203, TRUE
	setmetatile 5, 7, 0x202, FALSE
	special DrawWholeMapView
	delay 20
	setmetatile 5, 8, 0x201, TRUE
	setmetatile 5, 7, 0x200, FALSE
	special DrawWholeMapView
	return

CoraliaIsle_Lighthouse_Signal_EventScript_LampRed::
	lockall
	setvar VAR_0x8005, 0
	goto CoraliaIsle_Lighthouse_Signal_EventScript_Press
	end

CoraliaIsle_Lighthouse_Signal_EventScript_FlashBlue::
	playse SE_NOTE_E
	setmetatile 8, 5, 0x207, TRUE
	setmetatile 8, 4, 0x206, FALSE
	special DrawWholeMapView
	delay 20
	setmetatile 8, 5, 0x205, TRUE
	setmetatile 8, 4, 0x204, FALSE
	special DrawWholeMapView
	return

CoraliaIsle_Lighthouse_Signal_EventScript_LampBlue::
	lockall
	setvar VAR_0x8005, 1
	goto CoraliaIsle_Lighthouse_Signal_EventScript_Press
	end

CoraliaIsle_Lighthouse_Signal_EventScript_FlashGreen::
	playse SE_NOTE_G
	setmetatile 11, 8, 0x20B, TRUE
	setmetatile 11, 7, 0x20A, FALSE
	special DrawWholeMapView
	delay 20
	setmetatile 11, 8, 0x209, TRUE
	setmetatile 11, 7, 0x208, FALSE
	special DrawWholeMapView
	return

CoraliaIsle_Lighthouse_Signal_EventScript_LampGreen::
	lockall
	setvar VAR_0x8005, 2
	goto CoraliaIsle_Lighthouse_Signal_EventScript_Press
	end

CoraliaIsle_Lighthouse_Signal_EventScript_FlashGold::
	playse SE_NOTE_C_HIGH
	setmetatile 8, 11, 0x20F, TRUE
	setmetatile 8, 10, 0x20E, FALSE
	special DrawWholeMapView
	delay 20
	setmetatile 8, 11, 0x20D, TRUE
	setmetatile 8, 10, 0x20C, FALSE
	special DrawWholeMapView
	return

CoraliaIsle_Lighthouse_Signal_EventScript_LampGold::
	lockall
	setvar VAR_0x8005, 3
	goto CoraliaIsle_Lighthouse_Signal_EventScript_Press
	end

CoraliaIsle_Lighthouse_Signal_EventScript_Press::
	copyvar VAR_RESULT, VAR_0x8005
	call CoraliaIsle_Lighthouse_Signal_EventScript_Flash
	goto_if_eq VAR_TEMP_5, 0, CoraliaIsle_Lighthouse_Signal_EventScript_Leave
	copyvar VAR_0x8004, VAR_TEMP_4
	specialvar VAR_RESULT, Tourmaline_GetSignal
	goto_if_ne VAR_RESULT, VAR_0x8005, CoraliaIsle_Lighthouse_Signal_EventScript_WrongLamp
	addvar VAR_TEMP_4, 1
	goto_if_lt VAR_TEMP_4, VAR_TEMP_3, CoraliaIsle_Lighthouse_Signal_EventScript_Leave
	setvar VAR_TEMP_5, 0
	playse SE_SUCCESS
	goto_if_ge VAR_TEMP_3, 5, CoraliaIsle_Lighthouse_Signal_EventScript_Solved
	addvar VAR_TEMP_3, 1
	msgbox CoraliaIsle_Lighthouse_Signal_Text_Longer, MSGBOX_DEFAULT
	closemessage
	goto CoraliaIsle_Lighthouse_Signal_EventScript_ShowSignal
	end

CoraliaIsle_Lighthouse_Signal_EventScript_WrongLamp::
	setvar VAR_TEMP_5, 0
	playse SE_FAILURE
	msgbox CoraliaIsle_Lighthouse_Signal_Text_WrongLamp, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Signal_EventScript_Solved::
	delay 30
	playse SE_SHIP
	msgbox CoraliaIsle_Lighthouse_Signal_Text_ShipAnswers, MSGBOX_DEFAULT
	closemessage
	playse SE_UNLOCK
	setmetatile 4, 2, 0x211, FALSE
	setmetatile 4, 3, 0x213, FALSE
	special DrawWholeMapView
	setvar VAR_CORALIA_TOWER, 8
	delay 20
	msgbox CoraliaIsle_Lighthouse_Signal_Text_GateOpen, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Signal_EventScript_Grunt::
	trainerbattle_single TRAINER_ISLE_LICHT_3, CoraliaIsle_Lighthouse_Signal_Text_GruntIntro, CoraliaIsle_Lighthouse_Signal_Text_GruntDefeat
	msgbox CoraliaIsle_Lighthouse_Signal_Text_GruntAfter, MSGBOX_AUTOCLOSE
	end

CoraliaIsle_Lighthouse_Signal_EventScript_Gate::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 8, CoraliaIsle_Lighthouse_Signal_EventScript_GateOpen
	playse SE_PIN
	msgbox CoraliaIsle_Lighthouse_Signal_Text_GateClosed, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Signal_EventScript_GateOpen::
	msgbox CoraliaIsle_Lighthouse_Signal_Text_GateOpen, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Signal_EventScript_Shelf::
	msgbox CoraliaIsle_Lighthouse_Signal_Text_Shelf, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Signal_EventScript_Crate::
	msgbox CoraliaIsle_Lighthouse_Signal_Text_Crate, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Signal_EventScript_Window::
	msgbox CoraliaIsle_Lighthouse_Signal_Text_Window, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Signal_Text_Console:
	tm_de 408
	.string "“SIGNAL LAMPS. Out at sea, somebody\n"
	.string "is asking a question. Watch, and\l"
	.string "answer in the same order!”\p"
	.string "Start?$"

CoraliaIsle_Lighthouse_Signal_Text_Longer:
	tm_de 415
	.string "Correct! The ship asks a longer\n"
	.string "question.$"

CoraliaIsle_Lighthouse_Signal_Text_WrongLamp:
	tm_de 419
	.string "The ship honks twice. That means:\n"
	.string "“I beg your pardon?”\p"
	.string "Start again at the console.$"

CoraliaIsle_Lighthouse_Signal_Text_ShipAnswers:
	tm_de 417
	.string "A long, deep tone comes from the\n"
	.string "sea: “Thank you, lighthouse!”\p"
	.string "The lock on the stairs has been\n"
	.string "listening, too.$"

CoraliaIsle_Lighthouse_Signal_Text_Answered:
	tm_de 407
	.string "All ships have received their\n"
	.string "answer.$"

CoraliaIsle_Lighthouse_Signal_Text_GateClosed:
	tm_de 410
	.string "A gate with four little lamps: red,\n"
	.string "blue, green, yellow. They're\l"
	.string "waiting for a signal.$"

CoraliaIsle_Lighthouse_Signal_Text_GateOpen:
	tm_de 411
	.string "The way up is open!$"

CoraliaIsle_Lighthouse_Signal_Text_Shelf:
	tm_de 416
	.string "“The Language of Lamps”, “Who Is\n"
	.string "Honking There?”, “1000 Ships and\l"
	.string "Their Captains”…$"

CoraliaIsle_Lighthouse_Signal_Text_Crate:
	tm_de 409
	.string "Spare bulbs in red, blue, green and\n"
	.string "yellow. The purple ones are\l"
	.string "missing.$"

CoraliaIsle_Lighthouse_Signal_Text_Window:
	tm_de 418
	.string "Far out, a ship is waiting. It has\n"
	.string "slowed down, because it can't tell\l"
	.string "day from night any more.$"

CoraliaIsle_Lighthouse_Signal_Text_GruntIntro:
	tm_de 414
	.string "Stop! SOLARA and HELIO are on the\n"
	.string "roof, and they must not be\l"
	.string "disturbed while they're making\l"
	.string "eternity!\p"
	.string "I'm the last lamp before the\n"
	.string "stairs. And I never go out!$"

CoraliaIsle_Lighthouse_Signal_Text_GruntDefeat:
	tm_de 413
	.string "Flicker… flicker… pop.$"

CoraliaIsle_Lighthouse_Signal_Text_GruntAfter:
	tm_de 412
	.string "I haven't slept for three days,\n"
	.string "because it's always so bright. Tell\l"
	.string "nobody, but… I miss the night a\l"
	.string "little.$"
