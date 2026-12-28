CoraliaIsle_Trail_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_Trail_OnTransition
	.byte 0

CoraliaIsle_Trail_OnTransition:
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
	msgbox CoraliaIsle_Trail_Text_Stump, MSGBOX_SIGN
	end

CoraliaIsle_Trail_Text_SkittyLost:
	tm_de 591
	.string "{TM_NAME}SKITTY: Meeeow…\p"
	.string "It's pressing itself against the\n"
	.string "stump and trembling. All around it,\l"
	.string "there's nothing but huge trees!\p"
	.string "Show it the way home?$"

CoraliaIsle_Trail_Text_SkittyGoes:
	tm_de 590
	.string "{TM_NAME}SKITTY: Meow!\p"
	.string "Your POKéMON sniffs at it and shows\n"
	.string "it the path. SKITTY dashes off\l"
	.string "towards the village, after its own\l"
	.string "tail!$"

CoraliaIsle_Trail_Text_Page2Here:
	tm_de 588
	.string "There's a hole between the roots of\n"
	.string "the stump. And in the hole, there's\l"
	.string "a page!$"

CoraliaIsle_Trail_Text_Page2Found:
	tm_de 587
	.string "{PLAYER} found page 2 of an old LOG\n"
	.string "BOOK!$"

CoraliaIsle_Trail_Text_Page2:
	tm_de 586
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

CoraliaIsle_Trail_Text_JonasIntro:
	tm_de 579
	.string "Stop! This is my forest!\p"
	.string "…Well, at least up to that tree\n"
	.string "there.$"

CoraliaIsle_Trail_Text_JonasDefeat:
	tm_de 578
	.string "Okay, okay. It's your forest, too.$"

CoraliaIsle_Trail_Text_JonasAfter:
	tm_de 577
	.string "You can see the wild POKéMON here!\n"
	.string "If you don't want to battle, just\l"
	.string "walk around them.$"

CoraliaIsle_Trail_Text_MiraIntro:
	tm_de 585
	.string "BUNEARY and I are the cutest team\n"
	.string "on the isle. Prove me wrong!$"

CoraliaIsle_Trail_Text_MiraDefeat:
	tm_de 584
	.string "Your team is pretty cute, too!$"

CoraliaIsle_Trail_Text_MiraAfter:
	tm_de 583
	.string "BUNEARY rolls up one ear when it's\n"
	.string "sad. Oh no, it's rolling up both!$"

CoraliaIsle_Trail_Text_BennoIntro:
	tm_de 572
	.string "Don't move! There's a bug on your\n"
	.string "shoulder!\p"
	.string "Ha! Just kidding. Battle!$"

CoraliaIsle_Trail_Text_BennoDefeat:
	tm_de 571
	.string "That really bugs me!$"

CoraliaIsle_Trail_Text_BennoAfter:
	tm_de 570
	.string "COMBEE love the flowers here. In\n"
	.string "the evening, you can hear them\l"
	.string "humming all the way to MOSSGROVE.$"

CoraliaIsle_Trail_Text_LeonieIntro:
	tm_de 582
	.string "I've got sandwiches, a blanket and\n"
	.string "time for a battle!$"

CoraliaIsle_Trail_Text_LeonieDefeat:
	tm_de 581
	.string "And now I'm hungry!$"

CoraliaIsle_Trail_Text_LeonieAfter:
	tm_de 580
	.string "Never eat mushrooms you don't know!\n"
	.string "Mine was a SHROOMISH. It was not\l"
	.string "amused.$"

CoraliaIsle_Trail_Text_HannesIntro:
	tm_de 576
	.string "Nobody gets to MOSSGROVE without\n"
	.string "passing me! Ho, ho!$"

CoraliaIsle_Trail_Text_HannesDefeat:
	tm_de 575
	.string "You're solid as a rock!$"

CoraliaIsle_Trail_Text_HannesAfter:
	tm_de 574
	.string "Follow the path, then you're there.\n"
	.string "Have a look at the herb shop. It\l"
	.string "works wonders for sore feet!$"

CoraliaIsle_Trail_Text_Girl:
	tm_de 573
	.string "Something glitters up there, above\n"
	.string "the waterfall!\p"
	.string "You'd have to swim across the lake\n"
	.string "and climb up the waterfall…$"

CoraliaIsle_Trail_Text_SignMossgrove:
	tm_de 589
	.string "INLAND PATH\p"
	.string "EAST: MOSSGROVE\p"
	.string "SOUTH: CORALIA ISLE$"

CoraliaIsle_Trail_Text_Stump:
	tm_de 592
	.string "A tree stump. You count the rings…\n"
	.string "38, 39…\p"
	.string "And you've lost count.$"
