Mossgrove_House2_MapScripts::
	.byte 0

Mossgrove_House2_EventScript_Mother::
	msgbox Mossgrove_House2_Text_Mother, MSGBOX_NPC
	end

Mossgrove_House2_EventScript_Child::
	msgbox Mossgrove_House2_Text_Child, MSGBOX_NPC
	end

Mossgrove_House2_EventScript_Seedot::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SEEDOT, CRY_MODE_NORMAL
	msgbox Mossgrove_House2_Text_Seedot, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Mossgrove_House2_Text_Mother:
	tm_de 2275
	.string "We have to count our nuts every\n"
	.string "evening. One of them is always a\l"
	.string "SEEDOT!$"

Mossgrove_House2_Text_Child:
	tm_de 2274
	.string "I nearly cracked it! It was not\n"
	.string "happy…$"

Mossgrove_House2_Text_Seedot:
	tm_de 2276
	.string "{TM_NAME}SEEDOT: Doot?$"
