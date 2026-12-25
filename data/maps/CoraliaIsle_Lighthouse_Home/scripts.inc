CoraliaIsle_Lighthouse_Home_MapScripts::
	.byte 0

CoraliaIsle_Lighthouse_Home_EventScript_Grunt::
	trainerbattle_single TRAINER_ISLE_NIGHT_2, CoraliaIsle_Lighthouse_Home_Text_GruntIntro, CoraliaIsle_Lighthouse_Home_Text_GruntDefeat
	msgbox CoraliaIsle_Lighthouse_Home_Text_GruntAfter, MSGBOX_AUTOCLOSE
	end

@ the hat from the story at the camp fire
CoraliaIsle_Lighthouse_Home_EventScript_Hat::
	lockall
	goto_if_set FLAG_LIGHTHOUSE_GASTLY, CoraliaIsle_Lighthouse_Home_EventScript_HatEmpty
	msgbox CoraliaIsle_Lighthouse_Home_Text_Hat, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playmoncry SPECIES_GASTLY, CRY_MODE_ENCOUNTER
	msgbox CoraliaIsle_Lighthouse_Home_Text_HatMoves, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_GASTLY, 8, ITEM_SPELL_TAG
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	call_if_eq VAR_RESULT, B_OUTCOME_WON, CoraliaIsle_Lighthouse_Home_EventScript_GastlyGone
	call_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, CoraliaIsle_Lighthouse_Home_EventScript_GastlyGone
	releaseall
	end

CoraliaIsle_Lighthouse_Home_EventScript_GastlyGone::
	setflag FLAG_LIGHTHOUSE_GASTLY
	return

CoraliaIsle_Lighthouse_Home_EventScript_HatEmpty::
	msgbox CoraliaIsle_Lighthouse_Home_Text_HatEmpty, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Lighthouse_Home_EventScript_Bed::
	lockall
	msgbox CoraliaIsle_Lighthouse_Home_Text_Bed, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CoraliaIsle_Lighthouse_Home_EventScript_NoRest
	closemessage
	fadescreen FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	fadescreen FADE_FROM_BLACK
	msgbox CoraliaIsle_Lighthouse_Home_Text_Rested, MSGBOX_DEFAULT
CoraliaIsle_Lighthouse_Home_EventScript_NoRest::
	releaseall
	end

CoraliaIsle_Lighthouse_Home_EventScript_LogBook::
	msgbox CoraliaIsle_Lighthouse_Home_Text_LogBook, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Home_EventScript_Shelf::
	msgbox CoraliaIsle_Lighthouse_Home_Text_Shelf, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Home_EventScript_Kitchen::
	msgbox CoraliaIsle_Lighthouse_Home_Text_Kitchen, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Home_EventScript_Window::
	msgbox CoraliaIsle_Lighthouse_Home_Text_Window, MSGBOX_SIGN
	end

CoraliaIsle_Lighthouse_Home_Text_Hat:
	tm_de 518
	.string "An old top hat hangs on a hook. A\n"
	.string "little card is stuck to it: “Found\l"
	.string "on the beach. Whose is it?”\p"
	.string "…Did it just move?$"

CoraliaIsle_Lighthouse_Home_Text_HatMoves:
	tm_de 520
	.string "GASTLY: Gaaastly!\p"
	.string "It's finally found its hat, and\n"
	.string "it's not going to share it!$"

CoraliaIsle_Lighthouse_Home_Text_HatEmpty:
	tm_de 519
	.string "The hat hangs on its hook. Without\n"
	.string "its ghost, it looks a little\l"
	.string "lonely.$"

CoraliaIsle_Lighthouse_Home_Text_Bed:
	tm_de 514
	.string "OLE's bed is freshly made. He\n"
	.string "surely won't mind.\p"
	.string "Rest for a while?$"

CoraliaIsle_Lighthouse_Home_Text_Rested:
	tm_de 523
	.string "You and your POKéMON have had a\n"
	.string "good rest!$"

CoraliaIsle_Lighthouse_Home_Text_LogBook:
	tm_de 522
	.string "“LOG BOOK OF THE LIGHTHOUSE”\p"
	.string "“Monday. Clear view. VOLBEAT has\n"
	.string "polished the lamp.”\p"
	.string "“Tuesday. A lady in black asked\n"
	.string "about the big lens. I sent her\l"
	.string "away.”\p"
	.string "“Wednesday. The light was suddenly\n"
	.string "violet at night. Slept badly.”\p"
	.string "“Thursday. I'm so tired. If\n"
	.string "somebody reads this: send light\l"
	.string "through all the mirrors, then the\l"
	.string "darkness cannot…”\p"
	.string "The rest is only a scribble.$"

CoraliaIsle_Lighthouse_Home_Text_Shelf:
	tm_de 524
	.string "“1000 Knots for Beginners”, “The\n"
	.string "Sea and I”, “Lighthouses of\l"
	.string "ETERNIA”…\p"
	.string "Half of the books lie on the floor.\n"
	.string "Somebody has been searching here.$"

CoraliaIsle_Lighthouse_Home_Text_Kitchen:
	tm_de 521
	.string "One plate, one cup… and a tiny bowl\n"
	.string "that says “VOLBEAT”.$"

CoraliaIsle_Lighthouse_Home_Text_Window:
	tm_de 525
	.string "You can see the pier and the roofs\n"
	.string "of the village from here.$"

CoraliaIsle_Lighthouse_Home_Text_GruntIntro:
	tm_de 517
	.string "Not in the shelf, not under the\n"
	.string "bed… Where did the old man hide the\l"
	.string "plans of the lamp?\p"
	.string "Huh? You're not asleep? Then I'll\n"
	.string "sing you a lullaby!$"

CoraliaIsle_Lighthouse_Home_Text_GruntDefeat:
	tm_de 516
	.string "Now I'm the one who's yawning…$"

CoraliaIsle_Lighthouse_Home_Text_GruntAfter:
	tm_de 515
	.string "Once it's night forever, nobody\n"
	.string "will have to get up early any more.\l"
	.string "What's so bad about that?$"
