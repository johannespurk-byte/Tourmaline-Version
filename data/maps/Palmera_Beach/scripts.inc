Palmera_Beach_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Palmera_Beach_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Palmera_Beach_OnFrame
	.byte 0

Palmera_Beach_OnTransition:
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_CORVIN
	call_if_eq VAR_CORALIA_TOWER, 15, Palmera_Beach_EventScript_ShowRivals
	end

Palmera_Beach_EventScript_ShowRivals::
	clearflag FLAG_TEMP_HIDE_LINNEA
	clearflag FLAG_TEMP_HIDE_CORVIN
	return

Palmera_Beach_OnFrame:
	map_script_2 VAR_CORALIA_TOWER, 15, Palmera_Beach_EventScript_Arrival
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
	setspeaker SP_NAME_LINNEA
	msgbox Palmera_Beach_Text_LinneaRace, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PALMERA_BEACH_LINNEA, Palmera_Beach_Movement_M1
	delay 40
	setspeaker SP_NAME_CORVIN
	msgbox Palmera_Beach_Text_CorvinSighs, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PALMERA_BEACH_CORVIN, Palmera_Beach_Movement_M2
	waitmovement 0
	removeobject LOCALID_PALMERA_BEACH_LINNEA
	removeobject LOCALID_PALMERA_BEACH_CORVIN
	setflag FLAG_TEMP_HIDE_LINNEA
	setflag FLAG_TEMP_HIDE_CORVIN
	setvar VAR_CORALIA_TOWER, 16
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

Palmera_Beach_EventScript_Sailor::
	lock
	faceplayer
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

Palmera_Beach_Text_LinneaArrived:
	tm_de 1013
	.string "Land ho! {PLAYER}, that's it! The\n"
	.string "mainland of ETERNIA!\p"
	.string "Smell that! Salt, coconut and…\n"
	.string "fried noodles!$"

Palmera_Beach_Text_CorvinArrived:
	tm_de 1002
	.string "The village behind the beach is\n"
	.string "PALMERA. According to my notes, it\l"
	.string "has the second GYM.\p"
	.string "And according to my notes, LINNEA\n"
	.string "was seasick for exactly forty\l"
	.string "minutes.$"

Palmera_Beach_Text_LinneaRace:
	tm_de 1014
	.string "You wrote that down?! Just you\n"
	.string "wait!\p"
	.string "The last one at the GYM pays for\n"
	.string "the noodles!$"

Palmera_Beach_Text_CorvinSighs:
	tm_de 1003
	.string "…I don't race.\p"
	.string "…But I'm certainly not paying for\n"
	.string "the noodles, either.$"

Palmera_Beach_Text_BackHome:
	tm_de 998
	.string "Ahoy, {PLAYER}! Are you homesick?\p"
	.string "Shall I take you back to CORALIA\n"
	.string "ISLE?$"

Palmera_Beach_Text_AllAboard:
	tm_de 997
	.string "All aboard! Cast off!$"

Palmera_Beach_Text_StayHere:
	tm_de 1030
	.string "All right. The boat stays here.$"

Palmera_Beach_Text_LeniIntro:
	tm_de 1011
	.string "This is my beach! Whoever wants to\n"
	.string "cross it has to battle!$"

Palmera_Beach_Text_LeniDefeat:
	tm_de 1010
	.string "Boo! You trampled my castle!$"

Palmera_Beach_Text_LeniAfter:
	tm_de 1009
	.string "Okay, you may use my beach. But\n"
	.string "only the left half!$"

Palmera_Beach_Text_RicoIntro:
	tm_de 1025
	.string "I swam here from CORALIA ISLE! And\n"
	.string "I still have breath for a battle!$"

Palmera_Beach_Text_RicoDefeat:
	tm_de 1024
	.string "…Now I'm out of breath.$"

Palmera_Beach_Text_RicoAfter:
	tm_de 1023
	.string "Next time I'll take the boat. Don't\n"
	.string "tell anyone!$"

Palmera_Beach_Text_MarisolIntro:
	tm_de 1017
	.string "I dance with my POKéMON at every\n"
	.string "sunset. You're a bit early, but\l"
	.string "let's dance!$"

Palmera_Beach_Text_MarisolDefeat:
	tm_de 1016
	.string "You're stepping on my toes!$"

Palmera_Beach_Text_MarisolAfter:
	tm_de 1015
	.string "ORICORIO changes its dance with\n"
	.string "every nectar. Mine likes the fiery\l"
	.string "one best.$"

Palmera_Beach_Text_PedroIntro:
	tm_de 1020
	.string "Everything that bites here is\n"
	.string "poisonous, armed or a dragon. Want\l"
	.string "to see?$"

Palmera_Beach_Text_PedroDefeat:
	tm_de 1019
	.string "And you're a big fish, too!$"

Palmera_Beach_Text_PedroRod:
	tm_de 1021
	.string "Whoever reels ME in has earned\n"
	.string "something better than a stick with\l"
	.string "a string. Here, my good one! It\l"
	.string "gets deeper down.$"

Palmera_Beach_Text_PedroAfter:
	tm_de 1018
	.string "In the evening we light the fire\n"
	.string "and I tell them how big it was. It\l"
	.string "gets bigger every evening.$"

Palmera_Beach_Text_JaroIntro:
	tm_de 1008
	.string "On your way to the GYM? Then you\n"
	.string "have to get past me first. I've\l"
	.string "been training here for weeks!$"

Palmera_Beach_Text_JaroDefeat:
	tm_de 1007
	.string "Weeks! All those weeks!$"

Palmera_Beach_Text_JaroAfter:
	tm_de 1006
	.string "Doesn't matter. The GYM is closed\n"
	.string "at the moment, anyway. I have time\l"
	.string "to get better!$"

Palmera_Beach_Text_Lifeguard:
	tm_de 1012
	.string "You can see the lighthouse of\n"
	.string "CORALIA from up there at night.\l"
	.string "It's been burning brightly again\l"
	.string "since yesterday!$"

Palmera_Beach_Text_Boy:
	tm_de 999
	.string "I'm digging for a treasure! So far\n"
	.string "I've found: a spoon, a KRABBY, the\l"
	.string "same KRABBY again.$"

Palmera_Beach_Text_Customer:
	tm_de 1004
	.string "In the tall grass between the\n"
	.string "dunes, POKéMON are roaming that you\l"
	.string "won't find on your isle!$"

Palmera_Beach_Text_Slowpoke:
	tm_de 1028
	.string "SLOWPOKE: …\p"
	.string "…\p"
	.string "…Slow?$"

Palmera_Beach_Text_Pelipper:
	tm_de 1022
	.string "PELIPPER: Peliii!\p"
	.string "Something is moving inside its\n"
	.string "beak.$"

Palmera_Beach_Text_Stand:
	tm_de 1029
	.string "Ice cream and cold drinks! What\n"
	.string "would you like?$"

Palmera_Beach_Text_SignPier:
	tm_de 1027
	.string "PIER OF PALMERA\p"
	.string "Boats to CORALIA ISLE$"

Palmera_Beach_Text_SignBeach:
	tm_de 1026
	.string "PALMERA BEACH\p"
	.string "EAST: PALMERA$"

Palmera_Beach_Text_Castle:
	tm_de 1001
	.string "A sand castle with a tiny flag. On\n"
	.string "it, it says: “LENI's castle! Hands\l"
	.string "off!”$"

Palmera_Beach_Text_Canoe:
	tm_de 1000
	.string "A canoe, carved from a single\n"
	.string "trunk. Yellow shells shine along\l"
	.string "its side.$"

Palmera_Beach_Text_Fire:
	tm_de 1005
	.string "The ashes are still warm. It smells\n"
	.string "of grilled fish.$"
