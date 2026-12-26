CoraliaIsle_Lighthouse_Engine_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CoraliaIsle_Lighthouse_Engine_OnLoad
	.byte 0

CoraliaIsle_Lighthouse_Engine_OnLoad:
	call_if_ge VAR_CORALIA_TOWER, 5, CoraliaIsle_Lighthouse_Engine_EventScript_AllRuns
	call_if_lt VAR_CORALIA_TOWER, 5, CoraliaIsle_Lighthouse_Engine_EventScript_CloseGate
	end

CoraliaIsle_Lighthouse_Engine_EventScript_AllRuns::
	setmetatile 12, 8, 0x201, TRUE
	setmetatile 4, 8, 0x203, TRUE
	setmetatile 10, 2, 0x205, TRUE
	return

CoraliaIsle_Lighthouse_Engine_EventScript_CloseGate::
	setmetatile 4, 2, 0x206, TRUE
	setmetatile 4, 3, 0x208, TRUE
	return

CoraliaIsle_Lighthouse_Engine_EventScript_AllStands::
	setmetatile 12, 8, 0x200, TRUE
	setmetatile 4, 8, 0x202, TRUE
	setmetatile 10, 2, 0x204, TRUE
	clearflag FLAG_TEMP_PUMP
	clearflag FLAG_TEMP_BOILER
	special DrawWholeMapView
	return

CoraliaIsle_Lighthouse_Engine_EventScript_Leave::
	releaseall
	end

CoraliaIsle_Lighthouse_Engine_EventScript_Pump::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 5, CoraliaIsle_Lighthouse_Engine_EventScript_PumpRuns
	goto_if_set FLAG_TEMP_PUMP, CoraliaIsle_Lighthouse_Engine_EventScript_PumpRuns
	msgbox CoraliaIsle_Lighthouse_Engine_Text_PumpAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lighthouse_Engine_EventScript_Leave
	closemessage
	playse SE_SWITCH
	delay 20
	setflag FLAG_TEMP_PUMP
	setmetatile 12, 8, 0x201, TRUE
	special DrawWholeMapView
	playse SE_PUDDLE
	msgbox CoraliaIsle_Lighthouse_Engine_Text_PumpStarts, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Engine_EventScript_PumpRuns::
	msgbox CoraliaIsle_Lighthouse_Engine_Text_PumpRuns, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Engine_EventScript_Boiler::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 5, CoraliaIsle_Lighthouse_Engine_EventScript_BoilerRuns
	goto_if_set FLAG_TEMP_BOILER, CoraliaIsle_Lighthouse_Engine_EventScript_BoilerRuns
	msgbox CoraliaIsle_Lighthouse_Engine_Text_BoilerAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lighthouse_Engine_EventScript_Leave
	closemessage
	playse SE_SWITCH
	delay 20
	goto_if_unset FLAG_TEMP_PUMP, CoraliaIsle_Lighthouse_Engine_EventScript_TooHot
	setflag FLAG_TEMP_BOILER
	setmetatile 4, 8, 0x203, TRUE
	special DrawWholeMapView
	playse SE_M_FLAME_WHEEL
	msgbox CoraliaIsle_Lighthouse_Engine_Text_BoilerStarts, MSGBOX_DEFAULT
	releaseall
	end

@ the wrong order: everything stops
CoraliaIsle_Lighthouse_Engine_EventScript_TooHot::
	playse SE_M_HAZE
	call CoraliaIsle_Lighthouse_Engine_EventScript_AllStands
	msgbox CoraliaIsle_Lighthouse_Engine_Text_TooHot, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Engine_EventScript_NoSteam::
	playse SE_FAILURE
	call CoraliaIsle_Lighthouse_Engine_EventScript_AllStands
	msgbox CoraliaIsle_Lighthouse_Engine_Text_NoSteam, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Engine_EventScript_BoilerRuns::
	msgbox CoraliaIsle_Lighthouse_Engine_Text_BoilerRuns, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Engine_EventScript_Generator::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 5, CoraliaIsle_Lighthouse_Engine_EventScript_GeneratorRuns
	goto_if_set FLAG_TEMP_GENERATOR, CoraliaIsle_Lighthouse_Engine_EventScript_GeneratorRuns
	msgbox CoraliaIsle_Lighthouse_Engine_Text_GeneratorAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lighthouse_Engine_EventScript_Leave
	closemessage
	playse SE_SWITCH
	delay 20
	goto_if_unset FLAG_TEMP_BOILER, CoraliaIsle_Lighthouse_Engine_EventScript_NoSteam
	setmetatile 10, 2, 0x205, TRUE
	special DrawWholeMapView
	playse SE_TRUCK_MOVE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	playse SE_M_THUNDERBOLT
	msgbox CoraliaIsle_Lighthouse_Engine_Text_GeneratorStarts, MSGBOX_DEFAULT
	closemessage
	playse SE_UNLOCK
	delay 40
	setmetatile 4, 2, 0x207, FALSE
	setmetatile 4, 3, 0x209, FALSE
	special DrawWholeMapView
	setvar VAR_CORALIA_TOWER, 5
	msgbox CoraliaIsle_Lighthouse_Engine_Text_GateRattles, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Engine_EventScript_GeneratorRuns::
	msgbox CoraliaIsle_Lighthouse_Engine_Text_GeneratorRuns, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Engine_EventScript_Grunt::
	trainerbattle_single TRAINER_ISLE_LICHT_1, CoraliaIsle_Lighthouse_Engine_Text_GruntIntro, CoraliaIsle_Lighthouse_Engine_Text_GruntDefeat
	msgbox CoraliaIsle_Lighthouse_Engine_Text_GruntAfter, MSGBOX_AUTOCLOSE
	end

CoraliaIsle_Lighthouse_Engine_EventScript_Gate::
	lockall
	goto_if_ge VAR_CORALIA_TOWER, 5, CoraliaIsle_Lighthouse_Engine_EventScript_GateOpen
	playse SE_PIN
	msgbox CoraliaIsle_Lighthouse_Engine_Text_GateClosed, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Engine_EventScript_GateOpen::
	msgbox CoraliaIsle_Lighthouse_Engine_Text_GateOpen, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Engine_EventScript_Manual::
	msgbox CoraliaIsle_Lighthouse_Engine_Text_Manual, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Engine_EventScript_Crate::
	msgbox CoraliaIsle_Lighthouse_Engine_Text_Crate, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Engine_Text_PumpAsk:
	tm_de 527
	.string "The PUMP. Its wheel is as big as a\n"
	.string "dinner plate.\p"
	.string "Turn it?$"

CoraliaIsle_Lighthouse_Engine_Text_PumpStarts:
	tm_de 529
	.string "The PUMP gurgles, coughs… and draws\n"
	.string "in sea water.\p"
	.string "The lamp turns green!$"

CoraliaIsle_Lighthouse_Engine_Text_PumpRuns:
	tm_de 528
	.string "The PUMP gurgles contentedly.$"

CoraliaIsle_Lighthouse_Engine_Text_BoilerAsk:
	tm_de 512
	.string "The BOILER. The coal in it is still\n"
	.string "glowing.\p"
	.string "Light the fire?$"

CoraliaIsle_Lighthouse_Engine_Text_BoilerStarts:
	tm_de 514
	.string "The fire flares up and the pressure\n"
	.string "rises.\p"
	.string "The lamp turns green!$"

CoraliaIsle_Lighthouse_Engine_Text_BoilerRuns:
	tm_de 513
	.string "The BOILER hisses. It's nice and\n"
	.string "warm here.$"

CoraliaIsle_Lighthouse_Engine_Text_TooHot:
	tm_de 530
	.string "Hisssss! Hot steam shoots out of\n"
	.string "the valve!\p"
	.string "Without cooling water, the BOILER\n"
	.string "switches itself off.$"

CoraliaIsle_Lighthouse_Engine_Text_GeneratorAsk:
	tm_de 519
	.string "The GENERATOR. A big red lever is\n"
	.string "on the wall.\p"
	.string "Pull it?$"

CoraliaIsle_Lighthouse_Engine_Text_NoSteam:
	tm_de 526
	.string "Clack. Nothing happens. The\n"
	.string "machines all come to a stop.\p"
	.string "The note on the wall might help…$"

CoraliaIsle_Lighthouse_Engine_Text_GeneratorStarts:
	tm_de 521
	.string "The GENERATOR shakes, rumbles and\n"
	.string "roars. All the lamps are green!\p"
	.string "The stairs have power again!$"

CoraliaIsle_Lighthouse_Engine_Text_GateRattles:
	tm_de 518
	.string "The gate in front of the stairs\n"
	.string "rattles open.$"

CoraliaIsle_Lighthouse_Engine_Text_GeneratorRuns:
	tm_de 520
	.string "The GENERATOR hums. Better not\n"
	.string "touch it now!$"

CoraliaIsle_Lighthouse_Engine_Text_GateClosed:
	tm_de 516
	.string "A heavy gate. Its electric lock is\n"
	.string "dead.\p"
	.string "There's no power.$"

CoraliaIsle_Lighthouse_Engine_Text_GateOpen:
	tm_de 517
	.string "The way up is open!$"

CoraliaIsle_Lighthouse_Engine_Text_Manual:
	tm_de 525
	.string "OLE's note is covered in soot. You\n"
	.string "can only read this much:\p"
	.string "“Without steam, the GENERATOR\n"
	.string "sleeps.”\p"
	.string "“Without water, the BOILER boils\n"
	.string "over.”\p"
	.string "“Whoever pulls the lever too early\n"
	.string "starts from the beginning!”$"

CoraliaIsle_Lighthouse_Engine_Text_Crate:
	tm_de 515
	.string "“LIGHT BULBS, 1000 WATTS. FRAGILE!”$"

CoraliaIsle_Lighthouse_Engine_Text_GruntIntro:
	tm_de 524
	.string "Oh, a visitor! How nice! I'm sorry,\n"
	.string "but the stairs are switched off.\l"
	.string "For your own safety, of course.\p"
	.string "Who we are? TEAM LICHT! We bring\n"
	.string "the light. And you're standing in\l"
	.string "it!$"

CoraliaIsle_Lighthouse_Engine_Text_GruntDefeat:
	tm_de 523
	.string "My little light has gone out…$"

CoraliaIsle_Lighthouse_Engine_Text_GruntAfter:
	tm_de 522
	.string "Three machines, and only one order\n"
	.string "is right. We needed the whole\l"
	.string "morning for that.\p"
	.string "To switch them OFF, I mean.$"
