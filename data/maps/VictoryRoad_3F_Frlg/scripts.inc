VictoryRoad_3F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, VictoryRoad_3F_OnLoad
	.byte 0

VictoryRoad_3F_OnLoad::
	call_if_ne VAR_MAP_SCENE_VICTORY_ROAD_3F, 100, VictoryRoad_3F_EventScript_SetRockBarrier
	end

VictoryRoad_3F_EventScript_SetRockBarrier::
	setmetatile 12, 12, METATILE_Cave_RockBarrier_Top, 1
	setmetatile 12, 13, METATILE_Cave_RockBarrier_Bottom, 1
	return

VictoryRoad_3F_EventScript_FloorSwitch::
	lockall
	goto_if_eq VAR_MAP_SCENE_VICTORY_ROAD_3F, 100, VictoryRoad_3F_EventScript_FloorSwitchAlreadyPressed
	setmetatile 12, 12, METATILE_Cave_Floor_Ledge_Top, 0
	setmetatile 12, 13, METATILE_Cave_Floor_Ledge_Bottom, 0
	playse SE_ICE_BREAK
	special DrawWholeMapView
	waitse
	copyobjectxytoperm LOCALID_VICTORY_ROAD_3F_BOULDER1
	copyobjectxytoperm LOCALID_VICTORY_ROAD_3F_BOULDER2
	setvar VAR_MAP_SCENE_VICTORY_ROAD_3F, 100
	releaseall
	end

VictoryRoad_3F_EventScript_FloorSwitchAlreadyPressed::
	releaseall
	end

VictoryRoad_3F_EventScript_George::
	trainerbattle_single TRAINER_COOLTRAINER_GEORGE, VictoryRoad_3F_Text_GeorgeIntro, VictoryRoad_3F_Text_GeorgeDefeat
	msgbox VictoryRoad_3F_Text_GeorgePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_3F_EventScript_Colby::
	trainerbattle_single TRAINER_COOLTRAINER_COLBY, VictoryRoad_3F_Text_ColbyIntro, VictoryRoad_3F_Text_ColbyDefeat
	msgbox VictoryRoad_3F_Text_ColbyPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_3F_EventScript_Caroline::
	trainerbattle_single TRAINER_COOLTRAINER_CAROLINE, VictoryRoad_3F_Text_CarolineIntro, VictoryRoad_3F_Text_CarolineDefeat
	msgbox VictoryRoad_3F_Text_CarolinePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_3F_EventScript_Alexa::
	trainerbattle_single TRAINER_COOLTRAINER_ALEXA, VictoryRoad_3F_Text_AlexaIntro, VictoryRoad_3F_Text_AlexaDefeat
	msgbox VictoryRoad_3F_Text_AlexaPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_3F_EventScript_Ray::
	trainerbattle_double TRAINER_COOL_COUPLE_RAY_TYRA, VictoryRoad_3F_Text_RayIntro, VictoryRoad_3F_Text_RayDefeat, VictoryRoad_3F_Text_RayNotEnoughMons
	msgbox VictoryRoad_3F_Text_RayPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_3F_EventScript_Tyra::
	trainerbattle_double TRAINER_COOL_COUPLE_RAY_TYRA, VictoryRoad_3F_Text_TyraIntro, VictoryRoad_3F_Text_TyraDefeat, VictoryRoad_3F_Text_TyraNotEnoughMons
	msgbox VictoryRoad_3F_Text_TyraPostBattle, MSGBOX_AUTOCLOSE
	end

Text_DoubleEdgeTeach::
	tm_de 5838
	.string "You should be proud of yourself,\n"
	.string "having battled your way through\l"
	.string "VICTORY ROAD so courageously.\p"
	.string "In recognition of your feat,\n"
	.string "I'll teach you DOUBLE-EDGE.\p"
	.string "Would you like me to teach that\n"
	.string "technique?$"

Text_DoubleEdgeDeclined::
	tm_de 5836
	.string "I'll teach you the technique\n"
	.string "anytime.$"

Text_DoubleEdgeWhichMon::
	tm_de 5839
	.string "Which POKéMON should I teach\n"
	.string "DOUBLE-EDGE?$"

Text_DoubleEdgeTaught::
	tm_de 5837
	.string "Keep that drive going for the\n"
	.string "POKéMON LEAGUE!\p"
	.string "Take a run at them and knock 'em\n"
	.string "out!$"

VictoryRoad_3F_Text_GeorgeIntro::
	tm_de 6038
	.string "I heard rumors of a child prodigy.$"

VictoryRoad_3F_Text_GeorgeDefeat::
	tm_de 6037
	.string "The rumors were true!$"

VictoryRoad_3F_Text_GeorgePostBattle::
	tm_de 6039
	.string "So, it was you who beat GIOVANNI\n"
	.string "of TEAM ROCKET?$"

VictoryRoad_3F_Text_AlexaIntro::
	tm_de 6029
	.string "TRAINERS live to seek stronger\n"
	.string "opponents.$"

VictoryRoad_3F_Text_AlexaDefeat::
	tm_de 6028
	.string "Oh!\n"
	.string "So strong!$"

VictoryRoad_3F_Text_AlexaPostBattle::
	tm_de 6030
	.string "By fighting tough battles, you get\n"
	.string "stronger.$"

VictoryRoad_3F_Text_CarolineIntro::
	tm_de 6032
	.string "I'll show you just how good you\n"
	.string "are. Not!$"

VictoryRoad_3F_Text_CarolineDefeat::
	tm_de 6031
	.string "I'm furious!$"

VictoryRoad_3F_Text_CarolinePostBattle::
	tm_de 6033
	.string "You showed me just how good\n"
	.string "I was…$"

VictoryRoad_3F_Text_ColbyIntro::
	tm_de 6035
	.string "Only the chosen can pass here!$"

VictoryRoad_3F_Text_ColbyDefeat::
	tm_de 6034
	.string "I don't believe it!$"

VictoryRoad_3F_Text_ColbyPostBattle::
	tm_de 6036
	.string "All TRAINERS here are headed to\n"
	.string "the POKéMON LEAGUE.\p"
	.string "Don't let down your guard.$"

VictoryRoad_3F_Text_RayIntro::
	tm_de 6041
	.string "{TM_NAME}RAY: Together, the two of us are\n"
	.string "destined for greatness!$"

VictoryRoad_3F_Text_RayDefeat::
	tm_de 6040
	.string "{TM_NAME}RAY: Ludicrous!\n"
	.string "This can't be!$"

VictoryRoad_3F_Text_RayPostBattle::
	tm_de 6043
	.string "{TM_NAME}RAY: You've beaten us.\n"
	.string "Greatness remains elusive…$"

VictoryRoad_3F_Text_RayNotEnoughMons::
	tm_de 6042
	.string "{TM_NAME}RAY: Together, the two of us are\n"
	.string "striving for the pinnacle.\p"
	.string "We need you to bring two POKéMON\n"
	.string "into battle with us.$"

VictoryRoad_3F_Text_TyraIntro::
	tm_de 6045
	.string "{TM_NAME}TYRA: We're trying to become\n"
	.string "champions together.$"

VictoryRoad_3F_Text_TyraDefeat::
	tm_de 6044
	.string "{TM_NAME}TYRA: Oh, but…$"

VictoryRoad_3F_Text_TyraPostBattle::
	tm_de 6047
	.string "{TM_NAME}TYRA: You've taught me that power\n"
	.string "can be infinite in shape and form.$"

VictoryRoad_3F_Text_TyraNotEnoughMons::
	tm_de 6046
	.string "{TM_NAME}TYRA: You can't battle with us if\n"
	.string "you have only one POKéMON.$"

