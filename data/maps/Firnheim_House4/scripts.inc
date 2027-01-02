Firnheim_House4_MapScripts::
	.byte 0

Firnheim_House4_EventScript_Weaver::
	msgbox Firnheim_House4_Text_Weaver, MSGBOX_NPC
	end

Firnheim_House4_EventScript_Eira::
	lock
	faceplayer
	goto_if_ge VAR_FROST_STORY, 7, Firnheim_House4_EventScript_EiraBadge
	setspeaker SP_NAME_EIRA
	msgbox Firnheim_House4_Text_Eira, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	release
	end

Firnheim_House4_EventScript_EiraBadge::
	setspeaker SP_NAME_EIRA
	msgbox Firnheim_House4_Text_EiraBadge, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	release
	end

Firnheim_House4_EventScript_Books::
	msgbox Firnheim_House4_Text_Books, MSGBOX_SIGN
	end

Firnheim_House4_Text_Eira:
	tm_de 801
	.string "There you are! I've been in the\n"
	.string "bathhouse for two hours. Look, my\l"
	.string "fingers are all wrinkled!\p"
	.string "My little brother is waiting for\n"
	.string "you in the GYM. Don't tell him that\l"
	.string "I call him my little brother. Let\l"
	.string "me take care of your team.$"

Firnheim_House4_Text_EiraBadge:
	tm_de 802
	.string "You've beaten EINAR? Ha! Now he has\n"
	.string "to do the dishes for a month. That\l"
	.string "was our bet.\p"
	.string "GLALIE is sleeping soundly, by the\n"
	.string "way. I told it about you. Hold\l"
	.string "still, I'll heal your team.$"

Firnheim_House4_Text_Weaver:
	tm_de 803
	.string "EIRA talks to GLALIE, EINAR talks\n"
	.string "to the northern lights. At dinner,\l"
	.string "nobody talks at all. It's very\l"
	.string "relaxing.$"

Firnheim_House4_Text_Books:
	tm_de 800
	.string "“The eighteen totems of ETERNIA”.\n"
	.string "Next to ICE, somebody has written:\l"
	.string "“the best one”. Next to GRASS,\l"
	.string "somebody has written: “NOT TRUE!\l"
	.string "S.”$"
