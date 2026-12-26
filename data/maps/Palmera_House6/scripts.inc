Palmera_House6_MapScripts::
	.byte 0

Palmera_House6_EventScript_Collector::
	msgbox Palmera_House6_Text_Collector, MSGBOX_NPC
	end

Palmera_House6_EventScript_Twin::
	msgbox Palmera_House6_Text_Twin, MSGBOX_NPC
	end

Palmera_House6_Text_Collector:
	tm_de 1070
	.string "I collect stones that react to\n"
	.string "POKéMON. The day before yesterday,\l"
	.string "a man wanted to buy all of them.\l"
	.string "“For the eternal light”, he said.\p"
	.string "I threw him out!$"

Palmera_House6_Text_Twin:
	tm_de 1071
	.string "Dad's stones hum at night. I hum\n"
	.string "along!$"
