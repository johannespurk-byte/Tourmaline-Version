Mossgrove_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Mossgrove_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

Mossgrove_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_MOSSGROVE
	end

Mossgrove_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_MOSSGROVE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

Mossgrove_PokemonCenter_1F_EventScript_Hiker::
	msgbox Mossgrove_PokemonCenter_1F_Text_Hiker, MSGBOX_NPC
	end

Mossgrove_PokemonCenter_1F_EventScript_Twin::
	msgbox Mossgrove_PokemonCenter_1F_Text_Twin, MSGBOX_NPC
	end

Mossgrove_PokemonCenter_1F_EventScript_Fireplace::
	msgbox Mossgrove_PokemonCenter_1F_Text_Fireplace, MSGBOX_SIGN
	end

Mossgrove_PokemonCenter_1F_EventScript_Planter::
	lockall
	goto_if_eq VAR_QUEST_HIDE, 2, Mossgrove_PokemonCenter_1F_EventScript_Found
	msgbox Mossgrove_PokemonCenter_1F_Text_Planter, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_PokemonCenter_1F_EventScript_Found::
	msgbox Mossgrove_PokemonCenter_1F_Text_Giggles, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MISDREAVUS, CRY_MODE_ENCOUNTER
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Mossgrove_PokemonCenter_1F_Text_Found, MSGBOX_DEFAULT
	waitmoncry
	playse SE_SUCCESS
	setvar VAR_QUEST_HIDE, 3
	msgbox Mossgrove_PokemonCenter_1F_Text_NextRound, MSGBOX_DEFAULT
	releaseall
	end

Mossgrove_PokemonCenter_1F_Text_Giggles:
	tm_de 1120
	.string "Berry bushes. A little sign says:\n"
	.string "“For hungry POKéMON”\p"
	.string "…Somebody has written “AND GHOSTS”\n"
	.string "underneath.$"

Mossgrove_PokemonCenter_1F_Text_Found:
	tm_de 1119
	.string "MISDREAVUS: Dreee-BOO!!\p"
	.string "The NURSE drops a tray. Found!$"

Mossgrove_PokemonCenter_1F_Text_NextRound:
	tm_de 1122
	.string "It bows to the NURSE as an apology\n"
	.string "and floats through the ceiling.\p"
	.string "The boy at the well knows the last\n"
	.string "rhyme!$"

Mossgrove_PokemonCenter_1F_Text_Fireplace:
	tm_de 1118
	.string "The fire crackles. It smells of\n"
	.string "resin and roasted chestnuts.$"

Mossgrove_PokemonCenter_1F_Text_Planter:
	tm_de 1123
	.string "Berry bushes. A little sign says:\n"
	.string "“For hungry POKéMON”$"

Mossgrove_PokemonCenter_1F_Text_Hiker:
	tm_de 1121
	.string "The smell of moss and fresh wood… I\n"
	.string "came for a night and I've been here\l"
	.string "for a week!$"

Mossgrove_PokemonCenter_1F_Text_Twin:
	tm_de 1124
	.string "My sister lives on the coast. We\n"
	.string "wave at each other with lamps at\l"
	.string "night!$"
