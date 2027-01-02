Firnheim_House2_MapScripts::
	.byte 0

Firnheim_House2_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_FROST_Q3_DONE, Firnheim_House2_EventScript_GirlAfter
	goto_if_set FLAG_FROST_Q3_OPEN, Firnheim_House2_EventScript_GirlCheck
	msgbox Firnheim_House2_Text_Girl, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Firnheim_House2_EventScript_GirlNo
	setflag FLAG_FROST_Q3_OPEN
	setvar VAR_FROST_SPHEAL, 1
	playse SE_SUCCESS
	msgbox Firnheim_House2_Text_GirlThanks, MSGBOX_DEFAULT
	release
	end

Firnheim_House2_EventScript_GirlNo::
	msgbox Firnheim_House2_Text_GirlNo, MSGBOX_DEFAULT
	release
	end

Firnheim_House2_EventScript_GirlCheck::
	setvar VAR_0x8009, 0
	call_if_ne VAR_FROST_SPHEAL, 4, Frosthorn_EventScript_OneMissing
	goto_if_ne VAR_0x8009, 0, Firnheim_House2_EventScript_GirlWaits
	msgbox Firnheim_House2_Text_GirlDone, MSGBOX_DEFAULT
	giveitem ITEM_QUICK_CLAW, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_FROST_Q3_DONE
Firnheim_House2_EventScript_GirlAfter::
	msgbox Firnheim_House2_Text_GirlAfter, MSGBOX_DEFAULT
	release
	end

Firnheim_House2_EventScript_GirlWaits::
	buffernumberstring STR_VAR_1, VAR_0x8009
	msgbox Firnheim_House2_Text_GirlWaits, MSGBOX_DEFAULT
	release
	end

Firnheim_House2_EventScript_Father::
	msgbox Firnheim_House2_Text_Father, MSGBOX_NPC
	end

Firnheim_House2_EventScript_Books::
	msgbox Firnheim_House2_Text_Books, MSGBOX_SIGN
	end

Firnheim_House2_Text_Girl:
	tm_de 786
	.string "KUGEL is gone! My SPHEAL! I only\n"
	.string "wanted to show it the SUMMIT. Then\l"
	.string "it saw how steep it is…\p"
	.string "It loves rolling! Could you bring\n"
	.string "it back to me?$"

Firnheim_House2_Text_GirlThanks:
	tm_de 790
	.string "Thank you! It must still be on the\n"
	.string "SUMMIT. It wears a red ribbon. And\l"
	.string "be careful, it thinks everything is\l"
	.string "a game!$"

Firnheim_House2_Text_GirlNo:
	tm_de 789
	.string "But it'll roll into the sea!$"

Firnheim_House2_Text_GirlWaits:
	tm_de 791
	.string "First the SUMMIT, then the\n"
	.string "SNOWFIELD, then the SLOPE, that's\l"
	.string "its favourite track. Have you found\l"
	.string "it?$"

Firnheim_House2_Text_GirlDone:
	tm_de 788
	.string "KUGEL! There you are! You're round\n"
	.string "as ever!\p"
	.string "It brought this claw with it. It\n"
	.string "always brings something. Last time,\l"
	.string "it was a tree!$"

Firnheim_House2_Text_GirlAfter:
	tm_de 787
	.string "KUGEL is sleeping under my bed now.\n"
	.string "When it snores, the whole house\l"
	.string "hums.$"

Firnheim_House2_Text_Father:
	tm_de 785
	.string "I've built a fence, a gate and a\n"
	.string "wall. It rolls over everything.\l"
	.string "I've given up.$"

Firnheim_House2_Text_Books:
	tm_de 784
	.string "“SPHEAL from A to Z”. Only the page\n"
	.string "with “R for ROLLING” has been read.\l"
	.string "Very often.$"
