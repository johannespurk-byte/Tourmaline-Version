CoraliaIsle_Lighthouse_Lenses_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_Lighthouse_Lenses_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, CoraliaIsle_Lighthouse_Lenses_OnLoad
	.byte 0

CoraliaIsle_Lighthouse_Lenses_OnTransition:
	setvar VAR_TEMP_1, 24
	call_if_ge VAR_CORALIA_LIGHT, 4, CoraliaIsle_Lighthouse_Lenses_EventScript_Solved
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_Solved::
	setvar VAR_TEMP_1, 35
	return

CoraliaIsle_Lighthouse_Lenses_OnLoad:
	call_if_lt VAR_CORALIA_LIGHT, 4, CoraliaIsle_Lighthouse_Lenses_EventScript_HangVeil
	special Tourmaline_DrawBeam
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_HangVeil::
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
	goto_if_ge VAR_CORALIA_LIGHT, 4, CoraliaIsle_Lighthouse_Lenses_EventScript_Finished
	goto_if_not_defeated TRAINER_ISLE_NIGHT_3, CoraliaIsle_Lighthouse_Lenses_EventScript_HandsOff
	playse SE_CLICK
	special Tourmaline_TurnMirror
	specialvar VAR_RESULT, Tourmaline_DrawBeam
	special DrawWholeMapView
	goto_if_eq VAR_RESULT, TRUE, CoraliaIsle_Lighthouse_Lenses_EventScript_VeilBurns
	releaseall
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_Finished::
	msgbox CoraliaIsle_Lighthouse_Lenses_Text_MirrorsDone, MSGBOX_DEFAULT
	releaseall
	end

@ the third one of them does not let anybody touch the mirrors
CoraliaIsle_Lighthouse_Lenses_EventScript_HandsOff::
	applymovement LOCALID_LIGHT_GRUNT, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox CoraliaIsle_Lighthouse_Lenses_Text_HandsOff, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ISLE_NIGHT_3, CoraliaIsle_Lighthouse_Lenses_Text_GruntDefeat
	releaseall
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_VeilBurns::
	delay 30
	playse SE_M_MORNING_SUN
	delay 40
	playse SE_ICE_BREAK
	setmetatile 12, 2, 0x21B, FALSE
	setmetatile 12, 3, 0x229, FALSE
	special DrawWholeMapView
	setvar VAR_CORALIA_LIGHT, 4
	msgbox CoraliaIsle_Lighthouse_Lenses_Text_VeilBurns, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_Veil::
	lockall
	goto_if_ge VAR_CORALIA_LIGHT, 4, CoraliaIsle_Lighthouse_Lenses_EventScript_VeilGone
	msgbox CoraliaIsle_Lighthouse_Lenses_Text_Veil, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_VeilGone::
	msgbox CoraliaIsle_Lighthouse_Lenses_Text_VeilGone, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Lenses_EventScript_Grunt::
	trainerbattle_single TRAINER_ISLE_NIGHT_3, CoraliaIsle_Lighthouse_Lenses_Text_GruntIntro, CoraliaIsle_Lighthouse_Lenses_Text_GruntDefeat
	msgbox CoraliaIsle_Lighthouse_Lenses_Text_GruntAfter, MSGBOX_AUTOCLOSE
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
	tm_de 559
	.string "The light runs straight from mirror\n"
	.string "to mirror. Better leave them like\l"
	.string "this!$"

CoraliaIsle_Lighthouse_Lenses_Text_HandsOff:
	tm_de 557
	.string "Stop! Hands off the mirrors!$"

CoraliaIsle_Lighthouse_Lenses_Text_VeilBurns:
	tm_de 563
	.string "The light hits the darkness!\p"
	.string "It hisses, it writhes… and scatters\n"
	.string "like ash in the wind.\p"
	.string "The stairs to the lamp are free!$"

CoraliaIsle_Lighthouse_Lenses_Text_Veil:
	tm_de 562
	.string "The stairs are filled with living\n"
	.string "darkness. Two red eyes glow in it.\p"
	.string "Your hand turns ice cold. Nobody\n"
	.string "can get through here… as long as\l"
	.string "it's dark.$"

CoraliaIsle_Lighthouse_Lenses_Text_VeilGone:
	tm_de 564
	.string "Not a trace of the darkness is\n"
	.string "left.$"

CoraliaIsle_Lighthouse_Lenses_Text_Source:
	tm_de 560
	.string "Sunlight falls in through a lens.\n"
	.string "It becomes a beam as straight as an\l"
	.string "arrow.\p"
	.string "The mirrors in the room can be\n"
	.string "turned.$"

CoraliaIsle_Lighthouse_Lenses_Text_Wheels:
	tm_de 565
	.string "The clockwork that turns the lamp.\n"
	.string "It ticks very quietly, like a\l"
	.string "sleeping heart.$"

CoraliaIsle_Lighthouse_Lenses_Text_Lens:
	tm_de 558
	.string "A spare lens. Your face looks huge\n"
	.string "in it!$"

CoraliaIsle_Lighthouse_Lenses_Text_Tools:
	tm_de 561
	.string "Polish, cloths and a feather\n"
	.string "duster. Everything is neatly in its\l"
	.string "place.$"

CoraliaIsle_Lighthouse_Lenses_Text_GruntIntro:
	tm_de 556
	.string "Stop! I spent an hour getting these\n"
	.string "mirrors out of line. An hour!\p"
	.string "No ray of light gets to NYX as long\n"
	.string "as I'm standing here!$"

CoraliaIsle_Lighthouse_Lenses_Text_GruntDefeat:
	tm_de 555
	.string "An hour of work, for nothing…$"

CoraliaIsle_Lighthouse_Lenses_Text_GruntAfter:
	tm_de 554
	.string "A tip? From me? Forget it!\p"
	.string "…All right: every mirror only knows\n"
	.string "two positions. And the dark on the\l"
	.string "stairs hates light.$"
