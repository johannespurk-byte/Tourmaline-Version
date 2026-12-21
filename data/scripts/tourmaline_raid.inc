@ Tourmaline: a person that offers a raid. Set VAR_0x8004 to the raid (RAID_...) first:
@     MyMap_EventScript_Raid::
@         setvar VAR_0x8004, RAID_...
@         goto Common_EventScript_RaidGuide
Common_EventScript_RaidGuide::
	lock
	faceplayer
	copyvar VAR_0x8006, VAR_0x8004
	specialvar VAR_RESULT, Tourmaline_IsRaidCleared
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_RaidGuideCleared
	setvar VAR_0x8005, RAID_TEXT_OFFER
	special Tourmaline_BufferRaidText
	msgbox gStringVar4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Common_EventScript_RaidGuideDecline
	setvar VAR_0x8005, RAID_TEXT_GO
	special Tourmaline_BufferRaidText
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
	copyvar VAR_0x8004, VAR_0x8006
	special Tourmaline_StartRaidBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishRaid
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_RaidGuideEnd
	msgbox gStringVar4, MSGBOX_DEFAULT
Common_EventScript_RaidGuideEnd:
	release
	end

Common_EventScript_RaidGuideDecline:
	setvar VAR_0x8005, RAID_TEXT_DECLINE
	special Tourmaline_BufferRaidText
	msgbox gStringVar4, MSGBOX_DEFAULT
	release
	end

Common_EventScript_RaidGuideCleared:
	setvar VAR_0x8005, RAID_TEXT_CLEARED
	special Tourmaline_BufferRaidText
	msgbox gStringVar4, MSGBOX_DEFAULT
	release
	end
