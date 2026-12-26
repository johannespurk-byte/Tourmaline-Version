@ Tourmaline: the battle scripts of raids and totem battles, included by data/battle_scripts_1.s.
@ Every "bossstep" is a step in src/tourmaline/boss_action.c (constants/tourmaline_boss.h).
@ A step that has nothing to do jumps to \skip.
	.macro bossstep step:req, skip:req
	callnative BS_TourmalineBossStep
	.byte \step
	.4byte \skip
	.endm

	.macro bossmessage
	printstring STRINGID_TOURMALINE_BOSS
	waitmessage B_WAIT_TIME_LONG
	.endm

	.macro bossanim battler:req
	playanimation_var \battler, sB_ANIM_ARG1
	waitanimation
	.endm

@ ---------------------------------------------------------------- both

@ the start of the battle: it awakens, its aura appears, it Dynamaxes or Terastallizes, .opening
BattleScript_TourmalineBossOpening::
	flushtextbox
	bossstep BOSS_STEP_OPEN, BattleScript_TourmalineBossOpeningAura
	bossanim BS_SCRIPTING
BattleScript_TourmalineBossOpeningAura:
	bossstep BOSS_STEP_AURA, BattleScript_TourmalineBossOpeningPower
	playanimation BS_SCRIPTING, B_ANIM_STATS_CHANGE, sB_ANIM_ARG1
	waitanimation
	bossmessage
BattleScript_TourmalineBossOpeningPower:
	call BattleScript_TourmalineRaidPower
	bossstep BOSS_STEP_HAS_OPENING, BattleScript_TourmalineBossOpeningEnd
	call BattleScript_TourmalineBossAction
	end3
BattleScript_TourmalineBossOpeningEnd:
	call BattleScript_TourmalineBossEnd
	end3

@ an action (struct BossAction): a turning point, a pulse, the charged attack, rage, the opening
BattleScript_TourmalineBossAction::
	flushtextbox
	bossstep BOSS_STEP_BEGIN, BattleScript_TourmalineBossActionMessage
	bossanim BS_SCRIPTING
BattleScript_TourmalineBossActionMessage:
	bossmessage
	bossstep BOSS_STEP_SPECIES, BattleScript_TourmalineBossActionPower
	bossmessage
	handleformchange BS_SCRIPTING, 0, FALSE
	playanimation BS_SCRIPTING, B_ANIM_FORM_CHANGE
	waitanimation
	handleformchange BS_SCRIPTING, 1
	switchinabilities BS_SCRIPTING
BattleScript_TourmalineBossActionPower:
	call BattleScript_TourmalineRaidPower
	bossstep BOSS_STEP_HEAL, BattleScript_TourmalineBossActionItem
	playanimation BS_SCRIPTING, B_ANIM_SIMPLE_HEAL
	healthbarupdate BS_SCRIPTING
	datahpupdate BS_SCRIPTING, ASSURANCE_IGNORE
BattleScript_TourmalineBossActionItem:
	bossstep BOSS_STEP_ITEM, BattleScript_TourmalineBossActionMega
	bossmessage
BattleScript_TourmalineBossActionMega:
	bossstep BOSS_STEP_MEGA, BattleScript_TourmalineBossActionAbility
	bossmessage
	handleformchange BS_SCRIPTING, 0
	playanimation BS_SCRIPTING, B_ANIM_MEGA_EVOLUTION
	waitanimation
	handleformchange BS_SCRIPTING, 1
	bossstep BOSS_STEP_MEGA_DONE, BattleScript_TourmalineBossActionAbility
	bossmessage
	switchinabilities BS_SCRIPTING
BattleScript_TourmalineBossActionAbility:
	bossstep BOSS_STEP_ABILITY, BattleScript_TourmalineBossActionStats
	call BattleScript_AbilityPopUpScripting
	bossmessage
	destroyabilitypopup
	switchinabilities BS_SCRIPTING
BattleScript_TourmalineBossActionStats:
	bossstep BOSS_STEP_STATS, BattleScript_TourmalineBossActionMoves
	playanimation BS_SCRIPTING, B_ANIM_STATS_CHANGE, sB_ANIM_ARG1
	waitanimation
	bossmessage
BattleScript_TourmalineBossActionMoves:
	bossstep BOSS_STEP_MOVES, BattleScript_TourmalineBossActionShield
	bossmessage
BattleScript_TourmalineBossActionShield:
	bossstep BOSS_STEP_SHIELD, BattleScript_TourmalineBossActionWeather
	bossstep BOSS_STEP_SHIELD_ANIM, BattleScript_TourmalineBossActionShieldMessage
	bossanim BS_SCRIPTING
BattleScript_TourmalineBossActionShieldMessage:
	bossmessage
BattleScript_TourmalineBossActionWeather:
	bossstep BOSS_STEP_WEATHER, BattleScript_TourmalineBossActionTerrain
	bossmessage
	playanimation_var BS_BATTLER_0, sB_ANIM_ARG1
	call BattleScript_ActivateWeatherAbilities
BattleScript_TourmalineBossActionTerrain:
	bossstep BOSS_STEP_TERRAIN, BattleScript_TourmalineBossActionRoom
	bossmessage
	playanimation BS_BATTLER_0, B_ANIM_RESTORE_BG
	call BattleScript_ActivateTerrainEffects
BattleScript_TourmalineBossActionRoom:
	bossstep BOSS_STEP_ROOM, BattleScript_TourmalineBossActionPlayer
	playanimation_var BS_BATTLER_0, sB_ANIM_ARG1
	bossmessage
BattleScript_TourmalineBossActionPlayer:
	@ once for each of the player's Pokémon on the field
	bossstep BOSS_STEP_PLAYER_HIT, BattleScript_TourmalineBossEnd
	bossstep BOSS_STEP_PLAYER_GUARDED, BattleScript_TourmalineBossActionPlayerAnim
	bossmessage
	goto BattleScript_TourmalineBossActionPlayer
BattleScript_TourmalineBossActionPlayerAnim:
	bossstep BOSS_STEP_PLAYER_ANIM, BattleScript_TourmalineBossActionPlayerDamage
	bossanim BS_TARGET
BattleScript_TourmalineBossActionPlayerDamage:
	bossstep BOSS_STEP_PLAYER_DAMAGE, BattleScript_TourmalineBossActionPlayerHeal
	healthbarupdate BS_TARGET
	datahpupdate BS_TARGET, ASSURANCE_IGNORE
	bossmessage
	tryfaintmon BS_TARGET
BattleScript_TourmalineBossActionPlayerHeal:
	bossstep BOSS_STEP_PLAYER_HEAL, BattleScript_TourmalineBossActionPlayerCure
	playanimation BS_TARGET, B_ANIM_SIMPLE_HEAL
	healthbarupdate BS_TARGET
	datahpupdate BS_TARGET, ASSURANCE_IGNORE
	bossmessage
BattleScript_TourmalineBossActionPlayerCure:
	bossstep BOSS_STEP_PLAYER_CURE, BattleScript_TourmalineBossActionPlayerStatus
	updatestatusicon BS_TARGET
	bossmessage
BattleScript_TourmalineBossActionPlayerStatus:
	bossstep BOSS_STEP_PLAYER_STATUS, BattleScript_TourmalineBossActionPlayerStats
	statusanimation BS_TARGET
	updatestatusicon BS_TARGET
	bossmessage
BattleScript_TourmalineBossActionPlayerStats:
	bossstep BOSS_STEP_PLAYER_STATS, BattleScript_TourmalineBossActionPlayer
	playanimation BS_TARGET, B_ANIM_STATS_CHANGE, sB_ANIM_ARG1
	waitanimation
	bossmessage
	goto BattleScript_TourmalineBossActionPlayer

BattleScript_TourmalineBossEnd:
	bossstep BOSS_STEP_END, BattleScript_TourmalineBossReturn
BattleScript_TourmalineBossReturn::
	return

@ its shield has taken its last hit; a raid boss is stunned
BattleScript_TourmalineBossShatter::
	flushtextbox
	bossstep BOSS_STEP_SHIELD_ANIM, BattleScript_TourmalineBossShatterMessage
	bossanim BS_SCRIPTING
BattleScript_TourmalineBossShatterMessage:
	bossmessage
BattleScript_TourmalineRaidStun:
	bossstep BOSS_STEP_STUN, BattleScript_TourmalineBossEnd
	playanimation BS_SCRIPTING, B_ANIM_TM_RAID_STUN
	waitanimation
	bossmessage
	goto BattleScript_TourmalineBossEnd

@ only a message
BattleScript_TourmalineBossMessage::
	flushtextbox
	bossmessage
	goto BattleScript_TourmalineBossEnd

@ "Stat Boosts:" in a party file: a trainer's Pokémon enters the battle with raised stats
BattleScript_TourmalineTrainerBoost::
	playanimation BS_SCRIPTING, B_ANIM_STATS_CHANGE, sB_ANIM_ARG1
	waitanimation
	bossmessage
	return

@ "Start ...:", "Entry ...:", "Phase ...:" and "Last Stand:" in a party file. BS_TourmalineTrainerEvent
@ (src/tourmaline/trainer_extras.c) does the next thing and jumps to the script that shows it.
BattleScript_TourmalineTrainerEvent::
	flushtextbox
BattleScript_TourmalineTrainerEventNext:
	callnative BS_TourmalineTrainerEvent
BattleScript_TourmalineTrainerEventAnim::
	bossanim BS_SCRIPTING
BattleScript_TourmalineTrainerEventMessage::
	bossmessage
	goto BattleScript_TourmalineTrainerEventNext
BattleScript_TourmalineTrainerEventMove::
	callnative BS_TourmalineTrainerMoveAnim
	waitanimation
	bossmessage
	goto BattleScript_TourmalineTrainerEventNext
BattleScript_TourmalineTrainerEventWeather::
	bossmessage
	playanimation_var BS_BATTLER_0, sB_ANIM_ARG1
	call BattleScript_ActivateWeatherAbilities
	goto BattleScript_TourmalineTrainerEventNext
BattleScript_TourmalineTrainerEventTerrain::
	bossmessage
	playanimation BS_BATTLER_0, B_ANIM_RESTORE_BG
	call BattleScript_ActivateTerrainEffects
	goto BattleScript_TourmalineTrainerEventNext
BattleScript_TourmalineTrainerEventRoom::
	playanimation_var BS_BATTLER_0, sB_ANIM_ARG1
	bossmessage
	goto BattleScript_TourmalineTrainerEventNext
BattleScript_TourmalineTrainerEventHeal::
	playanimation BS_SCRIPTING, B_ANIM_SIMPLE_HEAL
	healthbarupdate BS_SCRIPTING
	datahpupdate BS_SCRIPTING, ASSURANCE_IGNORE
	bossmessage
	goto BattleScript_TourmalineTrainerEventNext
BattleScript_TourmalineTrainerEventCure::
	updatestatusicon BS_SCRIPTING
	bossmessage
	goto BattleScript_TourmalineTrainerEventNext
BattleScript_TourmalineTrainerEventStats::
	playanimation BS_SCRIPTING, B_ANIM_STATS_CHANGE, sB_ANIM_ARG1
	waitanimation
	goto BattleScript_TourmalineTrainerEventNext
BattleScript_TourmalineTrainerEventAbility::
	call BattleScript_AbilityPopUpScripting
	bossmessage
	destroyabilitypopup
	switchinabilities BS_SCRIPTING
	goto BattleScript_TourmalineTrainerEventNext

@ "Reward:" and "Heal After:" in a party file; the native jumps to the return when it is done
BattleScript_TourmalineTrainerReward::
	callnative BS_TourmalineTrainerReward
	bossmessage
	goto BattleScript_TourmalineTrainerReward

@ it is beaten; its fainting follows
BattleScript_TourmalineBossVictory::
	bossstep BOSS_STEP_VICTORY_ANIM, BattleScript_TourmalineBossVictoryMessage
	bossanim BS_SCRIPTING
BattleScript_TourmalineBossVictoryMessage:
	bossstep BOSS_STEP_VICTORY, BattleScript_TourmalineBossReturn
	bossmessage
	goto BattleScript_TourmalineBossEnd

@ .immune: a status or a lowered stat does not get through
BattleScript_TourmalineBossProtected::
	pause B_WAIT_TIME_SHORT
	bossmessage
	return

@ .turnLimit or .maxFaints: the battle is over
BattleScript_TourmalineBossLeaves::
	flushtextbox
	bossstep BOSS_STEP_LEAVE, BattleScript_TourmalineBossReturn
	bossmessage
	return

@ it is stunned or gathering energy: no move this turn
BattleScript_TourmalineBossSkipsMove::
	flushtextbox
	bossmessage
	goto BattleScript_MoveEnd

@ ---------------------------------------------------------------- raids

@ Dynamax raid, Tera raid (does nothing in all others)
BattleScript_TourmalineRaidPower:
	bossstep BOSS_STEP_DYNAMAX, BattleScript_TourmalineRaidTera
	bossmessage
	returntoball BS_SCRIPTING, TRUE
	switchinanim BS_SCRIPTING, TRUE, TRUE
	updatedynamax
	playanimation BS_SCRIPTING, B_ANIM_DYNAMAX_GROWTH
	waitanimation
BattleScript_TourmalineRaidTera:
	bossstep BOSS_STEP_TERA, BattleScript_TourmalineBossReturn
	playanimation BS_SCRIPTING, B_ANIM_TERA_CHARGE
	waitanimation
	applyterastallization
	playanimation BS_SCRIPTING, B_ANIM_TERA_ACTIVATE
	waitanimation
	bossmessage
	return

@ it starts to charge its attack
BattleScript_TourmalineRaidCharge::
	flushtextbox
	bossstep BOSS_STEP_CHARGE, BattleScript_TourmalineRaidChargeMessage
	bossanim BS_SCRIPTING
BattleScript_TourmalineRaidChargeMessage:
	bossmessage
	bossstep BOSS_STEP_CHARGE_HINT, BattleScript_TourmalineBossEnd
	bossmessage
	goto BattleScript_TourmalineBossEnd

@ enough damage has interrupted it
BattleScript_TourmalineRaidInterrupt::
	flushtextbox
	bossstep BOSS_STEP_INTERRUPT, BattleScript_TourmalineBossEnd
	bossmessage
	goto BattleScript_TourmalineRaidStun

@ ---------------------------------------------------------------- totems

@ the totem calls a partner
BattleScript_TourmalineTotemCall::
	flushtextbox
	bossstep BOSS_STEP_CALL, BattleScript_TourmalineBossReturn
	printstring STRINGID_TOURMALINE_BOSS
	waitmessage B_WAIT_TIME_MED
	bossstep BOSS_STEP_CALL_ANIM, BattleScript_TourmalineTotemCallSendOut
	bossanim BS_SCRIPTING
BattleScript_TourmalineTotemCallSendOut:
	bossstep BOSS_STEP_SEND_OUT, BattleScript_TourmalineTotemCallEffects
	callnative BS_TourmalineTotemStep
	getswitchedmondata BS_SCRIPTING
	switchindataupdate BS_SCRIPTING
	hpthresholds BS_SCRIPTING
	switchinanim BS_SCRIPTING, FALSE, FALSE
	waitstate
	bossstep BOSS_STEP_ARRIVED, BattleScript_TourmalineTotemCallEffects
	bossmessage
	bossstep BOSS_STEP_ARRIVE_ANIM, BattleScript_TourmalineTotemCallAura
	bossanim BS_SCRIPTING
BattleScript_TourmalineTotemCallAura:
	bossstep BOSS_STEP_PARTNER_AURA, BattleScript_TourmalineTotemCallEffects
	bossmessage
BattleScript_TourmalineTotemCallEffects:
	switchineffects BS_SCRIPTING
	switchinevents
	bossstep BOSS_STEP_END, BattleScript_TourmalineBossReturn
	return

@ its partner is gone: the totem returns to the middle
BattleScript_TourmalineTotemStepsBack::
	callnative BS_TourmalineTotemStep
	goto BattleScript_TourmalineBossEnd

@ its weakness: a crack in the aura
BattleScript_TourmalineTotemCrack::
	flushtextbox
	bossstep BOSS_STEP_CRACK, BattleScript_TourmalineBossEnd
	playanimation BS_SCRIPTING, B_ANIM_TM_TOTEM_CRACK
	waitanimation
	bossmessage
	goto BattleScript_TourmalineBossEnd
