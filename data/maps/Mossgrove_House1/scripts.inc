Mossgrove_House1_MapScripts::
	.byte 0

Mossgrove_House1_EventScript_Carver::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE01_GET, Mossgrove_House1_EventScript_CarverCarves
	goto_if_defeated TRAINER_ISLE_RABAN, Mossgrove_House1_EventScript_RabanBeaten
	setspeaker SP_NAME_RABAN
	msgbox Mossgrove_House1_Text_RabanBadge, MSGBOX_DEFAULT
	setspeaker SP_NAME_RABAN
	msgbox Mossgrove_House1_Text_RabanSerica, MSGBOX_DEFAULT
	setspeaker SP_NAME_RABAN
	msgbox Mossgrove_House1_Text_RabanAsks, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Mossgrove_House1_EventScript_RabanWaits
	setspeaker SP_NAME_RABAN
	msgbox Mossgrove_House1_Text_RabanBegins, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_RABAN, Mossgrove_House1_Text_RabanDefeat
	lock
	setspeaker SP_NAME_RABAN
	msgbox Mossgrove_House1_Text_RabanSecret, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
Mossgrove_House1_EventScript_RabanBeaten::
	call_if_unset FLAG_RECEIVED_RABAN_GIFT, Mossgrove_House1_EventScript_RabanGives
	goto_if_ge VAR_CORALIA_NIGHT, 4, Mossgrove_House1_EventScript_RabanProud
	setspeaker SP_NAME_RABAN
	msgbox Mossgrove_House1_Text_RabanAfter, MSGBOX_DEFAULT
	release
	end

Mossgrove_House1_EventScript_RabanGives::
	setspeaker SP_NAME_RABAN
	msgbox Mossgrove_House1_Text_RabanGives, MSGBOX_DEFAULT
	giveitem ITEM_SHARP_BEAK
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_RABAN_GIFT
	return

Mossgrove_House1_EventScript_RabanProud::
	setspeaker SP_NAME_RABAN
	msgbox Mossgrove_House1_Text_RabanProud, MSGBOX_DEFAULT
	release
	end

Mossgrove_House1_EventScript_RabanWaits::
	setspeaker SP_NAME_RABAN
	msgbox Mossgrove_House1_Text_RabanWaits, MSGBOX_DEFAULT
	release
	end

Mossgrove_House1_EventScript_CarverCarves::
	goto_if_eq VAR_CORALIA_DREAM, 0, Mossgrove_House1_EventScript_CarverJustCarves
	goto_if_eq VAR_CORALIA_DREAM, 5, Mossgrove_House1_EventScript_CarverChair
	goto_if_ne VAR_CORALIA_DREAM, 3, Mossgrove_House1_EventScript_CarverShutters
	goto_if_set FLAG_DREAM_RING, Mossgrove_House1_EventScript_CarverHurry
	msgbox Mossgrove_House1_Text_CarverRing, MSGBOX_DEFAULT
	closemessage
	playse SE_M_CUT
	delay 40
	playse SE_M_CUT
	delay 40
	playfanfare MUS_OBTAIN_ITEM
	message Mossgrove_House1_Text_GotRing
	waitmessage
	waitfanfare
	setflag FLAG_DREAM_RING
Mossgrove_House1_EventScript_CarverHurry::
	msgbox Mossgrove_House1_Text_CarverHurry, MSGBOX_DEFAULT
	release
	end

Mossgrove_House1_EventScript_CarverShutters::
	msgbox Mossgrove_House1_Text_CarverShutters, MSGBOX_DEFAULT
	release
	end

Mossgrove_House1_EventScript_CarverChair::
	msgbox Mossgrove_House1_Text_CarverChair, MSGBOX_DEFAULT
	release
	end

Mossgrove_House1_EventScript_CarverJustCarves::
	msgbox Mossgrove_House1_Text_Carver, MSGBOX_DEFAULT
	release
	end

Mossgrove_House1_EventScript_Boy::
	msgbox Mossgrove_House1_Text_Boy, MSGBOX_NPC
	end

Mossgrove_House1_Text_RabanBadge:
	tm_de 1083
	.string "Is that the SILK BADGE? Let me see…\p"
	.string "Mine were made of wood. I carved\n"
	.string "them myself, back when I was still\l"
	.string "the LEADER of this GYM. I'm RABAN.\l"
	.string "CORVIN is my grandson.$"

Mossgrove_House1_Text_RabanSerica:
	tm_de 1089
	.string "SERICA learned from me. She wove\n"
	.string "her very first net between my chair\l"
	.string "legs. I was sitting on the chair.\p"
	.string "ETERNIA has eighteen GYMS, one for\n"
	.string "each type. I've seen them all. Only\l"
	.string "this one lies out here in the\l"
	.string "middle of the sea.$"

Mossgrove_House1_Text_RabanAsks:
	tm_de 1082
	.string "My old birds haven't flown in\n"
	.string "years. They keep looking at you,\l"
	.string "though.\p"
	.string "Would you do an old man the favour\n"
	.string "of a battle?$"

Mossgrove_House1_Text_RabanBegins:
	tm_de 1084
	.string "Then open the window, my child!\n"
	.string "It's going to get windy in here!$"

Mossgrove_House1_Text_RabanDefeat:
	tm_de 1085
	.string "Hahaha! I had almost forgotten how\n"
	.string "good that feels!$"

Mossgrove_House1_Text_RabanSecret:
	tm_de 1088
	.string "CORVIN believes I never lost a\n"
	.string "battle. That's why he thinks he\l"
	.string "mustn't lose, either.\p"
	.string "The truth is: I lost two hundred\n"
	.string "and twelve times. I carved a notch\l"
	.string "for each one. Up there, on the\l"
	.string "beam!\p"
	.string "I've never told him. I was too\n"
	.string "proud. An old fool, that's what I\l"
	.string "am.$"

Mossgrove_House1_Text_RabanGives:
	tm_de 1086
	.string "Take this. It belonged to my very\n"
	.string "first bird. It lost with me two\l"
	.string "hundred and twelve times and never\l"
	.string "complained once.$"

Mossgrove_House1_Text_RabanAfter:
	tm_de 1081
	.string "A rival is a friend who doesn't let\n"
	.string "you sleep. Look after my grandson,\l"
	.string "will you?\p"
	.string "And now I'm going to write him a\n"
	.string "letter. It'll be a long one.$"

Mossgrove_House1_Text_RabanProud:
	tm_de 1087
	.string "CORVIN was here before he left. He\n"
	.string "looked at the beam for a long time\l"
	.string "and counted all the notches.\p"
	.string "Then he carved three of his own\n"
	.string "next to them. And he laughed,\l"
	.string "{PLAYER}. He laughed!$"

Mossgrove_House1_Text_RabanWaits:
	tm_de 1090
	.string "Come back when you have time. I'll\n"
	.string "oil the hinges of my SKARMORY until\l"
	.string "then.$"

Mossgrove_House1_Text_CarverShutters:
	tm_de 1079
	.string "Close the door, quickly! The mist\n"
	.string "mustn't get in!\p"
	.string "My bones told me this morning:\n"
	.string "close the shutters. I always listen\l"
	.string "to my bones.$"

Mossgrove_House1_Text_CarverRing:
	tm_de 1078
	.string "A ring of wood that knows many\n"
	.string "stories? For SERICA?\p"
	.string "Then it has to be this one. She\n"
	.string "wove her very first net between the\l"
	.string "legs of this chair, you know. I was\l"
	.string "sitting on it.\p"
	.string "Hm. I can stand, too.$"

Mossgrove_House1_Text_GotRing:
	tm_de 1080
	.string "{PLAYER} received a RING of old\n"
	.string "wood!$"

Mossgrove_House1_Text_CarverHurry:
	tm_de 1077
	.string "Tell me… is there a boy out there\n"
	.string "with a face as if he'd bitten into\l"
	.string "a lemon? Is he still standing?\p"
	.string "Of course he is. He's as stubborn\n"
	.string "as I am. Hurry!$"

Mossgrove_House1_Text_CarverChair:
	tm_de 1076
	.string "I'm carving a new chair. The one\n"
	.string "over there was supposed to be a\l"
	.string "TORCHIC, but it's quite\l"
	.string "comfortable.\p"
	.string "At night, there's humming from the\n"
	.string "well now. A lullaby. I've never\l"
	.string "slept so well.$"

Mossgrove_House1_Text_Carver:
	tm_de 1075
	.string "I carve POKéMON out of fallen\n"
	.string "branches. The one over there was\l"
	.string "supposed to be a TORCHIC.\p"
	.string "Now it's a chair.$"

Mossgrove_House1_Text_Boy:
	tm_de 1074
	.string "Our door always creaks. Grandpa\n"
	.string "says that's the wood telling\l"
	.string "stories.$"
