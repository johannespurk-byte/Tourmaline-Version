CoraliaIsle_Home_Hall_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CoraliaIsle_Home_Hall_OnLoad
	.byte 0

@ locked until the player has beaten both rivals in MOSSGROVE
CoraliaIsle_Home_Hall_OnLoad:
	call_if_lt VAR_CORALIA_STATE, 3, CoraliaIsle_Home_Hall_EventScript_LockParentsDoor
	end

CoraliaIsle_Home_Hall_EventScript_LockParentsDoor::
	goto_if_ge VAR_CORALIA_LAB, 4, Common_EventScript_NopReturn
	setmetatile 15, 1, METATILE_CoraliaHall_Door, TRUE
	return

CoraliaIsle_Home_Hall_EventScript_ParentsDoor::
	lockall
	goto_if_ge VAR_CORALIA_STATE, 3, CoraliaIsle_Home_Hall_EventScript_ParentsDoorOpen
	goto_if_ge VAR_CORALIA_LAB, 4, CoraliaIsle_Home_Hall_EventScript_ParentsDoorOpen
	playse SE_PIN
	msgbox CoraliaIsle_Home_Hall_Text_DoorLocked, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Home_Hall_EventScript_ParentsDoorOpen::
	msgbox CoraliaIsle_Home_Hall_Text_DoorOpen, MSGBOX_DEFAULT
	releaseall
	end

CoraliaIsle_Home_Hall_EventScript_PictureMareep::
	msgbox CoraliaIsle_Home_Hall_Text_PictureMareep, MSGBOX_SIGN
	end

CoraliaIsle_Home_Hall_EventScript_PictureGastly::
	msgbox CoraliaIsle_Home_Hall_Text_PictureGastly, MSGBOX_SIGN
	end

CoraliaIsle_Home_Hall_EventScript_PicturePidgey::
	msgbox CoraliaIsle_Home_Hall_Text_PicturePidgey, MSGBOX_SIGN
	end

CoraliaIsle_Home_Hall_EventScript_Flowers::
	msgbox CoraliaIsle_Home_Hall_Text_Flowers, MSGBOX_SIGN
	end

CoraliaIsle_Home_Hall_EventScript_Shoes::
	msgbox CoraliaIsle_Home_Hall_Text_Shoes, MSGBOX_SIGN
	end

CoraliaIsle_Home_Hall_Text_DoorLocked:
	tm_de 358
	.string "This is MOM and DAD's room.\p"
	.string "…It's locked!$"

CoraliaIsle_Home_Hall_Text_DoorOpen:
	tm_de 359
	.string "This is MOM and DAD's room.\p"
	.string "The key is in the door. It's open!$"

CoraliaIsle_Home_Hall_Text_PictureMareep:
	tm_de 362
	.string "A picture of a MAREEP on a flower\n"
	.string "meadow.\p"
	.string "Its wool looks so soft that you\n"
	.string "want to touch it.$"

CoraliaIsle_Home_Hall_Text_PictureGastly:
	tm_de 361
	.string "A picture of a GASTLY at the\n"
	.string "graveyard.\p"
	.string "…Did it just wink at you?$"

CoraliaIsle_Home_Hall_Text_PicturePidgey:
	tm_de 363
	.string "A picture of a PIDGEY on the roof\n"
	.string "of a house.\p"
	.string "It's enjoying the last rays of the\n"
	.string "sun.$"

CoraliaIsle_Home_Hall_Text_Flowers:
	tm_de 360
	.string "Fresh flowers from the garden. MOM\n"
	.string "picked them this morning.$"

CoraliaIsle_Home_Hall_Text_Shoes:
	tm_de 364
	.string "The shoes of the whole family,\n"
	.string "neatly in a row.\p"
	.string "…Well, almost.$"
