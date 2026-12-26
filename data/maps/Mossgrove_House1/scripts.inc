Mossgrove_House1_MapScripts::
	.byte 0

Mossgrove_House1_EventScript_Carver::
	msgbox Mossgrove_House1_Text_Carver, MSGBOX_NPC
	end

Mossgrove_House1_EventScript_Boy::
	msgbox Mossgrove_House1_Text_Boy, MSGBOX_NPC
	end

Mossgrove_House1_Text_Carver:
	tm_de 2484
	.string "I carve POKéMON out of fallen\n"
	.string "branches. The one over there was\l"
	.string "supposed to be a TORCHIC.\p"
	.string "Now it's a chair.$"

Mossgrove_House1_Text_Boy:
	tm_de 2483
	.string "Our door always creaks. Grandpa\n"
	.string "says that's the wood telling\l"
	.string "stories.$"
