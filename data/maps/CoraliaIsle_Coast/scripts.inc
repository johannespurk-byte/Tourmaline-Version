CoraliaIsle_Coast_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_Coast_OnTransition
	.byte 0

CoraliaIsle_Coast_OnTransition:
	setflag FLAG_TEMP_HIDE_LICHT
	call CoraliaIsle_Coast_EventScript_ShowRivals
	end

CoraliaIsle_Coast_EventScript_ShowRivals::
	call CoraliaIsle_Lab_EventScript_SetRivals
	call_if_ge VAR_CORALIA_LIGHT, 7, CoraliaIsle_Coast_EventScript_ShowLicht
	goto_if_ne VAR_CORALIA_LIGHT, 0, Common_EventScript_NopReturn
	goto_if_unset FLAG_SYS_POKEMON_GET, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_LINNEA
	return

CoraliaIsle_Coast_EventScript_ShowLicht::
	clearflag FLAG_TEMP_HIDE_LICHT
	return

CoraliaIsle_Coast_EventScript_Linnea::
	lock
	faceplayer
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Coast_Text_LinneaWaits, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_COAST_LINNEA, CoraliaIsle_Coast_Movement_M0
	waitmovement 0
	delay 20
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Coast_Text_LinneaKnocked, MSGBOX_DEFAULT
	closemessage
	playse SE_THUNDER
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 5
	special ShakeCamera
	waitstate
	playmoncry SPECIES_VOLBEAT, CRY_MODE_NORMAL
	applymovement LOCALID_COAST_LINNEA, Common_Movement_ExclamationMark
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	waitmoncry
	applymovement LOCALID_COAST_LINNEA, Common_Movement_FacePlayer
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Coast_Text_LinneaNoise, MSGBOX_DEFAULT
	closemessage
	playse SE_DOOR
	applymovement LOCALID_COAST_LINNEA, CoraliaIsle_Coast_Movement_M1
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_COAST_LINNEA
	setflag FLAG_TEMP_HIDE_LINNEA
	setvar VAR_CORALIA_LIGHT, 1
	releaseall
	end

CoraliaIsle_Coast_EventScript_Licht::
	msgbox CoraliaIsle_Coast_Text_Licht, MSGBOX_NPC
	end

CoraliaIsle_Coast_EventScript_OldMan::
	lock
	faceplayer
	goto_if_ge VAR_CORALIA_LIGHT, 7, CoraliaIsle_Coast_EventScript_OldManAfter
	msgbox CoraliaIsle_Coast_Text_OldMan, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Coast_EventScript_OldManAfter::
	msgbox CoraliaIsle_Coast_Text_OldManAfter, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Coast_EventScript_Painter::
	lock
	faceplayer
	goto_if_ge VAR_CORALIA_LIGHT, 7, CoraliaIsle_Coast_EventScript_PainterAfter
	goto_if_eq VAR_CORALIA_LIGHT, 0, CoraliaIsle_Coast_EventScript_PainterBefore
	goto_if_ge VAR_CORALIA_LIGHT, 5, CoraliaIsle_Coast_EventScript_PainterAfter
CoraliaIsle_Coast_EventScript_PainterBefore::
	msgbox CoraliaIsle_Coast_Text_Painter, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_Coast_EventScript_PainterAfter::
	msgbox CoraliaIsle_Coast_Text_PainterAfter, MSGBOX_DEFAULT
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

CoraliaIsle_Coast_Movement_M0:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Coast_Movement_M1:
	walk_up
	step_end

CoraliaIsle_Coast_EventScript_SignDunes::
	msgbox CoraliaIsle_Coast_Text_SignDunes, MSGBOX_SIGN
	end

CoraliaIsle_Coast_EventScript_SignLighthouse::
	msgbox CoraliaIsle_Coast_Text_SignLighthouse, MSGBOX_SIGN
	end

CoraliaIsle_Coast_EventScript_TidePool::
	msgbox CoraliaIsle_Coast_Text_TidePool, MSGBOX_SIGN
	end

CoraliaIsle_Coast_EventScript_Boat::
	msgbox CoraliaIsle_Coast_Text_Boat, MSGBOX_SIGN
	end

CoraliaIsle_Coast_Text_LinneaWaits:
	tm_de 343
	.string "{PLAYER}! Finally! I actually\n"
	.string "wanted to have our battle here,\l"
	.string "with a view of the sea…\p"
	.string "But look up there! The light is on.\n"
	.string "In broad daylight!\p"
	.string "And it's all violet.$"

CoraliaIsle_Coast_Text_LinneaKnocked:
	tm_de 341
	.string "I've knocked three times. OLE, the\n"
	.string "keeper, doesn't answer. And his\l"
	.string "door is never locked at this time\l"
	.string "of day.$"

CoraliaIsle_Coast_Text_LinneaNoise:
	tm_de 342
	.string "Did you hear that? It came from\n"
	.string "inside!\p"
	.string "The lock has sprung open! Come on,\n"
	.string "let's have a look. Together, okay?$"

CoraliaIsle_Coast_Text_Licht:
	tm_de 340
	.string "What a wonderful light! Pure and\n"
	.string "golden, just as it should be.\p"
	.string "You drove the darkness away? Then\n"
	.string "you're on the right side.\p"
	.string "Remember our name: TEAM LICHT. One\n"
	.string "day, there will be no more night at\l"
	.string "all!$"

CoraliaIsle_Coast_Text_OldManAfter:
	tm_de 351
	.string "The shadow was here again, wasn't\n"
	.string "it? I felt it.\p"
	.string "But look: this morning, a second\n"
	.string "blossom lay beside mine. He is\l"
	.string "still watching over us!$"

CoraliaIsle_Coast_Text_PainterAfter:
	tm_de 353
	.string "First violet, then golden! I've\n"
	.string "used up all my paint!\p"
	.string "…It's the best picture I've ever\n"
	.string "painted.$"

CoraliaIsle_Coast_Text_NeleIntro:
	tm_de 346
	.string "My swim ring gives me super powers!$"

CoraliaIsle_Coast_Text_NeleDefeat:
	tm_de 345
	.string "It's losing air…$"

CoraliaIsle_Coast_Text_NeleAfter:
	tm_de 344
	.string "AZURILL and I float everywhere.\n"
	.string "Even in the bath tub!$"

CoraliaIsle_Coast_Text_OlafIntro:
	tm_de 349
	.string "Shhh! You're scaring the… Oh well,\n"
	.string "then we'll battle!$"

CoraliaIsle_Coast_Text_OlafDefeat:
	tm_de 348
	.string "And that was my best catch!$"

CoraliaIsle_Coast_Text_OlafAfter:
	tm_de 347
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
	tm_de 350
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
	tm_de 352
	.string "I paint the lighthouse every day.\n"
	.string "It never keeps still!\p"
	.string "…The clouds, I mean.$"

CoraliaIsle_Coast_Text_SignDunes:
	tm_de 354
	.string "LIGHTHOUSE WAY\p"
	.string "WEST: CORALIA ISLE\p"
	.string "EAST: LIGHTHOUSE$"

CoraliaIsle_Coast_Text_SignLighthouse:
	tm_de 355
	.string "CORALIA LIGHTHOUSE\p"
	.string "It shows every sailor the way home.$"

CoraliaIsle_Coast_Text_TidePool:
	tm_de 356
	.string "The tide has left a pool between\n"
	.string "the rocks. A tiny STARYU waves at\l"
	.string "you!$"

CoraliaIsle_Coast_Text_Boat:
	tm_de 336
	.string "“SEA FOAM II”\p"
	.string "Whatever happened to SEA FOAM I?$"
