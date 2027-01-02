Palmera_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Palmera_OnTransition
	.byte 0

Palmera_OnTransition:
	setflag FLAG_VISITED_PALMERA
	call_if_le VAR_PALMERA_STORY, 1, Palmera_EventScript_StillOnTheBeach
	end

@ they are with KAIA (see tide.py)
Palmera_EventScript_StillOnTheBeach::
	setflag FLAG_TEMP_HIDE_LINNEA
	return

Palmera_EventScript_Linnea::
	lock
	faceplayer
	call_if_unset FLAG_RECEIVED_FRIENDSHIP_BAND, CoraliaIsle_EventScript_LinneaBand
	setspeaker SP_NAME_LINNEA
	msgbox Palmera_Text_Linnea, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

Palmera_EventScript_Corvin::
	lock
	faceplayer
	setspeaker SP_NAME_CORVIN
	msgbox Palmera_Text_Corvin, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

Palmera_EventScript_EastWorker::
	msgbox Palmera_Text_EastWorker, MSGBOX_NPC
	end

Palmera_EventScript_SouthWorker::
	msgbox Palmera_Text_SouthWorker, MSGBOX_NPC
	end

Palmera_EventScript_Granny::
	msgbox Palmera_Text_Granny, MSGBOX_NPC
	end

Palmera_EventScript_Girl::
	msgbox Palmera_Text_Girl, MSGBOX_NPC
	end

Palmera_EventScript_Pupil::
	msgbox Palmera_Text_Pupil, MSGBOX_NPC
	end

Palmera_EventScript_Woman::
	msgbox Palmera_Text_Woman, MSGBOX_NPC
	end

Palmera_EventScript_Man::
	msgbox Palmera_Text_Man, MSGBOX_NPC
	end

Palmera_EventScript_Comfey::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_COMFEY, CRY_MODE_NORMAL
	msgbox Palmera_Text_Comfey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Palmera_EventScript_Pikipek::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PIKIPEK, CRY_MODE_NORMAL
	msgbox Palmera_Text_Pikipek, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Palmera_EventScript_SignVillage::
	msgbox Palmera_Text_SignVillage, MSGBOX_SIGN
	end

Palmera_EventScript_SignArena::
	msgbox Palmera_Text_SignArena, MSGBOX_SIGN
	end

Palmera_EventScript_SignSchool::
	msgbox Palmera_Text_SignSchool, MSGBOX_SIGN
	end

Palmera_EventScript_SignSouth::
	msgbox Palmera_Text_SignSouth, MSGBOX_SIGN
	end

Palmera_EventScript_SignEast::
	msgbox Palmera_Text_SignEast, MSGBOX_SIGN
	end

Palmera_EventScript_School::
	msgbox Palmera_Text_School, MSGBOX_SIGN
	end

Palmera_EventScript_Gate::
	msgbox Palmera_Text_Gate, MSGBOX_SIGN
	end

Palmera_EventScript_Fountain::
	msgbox Palmera_Text_Fountain, MSGBOX_SIGN
	end

Palmera_EventScript_South::
	msgbox Palmera_Text_South, MSGBOX_SIGN
	end

Palmera_EventScript_East::
	msgbox Palmera_Text_East, MSGBOX_SIGN
	end

Palmera_Text_Linnea:
	tm_de 1453
	.string "I was first! And what do I get for\n"
	.string "it? A closed door!\p"
	.string "The GYM is under water, it says.\n"
	.string "Under water! Do you think that's\l"
	.string "part of it?\p"
	.string "I'm going to look at every single\n"
	.string "hut first. They're made of palm\l"
	.string "leaves, {PLAYER}! Palm leaves!$"

Palmera_Text_Corvin:
	tm_de 1446
	.string "Closed. I planned for everything:\n"
	.string "tactics, order, weather. Not for a\l"
	.string "padlock.\p"
	.string "I'll use the time and train on the\n"
	.string "beach. You should do the same.\p"
	.string "…And yes, I paid for the noodles.$"

Palmera_Text_EastWorker:
	tm_de 1448
	.string "Stop! The road to the east is\n"
	.string "closed. Last night's storm has\l"
	.string "knocked the trees over like\l"
	.string "matches.\p"
	.string "We're clearing them away. It'll\n"
	.string "take a while yet!$"

Palmera_Text_SouthWorker:
	tm_de 1464
	.string "No way through to the south. The\n"
	.string "bridge has been washed away!\p"
	.string "Until the new one is finished,\n"
	.string "everybody stays in PALMERA. There\l"
	.string "are worse things!$"

Palmera_Text_Granny:
	tm_de 1452
	.string "Nine huts, nine families. We\n"
	.string "rethatch the roofs together every\l"
	.string "spring. One hut a day, and on the\l"
	.string "tenth day we have a feast!$"

Palmera_Text_Girl:
	tm_de 1451
	.string "The people in white were here, too!\n"
	.string "They asked where the sun rises the\l"
	.string "brightest.\p"
	.string "I said: “In the east.” They really\n"
	.string "wrote that down!$"

Palmera_Text_Pupil:
	tm_de 1456
	.string "The TRAINERS' SCHOOL is still\n"
	.string "closed. Holidays!\p"
	.string "…I'm only standing here to make\n"
	.string "sure it stays that way.$"

Palmera_Text_Woman:
	tm_de 1465
	.string "In a hammock, you sleep like on the\n"
	.string "waves. You just mustn't turn over!$"

Palmera_Text_Man:
	tm_de 1454
	.string "When the torches burn in the\n"
	.string "evening, the whole village smells\l"
	.string "of coconut oil. I wouldn't want to\l"
	.string "live anywhere else!$"

Palmera_Text_Comfey:
	tm_de 1445
	.string "COMFEY: Fiii!\p"
	.string "It puts a flower behind your ear.$"

Palmera_Text_Pikipek:
	tm_de 1455
	.string "PIKIPEK: Pek-pek-pek!\p"
	.string "It's knocking on the barrier as if\n"
	.string "it wanted to come in.$"

Palmera_Text_SignVillage:
	tm_de 1462
	.string "PALMERA\p"
	.string "“Nine huts, one sea, no worries.”$"

Palmera_Text_SignArena:
	tm_de 1458
	.string "POKéMON GYM OF PALMERA\p"
	.string "“Closed! The tide was higher than\n"
	.string "our doorstep. We're still pumping.”$"

Palmera_Text_SignSchool:
	tm_de 1460
	.string "TRAINERS' SCHOOL\p"
	.string "“Closed for the holidays. Enjoy the\n"
	.string "sea!”$"

Palmera_Text_SignSouth:
	tm_de 1461
	.string "SOUTH: closed\p"
	.string "“Bridge washed away”$"

Palmera_Text_SignEast:
	tm_de 1459
	.string "EAST: closed\p"
	.string "“Storm damage”$"

Palmera_Text_School:
	tm_de 1457
	.string "A wooden bar lies across the door.\n"
	.string "Through the window, you can see\l"
	.string "chairs on the tables.$"

Palmera_Text_Gate:
	tm_de 1450
	.string "A big padlock hangs on the door.\n"
	.string "Something gurgles behind it.\p"
	.string "The GYM isn't open yet.$"

Palmera_Text_Fountain:
	tm_de 1449
	.string "Fresh water from the hills.\n"
	.string "Somebody has let flowers float in\l"
	.string "it.$"

Palmera_Text_South:
	tm_de 1463
	.string "The road is closed.$"

Palmera_Text_East:
	tm_de 1447
	.string "The road is closed.$"
