Frosthorn_IceHall_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Frosthorn_IceHall_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, Frosthorn_IceHall_OnLoad
	.byte 0

Frosthorn_IceHall_OnTransition:
	setflag FLAG_TEMP_HIDE_FROST_TOTEM
	setrespawn HEAL_LOCATION_FROST_HALL
	call_if_le VAR_FROST_STORY, 4, Frosthorn_IceHall_EventScript_NewTry
	call_if_ge VAR_FROST_STORY, 6, Frosthorn_IceHall_EventScript_Over
	end

@ whoever leaves the hall before all four fires burn starts again
Frosthorn_IceHall_EventScript_NewTry::
	setvar VAR_FROST_FLAMES, 0
	return

Frosthorn_IceHall_EventScript_Over::
	setrespawn HEAL_LOCATION_FIRNHEIM
	setflag FLAG_TEMP_HIDE_EIRA
	return

Frosthorn_IceHall_OnLoad:
	call Frosthorn_IceHall_EventScript_DrawFires
	end

Frosthorn_IceHall_EventScript_DrawFires::
	call_if_ge VAR_FROST_FLAMES, 1, Frosthorn_IceHall_EventScript_HareLit
	call_if_ge VAR_FROST_FLAMES, 2, Frosthorn_IceHall_EventScript_BearLit
	call_if_ge VAR_FROST_FLAMES, 3, Frosthorn_IceHall_EventScript_WhaleLit
	call_if_ge VAR_FROST_FLAMES, 4, Frosthorn_IceHall_EventScript_StarLit
	return

Frosthorn_IceHall_EventScript_HareLit::
	setmetatile 23, 10, 0x24B, TRUE
	setmetatile 23, 11, 0x23E, TRUE
	return

Frosthorn_IceHall_EventScript_BearLit::
	setmetatile 6, 19, 0x24A, TRUE
	setmetatile 6, 20, 0x23E, TRUE
	return

Frosthorn_IceHall_EventScript_WhaleLit::
	setmetatile 8, 11, 0x24C, TRUE
	setmetatile 8, 12, 0x23E, TRUE
	return

Frosthorn_IceHall_EventScript_StarLit::
	setmetatile 22, 18, 0x24B, TRUE
	setmetatile 22, 19, 0x23E, TRUE
	return

Frosthorn_IceHall_EventScript_AllOut::
	setmetatile 23, 10, 0x23C, TRUE
	setmetatile 23, 11, 0x23E, TRUE
	setmetatile 6, 19, 0x23F, TRUE
	setmetatile 6, 20, 0x23E, TRUE
	setmetatile 8, 11, 0x23D, TRUE
	setmetatile 8, 12, 0x23E, TRUE
	setmetatile 22, 18, 0x23C, TRUE
	setmetatile 22, 19, 0x23E, TRUE
	return

Frosthorn_IceHall_EventScript_Hare::
	lockall
	msgbox Frosthorn_IceHall_Text_Hare, MSGBOX_DEFAULT
	goto_if_le VAR_FROST_STORY, 3, Frosthorn_IceHall_EventScript_BowlNotYet
	goto_if_ge VAR_FROST_FLAMES, 1, Frosthorn_IceHall_EventScript_BowlBurns
	msgbox Frosthorn_IceHall_Text_BowlAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Frosthorn_IceHall_EventScript_HallRelease
	closemessage
	playse SE_M_FLAMETHROWER
	goto_if_ne VAR_FROST_FLAMES, 0, Frosthorn_IceHall_EventScript_WrongFire
	call Frosthorn_IceHall_EventScript_HareLit
	goto Frosthorn_IceHall_EventScript_RightFire
	end

Frosthorn_IceHall_EventScript_Bear::
	lockall
	msgbox Frosthorn_IceHall_Text_Bear, MSGBOX_DEFAULT
	goto_if_le VAR_FROST_STORY, 3, Frosthorn_IceHall_EventScript_BowlNotYet
	goto_if_ge VAR_FROST_FLAMES, 2, Frosthorn_IceHall_EventScript_BowlBurns
	msgbox Frosthorn_IceHall_Text_BowlAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Frosthorn_IceHall_EventScript_HallRelease
	closemessage
	playse SE_M_FLAMETHROWER
	goto_if_ne VAR_FROST_FLAMES, 1, Frosthorn_IceHall_EventScript_WrongFire
	call Frosthorn_IceHall_EventScript_BearLit
	goto Frosthorn_IceHall_EventScript_RightFire
	end

Frosthorn_IceHall_EventScript_Whale::
	lockall
	msgbox Frosthorn_IceHall_Text_Whale, MSGBOX_DEFAULT
	goto_if_le VAR_FROST_STORY, 3, Frosthorn_IceHall_EventScript_BowlNotYet
	goto_if_ge VAR_FROST_FLAMES, 3, Frosthorn_IceHall_EventScript_BowlBurns
	call_if_unset FLAG_FROST_GUARD_1, Frosthorn_IceHall_EventScript_GuardWhale
	msgbox Frosthorn_IceHall_Text_BowlAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Frosthorn_IceHall_EventScript_HallRelease
	closemessage
	playse SE_M_FLAMETHROWER
	goto_if_ne VAR_FROST_FLAMES, 2, Frosthorn_IceHall_EventScript_WrongFire
	call Frosthorn_IceHall_EventScript_WhaleLit
	goto Frosthorn_IceHall_EventScript_RightFire
	end

Frosthorn_IceHall_EventScript_GuardWhale::
	closemessage
	playmoncry SPECIES_CUBCHOO, CRY_MODE_ENCOUNTER
	msgbox Frosthorn_IceHall_Text_GuardWhale, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_CUBCHOO, 22
	dowildbattle
	setflag FLAG_FROST_GUARD_1
	return

Frosthorn_IceHall_EventScript_Star::
	lockall
	msgbox Frosthorn_IceHall_Text_Star, MSGBOX_DEFAULT
	goto_if_le VAR_FROST_STORY, 3, Frosthorn_IceHall_EventScript_BowlNotYet
	goto_if_ge VAR_FROST_FLAMES, 4, Frosthorn_IceHall_EventScript_BowlBurns
	call_if_unset FLAG_FROST_GUARD_2, Frosthorn_IceHall_EventScript_GuardStar
	msgbox Frosthorn_IceHall_Text_BowlAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Frosthorn_IceHall_EventScript_HallRelease
	closemessage
	playse SE_M_FLAMETHROWER
	goto_if_ne VAR_FROST_FLAMES, 3, Frosthorn_IceHall_EventScript_WrongFire
	call Frosthorn_IceHall_EventScript_StarLit
	goto Frosthorn_IceHall_EventScript_RightFire
	end

Frosthorn_IceHall_EventScript_GuardStar::
	closemessage
	playmoncry SPECIES_CRYOGONAL, CRY_MODE_ENCOUNTER
	msgbox Frosthorn_IceHall_Text_GuardStar, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_CRYOGONAL, 22
	dowildbattle
	setflag FLAG_FROST_GUARD_2
	return

Frosthorn_IceHall_EventScript_BowlNotYet::
	msgbox Frosthorn_IceHall_Text_BowlNotYet, MSGBOX_DEFAULT
Frosthorn_IceHall_EventScript_HallRelease::
	releaseall
	end

Frosthorn_IceHall_EventScript_BowlBurns::
	msgbox Frosthorn_IceHall_Text_BowlBurns, MSGBOX_DEFAULT
	releaseall
	end

Frosthorn_IceHall_EventScript_RightFire::
	addvar VAR_FROST_FLAMES, 1
	special DrawWholeMapView
	delay 30
	goto_if_eq VAR_FROST_FLAMES, 4, Frosthorn_IceHall_EventScript_AllBurn
	playse SE_SUCCESS
	msgbox Frosthorn_IceHall_Text_RightFire, MSGBOX_DEFAULT
	releaseall
	end

Frosthorn_IceHall_EventScript_AllBurn::
	setvar VAR_FROST_STORY, 5
	playfanfare MUS_OBTAIN_TMHM
	message Frosthorn_IceHall_Text_AllBurn
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	releaseall
	end

@ the wrong fire: a gust of wind blows out everything, and a SNORUNT laughs at it
Frosthorn_IceHall_EventScript_WrongFire::
	delay 30
	playse SE_M_GUST2
	setvar VAR_FROST_FLAMES, 0
	call Frosthorn_IceHall_EventScript_AllOut
	special DrawWholeMapView
	delay 30
	playmoncry SPECIES_SNORUNT, CRY_MODE_ENCOUNTER
	msgbox Frosthorn_IceHall_Text_WrongFire, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_SNORUNT, 21
	dowildbattle
	releaseall
	end

Frosthorn_IceHall_EventScript_Explain::
	lockall
	applymovement LOCALID_PLAYER, Frosthorn_IceHall_Movement_M0
	applymovement LOCALID_HALL_EIRA, Frosthorn_IceHall_Movement_M1
	waitmovement 0
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_Welcome, MSGBOX_DEFAULT
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_Task, MSGBOX_DEFAULT
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_Rhyme, MSGBOX_DEFAULT
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_Advice, MSGBOX_DEFAULT
	setvar VAR_FROST_STORY, 4
	setrespawn HEAL_LOCATION_FROST_HALL
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	releaseall
	end

Frosthorn_IceHall_EventScript_Eira::
	lock
	faceplayer
	goto_if_eq VAR_FROST_STORY, 3, Frosthorn_IceHall_EventScript_EiraExplains
	goto_if_ge VAR_FROST_STORY, 5, Frosthorn_IceHall_EventScript_EiraReady
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_AskRhyme, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Frosthorn_IceHall_EventScript_EiraHeals
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_Rhyme, MSGBOX_DEFAULT
Frosthorn_IceHall_EventScript_EiraHeals::
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_Warm, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	release
	end

Frosthorn_IceHall_EventScript_EiraExplains::
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_Welcome, MSGBOX_DEFAULT
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_Task, MSGBOX_DEFAULT
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_Rhyme, MSGBOX_DEFAULT
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_Advice, MSGBOX_DEFAULT
	setvar VAR_FROST_STORY, 4
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	release
	end

Frosthorn_IceHall_EventScript_EiraReady::
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_Ready, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	release
	end

@ ---------------------------------------------------------------- the totem

Frosthorn_IceHall_EventScript_Altar::
	lockall
	goto_if_ge VAR_FROST_STORY, 6, Frosthorn_IceHall_EventScript_AltarAfter
	goto_if_eq VAR_FROST_STORY, 5, Frosthorn_IceHall_EventScript_Call
	msgbox Frosthorn_IceHall_Text_Altar, MSGBOX_DEFAULT
	releaseall
	end

Frosthorn_IceHall_EventScript_AltarAfter::
	msgbox Frosthorn_IceHall_Text_AltarAfter, MSGBOX_DEFAULT
	releaseall
	end

Frosthorn_IceHall_EventScript_Call::
	msgbox Frosthorn_IceHall_Text_CallAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Frosthorn_IceHall_EventScript_HallRelease
	closemessage
	fadeoutbgm 1
	delay 20
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 4
	playse SE_M_EARTHQUAKE
	special ShakeCamera
	waitstate
	msgbox Frosthorn_IceHall_Text_Rumbling, MSGBOX_DEFAULT
	closemessage
	playse SE_ICE_BREAK
	fadescreen FADE_TO_WHITE
	clearflag FLAG_TEMP_HIDE_FROST_TOTEM
	addobject LOCALID_HALL_TOTEM
	delay 20
	playse SE_M_ICY_WIND
	fadescreen FADE_FROM_WHITE
	applymovement LOCALID_HALL_TOTEM, Frosthorn_IceHall_Movement_M2
	waitmovement 0
	playmoncry SPECIES_GLALIE, CRY_MODE_ENCOUNTER
	message Frosthorn_IceHall_Text_TotemAppears
	waitmessage
	waitmoncry
	waitbuttonpress
	closemessage
	setvar VAR_0x8004, TOTEM_GLALIE
	special Tourmaline_StartTotemBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishTotem
	goto_if_eq VAR_RESULT, FALSE, Frosthorn_IceHall_EventScript_TotemLost
	lockall
	setvar VAR_FROST_STORY, 6
	setrespawn HEAL_LOCATION_FIRNHEIM
	playmoncry SPECIES_GLALIE, CRY_MODE_NORMAL
	msgbox Frosthorn_IceHall_Text_TotemBeaten, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_M_MORNING_SUN
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_HALL_TOTEM
	setflag FLAG_TEMP_HIDE_FROST_TOTEM
	getplayerxy VAR_0x8006, VAR_0x8007
	addvar VAR_0x8007, 1
	setobjectxy LOCALID_HALL_EIRA, VAR_0x8006, VAR_0x8007
	delay 30
	fadescreen FADE_FROM_WHITE
	fadeinbgm 1
	applymovement LOCALID_PLAYER, Frosthorn_IceHall_Movement_M3
	applymovement LOCALID_HALL_EIRA, Frosthorn_IceHall_Movement_M4
	waitmovement 0
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_Quiet, MSGBOX_DEFAULT
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_Stone, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_GLALITITE
	closemessage
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_StoneInfo, MSGBOX_DEFAULT
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_Village, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	setspeaker SP_NAME_EIRA
	msgbox Frosthorn_IceHall_Text_Goodbye, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject LOCALID_HALL_EIRA
	setflag FLAG_TEMP_HIDE_EIRA
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

Frosthorn_IceHall_EventScript_TotemLost::
	lockall
	msgbox Frosthorn_IceHall_Text_TotemLost, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_HALL_TOTEM
	setflag FLAG_TEMP_HIDE_FROST_TOTEM
	fadescreen FADE_FROM_WHITE
	fadeinbgm 1
	releaseall
	end

Frosthorn_IceHall_EventScript_Snorunt::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SNORUNT, CRY_MODE_NORMAL
	msgbox Frosthorn_IceHall_Text_Snorunt, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Frosthorn_IceHall_Movement_M0:
	walk_in_place_faster_down
	step_end

Frosthorn_IceHall_Movement_M1:
	walk_in_place_faster_right
	step_end

Frosthorn_IceHall_Movement_M2:
	walk_in_place_faster_left
	walk_in_place_faster_up
	walk_in_place_faster_right
	walk_in_place_faster_down
	walk_in_place_faster_left
	walk_in_place_faster_up
	walk_in_place_faster_right
	walk_in_place_faster_down
	jump_in_place_down
	step_end

Frosthorn_IceHall_Movement_M3:
	walk_in_place_faster_down
	step_end

Frosthorn_IceHall_Movement_M4:
	walk_in_place_faster_up
	step_end

Frosthorn_IceHall_Text_Welcome:
	tm_de 900
	.string "There you are. Watch your step, the\n"
	.string "floor is as smooth as a mirror.\p"
	.string "This is the ICE HALL. GLALIE sleeps\n"
	.string "in the ice behind the altar. Well,\l"
	.string "it used to sleep.$"

Frosthorn_IceHall_Text_Task:
	tm_de 894
	.string "The TRIAL OF THE ICE goes like\n"
	.string "this: four bowls stand in the hall,\l"
	.string "each with a picture. Light a fire\l"
	.string "in all four, in the right order.\l"
	.string "Then the cold loses its temper, and\l"
	.string "GLALIE comes out.\p"
	.string "If you light the wrong one, the\n"
	.string "wind blows out all of them. And the\l"
	.string "SNORUNT think that's very funny.$"

Frosthorn_IceHall_Text_Rhyme:
	tm_de 887
	.string "The order is in the old rhyme:\p"
	.string "“The HARE is up before the day,\p"
	.string "the BEAR then wakes and wants to\n"
	.string "play.\p"
	.string "The WHALE sings when the light\n"
	.string "sinks low,\p"
	.string "the STAR comes last and starts to\n"
	.string "glow.”$"

Frosthorn_IceHall_Text_Advice:
	tm_de 871
	.string "On the ice you slide until\n"
	.string "something stops you. The heaps of\l"
	.string "snow will help you.\p"
	.string "If you get cold, come back to me.\n"
	.string "Good luck, {PLAYER}!$"

Frosthorn_IceHall_Text_AskRhyme:
	tm_de 875
	.string "Shall I say the rhyme again?$"

Frosthorn_IceHall_Text_Warm:
	tm_de 899
	.string "Come here, warm your hands. And\n"
	.string "your POKéMON, too.$"

Frosthorn_IceHall_Text_Ready:
	tm_de 886
	.string "All four fires are burning! Do you\n"
	.string "hear the ice singing? Step up to\l"
	.string "the altar in the north. And trust\l"
	.string "your team!$"

Frosthorn_IceHall_Text_Hare:
	tm_de 884
	.string "A stone bowl. A HARE is carved into\n"
	.string "it. It seems to be in a hurry.$"

Frosthorn_IceHall_Text_Bear:
	tm_de 876
	.string "A stone bowl. A BEAR is carved into\n"
	.string "it. It's yawning.$"

Frosthorn_IceHall_Text_Whale:
	tm_de 901
	.string "A stone bowl. A WHALE is carved\n"
	.string "into it. Little notes rise above\l"
	.string "its head.$"

Frosthorn_IceHall_Text_Star:
	tm_de 891
	.string "A stone bowl. A STAR is carved into\n"
	.string "it. It has exactly six points.$"

Frosthorn_IceHall_Text_BowlNotYet:
	tm_de 879
	.string "The wood in it is frozen. Better\n"
	.string "talk to EIRA first.$"

Frosthorn_IceHall_Text_BowlAsk:
	tm_de 877
	.string "Light the fire?$"

Frosthorn_IceHall_Text_BowlBurns:
	tm_de 878
	.string "The fire burns brightly. You warm\n"
	.string "your fingers.$"

Frosthorn_IceHall_Text_RightFire:
	tm_de 888
	.string "The flames turn blue and stand\n"
	.string "perfectly still. That was right!$"

Frosthorn_IceHall_Text_AllBurn:
	tm_de 872
	.string "All four fires are burning! The\n"
	.string "whole hall glows, and something is\l"
	.string "stirring behind the ALTAR…$"

Frosthorn_IceHall_Text_WrongFire:
	tm_de 902
	.string "Whoosh! A gust of wind blows out\n"
	.string "all the fires!\p"
	.string "SNORUNT: Snoo-hoo-hoo! It laughs at\n"
	.string "you!$"

Frosthorn_IceHall_Text_GuardWhale:
	tm_de 883
	.string "A CUBCHOO has fallen asleep behind\n"
	.string "the bowl. It wakes up, sneezes and\l"
	.string "gets terribly angry!$"

Frosthorn_IceHall_Text_GuardStar:
	tm_de 882
	.string "The star on the bowl moves! It\n"
	.string "wasn't a picture, it was a\l"
	.string "CRYOGONAL!$"

Frosthorn_IceHall_Text_Altar:
	tm_de 873
	.string "An altar of clear ice. Behind it,\n"
	.string "deep in the wall, two blue eyes are\l"
	.string "glowing.\p"
	.string "They are not looking at you. Not\n"
	.string "yet.$"

Frosthorn_IceHall_Text_AltarAfter:
	tm_de 874
	.string "An altar of clear ice. Behind it,\n"
	.string "GLALIE sleeps, as calm as a\l"
	.string "glacier. It's snoring a little.$"

Frosthorn_IceHall_Text_CallAsk:
	tm_de 880
	.string "The two blue eyes in the ice are\n"
	.string "looking at you now.\p"
	.string "Do you want to call the TOTEM?$"

Frosthorn_IceHall_Text_Rumbling:
	tm_de 889
	.string "The mountain groans. A crack runs\n"
	.string "through the ice wall, from the\l"
	.string "floor to the ceiling…$"

Frosthorn_IceHall_Text_TotemAppears:
	tm_de 895
	.string "The TOTEM POKéMON breaks out of the\n"
	.string "ice: GLALIE, the heart of the\l"
	.string "FROSTHORN!$"

Frosthorn_IceHall_Text_TotemBeaten:
	tm_de 896
	.string "GLALIE closes its eyes. The anger\n"
	.string "melts away from its face, drop by\l"
	.string "drop.\p"
	.string "Outside, the storm falls silent.$"

Frosthorn_IceHall_Text_TotemLost:
	tm_de 897
	.string "GLALIE blows once, and you slide\n"
	.string "back to the altar. It waits until\l"
	.string "your team has recovered, then it\l"
	.string "disappears into the ice.$"

Frosthorn_IceHall_Text_Quiet:
	tm_de 885
	.string "Listen… Nothing. Do you hear how\n"
	.string "beautiful that is? Nothing at all!\p"
	.string "The FROSTHORN is asleep. You've\n"
	.string "done it, {PLAYER}!$"

Frosthorn_IceHall_Text_Stone:
	tm_de 892
	.string "And look what lies on the altar.\n"
	.string "GLALIE has never left anything like\l"
	.string "that for anybody!$"

Frosthorn_IceHall_Text_StoneInfo:
	tm_de 893
	.string "GLALITITE! With it, a GLALIE can\n"
	.string "open its mouth so wide that the air\l"
	.string "itself freezes. You've just seen it\l"
	.string "up close.$"

Frosthorn_IceHall_Text_Village:
	tm_de 898
	.string "The AVALUGG on the SNOWFIELD will\n"
	.string "have woken up now. So the way to\l"
	.string "FIRNHEIM is open again!\p"
	.string "There's a GYM in the village. Its\n"
	.string "leader is my brother EINAR. He's\l"
	.string "nice, but electrifying.$"

Frosthorn_IceHall_Text_Goodbye:
	tm_de 881
	.string "I'll go ahead and tell everybody.\n"
	.string "And then I'm going straight into\l"
	.string "the bathhouse!$"

Frosthorn_IceHall_Text_Snorunt:
	tm_de 890
	.string "SNORUNT: Snoo-hoo!\p"
	.string "It breathes on your shoe. Now your\n"
	.string "shoe is frozen to the floor.$"
