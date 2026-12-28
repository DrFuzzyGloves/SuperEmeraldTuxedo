@ Region Ticket, professor sailing, and the lab challenge.

@ - PPPP - Region Ticket and region travel
SE_EventScript_AwardRegionTicket::
	callnative Special_MigrateRegionTicket
	callnative Special_TryAwardRegionTicket
	goto_if_eq VAR_RESULT, 2, Common_EventScript_NopReturn
	goto_if_eq VAR_RESULT, 0, SE_EventScript_AwardRegionTicketBagFull
	msgbox SE_Text_RegionTicketReceived, MSGBOX_DEFAULT
	return

SE_EventScript_AwardRegionTicketBagFull::
	msgbox SE_Text_RegionTicketBagFull, MSGBOX_DEFAULT
	return

SE_EventScript_RetryRegionTicket::
	goto_if_unset FLAG_SE_REGION_TICKET_PENDING, SE_EventScript_RetryRegionTicketMigrate
	callnative Special_TryAwardRegionTicket
	goto_if_eq VAR_RESULT, 0, Common_EventScript_NopReturn
	msgbox SE_Text_RegionTicketReceived, MSGBOX_DEFAULT
	return

SE_EventScript_RetryRegionTicketMigrate::
	callnative Special_MigrateRegionTicket
	return

@ After a four-port destination is chosen, ask about the professor.
SE_EventScript_AskProfessorTravel::
	goto_if_lt VAR_SE_CRUISE_DEST, 1, Common_EventScript_NopReturn
	goto_if_gt VAR_SE_CRUISE_DEST, 4, Common_EventScript_NopReturn
	msgbox SE_Text_AskProfessor, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_AskProfessorTravelNo
	copyvar VAR_SE_PROFESSOR_TRAVEL, VAR_SE_CRUISE_DEST
	return

SE_EventScript_AskProfessorTravelNo::
	setvar VAR_SE_PROFESSOR_TRAVEL, 0
	return

SE_EventScript_CruiseExitProfessor::
	callnative Special_PrepareProfessorLabArrival
	switch VAR_RESULT
	case 1, SE_EventScript_CruiseExitElm
	case 2, SE_EventScript_CruiseExitBirch
	case 3, SE_EventScript_CruiseExitOak
	case 4, SE_EventScript_CruiseExitRowan
	return

@ Special_PrepareProfessorLabArrival clears the travel var, so the caller stores the dest first.
SE_EventScript_CruiseDisembarkProfessor::
	copyvar VAR_RESULT, VAR_SE_PROFESSOR_TRAVEL
	callnative Special_PrepareProfessorLabArrival
	switch VAR_RESULT
	case 1, SE_EventScript_CruiseExitElm
	case 2, SE_EventScript_CruiseExitBirch
	case 3, SE_EventScript_CruiseExitOak
	case 4, SE_EventScript_CruiseExitRowan
	warp MAP_SLATEPORT_CITY_HARBOR, 8, 11
	waitstate
	release
	end

SE_EventScript_CruiseExitElm::
	warp MAP_NEW_BARK_TOWN_LAB_HNS, 6, 11
	waitstate
	release
	end

SE_EventScript_CruiseExitBirch::
	warp MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 11
	waitstate
	release
	end

SE_EventScript_CruiseExitOak::
	warp MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB, 6, 11
	waitstate
	release
	end

SE_EventScript_CruiseExitRowan::
	warp MAP_SANDGEM_TOWN_ROWANS_LAB_SINNOH, 6, 11
	waitstate
	release
	end

SE_EventScript_ArmProfessorPrompt::
	callnative Special_ArmProfessorPrompt
	return

@ - RRRR - Professor challenge after region travel
SE_EventScript_ProfessorChallenge::
	lockall
	setvar VAR_SE_PROFESSOR_PROMPT, 0
	goto_if_ne VAR_SE_START_LAB_STATE, 0, SE_EventScript_ProfessorChallengeWalk
	setvar VAR_SE_START_LAB_STATE, 3
SE_EventScript_ProfessorChallengeWalk::
	call SE_EventScript_ProfessorReadySpeaker
	call SE_EventScript_ProfessorWalkUp
	call SE_EventScript_ProfessorFacePlayer
	call SE_EventScript_ProfessorWelcome
SE_EventScript_ProfessorAskPath::
	call SE_EventScript_ProfessorSetSpeaker
	msgbox SE_Text_ProfessorPath, MSGBOX_DEFAULT
	dynmultipush SE_Text_ChoiceContinue, 0
	dynmultipush SE_Text_ChoiceStartOver, 1
	dynmultistack 0, 0, FALSE, 2, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 0, SE_EventScript_ProfessorContinue
	goto_if_eq VAR_RESULT, 1, SE_EventScript_ProfessorStartOver
	goto SE_EventScript_ProfessorAskPath

@ - PPPP3 - Continue uses the highest badge count for obedience
SE_EventScript_ProfessorContinue::
	setflag FLAG_SE_OBEY_HIGHEST_BADGES
	call SE_EventScript_ProfessorOfferStarter
	goto SE_EventScript_ProfessorGoodLuck

@ - RRRR - Professor start over
SE_EventScript_ProfessorStartOver::
	callnative Special_DaycareHasMons
	compare VAR_RESULT, 0
	goto_if_eq SE_EventScript_ProfessorStartOverDaycareReady
	call SE_EventScript_ProfessorSetSpeaker
	msgbox Text_Terminal_DaycarePrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_ProfessorAskPath
	callnative Special_MoveDaycareMonsToPc
	compare VAR_RESULT, 0
	goto_if_eq SE_EventScript_ProfessorStartOverNoRoom
	call SE_EventScript_ProfessorSetSpeaker
	msgbox Text_Terminal_DaycareMoved, MSGBOX_DEFAULT
SE_EventScript_ProfessorStartOverDaycareReady::
	callnative Special_ClearDaycare
	call SE_EventScript_ProfessorSetSpeaker
	msgbox SE_Text_ProfessorStored, MSGBOX_DEFAULT
	call SE_EventScript_ProfessorSetSpeaker
	msgbox SE_Text_ProfessorPartyByExperience, MSGBOX_DEFAULT
SE_EventScript_ProfessorAskExperience::
	call SE_EventScript_ProfessorSetSpeaker
	msgbox SE_Text_ProfessorExperience, MSGBOX_DEFAULT
	dynmultipush SE_Text_ChoiceRookie, 1
	dynmultipush SE_Text_ChoiceNovice, 2
	dynmultipush SE_Text_ChoiceAverage, 3
	dynmultipush SE_Text_ChoiceExperienced, 4
	dynmultipush SE_Text_ChoiceVeteran, 5
	dynmultipush SE_Text_ChoiceExpert, 6
	dynmultipush SE_Text_ChoiceLegendary, 7
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, SE_EventScript_ProfessorAskPath
	copyvar VAR_TEMP_2, VAR_RESULT
	setvar VAR_TEMP_3, 0
	goto_if_lt VAR_TEMP_2, 4, SE_EventScript_ProfessorStartOverCarry
	call SE_EventScript_ProfessorSetSpeaker
	msgbox SE_Text_ProfessorLockExplain, MSGBOX_DEFAULT
	call SE_EventScript_ProfessorSetSpeaker
	msgbox SE_Text_ProfessorLockAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_ProfessorStartOverCarry
	call SE_EventScript_ProfessorSetSpeaker
	msgbox SE_Text_ProfessorLockConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_ProfessorStartOverCarry
	setvar VAR_TEMP_3, 1

@ - RRRR9 - Choose carryover
SE_EventScript_ProfessorStartOverCarry::
	copyvar VAR_0x8004, VAR_TEMP_2
	callnative Special_ApplyDifficultyPreset
	call SE_EventScript_ProfessorCarryLimit
	compare VAR_0x8005, 0
	goto_if_eq SE_EventScript_ProfessorStartOverRoom
	callnative Special_ChooseResetPlusParty
	waitstate
	compare VAR_0x8004, PARTY_SIZE
	goto_if_ge SE_EventScript_ProfessorAskExperience

@ - RRRR6 - Room check
SE_EventScript_ProfessorStartOverRoom::
	callnative Special_ResetPlusHasRoom
	compare VAR_RESULT, 2
	goto_if_eq SE_EventScript_ProfessorStartOverPending
	compare VAR_RESULT, 0
	goto_if_eq SE_EventScript_ProfessorStartOverNoRoom
	compare VAR_0x8005, 0
	goto_if_eq SE_EventScript_ProfessorStartOverSweep
	callnative Special_ExecuteResetPlusRebirth
	goto SE_EventScript_ProfessorStartOverReset

@ - RRRR11 - Expert sweep
SE_EventScript_ProfessorStartOverSweep::
	callnative Special_ExecuteExpertSweep

@ - RRRR2 / RRRR7 / RRRR10 - Lock boxes, store inventory, reset story
SE_EventScript_ProfessorStartOverReset::
	callnative LockAllBoxedPokemon
	callnative Special_ArchiveResetPlusInventory
	special GetPlayerStartRegion
	copyvar VAR_0x8004, VAR_RESULT
	callnative Special_BeginProfessorStartOver
	callnative ResetPlusInitData
	special GetPlayerStartRegion
	call_if_eq VAR_RESULT, REGION_HOENN, SE_EventScript_RemoveBirchLabRival
	copyvar VAR_0x8004, VAR_TEMP_2
	callnative Special_ApplyDifficultyPreset
	compare VAR_TEMP_3, 1
	call_if_eq SE_EventScript_ProfessorStartOverLock
	callnative Special_FinishProfessorStartOver
	call SE_EventScript_ProfessorOfferStarter
	goto SE_EventScript_ProfessorGoodLuck

@ - MMMM3 - Clear a rival left in the lab from before the start over
SE_EventScript_RemoveBirchLabRival::
	removeobject LOCALID_BIRCHS_LAB_RIVAL
	return

@ - JJJJ7 - Lock difficulty
SE_EventScript_ProfessorStartOverLock::
	setflag FLAG_DIFF_LOCKED
	callnative LockDifficulty
	return

@ - RRRR9 - Carryover limit by experience
SE_EventScript_ProfessorCarryLimit::
	setvar VAR_0x8006, 1
	goto_if_eq VAR_TEMP_2, 1, SE_EventScript_ProfessorCarryFive
	goto_if_eq VAR_TEMP_2, 2, SE_EventScript_ProfessorCarryFive
	goto_if_eq VAR_TEMP_2, 3, SE_EventScript_ProfessorCarryFive
	goto_if_eq VAR_TEMP_2, 4, SE_EventScript_ProfessorCarryTwo
	goto_if_eq VAR_TEMP_2, 5, SE_EventScript_ProfessorCarryOne
	setvar VAR_0x8005, 0
	return

SE_EventScript_ProfessorCarryFive::
	setvar VAR_0x8005, 5
	return

SE_EventScript_ProfessorCarryTwo::
	setvar VAR_0x8005, 2
	return

SE_EventScript_ProfessorCarryOne::
	setvar VAR_0x8005, 1
	return

SE_EventScript_ProfessorGoodLuck::
	clearflag FLAG_SE_PROFESSOR_CHALLENGE
	call SE_EventScript_ProfessorSetSpeaker
	msgbox SE_Text_ProfessorGoodLuck, MSGBOX_DEFAULT
	releaseall
	end

SE_EventScript_ProfessorStartOverNoRoom::
	call SE_EventScript_ProfessorSetSpeaker
	msgbox Text_Terminal_NeedBoxSpace, MSGBOX_DEFAULT
	goto SE_EventScript_ProfessorAskPath

SE_EventScript_ProfessorStartOverPending::
	call SE_EventScript_ProfessorSetSpeaker
	msgbox Text_Terminal_ArchivePending, MSGBOX_DEFAULT
	goto SE_EventScript_ProfessorAskPath

SE_EventScript_ProfessorReadySpeaker::
	special GetPlayerStartRegion
	goto_if_eq VAR_RESULT, REGION_KANTO, SE_EventScript_ProfessorReadyOak
	goto_if_eq VAR_RESULT, REGION_JOHTO, SE_EventScript_ProfessorReadyElm
	goto_if_eq VAR_RESULT, REGION_SINNOH, SE_EventScript_ProfessorReadyRowan
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	addobject LOCALID_BIRCHS_LAB_BIRCH
	setobjectxy LOCALID_BIRCHS_LAB_BIRCH, 6, 4
	return

SE_EventScript_ProfessorReadyOak::
	clearflag FLAG_HIDE_OAK_IN_HIS_LAB
	addobject LOCALID_OAKS_LAB_PROF_OAK
	setobjectxy LOCALID_OAKS_LAB_PROF_OAK, 6, 3
	return

SE_EventScript_ProfessorReadyElm::
	setobjectxy LOCALID_ELM, 6, 3
	return

SE_EventScript_ProfessorReadyRowan::
	setobjectxy LOCALID_SANDGEM_LAB_ROWAN, 6, 3
	return

SE_EventScript_ProfessorWalkUp::
	special GetPlayerStartRegion
	goto_if_eq VAR_RESULT, REGION_HOENN, SE_EventScript_ProfessorWalkHoenn
	applymovement LOCALID_PLAYER, SE_StartLab_Movement_WalkUp7
	waitmovement 0
	return

SE_EventScript_ProfessorWalkHoenn::
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp6
	waitmovement 0
	return

SE_EventScript_ProfessorFacePlayer::
	turnobject LOCALID_PLAYER, DIR_NORTH
	special GetPlayerStartRegion
	goto_if_eq VAR_RESULT, REGION_KANTO, SE_EventScript_ProfessorFaceOak
	goto_if_eq VAR_RESULT, REGION_JOHTO, SE_EventScript_ProfessorFaceElm
	goto_if_eq VAR_RESULT, REGION_SINNOH, SE_EventScript_ProfessorFaceRowan
	turnobject LOCALID_BIRCHS_LAB_BIRCH, DIR_SOUTH
	return

SE_EventScript_ProfessorFaceOak::
	turnobject LOCALID_OAKS_LAB_PROF_OAK, DIR_SOUTH
	return

SE_EventScript_ProfessorFaceElm::
	turnobject LOCALID_ELM, DIR_SOUTH
	return

SE_EventScript_ProfessorFaceRowan::
	turnobject LOCALID_SANDGEM_LAB_ROWAN, DIR_SOUTH
	return

SE_EventScript_ProfessorSetSpeaker::
	special GetPlayerStartRegion
	goto_if_eq VAR_RESULT, REGION_KANTO, SE_EventScript_ProfessorSpeakerOak
	goto_if_eq VAR_RESULT, REGION_JOHTO, SE_EventScript_ProfessorSpeakerElm
	goto_if_eq VAR_RESULT, REGION_SINNOH, SE_EventScript_ProfessorSpeakerRowan
	setspeaker SE_Text_SpeakerBirch
	return

SE_EventScript_ProfessorSpeakerOak::
	setspeaker SE_Text_SpeakerOak
	return

SE_EventScript_ProfessorSpeakerElm::
	setspeaker SE_Text_SpeakerElm
	return

SE_EventScript_ProfessorSpeakerRowan::
	setspeaker SE_Text_SpeakerRowan
	return

SE_EventScript_ProfessorWelcome::
	special GetPlayerStartRegion
	goto_if_eq VAR_RESULT, REGION_KANTO, SE_EventScript_ProfessorWelcomeKanto
	goto_if_eq VAR_RESULT, REGION_JOHTO, SE_EventScript_ProfessorWelcomeJohto
	goto_if_eq VAR_RESULT, REGION_SINNOH, SE_EventScript_ProfessorWelcomeSinnoh
	call SE_EventScript_ProfessorSetSpeaker
	msgbox SE_Text_ProfessorWelcomeHoenn, MSGBOX_DEFAULT
	return

SE_EventScript_ProfessorWelcomeKanto::
	call SE_EventScript_ProfessorSetSpeaker
	msgbox SE_Text_ProfessorWelcomeKanto, MSGBOX_DEFAULT
	return

SE_EventScript_ProfessorWelcomeJohto::
	call SE_EventScript_ProfessorSetSpeaker
	msgbox SE_Text_ProfessorWelcomeJohto, MSGBOX_DEFAULT
	return

SE_EventScript_ProfessorWelcomeSinnoh::
	call SE_EventScript_ProfessorSetSpeaker
	msgbox SE_Text_ProfessorWelcomeSinnoh, MSGBOX_DEFAULT
	return

SE_EventScript_ProfessorOfferStarter::
	call SE_EventScript_ProfessorShowStarters
	setvar VAR_SE_START_LAB_STATE, 1
	call SE_EventScript_ProfessorSetSpeaker
	msgbox SE_Text_ProfessorOfferStarter, MSGBOX_DEFAULT
	return

SE_EventScript_ProfessorShowStarters::
	special GetPlayerStartRegion
	goto_if_eq VAR_RESULT, REGION_KANTO, SE_EventScript_ProfessorShowKantoStarters
	goto_if_eq VAR_RESULT, REGION_JOHTO, SE_EventScript_ProfessorShowJohtoStarters
	goto_if_eq VAR_RESULT, REGION_SINNOH, SE_EventScript_ProfessorShowSinnohStarters
	clearflag FLAG_HIDE_BIRCH_LAB_START_BALL_TREECKO
	clearflag FLAG_HIDE_BIRCH_LAB_START_BALL_TORCHIC
	clearflag FLAG_HIDE_BIRCH_LAB_START_BALL_MUDKIP
	addobject LOCALID_BIRCHS_LAB_TREECKO_BALL
	addobject LOCALID_BIRCHS_LAB_TORCHIC_BALL
	addobject LOCALID_BIRCHS_LAB_MUDKIP_BALL
	return

SE_EventScript_ProfessorShowKantoStarters::
	clearflag FLAG_HIDE_OAKS_LAB_START_BALL_BULBASAUR
	clearflag FLAG_HIDE_OAKS_LAB_START_BALL_CHARMANDER
	clearflag FLAG_HIDE_OAKS_LAB_START_BALL_SQUIRTLE
	addobject LOCALID_OAKS_LAB_BULBASAUR_BALL
	addobject LOCALID_OAKS_LAB_CHARMANDER_BALL
	addobject LOCALID_OAKS_LAB_SQUIRTLE_BALL
	return

SE_EventScript_ProfessorShowJohtoStarters::
	clearflag FLAG_HIDE_ELM_LAB_START_BALL_CHIKORITA
	clearflag FLAG_HIDE_ELM_LAB_START_BALL_CYNDAQUIL
	clearflag FLAG_HIDE_ELM_LAB_START_BALL_TOTODILE
	addobject LOCALID_ELM_LAB_CHIKORITA_BALL
	addobject LOCALID_ELM_LAB_CYNDAQUIL_BALL
	addobject LOCALID_ELM_LAB_TOTODILE_BALL
	return

SE_EventScript_ProfessorShowSinnohStarters::
	clearflag FLAG_HIDE_SANDGEM_TOWN_ROWANS_LAB_BALL_TURTWIG
	clearflag FLAG_HIDE_SANDGEM_TOWN_ROWANS_LAB_BALL_CHIMCHAR
	clearflag FLAG_HIDE_SANDGEM_TOWN_ROWANS_LAB_BALL_PIPLUP
	addobject LOCALID_ROWANS_LAB_TURTWIG_BALL
	addobject LOCALID_ROWANS_LAB_CHIMCHAR_BALL
	addobject LOCALID_ROWANS_LAB_PIPLUP_BALL
	return

SE_Text_RegionTicketReceived:
	.string "You received the REGION TICKET!$"

SE_Text_RegionTicketBagFull:
	.string "The REGION TICKET is ready, but\n"
	.string "your Bag is full. Make room, then\l"
	.string "ask a harbor sailor for it.$"

SE_Text_AskProfessor:
	.string "Would you like to go straight to\n"
	.string "that region's professor?$"

SE_Text_SpeakerBirch:
	.string "Birch$"

SE_Text_SpeakerOak:
	.string "Oak$"

SE_Text_SpeakerElm:
	.string "Elm$"

SE_Text_SpeakerRowan:
	.string "Rowan$"

SE_Text_ProfessorWelcomeKanto:
	.string "Welcome to Kanto, {PLAYER}.\n"
	.string "How would you like to challenge\l"
	.string "this region?$"

SE_Text_ProfessorWelcomeJohto:
	.string "Welcome to Johto, {PLAYER}.\n"
	.string "How would you like to challenge\l"
	.string "this region?$"

SE_Text_ProfessorWelcomeHoenn:
	.string "Welcome to Hoenn, {PLAYER}.\n"
	.string "How would you like to challenge\l"
	.string "this region?$"

SE_Text_ProfessorWelcomeSinnoh:
	.string "Welcome to Sinnoh, {PLAYER}.\n"
	.string "How would you like to challenge\l"
	.string "this region?$"

SE_Text_ProfessorPath:
	.string "Continue with your current party,\n"
	.string "or begin a new adventure?$"

SE_Text_ChoiceContinue:
	.string "Continue$"

SE_Text_ChoiceStartOver:
	.string "Start over$"

SE_Text_ProfessorStored:
	.string "Your items, trainer XP, and money\n"
	.string "will be stored, and boxed POKéMON\l"
	.string "locked until Champion.$"

SE_Text_ProfessorPartyByExperience:
	.string "We will give you POKéMON from your\n"
	.string "party based on experience.$"

SE_Text_ProfessorExperience:
	.string "How experienced are you?$"

SE_Text_ChoiceRookie:
	.string "Rookie (1-5)$"

SE_Text_ChoiceNovice:
	.string "Novice (1-5)$"

SE_Text_ChoiceAverage:
	.string "Average (1-5)$"

SE_Text_ChoiceExperienced:
	.string "Experienced (1-2)$"

SE_Text_ChoiceVeteran:
	.string "Veteran (1)$"

SE_Text_ChoiceExpert:
	.string "Expert (0)$"

SE_Text_ChoiceLegendary:
	.string "Legendary (0)$"

SE_Text_ProfessorLockExplain:
	.string "Trainers with this experience can\n"
	.string "lock in and be unable to change\l"
	.string "settings until Champion.$"

SE_Text_ProfessorLockAsk:
	.string "Would you like to take this\n"
	.string "challenge locked in?$"

SE_Text_ProfessorLockConfirm:
	.string "Are you sure? You won't be able to\n"
	.string "change your mind until Champion.$"

SE_Text_ProfessorOfferStarter:
	.string "Choose a starter for this region.$"

SE_Text_ProfessorGoodLuck:
	.string "Good luck!$"
