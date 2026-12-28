CoraliaIsle_Home_Kitchen_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_Home_Kitchen_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CoraliaIsle_Home_Kitchen_OnFrame
	.byte 0

CoraliaIsle_Home_Kitchen_OnTransition:
	call_if_eq VAR_CORALIA_STATE, 1, CoraliaIsle_Home_Kitchen_EventScript_TenOClock
	end

@ It is always 10 o'clock when MOM and DAD say good morning
CoraliaIsle_Home_Kitchen_EventScript_TenOClock::
	initclock 10, 0
	return

CoraliaIsle_Home_Kitchen_OnFrame:
	map_script_2 VAR_CORALIA_STATE, 1, CoraliaIsle_Home_Kitchen_EventScript_GoodMorning
	.2byte 0

CoraliaIsle_Home_Kitchen_EventScript_GoodMorning::
	lockall
	playse SE_PIN
	applymovement LOCALID_CORALIA_MOM, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CORALIA_MOM, Common_Movement_Delay48
	waitmovement 0
	msgbox CoraliaIsle_Home_Kitchen_Text_GoodMorning, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Home_Kitchen_Movement_PlayerToTable
	waitmovement 0
	applymovement LOCALID_CORALIA_DAD, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox CoraliaIsle_Home_Kitchen_Text_DadAsksAboutDream, MSGBOX_DEFAULT
	msgbox CoraliaIsle_Home_Kitchen_Text_MomBigDay, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_MOM, CoraliaIsle_Home_Kitchen_Movement_MomToPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox CoraliaIsle_Home_Kitchen_Text_TakeTheseShoes, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message CoraliaIsle_Home_Kitchen_Text_PutOnShoes
	waitfanfare
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	msgbox CoraliaIsle_Home_Kitchen_Text_ExplainShoes, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_MOM, CoraliaIsle_Home_Kitchen_Movement_MomBackToSeat
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	applymovement LOCALID_CORALIA_DAD, CoraliaIsle_Home_Kitchen_Movement_DadWhisper
	waitmovement 0
	msgbox CoraliaIsle_Home_Kitchen_Text_DadWhispersCode, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_MOM, Common_Movement_QuestionMark
	waitmovement 0
	msgbox CoraliaIsle_Home_Kitchen_Text_WhatAreYouWhispering, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_DAD, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox CoraliaIsle_Home_Kitchen_Text_NothingAtAll, MSGBOX_DEFAULT
	msgbox CoraliaIsle_Home_Kitchen_Text_LinneaIsWaiting, MSGBOX_DEFAULT
	setvar VAR_CORALIA_STATE, 2
	releaseall
	end

CoraliaIsle_Home_Kitchen_Movement_PlayerToTable:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

CoraliaIsle_Home_Kitchen_Movement_MomToPlayer:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

CoraliaIsle_Home_Kitchen_Movement_MomBackToSeat:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_in_place_faster_right
	step_end

CoraliaIsle_Home_Kitchen_Movement_DadWhisper:
	walk_in_place_faster_left
	delay_16
	delay_16
	walk_in_place_faster_right
	delay_16
	step_end

CoraliaIsle_Home_Kitchen_EventScript_Mom::
	lock
	faceplayer
	call_if_lt VAR_CORALIA_LAB, 3, CoraliaIsle_Home_Kitchen_EventScript_MomWaits
	call_if_eq VAR_CORALIA_LAB, 3, CoraliaIsle_Home_Kitchen_EventScript_MomMeetsPokemon
	call_if_ge VAR_CORALIA_LAB, 4, CoraliaIsle_Home_Kitchen_EventScript_MomRoomOpen
	call_if_ge VAR_CORALIA_DREAM, 5, CoraliaIsle_Home_Kitchen_EventScript_MomDream
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	applymovement LOCALID_CORALIA_MOM, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

CoraliaIsle_Home_Kitchen_EventScript_MomWaits::
	msgbox CoraliaIsle_Home_Kitchen_Text_MomTakeCare, MSGBOX_DEFAULT
	return

CoraliaIsle_Home_Kitchen_EventScript_MomMeetsPokemon::
	msgbox CoraliaIsle_Home_Kitchen_Text_MomMeetsPokemon, MSGBOX_DEFAULT
	return

CoraliaIsle_Home_Kitchen_EventScript_MomRoomOpen::
	msgbox CoraliaIsle_Home_Kitchen_Text_MomRoomOpen, MSGBOX_DEFAULT
	return

CoraliaIsle_Home_Kitchen_EventScript_MomDream::
	goto_if_ge VAR_CORALIA_TOWER, 1, Common_EventScript_NopReturn
	msgbox CoraliaIsle_Home_Kitchen_Text_MomDream, MSGBOX_DEFAULT
	return

CoraliaIsle_Home_Kitchen_EventScript_DadCode::
	msgbox CoraliaIsle_Home_Kitchen_Text_DadRemindsCode, MSGBOX_DEFAULT
	return

CoraliaIsle_Home_Kitchen_EventScript_DadBattles::
	msgbox CoraliaIsle_Home_Kitchen_Text_DadBattles, MSGBOX_DEFAULT
	return

CoraliaIsle_Home_Kitchen_EventScript_Dad::
	lock
	faceplayer
	call_if_lt VAR_CORALIA_LAB, 3, CoraliaIsle_Home_Kitchen_EventScript_DadCode
	call_if_ge VAR_CORALIA_LAB, 3, CoraliaIsle_Home_Kitchen_EventScript_DadBattles
	closemessage
	applymovement LOCALID_CORALIA_DAD, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

CoraliaIsle_Home_Kitchen_EventScript_Table::
	lockall
	goto_if_ge VAR_CORALIA_STATE, 3, CoraliaIsle_Home_Kitchen_EventScript_Note
	msgbox CoraliaIsle_Home_Kitchen_Text_Breakfast, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Home_Kitchen_EventScript_Note::
	msgbox CoraliaIsle_Home_Kitchen_Text_Note, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Home_Kitchen_EventScript_Fridge::
	msgbox CoraliaIsle_Home_Kitchen_Text_Fridge, MSGBOX_SIGN
	end

CoraliaIsle_Home_Kitchen_EventScript_Stove::
	msgbox CoraliaIsle_Home_Kitchen_Text_Stove, MSGBOX_SIGN
	end

CoraliaIsle_Home_Kitchen_EventScript_Kitchen::
	msgbox CoraliaIsle_Home_Kitchen_Text_Kitchen, MSGBOX_SIGN
	end

CoraliaIsle_Home_Kitchen_EventScript_Clock::
	lockall
	gettime
	buffernumberstring STR_VAR_1, VAR_0x8000
	msgbox CoraliaIsle_Home_Kitchen_Text_Clock, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Home_Kitchen_EventScript_Books::
	msgbox CoraliaIsle_Home_Kitchen_Text_Books, MSGBOX_SIGN
	end

CoraliaIsle_Home_Kitchen_EventScript_TV::
	msgbox CoraliaIsle_Home_Kitchen_Text_TV, MSGBOX_SIGN
	end

CoraliaIsle_Home_Kitchen_EventScript_Newspaper::
	msgbox CoraliaIsle_Home_Kitchen_Text_Newspaper, MSGBOX_SIGN
	end

CoraliaIsle_Home_Kitchen_Text_GoodMorning:
	tm_de 180
	.string "{TM_NAME}MOM: Good morning, {PLAYER}! It's\n"
	.string "ten o'clock already, sleepyhead!\p"
	.string "Come and sit with us. There are\n"
	.string "pancakes!$"

CoraliaIsle_Home_Kitchen_Text_DadAsksAboutDream:
	tm_de 174
	.string "{TM_NAME}DAD: Good morning! You tossed and\n"
	.string "turned a lot last night.\p"
	.string "A giant shadow in your dream? And a\n"
	.string "king with flowers who brought you\l"
	.string "back?\p"
	.string "Hm… On our isle, they tell stories\n"
	.string "about CALYREX. Wherever he passes,\l"
	.string "everything starts to bloom.\p"
	.string "Looks like somebody has taken good\n"
	.string "care of you!$"

CoraliaIsle_Home_Kitchen_Text_MomBigDay:
	tm_de 183
	.string "{TM_NAME}MOM: And that on your big day!\n"
	.string "PROF. CEDAR arrived last night and\l"
	.string "has opened his new LAB in the\l"
	.string "village.\p"
	.string "Today you're getting your first\n"
	.string "POKéMON! I'm so excited!\p"
	.string "But wait, I have something for you!$"

CoraliaIsle_Home_Kitchen_Text_TakeTheseShoes:
	tm_de 194
	.string "{TM_NAME}MOM: Here, honey! These RUNNING\n"
	.string "SHOES are for you.$"

CoraliaIsle_Home_Kitchen_Text_PutOnShoes:
	tm_de 191
	.string "{PLAYER} put on the RUNNING SHOES!$"

CoraliaIsle_Home_Kitchen_Text_ExplainShoes:
	tm_de 178
	.string "{TM_NAME}MOM: They fit perfectly! Hold down\n"
	.string "the B Button to run.\p"
	.string "But don't run in the house… Oh\n"
	.string "well, today you may!$"

CoraliaIsle_Home_Kitchen_Text_DadWhispersCode:
	tm_de 177
	.string "{TM_NAME}DAD: Psst! {PLAYER}, come a bit\n"
	.string "closer…\p"
	.string "…I know a secret code!\p"
	.string "Open the MENU, choose SECRET CODES\n"
	.string "and enter this word:\p"
	.string "“BEGINNING”\p"
	.string "It gives you a little something for\n"
	.string "your journey. But that stays\l"
	.string "between us!$"

CoraliaIsle_Home_Kitchen_Text_WhatAreYouWhispering:
	tm_de 195
	.string "{TM_NAME}MOM: What are you two whispering\n"
	.string "about?$"

CoraliaIsle_Home_Kitchen_Text_NothingAtAll:
	tm_de 190
	.string "{TM_NAME}DAD: Oh, nothing! Nothing at all!\n"
	.string "These pancakes are really\l"
	.string "delicious!$"

CoraliaIsle_Home_Kitchen_Text_LinneaIsWaiting:
	tm_de 182
	.string "{TM_NAME}MOM: …I see.\p"
	.string "Off you go, then! LINNEA is already\n"
	.string "waiting outside. The two of you\l"
	.string "wanted to go to the LAB together!\p"
	.string "And come back to us afterwards. We\n"
	.string "want to meet your POKéMON!$"

CoraliaIsle_Home_Kitchen_Text_MomTakeCare:
	tm_de 187
	.string "{TM_NAME}MOM: Take good care of yourself,\n"
	.string "{PLAYER}. And rest whenever you're\l"
	.string "tired!$"

CoraliaIsle_Home_Kitchen_Text_MomMeetsPokemon:
	tm_de 185
	.string "{TM_NAME}MOM: So this is your POKéMON! Oh,\n"
	.string "isn't it cute! It fits you\l"
	.string "perfectly.\p"
	.string "Come on, rest for a bit, both of\n"
	.string "you!$"

CoraliaIsle_Home_Kitchen_Text_MomDream:
	tm_de 184
	.string "{TM_NAME}MOM: And the whole of MOSSGROVE\n"
	.string "fell asleep? Oh dear…\p"
	.string "You know, I haven't been sleeping\n"
	.string "well, either. Always at three\l"
	.string "o'clock. DAD says it's the potato\l"
	.string "salad.$"

CoraliaIsle_Home_Kitchen_Text_MomRoomOpen:
	tm_de 186
	.string "{TM_NAME}MOM: You beat both of them? In\n"
	.string "MOSSGROVE? I'm so proud of you!\p"
	.string "By the way, our room is open now.\n"
	.string "DAD's game console is in there, but\l"
	.string "don't tell him that I told you!$"

CoraliaIsle_Home_Kitchen_Text_DadBattles:
	tm_de 175
	.string "{TM_NAME}DAD: Two battles on your very first\n"
	.string "day? That's my child!\p"
	.string "Remember: a good TRAINER knows the\n"
	.string "strengths of their POKéMON. A great\l"
	.string "one knows its favourite food.$"

CoraliaIsle_Home_Kitchen_Text_DadRemindsCode:
	tm_de 176
	.string "{TM_NAME}DAD: Have you forgotten it? Psst…\p"
	.string "MENU, then SECRET CODES, then\n"
	.string "“BEGINNING”.\p"
	.string "Not a word to MOM!$"

CoraliaIsle_Home_Kitchen_Text_Breakfast:
	tm_de 172
	.string "Pancakes, fried eggs and hot cocoa.\n"
	.string "The best breakfast on the isle!$"

CoraliaIsle_Home_Kitchen_Text_Note:
	tm_de 189
	.string "There's a note on the table.\p"
	.string "“Dear {PLAYER}, this house will\n"
	.string "always be your home. Come and rest\l"
	.string "here whenever you like.\p"
	.string "“Our room is open. You may use the\n"
	.string "game console, but don't break my\l"
	.string "record!\p"
	.string "MOM and DAD”$"

CoraliaIsle_Home_Kitchen_Text_Fridge:
	tm_de 179
	.string "MOOMOO MILK, berries and a big\n"
	.string "pudding.\p"
	.string "A note says: “DAD's! Hands off!”$"

CoraliaIsle_Home_Kitchen_Text_Stove:
	tm_de 192
	.string "The pan is still warm.$"

CoraliaIsle_Home_Kitchen_Text_Kitchen:
	tm_de 181
	.string "Everything is clean and shiny. It\n"
	.string "smells of fresh pancakes.$"

CoraliaIsle_Home_Kitchen_Text_Clock:
	tm_de 173
	.string "The kitchen clock ticks calmly.\p"
	.string "It's past {STR_VAR_1} o'clock.$"

CoraliaIsle_Home_Kitchen_Text_Books:
	tm_de 171
	.string "Cookbooks for MOM and books about\n"
	.string "battles for DAD.$"

CoraliaIsle_Home_Kitchen_Text_TV:
	tm_de 193
	.string "The weather for today: sunshine, a\n"
	.string "light breeze and soft waves.$"

CoraliaIsle_Home_Kitchen_Text_Newspaper:
	tm_de 188
	.string "The ISLE NEWS: “Strange dreams on\n"
	.string "CORALIA ISLE! Was a dark shadow\l"
	.string "seen at the lighthouse?”$"
