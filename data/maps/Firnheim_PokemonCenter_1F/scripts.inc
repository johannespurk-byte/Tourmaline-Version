Firnheim_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Firnheim_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

Firnheim_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_FIRNHEIM
	end

Firnheim_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_FIRNHEIM_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

Firnheim_PokemonCenter_1F_EventScript_Warmer::
	msgbox Firnheim_PokemonCenter_1F_Text_Warmer, MSGBOX_NPC
	end

Firnheim_PokemonCenter_1F_EventScript_Knitter::
	msgbox Firnheim_PokemonCenter_1F_Text_Knitter, MSGBOX_NPC
	end

Firnheim_PokemonCenter_1F_EventScript_Fireplace::
	msgbox Firnheim_PokemonCenter_1F_Text_Fireplace, MSGBOX_SIGN
	end

Firnheim_PokemonCenter_1F_Text_Warmer:
	tm_de 811
	.string "Five more minutes. I've been saying\n"
	.string "that since breakfast.$"

Firnheim_PokemonCenter_1F_Text_Knitter:
	tm_de 810
	.string "I knit socks for POKéMON. MANECTRIC\n"
	.string "needs four, GLALIE needs none at\l"
	.string "all. That one is easy!$"

Firnheim_PokemonCenter_1F_Text_Fireplace:
	tm_de 809
	.string "Eleven pairs of gloves are drying\n"
	.string "at the fire. And one single one.$"
