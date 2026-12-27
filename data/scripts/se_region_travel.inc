@ Region Ticket, professor sailing, and the lab challenge.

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

SE_EventScript_ProfessorChallenge::
	lockall
	setvar VAR_SE_PROFESSOR_PROMPT, 0
	msgbox SE_Text_ProfessorChallenge, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_ProfessorChallengeNo
	msgbox SE_Text_ProfessorPath, MSGBOX_DEFAULT
	dynmultipush SE_Text_ChoiceContinue, 0
	dynmultipush SE_Text_ChoiceStartOver, 1
	dynmultistack 0, 0, FALSE, 2, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 0, SE_EventScript_ProfessorContinue
	goto_if_eq VAR_RESULT, 1, SE_EventScript_ProfessorStartOver
	goto SE_EventScript_ProfessorChallengeNo

SE_EventScript_ProfessorChallengeNo::
	clearflag FLAG_SE_PROFESSOR_CHALLENGE
	releaseall
	end

SE_EventScript_ProfessorContinue::
	setflag FLAG_SE_OBEY_HIGHEST_BADGES
	clearflag FLAG_SE_PROFESSOR_CHALLENGE
	msgbox SE_Text_ProfessorBestOfLuck, MSGBOX_DEFAULT
	releaseall
	end

SE_EventScript_ProfessorStartOver::
	callnative Special_DaycareHasMons
	compare VAR_RESULT, 0
	goto_if_eq SE_EventScript_ProfessorStartOverDaycareReady
	msgbox Text_Terminal_DaycarePrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_ProfessorStartOverCancel
	callnative Special_MoveDaycareMonsToPc
	compare VAR_RESULT, 0
	goto_if_eq SE_EventScript_ProfessorStartOverNoRoom
	msgbox Text_Terminal_DaycareMoved, MSGBOX_DEFAULT
SE_EventScript_ProfessorStartOverDaycareReady::
	callnative Special_ClearDaycare
	msgbox SE_Text_ProfessorExperience, MSGBOX_DEFAULT
	dynmultipush SE_Text_ChoiceRookie, 1
	dynmultipush SE_Text_ChoiceNovice, 2
	dynmultipush SE_Text_ChoiceAverage, 3
	dynmultipush SE_Text_ChoiceExperienced, 4
	dynmultipush SE_Text_ChoiceVeteran, 5
	dynmultipush SE_Text_ChoiceExpert, 6
	dynmultipush SE_Text_ChoiceLegendary, 7
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, SE_EventScript_ProfessorStartOverCancel
	copyvar VAR_TEMP_2, VAR_RESULT
	setvar VAR_TEMP_3, 0
	goto_if_lt VAR_TEMP_2, 4, SE_EventScript_ProfessorStartOverCarry
	msgbox Text_Terminal_LockInDifficulty, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_ProfessorStartOverCarry
	msgbox Text_Terminal_PathLocked, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_ProfessorStartOverCarry
	setvar VAR_TEMP_3, 1

SE_EventScript_ProfessorStartOverCarry::
	copyvar VAR_0x8004, VAR_TEMP_2
	callnative Special_ApplyDifficultyPreset
	call SE_EventScript_ProfessorCarryLimit
	compare VAR_0x8005, 0
	goto_if_eq SE_EventScript_ProfessorStartOverRoom
	callnative Special_ChooseResetPlusParty
	waitstate
	compare VAR_0x8004, PARTY_SIZE
	goto_if_ge SE_EventScript_ProfessorStartOverCancel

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

SE_EventScript_ProfessorStartOverSweep::
	callnative Special_ExecuteExpertSweep

SE_EventScript_ProfessorStartOverReset::
	callnative LockAllBoxedPokemon
	callnative Special_ArchiveResetPlusInventory
	special GetPlayerStartRegion
	copyvar VAR_0x8004, VAR_RESULT
	callnative Special_BeginProfessorStartOver
	callnative ResetPlusInitData
	copyvar VAR_0x8004, VAR_TEMP_2
	callnative Special_ApplyDifficultyPreset
	compare VAR_TEMP_3, 1
	call_if_eq SE_EventScript_ProfessorStartOverLock
	callnative Special_FinishProfessorStartOver
	msgbox SE_Text_ProfessorStarter, MSGBOX_DEFAULT
	releaseall
	end

SE_EventScript_ProfessorStartOverLock::
	setflag FLAG_DIFF_LOCKED
	callnative LockDifficulty
	return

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

SE_EventScript_ProfessorStartOverCancel::
	msgbox SE_Text_ProfessorStartOverCancel, MSGBOX_DEFAULT
	releaseall
	end

SE_EventScript_ProfessorStartOverNoRoom::
	msgbox Text_Terminal_NeedBoxSpace, MSGBOX_DEFAULT
	releaseall
	end

SE_EventScript_ProfessorStartOverPending::
	msgbox Text_Terminal_ArchivePending, MSGBOX_DEFAULT
	releaseall
	end

SE_Text_RegionTicketReceived:
	.string "You received the REGION TICKET!$"

SE_Text_RegionTicketBagFull:
	.string "The REGION TICKET is ready, but\n"
	.string "your Bag is full. Make room, then\l"
	.string "ask a harbor sailor for it.$"

SE_Text_AskProfessor:
	.string "Would you like to go straight to\n"
	.string "that region's professor?$"

SE_Text_ProfessorChallenge:
	.string "Would you like to challenge this\n"
	.string "region?$"

SE_Text_ProfessorPath:
	.string "Continue with your current party,\n"
	.string "or begin a new adventure?$"

SE_Text_ChoiceContinue:
	.string "Continue$"

SE_Text_ChoiceStartOver:
	.string "Start over$"

SE_Text_ProfessorBestOfLuck:
	.string "Best of luck!$"

SE_Text_ProfessorExperience:
	.string "How experienced are you?$"

SE_Text_ChoiceRookie:
	.string "Rookie$"

SE_Text_ChoiceNovice:
	.string "Novice$"

SE_Text_ChoiceAverage:
	.string "Average$"

SE_Text_ChoiceExperienced:
	.string "Experienced$"

SE_Text_ChoiceVeteran:
	.string "Veteran$"

SE_Text_ChoiceExpert:
	.string "Expert$"

SE_Text_ChoiceLegendary:
	.string "Legendary$"

SE_Text_ProfessorStarter:
	.string "Your old items, money, and trainer\n"
	.string "XP are stored until you become\l"
	.string "Champion. Choose a starter.$"

SE_Text_ProfessorStartOverCancel:
	.string "Then we'll leave things as they are.$"
