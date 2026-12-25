CoraliaIsle_Home_ParentsRoom_MapScripts::
	.byte 0

CoraliaIsle_Home_ParentsRoom_EventScript_Bed::
	msgbox CoraliaIsle_Home_ParentsRoom_Text_Bed, MSGBOX_SIGN
	end

CoraliaIsle_Home_ParentsRoom_EventScript_Console::
	lockall
	msgbox CoraliaIsle_Home_ParentsRoom_Text_PlayConsole, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Home_ParentsRoom_EventScript_DontPlay
	playse SE_PC_ON
	random 4
	call_if_eq VAR_RESULT, 0, CoraliaIsle_Home_ParentsRoom_EventScript_Record
	call_if_ne VAR_RESULT, 0, CoraliaIsle_Home_ParentsRoom_EventScript_Close
	releaseall
	end

CoraliaIsle_Home_ParentsRoom_EventScript_Record::
	playfanfare MUS_LEVEL_UP
	msgbox CoraliaIsle_Home_ParentsRoom_Text_Record, MSGBOX_DEFAULT
	waitfanfare
	setvar VAR_RESULT, 0
	return

CoraliaIsle_Home_ParentsRoom_EventScript_Close::
	msgbox CoraliaIsle_Home_ParentsRoom_Text_Close, MSGBOX_DEFAULT
	return

CoraliaIsle_Home_ParentsRoom_EventScript_DontPlay::
	releaseall
	end

CoraliaIsle_Home_ParentsRoom_EventScript_Wardrobe::
	msgbox CoraliaIsle_Home_ParentsRoom_Text_Wardrobe, MSGBOX_SIGN
	end

CoraliaIsle_Home_ParentsRoom_EventScript_Vanity::
	msgbox CoraliaIsle_Home_ParentsRoom_Text_Vanity, MSGBOX_SIGN
	end

CoraliaIsle_Home_ParentsRoom_EventScript_Books::
	msgbox CoraliaIsle_Home_ParentsRoom_Text_Books, MSGBOX_SIGN
	end

CoraliaIsle_Home_ParentsRoom_EventScript_Marill::
	msgbox CoraliaIsle_Home_ParentsRoom_Text_Marill, MSGBOX_SIGN
	end

CoraliaIsle_Home_ParentsRoom_EventScript_Photo::
	msgbox CoraliaIsle_Home_ParentsRoom_Text_Photo, MSGBOX_SIGN
	end

CoraliaIsle_Home_ParentsRoom_Text_Bed:
	tm_de 389
	.string "MOM and DAD's big bed. The blanket\n"
	.string "has little hearts on it.$"

CoraliaIsle_Home_ParentsRoom_Text_PlayConsole:
	tm_de 394
	.string "DAD's game console! “VOLTORB JUMP”\n"
	.string "is in it.\p"
	.string "Do you want to play a round?$"

CoraliaIsle_Home_ParentsRoom_Text_Record:
	tm_de 395
	.string "Jump, jump, jump…\p"
	.string "NEW RECORD!\p"
	.string "DAD will be so jealous!$"

CoraliaIsle_Home_ParentsRoom_Text_Close:
	tm_de 391
	.string "Jump, jump… BOOM!\p"
	.string "So close! Only a few points short\n"
	.string "of DAD's record.$"

CoraliaIsle_Home_ParentsRoom_Text_Wardrobe:
	tm_de 397
	.string "Dozens of dresses, and four\n"
	.string "identical red jackets.$"

CoraliaIsle_Home_ParentsRoom_Text_Vanity:
	tm_de 396
	.string "MOM's dressing table. It smells of\n"
	.string "roses.$"

CoraliaIsle_Home_ParentsRoom_Text_Books:
	tm_de 390
	.string "“Being a GYM LEADER for Beginners”\p"
	.string "It looks well-thumbed.$"

CoraliaIsle_Home_ParentsRoom_Text_Marill:
	tm_de 392
	.string "A MARILL doll. DAD won it for MOM\n"
	.string "at the fair.$"

CoraliaIsle_Home_ParentsRoom_Text_Photo:
	tm_de 393
	.string "A photo is next to the lamp. It's\n"
	.string "you as a baby, with a SLAKOTH in\l"
	.string "your arms!$"
