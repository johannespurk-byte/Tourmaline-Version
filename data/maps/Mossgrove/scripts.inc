Mossgrove_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Mossgrove_OnTransition
	.byte 0

Mossgrove_OnTransition:
	setflag FLAG_VISITED_MOSSGROVE
	call Mossgrove_EventScript_ShowRivals
	call_if_ge VAR_CORALIA_TRIAL, 1, Mossgrove_EventScript_OpenWoods
	end

Mossgrove_EventScript_ShowRivals::
	call CoraliaIsle_Lab_EventScript_SetRivals
	goto_if_lt VAR_CORALIA_LAB, 3, Common_EventScript_NopReturn
	goto_if_unset FLAG_SYS_POKEMON_GET, Common_EventScript_NopReturn
	call_if_not_defeated TRAINER_ISLE_CORVIN_2, Mossgrove_EventScript_RivalsAtEntrance
	call_if_defeated TRAINER_ISLE_CORVIN_2, Mossgrove_EventScript_CorvinAtArena
	return

Mossgrove_EventScript_RivalsAtEntrance::
	clearflag FLAG_TEMP_HIDE_CORVIN
	clearflag FLAG_TEMP_HIDE_LINNEA
	return

Mossgrove_EventScript_CorvinAtArena::
	clearflag FLAG_TEMP_HIDE_CORVIN_2
	return

@ The whole width of the way: nobody gets past them

Mossgrove_EventScript_RivalsTrigger0::
	lockall
	setvar VAR_0x8008, 0
	goto Mossgrove_EventScript_RivalsStop
	end

Mossgrove_EventScript_RivalsTrigger1::
	lockall
	setvar VAR_0x8008, 1
	goto Mossgrove_EventScript_RivalsStop
	end

Mossgrove_EventScript_RivalsTrigger2::
	lockall
	setvar VAR_0x8008, 2
	goto Mossgrove_EventScript_RivalsStop
	end

Mossgrove_EventScript_RivalsTrigger3::
	lockall
	setvar VAR_0x8008, 3
	goto Mossgrove_EventScript_RivalsStop
	end

Mossgrove_EventScript_RivalsTrigger4::
	lockall
	setvar VAR_0x8008, 4
	goto Mossgrove_EventScript_RivalsStop
	end

Mossgrove_EventScript_RivalsTrigger5::
	lockall
	setvar VAR_0x8008, 5
	goto Mossgrove_EventScript_RivalsStop
	end

Mossgrove_EventScript_RivalsStop::
	playse SE_PIN
	applymovement LOCALID_MOSSGROVE_LINNEA, Common_Movement_ExclamationMark
	applymovement LOCALID_MOSSGROVE_CORVIN, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_ENCOUNTER_MAY, FALSE
	call_if_eq VAR_0x8008, 0, Mossgrove_EventScript_RivalsRow0
	call_if_eq VAR_0x8008, 1, Mossgrove_EventScript_RivalsRow1
	call_if_eq VAR_0x8008, 2, Mossgrove_EventScript_RivalsRow2
	call_if_eq VAR_0x8008, 3, Mossgrove_EventScript_RivalsRow3
	call_if_eq VAR_0x8008, 4, Mossgrove_EventScript_RivalsRow4
	call_if_eq VAR_0x8008, 5, Mossgrove_EventScript_RivalsRow5
	applymovement LOCALID_MOSSGROVE_LINNEA, Mossgrove_Movement_M6
	applymovement LOCALID_MOSSGROVE_CORVIN, Mossgrove_Movement_M7
	waitmovement 0
	call_if_not_defeated TRAINER_ISLE_LINNEA_2, Mossgrove_EventScript_LinneaFights
	applymovement LOCALID_MOSSGROVE_LINNEA, Mossgrove_Movement_M8
	applymovement LOCALID_MOSSGROVE_CORVIN, Mossgrove_Movement_M9
	waitmovement 0
	goto Mossgrove_EventScript_CorvinFights
	end

Mossgrove_EventScript_RivalsRow0::
	applymovement LOCALID_PLAYER, Mossgrove_Movement_M0
	return

Mossgrove_EventScript_RivalsRow1::
	applymovement LOCALID_PLAYER, Mossgrove_Movement_M1
	return

Mossgrove_EventScript_RivalsRow2::
	applymovement LOCALID_PLAYER, Mossgrove_Movement_M2
	return

Mossgrove_EventScript_RivalsRow3::
	applymovement LOCALID_PLAYER, Mossgrove_Movement_M3
	return

Mossgrove_EventScript_RivalsRow4::
	applymovement LOCALID_PLAYER, Mossgrove_Movement_M4
	return

Mossgrove_EventScript_RivalsRow5::
	applymovement LOCALID_PLAYER, Mossgrove_Movement_M5
	return

Mossgrove_EventScript_LinneaFights::
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaIntro, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinWaits, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaHeals, MSGBOX_DEFAULT
	closemessage
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaReady, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_LINNEA_2, Mossgrove_Text_LinneaDefeat
	lockall
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaAfter, MSGBOX_DEFAULT
	closemessage
	return

@ In games from the time before the laboratory, the two wait here but do not stop anybody
Mossgrove_EventScript_Rivals::
	lockall
	applymovement LOCALID_MOSSGROVE_LINNEA, Common_Movement_FacePlayer
	applymovement LOCALID_MOSSGROVE_CORVIN, Common_Movement_FacePlayer
	waitmovement 0
	call_if_not_defeated TRAINER_ISLE_LINNEA_2, Mossgrove_EventScript_LinneaFights
Mossgrove_EventScript_CorvinFights::
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinHeals, MSGBOX_DEFAULT
	closemessage
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	playbgm MUS_ENCOUNTER_BRENDAN, FALSE
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_CORVIN_2, Mossgrove_Text_CorvinDefeat
	lockall
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinAfter, MSGBOX_DEFAULT
	call_if_unset FLAG_RECEIVED_POKE_VIAL, Mossgrove_EventScript_GiveVial
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaTalk, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinTalk, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaGoodbye, MSGBOX_DEFAULT
	closemessage
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MOSSGROVE_LINNEA
	removeobject LOCALID_MOSSGROVE_CORVIN
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_CORVIN
	clearflag FLAG_TEMP_HIDE_CORVIN_2
	addobject LOCALID_MOSSGROVE_CORVIN_2
	call_if_eq VAR_CORALIA_LAB, 3, Mossgrove_EventScript_RivalsDone
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

Mossgrove_EventScript_RivalsDone::
	setvar VAR_CORALIA_LAB, 4
	return

@ the prize for the victory
Mossgrove_EventScript_GiveVial::
	checkitem ITEM_POKE_VIAL
	goto_if_eq VAR_RESULT, TRUE, Mossgrove_EventScript_HasVial
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaVial, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_POKE_VIAL
	closemessage
	setspeaker SP_NAME_LINNEA
	msgbox Mossgrove_Text_LinneaVialHow, MSGBOX_DEFAULT
Mossgrove_EventScript_HasVial::
	setflag FLAG_RECEIVED_POKE_VIAL
	return

@ for games in which the two were beaten before they had the prize
Mossgrove_EventScript_CorvinGivesVial::
	checkitem ITEM_POKE_VIAL
	goto_if_eq VAR_RESULT, TRUE, Mossgrove_EventScript_HasVial
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinVial, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_POKE_VIAL
	closemessage
	setflag FLAG_RECEIVED_POKE_VIAL
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinTalk, MSGBOX_DEFAULT
	return

Mossgrove_EventScript_CorvinArena::
	lock
	faceplayer
	call_if_unset FLAG_RECEIVED_POKE_VIAL, Mossgrove_EventScript_CorvinGivesVial
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinArena, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MOSSGROVE_CORVIN_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

Mossgrove_Movement_M0:
	walk_down
	walk_down
	walk_right
	step_end

Mossgrove_Movement_M1:
	walk_down
	walk_right
	step_end

Mossgrove_Movement_M2:
	walk_right
	step_end

Mossgrove_Movement_M3:
	walk_up
	walk_right
	step_end

Mossgrove_Movement_M4:
	walk_up
	walk_up
	walk_right
	step_end

Mossgrove_Movement_M5:
	walk_up
	walk_up
	walk_up
	walk_right
	step_end

Mossgrove_Movement_M6:
	walk_left
	walk_left
	walk_left
	step_end

Mossgrove_Movement_M7:
	walk_left
	walk_left
	walk_left
	step_end

Mossgrove_Movement_M8:
	walk_up
	walk_in_place_faster_down
	step_end

Mossgrove_Movement_M9:
	walk_up
	walk_left
	step_end

@ The woods in the east: two TANGELA of SILVAN block the way until he has been beaten
Mossgrove_EventScript_Tangela::
	lockall
	playmoncry SPECIES_TANGELA, CRY_MODE_NORMAL
	msgbox Mossgrove_Text_Tangela, MSGBOX_DEFAULT
	waitmoncry
	releaseall
	end

Mossgrove_EventScript_OpenWoods::
	setflag FLAG_TEMP_HIDE_TANGELA
	return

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

Mossgrove_EventScript_Sister::
	msgbox Mossgrove_Text_Sister, MSGBOX_NPC
	end

Mossgrove_EventScript_Father::
	msgbox Mossgrove_Text_Father, MSGBOX_NPC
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

Mossgrove_EventScript_SignWoods::
	msgbox Mossgrove_Text_SignWoods, MSGBOX_SIGN
	end

Mossgrove_EventScript_Well::
	msgbox Mossgrove_Text_Well, MSGBOX_SIGN
	end

Mossgrove_Text_LinneaIntro:
	tm_de 2318
	.string "{PLAYER}! You've made it through\n"
	.string "the woods! Isn't it lovely here?\p"
	.string "CORVIN and I made a bet: whoever\n"
	.string "beats you may choose the ice cream!$"

Mossgrove_Text_CorvinWaits:
	tm_de 2311
	.string "I didn't bet. I only said that I'd\n"
	.string "win.$"

Mossgrove_Text_LinneaHeals:
	tm_de 2317
	.string "I'll go first! But your POKéMON\n"
	.string "look tired from the long way. Hold\l"
	.string "still, I'll take care of them!$"

Mossgrove_Text_LinneaReady:
	tm_de 2319
	.string "All fit! Now show us what the two\n"
	.string "of you have learned!$"

Mossgrove_Text_LinneaDefeat:
	tm_de 2315
	.string "Oh! There goes my strawberry ice\n"
	.string "cream!$"

Mossgrove_Text_LinneaAfter:
	tm_de 2314
	.string "Wow, you've become so strong!\n"
	.string "CORVIN, it's your turn. Good luck!$"

Mossgrove_Text_CorvinHeals:
	tm_de 2307
	.string "Wait. I don't want a win against a\n"
	.string "tired team.\p"
	.string "Here, heal your POKéMON first.$"

Mossgrove_Text_CorvinIntro:
	tm_de 2308
	.string "Since the LAB, I've been thinking\n"
	.string "about every single move, {PLAYER}.\l"
	.string "This time I'm prepared!$"

Mossgrove_Text_CorvinDefeat:
	tm_de 2306
	.string "That… wasn't part of my plan.$"

Mossgrove_Text_CorvinAfter:
	tm_de 2304
	.string "Hmpf. You're getting better. That\n"
	.string "annoys me.\p"
	.string "My grandfather was the LEADER of\n"
	.string "the GYM here. One day, my name will\l"
	.string "be on the sign.\p"
	.string "I'll go and have a look at it now.$"

Mossgrove_Text_LinneaVial:
	tm_de 2321
	.string "A bet is a bet! And whoever beats\n"
	.string "us both gets our prize. We found it\l"
	.string "together, down at the lighthouse!$"

Mossgrove_Text_LinneaVialHow:
	tm_de 2322
	.string "That's a POKéVIAL! Use it from your\n"
	.string "BAG, and your whole team is healthy\l"
	.string "again. Anywhere, and as often as\l"
	.string "you like!$"

Mossgrove_Text_LinneaTalk:
	tm_de 2320
	.string "Now have a good look around\n"
	.string "MOSSGROVE! You should talk to\l"
	.string "EVERYBODY here. The people know a\l"
	.string "lot, and some of them even have\l"
	.string "presents!$"

Mossgrove_Text_CorvinTalk:
	tm_de 2309
	.string "Go into the houses, too. Especially\n"
	.string "into the one in the far SOUTH EAST.\p"
	.string "Somebody called SILVAN lives there.\n"
	.string "He knows about POKéMON that are\l"
	.string "stronger than all the others.$"

Mossgrove_Text_CorvinVial:
	tm_de 2310
	.string "You again. LINNEA left something\n"
	.string "for you, and I'm supposed to hand\l"
	.string "it over: a POKéVIAL. It heals your\l"
	.string "whole team, as often as you like.$"

Mossgrove_Text_LinneaGoodbye:
	tm_de 2316
	.string "Then {PLAYER} gets to choose the\n"
	.string "ice cream!\p"
	.string "I'll run back to the lighthouse, I\n"
	.string "want to see the sunset. But first,\l"
	.string "let me heal your POKéMON once more!$"

Mossgrove_Text_CorvinArena:
	tm_de 2305
	.string "Closed. Of all days.\p"
	.string "Then I'll train in the woods until\n"
	.string "it opens. And you'll still be my\l"
	.string "first opponent!$"

Mossgrove_Text_Tangela:
	tm_de 2329
	.string "TANGELA: Tangel!\p"
	.string "Their vines are knotted across the\n"
	.string "whole way. Nobody gets through\l"
	.string "here!\p"
	.string "A note hangs on them: “Trial\n"
	.string "closed. Please see SILVAN first, in\l"
	.string "the house in the SOUTH EAST.”$"

Mossgrove_Text_SignWoods:
	tm_de 2327
	.string "EAST: BLOSSOM WOODS\p"
	.string "Place of the totem trial. Only with\n"
	.string "SILVAN's permission!$"

Mossgrove_Text_Sister:
	tm_de 2328
	.string "SILVAN talks to plants. And the\n"
	.string "plants answer him!\p"
	.string "He lives in the house in the SOUTH\n"
	.string "EAST, right at the edge of the\l"
	.string "woods.$"

Mossgrove_Text_Father:
	tm_de 2312
	.string "I look after the GYM's garden until\n"
	.string "it opens again. The plants are\l"
	.string "getting a bit… lively.$"

Mossgrove_Text_ArenaDoor:
	tm_de 2299
	.string "The door is locked.\p"
	.string "“The GYM LEADER is on a journey.\n"
	.string "The GYM opens when the leaves\l"
	.string "dance!”$"

Mossgrove_Text_ArenaGuide:
	tm_de 2300
	.string "A GYM in the middle of the woods,\n"
	.string "isn't it splendid?\p"
	.string "Unfortunately, it's still closed.\n"
	.string "The LEADER has gone on a journey to\l"
	.string "train. Come back later, once you're\l"
	.string "stronger!$"

Mossgrove_Text_Boy:
	tm_de 2303
	.string "If you call into the well, somebody\n"
	.string "answers!\p"
	.string "…It always says the same as me,\n"
	.string "though.$"

Mossgrove_Text_OldMan:
	tm_de 2323
	.string "Our grandparents built MOSSGROVE\n"
	.string "without cutting down a single\l"
	.string "healthy tree.\p"
	.string "The forest has never forgotten\n"
	.string "that.$"

Mossgrove_Text_Woman:
	tm_de 2331
	.string "Have you been to the herb shop? The\n"
	.string "tea there is bitter, but you'll be\l"
	.string "able to climb trees afterwards!$"

Mossgrove_Text_Berries:
	tm_de 2301
	.string "The forest gives us more berries\n"
	.string "than we can eat. Take some!$"

Mossgrove_Text_BerriesTomorrow:
	tm_de 2302
	.string "New ones will be ripe tomorrow.\n"
	.string "Drop by again!$"

Mossgrove_Text_Shroomish:
	tm_de 2324
	.string "{TM_NAME}SHROOMISH: Shroo…\p"
	.string "It's hiding between the mushrooms.\n"
	.string "It thinks nobody can see it.$"

Mossgrove_Text_Hoothoot:
	tm_de 2313
	.string "{TM_NAME}HOOTHOOT: Hoo-hoot.\p"
	.string "It stands on one leg. Is it asleep?$"

Mossgrove_Text_SignVillage:
	tm_de 2326
	.string "MOSSGROVE\p"
	.string "“The village the trees keep watch\n"
	.string "over.”$"

Mossgrove_Text_SignArena:
	tm_de 2325
	.string "MOSSGROVE GYM\p"
	.string "…A note covers the LEADER's name:\p"
	.string "“Closed until further notice”$"

Mossgrove_Text_Well:
	tm_de 2330
	.string "Cool, clear water. The moss on the\n"
	.string "stones is soft as a pillow.$"
