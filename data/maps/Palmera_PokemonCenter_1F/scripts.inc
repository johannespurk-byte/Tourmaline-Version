Palmera_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Palmera_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

Palmera_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_PALMERA
	end

Palmera_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_PALMERA_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

Palmera_PokemonCenter_1F_EventScript_Swimmer::
	msgbox Palmera_PokemonCenter_1F_Text_Swimmer, MSGBOX_NPC
	end

Palmera_PokemonCenter_1F_EventScript_Fan::
	msgbox Palmera_PokemonCenter_1F_Text_Fan, MSGBOX_NPC
	end

Palmera_PokemonCenter_1F_EventScript_Fireplace::
	msgbox Palmera_PokemonCenter_1F_Text_Fireplace, MSGBOX_SIGN
	end

Palmera_PokemonCenter_1F_Text_Swimmer:
	tm_de 1085
	.string "A fireplace at the beach? You\n"
	.string "wouldn't believe how cold you are\l"
	.string "after three hours in the sea!$"

Palmera_PokemonCenter_1F_Text_Fan:
	tm_de 1083
	.string "The carpenters came from MOSSGROVE,\n"
	.string "across the sea. That's why it\l"
	.string "smells of the forest in here!$"

Palmera_PokemonCenter_1F_Text_Fireplace:
	tm_de 1084
	.string "Wet swimming trunks are drying\n"
	.string "above the fire.$"
