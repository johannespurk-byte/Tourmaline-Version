CoraliaIsle_NightBeach_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_NightBeach_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CoraliaIsle_NightBeach_OnFrame
	.byte 0

@ It is always night on this map: see Tourmaline_IsAlwaysNight in src/tourmaline_island.c
CoraliaIsle_NightBeach_OnTransition:
	setflag FLAG_TEMP_HIDE_ETERNITY
	setflag FLAG_TEMP_HIDE_CALYREX
	call_if_eq VAR_CORALIA_NIGHT, 1, CoraliaIsle_NightBeach_EventScript_OnlyThree
	end

CoraliaIsle_NightBeach_EventScript_OnlyThree::
	setflag FLAG_TEMP_HIDE_PARTY
	setflag FLAG_TEMP_HIDE_FOLLOWER
	return

CoraliaIsle_NightBeach_OnFrame:
	map_script_2 VAR_CORALIA_NIGHT, 1, CoraliaIsle_NightBeach_EventScript_Dream
	map_script_2 VAR_TEMP_1, 0, CoraliaIsle_NightBeach_EventScript_Welcome
	.2byte 0

CoraliaIsle_NightBeach_EventScript_Welcome::
	lockall
	setvar VAR_TEMP_1, 1
	applymovement LOCALID_PLAYER, CoraliaIsle_NightBeach_Movement_M0
	waitmovement 0
	applymovement LOCALID_NIGHT_LINNEA, Common_Movement_ExclamationMark
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_NightBeach_Text_WelcomeLinnea, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_NightBeach_Text_WelcomeCorvin, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_NightBeach_EventScript_Cedar::
	lock
	faceplayer
	setspeaker SP_NAME_CEDAR
	msgbox CoraliaIsle_NightBeach_Text_NightCedar, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_NightBeach_EventScript_Ole::
	lock
	faceplayer
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_NightBeach_Text_NightOle, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_NightBeach_EventScript_Silvan::
	lock
	faceplayer
	setspeaker SP_NAME_SILVAN
	msgbox CoraliaIsle_NightBeach_Text_NightSilvan, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_NightBeach_EventScript_Serica::
	lock
	faceplayer
	setspeaker SP_NAME_SERICA
	msgbox CoraliaIsle_NightBeach_Text_NightSerica, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_NightBeach_EventScript_Mom::
	lock
	faceplayer
	setspeaker SP_NAME_MOM
	msgbox CoraliaIsle_NightBeach_Text_NightMom, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_NightBeach_EventScript_Dad::
	lock
	faceplayer
	setspeaker SP_NAME_DAD
	msgbox CoraliaIsle_NightBeach_Text_NightDad, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_NightBeach_EventScript_Corvin::
	lock
	faceplayer
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_NightBeach_Text_NightCorvin, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_NightBeach_EventScript_Fire::
	msgbox CoraliaIsle_NightBeach_Text_Fire, MSGBOX_SIGN
	end

CoraliaIsle_NightBeach_EventScript_Linnea::
	lock
	faceplayer
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_NightBeach_Text_SitDown, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_NightBeach_EventScript_NotYet
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_NightBeach_Text_GoodNight, MSGBOX_DEFAULT
	closemessage
	setvar VAR_CORALIA_NIGHT, 1
	fadescreen FADE_TO_BLACK
	delay 60
	warpsilent MAP_CORALIA_ISLE_NIGHT_BEACH, 52, 11
	waitstate
	end

CoraliaIsle_NightBeach_EventScript_NotYet::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_NightBeach_Text_NotYet, MSGBOX_DEFAULT
	release
	end

@ ------------------------------ the three at the fire
CoraliaIsle_NightBeach_EventScript_Dream::
	lockall
	applymovement LOCALID_PLAYER, CoraliaIsle_NightBeach_Movement_M1
	waitmovement 0
	delay 40
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_NightBeach_Text_DreamQuiet, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_NightBeach_Text_DreamShadow, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_NIGHT_CORVIN, Common_Movement_ExclamationMark
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_NightBeach_Text_DreamEyes, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_NIGHT_LINNEA, Common_Movement_ExclamationMark
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_NightBeach_Text_DreamYouToo, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_NightBeach_Text_DreamThree, MSGBOX_DEFAULT
	applymovement LOCALID_NIGHT_LINNEA, CoraliaIsle_NightBeach_Movement_M2
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_NightBeach_Text_DreamPlayer, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 4
	delay 30
	playse SE_M_GUST
	delay 30
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_NIGHT_FIRE
	setflag FLAG_TEMP_FIRE_OUT
	delay 20
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_PLAYER, CoraliaIsle_NightBeach_Movement_M3
	applymovement LOCALID_NIGHT_LINNEA, CoraliaIsle_NightBeach_Movement_M4
	applymovement LOCALID_NIGHT_CORVIN, CoraliaIsle_NightBeach_Movement_M5
	waitmovement 0
	msgbox CoraliaIsle_NightBeach_Text_FireOut, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_TM_NIGHTMARE, FALSE
	playmoncry SPECIES_ETERNATUS, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	waitmoncry
	applymovement LOCALID_NIGHT_LINNEA, CoraliaIsle_NightBeach_Movement_M6
	applymovement LOCALID_NIGHT_CORVIN, CoraliaIsle_NightBeach_Movement_M7
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_NightBeach_Text_WhatWasThat, MSGBOX_DEFAULT
	closemessage
	playse SE_M_NIGHTMARE
	fadescreen FADE_TO_BLACK
	clearflag FLAG_TEMP_HIDE_ETERNITY
	addobject LOCALID_NIGHT_NYX
	addobject LOCALID_NIGHT_GRUNT_1
	addobject LOCALID_NIGHT_GRUNT_2
	delay 30
	fadescreen FADE_FROM_BLACK
	playbgm MUS_TM_ENC_ETERNITY, FALSE
	setspeaker SP_NAME_NYX
	msgbox CoraliaIsle_NightBeach_Text_NyxNoLight, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_NightBeach_Movement_M8
	applymovement LOCALID_NIGHT_LINNEA, CoraliaIsle_NightBeach_Movement_M9
	applymovement LOCALID_NIGHT_CORVIN, CoraliaIsle_NightBeach_Movement_M10
	waitmovement 0
	applymovement LOCALID_PLAYER, CoraliaIsle_NightBeach_Movement_M11
	applymovement LOCALID_NIGHT_LINNEA, CoraliaIsle_NightBeach_Movement_M12
	applymovement LOCALID_NIGHT_CORVIN, CoraliaIsle_NightBeach_Movement_M13
	waitmovement 0
	setspeaker SP_NAME_NYX
	msgbox CoraliaIsle_NightBeach_Text_NyxMorning, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_NightBeach_Text_WhoAreYou, MSGBOX_DEFAULT
	setspeaker SP_NAME_NYX
	msgbox CoraliaIsle_NightBeach_Text_NyxEternity, MSGBOX_DEFAULT
	setspeaker SP_NAME_NYX
	msgbox CoraliaIsle_NightBeach_Text_NyxTourmaline, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_NightBeach_Text_NotPlayer, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_NightBeach_Text_TwoAreOurs, MSGBOX_DEFAULT
	setspeaker SP_NAME_NYX
	msgbox CoraliaIsle_NightBeach_Text_NyxBegins, MSGBOX_DEFAULT
	closemessage
	trainerbattle_earlyrival TRAINER_ISLE_NYX, RIVAL_BATTLE_HEAL_AFTER, CoraliaIsle_NightBeach_Text_NyxDefeat, CoraliaIsle_NightBeach_Text_NyxVictory
	lockall
	goto_if_eq VAR_RESULT, FALSE, CoraliaIsle_NightBeach_EventScript_NyxLost
	setspeaker SP_NAME_NYX
	msgbox CoraliaIsle_NightBeach_Text_NyxWon, MSGBOX_DEFAULT
	goto CoraliaIsle_NightBeach_EventScript_HeComes

CoraliaIsle_NightBeach_EventScript_NyxLost::
	setspeaker SP_NAME_NYX
	msgbox CoraliaIsle_NightBeach_Text_NyxBeaten, MSGBOX_DEFAULT
CoraliaIsle_NightBeach_EventScript_HeComes::
	closemessage
	playbgm MUS_TM_NIGHTMARE, FALSE
	playmoncry SPECIES_ETERNATUS, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	waitmoncry
	msgbox CoraliaIsle_NightBeach_Text_SeaIsBlack, MSGBOX_DEFAULT
	setspeaker SP_NAME_ETERNATUS
	msgbox CoraliaIsle_NightBeach_Text_HeSpeaks, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 4
	delay 30
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_NIGHT_NYX
	removeobject LOCALID_NIGHT_GRUNT_1
	removeobject LOCALID_NIGHT_GRUNT_2
	setflag FLAG_TEMP_HIDE_ETERNITY
	clearflag FLAG_TEMP_HIDE_CALYREX
	addobject LOCALID_NIGHT_CALYREX
	addobject LOCALID_NIGHT_FIRE
	clearflag FLAG_TEMP_FIRE_OUT
	turnobject LOCALID_PLAYER, DIR_NORTH
	turnobject LOCALID_NIGHT_LINNEA, DIR_EAST
	turnobject LOCALID_NIGHT_CORVIN, DIR_WEST
	delay 60
	playbgm MUS_TM_BLOSSOM_WOODS, FALSE
	fadescreen FADE_FROM_WHITE
	playmoncry SPECIES_CALYREX_ICE, CRY_MODE_NORMAL
	msgbox CoraliaIsle_NightBeach_Text_Flowers, MSGBOX_DEFAULT
	waitmoncry
	setspeaker SP_NAME_CALYREX
	msgbox CoraliaIsle_NightBeach_Text_KingFear, MSGBOX_DEFAULT
	setspeaker SP_NAME_CALYREX
	msgbox CoraliaIsle_NightBeach_Text_KingColours, MSGBOX_DEFAULT
	setspeaker SP_NAME_CALYREX
	msgbox CoraliaIsle_NightBeach_Text_KingTotems, MSGBOX_DEFAULT
	setspeaker SP_NAME_CALYREX
	msgbox CoraliaIsle_NightBeach_Text_KingGyms, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_NightBeach_Text_EighteenTimesTwo, MSGBOX_DEFAULT
	setspeaker SP_NAME_CALYREX
	msgbox CoraliaIsle_NightBeach_Text_KingHalves, MSGBOX_DEFAULT
	setspeaker SP_NAME_CALYREX
	msgbox CoraliaIsle_NightBeach_Text_KingFarewell, MSGBOX_DEFAULT
	closemessage
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_NIGHT_CALYREX
	setflag FLAG_TEMP_HIDE_CALYREX
	delay 40
	fadescreen FADE_FROM_WHITE
	call_if_unset FLAG_RECEIVED_NIGHT_GIFT, CoraliaIsle_NightBeach_EventScript_Pollen
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_NightBeach_Text_PromiseLinnea, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_NightBeach_Text_PromiseCorvin, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_NIGHT_LINNEA, CoraliaIsle_NightBeach_Movement_M14
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_NightBeach_Text_PromiseThree, MSGBOX_DEFAULT
	closemessage
	setvar VAR_CORALIA_NIGHT, 2
	fadescreen FADE_TO_BLACK
	delay 60
	warpsilent MAP_CORALIA_ISLE_HOME_ROOM, 1, 3
	waitstate
	end

CoraliaIsle_NightBeach_EventScript_Pollen::
	msgbox CoraliaIsle_NightBeach_Text_Pollen, MSGBOX_DEFAULT
	giveitem ITEM_BRIGHT_POWDER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_NIGHT_GIFT
	return

CoraliaIsle_NightBeach_Movement_M0:
	walk_right
	walk_right
	step_end

CoraliaIsle_NightBeach_Movement_M1:
	walk_in_place_faster_up
	step_end

CoraliaIsle_NightBeach_Movement_M2:
	walk_in_place_faster_right
	step_end

CoraliaIsle_NightBeach_Movement_M3:
	emote_exclamation_mark
	step_end

CoraliaIsle_NightBeach_Movement_M4:
	emote_exclamation_mark
	step_end

CoraliaIsle_NightBeach_Movement_M5:
	emote_exclamation_mark
	step_end

CoraliaIsle_NightBeach_Movement_M6:
	walk_in_place_faster_left
	delay_16
	walk_in_place_faster_right
	step_end

CoraliaIsle_NightBeach_Movement_M7:
	walk_in_place_faster_right
	delay_16
	walk_in_place_faster_left
	step_end

CoraliaIsle_NightBeach_Movement_M8:
	emote_exclamation_mark
	step_end

CoraliaIsle_NightBeach_Movement_M9:
	emote_exclamation_mark
	step_end

CoraliaIsle_NightBeach_Movement_M10:
	emote_exclamation_mark
	step_end

CoraliaIsle_NightBeach_Movement_M11:
	walk_in_place_faster_down
	step_end

CoraliaIsle_NightBeach_Movement_M12:
	walk_in_place_faster_down
	step_end

CoraliaIsle_NightBeach_Movement_M13:
	walk_in_place_faster_down
	step_end

CoraliaIsle_NightBeach_Movement_M14:
	emote_heart
	step_end

CoraliaIsle_NightBeach_Text_WelcomeLinnea:
	tm_de 475
	.string "There you are! The whole isle is\n"
	.string "here! Well, all those who aren't\l"
	.string "asleep yet.\p"
	.string "Go and say hello to everybody. And\n"
	.string "then come back to me, okay?$"

CoraliaIsle_NightBeach_Text_WelcomeCorvin:
	tm_de 474
	.string "The fire burns for four hours and\n"
	.string "ten minutes. I calculated it.$"

CoraliaIsle_NightBeach_Text_NightCorvin:
	tm_de 450
	.string "You can see seventeen lights over\n"
	.string "there, on the horizon. If you know\l"
	.string "where to look.\p"
	.string "I know where to look.$"

CoraliaIsle_NightBeach_Text_NightCedar:
	tm_de 449
	.string "Ho, ho! I've studied the chart\n"
	.string "again. Eighteen signs, eighteen\l"
	.string "types!\p"
	.string "ETERNIA has a GYM for each of them,\n"
	.string "and a great TOTEM TRIAL as well.\l"
	.string "Our little isle has only one of\l"
	.string "each. You've already passed both of\l"
	.string "them!$"

CoraliaIsle_NightBeach_Text_NightOle:
	tm_de 453
	.string "Look over there: my light! It turns\n"
	.string "gently, just as it should. The only\l"
	.string "one far and wide.\p"
	.string "Out there, there's nothing but\n"
	.string "water for days. That's exactly why\l"
	.string "it has to burn.$"

CoraliaIsle_NightBeach_Text_NightSilvan:
	tm_de 455
	.string "The egg LILLIGANT gave you… At\n"
	.string "night, it glowed green. I didn't\l"
	.string "tell anybody.\p"
	.string "The forest whispers that seventeen\n"
	.string "other TOTEMS carry such a glow.\l"
	.string "Each one has its own colour.$"

CoraliaIsle_NightBeach_Text_NightSerica:
	tm_de 454
	.string "Over there, seventeen GYM LEADERS\n"
	.string "are waiting for you. None of them\l"
	.string "is as patient as I am.\p"
	.string "Tie a thread to every place you\n"
	.string "visit. Then you'll always find your\l"
	.string "way back.$"

CoraliaIsle_NightBeach_Text_NightMom:
	tm_de 452
	.string "Not too close to the fire, my\n"
	.string "darling! And have you eaten?\l"
	.string "There's potato salad. There's an\l"
	.string "awful lot of potato salad.$"

CoraliaIsle_NightBeach_Text_NightDad:
	tm_de 451
	.string "I asked your MOM to marry me at\n"
	.string "this very fire. A KRABBY pinched me\l"
	.string "while I was on my knees. She\l"
	.string "thought I was crying with joy.$"

CoraliaIsle_NightBeach_Text_Fire:
	tm_de 438
	.string "The camp fire crackles. Sparks rise\n"
	.string "up to the stars, and somebody hums\l"
	.string "a song everybody on the isle knows.$"

CoraliaIsle_NightBeach_Text_SitDown:
	tm_de 472
	.string "It's getting late… The three of us\n"
	.string "could stay a bit longer, though.\l"
	.string "Just us and the fire.\p"
	.string "I have to tell you something, too.\n"
	.string "Have you said hello to everybody?$"

CoraliaIsle_NightBeach_Text_NotYet:
	tm_de 457
	.string "Take your time! I'll guard the last\n"
	.string "marshmallow for you.$"

CoraliaIsle_NightBeach_Text_GoodNight:
	tm_de 441
	.string "Good night, everybody! We'll put\n"
	.string "the fire out later. Promise!$"

CoraliaIsle_NightBeach_Text_DreamQuiet:
	tm_de 433
	.string "Now they're all in bed. Only the\n"
	.string "sea is still awake.\p"
	.string "… … …$"

CoraliaIsle_NightBeach_Text_DreamShadow:
	tm_de 434
	.string "I haven't slept well lately. I keep\n"
	.string "having the same dream. I'm falling,\l"
	.string "and something is there. It's so big\l"
	.string "that I can't see where it ends.$"

CoraliaIsle_NightBeach_Text_DreamEyes:
	tm_de 431
	.string "…And it has eyes. Everywhere.$"

CoraliaIsle_NightBeach_Text_DreamYouToo:
	tm_de 436
	.string "CORVIN! You, too?!$"

CoraliaIsle_NightBeach_Text_DreamThree:
	tm_de 435
	.string "Every night, at three o'clock on\n"
	.string "the dot. I made a table of it. I\l"
	.string "didn't tell you because… because\l"
	.string "there's no formula for it.$"

CoraliaIsle_NightBeach_Text_DreamPlayer:
	tm_de 432
	.string "But that's {PLAYER}'s nightmare!\n"
	.string "All three of us have the same\l"
	.string "dream!\p"
	.string "…What time is it now?$"

CoraliaIsle_NightBeach_Text_FireOut:
	tm_de 439
	.string "The fire has gone out. From one\n"
	.string "moment to the next, without the\l"
	.string "slightest breeze.\p"
	.string "Even the lighthouse is dark.$"

CoraliaIsle_NightBeach_Text_WhatWasThat:
	tm_de 476
	.string "That was… that was no WAILORD, was\n"
	.string "it?$"

CoraliaIsle_NightBeach_Text_NyxNoLight:
	tm_de 463
	.string "No light, please. It's finally\n"
	.string "beautiful here.$"

CoraliaIsle_NightBeach_Text_NyxMorning:
	tm_de 462
	.string "TEAM LICHT wants a world without a\n"
	.string "night. How loud. How tiring.\p"
	.string "We want one without a morning.$"

CoraliaIsle_NightBeach_Text_WhoAreYou:
	tm_de 477
	.string "Who are you? And how did you get\n"
	.string "here? There's no boat at the pier.$"

CoraliaIsle_NightBeach_Text_NyxEternity:
	tm_de 461
	.string "We are TEAM ETERNITY. We don't need\n"
	.string "a boat, only a shadow. My name is\l"
	.string "NYX.\p"
	.string "HE sleeps, deep down. And as long\n"
	.string "as HE sleeps, we wander through HIS\l"
	.string "dreams. You've already met HIM, all\l"
	.string "three of you.$"

CoraliaIsle_NightBeach_Text_NyxTourmaline:
	tm_de 464
	.string "When HE wakes up, the night will\n"
	.string "never end. All HE needs for that is\l"
	.string "the TOURMALINE.\p"
	.string "And its light clings to you,\n"
	.string "{PLAYER}. That's why HE called you\l"
	.string "first. Give it to us, and you may\l"
	.string "sleep on in peace.$"

CoraliaIsle_NightBeach_Text_NotPlayer:
	tm_de 456
	.string "You won't get anything from\n"
	.string "{PLAYER}! And you put out our fire!\l"
	.string "Do you know how long I collected\l"
	.string "wood for that?!$"

CoraliaIsle_NightBeach_Text_TwoAreOurs:
	tm_de 473
	.string "LINNEA, you take the left one, I'll\n"
	.string "take the right one. {PLAYER}…\p"
	.string "The one in the middle is yours.$"

CoraliaIsle_NightBeach_Text_NyxBegins:
	tm_de 459
	.string "Brave children. Then close your\n"
	.string "eyes!$"

CoraliaIsle_NightBeach_Text_NyxDefeat:
	tm_de 460
	.string "How bright you are…$"

CoraliaIsle_NightBeach_Text_NyxVictory:
	tm_de 465
	.string "Shhh… Go to sleep.$"

CoraliaIsle_NightBeach_Text_NyxWon:
	tm_de 466
	.string "So little light. Hardly worth the\n"
	.string "trip.\p"
	.string "But HE wants to see you for\n"
	.string "HIMSELF.$"

CoraliaIsle_NightBeach_Text_NyxBeaten:
	tm_de 458
	.string "So it's true. The light doesn't\n"
	.string "just cling to you. It protects you.\p"
	.string "AEON won't like that. But it no\n"
	.string "longer matters. HE has woken up.\l"
	.string "Just for a moment. Just for you.$"

CoraliaIsle_NightBeach_Text_SeaIsBlack:
	tm_de 471
	.string "The sea has turned black as ink. No\n"
	.string "star is reflected in it any more.\p"
	.string "And then, down in the deep, eyes\n"
	.string "open. Hundreds of them.$"

CoraliaIsle_NightBeach_Text_HeSpeaks:
	tm_de 442
	.string "Child of the isle… You've brought\n"
	.string "friends.\p"
	.string "Then I'll take three lights\n"
	.string "tonight!$"

CoraliaIsle_NightBeach_Text_Flowers:
	tm_de 440
	.string "The fire is burning again! And all\n"
	.string "around it, flowers are blooming in\l"
	.string "the middle of the sand.\p"
	.string "CALYREX, the King of Bountiful\n"
	.string "Harvest, stands behind the flames\l"
	.string "on his white steed!$"

CoraliaIsle_NightBeach_Text_KingFear:
	tm_de 445
	.string "Don't be afraid, children of the\n"
	.string "isle. Where three friends share a\l"
	.string "fire, he has no power tonight.$"

CoraliaIsle_NightBeach_Text_KingColours:
	tm_de 443
	.string "Listen well. The TOURMALINE once\n"
	.string "shone in eighteen colours, one for\l"
	.string "each type of POKéMON.\p"
	.string "ETERNATUS wanted to devour them. So\n"
	.string "the stone broke, into a half of\l"
	.string "light and a half of shadow. And its\l"
	.string "colours fled.$"

CoraliaIsle_NightBeach_Text_KingTotems:
	tm_de 448
	.string "Eighteen mighty POKéMON took them\n"
	.string "in. You call them the great TOTEMS.\p"
	.string "The first colour, that of the\n"
	.string "GRASS, has already chosen you,\l"
	.string "{PLAYER}. It slept in an egg.\l"
	.string "Seventeen more are waiting beyond\l"
	.string "the sea.$"

CoraliaIsle_NightBeach_Text_KingGyms:
	tm_de 446
	.string "And so that no weak heart breaks\n"
	.string "under them, eighteen people test\l"
	.string "the strength of all who come.\p"
	.string "You call them GYM LEADERS. Their\n"
	.string "BADGES open the way to the trials.$"

CoraliaIsle_NightBeach_Text_EighteenTimesTwo:
	tm_de 437
	.string "Eighteen GYMS and eighteen trials.\n"
	.string "Two are done.\p"
	.string "…Thirty-four to go. I need a bigger\n"
	.string "notebook.$"

CoraliaIsle_NightBeach_Text_KingHalves:
	tm_de 447
	.string "Those in white are looking for the\n"
	.string "half of light. Those in purple\l"
	.string "serve the shadow. Neither may ever\l"
	.string "hold the whole stone in their\l"
	.string "hands!\p"
	.string "Gather the colours. Find the\n"
	.string "halves. Only in your hands may they\l"
	.string "become one again.$"

CoraliaIsle_NightBeach_Text_KingFarewell:
	tm_de 444
	.string "I'm holding his dream shut for as\n"
	.string "long as I can. But I'm growing\l"
	.string "tired…\p"
	.string "Hurry, {PLAYER}. And never go\n"
	.string "alone.$"

CoraliaIsle_NightBeach_Text_Pollen:
	tm_de 467
	.string "Where the king stood, golden pollen\n"
	.string "glitters in the sand.$"

CoraliaIsle_NightBeach_Text_PromiseLinnea:
	tm_de 469
	.string "Did you… did you see that, too?\n"
	.string "Please say you saw that, too!\p"
	.string "I'm trembling all over. But I'm not\n"
	.string "afraid any more. Isn't that\l"
	.string "strange?$"

CoraliaIsle_NightBeach_Text_PromiseCorvin:
	tm_de 468
	.string "I have no formula for that, either.\p"
	.string "…Good. Then we'll do it without\n"
	.string "one. We won't tell our parents.\l"
	.string "Only the PROF. And nobody goes\l"
	.string "alone. Agreed?$"

CoraliaIsle_NightBeach_Text_PromiseThree:
	tm_de 470
	.string "Agreed! All three of us. No matter\n"
	.string "how dark it gets!\p"
	.string "And now off to bed. Tomorrow, we're\n"
	.string "sailing!$"
