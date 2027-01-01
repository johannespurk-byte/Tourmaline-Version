CoraliaIsle_WestBeach_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_WestBeach_OnTransition
	.byte 0

CoraliaIsle_WestBeach_OnTransition:
	call CoraliaIsle_Lab_EventScript_SetRivals
	setflag FLAG_TEMP_HIDE_LICHT
	goto_if_ne VAR_CORALIA_TOWER, 12, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_LICHT
	clearflag FLAG_TEMP_HIDE_CORVIN
	end

CoraliaIsle_WestBeach_EventScript_Thieves::
	lockall
	applymovement LOCALID_WEST_CORVIN, Common_Movement_FacePlayer
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_WestBeach_Text_CorvinHere, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_PALOSSAND, CRY_MODE_NORMAL
	applymovement LOCALID_WEST_PALOSSAND, CoraliaIsle_WestBeach_Movement_M0
	waitmovement 0
	msgbox CoraliaIsle_WestBeach_Text_CastleGrowls, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	applymovement LOCALID_WEST_LICHT_M, CoraliaIsle_WestBeach_Movement_M1
	applymovement LOCALID_WEST_LICHT_F, CoraliaIsle_WestBeach_Movement_M2
	waitmovement 0
	msgbox CoraliaIsle_WestBeach_Text_ThiefSand, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_WestBeach_Text_CorvinPlan, MSGBOX_DEFAULT
	closemessage
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	applymovement LOCALID_WEST_LICHT_F, Common_Movement_FacePlayer
	waitmovement 0
	playbgm MUS_TM_ENC_LICHT, FALSE
	msgbox CoraliaIsle_WestBeach_Text_ThiefIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_LICHT_4, CoraliaIsle_WestBeach_Text_ThiefDefeat
	lockall
	msgbox CoraliaIsle_WestBeach_Text_ThiefAfter, MSGBOX_DEFAULT
	closemessage
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_WEST_LICHT_M
	removeobject LOCALID_WEST_LICHT_F
	setflag FLAG_TEMP_HIDE_LICHT
	delay 30
	fadescreen FADE_FROM_WHITE
	setvar VAR_CORALIA_TOWER, 13
	savebgm MUS_DUMMY
	fadedefaultbgm
	applymovement LOCALID_WEST_CORVIN, Common_Movement_FacePlayer
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_WestBeach_Text_CorvinChart, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_WestBeach_Text_CorvinThanks, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject LOCALID_WEST_CORVIN
	setflag FLAG_TEMP_HIDE_CORVIN
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

CoraliaIsle_WestBeach_EventScript_Boy::
	lock
	faceplayer
	goto_if_lt VAR_CORALIA_LAB, 3, CoraliaIsle_WestBeach_EventScript_BoyCounts
	goto_if_eq VAR_QUEST_SHOVEL, 0, CoraliaIsle_WestBeach_EventScript_BoyAsks
	goto_if_eq VAR_QUEST_SHOVEL, 3, CoraliaIsle_WestBeach_EventScript_BoyShovel
	goto_if_eq VAR_QUEST_SHOVEL, 4, CoraliaIsle_WestBeach_EventScript_BoyHappy
	msgbox CoraliaIsle_WestBeach_Text_BoyWaits, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_WestBeach_EventScript_BoyCounts::
	msgbox CoraliaIsle_WestBeach_Text_Boy, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_WestBeach_EventScript_BoyHappy::
	msgbox CoraliaIsle_WestBeach_Text_BoyHappy, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_WestBeach_EventScript_BoyAsks::
	playmoncry SPECIES_SANDYGAST, CRY_MODE_WEAK
	msgbox CoraliaIsle_WestBeach_Text_BoyAsks, MSGBOX_DEFAULT
	waitmoncry
	setvar VAR_QUEST_SHOVEL, 1
	msgbox CoraliaIsle_WestBeach_Text_BoyWaits, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_WestBeach_EventScript_BoyShovel::
	msgbox CoraliaIsle_WestBeach_Text_BoyShovel, MSGBOX_DEFAULT
	closemessage
	playse SE_M_SAND_ATTACK
	delay 30
	playmoncry SPECIES_SANDYGAST, CRY_MODE_NORMAL
	applymovement LOCALID_WEST_PALOSSAND, CoraliaIsle_WestBeach_Movement_M3
	applymovement LOCALID_WEST_SANDYGAST_1, CoraliaIsle_WestBeach_Movement_M4
	applymovement LOCALID_WEST_SANDYGAST_5, CoraliaIsle_WestBeach_Movement_M5
	waitmovement 0
	waitmoncry
	playmoncry SPECIES_PALOSSAND, CRY_MODE_NORMAL
	applymovement LOCALID_WEST_PALOSSAND, CoraliaIsle_WestBeach_Movement_M3
	applymovement LOCALID_WEST_SANDYGAST_1, CoraliaIsle_WestBeach_Movement_M4
	applymovement LOCALID_WEST_SANDYGAST_5, CoraliaIsle_WestBeach_Movement_M5
	waitmovement 0
	msgbox CoraliaIsle_WestBeach_Text_CastleThanks, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_SOFT_SAND, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setvar VAR_QUEST_SHOVEL, 4
	msgbox CoraliaIsle_WestBeach_Text_SmallOneAsks, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_WestBeach_EventScript_SmallOneStays
	givemon SPECIES_SANDYGAST, 10
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, CoraliaIsle_WestBeach_EventScript_SmallOneStays
	playfanfare MUS_OBTAIN_ITEM
	message CoraliaIsle_WestBeach_Text_SmallOneComes
	waitmessage
	waitfanfare
	msgbox CoraliaIsle_WestBeach_Text_BoyHappy, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_WestBeach_EventScript_SmallOneStays::
	msgbox CoraliaIsle_WestBeach_Text_SmallOneStays, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_WestBeach_Movement_M0:
	jump_in_place_down
	step_end

CoraliaIsle_WestBeach_Movement_M1:
	walk_in_place_faster_right
	walk_in_place_faster_left
	walk_in_place_faster_up
	step_end

CoraliaIsle_WestBeach_Movement_M2:
	walk_in_place_faster_left
	walk_in_place_faster_right
	walk_in_place_faster_up
	step_end

CoraliaIsle_WestBeach_Movement_M3:
	jump_in_place_down
	jump_in_place_down
	step_end

CoraliaIsle_WestBeach_Movement_M4:
	jump_in_place_down
	jump_in_place_down
	step_end

CoraliaIsle_WestBeach_Movement_M5:
	jump_in_place_down
	jump_in_place_down
	step_end

CoraliaIsle_WestBeach_EventScript_Surfer::
	lock
	faceplayer
	call_if_eq VAR_QUEST_MAIL, 1, CoraliaIsle_WestBeach_EventScript_Letter2
	msgbox CoraliaIsle_WestBeach_Text_Surfer, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_WestBeach_EventScript_Letter2::
	goto_if_set FLAG_QUEST_LETTER_2, Common_EventScript_NopReturn
	msgbox CoraliaIsle_WestBeach_Text_LetterHere, MSGBOX_DEFAULT
	playse SE_BALL_TRAY_ENTER
	msgbox CoraliaIsle_WestBeach_Text_Letter, MSGBOX_DEFAULT
	setflag FLAG_QUEST_LETTER_2
	msgbox CoraliaIsle_WestBeach_Text_LetterThanks, MSGBOX_DEFAULT
	return


@ Nobody fights here: the POKéMON of the sand castle only want to be admired

CoraliaIsle_WestBeach_EventScript_Palossand::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PALOSSAND, CRY_MODE_NORMAL
	msgbox CoraliaIsle_WestBeach_Text_Palossand, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_WestBeach_EventScript_Sandygast1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SANDYGAST, CRY_MODE_NORMAL
	msgbox CoraliaIsle_WestBeach_Text_Sandygast1, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_WestBeach_EventScript_Sandygast2::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SANDYGAST, CRY_MODE_NORMAL
	msgbox CoraliaIsle_WestBeach_Text_Sandygast2, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_WestBeach_EventScript_Sandygast3::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SANDYGAST, CRY_MODE_NORMAL
	msgbox CoraliaIsle_WestBeach_Text_Sandygast3, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_WestBeach_EventScript_Fisherman::
	msgbox CoraliaIsle_WestBeach_Text_Fisherman, MSGBOX_NPC
	end

CoraliaIsle_WestBeach_EventScript_Beauty::
	msgbox CoraliaIsle_WestBeach_Text_Beauty, MSGBOX_NPC
	end

CoraliaIsle_WestBeach_EventScript_Tuber::
	msgbox CoraliaIsle_WestBeach_Text_Tuber, MSGBOX_NPC
	end

CoraliaIsle_WestBeach_EventScript_SignSands::
	msgbox CoraliaIsle_WestBeach_Text_SignSands, MSGBOX_SIGN
	end

CoraliaIsle_WestBeach_EventScript_Boat::
	msgbox CoraliaIsle_WestBeach_Text_Boat, MSGBOX_SIGN
	end

CoraliaIsle_WestBeach_EventScript_Boards::
	msgbox CoraliaIsle_WestBeach_Text_Boards, MSGBOX_SIGN
	end

CoraliaIsle_WestBeach_EventScript_Driftwood::
	msgbox CoraliaIsle_WestBeach_Text_Driftwood, MSGBOX_SIGN
	end

CoraliaIsle_WestBeach_EventScript_Castle::
	msgbox CoraliaIsle_WestBeach_Text_Castle, MSGBOX_SIGN
	end

CoraliaIsle_WestBeach_EventScript_DriftwoodPage::
	lockall
	goto_if_set FLAG_KEEPER_PAGE_1, CoraliaIsle_WestBeach_EventScript_DriftwoodPageEmpty
	msgbox CoraliaIsle_WestBeach_Text_Page1Here, MSGBOX_DEFAULT
	setflag FLAG_KEEPER_PAGE_1
	playfanfare MUS_OBTAIN_ITEM
	message CoraliaIsle_WestBeach_Text_Page1Found
	waitmessage
	waitfanfare
	msgbox CoraliaIsle_WestBeach_Text_Page1, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_WestBeach_EventScript_DriftwoodPageEmpty::
	msgbox CoraliaIsle_WestBeach_Text_Driftwood, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_WestBeach_EventScript_Bottle::
	lockall
	goto_if_set FLAG_RECEIVED_CORALIA_BOTTLE_POST, CoraliaIsle_WestBeach_EventScript_BottleRead
	msgbox CoraliaIsle_WestBeach_Text_BottleFound, MSGBOX_DEFAULT
	msgbox CoraliaIsle_WestBeach_Text_BottleLetter, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE
	goto_if_eq VAR_RESULT, FALSE, CoraliaIsle_WestBeach_EventScript_BottleBagFull
	setflag FLAG_RECEIVED_CORALIA_BOTTLE_POST
	releaseall
	end

CoraliaIsle_WestBeach_EventScript_BottleBagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_WestBeach_EventScript_BottleRead::
	msgbox CoraliaIsle_WestBeach_Text_BottleLetter, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_WestBeach_Text_CorvinHere:
	tm_de 663
	.string "{PLAYER}. You took your time.\p"
	.string "Don't worry, those two aren't going\n"
	.string "anywhere. Their boat is behind the\l"
	.string "castle. And the castle has\l"
	.string "something against it.$"

CoraliaIsle_WestBeach_Text_CastleGrowls:
	tm_de 660
	.string "{TM_NAME}PALOSSAND: Saaaand!\p"
	.string "The castle spreads its arms. Nobody\n"
	.string "gets past it!$"

CoraliaIsle_WestBeach_Text_ThiefSand:
	tm_de 686
	.string "TEAM LICHT: The beach is looking at\n"
	.string "us! STELLA, do something! There's\l"
	.string "sand in my light!$"

CoraliaIsle_WestBeach_Text_CorvinPlan:
	tm_de 664
	.string "I'll take the one with the lamp,\n"
	.string "you take the other one.\p"
	.string "Here, for your team. I don't need\n"
	.string "any excuses afterwards.$"

CoraliaIsle_WestBeach_Text_ThiefIntro:
	tm_de 685
	.string "The chart belongs to the light! And\n"
	.string "we don't let children in front of\l"
	.string "the sun!$"

CoraliaIsle_WestBeach_Text_ThiefDefeat:
	tm_de 684
	.string "Sunset…$"

CoraliaIsle_WestBeach_Text_ThiefAfter:
	tm_de 683
	.string "TEAM LICHT: Then take your old rag!\n"
	.string "LUMEN has long since had a copy\l"
	.string "made!\p"
	.string "…I wasn't supposed to say that.$"

CoraliaIsle_WestBeach_Text_CorvinChart:
	tm_de 662
	.string "Flash and gone. But they dropped\n"
	.string "the chart.\p"
	.string "Mine was finished after two moves,\n"
	.string "by the way.$"

CoraliaIsle_WestBeach_Text_CorvinThanks:
	tm_de 665
	.string "…The lighthouse. LINNEA told me\n"
	.string "what you did up there.\p"
	.string "Not bad. I would have done it\n"
	.string "faster, but… not bad.\p"
	.string "I'm bringing the chart to the LAB.\n"
	.string "Come along!$"

CoraliaIsle_WestBeach_Text_Page1Here:
	tm_de 673
	.string "Something is stuck between the\n"
	.string "driftwood. A page, wrapped in\l"
	.string "oilcloth!$"

CoraliaIsle_WestBeach_Text_Page1Found:
	tm_de 672
	.string "{PLAYER} found page 1 of an old LOG\n"
	.string "BOOK!$"

CoraliaIsle_WestBeach_Text_Page1:
	tm_de 671
	.string "“LOG BOOK, first night. I'm HEDDA.\n"
	.string "My boat broke on this isle. It lies\l"
	.string "all alone in the sea, and nobody\l"
	.string "lives here.\p"
	.string "“Tonight, a light fell from the\n"
	.string "sky. It burst above the water into\l"
	.string "two halves. One was bright, the\l"
	.string "other was as black as ink.”$"

CoraliaIsle_WestBeach_Text_BoyAsks:
	tm_de 655
	.string "One, two, three… six. SIX SANDYGAST\n"
	.string "have a shovel on their heads. The\l"
	.string "seventh is crying!\p"
	.string "Without a shovel it isn't a sand\n"
	.string "castle, it says. Only a heap.\p"
	.string "A WINGULL stole it! It flew to the\n"
	.string "beach in the SOUTH. Please get it\l"
	.string "back!$"

CoraliaIsle_WestBeach_Text_BoyWaits:
	tm_de 658
	.string "I'm staying with the little one.\n"
	.string "It's building itself up again and\l"
	.string "again, and then it crumbles.\p"
	.string "The WINGULL with the red shovel\n"
	.string "must be somewhere on the coast!$"

CoraliaIsle_WestBeach_Text_BoyShovel:
	tm_de 657
	.string "The red shovel! You've got it!\n"
	.string "Quick, put it on! No, the other way\l"
	.string "round! Yes!$"

CoraliaIsle_WestBeach_Text_CastleThanks:
	tm_de 661
	.string "{TM_NAME}PALOSSAND: SAAAAND!\p"
	.string "The big castle bows its tower down\n"
	.string "to the ground in front of you. From\l"
	.string "one of its windows trickles\l"
	.string "something soft.$"

CoraliaIsle_WestBeach_Text_SmallOneAsks:
	tm_de 679
	.string "The little SANDYGAST with the red\n"
	.string "shovel hops around your feet. It\l"
	.string "wants to see other beaches!\p"
	.string "Take it with you?$"

CoraliaIsle_WestBeach_Text_SmallOneComes:
	tm_de 680
	.string "SANDYGAST with the red shovel joins\n"
	.string "{PLAYER}!$"

CoraliaIsle_WestBeach_Text_SmallOneStays:
	tm_de 681
	.string "It thinks for a moment and settles\n"
	.string "down next to the big castle. Here\l"
	.string "it's prince, after all!$"

CoraliaIsle_WestBeach_Text_BoyHappy:
	tm_de 656
	.string "The big castle has counted them,\n"
	.string "too. All shovels are there!\p"
	.string "The King of the Beach has knighted\n"
	.string "you. That's what the bow means.$"

CoraliaIsle_WestBeach_Text_LetterHere:
	tm_de 669
	.string "The same wave for three years,\n"
	.string "that's me! What's that? A letter?\l"
	.string "It smells of the open sea!$"

CoraliaIsle_WestBeach_Text_Letter:
	tm_de 668
	.string "“Hey, sandbank! I've met your wave.\n"
	.string "Green, as high as a house, with a\l"
	.string "white beard. It says hello and that\l"
	.string "it's taking the long way round.\p"
	.string "“Stay where you are! JONTE.”$"

CoraliaIsle_WestBeach_Text_LetterThanks:
	tm_de 670
	.string "I KNEW it! Three years, and they\n"
	.string "all laughed at me!\p"
	.string "Now I only have to learn how to\n"
	.string "surf.$"

CoraliaIsle_WestBeach_Text_Palossand:
	tm_de 674
	.string "{TM_NAME}PALOSSAND: Saaaand…\p"
	.string "The big castle bows its tower. It\n"
	.string "seems to be proud of its little\l"
	.string "ones.$"

CoraliaIsle_WestBeach_Text_Sandygast1:
	tm_de 675
	.string "{TM_NAME}SANDYGAST: Gast?\p"
	.string "The little shovel on its head turns\n"
	.string "towards you.$"

CoraliaIsle_WestBeach_Text_Sandygast2:
	tm_de 676
	.string "{TM_NAME}SANDYGAST: Sssandy!\p"
	.string "Don't put your hand into its mouth…$"

CoraliaIsle_WestBeach_Text_Sandygast3:
	tm_de 677
	.string "SANDYGAST trickles a bit of sand\n"
	.string "onto your shoes. It seems to like\l"
	.string "you!$"

CoraliaIsle_WestBeach_Text_Boy:
	tm_de 654
	.string "One, two, three… seven SANDYGAST\n"
	.string "around a huge PALOSSAND!\p"
	.string "They come every summer and play\n"
	.string "“King of the Beach”. They never\l"
	.string "fight anyone. They're guarding the\l"
	.string "castle!$"

CoraliaIsle_WestBeach_Text_Surfer:
	tm_de 682
	.string "The perfect wave? I've been waiting\n"
	.string "for it for three years.\p"
	.string "But look at that sea. There are\n"
	.string "worse places to wait!$"

CoraliaIsle_WestBeach_Text_Fisherman:
	tm_de 667
	.string "Listen to the waves… Shhh…\p"
	.string "There's no better place for fishing\n"
	.string "in all of ETERNIA!$"

CoraliaIsle_WestBeach_Text_Beauty:
	tm_de 649
	.string "When the sun goes down over this\n"
	.string "beach, the sea is on fire. You have\l"
	.string "to see that once!$"

CoraliaIsle_WestBeach_Text_Tuber:
	tm_de 687
	.string "This castle is only made of sand. I\n"
	.string "asked it twice!$"

CoraliaIsle_WestBeach_Text_SignSands:
	tm_de 678
	.string "CASTLE BEACH\p"
	.string "Please don't touch the sand\n"
	.string "castles. Some of them touch back.$"

CoraliaIsle_WestBeach_Text_Boat:
	tm_de 651
	.string "An old rowing boat. A family of\n"
	.string "KRABBY has moved in underneath.\p"
	.string "“Do not disturb!”, somebody has\n"
	.string "carved into the wood.$"

CoraliaIsle_WestBeach_Text_Boards:
	tm_de 650
	.string "Two surfboards. They're still warm\n"
	.string "from the sun.$"

CoraliaIsle_WestBeach_Text_Driftwood:
	tm_de 666
	.string "Driftwood, polished smooth by the\n"
	.string "sea. It has come a long way.$"

CoraliaIsle_WestBeach_Text_Castle:
	tm_de 659
	.string "A real sand castle. It doesn't\n"
	.string "move.\p"
	.string "…Or does it?$"

CoraliaIsle_WestBeach_Text_BottleFound:
	tm_de 652
	.string "A bottle lies in the sand. There's\n"
	.string "a letter inside!$"

CoraliaIsle_WestBeach_Text_BottleLetter:
	tm_de 653
	.string "“To whoever finds this: I'm sailing\n"
	.string "around the world with my LAPRAS. A\l"
	.string "star fell into the sea, right next\l"
	.string "to us!\p"
	.string "“I'm giving you a piece of it. Make\n"
	.string "a wish!”$"
