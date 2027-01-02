CoraliaIsle_Lighthouse_Lamp_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_Lighthouse_Lamp_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CoraliaIsle_Lighthouse_Lamp_OnFrame
	.byte 0

CoraliaIsle_Lighthouse_Lamp_OnTransition:
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_ADMINS
	setflag FLAG_TEMP_HIDE_SHARD
	call_if_lt VAR_CORALIA_TOWER, 9, CoraliaIsle_Lighthouse_Lamp_EventScript_TooBright
	call_if_ge VAR_CORALIA_TOWER, 9, CoraliaIsle_Lighthouse_Lamp_EventScript_Day
	call_if_eq VAR_CORALIA_TOWER, 9, CoraliaIsle_Lighthouse_Lamp_EventScript_LinneaIsUp
	end

CoraliaIsle_Lighthouse_Lamp_EventScript_TooBright::
	clearflag FLAG_TEMP_HIDE_ADMINS
	goto_if_not_defeated TRAINER_ISLE_SOLARA, Common_EventScript_NopReturn
	setobjectxyperm LOCALID_LAMP_SOLARA, 8, 10
	setobjectmovementtype LOCALID_LAMP_SOLARA, MOVEMENT_TYPE_FACE_LEFT
	return

CoraliaIsle_Lighthouse_Lamp_EventScript_Day::
	setmaplayoutindex LAYOUT_TM_LIGHT_LAMP_DAY
	goto_if_set FLAG_ITEM_LIGHTHOUSE_DUSK_STONE, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_SHARD
	return

CoraliaIsle_Lighthouse_Lamp_EventScript_LinneaIsUp::
	clearflag FLAG_TEMP_HIDE_LINNEA
	setobjectxyperm LOCALID_LAMP_LINNEA, 5, 9
	return

CoraliaIsle_Lighthouse_Lamp_OnFrame:
	map_script_2 VAR_CORALIA_TOWER, 8, CoraliaIsle_Lighthouse_Lamp_EventScript_Admins
	map_script_2 VAR_CORALIA_TOWER, 9, CoraliaIsle_Lighthouse_Lamp_EventScript_Evening
	.2byte 0

CoraliaIsle_Lighthouse_Lamp_EventScript_Admins::
	lockall
	delay 30
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Lamp_Movement_M0
	waitmovement 0
	goto_if_defeated TRAINER_ISLE_SOLARA, CoraliaIsle_Lighthouse_Lamp_EventScript_HelioAgain
	delay 20
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_TwoInWhite, MSGBOX_DEFAULT
	setspeaker SP_NAME_SOLARA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_SolaraHurry, MSGBOX_DEFAULT
	setspeaker SP_NAME_HELIO
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_HelioAlmost, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAMP_HELIO, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LAMP_HELIO, CoraliaIsle_Lighthouse_Lamp_Movement_M1
	waitmovement 0
	setspeaker SP_NAME_HELIO
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_HelioSees, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAMP_SOLARA, CoraliaIsle_Lighthouse_Lamp_Movement_M2
	waitmovement 0
	setspeaker SP_NAME_SOLARA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_SolaraChild, MSGBOX_DEFAULT
	setspeaker SP_NAME_SOLARA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_SolaraKeeper, MSGBOX_DEFAULT
	setspeaker SP_NAME_SOLARA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_SolaraIntroduces, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_TM_ENC_LICHT, FALSE
	trainerbattle_no_intro TRAINER_ISLE_SOLARA, CoraliaIsle_Lighthouse_Lamp_Text_SolaraDefeat
	lockall
	setspeaker SP_NAME_SOLARA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_SolaraAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAMP_SOLARA, CoraliaIsle_Lighthouse_Lamp_Movement_M3
	waitmovement 0
	goto CoraliaIsle_Lighthouse_Lamp_EventScript_HelioComes
	end

CoraliaIsle_Lighthouse_Lamp_EventScript_HelioAgain::
	setspeaker SP_NAME_SOLARA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_SolaraAgain, MSGBOX_DEFAULT
	closemessage
CoraliaIsle_Lighthouse_Lamp_EventScript_HelioComes::
	applymovement LOCALID_LAMP_HELIO, CoraliaIsle_Lighthouse_Lamp_Movement_M4
	waitmovement 0
	setspeaker SP_NAME_HELIO
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_HelioTurn, MSGBOX_DEFAULT
	closemessage
	playse SE_EXIT
	clearflag FLAG_TEMP_HIDE_LINNEA
	addobject LOCALID_LAMP_LINNEA
	applymovement LOCALID_LAMP_LINNEA, CoraliaIsle_Lighthouse_Lamp_Movement_M5
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Lamp_Movement_M6
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LinneaTea, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LinneaCheers, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Lamp_Movement_M7
	waitmovement 0
	setspeaker SP_NAME_HELIO
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_HelioIntro, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_TM_ENC_LICHT, FALSE
	trainerbattle_no_intro TRAINER_ISLE_HELIO, CoraliaIsle_Lighthouse_Lamp_Text_HelioDefeat
	lockall
	setspeaker SP_NAME_HELIO
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_HelioAfter, MSGBOX_DEFAULT
	closemessage
	playse SE_ICE_BREAK
	applymovement LOCALID_LAMP_HELIO, CoraliaIsle_Lighthouse_Lamp_Movement_M8
	applymovement LOCALID_LAMP_SOLARA, CoraliaIsle_Lighthouse_Lamp_Movement_M9
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Lamp_Movement_M10
	waitmovement 0
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_CrystalCracks, MSGBOX_DEFAULT
	setspeaker SP_NAME_HELIO
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_HelioRun, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAMP_HELIO, CoraliaIsle_Lighthouse_Lamp_Movement_M11
	applymovement LOCALID_LAMP_SOLARA, CoraliaIsle_Lighthouse_Lamp_Movement_M12
	waitmovement 0
	setspeaker SP_NAME_SOLARA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_SolaraLeaves, MSGBOX_DEFAULT
	closemessage
	savebgm MUS_DUMMY
	fadedefaultbgm
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_LAMP_SOLARA
	removeobject LOCALID_LAMP_HELIO
	setvar VAR_CORALIA_TOWER, 9
	delay 60
	warpsilent MAP_CORALIA_ISLE_LIGHTHOUSE_LAMP, 6, 9
	waitstate
	releaseall
	end

@ the light is golden again, the sea is blue
CoraliaIsle_Lighthouse_Lamp_EventScript_Evening::
	lockall
	delay 30
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Lamp_Movement_M13
	waitmovement 0
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LightIsBack, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Lamp_Movement_M14
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LinneaWow, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAMP_LINNEA, CoraliaIsle_Lighthouse_Lamp_Movement_M15
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_LAMP_LINNEA, CoraliaIsle_Lighthouse_Lamp_Movement_M16
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LinneaKey, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAMP_LINNEA, CoraliaIsle_Lighthouse_Lamp_Movement_M17
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_LAMP_LINNEA
	setflag FLAG_TEMP_HIDE_LINNEA
	setvar VAR_CORALIA_TOWER, 10
	releaseall
	end

CoraliaIsle_Lighthouse_Lamp_EventScript_Lamp::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 9, CoraliaIsle_Lighthouse_Lamp_EventScript_LampDay
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LampBright, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Lamp_EventScript_LampDay::
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LampDay, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Lamp_EventScript_View::
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_View, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Lamp_EventScript_Tools::
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_Tools, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Lamp_Movement_M0:
	walk_right
	walk_right
	walk_right
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M1:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M2:
	delay_16
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M3:
	walk_down
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M4:
	walk_left
	walk_left
	walk_left
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M5:
	walk_fast_right
	walk_fast_right
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M6:
	delay_16
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M7:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M8:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M9:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M10:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M11:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M12:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M13:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M14:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M15:
	walk_in_place_faster_down
	delay_16
	emote_question_mark
	delay_16
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M16:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M17:
	walk_fast_left
	walk_fast_left
	step_end

@ what is left of the crystal
CoraliaIsle_Lighthouse_Lamp_EventScript_Shard::
	giveitem ITEM_SUN_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_LIGHTHOUSE_DUSK_STONE
	setflag FLAG_TEMP_HIDE_SHARD
	removeobject VAR_LAST_TALKED
	releaseall
	end

CoraliaIsle_Lighthouse_Lamp_Text_TwoInWhite:
	tm_de 437
	.string "Up here, everything is blindingly\n"
	.string "white. Two people in white coats\l"
	.string "stand at the lamp.$"

CoraliaIsle_Lighthouse_Lamp_Text_SolaraHurry:
	tm_de 432
	.string "How much longer, HELIO? By this\n"
	.string "evening, it has to be so bright\l"
	.string "that the night can't find this isle\l"
	.string "any more.$"

CoraliaIsle_Lighthouse_Lamp_Text_HelioAlmost:
	tm_de 415
	.string "The SUN SHARD is glowing nicely.\n"
	.string "One more turn, and the lamp will\l"
	.string "never go out again. Never ever.$"

CoraliaIsle_Lighthouse_Lamp_Text_HelioSees:
	tm_de 419
	.string "…SOLARA? The gate down there was\n"
	.string "locked, wasn't it?$"

CoraliaIsle_Lighthouse_Lamp_Text_SolaraChild:
	tm_de 430
	.string "A child! With a SILK BADGE. And\n"
	.string "solved all five floors…\p"
	.string "My compliments. The old man told us\n"
	.string "that nobody would manage it without\l"
	.string "him.$"

CoraliaIsle_Lighthouse_Lamp_Text_SolaraKeeper:
	tm_de 434
	.string "He's sitting in the cellar and\n"
	.string "thinking things over. He wanted to\l"
	.string "switch the light off every morning.\l"
	.string "Off! Can you imagine that?\p"
	.string "All the bad things in the world\n"
	.string "come out of the dark. Nightmares.\l"
	.string "Shadows. Farewells. We simply leave\l"
	.string "them no room any more.$"

CoraliaIsle_Lighthouse_Lamp_Text_SolaraIntroduces:
	tm_de 433
	.string "I'm SOLARA of TEAM LICHT, and this\n"
	.string "is HELIO. Nobody has to be afraid\l"
	.string "of us.\p"
	.string "…Except for those who stand in the\n"
	.string "light!$"

CoraliaIsle_Lighthouse_Lamp_Text_SolaraDefeat:
	tm_de 431
	.string "A cloud… in front of my sun?$"

CoraliaIsle_Lighthouse_Lamp_Text_SolaraAfter:
	tm_de 428
	.string "You battle without hate. Then why\n"
	.string "don't you understand us?$"

CoraliaIsle_Lighthouse_Lamp_Text_SolaraAgain:
	tm_de 429
	.string "You again? How stubborn. HELIO,\n"
	.string "it's your turn!$"

CoraliaIsle_Lighthouse_Lamp_Text_HelioTurn:
	tm_de 420
	.string "Step aside, SOLARA. I'll be quick.\n"
	.string "The lamp is getting hot, and I\l"
	.string "don't like leaving it alone.$"

CoraliaIsle_Lighthouse_Lamp_Text_LinneaTea:
	tm_de 426
	.string "{PLAYER}! Phew, those stairs!\n"
	.string "VOLBEAT sends you tea. I spilled\l"
	.string "only half of it!$"

CoraliaIsle_Lighthouse_Lamp_Text_LinneaCheers:
	tm_de 424
	.string "And now show him! OLE and the whole\n"
	.string "isle are counting on you!$"

CoraliaIsle_Lighthouse_Lamp_Text_HelioIntro:
	tm_de 417
	.string "Friends, tea, a sunset… You only\n"
	.string "know the friendly kind of darkness.\p"
	.string "I've seen the other one. That's why\n"
	.string "I'll never let a light go out\l"
	.string "again!$"

CoraliaIsle_Lighthouse_Lamp_Text_HelioDefeat:
	tm_de 416
	.string "The fuse… has blown!$"

CoraliaIsle_Lighthouse_Lamp_Text_HelioAfter:
	tm_de 414
	.string "How can you be so strong and still\n"
	.string "not be afraid of the night?$"

CoraliaIsle_Lighthouse_Lamp_Text_CrystalCracks:
	tm_de 413
	.string "Crack!\p"
	.string "A jagged tear runs through the\n"
	.string "glowing crystal in the lamp!$"

CoraliaIsle_Lighthouse_Lamp_Text_HelioRun:
	tm_de 418
	.string "The SUN SHARD! It's overheating!\n"
	.string "SOLARA, get away from here!$"

CoraliaIsle_Lighthouse_Lamp_Text_SolaraLeaves:
	tm_de 435
	.string "It was only a splinter… The great\n"
	.string "light it broke from is waiting\l"
	.string "beyond the sea. And LUMEN already\l"
	.string "knows how to find it.\p"
	.string "Farewell, {PLAYER}. May it never\n"
	.string "get dark where you are!$"

CoraliaIsle_Lighthouse_Lamp_Text_LightIsBack:
	tm_de 423
	.string "The glare is gone. The sea is blue\n"
	.string "again, and far below, the WINGULL\l"
	.string "settle down on the rocks.\p"
	.string "The lamp shines gently, just as it\n"
	.string "should.$"

CoraliaIsle_Lighthouse_Lamp_Text_LinneaWow:
	tm_de 427
	.string "You did it! {PLAYER}, that was\n"
	.string "unbelievable! They jumped onto a\l"
	.string "TROPIUS and simply flew off!\p"
	.string "And now look at that view. That's\n"
	.string "what I wanted to show you the whole\l"
	.string "time!$"

CoraliaIsle_Lighthouse_Lamp_Text_LinneaKey:
	tm_de 425
	.string "Huh? Something fell out of HELIO's\n"
	.string "pocket… A key with a white sun on\l"
	.string "it!\p"
	.string "The cellar! OLE! I'll run ahead!$"

CoraliaIsle_Lighthouse_Lamp_Text_LampBright:
	tm_de 421
	.string "A glowing crystal is stuck in the\n"
	.string "lamp. It's so bright that you can\l"
	.string "only see it with your eyes closed.$"

CoraliaIsle_Lighthouse_Lamp_Text_LampDay:
	tm_de 422
	.string "The lamp shines warm and golden. It\n"
	.string "shows every sailor the way home.$"

CoraliaIsle_Lighthouse_Lamp_Text_View:
	tm_de 438
	.string "You can see the whole isle from up\n"
	.string "here: the village, the pier, the\l"
	.string "woods…\p"
	.string "And behind it all, the endless sea.$"

CoraliaIsle_Lighthouse_Lamp_Text_Tools:
	tm_de 436
	.string "OLE's tools. A photo is stuck to\n"
	.string "the box: a young man with a tiny\l"
	.string "VOLBEAT on his shoulder.$"
