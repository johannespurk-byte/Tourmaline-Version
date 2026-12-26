Palmera_House3_MapScripts::
	.byte 0

Palmera_House3_EventScript_Surfer::
	msgbox Palmera_House3_Text_Surfer, MSGBOX_NPC
	end

Palmera_House3_EventScript_Waxing::
	msgbox Palmera_House3_Text_Waxing, MSGBOX_NPC
	end

Palmera_House3_Text_Surfer:
	tm_de 1063
	.string "Red for small waves, green for big\n"
	.string "ones. And blue for the ones we only\l"
	.string "talk about.$"

Palmera_House3_Text_Waxing:
	tm_de 1064
	.string "I'm waxing the boards. He's\n"
	.string "“thinking about the sea”. That's\l"
	.string "how we divide our work.$"
