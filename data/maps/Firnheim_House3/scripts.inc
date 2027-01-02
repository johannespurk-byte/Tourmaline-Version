Firnheim_House3_MapScripts::
	.byte 0

Firnheim_House3_EventScript_Hunter::
	lock
	faceplayer
	goto_if_set FLAG_FROST_Q8_DONE, Firnheim_House3_EventScript_HunterAfter
	goto_if_set FLAG_FROST_Q8_OPEN, Firnheim_House3_EventScript_HunterCheck
	msgbox Firnheim_House3_Text_Hunter, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Firnheim_House3_EventScript_HunterNo
	setflag FLAG_FROST_Q8_OPEN
	playse SE_SUCCESS
	msgbox Firnheim_House3_Text_HunterThanks, MSGBOX_DEFAULT
	release
	end

Firnheim_House3_EventScript_HunterNo::
	msgbox Firnheim_House3_Text_HunterNo, MSGBOX_DEFAULT
	release
	end

Firnheim_House3_EventScript_HunterCheck::
	setvar VAR_0x8009, 0
	call_if_unset FLAG_FROST_GIFT_6, Frosthorn_EventScript_OneMissing
	goto_if_ne VAR_0x8009, 0, Firnheim_House3_EventScript_HunterWaits
	msgbox Firnheim_House3_Text_HunterDone, MSGBOX_DEFAULT
	giveitem ITEM_DUSK_STONE, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_FROST_Q8_DONE
Firnheim_House3_EventScript_HunterAfter::
	msgbox Firnheim_House3_Text_HunterAfter, MSGBOX_DEFAULT
	release
	end

Firnheim_House3_EventScript_HunterWaits::
	buffernumberstring STR_VAR_1, VAR_0x8009
	msgbox Firnheim_House3_Text_HunterWaits, MSGBOX_DEFAULT
	release
	end

Firnheim_House3_EventScript_Grandson::
	msgbox Firnheim_House3_Text_Grandson, MSGBOX_NPC
	end

Firnheim_House3_EventScript_Fire::
	msgbox Firnheim_House3_Text_Fire, MSGBOX_SIGN
	end

Firnheim_House3_Text_Hunter:
	tm_de 794
	.string "Sit down, and listen. Sixty years\n"
	.string "ago I got lost on the SLOPE.\l"
	.string "Everything was white. Then I heard\l"
	.string "somebody singing.\p"
	.string "A lady in white walked ahead of me,\n"
	.string "all the way home. I never saw her\l"
	.string "face. And now they say she's been\l"
	.string "seen again, among the trees in the\l"
	.string "west of the SLOPE, at the stairs to\l"
	.string "the snow.\p"
	.string "My legs don't carry me that far any\n"
	.string "more. Would you have a look?$"

Firnheim_House3_Text_HunterThanks:
	tm_de 798
	.string "If you meet her, tell her… No. Just\n"
	.string "listen to the song. Then tell me\l"
	.string "how it ends.$"

Firnheim_House3_Text_HunterNo:
	tm_de 797
	.string "Nobody believes an old man. I\n"
	.string "understand.$"

Firnheim_House3_Text_HunterWaits:
	tm_de 799
	.string "In the west of the SLOPE, where the\n"
	.string "snow begins. You'll recognise the\l"
	.string "song when you hear it.$"

Firnheim_House3_Text_HunterDone:
	tm_de 796
	.string "A FROSLASS… So that's who it was.\n"
	.string "All those years, I thought I'd\l"
	.string "dreamed it.\p"
	.string "She left this stone in my coat\n"
	.string "pocket back then. I never knew why.\l"
	.string "Maybe it was meant for you all\l"
	.string "along.$"

Firnheim_House3_Text_HunterAfter:
	tm_de 795
	.string "The last note goes up, doesn't it?\n"
	.string "Not down. I always thought so.\l"
	.string "That's good. Then it's a happy\l"
	.string "song.$"

Firnheim_House3_Text_Grandson:
	tm_de 793
	.string "Grandpa tells this story every\n"
	.string "evening. Every time, there's a\l"
	.string "little more snow in it.$"

Firnheim_House3_Text_Fire:
	tm_de 792
	.string "The fire has burned down to a red\n"
	.string "glow. Somebody has told many\l"
	.string "stories here.$"
