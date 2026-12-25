Mossgrove_HerbShop_MapScripts::
	.byte 0

Mossgrove_HerbShop_EventScript_Clerk::
	lock
	faceplayer
	message Mossgrove_HerbShop_Text_Clerk
	waitmessage
	pokemart Mossgrove_HerbShop_Clerk_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Mossgrove_HerbShop_Clerk_Items:
	.2byte ITEM_ENERGY_POWDER
	.2byte ITEM_ENERGY_ROOT
	.2byte ITEM_HEAL_POWDER
	.2byte ITEM_REVIVAL_HERB
	.2byte ITEM_ORAN_BERRY
	.2byte ITEM_PECHA_BERRY
	.2byte ITEM_CHERI_BERRY
	.2byte ITEM_RAWST_BERRY
	.2byte ITEM_WHITE_HERB
	.2byte ITEM_MENTAL_HERB
	pokemartlistend

Mossgrove_HerbShop_EventScript_Healer::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_MOSSGROVE_HERB, Mossgrove_HerbShop_EventScript_HealerAfter
	msgbox Mossgrove_HerbShop_Text_Healer, MSGBOX_DEFAULT
	giveitem ITEM_HEAL_POWDER, 2
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MOSSGROVE_HERB
	msgbox Mossgrove_HerbShop_Text_HealerAfter, MSGBOX_DEFAULT
	release
	end

Mossgrove_HerbShop_EventScript_HealerAfter::
	msgbox Mossgrove_HerbShop_Text_HealerAfter, MSGBOX_DEFAULT
	release
	end

Mossgrove_HerbShop_EventScript_Oddish::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ODDISH, CRY_MODE_NORMAL
	msgbox Mossgrove_HerbShop_Text_Oddish, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Mossgrove_HerbShop_Text_Clerk:
	tm_de 2312
	.string "Welcome to the HERB SHOP.\n"
	.string "Everything here grows in our woods.\p"
	.string "It tastes bitter, but it works!$"

Mossgrove_HerbShop_Text_Healer:
	tm_de 2313
	.string "Herbal medicine is cheap and\n"
	.string "strong, but POKéMON hate the taste.\p"
	.string "Try it. The first dose is on the\n"
	.string "house!$"

Mossgrove_HerbShop_Text_HealerAfter:
	tm_de 2314
	.string "Use it too often and your POKéMON\n"
	.string "will like you less. Give them a\l"
	.string "treat afterwards!$"

Mossgrove_HerbShop_Text_Oddish:
	tm_de 2315
	.string "{TM_NAME}ODDISH: Oddish!\p"
	.string "There's a price tag on its leaves.\n"
	.string "That must be a mistake…$"
