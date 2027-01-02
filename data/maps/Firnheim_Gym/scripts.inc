Firnheim_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Firnheim_Gym_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, Firnheim_Gym_OnLoad
	.byte 0

Firnheim_Gym_OnTransition:
	setvar VAR_TEMP_1, 0
	call_if_defeated TRAINER_ISLE_EINAR, Firnheim_Gym_EventScript_CurrentOff
	end

Firnheim_Gym_EventScript_CurrentOff::
	setvar VAR_TEMP_1, 1
	return

Firnheim_Gym_OnLoad:
	call_if_defeated TRAINER_ISLE_EINAR, Firnheim_Gym_EventScript_AllShine
	end

Firnheim_Gym_EventScript_AllShine::
	setmetatile 6, 28, 0x241, FALSE
	setmetatile 6, 27, 0x241, FALSE
	setmetatile 5, 27, 0x241, FALSE
	setmetatile 5, 26, 0x241, FALSE
	setmetatile 5, 25, 0x241, FALSE
	setmetatile 6, 25, 0x241, FALSE
	setmetatile 6, 24, 0x241, FALSE
	setmetatile 4, 20, 0x241, FALSE
	setmetatile 4, 19, 0x241, FALSE
	setmetatile 3, 19, 0x241, FALSE
	setmetatile 3, 18, 0x241, FALSE
	setmetatile 4, 18, 0x241, FALSE
	setmetatile 5, 18, 0x241, FALSE
	setmetatile 6, 18, 0x241, FALSE
	setmetatile 7, 18, 0x241, FALSE
	setmetatile 7, 17, 0x241, FALSE
	setmetatile 7, 16, 0x241, FALSE
	setmetatile 8, 12, 0x241, FALSE
	setmetatile 8, 11, 0x241, FALSE
	setmetatile 7, 11, 0x241, FALSE
	setmetatile 6, 11, 0x241, FALSE
	setmetatile 6, 12, 0x241, FALSE
	setmetatile 5, 12, 0x241, FALSE
	setmetatile 4, 12, 0x241, FALSE
	setmetatile 4, 11, 0x241, FALSE
	setmetatile 4, 10, 0x241, FALSE
	setmetatile 5, 10, 0x241, FALSE
	setmetatile 5, 9, 0x241, FALSE
	setmetatile 6, 9, 0x241, FALSE
	setmetatile 7, 9, 0x241, FALSE
	setmetatile 7, 8, 0x241, FALSE
	return

Firnheim_Gym_EventScript_Switch0::
	lockall
	goto_if_eq VAR_TEMP_1, 1, Firnheim_Gym_EventScript_SwitchRests
	msgbox Firnheim_Gym_Text_Switch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Firnheim_Gym_EventScript_Release
	closemessage
	playse SE_CLICK
	delay 10
	setmetatile 6, 28, 0x241, FALSE
	setmetatile 6, 27, 0x241, FALSE
	setmetatile 5, 27, 0x241, FALSE
	setmetatile 5, 26, 0x241, FALSE
	setmetatile 5, 25, 0x241, FALSE
	setmetatile 6, 25, 0x241, FALSE
	setmetatile 6, 24, 0x241, FALSE
	special DrawWholeMapView
	playse SE_M_MORNING_SUN
	delay 150
	setmetatile 6, 28, 0x238, FALSE
	setmetatile 6, 27, 0x238, FALSE
	setmetatile 5, 27, 0x238, FALSE
	setmetatile 5, 26, 0x238, FALSE
	setmetatile 5, 25, 0x238, FALSE
	setmetatile 6, 25, 0x238, FALSE
	setmetatile 6, 24, 0x238, FALSE
	special DrawWholeMapView
	playse SE_CLICK
	releaseall
	end

Firnheim_Gym_EventScript_Switch1::
	lockall
	goto_if_eq VAR_TEMP_1, 1, Firnheim_Gym_EventScript_SwitchRests
	msgbox Firnheim_Gym_Text_Switch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Firnheim_Gym_EventScript_Release
	closemessage
	playse SE_CLICK
	delay 10
	setmetatile 4, 20, 0x241, FALSE
	setmetatile 4, 19, 0x241, FALSE
	setmetatile 3, 19, 0x241, FALSE
	setmetatile 3, 18, 0x241, FALSE
	setmetatile 4, 18, 0x241, FALSE
	setmetatile 5, 18, 0x241, FALSE
	setmetatile 6, 18, 0x241, FALSE
	setmetatile 7, 18, 0x241, FALSE
	setmetatile 7, 17, 0x241, FALSE
	setmetatile 7, 16, 0x241, FALSE
	special DrawWholeMapView
	playse SE_M_MORNING_SUN
	delay 150
	setmetatile 4, 20, 0x238, FALSE
	setmetatile 4, 19, 0x238, FALSE
	setmetatile 3, 19, 0x238, FALSE
	setmetatile 3, 18, 0x238, FALSE
	setmetatile 4, 18, 0x238, FALSE
	setmetatile 5, 18, 0x238, FALSE
	setmetatile 6, 18, 0x238, FALSE
	setmetatile 7, 18, 0x238, FALSE
	setmetatile 7, 17, 0x238, FALSE
	setmetatile 7, 16, 0x238, FALSE
	special DrawWholeMapView
	playse SE_CLICK
	releaseall
	end

Firnheim_Gym_EventScript_Switch2::
	lockall
	goto_if_eq VAR_TEMP_1, 1, Firnheim_Gym_EventScript_SwitchRests
	msgbox Firnheim_Gym_Text_Switch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Firnheim_Gym_EventScript_Release
	closemessage
	playse SE_CLICK
	delay 10
	setmetatile 8, 12, 0x241, FALSE
	setmetatile 8, 11, 0x241, FALSE
	setmetatile 7, 11, 0x241, FALSE
	setmetatile 6, 11, 0x241, FALSE
	setmetatile 6, 12, 0x241, FALSE
	setmetatile 5, 12, 0x241, FALSE
	setmetatile 4, 12, 0x241, FALSE
	setmetatile 4, 11, 0x241, FALSE
	setmetatile 4, 10, 0x241, FALSE
	setmetatile 5, 10, 0x241, FALSE
	setmetatile 5, 9, 0x241, FALSE
	setmetatile 6, 9, 0x241, FALSE
	setmetatile 7, 9, 0x241, FALSE
	setmetatile 7, 8, 0x241, FALSE
	special DrawWholeMapView
	playse SE_M_MORNING_SUN
	delay 150
	setmetatile 8, 12, 0x238, FALSE
	setmetatile 8, 11, 0x238, FALSE
	setmetatile 7, 11, 0x238, FALSE
	setmetatile 6, 11, 0x238, FALSE
	setmetatile 6, 12, 0x238, FALSE
	setmetatile 5, 12, 0x238, FALSE
	setmetatile 4, 12, 0x238, FALSE
	setmetatile 4, 11, 0x238, FALSE
	setmetatile 4, 10, 0x238, FALSE
	setmetatile 5, 10, 0x238, FALSE
	setmetatile 5, 9, 0x238, FALSE
	setmetatile 6, 9, 0x238, FALSE
	setmetatile 7, 9, 0x238, FALSE
	setmetatile 7, 8, 0x238, FALSE
	special DrawWholeMapView
	playse SE_CLICK
	releaseall
	end

Firnheim_Gym_EventScript_Shock1::
	lockall
	playse SE_M_THUNDERBOLT
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	applymovement LOCALID_PLAYER, Firnheim_Gym_Movement_M0
	waitmovement 0
	releaseall
	end

Firnheim_Gym_EventScript_Shock2::
	lockall
	playse SE_M_THUNDERBOLT
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	applymovement LOCALID_PLAYER, Firnheim_Gym_Movement_M1
	waitmovement 0
	releaseall
	end

Firnheim_Gym_EventScript_Shock3::
	lockall
	playse SE_M_THUNDERBOLT
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	applymovement LOCALID_PLAYER, Firnheim_Gym_Movement_M2
	waitmovement 0
	releaseall
	end

Firnheim_Gym_EventScript_Shock4::
	lockall
	playse SE_M_THUNDERBOLT
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	applymovement LOCALID_PLAYER, Firnheim_Gym_Movement_M3
	waitmovement 0
	releaseall
	end

Firnheim_Gym_EventScript_Shock5::
	lockall
	playse SE_M_THUNDERBOLT
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	applymovement LOCALID_PLAYER, Firnheim_Gym_Movement_M4
	waitmovement 0
	releaseall
	end

Firnheim_Gym_EventScript_Emil::
	trainerbattle_single TRAINER_ISLE_EMIL, Firnheim_Gym_Text_EmilIntro, Firnheim_Gym_Text_EmilDefeat
	msgbox Firnheim_Gym_Text_EmilAfter, MSGBOX_AUTOCLOSE
	end

Firnheim_Gym_EventScript_Jule::
	trainerbattle_single TRAINER_ISLE_JULE, Firnheim_Gym_Text_JuleIntro, Firnheim_Gym_Text_JuleDefeat
	msgbox Firnheim_Gym_Text_JuleAfter, MSGBOX_AUTOCLOSE
	end

Firnheim_Gym_EventScript_Falk::
	trainerbattle_single TRAINER_ISLE_FALK, Firnheim_Gym_Text_FalkIntro, Firnheim_Gym_Text_FalkDefeat
	msgbox Firnheim_Gym_Text_FalkAfter, MSGBOX_AUTOCLOSE
	end

Firnheim_Gym_EventScript_Smilla::
	trainerbattle_single TRAINER_ISLE_SMILLA, Firnheim_Gym_Text_SmillaIntro, Firnheim_Gym_Text_SmillaDefeat
	msgbox Firnheim_Gym_Text_SmillaAfter, MSGBOX_AUTOCLOSE
	end

Firnheim_Gym_EventScript_SwitchRests::
	msgbox Firnheim_Gym_Text_SwitchRests, MSGBOX_DEFAULT
Firnheim_Gym_EventScript_Release::
	releaseall
	end

Firnheim_Gym_EventScript_Einar::
	setspeaker SP_NAME_EINAR
	trainerbattle_single TRAINER_ISLE_EINAR, Firnheim_Gym_Text_EinarIntro, Firnheim_Gym_Text_EinarDefeat, Firnheim_Gym_EventScript_EinarBeaten, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_TM_WILD_CHARGE, Firnheim_Gym_EventScript_GiveTM
	setspeaker SP_NAME_EINAR
	msgbox Firnheim_Gym_Text_EinarAfter, MSGBOX_DEFAULT
	release
	end

Firnheim_Gym_EventScript_EinarBeaten::
	setflag FLAG_BADGE02_GET
	setvar VAR_TEMP_1, 1
	call_if_le VAR_FROST_STORY, 6, Firnheim_Gym_EventScript_StoryOn
	message Firnheim_Gym_Text_GotBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setspeaker SP_NAME_EINAR
	msgbox Firnheim_Gym_Text_BadgeInfo, MSGBOX_DEFAULT
	closemessage
	playse SE_M_MORNING_SUN
	call Firnheim_Gym_EventScript_AllShine
	special DrawWholeMapView
	delay 30
Firnheim_Gym_EventScript_GiveTM::
	setspeaker SP_NAME_EINAR
	msgbox Firnheim_Gym_Text_TakeThis, MSGBOX_DEFAULT
	giveitem ITEM_TM_WILD_CHARGE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_WILD_CHARGE
	setspeaker SP_NAME_EINAR
	msgbox Firnheim_Gym_Text_ExplainTM, MSGBOX_DEFAULT
	release
	end

Firnheim_Gym_EventScript_StoryOn::
	setvar VAR_FROST_STORY, 7
	return

Firnheim_Gym_EventScript_Guide::
	lock
	faceplayer
	goto_if_defeated TRAINER_ISLE_EINAR, Firnheim_Gym_EventScript_GuideAfter
	msgbox Firnheim_Gym_Text_Guide, MSGBOX_DEFAULT
	release
	end

Firnheim_Gym_EventScript_GuideAfter::
	msgbox Firnheim_Gym_Text_GuideAfter, MSGBOX_DEFAULT
	release
	end

Firnheim_Gym_EventScript_Statue::
	lockall
	goto_if_defeated TRAINER_ISLE_EINAR, Firnheim_Gym_EventScript_StatueBeaten
	msgbox Firnheim_Gym_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

Firnheim_Gym_EventScript_StatueBeaten::
	msgbox Firnheim_Gym_Text_StatueBeaten, MSGBOX_DEFAULT
	releaseall
	end

Firnheim_Gym_EventScript_Crystal::
	msgbox Firnheim_Gym_Text_Crystal, MSGBOX_SIGN
	end

Firnheim_Gym_Movement_M0:
	lock_facing_direction
	slide_down
	unlock_facing_direction
	step_end

Firnheim_Gym_Movement_M1:
	lock_facing_direction
	slide_down
	slide_down
	unlock_facing_direction
	step_end

Firnheim_Gym_Movement_M2:
	lock_facing_direction
	slide_down
	slide_down
	slide_down
	unlock_facing_direction
	step_end

Firnheim_Gym_Movement_M3:
	lock_facing_direction
	slide_down
	slide_down
	slide_down
	slide_down
	unlock_facing_direction
	step_end

Firnheim_Gym_Movement_M4:
	lock_facing_direction
	slide_down
	slide_down
	slide_down
	slide_down
	slide_down
	unlock_facing_direction
	step_end

Firnheim_Gym_Text_Switch:
	tm_de 773
	.string "A big switch. “LOOK. REMEMBER.\n"
	.string "WALK.”, it says above it.\p"
	.string "Flip it?$"

Firnheim_Gym_Text_SwitchRests:
	tm_de 774
	.string "The current is off. All the tiles\n"
	.string "are glowing peacefully.$"

Firnheim_Gym_Text_Crystal:
	tm_de 751
	.string "A crystal as tall as a person. It\n"
	.string "crackles when you come near.$"

Firnheim_Gym_Text_Guide:
	tm_de 763
	.string "Hey, future CHAMPION! Welcome to\n"
	.string "the GYM of FIRNHEIM! Careful with\l"
	.string "the floor!\p"
	.string "There's current under the glass\n"
	.string "tiles. Flip the switch before each\l"
	.string "field, and the safe way lights up\l"
	.string "for a moment. Remember it, then\l"
	.string "walk it!\p"
	.string "EINAR uses ELECTRIC POKéMON. GROUND\n"
	.string "is immune to them, and nothing is\l"
	.string "faster than his MANECTRIC.$"

Firnheim_Gym_Text_GuideAfter:
	tm_de 764
	.string "Your hair is still standing on end,\n"
	.string "future CHAMPION! But the AURORA\l"
	.string "BADGE suits you!$"

Firnheim_Gym_Text_Statue:
	tm_de 771
	.string "FIRNHEIM GYM\p"
	.string "LEADER: EINAR\p"
	.string "“The lightning in the snow.”$"

Firnheim_Gym_Text_StatueBeaten:
	tm_de 772
	.string "FIRNHEIM GYM\p"
	.string "LEADER: EINAR\p"
	.string "EINAR'S WINNING TRAINERS:\n{PLAYER}$"

Firnheim_Gym_Text_EmilIntro:
	tm_de 757
	.string "Bzzt! Did you get a shock? I did!\n"
	.string "Seven times today!$"

Firnheim_Gym_Text_EmilDefeat:
	tm_de 756
	.string "Eight times.$"

Firnheim_Gym_Text_EmilAfter:
	tm_de 755
	.string "Always look at the whole way first,\n"
	.string "and only then walk. I always walk\l"
	.string "first.$"

Firnheim_Gym_Text_JuleIntro:
	tm_de 767
	.string "Rub a balloon on your hair, and it\n"
	.string "sticks to the ceiling. Rub me the\l"
	.string "wrong way, and you stick to the\l"
	.string "ceiling!$"

Firnheim_Gym_Text_JuleDefeat:
	tm_de 766
	.string "Pop!$"

Firnheim_Gym_Text_JuleAfter:
	tm_de 765
	.string "You can draw the way in the air\n"
	.string "with your finger while it's\l"
	.string "glowing. That helps!$"

Firnheim_Gym_Text_FalkIntro:
	tm_de 761
	.string "I check the wiring here. Yours\n"
	.string "seems to be a bit loose. Let's test\l"
	.string "it!$"

Firnheim_Gym_Text_FalkDefeat:
	tm_de 760
	.string "Short circuit…$"

Firnheim_Gym_Text_FalkAfter:
	tm_de 759
	.string "The whole village gets its\n"
	.string "electricity from this GYM. If EINAR\l"
	.string "sneezes, the lights flicker.$"

Firnheim_Gym_Text_SmillaIntro:
	tm_de 770
	.string "This is the last field before\n"
	.string "EINAR, and I'm the last TRAINER.\l"
	.string "Don't think I'm only decoration!$"

Firnheim_Gym_Text_SmillaDefeat:
	tm_de 769
	.string "The lights have gone out…$"

Firnheim_Gym_Text_SmillaAfter:
	tm_de 768
	.string "EINAR's MANECTRIC is fast. By the\n"
	.string "time you hear the thunder, it's\l"
	.string "already over.$"

Firnheim_Gym_Text_EinarIntro:
	tm_de 754
	.string "…Did you see it last night? Green\n"
	.string "with a violet edge. I knew\l"
	.string "immediately that somebody was\l"
	.string "coming.\p"
	.string "My sister says you stood in front\n"
	.string "of GLALIE and didn't sway. She says\l"
	.string "I should be careful. She has never\l"
	.string "said that before.\p"
	.string "I'm EINAR. The northern lights are\n"
	.string "just lightning that takes its time.\l"
	.string "My POKéMON are the other kind. Look\l"
	.string "closely, or you'll miss it!$"

Firnheim_Gym_Text_EinarDefeat:
	tm_de 753
	.string "So bright… and so quiet. Just like\n"
	.string "up there!$"

Firnheim_Gym_Text_GotBadge:
	tm_de 762
	.string "{PLAYER} received the AURORA BADGE\n"
	.string "from EINAR.$"

Firnheim_Gym_Text_BadgeInfo:
	tm_de 750
	.string "The AURORA BADGE. In the dark, it\n"
	.string "glows in all the colours that I've\l"
	.string "seen up there.\p"
	.string "With it, you may use FLASH outside\n"
	.string "of battle. It brings light into\l"
	.string "every cave. And now nobody needs to\l"
	.string "be afraid of my floor any more.$"

Firnheim_Gym_Text_TakeThis:
	tm_de 775
	.string "Take this, too. It's loud. But\n"
	.string "sometimes one has to be loud.$"

Firnheim_Gym_Text_ExplainTM:
	tm_de 758
	.string "TM34 contains WILD CHARGE. Your\n"
	.string "POKéMON wraps itself in lightning\l"
	.string "and runs. It hurts the one who runs\l"
	.string "a little, too.\p"
	.string "Courage always costs something. But\n"
	.string "you know that already.$"

Firnheim_Gym_Text_EinarAfter:
	tm_de 752
	.string "Two badges from our isle. The next\n"
	.string "one is waiting on the mainland, far\l"
	.string "away from here.\p"
	.string "But if you look up at night, no\n"
	.string "matter where you are: that's the\l"
	.string "same sky. Say hello to it from me.$"
