CoraliaIsle_Lighthouse_Lenses_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_Lighthouse_Lenses_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, CoraliaIsle_Lighthouse_Lenses_OnLoad
	.byte 0

CoraliaIsle_Lighthouse_Lenses_OnTransition:
	setvar VAR_TEMP_1, 24
	call_if_ge VAR_CORALIA_TOWER, 7, CoraliaIsle_Lighthouse_Lenses_EventScript_Solved
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_Solved::
	setvar VAR_TEMP_1, 35
	return

CoraliaIsle_Lighthouse_Lenses_OnLoad:
	call_if_lt VAR_CORALIA_TOWER, 7, CoraliaIsle_Lighthouse_Lenses_EventScript_CloseShutter
	special Tourmaline_DrawBeam
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_CloseShutter::
	setmetatile 12, 2, 0x280, TRUE
	setmetatile 12, 3, 0x281, TRUE
	return

CoraliaIsle_Lighthouse_Lenses_EventScript_Mirror0::
	lockall
	setvar VAR_0x8004, 0
	goto CoraliaIsle_Lighthouse_Lenses_EventScript_Turn
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_Mirror1::
	lockall
	setvar VAR_0x8004, 1
	goto CoraliaIsle_Lighthouse_Lenses_EventScript_Turn
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_Mirror2::
	lockall
	setvar VAR_0x8004, 2
	goto CoraliaIsle_Lighthouse_Lenses_EventScript_Turn
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_Mirror3::
	lockall
	setvar VAR_0x8004, 3
	goto CoraliaIsle_Lighthouse_Lenses_EventScript_Turn
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_Mirror4::
	lockall
	setvar VAR_0x8004, 4
	goto CoraliaIsle_Lighthouse_Lenses_EventScript_Turn
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_Mirror5::
	lockall
	setvar VAR_0x8004, 5
	goto CoraliaIsle_Lighthouse_Lenses_EventScript_Turn
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_Turn::
	goto_if_ge VAR_CORALIA_TOWER, 7, CoraliaIsle_Lighthouse_Lenses_EventScript_Finished
	playse SE_CLICK
	special Tourmaline_TurnMirror
	specialvar VAR_RESULT, Tourmaline_DrawBeam
	special DrawWholeMapView
	goto_if_eq VAR_RESULT, TRUE, CoraliaIsle_Lighthouse_Lenses_EventScript_ShutterOpens
	releaseall
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_Finished::
	msgbox CoraliaIsle_Lighthouse_Lenses_Text_MirrorsDone, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_ShutterOpens::
	delay 30
	playse SE_M_MORNING_SUN
	delay 40
	playse SE_UNLOCK
	setmetatile 12, 2, 0x21B, FALSE
	setmetatile 12, 3, 0x229, FALSE
	special DrawWholeMapView
	setvar VAR_CORALIA_TOWER, 7
	msgbox CoraliaIsle_Lighthouse_Lenses_Text_ShutterOpens, MSGBOX_DEFAULT
	releaseall
	end


CoraliaIsle_Lighthouse_Lenses_EventScript_Gate::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 7, CoraliaIsle_Lighthouse_Lenses_EventScript_GateOpen
	playse SE_PIN
	msgbox CoraliaIsle_Lighthouse_Lenses_Text_GateClosed, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_GateOpen::
	msgbox CoraliaIsle_Lighthouse_Lenses_Text_GateOpen, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_Source::
	msgbox CoraliaIsle_Lighthouse_Lenses_Text_Source, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_Wheels::
	msgbox CoraliaIsle_Lighthouse_Lenses_Text_Wheels, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_Lens::
	msgbox CoraliaIsle_Lighthouse_Lenses_Text_Lens, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_Tools::
	msgbox CoraliaIsle_Lighthouse_Lenses_Text_Tools, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Lenses_Text_MirrorsDone:
	tm_de 603
	.string "The light runs straight from mirror\n"
	.string "to mirror. Better leave them like\l"
	.string "this!$"

CoraliaIsle_Lighthouse_Lenses_Text_ShutterOpens:
	tm_de 604
	.string "The beam hits the eye of glass!\p"
	.string "It blinks, it hums… and the shutter\n"
	.string "rolls up all by itself.\p"
	.string "The way up is open!$"

CoraliaIsle_Lighthouse_Lenses_Text_GateClosed:
	tm_de 600
	.string "A shutter of steel. In its middle\n"
	.string "sits an eye of glass that looks at\l"
	.string "you sleepily.\p"
	.string "“ONLY LIGHT OPENS ME”, it says\n"
	.string "below.$"

CoraliaIsle_Lighthouse_Lenses_Text_GateOpen:
	tm_de 601
	.string "The way up is open!$"

CoraliaIsle_Lighthouse_Lenses_Text_Source:
	tm_de 605
	.string "Sunlight falls in through a lens.\n"
	.string "It becomes a beam as straight as an\l"
	.string "arrow.\p"
	.string "The mirrors in the room can be\n"
	.string "turned.$"

CoraliaIsle_Lighthouse_Lenses_Text_Wheels:
	tm_de 607
	.string "The clockwork that turns the lamp.\n"
	.string "It ticks very quietly, like a\l"
	.string "sleeping heart.$"

CoraliaIsle_Lighthouse_Lenses_Text_Lens:
	tm_de 602
	.string "A spare lens. Your face looks huge\n"
	.string "in it!$"

CoraliaIsle_Lighthouse_Lenses_Text_Tools:
	tm_de 606
	.string "Polish, cloths and a feather\n"
	.string "duster. Everything is neatly in its\l"
	.string "place.$"
