Palmera_House1_MapScripts::
	.byte 0

Palmera_House1_EventScript_Mother::
	msgbox Palmera_House1_Text_Mother, MSGBOX_NPC
	end

Palmera_House1_EventScript_Child::
	msgbox Palmera_House1_Text_Child, MSGBOX_NPC
	end

Palmera_House1_Text_Mother:
	tm_de 1059
	.string "Welcome to PALMERA! Our door is\n"
	.string "always open. Well… it doesn't have\l"
	.string "a lock.$"

Palmera_House1_Text_Child:
	tm_de 1058
	.string "When it rains, it drips exactly\n"
	.string "onto my brother's bed. I chose mine\l"
	.string "first!$"
