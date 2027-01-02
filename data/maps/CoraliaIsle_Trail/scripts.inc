CoraliaIsle_Trail_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_Trail_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, CoraliaIsle_Trail_OnLoad
	.byte 0

CoraliaIsle_Trail_OnTransition:
	setflag FLAG_TEMP_HIDE_CORVIN
	call_if_ge VAR_CORALIA_LAB, 4, CoraliaIsle_Trail_EventScript_NoCircle
	call_if_eq VAR_CORALIA_CIRCLE, 0, CoraliaIsle_Trail_EventScript_CorvinAtCircle
	setflag FLAG_TEMP_HIDE_LICHT
	call_if_eq VAR_CORALIA_BOAT, 1, CoraliaIsle_Trail_EventScript_PharusIsHere
	call_if_ge VAR_FROST_STORY, 1, CoraliaIsle_Trail_EventScript_JostAway
	setflag FLAG_TEMP_HIDE_SKITTY
	goto_if_lt VAR_CORALIA_LAB, 3, Common_EventScript_NopReturn
	goto_if_set FLAG_SKITTY_FOUND, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_SKITTY
	end

CoraliaIsle_Trail_EventScript_Skitty::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
	msgbox CoraliaIsle_Trail_Text_SkittyLost, MSGBOX_YESNO
	waitmoncry
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Trail_EventScript_SkittyStays
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
	applymovement LOCALID_TRAIL_SKITTY, CoraliaIsle_Trail_Movement_SkittyJumps
	waitmovement 0
	msgbox CoraliaIsle_Trail_Text_SkittyGoes, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_FLEE
	removeobject LOCALID_TRAIL_SKITTY
	setflag FLAG_TEMP_HIDE_SKITTY
	setflag FLAG_SKITTY_FOUND
	delay 30
	fadescreen FADE_FROM_BLACK
CoraliaIsle_Trail_EventScript_SkittyStays::
	release
	end

CoraliaIsle_Trail_Movement_SkittyJumps:
	emote_heart
	jump_in_place_down
	jump_in_place_down
	step_end

@ ------------------------------ the tunnel to the FROSTHORN (see frost.py)
CoraliaIsle_Trail_EventScript_JostAway::
	setflag FLAG_TEMP_HIDE_JOST
	return

CoraliaIsle_Trail_EventScript_Jost::
	lock
	faceplayer
	goto_if_ge VAR_CORALIA_TOWER, 14, CoraliaIsle_Trail_EventScript_JostOpens
	msgbox CoraliaIsle_Trail_Text_Jost, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Trail_EventScript_JostOpens::
	setspeaker SP_NAME_JOST
	msgbox CoraliaIsle_Trail_Text_JostOpens, MSGBOX_DEFAULT
	closemessage
	setvar VAR_FROST_STORY, 1
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject LOCALID_TRAIL_JOST
	removeobject LOCALID_TRAIL_MACHOP
	setflag FLAG_TEMP_HIDE_JOST
	delay 30
	fadescreen FADE_FROM_BLACK
	release
	end

CoraliaIsle_Trail_EventScript_JostMachop::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MACHOP, CRY_MODE_NORMAL
	msgbox CoraliaIsle_Trail_Text_JostMachop, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_Trail_EventScript_SignTunnel::
	msgbox CoraliaIsle_Trail_Text_SignTunnel, MSGBOX_SIGN
	end

CoraliaIsle_Trail_OnLoad:
	call_if_ge VAR_CORALIA_CIRCLE, 1, CoraliaIsle_Trail_EventScript_Flowers
	end

CoraliaIsle_Trail_EventScript_Flowers::
	call CoraliaIsle_Trail_EventScript_Flowers1
	call CoraliaIsle_Trail_EventScript_Flowers2
	return

CoraliaIsle_Trail_EventScript_Flowers1::
	setmetatile 19, 21, 0x21D, FALSE
	setmetatile 21, 21, 0x31B, FALSE
	setmetatile 21, 22, 0x231, FALSE
	setmetatile 20, 23, 0x21D, FALSE
	return

CoraliaIsle_Trail_EventScript_Flowers2::
	setmetatile 20, 21, 0x231, FALSE
	setmetatile 19, 22, 0x21D, FALSE
	setmetatile 19, 23, 0x31B, FALSE
	setmetatile 21, 23, 0x231, FALSE
	return

@ games that have been to MOSSGROVE already
CoraliaIsle_Trail_EventScript_NoCircle::
	setvar VAR_CORALIA_CIRCLE, 1
	return

CoraliaIsle_Trail_EventScript_CorvinAtCircle::
	clearflag FLAG_TEMP_HIDE_CORVIN
	return

CoraliaIsle_Trail_EventScript_Circle42::
	lockall
	applymovement LOCALID_TRAIL_CORVIN, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Trail_Text_CircleHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Trail_Movement_M0
	waitmovement 0
	goto CoraliaIsle_Trail_EventScript_Circle
	end

CoraliaIsle_Trail_EventScript_Circle43::
	lockall
	applymovement LOCALID_TRAIL_CORVIN, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Trail_Text_CircleHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Trail_Movement_M1
	waitmovement 0
	goto CoraliaIsle_Trail_EventScript_Circle
	end

CoraliaIsle_Trail_EventScript_Circle44::
	lockall
	applymovement LOCALID_TRAIL_CORVIN, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Trail_Text_CircleHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Trail_Movement_M2
	waitmovement 0
	goto CoraliaIsle_Trail_EventScript_Circle
	end

CoraliaIsle_Trail_EventScript_Circle45::
	lockall
	applymovement LOCALID_TRAIL_CORVIN, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Trail_Text_CircleHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Trail_Movement_M3
	waitmovement 0
	goto CoraliaIsle_Trail_EventScript_Circle
	end

CoraliaIsle_Trail_EventScript_Circle46::
	lockall
	applymovement LOCALID_TRAIL_CORVIN, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Trail_Text_CircleHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Trail_Movement_M4
	waitmovement 0
	goto CoraliaIsle_Trail_EventScript_Circle
	end

CoraliaIsle_Trail_EventScript_Circle47::
	lockall
	applymovement LOCALID_TRAIL_CORVIN, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Trail_Text_CircleHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Trail_Movement_M5
	waitmovement 0
	goto CoraliaIsle_Trail_EventScript_Circle
	end

CoraliaIsle_Trail_EventScript_Circle::
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Trail_Text_CircleGrey, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Trail_Text_CircleMeasure, MSGBOX_DEFAULT
	closemessage
	delay 20
	call_if_eq VAR_STARTER_MON, 0, CoraliaIsle_Trail_EventScript_CryGrass
	call_if_eq VAR_STARTER_MON, 1, CoraliaIsle_Trail_EventScript_CryFire
	call_if_eq VAR_STARTER_MON, 2, CoraliaIsle_Trail_EventScript_CryWater
	msgbox CoraliaIsle_Trail_Text_CircleStarter, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	call CoraliaIsle_Trail_EventScript_Flowers1
	special DrawWholeMapView
	fadescreen FADE_FROM_WHITE
	delay 20
	playse SE_M_PETAL_DANCE
	call CoraliaIsle_Trail_EventScript_Flowers2
	special DrawWholeMapView
	delay 40
	applymovement LOCALID_TRAIL_CORVIN, Common_Movement_ExclamationMark
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Trail_Text_CircleBloom, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Trail_Text_CircleKing, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TRAIL_CORVIN, CoraliaIsle_Trail_Movement_M6
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_Trail_Text_CircleSecret, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_FULL_HEAL, 2
	closemessage
	applymovement LOCALID_TRAIL_CORVIN, CoraliaIsle_Trail_Movement_M7
	waitmovement 0
	removeobject LOCALID_TRAIL_CORVIN
	setflag FLAG_TEMP_HIDE_CORVIN
	setvar VAR_CORALIA_CIRCLE, 1
	releaseall
	end

CoraliaIsle_Trail_EventScript_CryGrass::
	playmoncry SPECIES_FERNAWN, CRY_MODE_NORMAL
	return

CoraliaIsle_Trail_EventScript_CryFire::
	playmoncry SPECIES_KINDLUP, CRY_MODE_NORMAL
	return

CoraliaIsle_Trail_EventScript_CryWater::
	playmoncry SPECIES_GILLKIN, CRY_MODE_NORMAL
	return

CoraliaIsle_Trail_Movement_M0:
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_in_place_faster_up
	step_end

CoraliaIsle_Trail_Movement_M1:
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_in_place_faster_up
	step_end

CoraliaIsle_Trail_Movement_M2:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_in_place_faster_up
	step_end

CoraliaIsle_Trail_Movement_M3:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_in_place_faster_up
	step_end

CoraliaIsle_Trail_Movement_M4:
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_in_place_faster_up
	step_end

CoraliaIsle_Trail_Movement_M5:
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_in_place_faster_up
	step_end

CoraliaIsle_Trail_Movement_M6:
	walk_in_place_faster_down
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

CoraliaIsle_Trail_Movement_M7:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

@ ------------------------------ PHARUS has the compass (see voyage.py)
CoraliaIsle_Trail_EventScript_PharusIsHere::
	goto_if_set FLAG_BOAT_COMPASS, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_LICHT
	return

CoraliaIsle_Trail_EventScript_Pharus::
	lock
	msgbox CoraliaIsle_Trail_Text_PharusLost, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TRAIL_PHARUS, Common_Movement_ExclamationMark
	waitmovement 0
	faceplayer
	playbgm MUS_TM_ENC_LICHT, FALSE
	msgbox CoraliaIsle_Trail_Text_PharusIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_LICHT_5, CoraliaIsle_Trail_Text_PharusDefeat
	lock
	faceplayer
	msgbox CoraliaIsle_Trail_Text_PharusTells, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	message CoraliaIsle_Trail_Text_GotCompass
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	setflag FLAG_BOAT_COMPASS
	savebgm MUS_DUMMY
	fadedefaultbgm
	msgbox CoraliaIsle_Trail_Text_PharusGoes, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject LOCALID_TRAIL_PHARUS
	setflag FLAG_TEMP_HIDE_LICHT
	delay 20
	fadescreen FADE_FROM_BLACK
	release
	end

CoraliaIsle_Trail_EventScript_StumpPage::
	lockall
	goto_if_set FLAG_KEEPER_PAGE_2, CoraliaIsle_Trail_EventScript_StumpPageEmpty
	msgbox CoraliaIsle_Trail_Text_Page2Here, MSGBOX_DEFAULT
	setflag FLAG_KEEPER_PAGE_2
	playfanfare MUS_OBTAIN_ITEM
	message CoraliaIsle_Trail_Text_Page2Found
	waitmessage
	waitfanfare
	msgbox CoraliaIsle_Trail_Text_Page2, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Trail_EventScript_StumpPageEmpty::
	msgbox CoraliaIsle_Trail_Text_Stump, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Trail_EventScript_Jonas::
	trainerbattle_single TRAINER_ISLE_JONAS, CoraliaIsle_Trail_Text_JonasIntro, CoraliaIsle_Trail_Text_JonasDefeat
	msgbox CoraliaIsle_Trail_Text_JonasAfter, MSGBOX_AUTOCLOSE
	end

CoraliaIsle_Trail_EventScript_Mira::
	trainerbattle_single TRAINER_ISLE_MIRA, CoraliaIsle_Trail_Text_MiraIntro, CoraliaIsle_Trail_Text_MiraDefeat
	msgbox CoraliaIsle_Trail_Text_MiraAfter, MSGBOX_AUTOCLOSE
	end

CoraliaIsle_Trail_EventScript_Benno::
	trainerbattle_single TRAINER_ISLE_BENNO, CoraliaIsle_Trail_Text_BennoIntro, CoraliaIsle_Trail_Text_BennoDefeat
	msgbox CoraliaIsle_Trail_Text_BennoAfter, MSGBOX_AUTOCLOSE
	end

CoraliaIsle_Trail_EventScript_Leonie::
	trainerbattle_single TRAINER_ISLE_LEONIE, CoraliaIsle_Trail_Text_LeonieIntro, CoraliaIsle_Trail_Text_LeonieDefeat
	msgbox CoraliaIsle_Trail_Text_LeonieAfter, MSGBOX_AUTOCLOSE
	end

CoraliaIsle_Trail_EventScript_Hannes::
	trainerbattle_single TRAINER_ISLE_HANNES, CoraliaIsle_Trail_Text_HannesIntro, CoraliaIsle_Trail_Text_HannesDefeat
	msgbox CoraliaIsle_Trail_Text_HannesAfter, MSGBOX_AUTOCLOSE
	end

CoraliaIsle_Trail_EventScript_Girl::
	msgbox CoraliaIsle_Trail_Text_Girl, MSGBOX_NPC
	end

CoraliaIsle_Trail_EventScript_SignMossgrove::
	msgbox CoraliaIsle_Trail_Text_SignMossgrove, MSGBOX_SIGN
	end

CoraliaIsle_Trail_EventScript_Stump::
	lockall
	goto_if_ne VAR_QUEST_TRACES, 1, CoraliaIsle_Trail_EventScript_StumpText
	goto_if_set FLAG_QUEST_TRACE_2, CoraliaIsle_Trail_EventScript_StumpText
	playse SE_PIN
	delay 20
	playse SE_PIN
	delay 20
	playse SE_PIN
	msgbox CoraliaIsle_Trail_Text_Trace, MSGBOX_DEFAULT
	setflag FLAG_QUEST_TRACE_2
	goto_if_unset FLAG_QUEST_TRACE_1, CoraliaIsle_Trail_EventScript_StumpMore
	goto_if_unset FLAG_QUEST_TRACE_2, CoraliaIsle_Trail_EventScript_StumpMore
	goto_if_unset FLAG_QUEST_TRACE_3, CoraliaIsle_Trail_EventScript_StumpMore
	setvar VAR_QUEST_TRACES, 2
	playse SE_NOT_EFFECTIVE
	msgbox CoraliaIsle_Text_TraceAll, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Trail_EventScript_StumpMore::
	msgbox CoraliaIsle_Text_TraceMore, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Trail_EventScript_StumpText::
	msgbox CoraliaIsle_Trail_Text_Stump, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Trail_Text_PharusLost:
	tm_de 687
	.string "North… no, there. No, THERE! Why is\n"
	.string "this thing turning round and round?\p"
	.string "I've been standing in this circle\n"
	.string "for three hours. And it's humming.\l"
	.string "Why is the ground humming?$"

CoraliaIsle_Trail_Text_PharusIntro:
	tm_de 686
	.string "You! You're the one from the\n"
	.string "lighthouse! Stay away! TEAM LICHT\l"
	.string "never loses its way!\p"
	.string "…Well, almost never!$"

CoraliaIsle_Trail_Text_PharusDefeat:
	tm_de 684
	.string "Now I don't even know where up is…$"

CoraliaIsle_Trail_Text_PharusTells:
	tm_de 688
	.string "All right, all right! Take it. I\n"
	.string "only wanted to sleep, you know?\p"
	.string "For months, I dreamed of something\n"
	.string "with a hundred eyes. Then LUMEN\l"
	.string "came and said: “Where there's\l"
	.string "always light, nobody has to dream.”\l"
	.string "That sounded so… good.\p"
	.string "But a sail that belongs to an old\n"
	.string "man? I didn't join for that.$"

CoraliaIsle_Trail_Text_GotCompass:
	tm_de 665
	.string "{PLAYER} got back the COMPASS!$"

CoraliaIsle_Trail_Text_PharusGoes:
	tm_de 685
	.string "Something with a hundred eyes… You\n"
	.string "know it, too, don't you? I can see\l"
	.string "it in your face.\p"
	.string "If you ever find out how to get rid\n"
	.string "of it without burning away the\l"
	.string "night: tell me.\p"
	.string "…South is that way, right?$"

CoraliaIsle_Trail_Text_Trace:
	tm_de 694
	.string "The METER beeps! The rings of the\n"
	.string "tree are all light. Only the\l"
	.string "outermost one is black as coal.\p"
	.string "“Reading: the tree was still\n"
	.string "growing when it happened. Then it\l"
	.string "stopped within one night.”$"

CoraliaIsle_Trail_Text_SkittyLost:
	tm_de 692
	.string "{TM_NAME}SKITTY: Meeeow…\p"
	.string "It's pressing itself against the\n"
	.string "stump and trembling. All around it,\l"
	.string "there's nothing but huge trees!\p"
	.string "Show it the way home?$"

CoraliaIsle_Trail_Text_SkittyGoes:
	tm_de 691
	.string "{TM_NAME}SKITTY: Meow!\p"
	.string "Your POKéMON sniffs at it and shows\n"
	.string "it the path. SKITTY dashes off\l"
	.string "towards the village, after its own\l"
	.string "tail!$"

CoraliaIsle_Trail_Text_CircleHere:
	tm_de 659
	.string "{PLAYER}! Come here. And watch\n"
	.string "where you step.$"

CoraliaIsle_Trail_Text_CircleGrey:
	tm_de 658
	.string "Look at the grass. In this circle,\n"
	.string "not a single flower is left. No\l"
	.string "beetle, no blossom, not even the\l"
	.string "wind goes in.\p"
	.string "The girl from the village says\n"
	.string "there were flowers here yesterday.$"

CoraliaIsle_Trail_Text_CircleMeasure:
	tm_de 661
	.string "Three steps across, perfectly\n"
	.string "round. As if something had stood\l"
	.string "here and looked down at the\l"
	.string "village.\p"
	.string "At three o'clock, I bet.$"

CoraliaIsle_Trail_Text_CircleStarter:
	tm_de 663
	.string "Your POKéMON sniffs at the bare\n"
	.string "grass, trembles… and then steps\l"
	.string "right into the middle!$"

CoraliaIsle_Trail_Text_CircleBloom:
	tm_de 657
	.string "…What?\p"
	.string "They're blooming. All of them. At\n"
	.string "once.$"

CoraliaIsle_Trail_Text_CircleKing:
	tm_de 660
	.string "A king with flowers around him, you\n"
	.string "said in the LAB. I thought you had\l"
	.string "made that up.\p"
	.string "I don't think so any more.$"

CoraliaIsle_Trail_Text_CircleSecret:
	tm_de 662
	.string "Don't tell LINNEA, all right? She'd\n"
	.string "be frightened, and then she'd\l"
	.string "pretend she wasn't.\p"
	.string "Take these. If whatever stood here\n"
	.string "comes back, I want you to be awake.$"

CoraliaIsle_Trail_Text_Page2Here:
	tm_de 683
	.string "There's a hole between the roots of\n"
	.string "the stump. And in the hole, there's\l"
	.string "a page!$"

CoraliaIsle_Trail_Text_Page2Found:
	tm_de 682
	.string "{PLAYER} found page 2 of an old LOG\n"
	.string "BOOK!$"

CoraliaIsle_Trail_Text_Page2:
	tm_de 681
	.string "“LOG BOOK, third night. From the\n"
	.string "crack between the halves, colours\l"
	.string "came flying. I counted eighteen of\l"
	.string "them.\p"
	.string "“One stayed. It's green, and it\n"
	.string "sank into the woods. This morning,\l"
	.string "everything there is in bloom, in\l"
	.string "the middle of winter.\p"
	.string "“The other seventeen flew across\n"
	.string "the sea.”$"

CoraliaIsle_Trail_Text_Jost:
	tm_de 672
	.string "Stop right there! Behind this\n"
	.string "tunnel lies the FROSTHORN, and up\l"
	.string "there, a snowstorm has been raging\l"
	.string "for days.\p"
	.string "I'm JOST of the mountain rescue.\n"
	.string "Until I know what's wrong with the\l"
	.string "weather, nobody gets through. Come\l"
	.string "back when the lighthouse down at\l"
	.string "the coast works properly again.\l"
	.string "Without its light, I can't even\l"
	.string "find my own feet up there.$"

CoraliaIsle_Trail_Text_JostOpens:
	tm_de 674
	.string "You're the one who got the\n"
	.string "lighthouse back from TEAM LICHT?\l"
	.string "Then you're exactly who I need!\p"
	.string "First the light of the tower goes\n"
	.string "mad, then the FROSTHORN does.\l"
	.string "That's no coincidence. Ice is\l"
	.string "breaking off up there and drifting\l"
	.string "all the way down to the pier!\p"
	.string "My colleague EIRA is waiting in the\n"
	.string "HUT, halfway up. I'll go ahead and\l"
	.string "keep the fire burning. Put on\l"
	.string "something warm!$"

CoraliaIsle_Trail_Text_JostMachop:
	tm_de 673
	.string "{TM_NAME}MACHOP: Ma-chop!\p"
	.string "It's wearing a red cross on its\n"
	.string "chest and a very serious face.$"

CoraliaIsle_Trail_Text_SignTunnel:
	tm_de 690
	.string "FROSTHORN TUNNEL\p"
	.string "NORTH: FROSTHORN, MOUNTAIN HUT,\n"
	.string "FIRNHEIM\p"
	.string "Please shake the snow off your\n"
	.string "boots on the way back.$"

CoraliaIsle_Trail_Text_JonasIntro:
	tm_de 671
	.string "Stop! This is my forest!\p"
	.string "…Well, at least up to that tree\n"
	.string "there.$"

CoraliaIsle_Trail_Text_JonasDefeat:
	tm_de 670
	.string "Okay, okay. It's your forest, too.$"

CoraliaIsle_Trail_Text_JonasAfter:
	tm_de 669
	.string "You can see the wild POKéMON here!\n"
	.string "If you don't want to battle, just\l"
	.string "walk around them.$"

CoraliaIsle_Trail_Text_MiraIntro:
	tm_de 680
	.string "BUNEARY and I are the cutest team\n"
	.string "on the isle. Prove me wrong!$"

CoraliaIsle_Trail_Text_MiraDefeat:
	tm_de 679
	.string "Your team is pretty cute, too!$"

CoraliaIsle_Trail_Text_MiraAfter:
	tm_de 678
	.string "BUNEARY rolls up one ear when it's\n"
	.string "sad. Oh no, it's rolling up both!$"

CoraliaIsle_Trail_Text_BennoIntro:
	tm_de 656
	.string "Don't move! There's a bug on your\n"
	.string "shoulder!\p"
	.string "Ha! Just kidding. Battle!$"

CoraliaIsle_Trail_Text_BennoDefeat:
	tm_de 655
	.string "That really bugs me!$"

CoraliaIsle_Trail_Text_BennoAfter:
	tm_de 654
	.string "COMBEE love the flowers here. In\n"
	.string "the evening, you can hear them\l"
	.string "humming all the way to MOSSGROVE.$"

CoraliaIsle_Trail_Text_LeonieIntro:
	tm_de 677
	.string "I've got sandwiches, a blanket and\n"
	.string "time for a battle!$"

CoraliaIsle_Trail_Text_LeonieDefeat:
	tm_de 676
	.string "And now I'm hungry!$"

CoraliaIsle_Trail_Text_LeonieAfter:
	tm_de 675
	.string "Never eat mushrooms you don't know!\n"
	.string "Mine was a SHROOMISH. It was not\l"
	.string "amused.$"

CoraliaIsle_Trail_Text_HannesIntro:
	tm_de 668
	.string "Nobody gets to MOSSGROVE without\n"
	.string "passing me! Ho, ho!$"

CoraliaIsle_Trail_Text_HannesDefeat:
	tm_de 667
	.string "You're solid as a rock!$"

CoraliaIsle_Trail_Text_HannesAfter:
	tm_de 666
	.string "Follow the path, then you're there.\n"
	.string "Have a look at the herb shop. It\l"
	.string "works wonders for sore feet!$"

CoraliaIsle_Trail_Text_Girl:
	tm_de 664
	.string "Something glitters up there, above\n"
	.string "the waterfall!\p"
	.string "You'd have to swim across the lake\n"
	.string "and climb up the waterfall…$"

CoraliaIsle_Trail_Text_SignMossgrove:
	tm_de 689
	.string "INLAND PATH\p"
	.string "EAST: MOSSGROVE\p"
	.string "SOUTH: CORALIA ISLE$"

CoraliaIsle_Trail_Text_Stump:
	tm_de 693
	.string "A tree stump. You count the rings…\n"
	.string "38, 39…\p"
	.string "And you've lost count.$"
