CoraliaIsle_SouthBeach_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_SouthBeach_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CoraliaIsle_SouthBeach_OnResume
	.byte 0

CoraliaIsle_SouthBeach_OnTransition:
	setflag FLAG_VISITED_CORALIA_ISLE
	call CoraliaIsle_EventScript_CheckRoutes
	special Tourmaline_SetCampfire
	call_if_lt VAR_CORALIA_STATE, 3, CoraliaIsle_SouthBeach_EventScript_NoBoat
	call CoraliaIsle_SouthBeach_EventScript_ShowFarewell
	end

@ The boat comes at the end of the story (see finale.py); games that left the isle with an older version always have it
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
	call_if_ge VAR_CORALIA_TOWER, 15, CoraliaIsle_SouthBeach_EventScript_AskPalmera
	goto_if_lt VAR_CORALIA_STATE, 3, CoraliaIsle_SouthBeach_EventScript_StayHere
	call CoraliaIsle_SouthBeach_EventScript_AskTrip
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_SouthBeach_EventScript_StayHere
	msgbox CoraliaIsle_SouthBeach_Text_AllAboard, MSGBOX_DEFAULT
	closemessage
	call CoraliaIsle_EventScript_ShipSounds
	warp MAP_LITTLEROOT_TOWN, 9, 11
	waitstate
	release
	end

CoraliaIsle_SouthBeach_EventScript_AskPalmera::
	msgbox CoraliaIsle_SouthBeach_Text_Palmera, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Common_EventScript_NopReturn
	msgbox CoraliaIsle_SouthBeach_Text_AllAboard, MSGBOX_DEFAULT
	closemessage
	call CoraliaIsle_EventScript_ShipSounds
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 14
	setvar VAR_0x8006, 41
	special Tourmaline_StartCrossing
	waitstate
	end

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


CoraliaIsle_SouthBeach_EventScript_ShowFarewell::
	setflag FLAG_TEMP_HIDE_FAREWELL
	goto_if_lt VAR_CORALIA_TOWER, 14, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_BOAT
	goto_if_ge VAR_CORALIA_TOWER, 16, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_HIDE_FAREWELL
	goto_if_eq VAR_CORALIA_TOWER, 14, Common_EventScript_NopReturn
	setobjectxyperm LOCALID_PIER_MOM, 43, 16
	setobjectxyperm LOCALID_PIER_LINNEA, 46, 16
	setobjectxyperm LOCALID_PIER_CORVIN, 46, 17
	setobjectxyperm LOCALID_PIER_DAD, 43, 17
	setobjectmovementtype LOCALID_PIER_MOM, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype LOCALID_PIER_LINNEA, MOVEMENT_TYPE_FACE_LEFT
	setobjectmovementtype LOCALID_PIER_CORVIN, MOVEMENT_TYPE_FACE_LEFT
	setobjectmovementtype LOCALID_PIER_DAD, MOVEMENT_TYPE_FACE_RIGHT
	return

CoraliaIsle_SouthBeach_EventScript_Farewell0::
	lockall
	applymovement LOCALID_PLAYER, CoraliaIsle_SouthBeach_Movement_M0
	waitmovement 0
	goto CoraliaIsle_SouthBeach_EventScript_Farewell
	end

CoraliaIsle_SouthBeach_EventScript_Farewell1::
	lockall
	applymovement LOCALID_PLAYER, CoraliaIsle_SouthBeach_Movement_M1
	waitmovement 0
	goto CoraliaIsle_SouthBeach_EventScript_Farewell
	end

CoraliaIsle_SouthBeach_EventScript_Farewell2::
	lockall
	goto CoraliaIsle_SouthBeach_EventScript_Farewell
	end

CoraliaIsle_SouthBeach_EventScript_Farewell3::
	lockall
	applymovement LOCALID_PLAYER, CoraliaIsle_SouthBeach_Movement_M2
	waitmovement 0
	goto CoraliaIsle_SouthBeach_EventScript_Farewell
	end

CoraliaIsle_SouthBeach_EventScript_Farewell::
	applymovement LOCALID_PLAYER, CoraliaIsle_SouthBeach_Movement_M3
	waitmovement 0
	setspeaker SP_NAME_MOM
	msgbox CoraliaIsle_SouthBeach_Text_MomPacked, MSGBOX_DEFAULT
	setspeaker SP_NAME_DAD
	msgbox CoraliaIsle_SouthBeach_Text_DadProud, MSGBOX_DEFAULT
	call CoraliaIsle_SouthBeach_EventScript_MomGives
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_SouthBeach_Text_LinneaReady, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_BRENDAN, FALSE
	applymovement LOCALID_PIER_CORVIN, CoraliaIsle_SouthBeach_Movement_M4
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_SouthBeach_Text_CorvinStop, MSGBOX_DEFAULT
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_SouthBeach_Text_CorvinWhy, MSGBOX_DEFAULT
	closemessage
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_SouthBeach_Text_CorvinGo, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_CORVIN_3, CoraliaIsle_SouthBeach_Text_CorvinDefeat
	lockall
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_SouthBeach_Text_CorvinAfter, MSGBOX_DEFAULT
	applymovement LOCALID_PIER_LINNEA, CoraliaIsle_SouthBeach_Movement_M5
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_SouthBeach_Text_LinneaHug, MSGBOX_DEFAULT
	applymovement LOCALID_PIER_CORVIN, CoraliaIsle_SouthBeach_Movement_M6
	waitmovement 0
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_SouthBeach_Text_CorvinNoHug, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	setvar VAR_CORALIA_TOWER, 15
	fadescreen FADE_TO_BLACK
	setobjectxy LOCALID_PIER_MOM, 43, 16
	setobjectxy LOCALID_PIER_LINNEA, 46, 16
	setobjectxy LOCALID_PIER_CORVIN, 46, 17
	setobjectxy LOCALID_PIER_DAD, 43, 17
	turnobject LOCALID_PIER_MOM, DIR_EAST
	turnobject LOCALID_PIER_LINNEA, DIR_WEST
	turnobject LOCALID_PIER_CORVIN, DIR_WEST
	turnobject LOCALID_PIER_DAD, DIR_EAST
	savebgm MUS_DUMMY
	fadedefaultbgm
	delay 20
	fadescreen FADE_FROM_BLACK
	setspeaker SP_NAME_MOM
	msgbox CoraliaIsle_SouthBeach_Text_MomGoodbye, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_SouthBeach_EventScript_MomGives::
	goto_if_set FLAG_RECEIVED_MOM_COIN, Common_EventScript_NopReturn
	setspeaker SP_NAME_MOM
	msgbox CoraliaIsle_SouthBeach_Text_MomGives, MSGBOX_DEFAULT
	giveitem ITEM_AMULET_COIN
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_MOM_COIN
	return

CoraliaIsle_SouthBeach_EventScript_Mom::
	lock
	faceplayer
	call CoraliaIsle_SouthBeach_EventScript_MomGives
	setspeaker SP_NAME_MOM
	msgbox CoraliaIsle_SouthBeach_Text_MomGoodbye, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_Dad::
	lock
	faceplayer
	setspeaker SP_NAME_DAD
	msgbox CoraliaIsle_SouthBeach_Text_DadGoodbye, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_Linnea::
	lock
	faceplayer
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_SouthBeach_Text_LinneaBoat, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_EventScript_Corvin::
	lock
	faceplayer
	setspeaker SP_NAME_CORVIN
	msgbox CoraliaIsle_SouthBeach_Text_CorvinBoat, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_SouthBeach_Movement_M0:
	walk_right
	walk_right
	walk_in_place_faster_down
	step_end

CoraliaIsle_SouthBeach_Movement_M1:
	walk_right
	walk_in_place_faster_down
	step_end

CoraliaIsle_SouthBeach_Movement_M2:
	walk_left
	walk_in_place_faster_down
	step_end

CoraliaIsle_SouthBeach_Movement_M3:
	walk_in_place_faster_down
	step_end

CoraliaIsle_SouthBeach_Movement_M4:
	walk_in_place_faster_down
	delay_16
	walk_in_place_faster_up
	step_end

CoraliaIsle_SouthBeach_Movement_M5:
	walk_in_place_faster_right
	step_end

CoraliaIsle_SouthBeach_Movement_M6:
	walk_in_place_faster_left
	step_end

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

CoraliaIsle_SouthBeach_Text_MomPacked:
	tm_de 652
	.string "There you are, my darling! LINNEA\n"
	.string "has told us everything. All of it!\l"
	.string "The lighthouse, the people in\l"
	.string "white…\p"
	.string "I've packed you sandwiches for\n"
	.string "three days. And socks!$"

CoraliaIsle_SouthBeach_Text_DadProud:
	tm_de 637
	.string "When I was your age, I stood on\n"
	.string "this very pier, too. My knees were\l"
	.string "shaking.\p"
	.string "Yours aren't. I'm proud of you,\n"
	.string "{PLAYER}.$"

CoraliaIsle_SouthBeach_Text_MomGives:
	tm_de 650
	.string "And this has brought our family\n"
	.string "luck for ages. Let a POKéMON hold\l"
	.string "it, then you'll never go hungry!$"

CoraliaIsle_SouthBeach_Text_LinneaReady:
	tm_de 648
	.string "I have my pillow, my swimsuit and\n"
	.string "eleven kinds of biscuits. We can\l"
	.string "go!$"

CoraliaIsle_SouthBeach_Text_CorvinStop:
	tm_de 633
	.string "Wait. Nobody boards this boat yet.$"

CoraliaIsle_SouthBeach_Text_CorvinWhy:
	tm_de 634
	.string "In the LAB, I lost. In MOSSGROVE, I\n"
	.string "lost. I went through it every\l"
	.string "single night: my team was right, my\l"
	.string "moves were right.\p"
	.string "So it has to be me. I don't want to\n"
	.string "take that over the sea with me,\l"
	.string "{PLAYER}!\p"
	.string "Battle me one last time on this\n"
	.string "isle. Both of us at full strength!$"

CoraliaIsle_SouthBeach_Text_CorvinGo:
	tm_de 631
	.string "No calculations today. Today I'm\n"
	.string "simply battling!$"

CoraliaIsle_SouthBeach_Text_CorvinDefeat:
	tm_de 630
	.string "…And yet that was my best battle.$"

CoraliaIsle_SouthBeach_Text_CorvinAfter:
	tm_de 628
	.string "Strange. I've lost, and I'm not\n"
	.string "even angry.\p"
	.string "My grandfather always said: “A\n"
	.string "rival is a friend who doesn't let\l"
	.string "you sleep.” I thought that was\l"
	.string "nonsense.$"

CoraliaIsle_SouthBeach_Text_LinneaHug:
	tm_de 647
	.string "CORVIN! Did you just say “friend”?\n"
	.string "Come here, I have to hug you!$"

CoraliaIsle_SouthBeach_Text_CorvinNoHug:
	tm_de 632
	.string "I was quoting! That was a\n"
	.string "quotation!$"

CoraliaIsle_SouthBeach_Text_MomGoodbye:
	tm_de 651
	.string "Write to us from time to time! And\n"
	.string "come home whenever you like. Your\l"
	.string "bed is always made.\p"
	.string "The sailor is waiting at the end of\n"
	.string "the pier!$"

CoraliaIsle_SouthBeach_Text_DadGoodbye:
	tm_de 636
	.string "If the sea gets rough, look at the\n"
	.string "light behind you. It'll be burning\l"
	.string "for you every night.$"

CoraliaIsle_SouthBeach_Text_LinneaBoat:
	tm_de 646
	.string "Look, WINGULL are flying ahead of\n"
	.string "us! Come on, {PLAYER}, talk to the\l"
	.string "sailor!$"

CoraliaIsle_SouthBeach_Text_CorvinBoat:
	tm_de 629
	.string "There's a GYM in PALMERA. I'll be\n"
	.string "the first one in, just so you know.$"

CoraliaIsle_SouthBeach_Text_Palmera:
	tm_de 653
	.string "Ahoy, {PLAYER}! The sea is calm,\n"
	.string "and the wind is blowing towards the\l"
	.string "mainland.\p"
	.string "Shall we sail to PALMERA?$"

CoraliaIsle_SouthBeach_Text_Trip:
	tm_de 663
	.string "Ahoy, {PLAYER}! Shall I take you to\n"
	.string "LITTLEROOT TOWN?$"

CoraliaIsle_SouthBeach_Text_AllAboard:
	tm_de 624
	.string "All aboard! Cast off!$"

CoraliaIsle_SouthBeach_Text_StayHere:
	tm_de 659
	.string "Enjoy the sun a bit longer. I'm not\n"
	.string "going anywhere.$"

CoraliaIsle_SouthBeach_Text_FireOut:
	tm_de 639
	.string "A camp fire, neatly stacked. Only\n"
	.string "cold ashes are left from last\l"
	.string "night.\p"
	.string "It will be lit again in the\n"
	.string "evening.$"

CoraliaIsle_SouthBeach_Text_FireBurns:
	tm_de 638
	.string "The camp fire crackles. It's cosy\n"
	.string "and warm here.\p"
	.string "Sparks rise up to the stars.$"

CoraliaIsle_SouthBeach_Text_Story1:
	tm_de 660
	.string "…and then the GASTLY said: “I'm not\n"
	.string "scary at all. I'm only looking for\l"
	.string "my hat!”\p"
	.string "Hahaha! And since that night, a hat\n"
	.string "has been hanging in the lighthouse.$"

CoraliaIsle_SouthBeach_Text_Story2:
	tm_de 661
	.string "They say a mighty dragon of the sea\n"
	.string "sleeps in the lake in the woods.\p"
	.string "It left its stone high above the\n"
	.string "waterfall. Only those who climb the\l"
	.string "water will ever hold it.$"

CoraliaIsle_SouthBeach_Text_Story3:
	tm_de 662
	.string "At night, the big PALOSSAND on the\n"
	.string "west beach tells the little ones a\l"
	.string "bedtime story.\p"
	.string "You don't believe me? Then listen\n"
	.string "to the wind!$"

CoraliaIsle_SouthBeach_Text_Listener:
	tm_de 649
	.string "My marshmallow is on fire!\p"
	.string "…I like them best that way.$"

CoraliaIsle_SouthBeach_Text_LieDown:
	tm_de 644
	.string "A sun lounger with a soft towel.\p"
	.string "Do you want to lie down for a\n"
	.string "while?$"

CoraliaIsle_SouthBeach_Text_Rested:
	tm_de 656
	.string "Sun, sea and the sound of the\n"
	.string "waves…\p"
	.string "You and your POKéMON feel\n"
	.string "wonderful!$"

CoraliaIsle_SouthBeach_Text_Beachcomber:
	tm_de 625
	.string "Every morning, the sea leaves\n"
	.string "something new on the beach. My eyes\l"
	.string "aren't what they used to be, but I\l"
	.string "still find everything!\p"
	.string "Look what I have today. It's yours!$"

CoraliaIsle_SouthBeach_Text_BeachcomberTomorrow:
	tm_de 626
	.string "Come back tomorrow! The sea never\n"
	.string "sleeps.$"

CoraliaIsle_SouthBeach_Text_Stand:
	tm_de 658
	.string "Ice cream and cold drinks! What\n"
	.string "would you like?$"

CoraliaIsle_SouthBeach_Text_Krabby1:
	tm_de 641
	.string "{TM_NAME}KRABBY: Kookie, kook!\p"
	.string "It raises its claws and blows\n"
	.string "bubbles.$"

CoraliaIsle_SouthBeach_Text_Krabby2:
	tm_de 642
	.string "KRABBY pinches your shoelace… and\n"
	.string "runs away sideways!$"

CoraliaIsle_SouthBeach_Text_Krabby3:
	tm_de 643
	.string "KRABBY carries a shell. It looks\n"
	.string "very busy. Better not disturb it!$"

CoraliaIsle_SouthBeach_Text_Wingull:
	tm_de 665
	.string "{TM_NAME}WINGULL: Pihyoh!\p"
	.string "It's staring at your BAG. Does it\n"
	.string "smell the ice cream?$"

CoraliaIsle_SouthBeach_Text_PlayerOne:
	tm_de 654
	.string "24 to 23 for me! One more point and\n"
	.string "she has to buy the ice cream!$"

CoraliaIsle_SouthBeach_Text_PlayerTwo:
	tm_de 655
	.string "He's been saying that for an hour.\n"
	.string "A KRABBY keeps running off with our\l"
	.string "ball!$"

CoraliaIsle_SouthBeach_Text_Tuber:
	tm_de 664
	.string "I'm building a castle! A KRABBY\n"
	.string "lives in it. It's the king!$"

CoraliaIsle_SouthBeach_Text_Lifeguard:
	tm_de 645
	.string "I keep an eye on the swimmers. The\n"
	.string "KRABBY keep an eye on me.\p"
	.string "They're harmless, by the way.\n"
	.string "Nobody battles them here. That's an\l"
	.string "old custom!$"

CoraliaIsle_SouthBeach_Text_Customer:
	tm_de 635
	.string "Lemonade or ice cream? Lemonade or\n"
	.string "ice cream…\p"
	.string "Oh, I'll take both!$"

CoraliaIsle_SouthBeach_Text_Gentleman:
	tm_de 640
	.string "I came here for a week. That was\n"
	.string "eleven years ago.$"

CoraliaIsle_SouthBeach_Text_SignPier:
	tm_de 657
	.string "PIER\p"
	.string "Fishing allowed. No running, the\n"
	.string "planks are wet!$"

CoraliaIsle_SouthBeach_Text_Castle:
	tm_de 627
	.string "There's a tiny crown on the highest\n"
	.string "tower.$"
