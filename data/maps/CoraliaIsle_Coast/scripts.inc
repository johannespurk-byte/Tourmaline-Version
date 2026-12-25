CoraliaIsle_Coast_MapScripts::
	.byte 0

CoraliaIsle_Coast_EventScript_Nele::
	trainerbattle_single TRAINER_ISLE_NELE, CoraliaIsle_Coast_Text_NeleIntro, CoraliaIsle_Coast_Text_NeleDefeat
	msgbox CoraliaIsle_Coast_Text_NeleAfter, MSGBOX_AUTOCLOSE
	end

CoraliaIsle_Coast_EventScript_Olaf::
	trainerbattle_single TRAINER_ISLE_OLAF, CoraliaIsle_Coast_Text_OlafIntro, CoraliaIsle_Coast_Text_OlafDefeat
	msgbox CoraliaIsle_Coast_Text_OlafAfter, MSGBOX_AUTOCLOSE
	end

CoraliaIsle_Coast_EventScript_Kai::
	trainerbattle_single TRAINER_ISLE_KAI, CoraliaIsle_Coast_Text_KaiIntro, CoraliaIsle_Coast_Text_KaiDefeat
	msgbox CoraliaIsle_Coast_Text_KaiAfter, MSGBOX_AUTOCLOSE
	end

CoraliaIsle_Coast_EventScript_OldMan::
	msgbox CoraliaIsle_Coast_Text_OldMan, MSGBOX_NPC
	end

CoraliaIsle_Coast_EventScript_Painter::
	msgbox CoraliaIsle_Coast_Text_Painter, MSGBOX_NPC
	end

CoraliaIsle_Coast_EventScript_SignDunes::
	msgbox CoraliaIsle_Coast_Text_SignDunes, MSGBOX_SIGN
	end

CoraliaIsle_Coast_EventScript_SignLighthouse::
	msgbox CoraliaIsle_Coast_Text_SignLighthouse, MSGBOX_SIGN
	end

CoraliaIsle_Coast_EventScript_LighthouseDoor::
	msgbox CoraliaIsle_Coast_Text_LighthouseDoor, MSGBOX_SIGN
	end

CoraliaIsle_Coast_EventScript_TidePool::
	msgbox CoraliaIsle_Coast_Text_TidePool, MSGBOX_SIGN
	end

CoraliaIsle_Coast_EventScript_Boat::
	msgbox CoraliaIsle_Coast_Text_Boat, MSGBOX_SIGN
	end

CoraliaIsle_Coast_Text_NeleIntro:
	tm_de 343
	.string "My swim ring gives me super powers!$"

CoraliaIsle_Coast_Text_NeleDefeat:
	tm_de 342
	.string "It's losing air…$"

CoraliaIsle_Coast_Text_NeleAfter:
	tm_de 341
	.string "AZURILL and I float everywhere.\n"
	.string "Even in the bath tub!$"

CoraliaIsle_Coast_Text_OlafIntro:
	tm_de 346
	.string "Shhh! You're scaring the… Oh well,\n"
	.string "then we'll battle!$"

CoraliaIsle_Coast_Text_OlafDefeat:
	tm_de 345
	.string "And that was my best catch!$"

CoraliaIsle_Coast_Text_OlafAfter:
	tm_de 344
	.string "There's a lake in the woods to the\n"
	.string "north, with quite different fish.\l"
	.string "Its waterfall is so loud that you\l"
	.string "can't hear your rod!$"

CoraliaIsle_Coast_Text_KaiIntro:
	tm_de 339
	.string "I've crossed every sea of ETERNIA!\n"
	.string "Show me what a landlubber can do!$"

CoraliaIsle_Coast_Text_KaiDefeat:
	tm_de 338
	.string "Man overboard!$"

CoraliaIsle_Coast_Text_KaiAfter:
	tm_de 337
	.string "In a storm, this light brought me\n"
	.string "home three times. I bring it\l"
	.string "flowers every year.$"

CoraliaIsle_Coast_Text_OldMan:
	tm_de 347
	.string "When I was young, I had a terrible\n"
	.string "dream here. A dark shadow didn't\l"
	.string "let me go…\p"
	.string "Then a light like the moon came\n"
	.string "over the sea and took the fear\l"
	.string "away.\p"
	.string "It was CRESSELIA! It lost this\n"
	.string "feather, and I've kept it ever\l"
	.string "since.$"

CoraliaIsle_Coast_Text_Painter:
	tm_de 348
	.string "I paint the lighthouse every day.\n"
	.string "It never keeps still!\p"
	.string "…The clouds, I mean.$"

CoraliaIsle_Coast_Text_SignDunes:
	tm_de 349
	.string "LIGHTHOUSE WAY\p"
	.string "WEST: CORALIA ISLE\p"
	.string "EAST: LIGHTHOUSE$"

CoraliaIsle_Coast_Text_SignLighthouse:
	tm_de 350
	.string "CORALIA LIGHTHOUSE\p"
	.string "It shows every sailor the way home.$"

CoraliaIsle_Coast_Text_LighthouseDoor:
	tm_de 340
	.string "It's locked. The lighthouse keeper\n"
	.string "sleeps during the day.$"

CoraliaIsle_Coast_Text_TidePool:
	tm_de 351
	.string "The tide has left a pool between\n"
	.string "the rocks. A tiny STARYU waves at\l"
	.string "you!$"

CoraliaIsle_Coast_Text_Boat:
	tm_de 336
	.string "“SEA FOAM II”\p"
	.string "Whatever happened to SEA FOAM I?$"
