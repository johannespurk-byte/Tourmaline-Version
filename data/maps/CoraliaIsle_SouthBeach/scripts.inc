CoraliaIsle_SouthBeach_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_SouthBeach_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CoraliaIsle_SouthBeach_OnResume
	.byte 0

CoraliaIsle_SouthBeach_OnTransition:
	setflag FLAG_VISITED_CORALIA_ISLE
	call CoraliaIsle_EventScript_CheckRoutes
	special Tourmaline_SetCampfire
	call_if_lt VAR_CORALIA_STATE, 3, CoraliaIsle_SouthBeach_EventScript_NoBoat
	end

@ The story stays on the isle: only games that left it with an older version still have the boat
CoraliaIsle_SouthBeach_EventScript_NoBoat::
	setflag FLAG_TEMP_HIDE_BOAT
	return

CoraliaIsle_SouthBeach_OnResume:
	end

@ The fire burns from the evening until the morning, see src/tourmaline_island.c
CoraliaIsle_SouthBeach_EventScript_Fire::
CoraliaIsle_SouthBeach_EventScript_Firewood::
	lockall
	goto_if_unset FLAG_CORALIA_FIRE_OUT, CoraliaIsle_SouthBeach_EventScript_FireBurns
	msgbox CoraliaIsle_SouthBeach_Text_FireOut, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_SouthBeach_EventScript_FireBurns::
	msgbox CoraliaIsle_SouthBeach_Text_FireBurns, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_SouthBeach_EventScript_Seat::
	lock
	goto_if_eq VAR_LAST_TALKED, LOCALID_CORALIA_LISTENER, CoraliaIsle_SouthBeach_EventScript_Listener
	random 3
	goto_if_eq VAR_RESULT, 0, CoraliaIsle_SouthBeach_EventScript_Story1
	goto_if_eq VAR_RESULT, 1, CoraliaIsle_SouthBeach_EventScript_Story2
	msgbox CoraliaIsle_SouthBeach_Text_Story3, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_Story1::
	msgbox CoraliaIsle_SouthBeach_Text_Story1, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_Story2::
	msgbox CoraliaIsle_SouthBeach_Text_Story2, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_Listener::
	msgbox CoraliaIsle_SouthBeach_Text_Listener, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_Lounger::
	lockall
	msgbox CoraliaIsle_SouthBeach_Text_LieDown, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_SouthBeach_EventScript_NoRest
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox CoraliaIsle_SouthBeach_Text_Rested, MSGBOX_DEFAULT
CoraliaIsle_SouthBeach_EventScript_NoRest::
	releaseall
	end

CoraliaIsle_SouthBeach_EventScript_Beachcomber::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_CORALIA_BEACHCOMBER, CoraliaIsle_SouthBeach_EventScript_BeachcomberTomorrow
	msgbox CoraliaIsle_SouthBeach_Text_Beachcomber, MSGBOX_DEFAULT
	random 5
	call_if_eq VAR_RESULT, 0, CoraliaIsle_SouthBeach_EventScript_FindPearl
	call_if_eq VAR_RESULT, 1, CoraliaIsle_SouthBeach_EventScript_FindStardust
	call_if_eq VAR_RESULT, 2, CoraliaIsle_SouthBeach_EventScript_FindShell
	call_if_eq VAR_RESULT, 3, CoraliaIsle_SouthBeach_EventScript_FindScale
	call_if_eq VAR_RESULT, 4, CoraliaIsle_SouthBeach_EventScript_FindDiveBall
	giveitem VAR_0x8006
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_CORALIA_BEACHCOMBER
CoraliaIsle_SouthBeach_EventScript_BeachcomberTomorrow::
	msgbox CoraliaIsle_SouthBeach_Text_BeachcomberTomorrow, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_FindPearl::
	setvar VAR_0x8006, ITEM_PEARL
	return

CoraliaIsle_SouthBeach_EventScript_FindStardust::
	setvar VAR_0x8006, ITEM_STARDUST
	return

CoraliaIsle_SouthBeach_EventScript_FindShell::
	setvar VAR_0x8006, ITEM_SHOAL_SHELL
	return

CoraliaIsle_SouthBeach_EventScript_FindScale::
	setvar VAR_0x8006, ITEM_HEART_SCALE
	return

CoraliaIsle_SouthBeach_EventScript_FindDiveBall::
	setvar VAR_0x8006, ITEM_DIVE_BALL
	return

CoraliaIsle_SouthBeach_EventScript_Sailor::
	lock
	faceplayer
	goto_if_lt VAR_CORALIA_LAB, 3, CoraliaIsle_SouthBeach_EventScript_LabFirst
	call_if_lt VAR_CORALIA_STATE, 3, CoraliaIsle_SouthBeach_EventScript_AskFirstTrip
	call_if_ge VAR_CORALIA_STATE, 3, CoraliaIsle_SouthBeach_EventScript_AskTrip
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_SouthBeach_EventScript_StayHere
	msgbox CoraliaIsle_SouthBeach_Text_AllAboard, MSGBOX_DEFAULT
	closemessage
	call_if_lt VAR_CORALIA_STATE, 3, CoraliaIsle_SouthBeach_EventScript_LeaveHome
	call CoraliaIsle_EventScript_ShipSounds
	warp MAP_LITTLEROOT_TOWN, 9, 11
	waitstate
	release
	end

CoraliaIsle_SouthBeach_EventScript_LabFirst::
	msgbox CoraliaIsle_SouthBeach_Text_LabFirst, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_AskFirstTrip::
	msgbox CoraliaIsle_SouthBeach_Text_FirstTrip, MSGBOX_YESNO
	return

CoraliaIsle_SouthBeach_EventScript_AskTrip::
	msgbox CoraliaIsle_SouthBeach_Text_Trip, MSGBOX_YESNO
	return

CoraliaIsle_SouthBeach_EventScript_StayHere::
	msgbox CoraliaIsle_SouthBeach_Text_StayHere, MSGBOX_DEFAULT
	release
	end

@ the waves carry the boat away; used by the sailor in LITTLEROOT, too
CoraliaIsle_EventScript_ShipSounds::
	playse SE_SHIP
	fadescreen FADE_TO_BLACK
	delay 60
	return

@ what the moving truck did before: the new house in LITTLEROOT is ready to live in
CoraliaIsle_SouthBeach_EventScript_LeaveHome::
	setvar VAR_CORALIA_STATE, 3
	setflag FLAG_HIDE_CORALIA_ISLE_PARENTS
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MOM_OUTSIDE
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_1
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_2
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_FAT_MAN
	setvar VAR_LITTLEROOT_INTRO_STATE, 7
	setflag FLAG_SYS_TV_HOME
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, CoraliaIsle_SouthBeach_EventScript_LeaveHomeFemale
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_SIBLING
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_POKE_BALL
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 1
	return

CoraliaIsle_SouthBeach_EventScript_LeaveHomeFemale::
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_MAYS_HOUSE_2F
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_MOM
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_SIBLING
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_2F_POKE_BALL
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 1
	return

CoraliaIsle_SouthBeach_EventScript_Stand::
	lockall
	message CoraliaIsle_SouthBeach_Text_Stand
	waitmessage
	pokemart CoraliaIsle_SouthBeach_Stand_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	releaseall
	end

	.align 2
CoraliaIsle_SouthBeach_Stand_Items:
	.2byte ITEM_FRESH_WATER
	.2byte ITEM_SODA_POP
	.2byte ITEM_LEMONADE
	.2byte ITEM_MOOMOO_MILK
	.2byte ITEM_CASTELIACONE
	pokemartlistend

CoraliaIsle_SouthBeach_EventScript_NotEast::
	lockall
	msgbox CoraliaIsle_Text_NoPokemonYet, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_Left
	waitmovement 0
	releaseall
	end

CoraliaIsle_SouthBeach_EventScript_Krabby1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KRABBY, CRY_MODE_NORMAL
	msgbox CoraliaIsle_SouthBeach_Text_Krabby1, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_SouthBeach_EventScript_Krabby2::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KRABBY, CRY_MODE_NORMAL
	msgbox CoraliaIsle_SouthBeach_Text_Krabby2, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_SouthBeach_EventScript_Krabby3::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KRABBY, CRY_MODE_NORMAL
	msgbox CoraliaIsle_SouthBeach_Text_Krabby3, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_SouthBeach_EventScript_Wingull::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox CoraliaIsle_SouthBeach_Text_Wingull, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_SouthBeach_EventScript_PlayerOne::
	msgbox CoraliaIsle_SouthBeach_Text_PlayerOne, MSGBOX_NPC
	end

CoraliaIsle_SouthBeach_EventScript_PlayerTwo::
	msgbox CoraliaIsle_SouthBeach_Text_PlayerTwo, MSGBOX_NPC
	end

CoraliaIsle_SouthBeach_EventScript_Tuber::
	msgbox CoraliaIsle_SouthBeach_Text_Tuber, MSGBOX_NPC
	end

CoraliaIsle_SouthBeach_EventScript_Lifeguard::
	msgbox CoraliaIsle_SouthBeach_Text_Lifeguard, MSGBOX_NPC
	end

CoraliaIsle_SouthBeach_EventScript_Customer::
	msgbox CoraliaIsle_SouthBeach_Text_Customer, MSGBOX_NPC
	end

CoraliaIsle_SouthBeach_EventScript_Gentleman::
	msgbox CoraliaIsle_SouthBeach_Text_Gentleman, MSGBOX_NPC
	end

CoraliaIsle_SouthBeach_EventScript_SignPier::
	msgbox CoraliaIsle_SouthBeach_Text_SignPier, MSGBOX_SIGN
	end

CoraliaIsle_SouthBeach_EventScript_Castle::
	msgbox CoraliaIsle_SouthBeach_Text_Castle, MSGBOX_SIGN
	end

CoraliaIsle_SouthBeach_Text_LabFirst:
	tm_de 491
	.string "Ahoy, {PLAYER}! PROF. CEDAR came\n"
	.string "over with me last night, with three\l"
	.string "POKé BALLS in the bag.\p"
	.string "Go and see the PROF in the LAB in\n"
	.string "the village first! We'll set sail\l"
	.string "once you have a partner.$"

CoraliaIsle_SouthBeach_Text_FirstTrip:
	tm_de 486
	.string "Ahoy, {PLAYER}! Your parents told\n"
	.string "me you're going to LITTLEROOT TOWN\l"
	.string "today.\p"
	.string "The sea is calm and my boat is\n"
	.string "ready. Shall we set sail?$"

CoraliaIsle_SouthBeach_Text_Trip:
	tm_de 504
	.string "Ahoy, {PLAYER}! Shall I take you to\n"
	.string "LITTLEROOT TOWN?$"

CoraliaIsle_SouthBeach_Text_AllAboard:
	tm_de 479
	.string "All aboard! Cast off!$"

CoraliaIsle_SouthBeach_Text_StayHere:
	tm_de 500
	.string "Enjoy the sun a bit longer. I'm not\n"
	.string "going anywhere.$"

CoraliaIsle_SouthBeach_Text_FireOut:
	tm_de 485
	.string "A camp fire, neatly stacked. Only\n"
	.string "cold ashes are left from last\l"
	.string "night.\p"
	.string "It will be lit again in the\n"
	.string "evening.$"

CoraliaIsle_SouthBeach_Text_FireBurns:
	tm_de 484
	.string "The camp fire crackles. It's cosy\n"
	.string "and warm here.\p"
	.string "Sparks rise up to the stars.$"

CoraliaIsle_SouthBeach_Text_Story1:
	tm_de 501
	.string "…and then the GASTLY said: “I'm not\n"
	.string "scary at all. I'm only looking for\l"
	.string "my hat!”\p"
	.string "Hahaha! And since that night, a hat\n"
	.string "has been hanging in the lighthouse.$"

CoraliaIsle_SouthBeach_Text_Story2:
	tm_de 502
	.string "They say a mighty dragon of the sea\n"
	.string "sleeps in the lake in the woods.\p"
	.string "It left its stone high above the\n"
	.string "waterfall. Only those who climb the\l"
	.string "water will ever hold it.$"

CoraliaIsle_SouthBeach_Text_Story3:
	tm_de 503
	.string "At night, the big PALOSSAND on the\n"
	.string "west beach tells the little ones a\l"
	.string "bedtime story.\p"
	.string "You don't believe me? Then listen\n"
	.string "to the wind!$"

CoraliaIsle_SouthBeach_Text_Listener:
	tm_de 494
	.string "My marshmallow is on fire!\p"
	.string "…I like them best that way.$"

CoraliaIsle_SouthBeach_Text_LieDown:
	tm_de 492
	.string "A sun lounger with a soft towel.\p"
	.string "Do you want to lie down for a\n"
	.string "while?$"

CoraliaIsle_SouthBeach_Text_Rested:
	tm_de 497
	.string "Sun, sea and the sound of the\n"
	.string "waves…\p"
	.string "You and your POKéMON feel\n"
	.string "wonderful!$"

CoraliaIsle_SouthBeach_Text_Beachcomber:
	tm_de 480
	.string "Every morning, the sea leaves\n"
	.string "something new on the beach. My eyes\l"
	.string "aren't what they used to be, but I\l"
	.string "still find everything!\p"
	.string "Look what I have today. It's yours!$"

CoraliaIsle_SouthBeach_Text_BeachcomberTomorrow:
	tm_de 481
	.string "Come back tomorrow! The sea never\n"
	.string "sleeps.$"

CoraliaIsle_SouthBeach_Text_Stand:
	tm_de 499
	.string "Ice cream and cold drinks! What\n"
	.string "would you like?$"

CoraliaIsle_SouthBeach_Text_Krabby1:
	tm_de 488
	.string "{TM_NAME}KRABBY: Kookie, kook!\p"
	.string "It raises its claws and blows\n"
	.string "bubbles.$"

CoraliaIsle_SouthBeach_Text_Krabby2:
	tm_de 489
	.string "KRABBY pinches your shoelace… and\n"
	.string "runs away sideways!$"

CoraliaIsle_SouthBeach_Text_Krabby3:
	tm_de 490
	.string "KRABBY carries a shell. It looks\n"
	.string "very busy. Better not disturb it!$"

CoraliaIsle_SouthBeach_Text_Wingull:
	tm_de 506
	.string "{TM_NAME}WINGULL: Pihyoh!\p"
	.string "It's staring at your BAG. Does it\n"
	.string "smell the ice cream?$"

CoraliaIsle_SouthBeach_Text_PlayerOne:
	tm_de 495
	.string "24 to 23 for me! One more point and\n"
	.string "she has to buy the ice cream!$"

CoraliaIsle_SouthBeach_Text_PlayerTwo:
	tm_de 496
	.string "He's been saying that for an hour.\n"
	.string "A KRABBY keeps running off with our\l"
	.string "ball!$"

CoraliaIsle_SouthBeach_Text_Tuber:
	tm_de 505
	.string "I'm building a castle! A KRABBY\n"
	.string "lives in it. It's the king!$"

CoraliaIsle_SouthBeach_Text_Lifeguard:
	tm_de 493
	.string "I keep an eye on the swimmers. The\n"
	.string "KRABBY keep an eye on me.\p"
	.string "They're harmless, by the way.\n"
	.string "Nobody battles them here. That's an\l"
	.string "old custom!$"

CoraliaIsle_SouthBeach_Text_Customer:
	tm_de 483
	.string "Lemonade or ice cream? Lemonade or\n"
	.string "ice cream…\p"
	.string "Oh, I'll take both!$"

CoraliaIsle_SouthBeach_Text_Gentleman:
	tm_de 487
	.string "I came here for a week. That was\n"
	.string "eleven years ago.$"

CoraliaIsle_SouthBeach_Text_SignPier:
	tm_de 498
	.string "PIER\p"
	.string "Fishing allowed. No running, the\n"
	.string "planks are wet!$"

CoraliaIsle_SouthBeach_Text_Castle:
	tm_de 482
	.string "There's a tiny crown on the highest\n"
	.string "tower.$"
