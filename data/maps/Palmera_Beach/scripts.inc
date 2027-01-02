Palmera_Beach_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Palmera_Beach_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Palmera_Beach_OnFrame
	.byte 0

Palmera_Beach_OnTransition:
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_CORVIN
	call_if_eq VAR_CORALIA_TOWER, 15, Palmera_Beach_EventScript_ShowRivals
	setflag FLAG_TEMP_HIDE_LICHT
	setflag FLAG_TEMP_HIDE_KAIA
	setflag FLAG_TEMP_HIDE_TIDE
	setflag FLAG_TEMP_HIDE_TOTEM
	call_if_ge VAR_CORALIA_TOWER, 16, Palmera_Beach_EventScript_OlderGames
	call_if_eq VAR_PALMERA_STORY, 1, Palmera_Beach_EventScript_ShowTrouble
	call_if_ge VAR_PALMERA_STORY, 2, Palmera_Beach_EventScript_ShowKaia
	call_if_eq VAR_PALMERA_STORY, 3, Palmera_Beach_EventScript_ShowNight
	end

Palmera_Beach_EventScript_ShowRivals::
	clearflag FLAG_TEMP_HIDE_LINNEA
	clearflag FLAG_TEMP_HIDE_CORVIN
	return

Palmera_Beach_OnFrame:
	map_script_2 VAR_CORALIA_TOWER, 15, Palmera_Beach_EventScript_Arrival
	map_script_2 VAR_TEMP_1, 1, Palmera_Beach_EventScript_Night
	.2byte 0

Palmera_Beach_EventScript_Arrival::
	lockall
	delay 30
	applymovement LOCALID_PALMERA_BEACH_LINNEA, Palmera_Beach_Movement_M0
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox Palmera_Beach_Text_LinneaArrived, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox Palmera_Beach_Text_CorvinArrived, MSGBOX_DEFAULT
	call_if_eq VAR_CORALIA_BOAT, 2, Palmera_Beach_EventScript_Sail2
	call_if_eq VAR_CORALIA_BOAT, 3, Palmera_Beach_EventScript_Sail3
	call_if_eq VAR_CORALIA_BOAT, 4, Palmera_Beach_EventScript_Sail4
	closemessage
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	delay 20
	fadescreen FADE_FROM_WHITE
	setspeaker SP_NAME_NONE
	msgbox Palmera_Beach_Text_Scream, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox Palmera_Beach_Text_LinneaFlash, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PALMERA_BEACH_LINNEA, Palmera_Beach_Movement_M1
	delay 40
	setspeaker SP_NAME_CORVIN
	msgbox Palmera_Beach_Text_CorvinFlash, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PALMERA_BEACH_CORVIN, Palmera_Beach_Movement_M2
	waitmovement 0
	removeobject LOCALID_PALMERA_BEACH_LINNEA
	removeobject LOCALID_PALMERA_BEACH_CORVIN
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_CORVIN
	setvar VAR_CORALIA_TOWER, 16
	setvar VAR_PALMERA_STORY, 1
	clearflag FLAG_TEMP_HIDE_LICHT
	releaseall
	end

Palmera_Beach_EventScript_Sail2::
	setspeaker SP_NAME_LINNEA
	msgbox Palmera_Beach_Text_Sail2, MSGBOX_DEFAULT
	return

Palmera_Beach_EventScript_Sail3::
	setspeaker SP_NAME_LINNEA
	msgbox Palmera_Beach_Text_Sail3, MSGBOX_DEFAULT
	return

Palmera_Beach_EventScript_Sail4::
	setspeaker SP_NAME_LINNEA
	msgbox Palmera_Beach_Text_Sail4, MSGBOX_DEFAULT
	return

@ ------------------------------ the tide at three (see tide.py)
Palmera_Beach_EventScript_OlderGames::
	goto_if_ge VAR_PALMERA_STORY, 1, Common_EventScript_NopReturn
	setvar VAR_PALMERA_STORY, 1
	return

Palmera_Beach_EventScript_ShowTrouble::
	clearflag FLAG_TEMP_HIDE_LICHT
	return

Palmera_Beach_EventScript_ShowKaia::
	clearflag FLAG_TEMP_HIDE_KAIA
	return

Palmera_Beach_EventScript_ShowNight::
	clearflag FLAG_TEMP_HIDE_TIDE
	setvar VAR_TEMP_1, 1                                @ starts the scene
	return

Palmera_Beach_EventScript_TideGate1::
	lockall
	setspeaker SP_NAME_LINNEA
	msgbox Palmera_Beach_Text_OverHere, MSGBOX_DEFAULT
	goto Palmera_Beach_EventScript_TurnBack

Palmera_Beach_EventScript_TideGate3::
	lockall
	setspeaker SP_NAME_NONE
	msgbox Palmera_Beach_Text_NotNow, MSGBOX_DEFAULT
Palmera_Beach_EventScript_TurnBack::
	closemessage
	applymovement LOCALID_PLAYER, Palmera_Beach_Movement_M3
	waitmovement 0
	releaseall
	end

Palmera_Beach_EventScript_Trouble::
	lockall
	playbgm MUS_TM_ENC_LICHT, FALSE
	setspeaker SP_NAME_NONE
	msgbox Palmera_Beach_Text_SolPearl, MSGBOX_DEFAULT
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_KaiaNever, MSGBOX_DEFAULT
	setspeaker SP_NAME_NONE
	msgbox Palmera_Beach_Text_SolNoon, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox Palmera_Beach_Text_LinneaLeave, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox Palmera_Beach_Text_CorvinOdds, MSGBOX_DEFAULT
	closemessage
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	applymovement LOCALID_TIDE_SOL, Common_Movement_ExclamationMark
	waitmovement 0
	setspeaker SP_NAME_NONE
	msgbox Palmera_Beach_Text_SolIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_PALMERA_SOL, Palmera_Beach_Text_SolDefeat
	lockall
	setspeaker SP_NAME_NONE
	msgbox Palmera_Beach_Text_SolAfter, MSGBOX_DEFAULT
	closemessage
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_TIDE_SOL
	removeobject LOCALID_TIDE_LICHT
	setflag FLAG_TEMP_HIDE_LICHT
	delay 30
	fadescreen FADE_FROM_WHITE
	savebgm MUS_DUMMY
	fadedefaultbgm
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_KaiaThanks, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox Palmera_Beach_Text_LinneaLeader, MSGBOX_DEFAULT
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_KaiaGym, MSGBOX_DEFAULT
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_KaiaPearl, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox Palmera_Beach_Text_CorvinThree, MSGBOX_DEFAULT
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_KaiaInvites, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox Palmera_Beach_Text_LinneaRace, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TIDE_LINNEA, Palmera_Beach_Movement_M4
	delay 40
	setspeaker SP_NAME_CORVIN
	msgbox Palmera_Beach_Text_CorvinSighs, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TIDE_CORVIN, Palmera_Beach_Movement_M5
	waitmovement 0
	removeobject LOCALID_TIDE_LINNEA
	removeobject LOCALID_TIDE_CORVIN
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	setvar VAR_PALMERA_STORY, 2
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject LOCALID_TIDE_KAIA
	clearflag FLAG_TEMP_HIDE_KAIA
	addobject LOCALID_TIDE_FIRE_KAIA
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

@ ------------------------------ KAIA at the camp fire
Palmera_Beach_EventScript_Kaia::
	lock
	faceplayer
	goto_if_ge VAR_PALMERA_STORY, 4, Palmera_Beach_EventScript_KaiaDay
	goto_if_eq VAR_PALMERA_STORY, 3, Palmera_Beach_EventScript_KaiaAgain
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_KaiaWait, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Palmera_Beach_EventScript_KaiaLater
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_KaiaSit, MSGBOX_DEFAULT
	closemessage
	setvar VAR_PALMERA_STORY, 3
	fadescreen FADE_TO_BLACK
	delay 60
	warpsilent MAP_PALMERA_BEACH, 26, 31
	waitstate
	end

Palmera_Beach_EventScript_KaiaLater::
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_KaiaLater, MSGBOX_DEFAULT
	release
	end

Palmera_Beach_EventScript_KaiaDay::
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_KaiaDay, MSGBOX_DEFAULT
	release
	end

Palmera_Beach_EventScript_KaiaAgain::
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_KaiaAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Palmera_Beach_EventScript_KaiaBreath
	closemessage
	fadescreen FADE_TO_BLACK
	warpsilent MAP_PALMERA_BEACH, 26, 31
	waitstate
	end

Palmera_Beach_EventScript_KaiaBreath::
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_KaiaBreath, MSGBOX_DEFAULT
	release
	end

Palmera_Beach_EventScript_NightLinnea::
	lock
	faceplayer
	setspeaker SP_NAME_LINNEA
	msgbox Palmera_Beach_Text_NightLinnea, MSGBOX_DEFAULT
	release
	end

Palmera_Beach_EventScript_ToTheFire::
	fadescreen FADE_TO_BLACK
	warpsilent MAP_PALMERA_BEACH, 26, 31
	waitstate
	end

Palmera_Beach_EventScript_NightCorvin::
	lock
	faceplayer
	setspeaker SP_NAME_CORVIN
	msgbox Palmera_Beach_Text_NightCorvin, MSGBOX_DEFAULT
	release
	end

@ ------------------------------ three o'clock
Palmera_Beach_EventScript_Night::
	lockall
	setvar VAR_TEMP_1, 2
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 26, Palmera_Beach_EventScript_ToTheFire     @ comes from elsewhere
	goto_if_ne VAR_0x8005, 31, Palmera_Beach_EventScript_ToTheFire
	goto_if_set FLAG_TIDE_TRIED, Palmera_Beach_EventScript_TideRises
	applymovement LOCALID_PLAYER, Palmera_Beach_Movement_M6
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox Palmera_Beach_Text_NightNoodles, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox Palmera_Beach_Text_NightClock, MSGBOX_DEFAULT
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_NightTide, MSGBOX_DEFAULT
	closemessage
	delay 40
Palmera_Beach_EventScript_TideRises::
	setflag FLAG_TIDE_TRIED
	fadeoutbgm 2
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 5
	special ShakeCamera
	waitstate
	setspeaker SP_NAME_NONE
	msgbox Palmera_Beach_Text_SeaGone, MSGBOX_DEFAULT
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_NightNow, MSGBOX_DEFAULT
	closemessage
	playse SE_M_WHIRLPOOL
	fadescreen FADE_TO_BLACK
	clearflag FLAG_TEMP_HIDE_TOTEM
	addobject LOCALID_TIDE_JELLICENT
	delay 30
	fadescreen FADE_FROM_BLACK
	playbgm MUS_TM_NIGHTMARE, FALSE
	playmoncry SPECIES_JELLICENT, CRY_MODE_ENCOUNTER
	setspeaker SP_NAME_NONE
	msgbox Palmera_Beach_Text_JellyRises, MSGBOX_DEFAULT
	waitmoncry
	setspeaker SP_NAME_LINNEA
	msgbox Palmera_Beach_Text_NightPearl, MSGBOX_DEFAULT
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_NightFight, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, TOTEM_TIDE
	special Tourmaline_StartTotemBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishTotem
	goto_if_eq VAR_RESULT, FALSE, Palmera_Beach_EventScript_TideWins
	lockall
	playmoncry SPECIES_JELLICENT, CRY_MODE_NORMAL
	setspeaker SP_NAME_NONE
	msgbox Palmera_Beach_Text_JellyCalm, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playmoncry SPECIES_ETERNATUS, CRY_MODE_FAINT
	delay 30
	setspeaker SP_NAME_NONE
	msgbox Palmera_Beach_Text_PearlBreaks, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_M_WHIRLPOOL
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_TIDE_JELLICENT
	setflag FLAG_TEMP_HIDE_TOTEM
	delay 20
	fadescreen FADE_FROM_BLACK
	savebgm MUS_DUMMY
	fadedefaultbgm
	applymovement LOCALID_PLAYER, Palmera_Beach_Movement_M7
	waitmovement 0
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_AfterSea, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox Palmera_Beach_Text_AfterSecond, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox Palmera_Beach_Text_AfterRibbon, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox Palmera_Beach_Text_AfterEternity, MSGBOX_DEFAULT
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_AfterForest, MSGBOX_DEFAULT
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_AfterGym, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_WAVE_INCENSE
	closemessage
	setspeaker SP_NAME_LINNEA
	msgbox Palmera_Beach_Text_AfterSunrise, MSGBOX_DEFAULT
	closemessage
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	setvar VAR_PALMERA_STORY, 4
	fadescreen FADE_TO_BLACK
	delay 60
	warpsilent MAP_PALMERA_BEACH, 26, 31
	waitstate
	end

Palmera_Beach_EventScript_TideWins::
	lockall
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_TIDE_JELLICENT
	setflag FLAG_TEMP_HIDE_TOTEM
	delay 20
	fadescreen FADE_FROM_BLACK
	savebgm MUS_DUMMY
	fadedefaultbgm
	setspeaker SP_NAME_KAIA
	msgbox Palmera_Beach_Text_TideLost, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	releaseall
	end

Palmera_Beach_Movement_M0:
	jump_in_place_down
	delay_16
	step_end

Palmera_Beach_Movement_M1:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

Palmera_Beach_Movement_M2:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

Palmera_Beach_Movement_M3:
	walk_left
	step_end

Palmera_Beach_Movement_M4:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

Palmera_Beach_Movement_M5:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

Palmera_Beach_Movement_M6:
	walk_in_place_faster_down
	step_end

Palmera_Beach_Movement_M7:
	walk_in_place_faster_up
	step_end

Palmera_Beach_EventScript_Sailor::
	lock
	faceplayer
	goto_if_eq VAR_PALMERA_STORY, 3, Palmera_Beach_EventScript_SailorNight
	msgbox Palmera_Beach_Text_BackHome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Palmera_Beach_EventScript_StayHere
	msgbox Palmera_Beach_Text_AllAboard, MSGBOX_DEFAULT
	closemessage
	call CoraliaIsle_EventScript_ShipSounds
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 44
	setvar VAR_0x8006, 19
	special Tourmaline_StartCrossing
	waitstate
	end

Palmera_Beach_EventScript_SailorNight::
	msgbox Palmera_Beach_Text_SailorNight, MSGBOX_DEFAULT
	release
	end

Palmera_Beach_EventScript_StayHere::
	msgbox Palmera_Beach_Text_StayHere, MSGBOX_DEFAULT
	release
	end

Palmera_Beach_EventScript_Lounger::
	lockall
	msgbox CoraliaIsle_SouthBeach_Text_LieDown, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Palmera_Beach_EventScript_NoRest
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox CoraliaIsle_SouthBeach_Text_Rested, MSGBOX_DEFAULT
Palmera_Beach_EventScript_NoRest::
	releaseall
	end

Palmera_Beach_EventScript_Leni::
	trainerbattle_single TRAINER_PALMERA_LENI, Palmera_Beach_Text_LeniIntro, Palmera_Beach_Text_LeniDefeat
	msgbox Palmera_Beach_Text_LeniAfter, MSGBOX_AUTOCLOSE
	end

Palmera_Beach_EventScript_Rico::
	trainerbattle_single TRAINER_PALMERA_RICO, Palmera_Beach_Text_RicoIntro, Palmera_Beach_Text_RicoDefeat
	msgbox Palmera_Beach_Text_RicoAfter, MSGBOX_AUTOCLOSE
	end

Palmera_Beach_EventScript_Marisol::
	trainerbattle_single TRAINER_PALMERA_MARISOL, Palmera_Beach_Text_MarisolIntro, Palmera_Beach_Text_MarisolDefeat
	msgbox Palmera_Beach_Text_MarisolAfter, MSGBOX_AUTOCLOSE
	end

Palmera_Beach_EventScript_Jaro::
	trainerbattle_single TRAINER_PALMERA_JARO, Palmera_Beach_Text_JaroIntro, Palmera_Beach_Text_JaroDefeat
	msgbox Palmera_Beach_Text_JaroAfter, MSGBOX_AUTOCLOSE
	end

Palmera_Beach_EventScript_Pedro::
	trainerbattle_single TRAINER_PALMERA_PEDRO, Palmera_Beach_Text_PedroIntro, Palmera_Beach_Text_PedroDefeat
	goto_if_set FLAG_RECEIVED_GOOD_ROD, Palmera_Beach_EventScript_PedroAfter
	lock
	faceplayer
	msgbox Palmera_Beach_Text_PedroRod, MSGBOX_DEFAULT
	giveitem ITEM_GOOD_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_GOOD_ROD
Palmera_Beach_EventScript_PedroAfter::
	msgbox Palmera_Beach_Text_PedroAfter, MSGBOX_AUTOCLOSE
	release
	end

Palmera_Beach_EventScript_Stand::
	lockall
	message Palmera_Beach_Text_Stand
	waitmessage
	pokemart Palmera_Beach_Stand_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	releaseall
	end

	.align 2
Palmera_Beach_Stand_Items:
	.2byte ITEM_FRESH_WATER
	.2byte ITEM_SODA_POP
	.2byte ITEM_LEMONADE
	.2byte ITEM_MOOMOO_MILK
	.2byte ITEM_CASTELIACONE
	pokemartlistend

Palmera_Beach_EventScript_Lifeguard::
	msgbox Palmera_Beach_Text_Lifeguard, MSGBOX_NPC
	end

Palmera_Beach_EventScript_Boy::
	msgbox Palmera_Beach_Text_Boy, MSGBOX_NPC
	end

Palmera_Beach_EventScript_Customer::
	msgbox Palmera_Beach_Text_Customer, MSGBOX_NPC
	end

Palmera_Beach_EventScript_Slowpoke::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	msgbox Palmera_Beach_Text_Slowpoke, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Palmera_Beach_EventScript_Pelipper::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PELIPPER, CRY_MODE_NORMAL
	msgbox Palmera_Beach_Text_Pelipper, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Palmera_Beach_EventScript_SignPier::
	msgbox Palmera_Beach_Text_SignPier, MSGBOX_SIGN
	end

Palmera_Beach_EventScript_SignBeach::
	msgbox Palmera_Beach_Text_SignBeach, MSGBOX_SIGN
	end

Palmera_Beach_EventScript_Castle::
	msgbox Palmera_Beach_Text_Castle, MSGBOX_SIGN
	end

Palmera_Beach_EventScript_Canoe::
	msgbox Palmera_Beach_Text_Canoe, MSGBOX_SIGN
	end

Palmera_Beach_EventScript_Fire::
	msgbox Palmera_Beach_Text_Fire, MSGBOX_SIGN
	end

Palmera_Beach_Text_OverHere:
	tm_de 1387
	.string "{PLAYER}! Over here! We need you!$"

Palmera_Beach_Text_NotNow:
	tm_de 1386
	.string "You can't leave now. The others are\n"
	.string "waiting at the water!$"

Palmera_Beach_Text_Scream:
	tm_de 1401
	.string "A white flash lights up the dunes.\n"
	.string "Somebody is shouting!$"

Palmera_Beach_Text_LinneaFlash:
	tm_de 1371
	.string "I know that light! TEAM LICHT!\n"
	.string "They're here before us!\p"
	.string "Come on, quickly!$"

Palmera_Beach_Text_CorvinFlash:
	tm_de 1344
	.string "Northeast, behind the dunes. I'm\n"
	.string "with her. Don't dawdle, {PLAYER}!$"

Palmera_Beach_Text_SolPearl:
	tm_de 1410
	.string "SOL: For the last time, hand over\n"
	.string "the TIDE PEARL. It gleams, so it\l"
	.string "belongs to the light!$"

Palmera_Beach_Text_KaiaNever:
	tm_de 1361
	.string "It belongs to the sea! For a\n"
	.string "hundred years, it has kept the tide\l"
	.string "off PALMERA. And you want to put it\l"
	.string "in a lamp?!$"

Palmera_Beach_Text_SolNoon:
	tm_de 1409
	.string "SOL: When it's noon forever, nobody\n"
	.string "will need a tide any more. And no\l"
	.string "grumpy people with flowers in their\l"
	.string "hair, either!$"

Palmera_Beach_Text_LinneaLeave:
	tm_de 1373
	.string "Leave her alone! {PLAYER} has\n"
	.string "already switched off your\l"
	.string "lighthouse. Your beach lamp is\l"
	.string "nothing in comparison!$"

Palmera_Beach_Text_CorvinOdds:
	tm_de 1345
	.string "Two of them, four of us. That's\n"
	.string "unfair.\p"
	.string "LINNEA and I will take the one at\n"
	.string "the back. {PLAYER}, you get the\l"
	.string "loud one. Here, for your team.$"

Palmera_Beach_Text_SolIntro:
	tm_de 1408
	.string "SOL: The sun always rises in the\n"
	.string "east! And today it rises on your\l"
	.string "head!$"

Palmera_Beach_Text_SolDefeat:
	tm_de 1407
	.string "Clouds! Nothing but clouds!$"

Palmera_Beach_Text_SolAfter:
	tm_de 1406
	.string "SOL: Keep your pearl! It already\n"
	.string "has a black spot, anyway! LUMEN\l"
	.string "doesn't want anything with spots!$"

Palmera_Beach_Text_KaiaThanks:
	tm_de 1364
	.string "Phew! You've got guts. And you've\n"
	.string "got good timing!\p"
	.string "I'm KAIA. I lead the GYM of\n"
	.string "PALMERA. That is, when it isn't\l"
	.string "full of water.$"

Palmera_Beach_Text_LinneaLeader:
	tm_de 1372
	.string "A GYM LEADER! {PLAYER}, we've just\n"
	.string "saved a GYM LEADER! In sandals!$"

Palmera_Beach_Text_KaiaGym:
	tm_de 1358
	.string "For seven nights now, the sea has\n"
	.string "been rising. Always at three\l"
	.string "o'clock sharp, always a bit higher.\l"
	.string "First it took the doorstep of my\l"
	.string "GYM, then the whole hall.$"

Palmera_Beach_Text_KaiaPearl:
	tm_de 1362
	.string "The TIDE PEARL should prevent that.\n"
	.string "But look: there's a black spot in\l"
	.string "it, and it grows every night.\p"
	.string "As if somebody was breathing on it\n"
	.string "from the other side.$"

Palmera_Beach_Text_CorvinThree:
	tm_de 1347
	.string "Three o'clock. {PLAYER}, LINNEA…\n"
	.string "Three o'clock.$"

Palmera_Beach_Text_KaiaInvites:
	tm_de 1359
	.string "You know something about it? Then\n"
	.string "keep watch with me tonight! I'll be\l"
	.string "at the camp fire in the middle of\l"
	.string "the beach.\p"
	.string "Have a look at PALMERA first, if\n"
	.string "you like. The noodles at the market\l"
	.string "are world-famous. In PALMERA.$"

Palmera_Beach_Text_KaiaWait:
	tm_de 1365
	.string "There you are! The fire is ready.\n"
	.string "Shall we wait for the night\l"
	.string "together?$"

Palmera_Beach_Text_KaiaSit:
	tm_de 1363
	.string "Then sit down. I'll get the other\n"
	.string "two, they're still arguing about\l"
	.string "noodles.$"

Palmera_Beach_Text_KaiaLater:
	tm_de 1360
	.string "No hurry. The sea always comes at\n"
	.string "three. It's very punctual,\l"
	.string "unfortunately.$"

Palmera_Beach_Text_NightNoodles:
	tm_de 1382
	.string "…and then CORVIN put so much chilli\n"
	.string "on them that a TORCHIC would have\l"
	.string "cried!$"

Palmera_Beach_Text_NightClock:
	tm_de 1378
	.string "I had calculated the amount. The\n"
	.string "chilli hadn't.\p"
	.string "…Two fifty-nine.$"

Palmera_Beach_Text_NightTide:
	tm_de 1385
	.string "When I was little, my grandma said:\n"
	.string "“The sea has dreams, too. Good ones\l"
	.string "make shells. Bad ones make waves.”\p"
	.string "I thought that was only a story for\n"
	.string "bedtime.$"

Palmera_Beach_Text_SeaGone:
	tm_de 1402
	.string "The sea holds its breath. Then the\n"
	.string "water draws back, far out, without\l"
	.string "a sound.$"

Palmera_Beach_Text_NightNow:
	tm_de 1383
	.string "Three o'clock. It's coming back!$"

Palmera_Beach_Text_JellyRises:
	tm_de 1354
	.string "With the wave, a mighty JELLICENT\n"
	.string "rises from the water! Its eyes are\l"
	.string "empty, as if it were asleep.$"

Palmera_Beach_Text_NightPearl:
	tm_de 1384
	.string "On its forehead! A black pearl!\n"
	.string "Like the one in the well of\l"
	.string "MOSSGROVE!$"

Palmera_Beach_Text_NightFight:
	tm_de 1380
	.string "It isn't evil, it's dreaming! Wake\n"
	.string "it up, {PLAYER}! We'll hold back\l"
	.string "the water!$"

Palmera_Beach_Text_TideLost:
	tm_de 1413
	.string "Everybody still here? Good. It has\n"
	.string "only drawn back. Breathe, drink\l"
	.string "something, and then talk to me\l"
	.string "again!$"

Palmera_Beach_Text_KaiaAgain:
	tm_de 1355
	.string "The sea is holding its breath\n"
	.string "again. Are you ready, {PLAYER}?$"

Palmera_Beach_Text_KaiaBreath:
	tm_de 1356
	.string "Take your time. ELECTRIC and GRASS\n"
	.string "attacks wake it up best!$"

Palmera_Beach_Text_NightLinnea:
	tm_de 1381
	.string "My feet are wet, my noodles are\n"
	.string "wet, and I'm not running away. So\l"
	.string "there!$"

Palmera_Beach_Text_NightCorvin:
	tm_de 1379
	.string "The wave comes every three minutes\n"
	.string "now. We have exactly until then.$"

Palmera_Beach_Text_JellyCalm:
	tm_de 1353
	.string "JELLICENT: Jeeelli…\p"
	.string "It blinks. Its eyes slowly turn\n"
	.string "blue again, and the water around it\l"
	.string "begins to glow.$"

Palmera_Beach_Text_PearlBreaks:
	tm_de 1388
	.string "The black pearl drops into the sand\n"
	.string "and crumbles to dust. At the same\l"
	.string "moment, the spot in the TIDE PEARL\l"
	.string "disappears.$"

Palmera_Beach_Text_AfterSea:
	tm_de 1335
	.string "Look at that… The water is going\n"
	.string "back! A hand's breadth, two…\p"
	.string "Seven nights I was afraid of it.\n"
	.string "And it just had a bad dream.$"

Palmera_Beach_Text_AfterSecond:
	tm_de 1336
	.string "The second black pearl. First\n"
	.string "MISDREAVUS, now this. Somebody is\l"
	.string "handing them out.$"

Palmera_Beach_Text_AfterRibbon:
	tm_de 1334
	.string "Here in the sand! A little ribbon,\n"
	.string "black as the night. A circle that\l"
	.string "bites its own tail…$"

Palmera_Beach_Text_AfterEternity:
	tm_de 1331
	.string "TEAM ETERNITY. They send bad dreams\n"
	.string "to strong POKéMON. And every dream\l"
	.string "makes HIM stronger.\p"
	.string "Then the other TOTEMS are in\n"
	.string "danger, too.$"

Palmera_Beach_Text_AfterForest:
	tm_de 1332
	.string "TOTEMS? One of them lives in the\n"
	.string "big rain forest in the south. For\l"
	.string "days, something has been glowing\l"
	.string "blue there at night.\p"
	.string "But the bridge has been washed\n"
	.string "away. We have to repair it first.$"

Palmera_Beach_Text_AfterGym:
	tm_de 1333
	.string "And I'll have to pump out my GYM.\n"
	.string "As soon as it's dry, the first\l"
	.string "battle belongs to you three. I\l"
	.string "promise!\p"
	.string "Take this, {PLAYER}. It smells of\n"
	.string "the sea on a good day.$"

Palmera_Beach_Text_AfterSunrise:
	tm_de 1337
	.string "Look, it's getting light! Our first\n"
	.string "morning on the mainland!\p"
	.string "…CORVIN? CORVIN has fallen asleep.\n"
	.string "Shhh!$"

Palmera_Beach_Text_KaiaDay:
	tm_de 1357
	.string "The sea has slept through two\n"
	.string "nights now. Me, too!\p"
	.string "I'm pumping out the GYM, and the\n"
	.string "others are working on the bridge.\l"
	.string "Until then: train well. In my\l"
	.string "water, nobody has ever stayed dry!$"

Palmera_Beach_Text_SailorNight:
	tm_de 1400
	.string "At night, with that sea? Not for\n"
	.string "all the pearls in the world!$"

Palmera_Beach_Text_Sail2:
	tm_de 1397
	.string "Look, the people on the beach are\n"
	.string "waving! They're pointing at our\l"
	.string "flower!$"

Palmera_Beach_Text_Sail3:
	tm_de 1398
	.string "Look, the people on the beach are\n"
	.string "waving! They're pointing at our\l"
	.string "star!$"

Palmera_Beach_Text_Sail4:
	tm_de 1399
	.string "Look, the people on the beach are\n"
	.string "waving! They're pointing at our\l"
	.string "lighthouse!$"

Palmera_Beach_Text_LinneaArrived:
	tm_de 1370
	.string "Land ho! {PLAYER}, that's it! The\n"
	.string "mainland of ETERNIA!\p"
	.string "Smell that! Salt, coconut and…\n"
	.string "fried noodles!$"

Palmera_Beach_Text_CorvinArrived:
	tm_de 1343
	.string "The village behind the beach is\n"
	.string "PALMERA. According to my notes, it\l"
	.string "has the second GYM.\p"
	.string "And according to my notes, LINNEA\n"
	.string "was seasick for exactly forty\l"
	.string "minutes.$"

Palmera_Beach_Text_LinneaRace:
	tm_de 1374
	.string "World-famous noodles? Then what are\n"
	.string "we waiting for?!\p"
	.string "The last one at the GYM pays for\n"
	.string "the noodles!$"

Palmera_Beach_Text_CorvinSighs:
	tm_de 1346
	.string "…I don't race.\p"
	.string "…But I'm certainly not paying for\n"
	.string "the noodles, either.$"

Palmera_Beach_Text_BackHome:
	tm_de 1339
	.string "Ahoy, {PLAYER}! Are you homesick?\p"
	.string "Shall I take you back to CORALIA\n"
	.string "ISLE?$"

Palmera_Beach_Text_AllAboard:
	tm_de 1338
	.string "All aboard! Cast off!$"

Palmera_Beach_Text_StayHere:
	tm_de 1412
	.string "All right. The boat stays here.$"

Palmera_Beach_Text_LeniIntro:
	tm_de 1368
	.string "This is my beach! Whoever wants to\n"
	.string "cross it has to battle!$"

Palmera_Beach_Text_LeniDefeat:
	tm_de 1367
	.string "Boo! You trampled my castle!$"

Palmera_Beach_Text_LeniAfter:
	tm_de 1366
	.string "Okay, you may use my beach. But\n"
	.string "only the left half!$"

Palmera_Beach_Text_RicoIntro:
	tm_de 1396
	.string "I swam here from CORALIA ISLE! And\n"
	.string "I still have breath for a battle!$"

Palmera_Beach_Text_RicoDefeat:
	tm_de 1395
	.string "…Now I'm out of breath.$"

Palmera_Beach_Text_RicoAfter:
	tm_de 1394
	.string "Next time I'll take the boat. Don't\n"
	.string "tell anyone!$"

Palmera_Beach_Text_MarisolIntro:
	tm_de 1377
	.string "I dance with my POKéMON at every\n"
	.string "sunset. You're a bit early, but\l"
	.string "let's dance!$"

Palmera_Beach_Text_MarisolDefeat:
	tm_de 1376
	.string "You're stepping on my toes!$"

Palmera_Beach_Text_MarisolAfter:
	tm_de 1375
	.string "ORICORIO changes its dance with\n"
	.string "every nectar. Mine likes the fiery\l"
	.string "one best.$"

Palmera_Beach_Text_PedroIntro:
	tm_de 1391
	.string "Everything that bites here is\n"
	.string "poisonous, armed or a dragon. Want\l"
	.string "to see?$"

Palmera_Beach_Text_PedroDefeat:
	tm_de 1390
	.string "And you're a big fish, too!$"

Palmera_Beach_Text_PedroRod:
	tm_de 1392
	.string "Whoever reels ME in has earned\n"
	.string "something better than a stick with\l"
	.string "a string. Here, my good one! It\l"
	.string "gets deeper down.$"

Palmera_Beach_Text_PedroAfter:
	tm_de 1389
	.string "In the evening we light the fire\n"
	.string "and I tell them how big it was. It\l"
	.string "gets bigger every evening.$"

Palmera_Beach_Text_JaroIntro:
	tm_de 1352
	.string "On your way to the GYM? Then you\n"
	.string "have to get past me first. I've\l"
	.string "been training here for weeks!$"

Palmera_Beach_Text_JaroDefeat:
	tm_de 1351
	.string "Weeks! All those weeks!$"

Palmera_Beach_Text_JaroAfter:
	tm_de 1350
	.string "Doesn't matter. The GYM is closed\n"
	.string "at the moment, anyway. I have time\l"
	.string "to get better!$"

Palmera_Beach_Text_Lifeguard:
	tm_de 1369
	.string "You can see the lighthouse of\n"
	.string "CORALIA from up there at night.\l"
	.string "It's been burning brightly again\l"
	.string "since yesterday!$"

Palmera_Beach_Text_Boy:
	tm_de 1340
	.string "I'm digging for a treasure! So far\n"
	.string "I've found: a spoon, a KRABBY, the\l"
	.string "same KRABBY again.$"

Palmera_Beach_Text_Customer:
	tm_de 1348
	.string "In the tall grass between the\n"
	.string "dunes, POKéMON are roaming that you\l"
	.string "won't find on your isle!$"

Palmera_Beach_Text_Slowpoke:
	tm_de 1405
	.string "SLOWPOKE: …\p"
	.string "…\p"
	.string "…Slow?$"

Palmera_Beach_Text_Pelipper:
	tm_de 1393
	.string "PELIPPER: Peliii!\p"
	.string "Something is moving inside its\n"
	.string "beak.$"

Palmera_Beach_Text_Stand:
	tm_de 1411
	.string "Ice cream and cold drinks! What\n"
	.string "would you like?$"

Palmera_Beach_Text_SignPier:
	tm_de 1404
	.string "PIER OF PALMERA\p"
	.string "Boats to CORALIA ISLE$"

Palmera_Beach_Text_SignBeach:
	tm_de 1403
	.string "PALMERA BEACH\p"
	.string "EAST: PALMERA$"

Palmera_Beach_Text_Castle:
	tm_de 1342
	.string "A sand castle with a tiny flag. On\n"
	.string "it, it says: “LENI's castle! Hands\l"
	.string "off!”$"

Palmera_Beach_Text_Canoe:
	tm_de 1341
	.string "A canoe, carved from a single\n"
	.string "trunk. Yellow shells shine along\l"
	.string "its side.$"

Palmera_Beach_Text_Fire:
	tm_de 1349
	.string "The ashes are still warm. It smells\n"
	.string "of grilled fish.$"
