Palmera_House8_MapScripts::
	.byte 0

Palmera_House8_EventScript_Belt::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_PALMERA_3, Palmera_House8_EventScript_BeltAfter
	msgbox Palmera_House8_Text_Belt, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 2
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_PALMERA_3
	msgbox Palmera_House8_Text_BeltAfter, MSGBOX_DEFAULT
	release
	end

Palmera_House8_EventScript_BeltAfter::
	msgbox Palmera_House8_Text_BeltAfter, MSGBOX_DEFAULT
	release
	end

Palmera_House8_EventScript_Buizel::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BUIZEL, CRY_MODE_NORMAL
	msgbox Palmera_House8_Text_Buizel, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Palmera_House8_Text_Belt:
	tm_de 2939
	.string "A hundred push-ups on the\n"
	.string "surfboard, every morning! In the\l"
	.string "surf!\p"
	.string "You want to challenge the GYM? Then\n"
	.string "you'll need this!$"

Palmera_House8_Text_BeltAfter:
	tm_de 2940
	.string "I've never eaten one of those\n"
	.string "myself. That would be cheating!$"

Palmera_House8_Text_Buizel:
	tm_de 2941
	.string "BUIZEL: Bui-bui!\p"
	.string "Its tails spin like a propeller.$"
