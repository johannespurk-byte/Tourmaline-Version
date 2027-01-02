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
	call_if_eq VAR_QUEST_MAIL, 1, Mossgrove_HerbShop_EventScript_Letter4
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

Mossgrove_HerbShop_EventScript_Letter4::
	goto_if_set FLAG_QUEST_LETTER_4, Common_EventScript_NopReturn
	msgbox Mossgrove_HerbShop_Text_LetterHere, MSGBOX_DEFAULT
	playse SE_BALL_TRAY_ENTER
	msgbox Mossgrove_HerbShop_Text_Letter, MSGBOX_DEFAULT
	setflag FLAG_QUEST_LETTER_4
	msgbox Mossgrove_HerbShop_Text_LetterThanks, MSGBOX_DEFAULT
	return

Mossgrove_HerbShop_EventScript_Oddish::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ODDISH, CRY_MODE_NORMAL
	msgbox Mossgrove_HerbShop_Text_Oddish, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Mossgrove_HerbShop_Text_LetterHere:
	tm_de 1071
	.string "Bitter medicine, sweet laugh?\n"
	.string "Hahaha! That can only be me! Give\l"
	.string "me that letter!$"

Mossgrove_HerbShop_Text_Letter:
	tm_de 1070
	.string "“Old friend! LAPRAS had a cough. I\n"
	.string "gave it your powder. It hasn't\l"
	.string "coughed since. It hasn't looked at\l"
	.string "me since, either.\p"
	.string "“Please send another kilo. JONTE.”$"

Mossgrove_HerbShop_Text_LetterThanks:
	tm_de 1072
	.string "Hahaha! That's how it has to be! If\n"
	.string "they're offended, they're healthy!$"

Mossgrove_HerbShop_Text_Clerk:
	tm_de 1067
	.string "Welcome to the HERB SHOP.\n"
	.string "Everything here grows in our woods.\p"
	.string "It tastes bitter, but it works!$"

Mossgrove_HerbShop_Text_Healer:
	tm_de 1068
	.string "Herbal medicine is cheap and\n"
	.string "strong, but POKéMON hate the taste.\p"
	.string "Try it. The first dose is on the\n"
	.string "house!$"

Mossgrove_HerbShop_Text_HealerAfter:
	tm_de 1069
	.string "Use it too often and your POKéMON\n"
	.string "will like you less. Give them a\l"
	.string "treat afterwards!$"

Mossgrove_HerbShop_Text_Oddish:
	tm_de 1073
	.string "{TM_NAME}ODDISH: Oddish!\p"
	.string "There's a price tag on its leaves.\n"
	.string "That must be a mistake…$"
