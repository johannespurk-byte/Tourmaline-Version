Palmera_House5_MapScripts::
	.byte 0

Palmera_House5_EventScript_Cook::
	msgbox Palmera_House5_Text_Cook, MSGBOX_NPC
	end

Palmera_House5_EventScript_Guest::
	msgbox Palmera_House5_Text_Guest, MSGBOX_NPC
	end

Palmera_House5_Text_Cook:
	tm_de 2933
	.string "Fried noodles with coconut, the\n"
	.string "best on the whole coast! A boy with\l"
	.string "notes has just paid for three\l"
	.string "portions. He looked rather grumpy.$"

Palmera_House5_Text_Guest:
	tm_de 2934
	.string "I only wanted to try them. That was\n"
	.string "four plates ago.$"
