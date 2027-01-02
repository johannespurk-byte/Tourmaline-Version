Firnheim_House1_MapScripts::
	.byte 0

Firnheim_House1_EventScript_Granny::
	lock
	faceplayer
	goto_if_set FLAG_FROST_Q1_DONE, Firnheim_House1_EventScript_GrannyAfter
	goto_if_set FLAG_FROST_Q1_OPEN, Firnheim_House1_EventScript_GrannyCheck
	msgbox Firnheim_House1_Text_Granny, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Firnheim_House1_EventScript_GrannyNo
	setflag FLAG_FROST_Q1_OPEN
	playse SE_SUCCESS
	msgbox Firnheim_House1_Text_GrannyThanks, MSGBOX_DEFAULT
	release
	end

Firnheim_House1_EventScript_GrannyNo::
	msgbox Firnheim_House1_Text_GrannyNo, MSGBOX_DEFAULT
	release
	end

Firnheim_House1_EventScript_GrannyCheck::
	setvar VAR_0x8009, 0
	call_if_unset FLAG_FROST_BELL_1, Frosthorn_EventScript_OneMissing
	call_if_unset FLAG_FROST_BELL_2, Frosthorn_EventScript_OneMissing
	call_if_unset FLAG_FROST_BELL_3, Frosthorn_EventScript_OneMissing
	call_if_unset FLAG_FROST_BELL_4, Frosthorn_EventScript_OneMissing
	goto_if_ne VAR_0x8009, 0, Firnheim_House1_EventScript_GrannyWaits
	msgbox Firnheim_House1_Text_GrannyDone, MSGBOX_DEFAULT
	giveitem ITEM_RAZOR_CLAW, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_FROST_Q1_DONE
Firnheim_House1_EventScript_GrannyAfter::
	msgbox Firnheim_House1_Text_GrannyAfter, MSGBOX_DEFAULT
	release
	end

Firnheim_House1_EventScript_GrannyWaits::
	buffernumberstring STR_VAR_1, VAR_0x8009
	msgbox Firnheim_House1_Text_GrannyWaits, MSGBOX_DEFAULT
	release
	end

Firnheim_House1_EventScript_Swinub::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SWINUB, CRY_MODE_NORMAL
	msgbox Firnheim_House1_Text_Swinub, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Firnheim_House1_EventScript_Fire::
	msgbox Firnheim_House1_Text_Fire, MSGBOX_SIGN
	end

Firnheim_House1_Text_Granny:
	tm_de 777
	.string "My sleigh has been silent since the\n"
	.string "storm. All four bells have been\l"
	.string "torn off, and the wind has\l"
	.string "scattered them over the whole\l"
	.string "mountain!\p"
	.string "Without bells, no sleigh ride.\n"
	.string "Without a sleigh ride, no winter\l"
	.string "festival. Would you look for them?$"

Firnheim_House1_Text_GrannyThanks:
	tm_de 781
	.string "You're a treasure! One on the\n"
	.string "SLOPE, two on the SNOWFIELD and one\l"
	.string "on the SUMMIT, I can hear them when\l"
	.string "the wind is right.$"

Firnheim_House1_Text_GrannyNo:
	tm_de 780
	.string "Well, then I'll just ring with two\n"
	.string "spoons.$"

Firnheim_House1_Text_GrannyWaits:
	tm_de 782
	.string "Bells that are still missing:\n"
	.string "{STR_VAR_1}.\p"
	.string "One was on the SLOPE, two on the\n"
	.string "SNOWFIELD, one on the SUMMIT.$"

Firnheim_House1_Text_GrannyDone:
	tm_de 779
	.string "Kling, klang, kling, klong! All\n"
	.string "four! The last one has always been\l"
	.string "a bit out of tune. That's how I\l"
	.string "recognise it!\p"
	.string "My husband found this claw on our\n"
	.string "very first sleigh ride. It should\l"
	.string "see the world again, with you.$"

Firnheim_House1_Text_GrannyAfter:
	tm_de 778
	.string "On the evening of the festival,\n"
	.string "we'll ride once around the whole\l"
	.string "village. You're sitting in front!$"

Firnheim_House1_Text_Swinub:
	tm_de 783
	.string "SWINUB: Swi!\p"
	.string "It pulls the sleigh. At least it\n"
	.string "believes so.$"

Firnheim_House1_Text_Fire:
	tm_de 776
	.string "An iron pot hangs above the fire.\n"
	.string "Something is bubbling in it that\l"
	.string "smells of cinnamon.$"
