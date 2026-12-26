Palmera_House9_MapScripts::
	.byte 0

Palmera_House9_EventScript_Sailor::
	msgbox Palmera_House9_Text_Sailor, MSGBOX_NPC
	end

Palmera_House9_EventScript_Wife::
	msgbox Palmera_House9_Text_Wife, MSGBOX_NPC
	end

Palmera_House9_Text_Sailor:
	tm_de 2942
	.string "To the south, the big rainforest\n"
	.string "begins. To the east, the hills.\l"
	.string "ETERNIA is much bigger than you'd\l"
	.string "think from the sea!$"

Palmera_House9_Text_Wife:
	tm_de 2943
	.string "He's been telling every guest about\n"
	.string "his travels for forty years. I know\l"
	.string "them all by heart. And I still like\l"
	.string "listening.$"
