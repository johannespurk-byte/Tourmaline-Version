CoraliaIsle_Lighthouse_Cellar_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_Lighthouse_Cellar_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CoraliaIsle_Lighthouse_Cellar_OnFrame
	.byte 0

CoraliaIsle_Lighthouse_Cellar_OnTransition:
	setflag FLAG_TEMP_HIDE_OLE
	goto_if_ne VAR_CORALIA_TOWER, 10, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_OLE
	end

CoraliaIsle_Lighthouse_Cellar_OnFrame:
	map_script_2 VAR_CORALIA_TOWER, 10, CoraliaIsle_Lighthouse_Cellar_EventScript_OleIsFree
	.2byte 0

CoraliaIsle_Lighthouse_Cellar_EventScript_OleIsFree::
	lockall
	delay 20
	applymovement LOCALID_CELLAR_LINNEA, CoraliaIsle_Lighthouse_Cellar_Movement_M0
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Cellar_Movement_M1
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_LinneaFound, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CELLAR_OLE, CoraliaIsle_Lighthouse_Cellar_Movement_M2
	waitmovement 0
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_OleThanks, MSGBOX_DEFAULT
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_OleTells, MSGBOX_DEFAULT
	applymovement LOCALID_CELLAR_LINNEA, Common_Movement_ExclamationMark
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_LinneaChart, MSGBOX_DEFAULT
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_OleStone, MSGBOX_DEFAULT
	call CoraliaIsle_Lighthouse_Cellar_EventScript_OleLens
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_LinneaRuns, MSGBOX_DEFAULT
	closemessage
	setvar VAR_CORALIA_TOWER, 11
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject LOCALID_CELLAR_LINNEA
	removeobject LOCALID_CELLAR_OLE
	setflag FLAG_TEMP_HIDE_OLE
	delay 30
	fadescreen FADE_FROM_BLACK
	releaseall
	end

CoraliaIsle_Lighthouse_Cellar_EventScript_OleLens::
	goto_if_set FLAG_RECEIVED_OLE_LENS, Common_EventScript_NopReturn
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_OleGives, MSGBOX_DEFAULT
	giveitem ITEM_WIDE_LENS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_OLE_LENS
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_OleLens, MSGBOX_DEFAULT
	return

CoraliaIsle_Lighthouse_Cellar_EventScript_Basin::
	lockall
	playmoncry SPECIES_CHINCHOU, CRY_MODE_NORMAL
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_Basin, MSGBOX_DEFAULT
	waitmoncry
	releaseall
	end

CoraliaIsle_Lighthouse_Cellar_EventScript_Crate::
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_Crate, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Cellar_Movement_M0:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lighthouse_Cellar_Movement_M1:
	walk_down
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lighthouse_Cellar_Movement_M2:
	walk_right
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lighthouse_Cellar_Text_LinneaFound:
	tm_de 308
	.string "{PLAYER}! I've found him! He's\n"
	.string "fine. A little dusty, but fine!$"

CoraliaIsle_Lighthouse_Cellar_Text_OleThanks:
	tm_de 314
	.string "So you're the one who made my light\n"
	.string "gentle again! I felt it, even down\l"
	.string "here.\p"
	.string "Thirty years I've been looking\n"
	.string "after it, and never has a guest\l"
	.string "locked me in my own cellar. Thank\l"
	.string "you, {PLAYER}!$"

CoraliaIsle_Lighthouse_Cellar_Text_OleTells:
	tm_de 313
	.string "They were so polite! They even\n"
	.string "brought cake. TEAM LICHT, they\l"
	.string "said, wants to drive the darkness\l"
	.string "out of the world.\p"
	.string "But a lighthouse needs the night, I\n"
	.string "told them. Without the dark, nobody\l"
	.string "would look for a light.\p"
	.string "They didn't like that. And then\n"
	.string "they asked about the old sea chart.$"

CoraliaIsle_Lighthouse_Cellar_Text_LinneaChart:
	tm_de 307
	.string "The sea chart? But it's hanging in\n"
	.string "PROF. CEDAR's LAB!$"

CoraliaIsle_Lighthouse_Cellar_Text_OleStone:
	tm_de 312
	.string "It shows the way across the sea to\n"
	.string "ETERNIA, and eighteen signs nobody\l"
	.string "can read any more. If they want\l"
	.string "that, my lamp was only the\l"
	.string "beginning.\p"
	.string "Oh, and have a look around down\n"
	.string "here. For years, something has been\l"
	.string "sparkling behind the crates that I\l"
	.string "could never make use of. A STARMIE\l"
	.string "would love it. Take it!$"

CoraliaIsle_Lighthouse_Cellar_Text_OleGives:
	tm_de 310
	.string "And this is for you. I ground it\n"
	.string "myself, from the glass of the very\l"
	.string "first lamp.$"

CoraliaIsle_Lighthouse_Cellar_Text_OleLens:
	tm_de 311
	.string "If a POKéMON looks through it, its\n"
	.string "moves hit their target more often.$"

CoraliaIsle_Lighthouse_Cellar_Text_LinneaRuns:
	tm_de 309
	.string "I'll take OLE upstairs and then run\n"
	.string "to the PROF! Come after me,\l"
	.string "{PLAYER}!$"

CoraliaIsle_Lighthouse_Cellar_Text_Basin:
	tm_de 305
	.string "Two little lights are glowing deep\n"
	.string "down in the water.\p"
	.string "CHINCHOU: Chinchooou!$"

CoraliaIsle_Lighthouse_Cellar_Text_Crate:
	tm_de 306
	.string "“POTATOES. NOT FOR VOLBEAT!”\p"
	.string "Somebody has nibbled at the corner\n"
	.string "anyway.$"
