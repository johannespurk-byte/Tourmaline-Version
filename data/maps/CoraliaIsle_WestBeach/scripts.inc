CoraliaIsle_WestBeach_MapScripts::
	.byte 0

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

CoraliaIsle_WestBeach_EventScript_Boy::
	msgbox CoraliaIsle_WestBeach_Text_Boy, MSGBOX_NPC
	end

CoraliaIsle_WestBeach_EventScript_Surfer::
	msgbox CoraliaIsle_WestBeach_Text_Surfer, MSGBOX_NPC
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

CoraliaIsle_WestBeach_Text_Palossand:
	tm_de 552
	.string "{TM_NAME}PALOSSAND: Saaaand…\p"
	.string "The big castle bows its tower. It\n"
	.string "seems to be proud of its little\l"
	.string "ones.$"

CoraliaIsle_WestBeach_Text_Sandygast1:
	tm_de 553
	.string "{TM_NAME}SANDYGAST: Gast?\p"
	.string "The little shovel on its head turns\n"
	.string "towards you.$"

CoraliaIsle_WestBeach_Text_Sandygast2:
	tm_de 554
	.string "{TM_NAME}SANDYGAST: Sssandy!\p"
	.string "Don't put your hand into its mouth…$"

CoraliaIsle_WestBeach_Text_Sandygast3:
	tm_de 555
	.string "SANDYGAST trickles a bit of sand\n"
	.string "onto your shoes. It seems to like\l"
	.string "you!$"

CoraliaIsle_WestBeach_Text_Boy:
	tm_de 548
	.string "One, two, three… seven SANDYGAST\n"
	.string "around a huge PALOSSAND!\p"
	.string "They come every summer and play\n"
	.string "“King of the Beach”. They never\l"
	.string "fight anyone. They're guarding the\l"
	.string "castle!$"

CoraliaIsle_WestBeach_Text_Surfer:
	tm_de 557
	.string "The perfect wave? I've been waiting\n"
	.string "for it for three years.\p"
	.string "But look at that sea. There are\n"
	.string "worse places to wait!$"

CoraliaIsle_WestBeach_Text_Fisherman:
	tm_de 551
	.string "Listen to the waves… Shhh…\p"
	.string "There's no better place for fishing\n"
	.string "in all of ETERNIA!$"

CoraliaIsle_WestBeach_Text_Beauty:
	tm_de 543
	.string "When the sun goes down over this\n"
	.string "beach, the sea is on fire. You have\l"
	.string "to see that once!$"

CoraliaIsle_WestBeach_Text_Tuber:
	tm_de 558
	.string "This castle is only made of sand. I\n"
	.string "asked it twice!$"

CoraliaIsle_WestBeach_Text_SignSands:
	tm_de 556
	.string "CASTLE BEACH\p"
	.string "Please don't touch the sand\n"
	.string "castles. Some of them touch back.$"

CoraliaIsle_WestBeach_Text_Boat:
	tm_de 545
	.string "An old rowing boat. A family of\n"
	.string "KRABBY has moved in underneath.\p"
	.string "“Do not disturb!”, somebody has\n"
	.string "carved into the wood.$"

CoraliaIsle_WestBeach_Text_Boards:
	tm_de 544
	.string "Two surfboards. They're still warm\n"
	.string "from the sun.$"

CoraliaIsle_WestBeach_Text_Driftwood:
	tm_de 550
	.string "Driftwood, polished smooth by the\n"
	.string "sea. It has come a long way.$"

CoraliaIsle_WestBeach_Text_Castle:
	tm_de 549
	.string "A real sand castle. It doesn't\n"
	.string "move.\p"
	.string "…Or does it?$"

CoraliaIsle_WestBeach_Text_BottleFound:
	tm_de 546
	.string "A bottle lies in the sand. There's\n"
	.string "a letter inside!$"

CoraliaIsle_WestBeach_Text_BottleLetter:
	tm_de 547
	.string "“To whoever finds this: I'm sailing\n"
	.string "around the world with my LAPRAS. A\l"
	.string "star fell into the sea, right next\l"
	.string "to us!\p"
	.string "“I'm giving you a piece of it. Make\n"
	.string "a wish!”$"
