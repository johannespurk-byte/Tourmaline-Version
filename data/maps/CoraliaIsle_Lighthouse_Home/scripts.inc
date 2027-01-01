CoraliaIsle_Lighthouse_Home_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CoraliaIsle_Lighthouse_Home_OnLoad
	.byte 0

CoraliaIsle_Lighthouse_Home_OnLoad:
	call_if_lt VAR_CORALIA_TOWER, 6, CoraliaIsle_Lighthouse_Home_EventScript_CloseGate
	call_if_ge VAR_CORALIA_TOWER, 6, CoraliaIsle_Lighthouse_Home_EventScript_AllUp
	end

CoraliaIsle_Lighthouse_Home_EventScript_CloseGate::
	setmetatile 4, 2, 0x200, TRUE
	setmetatile 4, 3, 0x202, TRUE
	return

CoraliaIsle_Lighthouse_Home_EventScript_AllUp::
	setmetatile 10, 1, 0x20D, TRUE
	setmetatile 10, 2, 0x20F, TRUE
	setmetatile 11, 1, 0x211, TRUE
	setmetatile 11, 2, 0x213, TRUE
	setmetatile 9, 1, 0x209, TRUE
	setmetatile 9, 2, 0x20B, TRUE
	setmetatile 8, 1, 0x205, TRUE
	setmetatile 8, 2, 0x207, TRUE
	return

CoraliaIsle_Lighthouse_Home_EventScript_AllDown::
	setmetatile 10, 1, 0x20C, TRUE
	setmetatile 10, 2, 0x20E, TRUE
	setmetatile 11, 1, 0x210, TRUE
	setmetatile 11, 2, 0x212, TRUE
	setmetatile 9, 1, 0x208, TRUE
	setmetatile 9, 2, 0x20A, TRUE
	setmetatile 8, 1, 0x204, TRUE
	setmetatile 8, 2, 0x206, TRUE
	setvar VAR_TEMP_1, 0
	special DrawWholeMapView
	return

CoraliaIsle_Lighthouse_Home_EventScript_FlagBlue::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 6, CoraliaIsle_Lighthouse_Home_EventScript_FlagsDone
	goto_if_gt VAR_TEMP_1, 0, CoraliaIsle_Lighthouse_Home_EventScript_FlagIsUp
	msgbox CoraliaIsle_Lighthouse_Home_Text_FlagBlue, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lighthouse_Home_EventScript_Leave
	closemessage
	playse SE_M_VITAL_THROW
	setmetatile 10, 1, 0x20D, TRUE
	setmetatile 10, 2, 0x20F, TRUE
	special DrawWholeMapView
	delay 20
	goto_if_ne VAR_TEMP_1, 0, CoraliaIsle_Lighthouse_Home_EventScript_WrongFlag
	addvar VAR_TEMP_1, 1
	goto_if_eq VAR_TEMP_1, 4, CoraliaIsle_Lighthouse_Home_EventScript_FlagsSolved
	playse SE_SUCCESS
	releaseall
	end

CoraliaIsle_Lighthouse_Home_EventScript_FlagGold::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 6, CoraliaIsle_Lighthouse_Home_EventScript_FlagsDone
	goto_if_gt VAR_TEMP_1, 1, CoraliaIsle_Lighthouse_Home_EventScript_FlagIsUp
	msgbox CoraliaIsle_Lighthouse_Home_Text_FlagGold, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lighthouse_Home_EventScript_Leave
	closemessage
	playse SE_M_VITAL_THROW
	setmetatile 11, 1, 0x211, TRUE
	setmetatile 11, 2, 0x213, TRUE
	special DrawWholeMapView
	delay 20
	goto_if_ne VAR_TEMP_1, 1, CoraliaIsle_Lighthouse_Home_EventScript_WrongFlag
	addvar VAR_TEMP_1, 1
	goto_if_eq VAR_TEMP_1, 4, CoraliaIsle_Lighthouse_Home_EventScript_FlagsSolved
	playse SE_SUCCESS
	releaseall
	end

CoraliaIsle_Lighthouse_Home_EventScript_FlagRed::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 6, CoraliaIsle_Lighthouse_Home_EventScript_FlagsDone
	goto_if_gt VAR_TEMP_1, 2, CoraliaIsle_Lighthouse_Home_EventScript_FlagIsUp
	msgbox CoraliaIsle_Lighthouse_Home_Text_FlagRed, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lighthouse_Home_EventScript_Leave
	closemessage
	playse SE_M_VITAL_THROW
	setmetatile 9, 1, 0x209, TRUE
	setmetatile 9, 2, 0x20B, TRUE
	special DrawWholeMapView
	delay 20
	goto_if_ne VAR_TEMP_1, 2, CoraliaIsle_Lighthouse_Home_EventScript_WrongFlag
	addvar VAR_TEMP_1, 1
	goto_if_eq VAR_TEMP_1, 4, CoraliaIsle_Lighthouse_Home_EventScript_FlagsSolved
	playse SE_SUCCESS
	releaseall
	end

CoraliaIsle_Lighthouse_Home_EventScript_FlagWhite::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 6, CoraliaIsle_Lighthouse_Home_EventScript_FlagsDone
	goto_if_gt VAR_TEMP_1, 3, CoraliaIsle_Lighthouse_Home_EventScript_FlagIsUp
	msgbox CoraliaIsle_Lighthouse_Home_Text_FlagWhite, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lighthouse_Home_EventScript_Leave
	closemessage
	playse SE_M_VITAL_THROW
	setmetatile 8, 1, 0x205, TRUE
	setmetatile 8, 2, 0x207, TRUE
	special DrawWholeMapView
	delay 20
	goto_if_ne VAR_TEMP_1, 3, CoraliaIsle_Lighthouse_Home_EventScript_WrongFlag
	addvar VAR_TEMP_1, 1
	goto_if_eq VAR_TEMP_1, 4, CoraliaIsle_Lighthouse_Home_EventScript_FlagsSolved
	playse SE_SUCCESS
	releaseall
	end

CoraliaIsle_Lighthouse_Home_EventScript_Leave::
	releaseall
	end

CoraliaIsle_Lighthouse_Home_EventScript_WrongFlag::
	playse SE_FAILURE
	call CoraliaIsle_Lighthouse_Home_EventScript_AllDown
	msgbox CoraliaIsle_Lighthouse_Home_Text_WrongFlag, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Home_EventScript_FlagIsUp::
	msgbox CoraliaIsle_Lighthouse_Home_Text_FlagIsUp, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Home_EventScript_FlagsDone::
	msgbox CoraliaIsle_Lighthouse_Home_Text_FlagsDone, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Home_EventScript_FlagsSolved::
	playse SE_UNLOCK
	delay 30
	setmetatile 4, 2, 0x201, FALSE
	setmetatile 4, 3, 0x203, FALSE
	special DrawWholeMapView
	setvar VAR_CORALIA_TOWER, 6
	msgbox CoraliaIsle_Lighthouse_Home_Text_FlagsSolved, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Home_EventScript_Grunt::
	trainerbattle_single TRAINER_ISLE_LICHT_2, CoraliaIsle_Lighthouse_Home_Text_GruntIntro, CoraliaIsle_Lighthouse_Home_Text_GruntDefeat
	msgbox CoraliaIsle_Lighthouse_Home_Text_GruntAfter, MSGBOX_AUTOCLOSE
	end

CoraliaIsle_Lighthouse_Home_EventScript_Gate::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 6, CoraliaIsle_Lighthouse_Home_EventScript_GateOpen
	playse SE_PIN
	msgbox CoraliaIsle_Lighthouse_Home_Text_GateClosed, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Home_EventScript_GateOpen::
	msgbox CoraliaIsle_Lighthouse_Home_Text_GateOpen, MSGBOX_DEFAULT
	releaseall
	end

@ the hat from the story at the camp fire
CoraliaIsle_Lighthouse_Home_EventScript_Hat::
	lockall
	goto_if_set FLAG_LIGHTHOUSE_GASTLY, CoraliaIsle_Lighthouse_Home_EventScript_HatEmpty
	msgbox CoraliaIsle_Lighthouse_Home_Text_Hat, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playmoncry SPECIES_GASTLY, CRY_MODE_ENCOUNTER
	msgbox CoraliaIsle_Lighthouse_Home_Text_HatMoves, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_GASTLY, 16, ITEM_SPELL_TAG
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	call_if_eq VAR_RESULT, B_OUTCOME_WON, CoraliaIsle_Lighthouse_Home_EventScript_GastlyGone
	call_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, CoraliaIsle_Lighthouse_Home_EventScript_GastlyGone
	releaseall
	end

CoraliaIsle_Lighthouse_Home_EventScript_GastlyGone::
	setflag FLAG_LIGHTHOUSE_GASTLY
	return

CoraliaIsle_Lighthouse_Home_EventScript_HatEmpty::
	msgbox CoraliaIsle_Lighthouse_Home_Text_HatEmpty, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Home_EventScript_Bed::
	lockall
	msgbox CoraliaIsle_Lighthouse_Home_Text_Bed, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lighthouse_Home_EventScript_NoRest
	closemessage
	fadescreen FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	fadescreen FADE_FROM_BLACK
	msgbox CoraliaIsle_Lighthouse_Home_Text_Rested, MSGBOX_DEFAULT
CoraliaIsle_Lighthouse_Home_EventScript_NoRest::
	releaseall
	end

CoraliaIsle_Lighthouse_Home_EventScript_LogBook::
	msgbox CoraliaIsle_Lighthouse_Home_Text_LogBook, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Home_EventScript_Shelf::
	msgbox CoraliaIsle_Lighthouse_Home_Text_Shelf, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Home_EventScript_Kitchen::
	msgbox CoraliaIsle_Lighthouse_Home_Text_Kitchen, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Home_Text_Hat:
	tm_de 396
	.string "An old top hat hangs on a hook. A\n"
	.string "little card is stuck to it: “Found\l"
	.string "on the beach. Whose is it?”\p"
	.string "…Did it just move?$"

CoraliaIsle_Lighthouse_Home_Text_HatMoves:
	tm_de 398
	.string "GASTLY: Gaaastly!\p"
	.string "It's finally found its hat, and\n"
	.string "it's not going to share it!$"

CoraliaIsle_Lighthouse_Home_Text_HatEmpty:
	tm_de 397
	.string "The hat hangs on its hook. Without\n"
	.string "its ghost, it looks a little\l"
	.string "lonely.$"

CoraliaIsle_Lighthouse_Home_Text_Bed:
	tm_de 383
	.string "OLE's bed is freshly made. He\n"
	.string "surely won't mind.\p"
	.string "Rest for a while?$"

CoraliaIsle_Lighthouse_Home_Text_Rested:
	tm_de 401
	.string "You and your POKéMON have had a\n"
	.string "good rest!$"

CoraliaIsle_Lighthouse_Home_Text_LogBook:
	tm_de 400
	.string "“LOG BOOK OF THE LIGHTHOUSE”\p"
	.string "“Every evening, I hoist my four\n"
	.string "flags. The bolt of the stairs hangs\l"
	.string "on their cords, so that nobody\l"
	.string "sneaks up.”\p"
	.string "“First the colour of the sea. Then\n"
	.string "that of the sun when it dives into\l"
	.string "it. Then that of the sky as it\l"
	.string "glows like a FLAREON.”\p"
	.string "“And at the very end the foam, for\n"
	.string "it stays the whole night.”$"

CoraliaIsle_Lighthouse_Home_Text_FlagBlue:
	tm_de 384
	.string "A cord with a rolled-up BLUE flag.\n"
	.string "Hoist it?$"

CoraliaIsle_Lighthouse_Home_Text_FlagGold:
	tm_de 385
	.string "A cord with a rolled-up YELLOW\n"
	.string "flag. Hoist it?$"

CoraliaIsle_Lighthouse_Home_Text_FlagRed:
	tm_de 387
	.string "A cord with a rolled-up RED flag.\n"
	.string "Hoist it?$"

CoraliaIsle_Lighthouse_Home_Text_FlagWhite:
	tm_de 388
	.string "A cord with a rolled-up WHITE flag.\n"
	.string "Hoist it?$"

CoraliaIsle_Lighthouse_Home_Text_WrongFlag:
	tm_de 403
	.string "Something clacks behind the wall,\n"
	.string "and all the flags come down again.\p"
	.string "That was the wrong order.$"

CoraliaIsle_Lighthouse_Home_Text_FlagIsUp:
	tm_de 386
	.string "This flag is already up.$"

CoraliaIsle_Lighthouse_Home_Text_FlagsDone:
	tm_de 389
	.string "All four flags are up. They flutter\n"
	.string "a little in the draught.$"

CoraliaIsle_Lighthouse_Home_Text_FlagsSolved:
	tm_de 390
	.string "Blue, yellow, red, white. The cords\n"
	.string "tighten, and the bolt slides back!\p"
	.string "The way up is open!$"

CoraliaIsle_Lighthouse_Home_Text_GateClosed:
	tm_de 391
	.string "A gate with a heavy bolt. Four thin\n"
	.string "cords run from it to the wall.$"

CoraliaIsle_Lighthouse_Home_Text_GateOpen:
	tm_de 392
	.string "The way up is open!$"

CoraliaIsle_Lighthouse_Home_Text_Shelf:
	tm_de 402
	.string "“1000 Knots for Beginners”, “The\n"
	.string "Sea and I”, “The Loneliest Light in\l"
	.string "the World”…\p"
	.string "Half of the books lie on the floor.\n"
	.string "Somebody has been searching here.$"

CoraliaIsle_Lighthouse_Home_Text_Kitchen:
	tm_de 399
	.string "One plate, one cup… and a tiny bowl\n"
	.string "that says “VOLBEAT”.$"

CoraliaIsle_Lighthouse_Home_Text_GruntIntro:
	tm_de 395
	.string "Flags! Four of them! Hoisted in the\n"
	.string "right order, and the old man is\l"
	.string "keeping it a secret!\p"
	.string "You won't find it out either. I've\n"
	.string "been standing here for three hours,\l"
	.string "and I'm the clever one!$"

CoraliaIsle_Lighthouse_Home_Text_GruntDefeat:
	tm_de 394
	.string "Then I'm the second cleverest…$"

CoraliaIsle_Lighthouse_Home_Text_GruntAfter:
	tm_de 393
	.string "The others climbed up outside, with\n"
	.string "a rope. I'm afraid of heights.\p"
	.string "A log book? Which log book?$"
