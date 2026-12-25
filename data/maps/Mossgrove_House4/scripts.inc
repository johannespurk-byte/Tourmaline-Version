Mossgrove_House4_MapScripts::
	.byte 0

Mossgrove_House4_EventScript_Sister::
	msgbox Mossgrove_House4_Text_Sister, MSGBOX_NPC
	end

Mossgrove_House4_EventScript_Father::
	msgbox Mossgrove_House4_Text_Father, MSGBOX_NPC
	end

Mossgrove_House4_Text_Sister:
	tm_de 2256
	.string "The GYM LEADER lives next door to\n"
	.string "the forest. In the forest, that is!\p"
	.string "Before the journey, the LEADER\n"
	.string "trained out there every night, even\l"
	.string "in the rain.$"

Mossgrove_House4_Text_Father:
	tm_de 2255
	.string "I look after the GYM's garden until\n"
	.string "it opens again. The plants are\l"
	.string "getting a bit… lively.$"
