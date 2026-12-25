CoraliaIsle_Lighthouse_Cellar_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CoraliaIsle_Lighthouse_Cellar_OnLoad
	.byte 0

CoraliaIsle_Lighthouse_Cellar_OnLoad:
	call_if_ge VAR_CORALIA_LIGHT, 3, CoraliaIsle_Lighthouse_Cellar_EventScript_AllRuns
	end

CoraliaIsle_Lighthouse_Cellar_EventScript_AllRuns::
	setmetatile 15, 9, 0x201, TRUE
	setmetatile 2, 9, 0x203, TRUE
	setmetatile 4, 2, 0x205, TRUE
	return

CoraliaIsle_Lighthouse_Cellar_EventScript_AllStands::
	setmetatile 15, 9, 0x200, TRUE
	setmetatile 2, 9, 0x202, TRUE
	setmetatile 4, 2, 0x204, TRUE
	clearflag FLAG_TEMP_PUMP
	clearflag FLAG_TEMP_BOILER
	special DrawWholeMapView
	return

CoraliaIsle_Lighthouse_Cellar_EventScript_Leave::
	releaseall
	end

CoraliaIsle_Lighthouse_Cellar_EventScript_Pump::
	lockall
	goto_if_ge VAR_CORALIA_LIGHT, 3, CoraliaIsle_Lighthouse_Cellar_EventScript_PumpRuns
	goto_if_set FLAG_TEMP_PUMP, CoraliaIsle_Lighthouse_Cellar_EventScript_PumpRuns
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_PumpAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lighthouse_Cellar_EventScript_Leave
	closemessage
	playse SE_SWITCH
	delay 20
	setflag FLAG_TEMP_PUMP
	setmetatile 15, 9, 0x201, TRUE
	special DrawWholeMapView
	playse SE_PUDDLE
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_PumpStarts, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Cellar_EventScript_PumpRuns::
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_PumpRuns, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Cellar_EventScript_Boiler::
	lockall
	goto_if_ge VAR_CORALIA_LIGHT, 3, CoraliaIsle_Lighthouse_Cellar_EventScript_BoilerRuns
	goto_if_set FLAG_TEMP_BOILER, CoraliaIsle_Lighthouse_Cellar_EventScript_BoilerRuns
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_BoilerAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lighthouse_Cellar_EventScript_Leave
	closemessage
	playse SE_SWITCH
	delay 20
	goto_if_unset FLAG_TEMP_PUMP, CoraliaIsle_Lighthouse_Cellar_EventScript_TooHot
	setflag FLAG_TEMP_BOILER
	setmetatile 2, 9, 0x203, TRUE
	special DrawWholeMapView
	playse SE_M_FLAME_WHEEL
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_BoilerStarts, MSGBOX_DEFAULT
	releaseall
	end

@ the wrong order: everything stops
CoraliaIsle_Lighthouse_Cellar_EventScript_TooHot::
	playse SE_M_HAZE
	call CoraliaIsle_Lighthouse_Cellar_EventScript_AllStands
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_TooHot, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Cellar_EventScript_NoSteam::
	playse SE_FAILURE
	call CoraliaIsle_Lighthouse_Cellar_EventScript_AllStands
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_NoSteam, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Cellar_EventScript_BoilerRuns::
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_BoilerRuns, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Cellar_EventScript_Generator::
	lockall
	goto_if_ge VAR_CORALIA_LIGHT, 3, CoraliaIsle_Lighthouse_Cellar_EventScript_GeneratorRuns
	goto_if_set FLAG_TEMP_GENERATOR, CoraliaIsle_Lighthouse_Cellar_EventScript_GeneratorRuns
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_GeneratorAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lighthouse_Cellar_EventScript_Leave
	closemessage
	playse SE_SWITCH
	delay 20
	goto_if_unset FLAG_TEMP_BOILER, CoraliaIsle_Lighthouse_Cellar_EventScript_NoSteam
	setmetatile 4, 2, 0x205, TRUE
	special DrawWholeMapView
	playse SE_TRUCK_MOVE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	playse SE_M_THUNDERBOLT
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_GeneratorStarts, MSGBOX_DEFAULT
	closemessage
	playse SE_UNLOCK
	delay 40
	setvar VAR_CORALIA_LIGHT, 3
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_GateRattles, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Cellar_EventScript_GeneratorRuns::
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_GeneratorRuns, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Cellar_EventScript_Grunt::
	trainerbattle_single TRAINER_ISLE_NIGHT_1, CoraliaIsle_Lighthouse_Cellar_Text_GruntIntro, CoraliaIsle_Lighthouse_Cellar_Text_GruntDefeat
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_GruntAfter, MSGBOX_AUTOCLOSE
	end

CoraliaIsle_Lighthouse_Cellar_EventScript_Basin::
	lockall
	playmoncry SPECIES_CHINCHOU, CRY_MODE_NORMAL
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_Basin, MSGBOX_DEFAULT
	waitmoncry
	releaseall
	end

CoraliaIsle_Lighthouse_Cellar_EventScript_Crate::
	msgbox CoraliaIsle_Lighthouse_Cellar_Text_Crate, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Cellar_Text_PumpAsk:
	tm_de 491
	.string "The PUMP. Its wheel is as big as a\n"
	.string "dinner plate.\p"
	.string "Turn it?$"

CoraliaIsle_Lighthouse_Cellar_Text_PumpStarts:
	tm_de 493
	.string "The PUMP gurgles, coughs… and draws\n"
	.string "in sea water.\p"
	.string "The lamp turns green!$"

CoraliaIsle_Lighthouse_Cellar_Text_PumpRuns:
	tm_de 492
	.string "The PUMP gurgles contentedly.$"

CoraliaIsle_Lighthouse_Cellar_Text_BoilerAsk:
	tm_de 479
	.string "The BOILER. The coal in it is still\n"
	.string "glowing.\p"
	.string "Light the fire?$"

CoraliaIsle_Lighthouse_Cellar_Text_BoilerStarts:
	tm_de 481
	.string "The fire flares up and the pressure\n"
	.string "rises.\p"
	.string "The lamp turns green!$"

CoraliaIsle_Lighthouse_Cellar_Text_BoilerRuns:
	tm_de 480
	.string "The BOILER hisses. It's nice and\n"
	.string "warm here.$"

CoraliaIsle_Lighthouse_Cellar_Text_TooHot:
	tm_de 494
	.string "Hisssss! Hot steam shoots out of\n"
	.string "the valve!\p"
	.string "Without cooling water, the BOILER\n"
	.string "switches itself off.$"

CoraliaIsle_Lighthouse_Cellar_Text_GeneratorAsk:
	tm_de 484
	.string "The GENERATOR. A big red lever is\n"
	.string "on the wall.\p"
	.string "Pull it?$"

CoraliaIsle_Lighthouse_Cellar_Text_NoSteam:
	tm_de 490
	.string "Clack. Nothing happens. The\n"
	.string "machines all come to a stop.\p"
	.string "Maybe there was a manual somewhere…$"

CoraliaIsle_Lighthouse_Cellar_Text_GeneratorStarts:
	tm_de 486
	.string "The GENERATOR shakes, rumbles and\n"
	.string "roars. All the lamps are green!\p"
	.string "The lighthouse has power again!$"

CoraliaIsle_Lighthouse_Cellar_Text_GateRattles:
	tm_de 483
	.string "Up in the hall, a gate rattles\n"
	.string "open.$"

CoraliaIsle_Lighthouse_Cellar_Text_GeneratorRuns:
	tm_de 485
	.string "The GENERATOR hums. Better not\n"
	.string "touch it now!$"

CoraliaIsle_Lighthouse_Cellar_Text_Basin:
	tm_de 478
	.string "Two little lights are glowing deep\n"
	.string "down in the water.\p"
	.string "CHINCHOU: Chinchooou!$"

CoraliaIsle_Lighthouse_Cellar_Text_Crate:
	tm_de 482
	.string "“LIGHT BULBS, 1000 WATTS. FRAGILE!”$"

CoraliaIsle_Lighthouse_Cellar_Text_GruntIntro:
	tm_de 489
	.string "Hey! Hands off the lever! We turned\n"
	.string "the power off so that nobody\l"
	.string "disturbs us.\p"
	.string "Who we are? TEAM ETERNITY! Remember\n"
	.string "the name while you're still awake!$"

CoraliaIsle_Lighthouse_Cellar_Text_GruntDefeat:
	tm_de 488
	.string "It's far too bright in here for me!$"

CoraliaIsle_Lighthouse_Cellar_Text_GruntAfter:
	tm_de 487
	.string "Do what you want. NYX is up there\n"
	.string "already. Against her, no lamp in\l"
	.string "the world is going to help you.$"
