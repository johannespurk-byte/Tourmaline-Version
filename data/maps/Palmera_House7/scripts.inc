Palmera_House7_MapScripts::
	.byte 0

Palmera_House7_EventScript_Roofer::
	msgbox Palmera_House7_Text_Roofer, MSGBOX_NPC
	end

Palmera_House7_EventScript_Son::
	msgbox Palmera_House7_Text_Son, MSGBOX_NPC
	end

Palmera_House7_Text_Roofer:
	tm_de 2937
	.string "Eighty palm leaves to a square,\n"
	.string "tied with a double knot. My roofs\l"
	.string "withstand every storm!$"

Palmera_House7_Text_Son:
	tm_de 2938
	.string "Every storm except last night's.\n"
	.string "But we don't mention that.$"
