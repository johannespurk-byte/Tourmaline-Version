Firnheim_BathHouse_MapScripts::
	.byte 0

@ quest 9: BERTHOLD only battles against those who have the second BADGE
Firnheim_BathHouse_EventScript_Berthold::
	lock
	faceplayer
	goto_if_set FLAG_FROST_Q9_DONE, Firnheim_BathHouse_EventScript_BertholdAfter
	goto_if_defeated TRAINER_ISLE_BERTHOLD, Firnheim_BathHouse_EventScript_BertholdPrize
	goto_if_unset FLAG_BADGE02_GET, Firnheim_BathHouse_EventScript_BertholdNotYet
	setflag FLAG_FROST_Q9_OPEN
	msgbox Firnheim_BathHouse_Text_BertholdAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Firnheim_BathHouse_EventScript_BertholdNo
	msgbox Firnheim_BathHouse_Text_BertholdBegin, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_BERTHOLD, Firnheim_BathHouse_Text_BertholdDefeat
	lock
Firnheim_BathHouse_EventScript_BertholdPrize::
	msgbox Firnheim_BathHouse_Text_BertholdPrize, MSGBOX_DEFAULT
	giveitem ITEM_ASSAULT_VEST
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_FROST_Q9_DONE
Firnheim_BathHouse_EventScript_BertholdAfter::
	msgbox Firnheim_BathHouse_Text_BertholdAfter, MSGBOX_DEFAULT
	release
	end

Firnheim_BathHouse_EventScript_BertholdNo::
	msgbox Firnheim_BathHouse_Text_BertholdNo, MSGBOX_DEFAULT
	release
	end

Firnheim_BathHouse_EventScript_BertholdNotYet::
	msgbox Firnheim_BathHouse_Text_BertholdNotYet, MSGBOX_DEFAULT
	release
	end

Firnheim_BathHouse_EventScript_Water::
	lockall
	msgbox Firnheim_BathHouse_Text_Water, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Firnheim_BathHouse_EventScript_WaterNo
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox Firnheim_BathHouse_Text_WaterRested, MSGBOX_DEFAULT
Firnheim_BathHouse_EventScript_WaterNo::
	releaseall
	end

@ the scarf of the snowman (quest 2)
Firnheim_BathHouse_EventScript_Scarf::
	lock
	faceplayer
	goto_if_unset FLAG_FROST_Q2_OPEN, Firnheim_BathHouse_EventScript_ScarfTalk
	goto_if_set FLAG_FROST_SNOWMAN_3, Firnheim_BathHouse_EventScript_ScarfTalk
	msgbox Firnheim_BathHouse_Text_ScarfGive, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message Firnheim_BathHouse_Text_GotScarf
	waitmessage
	waitfanfare
	waitbuttonpress
	setflag FLAG_FROST_SNOWMAN_3
	release
	end

Firnheim_BathHouse_EventScript_ScarfTalk::
	msgbox Firnheim_BathHouse_Text_ScarfTalk, MSGBOX_DEFAULT
	release
	end

Firnheim_BathHouse_EventScript_Old::
	msgbox Firnheim_BathHouse_Text_Old, MSGBOX_NPC
	end

Firnheim_BathHouse_EventScript_Swimmer::
	msgbox Firnheim_BathHouse_Text_Swimmer, MSGBOX_NPC
	end

Firnheim_BathHouse_EventScript_Slowpoke::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	msgbox Firnheim_BathHouse_Text_Slowpoke, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Firnheim_BathHouse_EventScript_Bench::
	msgbox Firnheim_BathHouse_Text_Bench, MSGBOX_SIGN
	end

Firnheim_BathHouse_Text_BertholdNotYet:
	tm_de 740
	.string "Welcome to the WARM FOOT! I'm\n"
	.string "BERTHOLD, the master of this bath.\l"
	.string "The water has 41 degrees, and so do\l"
	.string "I.\p"
	.string "I also battle. But only against\n"
	.string "those who have beaten EINAR. I\l"
	.string "don't want to heat up the water for\l"
	.string "nothing.$"

Firnheim_BathHouse_Text_BertholdAsk:
	tm_de 736
	.string "You wear the AURORA BADGE! Finally\n"
	.string "somebody who can take some heat!\p"
	.string "For eleven years, nobody has beaten\n"
	.string "me at the edge of this pool. Do you\l"
	.string "dare?$"

Firnheim_BathHouse_Text_BertholdBegin:
	tm_de 737
	.string "Then towels away, and steam on!$"

Firnheim_BathHouse_Text_BertholdNo:
	tm_de 739
	.string "No rush. The water doesn't get\n"
	.string "cold.$"

Firnheim_BathHouse_Text_BertholdDefeat:
	tm_de 738
	.string "I've been washed out!$"

Firnheim_BathHouse_Text_BertholdPrize:
	tm_de 741
	.string "Eleven years! And now a child comes\n"
	.string "along and pulls the plug on me.\l"
	.string "Wonderful!\p"
	.string "My vest from my time as a wrestler.\n"
	.string "It doesn't fit me any more. Too\l"
	.string "much soup.$"

Firnheim_BathHouse_Text_BertholdAfter:
	tm_de 735
	.string "From now on, you bathe here for\n"
	.string "free. For life! That's the custom.$"

Firnheim_BathHouse_Text_Water:
	tm_de 748
	.string "The water steams. It smells of\n"
	.string "spruce needles. Do you want to take\l"
	.string "a bath with your whole team?$"

Firnheim_BathHouse_Text_WaterRested:
	tm_de 749
	.string "Everybody is clean, warm and as fit\n"
	.string "as a fiddle!$"

Firnheim_BathHouse_Text_Bench:
	tm_de 734
	.string "Warm towels, folded into the shape\n"
	.string "of a SPHEAL.$"

Firnheim_BathHouse_Text_ScarfTalk:
	tm_de 745
	.string "Somebody forgets something here\n"
	.string "every day. Socks, hats, once even a\l"
	.string "husband.$"

Firnheim_BathHouse_Text_ScarfGive:
	tm_de 744
	.string "A scarf for a snowman? Of course!\n"
	.string "This red one has been hanging here\l"
	.string "for three years. It's time it got\l"
	.string "some fresh air.$"

Firnheim_BathHouse_Text_GotScarf:
	tm_de 742
	.string "{PLAYER} received a red SCARF!$"

Firnheim_BathHouse_Text_Old:
	tm_de 743
	.string "Come in, the water is lovely! I\n"
	.string "came in here in spring. Which month\l"
	.string "is it now?$"

Firnheim_BathHouse_Text_Swimmer:
	tm_de 747
	.string "I'm training for the crossing to\n"
	.string "the mainland. Here. Back and forth.\l"
	.string "It's much warmer.$"

Firnheim_BathHouse_Text_Slowpoke:
	tm_de 746
	.string "SLOWPOKE has been in the water\n"
	.string "since yesterday. It hasn't noticed\l"
	.string "yet.$"
