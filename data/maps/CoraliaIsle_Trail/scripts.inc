CoraliaIsle_Trail_MapScripts::
	.byte 0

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

CoraliaIsle_Trail_Text_JonasIntro:
	tm_de 535
	.string "Stop! This is my forest!\p"
	.string "…Well, at least up to that tree\n"
	.string "there.$"

CoraliaIsle_Trail_Text_JonasDefeat:
	tm_de 534
	.string "Okay, okay. It's your forest, too.$"

CoraliaIsle_Trail_Text_JonasAfter:
	tm_de 533
	.string "You can see the wild POKéMON here!\n"
	.string "If you don't want to battle, just\l"
	.string "walk around them.$"

CoraliaIsle_Trail_Text_MiraIntro:
	tm_de 541
	.string "BUNEARY and I are the cutest team\n"
	.string "on the isle. Prove me wrong!$"

CoraliaIsle_Trail_Text_MiraDefeat:
	tm_de 540
	.string "Your team is pretty cute, too!$"

CoraliaIsle_Trail_Text_MiraAfter:
	tm_de 539
	.string "BUNEARY rolls up one ear when it's\n"
	.string "sad. Oh no, it's rolling up both!$"

CoraliaIsle_Trail_Text_BennoIntro:
	tm_de 528
	.string "Don't move! There's a bug on your\n"
	.string "shoulder!\p"
	.string "Ha! Just kidding. Battle!$"

CoraliaIsle_Trail_Text_BennoDefeat:
	tm_de 527
	.string "That really bugs me!$"

CoraliaIsle_Trail_Text_BennoAfter:
	tm_de 526
	.string "COMBEE love the flowers here. In\n"
	.string "the evening, you can hear them\l"
	.string "humming all the way to MOSSGROVE.$"

CoraliaIsle_Trail_Text_LeonieIntro:
	tm_de 538
	.string "I've got sandwiches, a blanket and\n"
	.string "time for a battle!$"

CoraliaIsle_Trail_Text_LeonieDefeat:
	tm_de 537
	.string "And now I'm hungry!$"

CoraliaIsle_Trail_Text_LeonieAfter:
	tm_de 536
	.string "Never eat mushrooms you don't know!\n"
	.string "Mine was a SHROOMISH. It was not\l"
	.string "amused.$"

CoraliaIsle_Trail_Text_HannesIntro:
	tm_de 532
	.string "Nobody gets to MOSSGROVE without\n"
	.string "passing me! Ho, ho!$"

CoraliaIsle_Trail_Text_HannesDefeat:
	tm_de 531
	.string "You're solid as a rock!$"

CoraliaIsle_Trail_Text_HannesAfter:
	tm_de 530
	.string "Follow the path, then you're there.\n"
	.string "Have a look at the herb shop. It\l"
	.string "works wonders for sore feet!$"

CoraliaIsle_Trail_Text_Girl:
	tm_de 529
	.string "Something glitters up there, above\n"
	.string "the waterfall!\p"
	.string "You'd have to swim across the lake\n"
	.string "and climb up the waterfall…$"

CoraliaIsle_Trail_Text_SignMossgrove:
	tm_de 542
	.string "INLAND PATH\p"
	.string "EAST: MOSSGROVE\p"
	.string "SOUTH: CORALIA ISLE$"

CoraliaIsle_Trail_Text_Stump:
	tm_de 543
	.string "A tree stump. You count the rings…\n"
	.string "38, 39…\p"
	.string "And you've lost count.$"
