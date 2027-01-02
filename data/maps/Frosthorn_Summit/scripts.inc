Frosthorn_Summit_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Frosthorn_Summit_OnTransition
	.byte 0

Frosthorn_Summit_OnTransition:
	setflag FLAG_TEMP_HIDE_FROST_LICHT
	setflag FLAG_TEMP_HIDE_EIRA
	call_if_le VAR_FROST_STORY, 2, Frosthorn_Summit_EventScript_ShowLicht
	setflag FLAG_TEMP_HIDE_SPHEAL
	call_if_eq VAR_FROST_SPHEAL, 1, Frosthorn_Summit_EventScript_ShowSpheal
	end

Frosthorn_Summit_EventScript_ShowLicht::
	clearflag FLAG_TEMP_HIDE_FROST_LICHT
	return

@ the ICE HALL stays closed as long as the machine is running
Frosthorn_Summit_EventScript_Closed::
	lockall
	playse SE_M_GUST2
	msgbox Frosthorn_Summit_Text_Closed, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Frosthorn_Summit_Movement_M0
	waitmovement 0
	releaseall
	end

Frosthorn_Summit_EventScript_Grunt1::
	trainerbattle_single TRAINER_ISLE_LICHT_6, Frosthorn_Summit_Text_Grunt1Intro, Frosthorn_Summit_Text_Grunt1Defeat
	msgbox Frosthorn_Summit_Text_Grunt1After, MSGBOX_AUTOCLOSE
	end

Frosthorn_Summit_EventScript_Grunt2::
	trainerbattle_single TRAINER_ISLE_LICHT_7, Frosthorn_Summit_Text_Grunt2Intro, Frosthorn_Summit_Text_Grunt2Defeat
	msgbox Frosthorn_Summit_Text_Grunt2After, MSGBOX_AUTOCLOSE
	end

Frosthorn_Summit_EventScript_Solara::
	lock
	faceplayer
	goto_if_le VAR_FROST_STORY, 1, Frosthorn_Summit_EventScript_SolaraBusy
	setspeaker SP_NAME_SOLARA
	msgbox Frosthorn_Summit_Text_SolaraSees, MSGBOX_DEFAULT
	setspeaker SP_NAME_SOLARA
	msgbox Frosthorn_Summit_Text_SolaraPlan, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_SOLARA_2, Frosthorn_Summit_Text_SolaraDefeat
	lockall
	setspeaker SP_NAME_SOLARA
	msgbox Frosthorn_Summit_Text_SolaraAfter, MSGBOX_DEFAULT
	closemessage
	playse SE_EXIT
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SUMMIT_SOLARA
	removeobject LOCALID_SUMMIT_GRUNT_1
	removeobject LOCALID_SUMMIT_GRUNT_2
	setflag FLAG_TEMP_HIDE_FROST_LICHT
	clearflag FLAG_TEMP_HIDE_EIRA
	addobject LOCALID_SUMMIT_EIRA
	delay 30
	fadescreen FADE_FROM_BLACK
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_Summit_Text_EiraHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SUMMIT_EIRA, Frosthorn_Summit_Movement_M1
	applymovement LOCALID_PLAYER, Frosthorn_Summit_Movement_M2
	waitmovement 0
	playse SE_CLICK
	delay 20
	playse SE_ICE_BREAK
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	setvar VAR_FROST_STORY, 3
	msgbox Frosthorn_Summit_Text_MachineOff, MSGBOX_DEFAULT
	applymovement LOCALID_SUMMIT_EIRA, Frosthorn_Summit_Movement_M3
	waitmovement 0
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_Summit_Text_EiraHall, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_Summit_Text_EiraGoes, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject LOCALID_SUMMIT_EIRA
	setflag FLAG_TEMP_HIDE_EIRA
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

Frosthorn_Summit_EventScript_SolaraBusy::
	setspeaker SP_NAME_SOLARA
	msgbox Frosthorn_Summit_Text_SolaraBusy, MSGBOX_DEFAULT
	release
	end

Frosthorn_Summit_EventScript_Machine::
	lockall
	goto_if_ge VAR_FROST_STORY, 3, Frosthorn_Summit_EventScript_MachineRests
	msgbox Frosthorn_Summit_Text_Machine, MSGBOX_DEFAULT
	releaseall
	end

Frosthorn_Summit_EventScript_MachineRests::
	msgbox Frosthorn_Summit_Text_MachineRests, MSGBOX_DEFAULT
	releaseall
	end

@ quest 7: the northern lights. They can only be seen at night
Frosthorn_Summit_EventScript_Astronomer::
	lock
	faceplayer
	goto_if_set FLAG_FROST_Q7_DONE, Frosthorn_Summit_EventScript_AstronomerAfter
	goto_if_set FLAG_FROST_Q7_OPEN, Frosthorn_Summit_EventScript_AstronomerCheck
	msgbox Frosthorn_Summit_Text_Astronomer, MSGBOX_DEFAULT
	setflag FLAG_FROST_Q7_OPEN
Frosthorn_Summit_EventScript_AstronomerCheck::
	gettimeofday
	goto_if_ge VAR_0x8000, TIME_EVENING, Frosthorn_Summit_EventScript_Aurora
	msgbox Frosthorn_Summit_Text_AstronomerDay, MSGBOX_DEFAULT
	release
	end

Frosthorn_Summit_EventScript_Aurora::
	msgbox Frosthorn_Summit_Text_AstronomerNight, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Frosthorn_Summit_Movement_M4
	waitmovement 0
	fadeoutbgm 1
	delay 40
	playse SE_M_MORNING_SUN
	fadescreenspeed FADE_TO_WHITE, 4
	delay 30
	fadescreenspeed FADE_FROM_WHITE, 4
	msgbox Frosthorn_Summit_Text_Aurora, MSGBOX_DEFAULT
	closemessage
	fadeinbgm 1
	faceplayer
	msgbox Frosthorn_Summit_Text_AstronomerDone, MSGBOX_DEFAULT
	giveitem ITEM_SHINY_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_FROST_Q7_DONE
Frosthorn_Summit_EventScript_AstronomerAfter::
	msgbox Frosthorn_Summit_Text_AstronomerAfter, MSGBOX_DEFAULT
	release
	end

Frosthorn_Summit_EventScript_Photographer::
	lock
	faceplayer
	goto_if_set FLAG_FROST_SOUP_3, Frosthorn_Summit_EventScript_PhotographerAfter
	msgbox Frosthorn_Summit_Text_Photographer, MSGBOX_DEFAULT
	goto_if_unset FLAG_FROST_Q5_OPEN, Frosthorn_Summit_EventScript_PhotographerEnd
	playse SE_RG_BAG_POCKET
	msgbox Frosthorn_Summit_Text_PhotographerSoup, MSGBOX_DEFAULT
	setflag FLAG_FROST_SOUP_3
Frosthorn_Summit_EventScript_PhotographerAfter::
	msgbox Frosthorn_Summit_Text_PhotographerAfter, MSGBOX_DEFAULT
Frosthorn_Summit_EventScript_PhotographerEnd::
	release
	end

Frosthorn_Summit_EventScript_Pole3::
	lockall
	goto_if_set FLAG_FROST_POLE_3, Frosthorn_Summit_EventScript_PoleNew
	goto_if_unset FLAG_FROST_Q4_OPEN, Frosthorn_Summit_EventScript_PoleOld
	playse SE_M_STRING_SHOT
	delay 20
	setflag FLAG_FROST_POLE_3
	msgbox Frosthorn_Summit_Text_PoleTied, MSGBOX_DEFAULT
	releaseall
	end

Frosthorn_Summit_EventScript_PoleNew::
	msgbox Frosthorn_Summit_Text_PoleNew, MSGBOX_DEFAULT
	releaseall
	end

Frosthorn_Summit_EventScript_PoleOld::
	msgbox Frosthorn_Summit_Text_PoleOld, MSGBOX_DEFAULT
	releaseall
	end

Frosthorn_Summit_EventScript_Spheal::
	lock
	faceplayer
	playmoncry SPECIES_SPHEAL_ETERNIA, CRY_MODE_NORMAL
	msgbox Frosthorn_Summit_Text_Spheal, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_BIKE_HOP
	applymovement LOCALID_SUMMIT_SPHEAL, Frosthorn_Summit_Movement_M5
	waitmovement 0
	playse SE_FALL
	applymovement LOCALID_SUMMIT_SPHEAL, Frosthorn_Summit_Movement_M6
	waitmovement 0
	msgbox Frosthorn_Summit_Text_SphealAway, MSGBOX_DEFAULT
	closemessage
	removeobject LOCALID_SUMMIT_SPHEAL
	setvar VAR_FROST_SPHEAL, 2
	setflag FLAG_TEMP_HIDE_SPHEAL
	release
	end

Frosthorn_Summit_EventScript_ShowSpheal::
	clearflag FLAG_TEMP_HIDE_SPHEAL
	return

Frosthorn_Summit_EventScript_Bell4::
	lockall
	playfanfare MUS_OBTAIN_ITEM
	message Frosthorn_Summit_Text_Bell4
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	setflag FLAG_FROST_BELL_4
	removeobject LOCALID_SUMMIT_BELL
	releaseall
	end

Frosthorn_Summit_EventScript_Runar::
	trainerbattle_single TRAINER_ISLE_RUNAR, Frosthorn_Summit_Text_RunarIntro, Frosthorn_Summit_Text_RunarDefeat
	msgbox Frosthorn_Summit_Text_RunarAfter, MSGBOX_AUTOCLOSE
	end

Frosthorn_Summit_EventScript_Alma::
	trainerbattle_single TRAINER_ISLE_ALMA, Frosthorn_Summit_Text_AlmaIntro, Frosthorn_Summit_Text_AlmaDefeat
	msgbox Frosthorn_Summit_Text_AlmaAfter, MSGBOX_AUTOCLOSE
	end

Frosthorn_Summit_EventScript_Cryogonal::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CRYOGONAL, CRY_MODE_NORMAL
	msgbox Frosthorn_Summit_Text_Cryogonal, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Frosthorn_Summit_EventScript_SignSummit::
	msgbox Frosthorn_Summit_Text_SignSummit, MSGBOX_SIGN
	end

Frosthorn_Summit_EventScript_Gate::
	msgbox Frosthorn_Summit_Text_Gate, MSGBOX_SIGN
	end

Frosthorn_Summit_Movement_M0:
	walk_down
	step_end

Frosthorn_Summit_Movement_M1:
	walk_in_place_faster_up
	step_end

Frosthorn_Summit_Movement_M2:
	walk_in_place_faster_up
	step_end

Frosthorn_Summit_Movement_M3:
	walk_in_place_faster_left
	step_end

Frosthorn_Summit_Movement_M4:
	walk_in_place_faster_up
	step_end

Frosthorn_Summit_Movement_M5:
	jump_in_place_down
	jump_in_place_down
	step_end

Frosthorn_Summit_Movement_M6:
	walk_faster_left
	walk_faster_down
	walk_faster_left
	step_end

Frosthorn_Summit_Text_PoleTied:
	tm_de 971
	.string "You tie one of JOST's new flags to\n"
	.string "the pole. Now it can be seen from\l"
	.string "far away!$"

Frosthorn_Summit_Text_PoleNew:
	tm_de 969
	.string "A brand new flag flutters in the\n"
	.string "wind.$"

Frosthorn_Summit_Text_PoleOld:
	tm_de 970
	.string "Little flags on a pole show the way\n"
	.string "when everything is white. The storm\l"
	.string "has torn them to shreds.$"

Frosthorn_Summit_Text_Closed:
	tm_de 951
	.string "A wall of icy wind shoots out of\n"
	.string "the gate and pushes you back!\p"
	.string "As long as the machine over there\n"
	.string "is running, nobody gets in.$"

Frosthorn_Summit_Text_SolaraBusy:
	tm_de 977
	.string "Not now! Who let you up here? Go\n"
	.string "back down and get warm, little one.$"

Frosthorn_Summit_Text_SolaraSees:
	tm_de 980
	.string "…More mirrors to the north, I said!\n"
	.string "…You?!\p"
	.string "The child from the lighthouse! Do\n"
	.string "you have nothing better to do than\l"
	.string "standing in our light?$"

Frosthorn_Summit_Text_SolaraPlan:
	tm_de 979
	.string "This is the SUN CATCHER. Snow\n"
	.string "throws back every ray of light, and\l"
	.string "up here there's more snow than\l"
	.string "anywhere else. We collect it all: a\l"
	.string "light that never sets!\p"
	.string "The mountain gets colder because of\n"
	.string "it, that's true. And its GLALIE is\l"
	.string "a little upset. But what's a bit of\l"
	.string "frost compared to eternal day?\p"
	.string "You won't ruin this for me a second\n"
	.string "time!$"

Frosthorn_Summit_Text_SolaraDefeat:
	tm_de 978
	.string "Blinded… again?!$"

Frosthorn_Summit_Text_SolaraAfter:
	tm_de 976
	.string "Fine. Keep your shadows and your\n"
	.string "cold feet. We've already collected\l"
	.string "more than enough light here.\p"
	.string "The mainland is big, and so is our\n"
	.string "plan. HELIO is already waiting.\l"
	.string "Come on, everybody, back to the\l"
	.string "ship!$"

Frosthorn_Summit_Text_EiraHere:
	tm_de 955
	.string "I heard the battle all the way down\n"
	.string "at the MIRROR LAKE! You've really\l"
	.string "chased them away, all on your own.\p"
	.string "Now let's get rid of this thing.\n"
	.string "One, two…$"

Frosthorn_Summit_Text_MachineOff:
	tm_de 964
	.string "Click! The mirrors of the SUN\n"
	.string "CATCHER fold up. The humming stops.\p"
	.string "Behind you, the ice before the\n"
	.string "great gate breaks and falls into\l"
	.string "the snow!$"

Frosthorn_Summit_Text_EiraHall:
	tm_de 954
	.string "The ICE HALL is open. But listen…\n"
	.string "GLALIE is still raging. The machine\l"
	.string "is off, but its anger isn't.\p"
	.string "Only the trial can calm it down\n"
	.string "now. Let me warm up your team.$"

Frosthorn_Summit_Text_EiraGoes:
	tm_de 953
	.string "I'll wait for you inside.$"

Frosthorn_Summit_Text_Machine:
	tm_de 963
	.string "Mirrors, cables and a great glass\n"
	.string "eye that looks into the sun. It\l"
	.string "hums. The snow around it is as hard\l"
	.string "as stone.$"

Frosthorn_Summit_Text_MachineRests:
	tm_de 965
	.string "The SUN CATCHER is off. A family of\n"
	.string "SNORUNT has hung its washing on the\l"
	.string "mirrors.$"

Frosthorn_Summit_Text_Gate:
	tm_de 956
	.string "A gate of blue ice, older than any\n"
	.string "village. A face is carved into it:\l"
	.string "GLALIE.$"

Frosthorn_Summit_Text_Grunt1Intro:
	tm_de 959
	.string "Stop! No shadows beyond this point!\n"
	.string "You're bringing your own, I can see\l"
	.string "it exactly!$"

Frosthorn_Summit_Text_Grunt1Defeat:
	tm_de 958
	.string "I've been overshadowed!$"

Frosthorn_Summit_Text_Grunt1After:
	tm_de 957
	.string "White coats in the snow. Great\n"
	.string "idea. I've already lost two\l"
	.string "colleagues, we just can't find\l"
	.string "them!$"

Frosthorn_Summit_Text_Grunt2Intro:
	tm_de 962
	.string "Do you know how many lamps I had to\n"
	.string "carry up here? Somebody is going to\l"
	.string "pay for that. You!$"

Frosthorn_Summit_Text_Grunt2Defeat:
	tm_de 961
	.string "My fuse has blown!$"

Frosthorn_Summit_Text_Grunt2After:
	tm_de 960
	.string "The brochure said “a bright\n"
	.string "future”. It didn't say anything\l"
	.string "about minus twenty degrees.$"

Frosthorn_Summit_Text_Astronomer:
	tm_de 944
	.string "Welcome to the highest seat in the\n"
	.string "whole isle! I study the northern\l"
	.string "lights.\p"
	.string "Some say they're the dreams of the\n"
	.string "POKéMON that sleep under the snow.\l"
	.string "I say they're particles from the\l"
	.string "sun. My grandma's version is\l"
	.string "prettier.$"

Frosthorn_Summit_Text_AstronomerDay:
	tm_de 946
	.string "By day there's nothing to see, of\n"
	.string "course. Come back in the evening or\l"
	.string "at night, when it's dark!$"

Frosthorn_Summit_Text_AstronomerNight:
	tm_de 948
	.string "You've come at exactly the right\n"
	.string "time. Look up. And be quiet…$"

Frosthorn_Summit_Text_Aurora:
	tm_de 949
	.string "Green ribbons of light drift across\n"
	.string "the sky. Then violet ones, then\l"
	.string "pink.\p"
	.string "All your POKéMON have come out to\n"
	.string "watch. Nobody says a word.$"

Frosthorn_Summit_Text_AstronomerDone:
	tm_de 947
	.string "…Every time, I forget to take\n"
	.string "notes.\p"
	.string "This stone fell into the snow on a\n"
	.string "night like this. It still glows a\l"
	.string "little. Take it, as a memory!$"

Frosthorn_Summit_Text_AstronomerAfter:
	tm_de 945
	.string "EINAR, the GYM LEADER of FIRNHEIM,\n"
	.string "comes up here almost every night.\l"
	.string "He says the lights tell him how to\l"
	.string "battle.$"

Frosthorn_Summit_Text_Photographer:
	tm_de 966
	.string "One more picture… My finger is\n"
	.string "frozen to the shutter button.\l"
	.string "Click. Click. Click. I can't stop!$"

Frosthorn_Summit_Text_PhotographerSoup:
	tm_de 968
	.string "Is that soup? Hold the bowl against\n"
	.string "my finger, please!\p"
	.string "…It's loose! And now give it to me.\n"
	.string "Sluuurp!$"

Frosthorn_Summit_Text_PhotographerAfter:
	tm_de 967
	.string "4218 pictures of the same mountain.\n"
	.string "One of them has to be good!$"

Frosthorn_Summit_Text_Spheal:
	tm_de 981
	.string "SPHEAL: Spheal?\p"
	.string "A SPHEAL with a red ribbon around\n"
	.string "its belly. That's the runaway from\l"
	.string "FIRNHEIM!$"

Frosthorn_Summit_Text_SphealAway:
	tm_de 982
	.string "It takes a run-up and rolls down\n"
	.string "the stairs, all the way to the\l"
	.string "SNOWFIELD!$"

Frosthorn_Summit_Text_Bell4:
	tm_de 950
	.string "A little sleigh bell! It rings as\n"
	.string "clear as ice.\p"
	.string "The wind has carried it all the way\n"
	.string "up here.$"

Frosthorn_Summit_Text_Cryogonal:
	tm_de 952
	.string "CRYOGONAL: Kriii…\p"
	.string "It hangs in the air like a frozen\n"
	.string "star and mirrors your face six\l"
	.string "times.$"

Frosthorn_Summit_Text_SignSummit:
	tm_de 975
	.string "FROSTHORN SUMMIT\p"
	.string "NORTH: ICE HALL, home of the totem\p"
	.string "Please be quiet. The mountain is\n"
	.string "listening.$"

Frosthorn_Summit_Text_RunarIntro:
	tm_de 974
	.string "I punch ice. Ice punches back.\n"
	.string "That's how I've become strong!$"

Frosthorn_Summit_Text_RunarDefeat:
	tm_de 973
	.string "Cracked!$"

Frosthorn_Summit_Text_RunarAfter:
	tm_de 972
	.string "Those people in white have brought\n"
	.string "a machine. I punched it. My hand\l"
	.string "still hurts.$"

Frosthorn_Summit_Text_AlmaIntro:
	tm_de 943
	.string "I saw you coming. In the ice. Three\n"
	.string "days ago. You were wearing the same\l"
	.string "hat.$"

Frosthorn_Summit_Text_AlmaDefeat:
	tm_de 942
	.string "I saw that coming, too. I just\n"
	.string "didn't want to believe it.$"

Frosthorn_Summit_Text_AlmaAfter:
	tm_de 941
	.string "The mountain dreams of four fires.\n"
	.string "HARE, BEAR, WHALE, STAR. I don't\l"
	.string "know what it means. Maybe you will.$"
