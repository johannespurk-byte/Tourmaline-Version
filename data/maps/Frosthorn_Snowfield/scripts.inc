Frosthorn_Snowfield_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Frosthorn_Snowfield_OnTransition
	.byte 0

Frosthorn_Snowfield_OnTransition:
	call_if_ge VAR_FROST_STORY, 6, Frosthorn_Snowfield_EventScript_NoWall
	setflag FLAG_TEMP_HIDE_SPHEAL
	call_if_eq VAR_FROST_SPHEAL, 2, Frosthorn_Snowfield_EventScript_ShowSpheal
	end

Frosthorn_Snowfield_EventScript_NoWall::
	setflag FLAG_TEMP_HIDE_FROST_WALL
	return

@ the way to the village is closed until GLALIE has calmed down
Frosthorn_Snowfield_EventScript_Wall::
	lockall
	waitse
	playmoncry SPECIES_AVALUGG, CRY_MODE_NORMAL
	msgbox Frosthorn_Snowfield_Text_Wall, MSGBOX_DEFAULT
	waitmoncry
	goto_if_ge VAR_FROST_STORY, 2, Frosthorn_Snowfield_EventScript_WallKnown
	releaseall
	end

Frosthorn_Snowfield_EventScript_WallKnown::
	msgbox Frosthorn_Snowfield_Text_WallKnown, MSGBOX_DEFAULT
	releaseall
	end

@ quest 6: the giant under the ice. And he is one of those who wait for soup (quest 5)
Frosthorn_Snowfield_EventScript_Fisher::
	lock
	faceplayer
	call_if_set FLAG_FROST_Q5_OPEN, Frosthorn_Snowfield_EventScript_FisherSoup
	goto_if_set FLAG_FROST_Q6_DONE, Frosthorn_Snowfield_EventScript_FisherAfter
	goto_if_set FLAG_FROST_GIFT_5, Frosthorn_Snowfield_EventScript_FisherDone
	goto_if_set FLAG_FROST_Q6_OPEN, Frosthorn_Snowfield_EventScript_FisherAgain
	msgbox Frosthorn_Snowfield_Text_Fisher, MSGBOX_DEFAULT
	setflag FLAG_FROST_Q6_OPEN
Frosthorn_Snowfield_EventScript_FisherAgain::
	msgbox Frosthorn_Snowfield_Text_FisherAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Frosthorn_Snowfield_EventScript_FisherNo
	closemessage
	playse SE_RG_BAG_POCKET
	delay 60
	msgbox Frosthorn_Snowfield_Text_FisherWaits, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 4
	playse SE_M_EARTHQUAKE
	special ShakeCamera
	waitstate
	playmoncry SPECIES_CETITAN, CRY_MODE_ENCOUNTER
	msgbox Frosthorn_Snowfield_Text_FisherGiant, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_CETITAN, 25, ITEM_NEVER_MELT_ICE
	dowildbattle
	setflag FLAG_FROST_GIFT_5
Frosthorn_Snowfield_EventScript_FisherDone::
	msgbox Frosthorn_Snowfield_Text_FisherDone, MSGBOX_DEFAULT
	giveitem ITEM_MYSTIC_WATER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_FROST_Q6_DONE
Frosthorn_Snowfield_EventScript_FisherAfter::
	msgbox Frosthorn_Snowfield_Text_FisherAfter, MSGBOX_DEFAULT
	release
	end

Frosthorn_Snowfield_EventScript_FisherNo::
	msgbox Frosthorn_Snowfield_Text_FisherNo, MSGBOX_DEFAULT
	release
	end

Frosthorn_Snowfield_EventScript_FisherSoup::
	goto_if_set FLAG_FROST_SOUP_2, Common_EventScript_NopReturn
	playse SE_RG_BAG_POCKET
	msgbox Frosthorn_Snowfield_Text_FisherSoup, MSGBOX_DEFAULT
	setflag FLAG_FROST_SOUP_2
	return

Frosthorn_Snowfield_EventScript_Pole1::
	lockall
	goto_if_set FLAG_FROST_POLE_1, Frosthorn_Snowfield_EventScript_PoleNew
	goto_if_unset FLAG_FROST_Q4_OPEN, Frosthorn_Snowfield_EventScript_PoleOld
	playse SE_M_STRING_SHOT
	delay 20
	setflag FLAG_FROST_POLE_1
	msgbox Frosthorn_Snowfield_Text_PoleTied, MSGBOX_DEFAULT
	releaseall
	end

Frosthorn_Snowfield_EventScript_PoleNew::
	msgbox Frosthorn_Snowfield_Text_PoleNew, MSGBOX_DEFAULT
	releaseall
	end

Frosthorn_Snowfield_EventScript_PoleOld::
	msgbox Frosthorn_Snowfield_Text_PoleOld, MSGBOX_DEFAULT
	releaseall
	end

Frosthorn_Snowfield_EventScript_Pole2::
	lockall
	goto_if_set FLAG_FROST_POLE_2, Frosthorn_Snowfield_EventScript_PoleNew
	goto_if_unset FLAG_FROST_Q4_OPEN, Frosthorn_Snowfield_EventScript_PoleOld
	playse SE_M_STRING_SHOT
	delay 20
	setflag FLAG_FROST_POLE_2
	msgbox Frosthorn_Snowfield_Text_PoleTied, MSGBOX_DEFAULT
	releaseall
	end

Frosthorn_Snowfield_EventScript_Spheal::
	lock
	faceplayer
	playmoncry SPECIES_SPHEAL_ETERNIA, CRY_MODE_NORMAL
	msgbox Frosthorn_Snowfield_Text_Spheal, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_BIKE_HOP
	applymovement LOCALID_SNOWFIELD_SPHEAL, Frosthorn_Snowfield_Movement_M0
	waitmovement 0
	playse SE_FALL
	applymovement LOCALID_SNOWFIELD_SPHEAL, Frosthorn_Snowfield_Movement_M1
	waitmovement 0
	msgbox Frosthorn_Snowfield_Text_SphealAway, MSGBOX_DEFAULT
	closemessage
	removeobject LOCALID_SNOWFIELD_SPHEAL
	setvar VAR_FROST_SPHEAL, 3
	setflag FLAG_TEMP_HIDE_SPHEAL
	release
	end

Frosthorn_Snowfield_EventScript_ShowSpheal::
	clearflag FLAG_TEMP_HIDE_SPHEAL
	return

Frosthorn_Snowfield_EventScript_Bell2::
	lockall
	playfanfare MUS_OBTAIN_ITEM
	message Frosthorn_Snowfield_Text_Bell2
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	setflag FLAG_FROST_BELL_2
	removeobject LOCALID_SNOWFIELD_BELL_1
	releaseall
	end

Frosthorn_Snowfield_EventScript_Bell3::
	lockall
	playfanfare MUS_OBTAIN_ITEM
	message Frosthorn_Snowfield_Text_Bell3
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	setflag FLAG_FROST_BELL_3
	removeobject LOCALID_SNOWFIELD_BELL_2
	releaseall
	end

Frosthorn_Snowfield_EventScript_Lasse::
	trainerbattle_single TRAINER_ISLE_LASSE, Frosthorn_Snowfield_Text_LasseIntro, Frosthorn_Snowfield_Text_LasseDefeat
	msgbox Frosthorn_Snowfield_Text_LasseAfter, MSGBOX_AUTOCLOSE
	end

Frosthorn_Snowfield_EventScript_Svea::
	trainerbattle_single TRAINER_ISLE_SVEA, Frosthorn_Snowfield_Text_SveaIntro, Frosthorn_Snowfield_Text_SveaDefeat
	msgbox Frosthorn_Snowfield_Text_SveaAfter, MSGBOX_AUTOCLOSE
	end

Frosthorn_Snowfield_EventScript_Ivo::
	trainerbattle_single TRAINER_ISLE_IVO, Frosthorn_Snowfield_Text_IvoIntro, Frosthorn_Snowfield_Text_IvoDefeat
	msgbox Frosthorn_Snowfield_Text_IvoAfter, MSGBOX_AUTOCLOSE
	end

Frosthorn_Snowfield_EventScript_Greta::
	trainerbattle_single TRAINER_ISLE_GRETA, Frosthorn_Snowfield_Text_GretaIntro, Frosthorn_Snowfield_Text_GretaDefeat
	msgbox Frosthorn_Snowfield_Text_GretaAfter, MSGBOX_AUTOCLOSE
	end

Frosthorn_Snowfield_EventScript_Nils::
	trainerbattle_single TRAINER_ISLE_NILS, Frosthorn_Snowfield_Text_NilsIntro, Frosthorn_Snowfield_Text_NilsDefeat
	msgbox Frosthorn_Snowfield_Text_NilsAfter, MSGBOX_AUTOCLOSE
	end

Frosthorn_Snowfield_EventScript_Delibird::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DELIBIRD, CRY_MODE_NORMAL
	msgbox Frosthorn_Snowfield_Text_Delibird, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Frosthorn_Snowfield_EventScript_Snorunt::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SNORUNT, CRY_MODE_NORMAL
	msgbox Frosthorn_Snowfield_Text_Snorunt, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Frosthorn_Snowfield_EventScript_SignField::
	msgbox Frosthorn_Snowfield_Text_SignField, MSGBOX_SIGN
	end

Frosthorn_Snowfield_EventScript_SignFork::
	msgbox Frosthorn_Snowfield_Text_SignFork, MSGBOX_SIGN
	end

Frosthorn_Snowfield_EventScript_SignLake::
	msgbox Frosthorn_Snowfield_Text_SignLake, MSGBOX_SIGN
	end

Frosthorn_Snowfield_EventScript_Hole::
	msgbox Frosthorn_Snowfield_Text_Hole, MSGBOX_SIGN
	end

Frosthorn_Snowfield_Movement_M0:
	jump_in_place_down
	jump_in_place_down
	step_end

Frosthorn_Snowfield_Movement_M1:
	walk_faster_left
	walk_faster_down
	walk_faster_left
	step_end

Frosthorn_Snowfield_Text_PoleTied:
	tm_de 929
	.string "You tie one of JOST's new flags to\n"
	.string "the pole. Now it can be seen from\l"
	.string "far away!$"

Frosthorn_Snowfield_Text_PoleNew:
	tm_de 927
	.string "A brand new flag flutters in the\n"
	.string "wind.$"

Frosthorn_Snowfield_Text_PoleOld:
	tm_de 928
	.string "Little flags on a pole show the way\n"
	.string "when everything is white. The storm\l"
	.string "has torn them to shreds.$"

Frosthorn_Snowfield_Text_Wall:
	tm_de 939
	.string "AVALUGG: Grrrummm…\p"
	.string "A huge AVALUGG and its little one\n"
	.string "have lain down right across the way\l"
	.string "to FIRNHEIM. They don't move an\l"
	.string "inch.$"

Frosthorn_Snowfield_Text_WallKnown:
	tm_de 940
	.string "They're guarding the village from\n"
	.string "the storm! They will only leave\l"
	.string "when GLALIE has calmed down.$"

Frosthorn_Snowfield_Text_Fisher:
	tm_de 906
	.string "Psst! Not so loud! There's\n"
	.string "something under the ice.\p"
	.string "For three weeks I've been sitting\n"
	.string "at this hole. Something keeps\l"
	.string "eating my bait, my hook and\l"
	.string "yesterday even my sandwich. It must\l"
	.string "be gigantic!$"

Frosthorn_Snowfield_Text_FisherAsk:
	tm_de 908
	.string "My arms are tired. Would you hold\n"
	.string "the line for a moment?\p"
	.string "But be warned: if it bites, it\n"
	.string "bites!$"

Frosthorn_Snowfield_Text_FisherNo:
	tm_de 911
	.string "I understand. I'm a bit scared\n"
	.string "myself.$"

Frosthorn_Snowfield_Text_FisherWaits:
	tm_de 913
	.string "You hold the line…\p"
	.string "…\p"
	.string "… …\p"
	.string "Nothing. Or wait… the ice is\n"
	.string "humming!$"

Frosthorn_Snowfield_Text_FisherGiant:
	tm_de 910
	.string "The ice bursts open! A CETITAN, as\n"
	.string "big as a boat, comes up out of the\l"
	.string "deep!$"

Frosthorn_Snowfield_Text_FisherDone:
	tm_de 909
	.string "Did you see that? DID YOU SEE THAT?\n"
	.string "So it was a CETITAN who ate my\l"
	.string "sandwich!\p"
	.string "Nobody at home is going to believe\n"
	.string "me. This was hanging on the hook\l"
	.string "afterwards. It's yours!$"

Frosthorn_Snowfield_Text_FisherAfter:
	tm_de 907
	.string "Since then, I always throw a second\n"
	.string "sandwich into the hole. We're\l"
	.string "friends now.$"

Frosthorn_Snowfield_Text_FisherSoup:
	tm_de 912
	.string "Wait, what smells so good? Soup\n"
	.string "from the HUT! For me?\p"
	.string "Sluuurp… Now I can sit here for\n"
	.string "another three weeks!$"

Frosthorn_Snowfield_Text_Spheal:
	tm_de 934
	.string "SPHEAL: Spheal!\p"
	.string "It rolled all the way down here! It\n"
	.string "seems to think this is a game.$"

Frosthorn_Snowfield_Text_SphealAway:
	tm_de 935
	.string "And off it rolls again, across the\n"
	.string "field and down the SLOPE!$"

Frosthorn_Snowfield_Text_Bell2:
	tm_de 903
	.string "A little sleigh bell! It rings as\n"
	.string "clear as ice.\p"
	.string "It was stuck in a snowdrift.$"

Frosthorn_Snowfield_Text_Bell3:
	tm_de 904
	.string "A little sleigh bell! It rings as\n"
	.string "clear as ice.\p"
	.string "It lay behind a boulder.$"

Frosthorn_Snowfield_Text_Delibird:
	tm_de 905
	.string "DELIBIRD: Deli, deli!\p"
	.string "It rummages in its sack and finds…\n"
	.string "a used handkerchief.$"

Frosthorn_Snowfield_Text_Snorunt:
	tm_de 933
	.string "SNORUNT: Brrr! Brrr!\p"
	.string "It's trembling, but it's smiling.\n"
	.string "It likes the cold.$"

Frosthorn_Snowfield_Text_SignField:
	tm_de 930
	.string "SNOWFIELD\p"
	.string "NORTH: SUMMIT\p"
	.string "EAST: FIRNHEIM\p"
	.string "SOUTH: MOUNTAIN HUT$"

Frosthorn_Snowfield_Text_SignFork:
	tm_de 931
	.string "EAST: FIRNHEIM, the village in the\n"
	.string "snow\p"
	.string "“A warm bath for cold feet!”$"

Frosthorn_Snowfield_Text_SignLake:
	tm_de 932
	.string "MIRROR LAKE\p"
	.string "Who steps onto the ice slides until\n"
	.string "something stops them. Don't blame\l"
	.string "the lake!$"

Frosthorn_Snowfield_Text_Hole:
	tm_de 917
	.string "A round hole in the ice. Something\n"
	.string "down there is breathing…$"

Frosthorn_Snowfield_Text_LasseIntro:
	tm_de 923
	.string "I run through the snow barefoot!\n"
	.string "Well, almost. In socks. Two pairs.$"

Frosthorn_Snowfield_Text_LasseDefeat:
	tm_de 922
	.string "My socks are wet!$"

Frosthorn_Snowfield_Text_LasseAfter:
	tm_de 921
	.string "If you keep moving, you don't\n"
	.string "freeze. That's true for battles,\l"
	.string "too!$"

Frosthorn_Snowfield_Text_SveaIntro:
	tm_de 938
	.string "Every snowflake is unique. So is\n"
	.string "every defeat. Would you like one?$"

Frosthorn_Snowfield_Text_SveaDefeat:
	tm_de 937
	.string "This one was mine, then.$"

Frosthorn_Snowfield_Text_SveaAfter:
	tm_de 936
	.string "I draw snowflakes. Nineteen hundred\n"
	.string "so far. They hold very still, until\l"
	.string "they melt.$"

Frosthorn_Snowfield_Text_IvoIntro:
	tm_de 920
	.string "I'm looking for the lost TENT of\n"
	.string "the mountain. It's green, and it's\l"
	.string "said to appear only in a storm!$"

Frosthorn_Snowfield_Text_IvoDefeat:
	tm_de 919
	.string "A riddle more, a victory less.$"

Frosthorn_Snowfield_Text_IvoAfter:
	tm_de 918
	.string "What do you mean, it belongs to a\n"
	.string "camper down there? You've just\l"
	.string "ruined my life's work!$"

Frosthorn_Snowfield_Text_GretaIntro:
	tm_de 916
	.string "I was already skating on this lake\n"
	.string "when your grandma was still in\l"
	.string "nappies. Come here, little one!$"

Frosthorn_Snowfield_Text_GretaDefeat:
	tm_de 915
	.string "Well, well. Good footwork!$"

Frosthorn_Snowfield_Text_GretaAfter:
	tm_de 914
	.string "In all my years, the FROSTHORN has\n"
	.string "never been as angry as now.\l"
	.string "Somebody has woken it up, and not\l"
	.string "gently.$"

Frosthorn_Snowfield_Text_NilsIntro:
	tm_de 926
	.string "I built a snow fort! Whoever wants\n"
	.string "to get past has to battle the king!$"

Frosthorn_Snowfield_Text_NilsDefeat:
	tm_de 925
	.string "The fort has fallen!$"

Frosthorn_Snowfield_Text_NilsAfter:
	tm_de 924
	.string "People in white coats went up to\n"
	.string "the summit. They didn't even look\l"
	.string "at my fort. How rude!$"
