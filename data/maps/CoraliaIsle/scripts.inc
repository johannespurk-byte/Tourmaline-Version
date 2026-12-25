CoraliaIsle_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_OnTransition
	.byte 0

CoraliaIsle_OnTransition:
	setflag FLAG_VISITED_CORALIA_ISLE
	end

CoraliaIsle_EventScript_Sailor::
	lock
	faceplayer
	call_if_lt VAR_CORALIA_STATE, 3, CoraliaIsle_EventScript_AskFirstTrip
	call_if_ge VAR_CORALIA_STATE, 3, CoraliaIsle_EventScript_AskTrip
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_EventScript_StayHere
	msgbox CoraliaIsle_Text_AllAboard, MSGBOX_DEFAULT
	closemessage
	call_if_lt VAR_CORALIA_STATE, 3, CoraliaIsle_EventScript_LeaveHome
	call CoraliaIsle_EventScript_ShipSounds
	warp MAP_LITTLEROOT_TOWN, 9, 11
	waitstate
	release
	end

CoraliaIsle_EventScript_AskFirstTrip::
	msgbox CoraliaIsle_Text_FirstTrip, MSGBOX_YESNO
	return

CoraliaIsle_EventScript_AskTrip::
	msgbox CoraliaIsle_Text_Trip, MSGBOX_YESNO
	return

CoraliaIsle_EventScript_StayHere::
	msgbox CoraliaIsle_Text_StayHere, MSGBOX_DEFAULT
	release
	end

@ the waves carry the boat away; used by the sailor in LITTLEROOT, too
CoraliaIsle_EventScript_ShipSounds::
	playse SE_SHIP
	fadescreen FADE_TO_BLACK
	delay 60
	return

@ what the moving truck did before: the new house in LITTLEROOT is ready to live in
CoraliaIsle_EventScript_LeaveHome::
	setvar VAR_CORALIA_STATE, 3
	setflag FLAG_HIDE_CORALIA_ISLE_PARENTS
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MOM_OUTSIDE
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_1
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_2
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_FAT_MAN
	setvar VAR_LITTLEROOT_INTRO_STATE, 7
	setflag FLAG_SYS_TV_HOME
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, CoraliaIsle_EventScript_LeaveHomeFemale
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_SIBLING
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_POKE_BALL
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 1
	return

CoraliaIsle_EventScript_LeaveHomeFemale::
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_MAYS_HOUSE_2F
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_SIBLING
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_2F_POKE_BALL
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 1
	return

CoraliaIsle_EventScript_Girl::
	msgbox CoraliaIsle_Text_Girl, MSGBOX_NPC
	end

CoraliaIsle_EventScript_Skitty::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
	msgbox CoraliaIsle_Text_Skitty, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_EventScript_Wingull::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox CoraliaIsle_Text_Wingull, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_EventScript_Tuber::
	msgbox CoraliaIsle_Text_Tuber, MSGBOX_NPC
	end

CoraliaIsle_EventScript_OldMan::
	msgbox CoraliaIsle_Text_OldMan, MSGBOX_NPC
	end

CoraliaIsle_EventScript_Fisherman::
	msgbox CoraliaIsle_Text_Fisherman, MSGBOX_NPC
	end

CoraliaIsle_EventScript_Woman::
	msgbox CoraliaIsle_Text_Woman, MSGBOX_NPC
	end

CoraliaIsle_EventScript_SignVillage::
	msgbox CoraliaIsle_Text_SignVillage, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_SignPier::
	msgbox CoraliaIsle_Text_SignPier, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_SignMeadow::
	msgbox CoraliaIsle_Text_SignMeadow, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_SignLighthouse::
	msgbox CoraliaIsle_Text_SignLighthouse, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_LighthouseDoor::
	msgbox CoraliaIsle_Text_LighthouseDoor, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_Mailbox::
	msgbox CoraliaIsle_Text_Mailbox, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_Fountain::
	msgbox CoraliaIsle_Text_Fountain, MSGBOX_SIGN
	end

CoraliaIsle_Text_FirstTrip:
	tm_de 395
	.string "Ahoy, {PLAYER}! Your parents told\n"
	.string "me you're going to LITTLEROOT TOWN\l"
	.string "today.\p"
	.string "The sea is calm and my boat is\n"
	.string "ready. Shall we set sail?$"

CoraliaIsle_Text_Trip:
	tm_de 408
	.string "Ahoy, {PLAYER}! Shall I take you to\n"
	.string "LITTLEROOT TOWN?$"

CoraliaIsle_Text_AllAboard:
	tm_de 394
	.string "All aboard! Cast off!$"

CoraliaIsle_Text_StayHere:
	tm_de 407
	.string "Enjoy the sun a bit longer. I'm not\n"
	.string "going anywhere.$"

CoraliaIsle_Text_Girl:
	tm_de 398
	.string "SKITTY always chases its own tail!\n"
	.string "It has never caught it, though.$"

CoraliaIsle_Text_Skitty:
	tm_de 406
	.string "SKITTY: Meeow?$"

CoraliaIsle_Text_Wingull:
	tm_de 410
	.string "WINGULL: Pihyoh!$"

CoraliaIsle_Text_Tuber:
	tm_de 409
	.string "I'm building a castle! A KRABBY\n"
	.string "lives in it. It's the king!$"

CoraliaIsle_Text_OldMan:
	tm_de 401
	.string "When I was young, I had a terrible\n"
	.string "dream here. A dark shadow didn't\l"
	.string "let me go…\p"
	.string "Then a light like the moon came\n"
	.string "over the sea and took the fear\l"
	.string "away.\p"
	.string "It was CRESSELIA! It lost this\n"
	.string "feather, and I've kept it ever\l"
	.string "since.$"

CoraliaIsle_Text_Fisherman:
	tm_de 396
	.string "Listen to the waves… Shhh…\p"
	.string "There's no better place for fishing\n"
	.string "in all of ETERNIA!$"

CoraliaIsle_Text_Woman:
	tm_de 411
	.string "Every house here has flowers at its\n"
	.string "windows. The whole village smells\l"
	.string "of them in summer!$"

CoraliaIsle_Text_SignVillage:
	tm_de 405
	.string "CORALIA ISLE\p"
	.string "“Where the waves sing you to\n"
	.string "sleep.”$"

CoraliaIsle_Text_SignPier:
	tm_de 404
	.string "PIER\p"
	.string "Boats to LITTLEROOT TOWN$"

CoraliaIsle_Text_SignMeadow:
	tm_de 403
	.string "Wild POKéMON live in the tall\n"
	.string "grass!\p"
	.string "Please take a POKéMON of your own\n"
	.string "with you.$"

CoraliaIsle_Text_SignLighthouse:
	tm_de 402
	.string "CORALIA LIGHTHOUSE\p"
	.string "It shows every sailor the way home.$"

CoraliaIsle_Text_LighthouseDoor:
	tm_de 399
	.string "It's locked. The lighthouse keeper\n"
	.string "sleeps during the day.$"

CoraliaIsle_Text_Mailbox:
	tm_de 400
	.string "{PLAYER}'s family$"

CoraliaIsle_Text_Fountain:
	tm_de 397
	.string "The water is crystal clear. Coins\n"
	.string "glitter at the bottom.\p"
	.string "People make a wish here.$"
