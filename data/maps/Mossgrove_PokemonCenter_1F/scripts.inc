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
	msgbox Mossgrove_PokemonCenter_1F_Text_Planter, MSGBOX_SIGN
	end

Mossgrove_PokemonCenter_1F_Text_Fireplace:
	tm_de 2295
	.string "The fire crackles. It smells of\n"
	.string "resin and roasted chestnuts.$"

Mossgrove_PokemonCenter_1F_Text_Planter:
	tm_de 2297
	.string "Berry bushes. A little sign says:\n"
	.string "“For hungry POKéMON”$"

Mossgrove_PokemonCenter_1F_Text_Hiker:
	tm_de 2296
	.string "The smell of moss and fresh wood… I\n"
	.string "came for a night and I've been here\l"
	.string "for a week!$"

Mossgrove_PokemonCenter_1F_Text_Twin:
	tm_de 2298
	.string "My sister lives on the coast. We\n"
	.string "wave at each other with lamps at\l"
	.string "night!$"
