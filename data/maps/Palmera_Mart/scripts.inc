Palmera_Mart_MapScripts::
	.byte 0

Palmera_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Palmera_Mart_Clerk_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Palmera_Mart_Clerk_Items:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_NET_BALL
	.2byte ITEM_DIVE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_ESCAPE_ROPE
	pokemartlistend

Palmera_Mart_EventScript_Tuber::
	msgbox Palmera_Mart_Text_Tuber, MSGBOX_NPC
	end

Palmera_Mart_EventScript_Girl::
	msgbox Palmera_Mart_Text_Girl, MSGBOX_NPC
	end

Palmera_Mart_EventScript_Shelf::
	msgbox Palmera_Mart_Text_Shelf, MSGBOX_SIGN
	end

Palmera_Mart_EventScript_Barrel::
	msgbox Palmera_Mart_Text_Barrel, MSGBOX_SIGN
	end

Palmera_Mart_Text_Shelf:
	tm_de 2946
	.string "Sun cream, NET BALLS, more sun\n"
	.string "cream.$"

Palmera_Mart_Text_Barrel:
	tm_de 2944
	.string "A barrel full of fruit. It smells\n"
	.string "of holidays.$"

Palmera_Mart_Text_Tuber:
	tm_de 2947
	.string "NET BALLS are best for WATER and\n"
	.string "BUG POKéMON. I tried it on my\l"
	.string "brother, too. It doesn't work.$"

Palmera_Mart_Text_Girl:
	tm_de 2945
	.string "Everybody is buying supplies for\n"
	.string "the big journey. And then the roads\l"
	.string "are closed!$"
