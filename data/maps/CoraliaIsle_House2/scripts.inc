CoraliaIsle_House2_MapScripts::
	.byte 0

CoraliaIsle_House2_EventScript_Giver::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_CORALIA_ISLE_POTIONS, CoraliaIsle_House2_EventScript_After
	msgbox CoraliaIsle_House2_Text_Gift, MSGBOX_DEFAULT
	giveitem ITEM_POTION, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_CORALIA_ISLE_POTIONS
	msgbox CoraliaIsle_House2_Text_After, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_House2_EventScript_After::
	msgbox CoraliaIsle_House2_Text_After, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_House2_EventScript_Mon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MAREEP, CRY_MODE_NORMAL
	msgbox CoraliaIsle_House2_Text_Mon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_House2_Text_Gift:
	tm_de 217
	.string "I knit sweaters from my MAREEP's\n"
	.string "wool. They're wonderfully warm, but\l"
	.string "they crackle a bit!\p"
	.string "Take these with you. You'll need\n"
	.string "them more than I do.$"

CoraliaIsle_House2_Text_After:
	tm_de 216
	.string "The picture in your hallway shows\n"
	.string "my MAREEP. Your MOM painted it\l"
	.string "herself!$"

CoraliaIsle_House2_Text_Mon:
	tm_de 218
	.string "{TM_NAME}MAREEP: Baaah!$"
