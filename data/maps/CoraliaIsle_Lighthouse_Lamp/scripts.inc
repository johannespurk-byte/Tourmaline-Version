CoraliaIsle_Lighthouse_Lamp_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_Lighthouse_Lamp_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CoraliaIsle_Lighthouse_Lamp_OnFrame
	.byte 0

CoraliaIsle_Lighthouse_Lamp_OnTransition:
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_NYX
	setflag FLAG_TEMP_HIDE_OLE
	setflag FLAG_TEMP_HIDE_SHARD
	call_if_lt VAR_CORALIA_LIGHT, 5, CoraliaIsle_Lighthouse_Lamp_EventScript_Night
	call_if_ge VAR_CORALIA_LIGHT, 5, CoraliaIsle_Lighthouse_Lamp_EventScript_Day
	call_if_eq VAR_CORALIA_LIGHT, 6, CoraliaIsle_Lighthouse_Lamp_EventScript_LinneaIsUp
	call_if_ge VAR_CORALIA_LIGHT, 7, CoraliaIsle_Lighthouse_Lamp_EventScript_LinneaIsBack
	end

CoraliaIsle_Lighthouse_Lamp_EventScript_Night::
	clearflag FLAG_TEMP_HIDE_NYX
	return

CoraliaIsle_Lighthouse_Lamp_EventScript_Day::
	setmaplayoutindex LAYOUT_TM_LIGHT_LAMP_DAY
	goto_if_set FLAG_ITEM_LIGHTHOUSE_DUSK_STONE, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_SHARD
	return

@ first she goes to MOSSGROVE, later she comes back
CoraliaIsle_Lighthouse_Lamp_EventScript_LinneaIsBack::
	goto_if_lt VAR_CORALIA_LAB, 4, Common_EventScript_NopReturn
CoraliaIsle_Lighthouse_Lamp_EventScript_LinneaIsUp::
	clearflag FLAG_TEMP_HIDE_LINNEA
	setobjectxyperm LOCALID_LAMP_LINNEA, 10, 9
	return

CoraliaIsle_Lighthouse_Lamp_OnFrame:
	map_script_2 VAR_CORALIA_LIGHT, 4, CoraliaIsle_Lighthouse_Lamp_EventScript_Nyx
	map_script_2 VAR_CORALIA_LIGHT, 5, CoraliaIsle_Lighthouse_Lamp_EventScript_Morning
	.2byte 0

CoraliaIsle_Lighthouse_Lamp_EventScript_Nyx::
	lockall
	delay 30
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Lamp_Movement_M0
	waitmovement 0
	delay 30
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_NyxBack, MSGBOX_DEFAULT
	setspeaker SP_NAME_NYX
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_NyxSees, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LIGHT_NYX, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LIGHT_NYX, CoraliaIsle_Lighthouse_Lamp_Movement_M1
	waitmovement 0
	setspeaker SP_NAME_NYX
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_NyxChild, MSGBOX_DEFAULT
	setspeaker SP_NAME_NYX
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_NyxIntroduces, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	trainerbattle_no_intro TRAINER_ISLE_NYX, CoraliaIsle_Lighthouse_Lamp_Text_NyxDefeat
	lockall
	setspeaker SP_NAME_NYX
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_NyxAfter, MSGBOX_DEFAULT
	closemessage
	playse SE_ICE_BREAK
	applymovement LOCALID_LIGHT_NYX, CoraliaIsle_Lighthouse_Lamp_Movement_M2
	waitmovement 0
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_CrystalCracks, MSGBOX_DEFAULT
	closemessage
	savebgm MUS_DUMMY
	fadedefaultbgm
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	playmoncry SPECIES_ETERNATUS, CRY_MODE_ROAR_1
	fadescreen FADE_TO_BLACK
	delay 60
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_Shadow, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	delay 30
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_LIGHT_NYX, CoraliaIsle_Lighthouse_Lamp_Movement_M3
	waitmovement 0
	setspeaker SP_NAME_NYX
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_NyxLeaves, MSGBOX_DEFAULT
	closemessage
	playse SE_M_FAINT_ATTACK
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_LIGHT_NYX
	setvar VAR_CORALIA_LIGHT, 5
	playse SE_M_MORNING_SUN
	delay 60
	warpsilent MAP_CORALIA_ISLE_LIGHTHOUSE_LAMP, 6, 9
	waitstate
	releaseall
	end

CoraliaIsle_Lighthouse_Lamp_EventScript_Morning::
	lockall
	delay 30
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Lamp_Movement_M4
	waitmovement 0
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LightIsBack, MSGBOX_DEFAULT
	closemessage
	playse SE_EXIT
	delay 30
	applymovement LOCALID_PLAYER, CoraliaIsle_Lighthouse_Lamp_Movement_M5
	waitmovement 0
	clearflag FLAG_TEMP_HIDE_LINNEA
	addobject LOCALID_LAMP_LINNEA
	applymovement LOCALID_LAMP_LINNEA, CoraliaIsle_Lighthouse_Lamp_Movement_M6
	waitmovement 0
	clearflag FLAG_TEMP_HIDE_OLE
	addobject LOCALID_LAMP_OLE
	applymovement LOCALID_LAMP_OLE, CoraliaIsle_Lighthouse_Lamp_Movement_M7
	waitmovement 0
	addobject LOCALID_LAMP_VOLBEAT
	applymovement LOCALID_LAMP_VOLBEAT, CoraliaIsle_Lighthouse_Lamp_Movement_M8
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LinneaUp, MSGBOX_DEFAULT
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_OleThanks, MSGBOX_DEFAULT
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_OleDream, MSGBOX_DEFAULT
	applymovement LOCALID_LAMP_LINNEA, Common_Movement_ExclamationMark
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LinneaSame, MSGBOX_DEFAULT
	call_if_unset FLAG_RECEIVED_OLE_LENS, CoraliaIsle_Lighthouse_Lamp_EventScript_OleGives
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_OleLeaves, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAMP_VOLBEAT, CoraliaIsle_Lighthouse_Lamp_Movement_M9
	waitmovement 0
	removeobject LOCALID_LAMP_VOLBEAT
	applymovement LOCALID_LAMP_OLE, CoraliaIsle_Lighthouse_Lamp_Movement_M10
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_LAMP_OLE
	setflag FLAG_TEMP_HIDE_OLE
	setvar VAR_CORALIA_LIGHT, 6
	call_if_unset FLAG_RECEIVED_POKE_VIAL, CoraliaIsle_Lighthouse_Lamp_EventScript_FindsVial
	goto CoraliaIsle_Lighthouse_Lamp_EventScript_LinneaBattle
	end

CoraliaIsle_Lighthouse_Lamp_EventScript_FindsVial::
	closemessage
	applymovement LOCALID_LAMP_LINNEA, CoraliaIsle_Lighthouse_Lamp_Movement_M11
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LinneaFinds, MSGBOX_DEFAULT
	return

CoraliaIsle_Lighthouse_Lamp_EventScript_OleGives::
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_OleGives, MSGBOX_DEFAULT
	giveitem ITEM_WIDE_LENS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_OLE_LENS
	setspeaker SP_NAME_OLE
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_OleLens, MSGBOX_DEFAULT
	return

CoraliaIsle_Lighthouse_Lamp_EventScript_Linnea::
	lock
	faceplayer
CoraliaIsle_Lighthouse_Lamp_EventScript_LinneaBattle::
	goto_if_defeated TRAINER_ISLE_LINNEA, CoraliaIsle_Lighthouse_Lamp_EventScript_LinneaGift
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LinneaAsks, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LinneaBegins, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_MAY, FALSE
	trainerbattle_no_intro TRAINER_ISLE_LINNEA, CoraliaIsle_Lighthouse_Lamp_Text_LinneaDefeat
	lock
CoraliaIsle_Lighthouse_Lamp_EventScript_LinneaGift::
	setvar VAR_CORALIA_ROUTES, 2
	setvar VAR_CORALIA_LIGHT, 7
	goto_if_set FLAG_RECEIVED_LINNEA_BELL, CoraliaIsle_Lighthouse_Lamp_EventScript_LinneaAfter
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LinneaThanks, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_SOOTHE_BELL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_LINNEA_BELL
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LinneaGoOn, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Lamp_EventScript_LinneaAfter::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LinneaAfter, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Lamp_EventScript_Lamp::
	lockall
	goto_if_ge VAR_CORALIA_LIGHT, 5, CoraliaIsle_Lighthouse_Lamp_EventScript_LampDay
	msgbox CoraliaIsle_Lighthouse_Lamp_Text_LampNight, MSGBOX_DEFAULT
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
	delay_16
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M2:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M3:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M4:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M5:
	walk_in_place_faster_left
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M6:
	walk_fast_right
	walk_fast_right
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M7:
	walk_right
	walk_down
	walk_right
	walk_in_place_faster_right
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M8:
	walk_right
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M9:
	walk_left
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M10:
	walk_left
	walk_up
	walk_left
	step_end

CoraliaIsle_Lighthouse_Lamp_Movement_M11:
	walk_in_place_faster_down
	delay_16
	emote_question_mark
	delay_16
	walk_in_place_faster_right
	step_end

@ what is left of the crystal
CoraliaIsle_Lighthouse_Lamp_EventScript_Shard::
	giveitem ITEM_DUSK_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_LIGHTHOUSE_DUSK_STONE
	setflag FLAG_TEMP_HIDE_SHARD
	removeobject VAR_LAST_TALKED
	releaseall
	end

CoraliaIsle_Lighthouse_Lamp_Text_NyxBack:
	tm_de 540
	.string "A woman in black stands in front of\n"
	.string "the lamp. She doesn't turn around.$"

CoraliaIsle_Lighthouse_Lamp_Text_NyxSees:
	tm_de 545
	.string "Do you see it, too? How quiet\n"
	.string "everything gets when the right\l"
	.string "light is burning.\p"
	.string "No morning, no farewell. Just one\n"
	.string "night that never ends.$"

CoraliaIsle_Lighthouse_Lamp_Text_NyxChild:
	tm_de 541
	.string "…A child? And wide awake? The light\n"
	.string "should have put you to sleep long\l"
	.string "ago.\p"
	.string "Then you've already seen it. The\n"
	.string "shadow. And it let you go again…\p"
	.string "Interesting.$"

CoraliaIsle_Lighthouse_Lamp_Text_NyxIntroduces:
	tm_de 543
	.string "I'm NYX of TEAM ETERNITY. This\n"
	.string "crystal is only a splinter of\l"
	.string "something far greater. Soon, the\l"
	.string "whole isle will dream of it.\p"
	.string "You're not going to disturb this\n"
	.string "night. Close your eyes!$"

CoraliaIsle_Lighthouse_Lamp_Text_NyxDefeat:
	tm_de 542
	.string "My night… is getting cracks?$"

CoraliaIsle_Lighthouse_Lamp_Text_NyxAfter:
	tm_de 539
	.string "You fight like somebody who has\n"
	.string "something to lose. I understand\l"
	.string "that better than you think.$"

CoraliaIsle_Lighthouse_Lamp_Text_CrystalCracks:
	tm_de 526
	.string "Crack!\p"
	.string "A jagged tear runs through the\n"
	.string "crystal in the lamp!$"

CoraliaIsle_Lighthouse_Lamp_Text_Shadow:
	tm_de 551
	.string "For a heartbeat, a gigantic shadow\n"
	.string "swallows the whole sea.\p"
	.string "Then, out of nowhere, there's the\n"
	.string "scent of flowers…$"

CoraliaIsle_Lighthouse_Lamp_Text_NyxLeaves:
	tm_de 544
	.string "It's awake. AEON was right. It\n"
	.string "doesn't need our little light any\l"
	.string "more.\p"
	.string "Enjoy the morning, {PLAYER}. As\n"
	.string "long as there still is one.$"

CoraliaIsle_Lighthouse_Lamp_Text_LightIsBack:
	tm_de 529
	.string "The light is golden again! The sea\n"
	.string "sparkles as far as the horizon.\p"
	.string "A white blossom lies in front of\n"
	.string "the lamp.$"

CoraliaIsle_Lighthouse_Lamp_Text_LinneaUp:
	tm_de 538
	.string "{PLAYER}! You did it! OLE is awake!$"

CoraliaIsle_Lighthouse_Lamp_Text_OleThanks:
	tm_de 550
	.string "Thirty years I've been looking\n"
	.string "after this light. And then I\l"
	.string "oversleep the very day it needs me!\p"
	.string "Thank you, {PLAYER}. From me and\n"
	.string "from everybody out there at sea.$"

CoraliaIsle_Lighthouse_Lamp_Text_OleDream:
	tm_de 546
	.string "I had such a strange dream. A\n"
	.string "shadow, as big as the sky. It\l"
	.string "wouldn't let go of me.\p"
	.string "Then a king came on a white steed.\n"
	.string "And wherever he rode, the snow\l"
	.string "turned into flowers.$"

CoraliaIsle_Lighthouse_Lamp_Text_LinneaSame:
	tm_de 536
	.string "But… that's {PLAYER}'s dream!\n"
	.string "Exactly the same one!\p"
	.string "We have to tell PROF. CEDAR about\n"
	.string "this!$"

CoraliaIsle_Lighthouse_Lamp_Text_OleGives:
	tm_de 547
	.string "Here, this is for you. I ground it\n"
	.string "myself, from the glass of the very\l"
	.string "first lamp.$"

CoraliaIsle_Lighthouse_Lamp_Text_OleLens:
	tm_de 549
	.string "If a POKéMON looks through it, its\n"
	.string "moves hit their target more often.$"

CoraliaIsle_Lighthouse_Lamp_Text_OleLeaves:
	tm_de 548
	.string "Come down when you're ready, I'm\n"
	.string "putting the kettle on. VOLBEAT, my\l"
	.string "friend, let's go!$"

CoraliaIsle_Lighthouse_Lamp_Text_LinneaFinds:
	tm_de 534
	.string "Oh? There's a little bottle lying\n"
	.string "here. It's glowing!\p"
	.string "I'll show it to CORVIN. He knows\n"
	.string "about things like that. Or at least\l"
	.string "he pretends to!$"

CoraliaIsle_Lighthouse_Lamp_Text_LinneaAsks:
	tm_de 531
	.string "And now look at this view! That's\n"
	.string "what I wanted to show you the whole\l"
	.string "time.\p"
	.string "I only sat there while you did\n"
	.string "everything. Next time, I want to be\l"
	.string "able to help you!\p"
	.string "So battle me, {PLAYER}! But first,\n"
	.string "let me heal your team.$"

CoraliaIsle_Lighthouse_Lamp_Text_LinneaBegins:
	tm_de 532
	.string "Hooray! Let's go, and no hard\n"
	.string "feelings!$"

CoraliaIsle_Lighthouse_Lamp_Text_LinneaDefeat:
	tm_de 533
	.string "You two really fit together!$"

CoraliaIsle_Lighthouse_Lamp_Text_LinneaThanks:
	tm_de 537
	.string "That was fun! My partner is beaming\n"
	.string "all over its face.\p"
	.string "Here, this belongs to you now. If a\n"
	.string "POKéMON wears it, it feels safe\l"
	.string "with you.$"

CoraliaIsle_Lighthouse_Lamp_Text_LinneaGoOn:
	tm_de 535
	.string "The INLAND PATH starts north of the\n"
	.string "village. It leads to MOSSGROVE,\l"
	.string "CORVIN is surely waiting there\l"
	.string "already.\p"
	.string "I'll enjoy the view for a little\n"
	.string "longer. See you there!$"

CoraliaIsle_Lighthouse_Lamp_Text_LinneaAfter:
	tm_de 530
	.string "I don't want to become CHAMPION. I\n"
	.string "want to get to know all the POKéMON\l"
	.string "of ETERNIA!\p"
	.string "But if somebody wants to take the\n"
	.string "morning away from them… then I'll\l"
	.string "fight, too.$"

CoraliaIsle_Lighthouse_Lamp_Text_LampNight:
	tm_de 528
	.string "A black crystal is stuck in the\n"
	.string "lamp. The longer you look into the\l"
	.string "violet light, the heavier your\l"
	.string "eyelids get…$"

CoraliaIsle_Lighthouse_Lamp_Text_LampDay:
	tm_de 527
	.string "The lamp shines warm and golden. It\n"
	.string "shows every sailor the way home.$"

CoraliaIsle_Lighthouse_Lamp_Text_View:
	tm_de 553
	.string "You can see the whole isle from up\n"
	.string "here: the village, the pier, the\l"
	.string "woods…\p"
	.string "And behind it all, the endless sea.$"

CoraliaIsle_Lighthouse_Lamp_Text_Tools:
	tm_de 552
	.string "OLE's tools. A photo is stuck to\n"
	.string "the box: a young man with a tiny\l"
	.string "VOLBEAT on his shoulder.$"
