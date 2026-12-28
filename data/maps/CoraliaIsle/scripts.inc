CoraliaIsle_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CoraliaIsle_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CoraliaIsle_OnFrame
	.byte 0

CoraliaIsle_OnTransition:
	setflag FLAG_VISITED_CORALIA_ISLE
	call CoraliaIsle_EventScript_CheckRoutes
	call CoraliaIsle_Lab_EventScript_SetRivals
	setflag FLAG_TEMP_HIDE_SKITTY
	call_if_lt VAR_CORALIA_LAB, 3, CoraliaIsle_EventScript_SkittyIsHere
	call_if_set FLAG_SKITTY_FOUND, CoraliaIsle_EventScript_SkittyIsHere
	call_if_eq VAR_CORALIA_LAB, 0, CoraliaIsle_EventScript_GirlStands
	end

@ out of the way of LINNEA and the player
CoraliaIsle_EventScript_GirlStands::
	setobjectmovementtype LOCALID_CORALIA_GIRL, MOVEMENT_TYPE_LOOK_AROUND
	return

CoraliaIsle_OnFrame:
	map_script_2 VAR_CORALIA_LAB, 0, CoraliaIsle_EventScript_LinneaCalls
	.2byte 0

CoraliaIsle_EventScript_LinneaCalls::
	call CoraliaIsle_Lab_EventScript_CheckOldGame
	goto_if_ne VAR_CORALIA_LAB, 0, CoraliaIsle_EventScript_NoScene
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 11, CoraliaIsle_EventScript_NotAtTheDoor
	goto_if_ne VAR_0x8005, 9, CoraliaIsle_EventScript_NotAtTheDoor
	lockall
	clearflag FLAG_TEMP_HIDE_LINNEA
	addobject LOCALID_CORALIA_LINNEA
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_TM_ENC_LINNEA, FALSE
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M0
	waitmovement 0
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_M1
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaGreets, MSGBOX_DEFAULT
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaDream, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M2
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_M3
	waitmovement 0
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M4
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_M5
	waitmovement 0
	delay 20
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaShadow, MSGBOX_DEFAULT
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M6
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_M7
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaWish, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M8
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_M9
	waitmovement 0
	delay 30
	playse SE_PUDDLE
	delay 50
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M10
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaSecret, MSGBOX_DEFAULT
	call_if_unset FLAG_RECEIVED_FRIENDSHIP_BAND, CoraliaIsle_EventScript_LinneaBand
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaToLab, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M11
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_M12
	waitmovement 0
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M13
	waitmovement 0
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaHere, MSGBOX_DEFAULT
	closemessage
	opendoor 25, 30
	waitdooranim
	applymovement LOCALID_CORALIA_LINNEA, CoraliaIsle_Movement_M14
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_M15
	waitmovement 0
	hideplayer
	closedoor 25, 30
	waitdooranim
	setvar VAR_CORALIA_LAB, 1
	warpsilent MAP_CORALIA_ISLE_LAB, 6, 10
	waitstate
	releaseall
	end

@ a game that was saved somewhere else in the village
CoraliaIsle_EventScript_NotAtTheDoor::
	setvar VAR_CORALIA_LAB, 1
CoraliaIsle_EventScript_NoScene::
	end

CoraliaIsle_Movement_M0:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	step_end

CoraliaIsle_Movement_M1:
	walk_in_place_faster_down
	step_end

CoraliaIsle_Movement_M2:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	step_end

CoraliaIsle_Movement_M3:
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	step_end

CoraliaIsle_Movement_M4:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Movement_M5:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Movement_M6:
	walk_in_place_faster_up
	step_end

CoraliaIsle_Movement_M7:
	walk_in_place_faster_down
	step_end

CoraliaIsle_Movement_M8:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Movement_M9:
	walk_in_place_faster_right
	step_end

CoraliaIsle_Movement_M10:
	emote_heart
	delay_16
	delay_16
	step_end

CoraliaIsle_Movement_M11:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

CoraliaIsle_Movement_M12:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

CoraliaIsle_Movement_M13:
	delay_16
	walk_in_place_faster_left
	step_end

CoraliaIsle_Movement_M14:
	walk_up
	set_invisible
	step_end

CoraliaIsle_Movement_M15:
	walk_right
	walk_up
	step_end

@ VAR_CORALIA_ROUTES  0: saved on the old isle (see Tourmaline_LeaveOldIsland), 1: no POKéMON yet, 2: both routes are open
CoraliaIsle_EventScript_CheckRoutes::
	setvar VAR_CORALIA_ROUTES, 1
	call_if_set FLAG_SYS_POKEMON_GET, CoraliaIsle_EventScript_OpenRoutes
	return

CoraliaIsle_EventScript_OpenRoutes::
	setvar VAR_CORALIA_ROUTES, 2
	return

CoraliaIsle_EventScript_NotNorth::
	lockall
	msgbox CoraliaIsle_Text_NoPokemonYet, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_Down
	waitmovement 0
	releaseall
	end

CoraliaIsle_EventScript_NotEast::
	lockall
	msgbox CoraliaIsle_Text_NoPokemonYet, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CoraliaIsle_Movement_Left
	waitmovement 0
	releaseall
	end

CoraliaIsle_Movement_Down:
	walk_down
	step_end

CoraliaIsle_Movement_Left:
	walk_left
	step_end

@ LINNEA has braided it; also called later on for games that were past the fountain already
CoraliaIsle_EventScript_LinneaBand::
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaBand, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_FRIENDSHIP_BAND
	setflag FLAG_RECEIVED_FRIENDSHIP_BAND
	setspeaker SP_NAME_LINNEA
	msgbox CoraliaIsle_Text_LinneaBandHow, MSGBOX_DEFAULT
	return

CoraliaIsle_EventScript_SkittyIsHere::
	clearflag FLAG_TEMP_HIDE_SKITTY
	return

CoraliaIsle_EventScript_Girl::
	lock
	faceplayer
	goto_if_lt VAR_CORALIA_LAB, 3, CoraliaIsle_EventScript_GirlPlays
	goto_if_unset FLAG_SKITTY_FOUND, CoraliaIsle_EventScript_GirlCries
	goto_if_set FLAG_RECEIVED_SKITTY_GIFT, CoraliaIsle_EventScript_GirlHappy
	msgbox CoraliaIsle_Text_GirlThanks, MSGBOX_DEFAULT
	giveitem ITEM_SILK_SCARF
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SKITTY_GIFT
CoraliaIsle_EventScript_GirlHappy::
	msgbox CoraliaIsle_Text_GirlHappy, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_EventScript_GirlPlays::
	msgbox CoraliaIsle_Text_Girl, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_EventScript_GirlCries::
	msgbox CoraliaIsle_Text_GirlCries, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_EventScript_Woman::
	lock
	faceplayer
	goto_if_ge VAR_CORALIA_NIGHT, 3, CoraliaIsle_EventScript_WomanFarewell
	goto_if_ge VAR_CORALIA_TOWER, 9, CoraliaIsle_EventScript_WomanDark
	goto_if_set FLAG_BADGE01_GET, CoraliaIsle_EventScript_WomanBright
	msgbox CoraliaIsle_Text_Woman, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_EventScript_WomanFarewell::
	msgbox CoraliaIsle_Text_WomanFarewell, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_EventScript_WomanDark::
	msgbox CoraliaIsle_Text_WomanDark, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_EventScript_WomanBright::
	msgbox CoraliaIsle_Text_WomanBright, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_EventScript_Gardener::
	lock
	faceplayer
	goto_if_ge VAR_CORALIA_NIGHT, 3, CoraliaIsle_EventScript_GardenerFarewell
	goto_if_ge VAR_CORALIA_TOWER, 14, CoraliaIsle_EventScript_GardenerParty
	goto_if_set FLAG_BADGE01_GET, CoraliaIsle_EventScript_GardenerBright
	msgbox CoraliaIsle_Text_Gardener, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_EventScript_GardenerFarewell::
	msgbox CoraliaIsle_Text_GardenerFarewell, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_EventScript_GardenerParty::
	msgbox CoraliaIsle_Text_GardenerParty, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_EventScript_GardenerBright::
	msgbox CoraliaIsle_Text_GardenerBright, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_EventScript_Boy::
	lock
	faceplayer
	goto_if_ge VAR_CORALIA_NIGHT, 3, CoraliaIsle_EventScript_BoyFarewell
	goto_if_ge VAR_CORALIA_TOWER, 9, CoraliaIsle_EventScript_BoyDark
	goto_if_set FLAG_BADGE01_GET, CoraliaIsle_EventScript_BoyBright
	msgbox CoraliaIsle_Text_Boy, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_EventScript_BoyFarewell::
	msgbox CoraliaIsle_Text_BoyFarewell, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_EventScript_BoyDark::
	msgbox CoraliaIsle_Text_BoyDark, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_EventScript_BoyBright::
	msgbox CoraliaIsle_Text_BoyBright, MSGBOX_DEFAULT
	release
	end

CoraliaIsle_EventScript_Skitty::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
	msgbox CoraliaIsle_Text_Skitty, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CoraliaIsle_EventScript_SignVillage::
	msgbox CoraliaIsle_Text_SignVillage, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_SignTrail::
	msgbox CoraliaIsle_Text_SignTrail, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_SignCoast::
	msgbox CoraliaIsle_Text_SignCoast, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_SignLab::
	msgbox CoraliaIsle_Text_SignLab, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_Mailbox::
	msgbox CoraliaIsle_Text_Mailbox, MSGBOX_SIGN
	end

CoraliaIsle_EventScript_Fountain::
	msgbox CoraliaIsle_Text_Fountain, MSGBOX_SIGN
	end

CoraliaIsle_Text_LinneaGreets:
	tm_de 559
	.string "{PLAYER}! There you are! I've been\n"
	.string "standing here since nine!\p"
	.string "PROF. CEDAR came with the night\n"
	.string "boat and has opened the LAB. Today\l"
	.string "we're getting our first POKéMON!$"

CoraliaIsle_Text_LinneaDream:
	tm_de 558
	.string "But you look tired… A nightmare?\p"
	.string "Tell me about it on the way. Come\n"
	.string "on, let's go together!$"

CoraliaIsle_Text_LinneaShadow:
	tm_de 562
	.string "A giant shadow? And then a king,\n"
	.string "and everything around him was in\l"
	.string "bloom?\p"
	.string "That sounds like an old fairy tale!$"

CoraliaIsle_Text_LinneaWish:
	tm_de 564
	.string "You know what? Let's make a wish at\n"
	.string "the fountain. That helps against\l"
	.string "bad dreams!$"

CoraliaIsle_Text_LinneaSecret:
	tm_de 561
	.string "I won't tell you what I wished for.\n"
	.string "Otherwise it won't come true!$"

CoraliaIsle_Text_LinneaToLab:
	tm_de 563
	.string "And now quickly to the LAB, before\n"
	.string "CORVIN picks the best one!$"

CoraliaIsle_Text_LinneaHere:
	tm_de 560
	.string "Here we are! CORVIN is surely\n"
	.string "inside already. He can never wait.\p"
	.string "Are you ready? I'm so nervous!$"

CoraliaIsle_Text_LinneaBand:
	tm_de 556
	.string "Oh, and hold out your hand! I've\n"
	.string "braided something for you. It took\l"
	.string "me three evenings, and SKITTY ate\l"
	.string "the first one.\p"
	.string "It's a FRIENDSHIP BAND!$"

CoraliaIsle_Text_LinneaBandHow:
	tm_de 557
	.string "Tie it around a POKéMON for a\n"
	.string "moment, and it'll love you with all\l"
	.string "its heart. As often as you like,\l"
	.string "for as many as you like!\p"
	.string "My grandma says some POKéMON only\n"
	.string "evolve when they're really happy.$"

CoraliaIsle_Text_GirlCries:
	tm_de 553
	.string "SKITTY is gone! It was chasing its\n"
	.string "tail, faster and faster, and then\l"
	.string "it simply ran away!\p"
	.string "Up north, to the INLAND PATH. I'm\n"
	.string "not allowed to go there without a\l"
	.string "POKéMON…\p"
	.string "Please, {PLAYER}! It's afraid of\n"
	.string "big trees!$"

CoraliaIsle_Text_GirlThanks:
	tm_de 555
	.string "SKITTY!! It came home all by itself\n"
	.string "and smells of moss!\p"
	.string "That was you, right? Thank you,\n"
	.string "{PLAYER}! This is its favourite\l"
	.string "scarf. It says you may have it!$"

CoraliaIsle_Text_GirlHappy:
	tm_de 554
	.string "SKITTY has caught its tail! And now\n"
	.string "it doesn't know what to do with it.$"

CoraliaIsle_Text_WomanBright:
	tm_de 573
	.string "Three curtains, one on top of the\n"
	.string "other, and it's still bright in my\l"
	.string "bedroom! Since yesterday, the\l"
	.string "lighthouse has been shining right\l"
	.string "through the wall.\p"
	.string "Nobody in the village has slept a\n"
	.string "wink.$"

CoraliaIsle_Text_WomanDark:
	tm_de 574
	.string "I slept until noon! How lovely the\n"
	.string "dark is. You only notice that when\l"
	.string "it's gone.$"

CoraliaIsle_Text_WomanFarewell:
	tm_de 575
	.string "I've put flowers at your window,\n"
	.string "too. They'll be there until you\l"
	.string "come back.$"

CoraliaIsle_Text_GardenerBright:
	tm_de 549
	.string "My evening primroses won't open any\n"
	.string "more! They're waiting for the\l"
	.string "night, and it isn't coming.$"

CoraliaIsle_Text_GardenerParty:
	tm_de 551
	.string "Tonight the whole isle meets at the\n"
	.string "southern beach! I'm bringing potato\l"
	.string "salad. Eleven kilos of it!$"

CoraliaIsle_Text_GardenerFarewell:
	tm_de 550
	.string "At three o'clock, all my evening\n"
	.string "primroses opened at the same time.\l"
	.string "In the middle of the storm wind!\p"
	.string "In sixty years, I've never seen\n"
	.string "anything like that.$"

CoraliaIsle_Text_BoyBright:
	tm_de 544
	.string "The WINGULL are flying in circles,\n"
	.string "they no longer know where they are!\l"
	.string "Somebody should go to the\l"
	.string "lighthouse in the east.\p"
	.string "Somebody with a BADGE, for example!$"

CoraliaIsle_Text_BoyDark:
	tm_de 545
	.string "You were up on the lighthouse?!\n"
	.string "With real villains?! Tell me\l"
	.string "everything! No, wait, I'll get my\l"
	.string "friends first!$"

CoraliaIsle_Text_BoyFarewell:
	tm_de 546
	.string "There are eighteen GYMS in ETERNIA.\n"
	.string "Ours is the only one on the isle,\l"
	.string "all the others are over there.\p"
	.string "When you have all the BADGES, will\n"
	.string "you show them to me?$"

CoraliaIsle_Text_SignLab:
	tm_de 568
	.string "PROF. CEDAR's LAB\p"
	.string "“Curious? Come in!”$"

CoraliaIsle_Text_NoPokemonYet:
	tm_de 566
	.string "Something rustled in the tall grass\n"
	.string "ahead…\p"
	.string "It's too dangerous without a\n"
	.string "POKéMON! PROF. CEDAR has one for\l"
	.string "you.\p"
	.string "The LAB is the white house with the\n"
	.string "dome, south of the fountain.$"

CoraliaIsle_Text_Girl:
	tm_de 552
	.string "SKITTY always chases its own tail!\n"
	.string "It has never caught it, though.$"

CoraliaIsle_Text_Skitty:
	tm_de 571
	.string "{TM_NAME}SKITTY: Meeow?$"

CoraliaIsle_Text_Woman:
	tm_de 572
	.string "Every house here has flowers at its\n"
	.string "windows. The whole village smells\l"
	.string "of them in summer!$"

CoraliaIsle_Text_Gardener:
	tm_de 548
	.string "We have a beach to the west and one\n"
	.string "to the south. At the southern one,\l"
	.string "they light a camp fire every\l"
	.string "evening!$"

CoraliaIsle_Text_Boy:
	tm_de 543
	.string "To the east, the path follows the\n"
	.string "coast to the lighthouse. To the\l"
	.string "north, it leads through the woods\l"
	.string "to MOSSGROVE.\p"
	.string "I've never made it that far. The\n"
	.string "TRAINERS on the way are too strong!$"

CoraliaIsle_Text_SignVillage:
	tm_de 570
	.string "CORALIA ISLE\p"
	.string "“Where the waves sing you to\n"
	.string "sleep.”$"

CoraliaIsle_Text_SignTrail:
	tm_de 569
	.string "NORTH: INLAND PATH to MOSSGROVE\p"
	.string "Wild POKéMON! Please take one of\n"
	.string "your own with you.$"

CoraliaIsle_Text_SignCoast:
	tm_de 567
	.string "EAST: LIGHTHOUSE WAY\p"
	.string "Wild POKéMON! Please take one of\n"
	.string "your own with you.$"

CoraliaIsle_Text_Mailbox:
	tm_de 565
	.string "{PLAYER}'s family$"

CoraliaIsle_Text_Fountain:
	tm_de 547
	.string "The water is crystal clear. Coins\n"
	.string "glitter at the bottom.\p"
	.string "People make a wish here.$"
