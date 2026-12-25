Mossgrove_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Mossgrove_OnTransition
	.byte 0

Mossgrove_OnTransition:
	setflag FLAG_VISITED_MOSSGROVE
	call Mossgrove_EventScript_ShowRivals
	end

Mossgrove_EventScript_ShowRivals::
	call CoraliaIsle_Lab_EventScript_SetRivals
	goto_if_lt VAR_CORALIA_LAB, 3, Common_EventScript_NopReturn
	goto_if_unset FLAG_SYS_POKEMON_GET, Common_EventScript_NopReturn
	call_if_not_defeated TRAINER_ISLE_CORVIN_2, Mossgrove_EventScript_CorvinAtEntrance
	call_if_defeated TRAINER_ISLE_CORVIN_2, Mossgrove_EventScript_CorvinAtArena
	return

Mossgrove_EventScript_CorvinAtEntrance::
	clearflag FLAG_TEMP_HIDE_CORVIN
	return

Mossgrove_EventScript_CorvinAtArena::
	clearflag FLAG_TEMP_HIDE_CORVIN_2
	return

@ The whole width of the way: nobody gets past him
Mossgrove_EventScript_CorvinTrigger0::
	lockall
	setvar VAR_0x8008, 0
	goto Mossgrove_EventScript_CorvinStops
	end

Mossgrove_EventScript_CorvinTrigger1::
	lockall
	setvar VAR_0x8008, 1
	goto Mossgrove_EventScript_CorvinStops
	end

Mossgrove_EventScript_CorvinTrigger2::
	lockall
	setvar VAR_0x8008, 2
	goto Mossgrove_EventScript_CorvinStops
	end

Mossgrove_EventScript_CorvinTrigger3::
	lockall
	setvar VAR_0x8008, 3
	goto Mossgrove_EventScript_CorvinStops
	end

Mossgrove_EventScript_CorvinStops::
	playbgm MUS_ENCOUNTER_BRENDAN, FALSE
	applymovement LOCALID_MOSSGROVE_CORVIN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MOSSGROVE_CORVIN, Mossgrove_Movement_M0
	waitmovement 0
	call_if_eq VAR_0x8008, 0, Mossgrove_EventScript_CorvinRow0
	call_if_eq VAR_0x8008, 1, Mossgrove_EventScript_CorvinRow1
	call_if_eq VAR_0x8008, 3, Mossgrove_EventScript_CorvinRow3
	applymovement LOCALID_MOSSGROVE_CORVIN, Mossgrove_Movement_M1
	applymovement LOCALID_PLAYER, Mossgrove_Movement_M2
	waitmovement 0
	goto Mossgrove_EventScript_CorvinFights
	end

Mossgrove_EventScript_CorvinRow0::
	applymovement LOCALID_MOSSGROVE_CORVIN, Mossgrove_Movement_M3
	waitmovement 0
	return

Mossgrove_EventScript_CorvinRow1::
	applymovement LOCALID_MOSSGROVE_CORVIN, Mossgrove_Movement_M4
	waitmovement 0
	return

Mossgrove_EventScript_CorvinRow3::
	applymovement LOCALID_MOSSGROVE_CORVIN, Mossgrove_Movement_M5
	waitmovement 0
	return

Mossgrove_EventScript_Corvin::
	lockall
	applymovement LOCALID_MOSSGROVE_CORVIN, Common_Movement_FacePlayer
	waitmovement 0
Mossgrove_EventScript_CorvinFights::
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_CORVIN_2, Mossgrove_Text_CorvinDefeat
	lockall
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinAfter, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MOSSGROVE_CORVIN
	setflag FLAG_TEMP_HIDE_CORVIN
	clearflag FLAG_TEMP_HIDE_CORVIN_2
	addobject LOCALID_MOSSGROVE_CORVIN_2
	call_if_eq VAR_CORALIA_LAB, 3, Mossgrove_EventScript_CorvinDone
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

Mossgrove_EventScript_CorvinDone::
	setvar VAR_CORALIA_LAB, 4
	return

Mossgrove_EventScript_CorvinArena::
	lock
	faceplayer
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinArena, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MOSSGROVE_CORVIN_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

Mossgrove_Movement_M0:
	walk_left
	walk_left
	step_end

Mossgrove_Movement_M1:
	walk_in_place_faster_left
	step_end

Mossgrove_Movement_M2:
	walk_in_place_faster_right
	step_end

Mossgrove_Movement_M3:
	walk_up
	walk_up
	step_end

Mossgrove_Movement_M4:
	walk_up
	step_end

Mossgrove_Movement_M5:
	walk_down
	step_end

@ The inside of the GYM does not exist yet: the doors are only signs
Mossgrove_EventScript_ArenaDoor::
	lockall
	playse SE_PIN
	msgbox Mossgrove_Text_ArenaDoor, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_EventScript_Berries::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_MOSSGROVE_BERRIES, Mossgrove_EventScript_BerriesTomorrow
	msgbox Mossgrove_Text_Berries, MSGBOX_DEFAULT
	random 3
	call_if_eq VAR_RESULT, 0, Mossgrove_EventScript_Oran
	call_if_eq VAR_RESULT, 1, Mossgrove_EventScript_Pecha
	call_if_eq VAR_RESULT, 2, Mossgrove_EventScript_Leppa
	giveitem VAR_0x8006, 2
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_MOSSGROVE_BERRIES
Mossgrove_EventScript_BerriesTomorrow::
	msgbox Mossgrove_Text_BerriesTomorrow, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_Oran::
	setvar VAR_0x8006, ITEM_ORAN_BERRY
	return

Mossgrove_EventScript_Pecha::
	setvar VAR_0x8006, ITEM_PECHA_BERRY
	return

Mossgrove_EventScript_Leppa::
	setvar VAR_0x8006, ITEM_LEPPA_BERRY
	return

Mossgrove_EventScript_ArenaGuide::
	msgbox Mossgrove_Text_ArenaGuide, MSGBOX_NPC
	end

Mossgrove_EventScript_Boy::
	msgbox Mossgrove_Text_Boy, MSGBOX_NPC
	end

Mossgrove_EventScript_OldMan::
	msgbox Mossgrove_Text_OldMan, MSGBOX_NPC
	end

Mossgrove_EventScript_Woman::
	msgbox Mossgrove_Text_Woman, MSGBOX_NPC
	end

Mossgrove_EventScript_Shroomish::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SHROOMISH, CRY_MODE_NORMAL
	msgbox Mossgrove_Text_Shroomish, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Mossgrove_EventScript_Hoothoot::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_HOOTHOOT, CRY_MODE_NORMAL
	msgbox Mossgrove_Text_Hoothoot, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Mossgrove_EventScript_SignVillage::
	msgbox Mossgrove_Text_SignVillage, MSGBOX_SIGN
	end

Mossgrove_EventScript_SignArena::
	msgbox Mossgrove_Text_SignArena, MSGBOX_SIGN
	end

Mossgrove_EventScript_Well::
	msgbox Mossgrove_Text_Well, MSGBOX_SIGN
	end

Mossgrove_Text_CorvinIntro:
	tm_de 2270
	.string "There you are, {PLAYER}. I've been\n"
	.string "waiting.\p"
	.string "Since the LAB, I've been thinking\n"
	.string "about every single move. This time\l"
	.string "I'm prepared!$"

Mossgrove_Text_CorvinDefeat:
	tm_de 2269
	.string "That… wasn't part of my plan.$"

Mossgrove_Text_CorvinAfter:
	tm_de 2267
	.string "Hmpf. You're getting better. That\n"
	.string "annoys me.\p"
	.string "My grandfather was the LEADER of\n"
	.string "the GYM here. One day, my name will\l"
	.string "be on the sign.\p"
	.string "I'll go and have a look at it now.$"

Mossgrove_Text_CorvinArena:
	tm_de 2268
	.string "Closed. Of all days.\p"
	.string "Then I'll train in the woods until\n"
	.string "it opens. And you'll still be my\l"
	.string "first opponent!$"

Mossgrove_Text_ArenaDoor:
	tm_de 2262
	.string "The door is locked.\p"
	.string "“The GYM LEADER is on a journey.\n"
	.string "The GYM opens when the leaves\l"
	.string "dance!”$"

Mossgrove_Text_ArenaGuide:
	tm_de 2263
	.string "A GYM in the middle of the woods,\n"
	.string "isn't it splendid?\p"
	.string "Unfortunately, it's still closed.\n"
	.string "The LEADER has gone on a journey to\l"
	.string "train. Come back later, once you're\l"
	.string "stronger!$"

Mossgrove_Text_Boy:
	tm_de 2266
	.string "If you call into the well, somebody\n"
	.string "answers!\p"
	.string "…It always says the same as me,\n"
	.string "though.$"

Mossgrove_Text_OldMan:
	tm_de 2272
	.string "Our grandparents built MOSSGROVE\n"
	.string "without cutting down a single\l"
	.string "healthy tree.\p"
	.string "The forest has never forgotten\n"
	.string "that.$"

Mossgrove_Text_Woman:
	tm_de 2277
	.string "Have you been to the herb shop? The\n"
	.string "tea there is bitter, but you'll be\l"
	.string "able to climb trees afterwards!$"

Mossgrove_Text_Berries:
	tm_de 2264
	.string "The forest gives us more berries\n"
	.string "than we can eat. Take some!$"

Mossgrove_Text_BerriesTomorrow:
	tm_de 2265
	.string "New ones will be ripe tomorrow.\n"
	.string "Drop by again!$"

Mossgrove_Text_Shroomish:
	tm_de 2273
	.string "{TM_NAME}SHROOMISH: Shroo…\p"
	.string "It's hiding between the mushrooms.\n"
	.string "It thinks nobody can see it.$"

Mossgrove_Text_Hoothoot:
	tm_de 2271
	.string "{TM_NAME}HOOTHOOT: Hoo-hoot.\p"
	.string "It stands on one leg. Is it asleep?$"

Mossgrove_Text_SignVillage:
	tm_de 2275
	.string "MOSSGROVE\p"
	.string "“The village the trees keep watch\n"
	.string "over.”$"

Mossgrove_Text_SignArena:
	tm_de 2274
	.string "MOSSGROVE GYM\p"
	.string "…A note covers the LEADER's name:\p"
	.string "“Closed until further notice”$"

Mossgrove_Text_Well:
	tm_de 2276
	.string "Cool, clear water. The moss on the\n"
	.string "stones is soft as a pillow.$"
