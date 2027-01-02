Firnheim_Mart_MapScripts::
	.byte 0

Firnheim_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Firnheim_Mart_Clerk_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Firnheim_Mart_Clerk_Items:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_DUSK_BALL
	.2byte ITEM_QUICK_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_WISHING_PIECE
	pokemartlistend

Firnheim_Mart_EventScript_TmSeller::
	lock
	faceplayer
	message Firnheim_Mart_Text_TmSeller
	waitmessage
	pokemart Firnheim_Mart_TmSeller_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Firnheim_Mart_TmSeller_Items:
	.2byte ITEM_TM_ICE_BEAM
	.2byte ITEM_TM_BLIZZARD
	.2byte ITEM_TM_THUNDERBOLT
	.2byte ITEM_TM_ICE_PUNCH
	.2byte ITEM_TM_THUNDER_PUNCH
	.2byte ITEM_TM_AURORA_VEIL
	.2byte ITEM_TM_DAZZLING_GLEAM
	.2byte ITEM_TM_ENERGY_BALL
	.2byte ITEM_TM_PSYSHOCK
	.2byte ITEM_TM_CALM_MIND
	.2byte ITEM_TM_IRON_HEAD
	.2byte ITEM_TM_SCALD
	pokemartlistend

Firnheim_Mart_EventScript_Camper::
	msgbox Firnheim_Mart_Text_Camper, MSGBOX_NPC
	end

Firnheim_Mart_EventScript_Beauty::
	msgbox Firnheim_Mart_Text_Beauty, MSGBOX_NPC
	end

Firnheim_Mart_EventScript_Shelf::
	msgbox Firnheim_Mart_Text_Shelf, MSGBOX_SIGN
	end

Firnheim_Mart_EventScript_Barrel::
	msgbox Firnheim_Mart_Text_Barrel, MSGBOX_SIGN
	end

Firnheim_Mart_Text_TmSeller:
	tm_de 808
	.string "Lightning, ice and a little bit of\n"
	.string "magic! These TMs were written under\l"
	.string "the northern lights.$"

Firnheim_Mart_Text_Camper:
	tm_de 806
	.string "DUSK BALLS are best at night and in\n"
	.string "caves. And up here, it's nearly\l"
	.string "always dark in winter!$"

Firnheim_Mart_Text_Beauty:
	tm_de 805
	.string "I only came for the skin cream with\n"
	.string "snow algae. It tingles so nicely!$"

Firnheim_Mart_Text_Shelf:
	tm_de 807
	.string "Gloves, ICE HEAL, hot-water\n"
	.string "bottles. And an empty space where\l"
	.string "the cookies used to be.$"

Firnheim_Mart_Text_Barrel:
	tm_de 804
	.string "A barrel of pickled fish. You close\n"
	.string "the lid again. Quickly.$"
