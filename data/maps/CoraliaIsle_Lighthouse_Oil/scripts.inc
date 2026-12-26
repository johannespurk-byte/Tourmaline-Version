CoraliaIsle_Lighthouse_Oil_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CoraliaIsle_Lighthouse_Oil_OnFrame
	.byte 0

CoraliaIsle_Lighthouse_Oil_OnFrame:
	map_script_2 VAR_TEMP_1, 0, CoraliaIsle_Lighthouse_Oil_EventScript_Look
	.2byte 0

@ only the first time
CoraliaIsle_Lighthouse_Oil_EventScript_Look::
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_LIGHTHOUSE_OIL_SEEN, CoraliaIsle_Lighthouse_Oil_EventScript_Seen
	lockall
	setflag FLAG_LIGHTHOUSE_OIL_SEEN
	msgbox CoraliaIsle_Lighthouse_Oil_Text_Oil, MSGBOX_DEFAULT
	releaseall
CoraliaIsle_Lighthouse_Oil_EventScript_Seen::
	end

CoraliaIsle_Lighthouse_Oil_EventScript_Barrel::
	msgbox CoraliaIsle_Lighthouse_Oil_Text_Barrel, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Oil_EventScript_Window::
	msgbox CoraliaIsle_Lighthouse_Oil_Text_Window, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Oil_Text_Barrel:
	tm_de 608
	.string "A barrel full of lamp oil. It\n"
	.string "stands as firm as a rock.$"

CoraliaIsle_Lighthouse_Oil_Text_Window:
	tm_de 610
	.string "A lot of WINGULL are circling\n"
	.string "around the tower. They look dizzy.$"

CoraliaIsle_Lighthouse_Oil_Text_Oil:
	tm_de 609
	.string "Lamp oil has been spilled all over\n"
	.string "the floor. Whoever steps on it\l"
	.string "slides until something is in the\l"
	.string "way!$"
