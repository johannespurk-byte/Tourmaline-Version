@ Tourmaline: a person that offers a totem battle. Set VAR_0x8004 to the totem (TOTEM_...) first:
@     MyMap_EventScript_Totem::
@         setvar VAR_0x8004, TOTEM_...
@         goto Common_EventScript_TotemGuide
Common_EventScript_TotemGuide::
	lock
	faceplayer
	copyvar VAR_0x8006, VAR_0x8004
	specialvar VAR_RESULT, Tourmaline_IsTotemCleared
	copyvar VAR_0x8004, VAR_0x8006
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_TotemGuideCleared
	setvar VAR_0x8005, TOTEM_TEXT_OFFER
	special Tourmaline_BufferTotemText
	msgbox gStringVar4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Common_EventScript_TotemGuideDecline
	copyvar VAR_0x8004, VAR_0x8006
	setvar VAR_0x8005, TOTEM_TEXT_GO
	special Tourmaline_BufferTotemText
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
	copyvar VAR_0x8004, VAR_0x8006
	special Tourmaline_StartTotemBattle
	waitstate
	specialvar VAR_RESULT, Tourmaline_FinishTotem
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_TotemGuideEnd
	msgbox gStringVar4, MSGBOX_DEFAULT
Common_EventScript_TotemGuideEnd:
	release
	end

Common_EventScript_TotemGuideDecline:
	copyvar VAR_0x8004, VAR_0x8006
	setvar VAR_0x8005, TOTEM_TEXT_DECLINE
	special Tourmaline_BufferTotemText
	msgbox gStringVar4, MSGBOX_DEFAULT
	release
	end

Common_EventScript_TotemGuideCleared:
	setvar VAR_0x8005, TOTEM_TEXT_CLEARED
	special Tourmaline_BufferTotemText
	msgbox gStringVar4, MSGBOX_DEFAULT
	release
	end
