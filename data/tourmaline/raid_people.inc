@ Tourmaline: people who offer raids (texts and rules: src/tourmaline/raid_den.c).

@ The raid board: a list of all raids.
@     MyMap_EventScript_Raids::
@         goto Common_EventScript_RaidBoard
Common_EventScript_RaidBoard::
	lock
	faceplayer
	setvar VAR_0x8005, RAID_TEXT_WELCOME
	special Tourmaline_BufferRaidText
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
	special Tourmaline_PushRaidList
	dynmultistack 0, 0, FALSE, 6, 0, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ge VAR_RESULT, RAID_LIST_CANCEL, Common_EventScript_RaidEnd
	copyvar VAR_0x8006, VAR_RESULT
	copyvar VAR_0x8004, VAR_0x8006
	specialvar VAR_RESULT, Tourmaline_GetRaidState
	goto_if_eq VAR_RESULT, RAID_STATE_LOCKED, Common_EventScript_RaidLocked
	goto_if_eq VAR_RESULT, RAID_STATE_CLEARED, Common_EventScript_RaidCleared
	goto Common_EventScript_RaidOffer

@ A person with one raid of their own. It is open without any badges.
@     MyMap_EventScript_Raid::
@         setvar VAR_0x8004, RAID_...
@         goto Common_EventScript_RaidGuide
Common_EventScript_RaidGuide::
	lock
	faceplayer
	copyvar VAR_0x8006, VAR_0x8004
	specialvar VAR_RESULT, Tourmaline_GetRaidState
	goto_if_eq VAR_RESULT, RAID_STATE_CLEARED, Common_EventScript_RaidCleared
Common_EventScript_RaidOffer:
	copyvar VAR_0x8004, VAR_0x8006
	setvar VAR_0x8005, RAID_TEXT_OFFER
	special Tourmaline_BufferRaidText
	msgbox gStringVar4, MSGBOX_YESNO
	copyvar VAR_0x8004, VAR_0x8006
	goto_if_eq VAR_RESULT, NO, Common_EventScript_RaidDecline
	setvar VAR_0x8005, RAID_TEXT_GO
	special Tourmaline_BufferRaidText
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
	copyvar VAR_0x8004, VAR_0x8006
	special Tourmaline_StartRaidBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishRaid
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_RaidMessage
	setvar VAR_0x8005, RAID_TEXT_LOST
	goto Common_EventScript_RaidText

Common_EventScript_RaidDecline:
	setvar VAR_0x8005, RAID_TEXT_DECLINE
	goto Common_EventScript_RaidText

Common_EventScript_RaidLocked:
	setvar VAR_0x8005, RAID_TEXT_LOCKED
	goto Common_EventScript_RaidText

Common_EventScript_RaidCleared:
	setvar VAR_0x8005, RAID_TEXT_CLEARED
Common_EventScript_RaidText:
	copyvar VAR_0x8004, VAR_0x8006
	special Tourmaline_BufferRaidText
Common_EventScript_RaidMessage:
	msgbox gStringVar4, MSGBOX_DEFAULT
Common_EventScript_RaidEnd:
	closemessage
	release
	end
