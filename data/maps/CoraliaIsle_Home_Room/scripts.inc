@ VAR_CORALIA_STATE  0: asleep, 1: awake, 2: had breakfast with the parents, 3: on the way to LITTLEROOT, 4: has been there

CoraliaIsle_Home_Room_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_Home_Room_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CoraliaIsle_Home_Room_OnFrame
	.byte 0

CoraliaIsle_Home_Room_OnTransition:
	call_if_eq VAR_CORALIA_STATE, 0, CoraliaIsle_Home_Room_EventScript_NewMorning
	end

CoraliaIsle_Home_Room_EventScript_NewMorning::
	setrespawn HEAL_LOCATION_CORALIA_ISLE_HOME
	initclock 10, 0
	setflag FLAG_SET_WALL_CLOCK
	return

CoraliaIsle_Home_Room_OnFrame:
	map_script_2 VAR_CORALIA_STATE, 0, CoraliaIsle_Home_Room_EventScript_WakeUp
	map_script_2 VAR_CORALIA_NIGHT, 2, CoraliaIsle_Home_Room_EventScript_AfterTheNight
	.2byte 0

CoraliaIsle_Home_Room_EventScript_WakeUp::
	lockall
	delay 60
	playse SE_PIN
	applymovement LOCALID_PLAYER, CoraliaIsle_Home_Room_Movement_Startle
	waitmovement 0
	msgbox CoraliaIsle_Home_Room_Text_OnlyADream, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_LEDGE
	applymovement LOCALID_PLAYER, CoraliaIsle_Home_Room_Movement_JumpOutOfBed
	waitmovement 0
	msgbox CoraliaIsle_Home_Room_Text_SmellOfBreakfast, MSGBOX_DEFAULT
	closemessage
	setvar VAR_CORALIA_STATE, 1
	releaseall
	end

CoraliaIsle_Home_Room_Movement_Startle:
	emote_exclamation_mark
	delay_16
	delay_16
	delay_16
	face_left
	delay_16
	delay_8
	face_right
	delay_16
	delay_8
	face_down
	delay_16
	step_end

CoraliaIsle_Home_Room_Movement_JumpOutOfBed:
	jump_2_right
	delay_16
	face_down
	delay_16
	step_end


CoraliaIsle_Home_Room_EventScript_AfterTheNight::
	lockall
	delay 60
	msgbox CoraliaIsle_Home_Room_Text_NoDream, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_LEDGE
	applymovement LOCALID_PLAYER, CoraliaIsle_Home_Room_Movement_JumpOutOfBed
	waitmovement 0
	msgbox CoraliaIsle_Home_Room_Text_ToThePier, MSGBOX_DEFAULT
	closemessage
	setvar VAR_CORALIA_NIGHT, 3
	releaseall
	end

CoraliaIsle_Home_Room_EventScript_Bed::
	lockall
	msgbox CoraliaIsle_Home_Room_Text_RestABit, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Home_Room_EventScript_NoRest
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox CoraliaIsle_Home_Room_Text_WellRested, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Home_Room_EventScript_NoRest::
	releaseall
	end

CoraliaIsle_Home_Room_EventScript_Computer::
	lockall
	playse SE_PC_LOGIN
	msgbox CoraliaIsle_Home_Room_Text_MailFromProf, MSGBOX_DEFAULT
	playse SE_PC_OFF
	releaseall
	end

CoraliaIsle_Home_Room_EventScript_Window::
	msgbox CoraliaIsle_Home_Room_Text_Window, MSGBOX_SIGN
	end

CoraliaIsle_Home_Room_EventScript_TV::
	msgbox CoraliaIsle_Home_Room_Text_TV, MSGBOX_SIGN
	end

CoraliaIsle_Home_Room_EventScript_Shelf::
	msgbox CoraliaIsle_Home_Room_Text_Shelf, MSGBOX_SIGN
	end

CoraliaIsle_Home_Room_EventScript_Lamp::
	msgbox CoraliaIsle_Home_Room_Text_Lamp, MSGBOX_SIGN
	end

CoraliaIsle_Home_Room_EventScript_Pikachu::
	lockall
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	msgbox CoraliaIsle_Home_Room_Text_Pikachu, MSGBOX_DEFAULT
	waitmoncry
	releaseall
	end

CoraliaIsle_Home_Room_EventScript_Snorlax::
	msgbox CoraliaIsle_Home_Room_Text_Snorlax, MSGBOX_SIGN
	end

CoraliaIsle_Home_Room_EventScript_Swablu::
	msgbox CoraliaIsle_Home_Room_Text_Swablu, MSGBOX_SIGN
	end

CoraliaIsle_Home_Room_Text_NoDream:
	tm_de 221
	.string "… … …\p"
	.string "You slept without a dream. For the\n"
	.string "first time in ages.\p"
	.string "Was all that real? The fire, the\n"
	.string "purple cloaks, the king…\p"
	.string "There's a petal on your pillow.$"

CoraliaIsle_Home_Room_Text_ToThePier:
	tm_de 230
	.string "Today is the day! MOM and DAD must\n"
	.string "be at the pier on the SOUTHERN\l"
	.string "BEACH already!$"

CoraliaIsle_Home_Room_Text_OnlyADream:
	tm_de 222
	.string "…!\p"
	.string "… … …\p"
	.string "It was only a dream…\p"
	.string "But that dark shadow… and the warm\n"
	.string "light that saved you… They felt so\l"
	.string "real!$"

CoraliaIsle_Home_Room_Text_SmellOfBreakfast:
	tm_de 226
	.string "Mmmh! It smells of pancakes. MOM\n"
	.string "and DAD must be in the kitchen\l"
	.string "already.$"

CoraliaIsle_Home_Room_Text_RestABit:
	tm_de 224
	.string "It's your soft, warm bed.\p"
	.string "Do you want to rest a bit?$"

CoraliaIsle_Home_Room_Text_WellRested:
	tm_de 231
	.string "Only sweet dreams this time! You\n"
	.string "feel wonderful.$"

CoraliaIsle_Home_Room_Text_MailFromProf:
	tm_de 220
	.string "{PLAYER} booted up the computer.\p"
	.string "There's a mail from PROF. CEDAR!\p"
	.string "“Hello, {PLAYER}! I arrive on your\n"
	.string "isle tonight and will open my new\l"
	.string "LAB in the village.\p"
	.string "“See you tomorrow! I'm bringing\n"
	.string "somebody for you.”$"

CoraliaIsle_Home_Room_Text_Window:
	tm_de 232
	.string "The sea glitters in the morning\n"
	.string "sun. You can hear the WINGULL from\l"
	.string "here.$"

CoraliaIsle_Home_Room_Text_TV:
	tm_de 229
	.string "A cartoon is on! A MUNCHLAX is\n"
	.string "looking for its lunch box.\p"
	.string "…It's sitting on it!$"

CoraliaIsle_Home_Room_Text_Shelf:
	tm_de 225
	.string "“The Little PIPLUP”, “A Star for\n"
	.string "CLEFFA”, “First Steps for\l"
	.string "TRAINERS”…\p"
	.string "You've read them all at least three\n"
	.string "times.$"

CoraliaIsle_Home_Room_Text_Lamp:
	tm_de 219
	.string "The night-light is still on. It\n"
	.string "stayed on all night long.$"

CoraliaIsle_Home_Room_Text_Pikachu:
	tm_de 223
	.string "Your PIKACHU doll. It squeaks when\n"
	.string "you squeeze it!$"

CoraliaIsle_Home_Room_Text_Snorlax:
	tm_de 227
	.string "The big SNORLAX doll. Nothing is\n"
	.string "better to cuddle!$"

CoraliaIsle_Home_Room_Text_Swablu:
	tm_de 228
	.string "Your SWABLU doll is as fluffy as a\n"
	.string "cloud.$"
