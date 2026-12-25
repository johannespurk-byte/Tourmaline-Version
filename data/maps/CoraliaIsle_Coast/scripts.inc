CoraliaIsle_Coast_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_Coast_OnTransition
	.byte 0

CoraliaIsle_Coast_OnTransition:
	call CoraliaIsle_Coast_EventScript_ShowRivals
	end

CoraliaIsle_Coast_EventScript_ShowRivals::
	call CoraliaIsle_Lab_EventScript_SetRivals
	goto_if_lt VAR_CORALIA_LAB, 3, Common_EventScript_NopReturn
	goto_if_unset FLAG_SYS_POKEMON_GET, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_LINNEA
	return

CoraliaIsle_Coast_EventScript_Linnea::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_LINNEA_BELL, CoraliaIsle_Coast_EventScript_LinneaAfter
	goto_if_defeated TRAINER_ISLE_LINNEA, CoraliaIsle_Coast_EventScript_LinneaGift
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Coast_Text_LinneaAsks, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Coast_EventScript_LinneaLater
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Coast_Text_LinneaBegins, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_MAY, FALSE
	trainerbattle_no_intro TRAINER_ISLE_LINNEA, CoraliaIsle_Coast_Text_LinneaDefeat
	lock
	faceplayer
	setvar VAR_CORALIA_ROUTES, 2
CoraliaIsle_Coast_EventScript_LinneaGift::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Coast_Text_LinneaThanks, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_SOOTHE_BELL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_LINNEA_BELL
CoraliaIsle_Coast_EventScript_LinneaAfter::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Coast_Text_LinneaAfter, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Coast_EventScript_LinneaLater::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Coast_Text_LinneaLater, MSGBOX_DEFAULT
	release
	end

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

CoraliaIsle_Coast_Text_LinneaAsks:
	tm_de 342
	.string "{PLAYER}! Isn't the view beautiful?\n"
	.string "At night, the light goes all the\l"
	.string "way to the horizon.\p"
	.string "My partner and I have been\n"
	.string "practising. Do you want to have a\l"
	.string "battle with us?$"

CoraliaIsle_Coast_Text_LinneaBegins:
	tm_de 343
	.string "Hooray! Let's go, and no hard\n"
	.string "feelings!$"

CoraliaIsle_Coast_Text_LinneaDefeat:
	tm_de 344
	.string "You two really fit together!$"

CoraliaIsle_Coast_Text_LinneaLater:
	tm_de 345
	.string "All right! We're staying here and\n"
	.string "looking at the sea. But don't sneak\l"
	.string "off to MOSSGROVE without our\l"
	.string "battle!$"

CoraliaIsle_Coast_Text_LinneaThanks:
	tm_de 346
	.string "That was fun! My partner is beaming\n"
	.string "all over its face.\p"
	.string "Here, this belongs to you now. If a\n"
	.string "POKéMON wears it, it feels safe\l"
	.string "with you.\p"
	.string "The INLAND PATH starts north of the\n"
	.string "village. It leads to MOSSGROVE. See\l"
	.string "you there!$"

CoraliaIsle_Coast_Text_LinneaAfter:
	tm_de 341
	.string "I don't want to become CHAMPION. I\n"
	.string "want to get to know all the POKéMON\l"
	.string "of ETERNIA!\p"
	.string "CORVIN laughs about it. But he's\n"
	.string "always the first to look into my\l"
	.string "notebook.$"

CoraliaIsle_Coast_Text_NeleIntro:
	tm_de 349
	.string "My swim ring gives me super powers!$"

CoraliaIsle_Coast_Text_NeleDefeat:
	tm_de 348
	.string "It's losing air…$"

CoraliaIsle_Coast_Text_NeleAfter:
	tm_de 347
	.string "AZURILL and I float everywhere.\n"
	.string "Even in the bath tub!$"

CoraliaIsle_Coast_Text_OlafIntro:
	tm_de 352
	.string "Shhh! You're scaring the… Oh well,\n"
	.string "then we'll battle!$"

CoraliaIsle_Coast_Text_OlafDefeat:
	tm_de 351
	.string "And that was my best catch!$"

CoraliaIsle_Coast_Text_OlafAfter:
	tm_de 350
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
	tm_de 353
	.string "When I was young, I had a terrible\n"
	.string "dream here. A giant shadow didn't\l"
	.string "let me go…\p"
	.string "Then a king came over the sea on a\n"
	.string "white steed, and flowers bloomed\l"
	.string "all around him.\p"
	.string "It was CALYREX! He left me this\n"
	.string "blossom. It hasn't withered to this\l"
	.string "day.$"

CoraliaIsle_Coast_Text_Painter:
	tm_de 354
	.string "I paint the lighthouse every day.\n"
	.string "It never keeps still!\p"
	.string "…The clouds, I mean.$"

CoraliaIsle_Coast_Text_SignDunes:
	tm_de 355
	.string "LIGHTHOUSE WAY\p"
	.string "WEST: CORALIA ISLE\p"
	.string "EAST: LIGHTHOUSE$"

CoraliaIsle_Coast_Text_SignLighthouse:
	tm_de 356
	.string "CORALIA LIGHTHOUSE\p"
	.string "It shows every sailor the way home.$"

CoraliaIsle_Coast_Text_LighthouseDoor:
	tm_de 340
	.string "It's locked. The lighthouse keeper\n"
	.string "sleeps during the day.$"

CoraliaIsle_Coast_Text_TidePool:
	tm_de 357
	.string "The tide has left a pool between\n"
	.string "the rocks. A tiny STARYU waves at\l"
	.string "you!$"

CoraliaIsle_Coast_Text_Boat:
	tm_de 336
	.string "“SEA FOAM II”\p"
	.string "Whatever happened to SEA FOAM I?$"
