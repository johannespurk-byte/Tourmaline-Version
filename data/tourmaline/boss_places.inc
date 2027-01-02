
@ Tourmaline: the raids and totems on the maps. Where they stand, when, and what they say is in the
@ file of each boss (src/data/tourmaline/); nothing has to be placed in Porymap.
@ The specials: src/tourmaline/boss_place.c

@ the player has touched one
Common_EventScript_BossPlace::
	lock
	special Tourmaline_TouchPlace
	goto Common_EventScript_BossTouched

@ For your own scripts (a story scene, a trigger, a legendary at an altar):
@     setvar VAR_0x8004, RAID_...           setvar VAR_0x8004, TOTEM_...
@     goto Common_EventScript_Raid          goto Common_EventScript_Totem
Common_EventScript_Raid::
	lock
	special Tourmaline_ChooseRaid
	goto Common_EventScript_BossTouched

Common_EventScript_Totem::
	lock
	special Tourmaline_ChooseTotem
Common_EventScript_BossTouched:
	specialvar VAR_RESULT, Tourmaline_IsHereNest
	call_if_eq VAR_RESULT, TRUE, Common_EventScript_NestFirst
	specialvar VAR_RESULT, Tourmaline_GetPlaceState
	goto_if_eq VAR_RESULT, PLACE_STATE_GONE, Common_EventScript_BossGone
	goto_if_eq VAR_RESULT, PLACE_STATE_EMPTY, Common_EventScript_NestEmpty
	playmoncry VAR_0x8007, CRY_MODE_ENCOUNTER
	specialvar VAR_RESULT, Tourmaline_GetPlaceState
	goto_if_eq VAR_RESULT, PLACE_STATE_LOCKED, Common_EventScript_BossLocked
	setvar VAR_0x8005, PLACE_TEXT_OFFER
	specialvar VAR_RESULT, Tourmaline_BufferPlaceText
	msgbox gStringVar4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Common_EventScript_BossDecline
Common_EventScript_BossReady:
	closemessage
	special Tourmaline_OpenRaidLobby	@ a raid: the screen before it (waits). A totem: just TRUE
	waitstate
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossDecline
	setvar VAR_0x8005, PLACE_TEXT_GO
	call Common_EventScript_BossText
	closemessage
	special Tourmaline_StartPlaceBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishPlaceBattle
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossLost
	special Tourmaline_ShowRaidRewards	@ a raid: the screen with the rewards (waits)
	specialvar VAR_RESULT, Tourmaline_BufferWonText
	call_if_eq VAR_RESULT, TRUE, Common_EventScript_BossWonText
	fadescreen FADE_TO_WHITE
	special Tourmaline_RefreshPlace
	fadescreen FADE_FROM_WHITE
	release
	end

Common_EventScript_BossWonText:
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
	return

Common_EventScript_BossLost:
	setvar VAR_0x8005, PLACE_TEXT_LOST
	call Common_EventScript_BossText
	setvar VAR_0x8005, PLACE_TEXT_AGAIN
	specialvar VAR_RESULT, Tourmaline_BufferPlaceText
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossLostEnd
	msgbox gStringVar4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Common_EventScript_BossReady
Common_EventScript_BossLostEnd:
	closemessage
	release
	end

Common_EventScript_BossDecline:
	setvar VAR_0x8005, PLACE_TEXT_DECLINE
	goto Common_EventScript_BossLastText

Common_EventScript_BossLocked:
	setvar VAR_0x8005, PLACE_TEXT_LOCKED
	goto Common_EventScript_BossLastText

Common_EventScript_BossGone:
	setvar VAR_0x8005, PLACE_TEXT_GONE
Common_EventScript_BossLastText:
	call Common_EventScript_BossText
	closemessage
	release
	end

Common_EventScript_BossText:
	specialvar VAR_RESULT, Tourmaline_BufferPlaceText
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossNoText
	msgbox gStringVar4, MSGBOX_DEFAULT
Common_EventScript_BossNoText:
	return

@ the first raid nest: what it is, and three Wishing Pieces that lie next to it
Common_EventScript_NestFirst:
	goto_if_set FLAG_TM_FOUND_NEST, Common_EventScript_BossNoText
	checkitemspace ITEM_WISHING_PIECE, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossNoText
	setvar VAR_0x8005, PLACE_TEXT_NEST_FIRST
	specialvar VAR_RESULT, Tourmaline_BufferPlaceText
	msgbox gStringVar4, MSGBOX_DEFAULT
	giveitem ITEM_WISHING_PIECE, 3
	setflag FLAG_TM_FOUND_NEST
	setvar VAR_0x8005, PLACE_TEXT_NEST_FIRST2
	specialvar VAR_RESULT, Tourmaline_BufferPlaceText
	msgbox gStringVar4, MSGBOX_DEFAULT
	return

@ nothing waits in it today: a Wishing Piece calls a new Pokémon at once
Common_EventScript_NestEmpty:
	checkitem ITEM_WISHING_PIECE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NestNoPiece
	setvar VAR_0x8005, PLACE_TEXT_NEST_THROW
	specialvar VAR_RESULT, Tourmaline_BufferPlaceText
	msgbox gStringVar4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Common_EventScript_NestLeave
	closemessage
	removeitem ITEM_WISHING_PIECE
	playse SE_TM_RAID_SHIELD
	delay 40
	playse SE_TM_RAID_AWAKEN
	delay 64
	fadescreen FADE_TO_WHITE
	special Tourmaline_FillNest
	fadescreen FADE_FROM_WHITE
	delay 20
	goto Common_EventScript_BossTouched

Common_EventScript_NestNoPiece:
	setvar VAR_0x8005, PLACE_TEXT_NEST_EMPTY
	specialvar VAR_RESULT, Tourmaline_BufferPlaceText
	msgbox gStringVar4, MSGBOX_DEFAULT
Common_EventScript_NestLeave:
	closemessage
	release
	end
