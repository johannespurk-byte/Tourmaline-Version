Palmera_House6_MapScripts::
	.byte 0

Palmera_House6_EventScript_Collector::
	lock
	faceplayer
	msgbox Palmera_House6_Text_Collector, MSGBOX_DEFAULT
	goto Palmera_House6_EventScript_Stones
	end

Palmera_House6_EventScript_Stones::
	lock
	faceplayer
	message Palmera_House6_Text_CollectorOffer
	waitmessage
	pokemart Palmera_House6_Stones_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Palmera_House6_Stones_Items:
	.2byte ITEM_FIRE_STONE
	.2byte ITEM_WATER_STONE
	.2byte ITEM_THUNDER_STONE
	.2byte ITEM_LEAF_STONE
	.2byte ITEM_ICE_STONE
	.2byte ITEM_DUSK_STONE
	.2byte ITEM_METAL_COAT
	.2byte ITEM_DRAGON_SCALE
	.2byte ITEM_HARD_STONE
	.2byte ITEM_SOFT_SAND
	.2byte ITEM_SILVER_POWDER
	.2byte ITEM_BLACK_SLUDGE
	.2byte ITEM_THROAT_SPRAY
	.2byte ITEM_SHARP_BEAK
	pokemartlistend

Palmera_House6_EventScript_Twin::
	msgbox Palmera_House6_Text_Twin, MSGBOX_NPC
	end

Palmera_House6_Text_CollectorOffer:
	tm_de 1043
	.string "But I'll sell some to a real\n"
	.string "TRAINER. Even an EEVEE could make\l"
	.string "eighteen different things out of\l"
	.string "them!$"

Palmera_House6_Text_Collector:
	tm_de 1042
	.string "I collect stones that react to\n"
	.string "POKéMON. The day before yesterday,\l"
	.string "a man wanted to buy all of them.\l"
	.string "“For the eternal light”, he said.\p"
	.string "I threw him out!$"

Palmera_House6_Text_Twin:
	tm_de 1044
	.string "Dad's stones hum at night. I hum\n"
	.string "along!$"
