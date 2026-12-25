Mossgrove_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Mossgrove_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, Mossgrove_OnLoad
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
	goto_if_ge VAR_CORALIA_TRIAL, 4, Mossgrove_EventScript_CorvinArenaOpen
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinArena, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MOSSGROVE_CORVIN_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

Mossgrove_EventScript_CorvinArenaOpen::
	setspeaker SP_NAME_CORVIN
	msgbox Mossgrove_Text_CorvinArenaOpen, MSGBOX_DEFAULT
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


@ The GYM opens after the first totem trial: before, the two cells of its door cannot be entered
Mossgrove_OnLoad:
	call_if_lt VAR_CORALIA_TRIAL, 4, Mossgrove_EventScript_LockArena
	end

Mossgrove_EventScript_LockArena::
	setmetatile 20, 11, 0x2EF, TRUE
	setmetatile 20, 12, 0x2F1, TRUE
	setmetatile 21, 11, 0x2F0, TRUE
	setmetatile 21, 12, 0x2F2, TRUE
	return

Mossgrove_EventScript_ArenaDoor::
	lockall
	goto_if_ge VAR_CORALIA_TRIAL, 4, Mossgrove_EventScript_ArenaDoorOpen
	playse SE_PIN
	msgbox Mossgrove_Text_ArenaDoor, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_EventScript_ArenaDoorOpen::
	msgbox Mossgrove_Text_ArenaDoorOpen, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_EventScript_SignArena::
	lockall
	goto_if_ge VAR_CORALIA_TRIAL, 4, Mossgrove_EventScript_SignArenaOpen
	msgbox Mossgrove_Text_SignArena, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_EventScript_SignArenaOpen::
	msgbox Mossgrove_Text_SignArenaOpen, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_EventScript_ArenaGuide::
	lock
	faceplayer
	goto_if_defeated TRAINER_ISLE_SERICA, Mossgrove_EventScript_ArenaGuideBeaten
	goto_if_ge VAR_CORALIA_TRIAL, 4, Mossgrove_EventScript_ArenaGuideOpen
	msgbox Mossgrove_Text_ArenaGuide, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_ArenaGuideOpen::
	msgbox Mossgrove_Text_ArenaGuideOpen, MSGBOX_DEFAULT
	release
	end

Mossgrove_EventScript_ArenaGuideBeaten::
	msgbox Mossgrove_Text_ArenaGuideBeaten, MSGBOX_DEFAULT
	release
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

Mossgrove_EventScript_SignWoods::
	msgbox Mossgrove_Text_SignWoods, MSGBOX_SIGN
	end

Mossgrove_EventScript_Well::
	msgbox Mossgrove_Text_Well, MSGBOX_SIGN
	end

Mossgrove_Text_LinneaIntro:
	tm_de 2454
	.string "{PLAYER}! You've made it through\n"
	.string "the woods! Isn't it lovely here?\p"
	.string "CORVIN and I made a bet: whoever\n"
	.string "beats you may choose the ice cream!$"

Mossgrove_Text_CorvinWaits:
	tm_de 2447
	.string "I didn't bet. I only said that I'd\n"
	.string "win.$"

Mossgrove_Text_LinneaHeals:
	tm_de 2453
	.string "I'll go first! But your POKéMON\n"
	.string "look tired from the long way. Hold\l"
	.string "still, I'll take care of them!$"

Mossgrove_Text_LinneaReady:
	tm_de 2455
	.string "All fit! Now show us what the two\n"
	.string "of you have learned!$"

Mossgrove_Text_LinneaDefeat:
	tm_de 2451
	.string "Oh! There goes my strawberry ice\n"
	.string "cream!$"

Mossgrove_Text_LinneaAfter:
	tm_de 2450
	.string "Wow, you've become so strong!\n"
	.string "CORVIN, it's your turn. Good luck!$"

Mossgrove_Text_CorvinHeals:
	tm_de 2443
	.string "Wait. I don't want a win against a\n"
	.string "tired team.\p"
	.string "Here, heal your POKéMON first.$"

Mossgrove_Text_CorvinIntro:
	tm_de 2444
	.string "Since the LAB, I've been thinking\n"
	.string "about every single move, {PLAYER}.\l"
	.string "This time I'm prepared!$"

Mossgrove_Text_CorvinDefeat:
	tm_de 2442
	.string "That… wasn't part of my plan.$"

Mossgrove_Text_CorvinAfter:
	tm_de 2439
	.string "Hmpf. You're getting better. That\n"
	.string "annoys me.\p"
	.string "My grandfather was the LEADER of\n"
	.string "the GYM here. One day, my name will\l"
	.string "be on the sign.\p"
	.string "I'll go and have a look at it now.$"

Mossgrove_Text_LinneaVial:
	tm_de 2457
	.string "A bet is a bet! And whoever beats\n"
	.string "us both gets our prize. Remember\l"
	.string "the little bottle from the\l"
	.string "lighthouse?$"

Mossgrove_Text_LinneaVialHow:
	tm_de 2458
	.string "That's a POKéVIAL! Use it from your\n"
	.string "BAG, and your whole team is healthy\l"
	.string "again. Anywhere, and as often as\l"
	.string "you like!$"

Mossgrove_Text_LinneaTalk:
	tm_de 2456
	.string "Now have a good look around\n"
	.string "MOSSGROVE! You should talk to\l"
	.string "EVERYBODY here. The people know a\l"
	.string "lot, and some of them even have\l"
	.string "presents!$"

Mossgrove_Text_CorvinTalk:
	tm_de 2445
	.string "Go into the houses, too. Especially\n"
	.string "into the one in the far SOUTH EAST.\p"
	.string "Somebody called SILVAN lives there.\n"
	.string "He knows about POKéMON that are\l"
	.string "stronger than all the others.$"

Mossgrove_Text_CorvinVial:
	tm_de 2446
	.string "You again. LINNEA left something\n"
	.string "for you, and I'm supposed to hand\l"
	.string "it over: a POKéVIAL. It heals your\l"
	.string "whole team, as often as you like.$"

Mossgrove_Text_LinneaGoodbye:
	tm_de 2452
	.string "Then {PLAYER} gets to choose the\n"
	.string "ice cream!\p"
	.string "I'll run back to the lighthouse, I\n"
	.string "want to see the sunset. But first,\l"
	.string "let me heal your POKéMON once more!$"

Mossgrove_Text_CorvinArenaOpen:
	tm_de 2441
	.string "SERICA is back. She once learned\n"
	.string "everything from my grandfather.\p"
	.string "I'm not going in until my team is\n"
	.string "perfect. You go first. Then I'll at\l"
	.string "least know what to look out for!$"

Mossgrove_Text_CorvinArena:
	tm_de 2440
	.string "Closed. Of all days.\p"
	.string "Then I'll train in the woods until\n"
	.string "it opens. And you'll still be my\l"
	.string "first opponent!$"

Mossgrove_Text_Tangela:
	tm_de 2466
	.string "TANGELA: Tangel!\p"
	.string "Their vines are knotted across the\n"
	.string "whole way. Nobody gets through\l"
	.string "here!\p"
	.string "A note hangs on them: “Trial\n"
	.string "closed. Please see SILVAN first, in\l"
	.string "the house in the SOUTH EAST.”$"

Mossgrove_Text_SignWoods:
	tm_de 2464
	.string "EAST: BLOSSOM WOODS\p"
	.string "Place of the totem trial. Only with\n"
	.string "SILVAN's permission!$"

Mossgrove_Text_Sister:
	tm_de 2465
	.string "SILVAN talks to plants. And the\n"
	.string "plants answer him!\p"
	.string "He lives in the house in the SOUTH\n"
	.string "EAST, right at the edge of the\l"
	.string "woods.$"

Mossgrove_Text_Father:
	tm_de 2448
	.string "I look after the GYM's garden.\n"
	.string "Every morning there are new webs\l"
	.string "between the flowers. With dew on\l"
	.string "them, they look like jewellery!$"

Mossgrove_Text_ArenaDoor:
	tm_de 2431
	.string "The door is locked. Fine threads of\n"
	.string "silk hang across it.\p"
	.string "“SERICA is on a journey. The GYM\n"
	.string "opens when LILLIGANT dances again!”$"

Mossgrove_Text_ArenaDoorOpen:
	tm_de 2432
	.string "The door is open!$"

Mossgrove_Text_SignArena:
	tm_de 2461
	.string "MOSSGROVE GYM\p"
	.string "LEADER: SERICA\p"
	.string "…There's a note on it:\p"
	.string "“Closed until the TRIAL OF THE\n"
	.string "GRASS has been passed.”$"

Mossgrove_Text_SignArenaOpen:
	tm_de 2462
	.string "MOSSGROVE GYM\p"
	.string "LEADER: SERICA\p"
	.string "“She who holds the threads.”$"

Mossgrove_Text_ArenaGuide:
	tm_de 2433
	.string "A GYM in the middle of the woods,\n"
	.string "isn't it splendid?\p"
	.string "Unfortunately, it's still closed.\n"
	.string "SERICA, the LEADER, will only be\l"
	.string "back when somebody has passed the\l"
	.string "trial in the BLOSSOM WOODS. SILVAN\l"
	.string "knows more about it, his house is\l"
	.string "in the south east.$"

Mossgrove_Text_ArenaGuideOpen:
	tm_de 2435
	.string "She's back! SERICA came home this\n"
	.string "morning, and the first thing she\l"
	.string "did was to hang up new webs.\p"
	.string "Go in, the GYM is open!$"

Mossgrove_Text_ArenaGuideBeaten:
	tm_de 2434
	.string "You're wearing the SILK BADGE!\n"
	.string "You're the first one in years.\l"
	.string "MOSSGROVE is proud of you!$"

Mossgrove_Text_Boy:
	tm_de 2438
	.string "If you call into the well, somebody\n"
	.string "answers!\p"
	.string "…It always says the same as me,\n"
	.string "though.$"

Mossgrove_Text_OldMan:
	tm_de 2459
	.string "Our grandparents built MOSSGROVE\n"
	.string "without cutting down a single\l"
	.string "healthy tree.\p"
	.string "The forest has never forgotten\n"
	.string "that.$"

Mossgrove_Text_Woman:
	tm_de 2468
	.string "Have you been to the herb shop? The\n"
	.string "tea there is bitter, but you'll be\l"
	.string "able to climb trees afterwards!$"

Mossgrove_Text_Berries:
	tm_de 2436
	.string "The forest gives us more berries\n"
	.string "than we can eat. Take some!$"

Mossgrove_Text_BerriesTomorrow:
	tm_de 2437
	.string "New ones will be ripe tomorrow.\n"
	.string "Drop by again!$"

Mossgrove_Text_Shroomish:
	tm_de 2460
	.string "{TM_NAME}SHROOMISH: Shroo…\p"
	.string "It's hiding between the mushrooms.\n"
	.string "It thinks nobody can see it.$"

Mossgrove_Text_Hoothoot:
	tm_de 2449
	.string "{TM_NAME}HOOTHOOT: Hoo-hoot.\p"
	.string "It stands on one leg. Is it asleep?$"

Mossgrove_Text_SignVillage:
	tm_de 2463
	.string "MOSSGROVE\p"
	.string "“The village the trees keep watch\n"
	.string "over.”$"

Mossgrove_Text_Well:
	tm_de 2467
	.string "Cool, clear water. The moss on the\n"
	.string "stones is soft as a pillow.$"
