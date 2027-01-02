@ Tourmaline: only the specials that a script in ETERNIA uses. Everything that is not in this list (and that nothing
@ else uses) is left out of the ROM. The code of the others is still in src/: to use one, write its line here again,
@ def_special Name, with ", waitstate=1" if the script has to wait for it.
.macro def_special, ptr:req, requests_effects=0, waitstate=0
.if ALLOCATE_SPECIAL_TABLE
	.global SPECIAL_\ptr
	.set SPECIAL_\ptr, __special__
	.if \requests_effects == 0
		.4byte \ptr
	.else
		.4byte \ptr + ROM_SIZE
	.endif
.endif
.set SPECIAL_WAITSTATE_\ptr, \waitstate
.set __special__, __special__ + 1
.endm

.set __special__, 0
.if ALLOCATE_SPECIAL_TABLE
		.align 2
gSpecials::
.endif
	def_special HealPlayerParty
	def_special Tourmaline_TouchPlace
	def_special Tourmaline_ChooseRaid
	def_special Tourmaline_ChooseTotem
	def_special Tourmaline_GetPlaceState
	def_special Tourmaline_BufferPlaceText
	def_special Tourmaline_StartPlaceBattle
	def_special Tourmaline_FinishPlaceBattle
	def_special Tourmaline_RefreshPlace
	def_special Tourmaline_FillNest
	def_special Tourmaline_IsHereNest
	def_special Tourmaline_ShowRaidRewards, waitstate=1
	def_special Tourmaline_OpenRaidLobby, waitstate=1
	def_special Tourmaline_BufferWonText
	def_special Tourmaline_StartTotemBattle, waitstate=1
	def_special Tourmaline_FinishTotem
	def_special SetCableClubWarp
	def_special DoCableClubWarp, waitstate=1
	def_special ReturnFromLinkRoom, waitstate=1
	def_special CleanupLinkRoomState
	def_special ExitLinkRoom
	def_special SetPlayerSecretBase
	def_special CheckPlayerHasSecretBase
	def_special EnterSecretBase
	def_special MoveOutOfSecretBase
	def_special IsCurSecretBaseOwnedByAnotherPlayer
	def_special GetCurSecretBaseRegistrationValidity
	def_special ToggleCurSecretBaseRegistry
	def_special ShowSecretBaseDecorationMenu
	def_special ShowSecretBaseRegistryMenu
	def_special InitSecretBaseDecorationSprites
	def_special SetDecoration
	def_special GetSecretBaseTypeInFrontOfPlayer
	def_special PutAwayDecorationIteration
	def_special DoSecretBasePCTurnOffEffect
	def_special RecordMixingPlayerSpotTriggered, waitstate=1
	def_special TryBattleLinkup, waitstate=1
	def_special TryTradeLinkup, waitstate=1
	def_special TryRecordMixLinkup, waitstate=1
	def_special ValidateMixingGameLanguage, waitstate=1
	def_special CloseLink
	def_special ColosseumPlayerSpotTriggered, waitstate=1
	def_special PlayerEnteredTradeSeat, waitstate=1
	def_special SavePlayerParty
	def_special LoadPlayerParty
	def_special ChoosePartyForBattle, waitstate=1
	def_special Script_ShowLinkTrainerCard, waitstate=1
	def_special ObjectEventInteractionGetBerryTreeData
	def_special ObjectEventInteractionGetBerryName
	def_special ObjectEventInteractionGetBerryCountString
	def_special Bag_ChooseBerry, waitstate=1
	def_special ObjectEventInteractionPlantBerryTree
	def_special ObjectEventInteractionPickBerryTree
	def_special ObjectEventInteractionRemoveBerryTree
	def_special ObjectEventInteractionWaterBerryTree
	def_special PlayerHasBerries
	def_special ShowTrainerIntroSpeech
	def_special ShowTrainerCantBattleSpeech
	def_special DoTrainerApproach, waitstate=1
	def_special PlayTrainerEncounterMusic
	def_special BattleSetup_StartRematchBattle, waitstate=1
	def_special ShowPokemonStorageSystemPC, waitstate=1
	def_special HasEnoughMonsForDoubleBattle
	def_special TurnOffTVScreen
	def_special DoTVShow
	def_special DoPokeNews
	def_special GetRandomActiveShowIdx
	def_special GetSelectedTVShow
	def_special GetMomOrDadStringForTVMessage
	def_special ResetTVShowState
	def_special SaveGame, waitstate=1
	def_special DoWateringBerryTreeAnim, waitstate=1
	def_special ShowEasyChatScreen
	def_special CalculatePlayerPartyCount
	def_special CountPartyNonEggMons
	def_special DrawWholeMapView
	def_special SetHiddenItemFlag
	def_special StartWallClock, waitstate=1
	def_special Special_ViewWallClock, waitstate=1
	def_special StartWallyTutorialBattle, waitstate=1
	def_special ChangePokemonNickname, waitstate=1
	def_special ChoosePartyMon, waitstate=1
	def_special RockSmashWildEncounter
	def_special DoTVShowInSearchOfTrainers
	def_special IsGabbyAndTyShowOnTheAir
	def_special GetBattleOutcome
	def_special GiveEggFromDaycare
	def_special EggHatch, waitstate=1
	def_special ShowLinkBattleRecords
	def_special GetPokeblockFeederInFront
	def_special OpenPokeblockCaseOnFeeder, waitstate=1
	def_special DoPCTurnOnEffect
	def_special DoPCTurnOffEffect
	def_special TeachMoveRelearnerMove, waitstate=1
	def_special CallBattlePyramidFunction
	def_special ValidateEReaderTrainer
	def_special PlayerPC, waitstate=1
	def_special FieldShowRegionMap, waitstate=1
	def_special ScriptMenu_CreatePCMultichoice, waitstate=1
	def_special AccessHallOfFamePC, waitstate=1
	def_special GetSecretBaseNearbyMapName
	def_special GetPlayerFacingDirection, requests_effects=TRUE
	def_special Script_FacePlayer
	def_special Script_ClearHeldMovement
	def_special TryUpdateRusturfTunnelState
	def_special LoadWallyZigzagoon
	def_special CopyCurSecretBaseOwnerName_StrVar1
	def_special InteractWithShieldOrTVDecoration
	def_special IsPokerusInParty
	def_special ShakeCamera
	def_special SetTrainerFacingDirection
	def_special DoFallWarp, waitstate=1
	def_special ScriptGetPartyMonSpecies
	def_special IsSelectedMonEgg
	def_special Special_HasMoveToRelearn
	def_special MoveOutOfSecretBaseFromOutside
	def_special LoadPlayerBag
	def_special DoesPartyHaveEnigmaBerry
	def_special TryPutTreasureInvestigatorsOnAir
	def_special IncrementDailyPlantedBerries
	def_special IncrementDailyPickedBerries
	def_special CheckInteractedWithFriendsSandOrnament
	def_special CheckInteractedWithFriendsDollDecor
	def_special CheckInteractedWithFriendsCushionDecor
	def_special GetMysteryGiftCardStat
	def_special ShouldTryGetTrainerScript
	def_special BufferTMHMMoveName
	def_special IsWirelessAdapterConnected
	def_special TryBecomeLinkLeader, waitstate=1
	def_special TryJoinLinkGroup, waitstate=1
	def_special RunUnionRoom
	def_special ShowWirelessCommunicationScreen, waitstate=1
	def_special InitUnionRoom
	def_special BufferUnionRoomPlayerName
	def_special Script_ResetUnionRoomTrade
	def_special IsBadEggInParty
	def_special ValidateSavedWonderCard
	def_special HasAtLeastOneBerry
	def_special CountPlayerTrainerStars
	def_special GetMartEmployeeObjectEventId
	def_special SetUnlockedPokedexFlags
	def_special EnableNationalPokedex
	def_special ShouldDistributeEonTicket
	def_special CallTrainerHillFunction
	def_special PlayerNotAtTrainerHillEntrance
	def_special PrepareSecondApproachingTrainer
	def_special RemoveRecordsWindow
	def_special GetNumberSprayStrength
	def_special GetSprayId
	def_special GetLastUsedSprayType
	def_special VsSeekerResetObjectMovementAfterChargeComplete
	def_special VsSeekerFreezeObjectsAfterChargeComplete
	def_special PlayerHasMulch
	def_special Bag_ChooseMulch
	def_special ObjectEventInteractionApplyMulch
	def_special ObjectEventInteractionPullBerryWeed
	def_special ObjectEventInteractionBerryHasWeed
	def_special ObjectEventInteractionBerryHasPests
	def_special CanWaterBerryPlot
	def_special UseBlankMessageToCancelPokemonPic
	def_special SetHiddenNature
	def_special SetAbility
	def_special CanTeachMoveBoxMon
	def_special BrailleCursorToggle
	def_special CallTrainerTowerFunc
	def_special CheckAddCoins
	def_special Tourmaline_SetCampfire
	def_special Tourmaline_BufferTrialBasket
	def_special Tourmaline_TrialPetals
	def_special Tourmaline_EndTrial
	def_special Tourmaline_ResetTrial
	def_special Tourmaline_TurnMirror
	def_special Tourmaline_DrawBeam
	def_special Tourmaline_NewSignal
	def_special Tourmaline_GetSignal
	def_special Tourmaline_StartCrossing
	def_special Tourmaline_GiveTotemEgg
	def_special GetInGameTradeSpeciesInfo
	def_special CreateInGameTradePokemon
	def_special DoInGameTradeScene, waitstate=1
	def_special GetTradeSpecies
	def_special CreateEnemyEventMon
	def_special SetMatchCallRegisteredFlag
