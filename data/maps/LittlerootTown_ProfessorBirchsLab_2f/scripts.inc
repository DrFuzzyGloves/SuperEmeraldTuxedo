LittlerootTown_ProfessorBirchsLab_2f_MapScripts::
	.byte 0

LittlerootTown_ProfessorBirchsLab_2f_EventScript_PC::
    lockall
    goto EventScript_PC
    end

@ - TTTT9 - Legend Hunt - Birch lab researcher
LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendResearcher::
    lockall
    faceplayer
    callnative Special_LegendHunt_CurrentRegionReady
    goto_if_eq VAR_RESULT, FALSE, LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_NotChampion
    callnative Special_LegendHunt_HasActive
    goto_if_eq VAR_RESULT, TRUE, LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_Already
    msgbox Text_LegendHunt_Offer, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_End
    goto LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_Roll

LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_NotChampion::
    msgbox Text_LegendHunt_NotChampion, MSGBOX_DEFAULT
    releaseall
    end

LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_Already::
    callnative Special_LegendHunt_BufferActive
    msgbox Text_LegendHunt_Already, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_End
    goto LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_Roll

LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_Roll::
    callnative Special_LegendHunt_RollOptions
    goto_if_eq VAR_RESULT, 0, LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_None
    goto_if_eq VAR_RESULT, 1, LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_One
    msgbox Text_LegendHunt_Two, MSGBOX_DEFAULT
    callnative Special_LegendHunt_BufferChoices
    dynmultipush gStringVar1, 0
    dynmultipush gStringVar2, 1
    dynmultistack 0, 0, FALSE, 2, FALSE, 0, DYN_MULTICHOICE_CB_NONE
    goto_if_eq VAR_RESULT, 0, LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_PickFirst
    goto_if_eq VAR_RESULT, 1, LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_PickSecond
    goto LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_End

LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_One::
    msgbox Text_LegendHunt_One, MSGBOX_DEFAULT
    dynmultipush gStringVar1, 0
    dynmultistack 0, 0, FALSE, 2, FALSE, 0, DYN_MULTICHOICE_CB_NONE
    goto_if_eq VAR_RESULT, 0, LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_PickFirst
    goto LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_End

LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_PickFirst::
    setvar VAR_0x8004, 0
    goto LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_Begin

LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_PickSecond::
    setvar VAR_0x8004, 1
    goto LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_Begin

LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_Begin::
    callnative Special_LegendHunt_Begin
    msgbox Text_LegendHunt_Accepted, MSGBOX_DEFAULT
    goto LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_End

LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_None::
    msgbox Text_LegendHunt_None, MSGBOX_DEFAULT
    goto LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_End

LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_End::
    goto_if_unset FLAG_SYS_GAME_CLEAR, LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_Release
    goto_if_set FLAG_REGISTERED_RESEARCHER_IAN, LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_Release
    msgbox Text_LegendHunt_OfferCall, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_Release
    callnative Special_LegendHunt_RegisterIan
    msgbox Text_LegendHunt_CallRegistered, MSGBOX_DEFAULT
    goto LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_Release

LittlerootTown_ProfessorBirchsLab_2f_EventScript_LegendHunt_Release::
    releaseall
    end



@ - RRRR5 - Birch Lab 2F ResetMachine script
LittlerootTown_ProfessorBirchsLab_2f_EventScript_ResetMachine::
    lockall
    callnative Special_SetResetStartCurrentRegion
    goto_if_unset FLAG_SYS_GAME_CLEAR, LittlerootTown_ProfessorBirchsLab_2f_EventScript_ResetMachineOffline
    msgbox Text_Terminal_Init, MSGBOX_DEFAULT
    dynmultipush Text_Menu_Reset, 0
    dynmultipush Text_Menu_ResetPlus, 1
    dynmultistack 0, 0, FALSE, 4, FALSE, 0, DYN_MULTICHOICE_CB_NONE
    
    compare VAR_RESULT, 0
    goto_if_eq EventScript_ResetStandard
    
    compare VAR_RESULT, 1
    goto_if_eq EventScript_ResetPlus
    
    releaseall
    end

LittlerootTown_ProfessorBirchsLab_2f_EventScript_ResetMachineOffline::
    msgbox Text_Terminal_Offline, MSGBOX_DEFAULT
    releaseall
    end


EventScript_ResetStandard::
    msgbox Text_Terminal_ResetStandardDesc, MSGBOX_YESNO
    compare VAR_RESULT, YES
    goto_if_eq EventScript_ResetStandard_CheckDaycare
    releaseall
    end

EventScript_ResetStandard_CheckDaycare::
    setvar VAR_TEMP_5, 0
    goto EventScript_Reset_HandleDaycare

EventScript_ResetStandard_Warp::
    callnative Special_MarkResetStandardRun
    setvar VAR_TEMP_4, 0
    goto EventScript_ExecuteWarp


EventScript_ResetPlus::
    msgbox Text_Terminal_ResetPlusDesc, MSGBOX_YESNO
    compare VAR_RESULT, YES
    goto_if_eq EventScript_ResetPlus_CheckDaycare
    releaseall
    end

EventScript_ResetPlus_CheckDaycare::
    setvar VAR_TEMP_5, 1
    goto EventScript_Reset_HandleDaycare

EventScript_Reset_HandleDaycare::
    callnative Special_DaycareHasMons
    compare VAR_RESULT, 0
    goto_if_eq EventScript_Reset_DaycareReady
    msgbox Text_Terminal_DaycarePrompt, MSGBOX_YESNO
    compare VAR_RESULT, YES
    goto_if_eq EventScript_Reset_MoveDaycare
    goto EventScript_Reset_DaycareDeclined

EventScript_Reset_MoveDaycare::
    callnative Special_MoveDaycareMonsToPc
    compare VAR_RESULT, 0
    goto_if_eq EventScript_Reset_DaycareNoRoom
    msgbox Text_Terminal_DaycareMoved, MSGBOX_DEFAULT
    goto EventScript_Reset_DaycareReady

EventScript_Reset_DaycareReady::
    callnative Special_ClearDaycare
    compare VAR_TEMP_5, 1
    goto_if_eq EventScript_ResetPlus_Begin
    goto EventScript_ResetStandard_Warp

EventScript_Reset_DaycareDeclined::
    msgbox Text_Terminal_DaycareDeclined, MSGBOX_DEFAULT
    releaseall
    end

EventScript_Reset_DaycareNoRoom::
    msgbox Text_Terminal_DaycareNoRoom, MSGBOX_DEFAULT
    releaseall
    end

@ - RRRR8 - Set the difficulty aside
EventScript_ResetPlus_Begin::
    callnative Special_SnapshotResetDifficulty
    setvar VAR_TEMP_3, 0
    goto EventScript_ResetPlusDifficulty


EventScript_ResetPlusDifficulty::
    msgbox Text_Terminal_SelectDifficulty, MSGBOX_DEFAULT
    @ Passing the PARTY SIZE as the value
    dynmultipush Text_Diff_Standard, 5
    dynmultipush Text_Diff_Experienced, 2
    dynmultipush Text_Diff_Veteran, 1
    dynmultipush Text_Diff_Expert, 0
    dynmultistack 0, 0, FALSE, 4, FALSE, 0, DYN_MULTICHOICE_CB_NONE

    copyvar VAR_TEMP_1, VAR_RESULT

    compare VAR_TEMP_1, 5
    goto_if_eq EventScript_LogDifficulty
    compare VAR_TEMP_1, 2
    goto_if_eq EventScript_ResetPlus_AskLock
    compare VAR_TEMP_1, 1
    goto_if_eq EventScript_ResetPlus_AskLock
    compare VAR_TEMP_1, 0
    goto_if_eq EventScript_ResetPlus_AskLock
    goto EventScript_ResetPlus_Abort

EventScript_ResetPlus_AskLock::
    msgbox Text_Terminal_LockInDifficulty, MSGBOX_YESNO
    compare VAR_RESULT, YES
    goto_if_eq EventScript_ApplyLockIn

    setvar VAR_TEMP_3, 0
    msgbox Text_Terminal_DifficultyUnlocked, MSGBOX_DEFAULT
    goto EventScript_LogDifficulty

EventScript_ApplyLockIn::
    setvar VAR_TEMP_3, 1
    msgbox Text_Terminal_PathLocked, MSGBOX_DEFAULT
    goto EventScript_LogDifficulty

EventScript_LogDifficulty::
    @ Remember the difficulty. It is written to the save only after the party and PC checks pass.
    compare VAR_TEMP_1, 5
    call_if_eq SetDiff_Standard
    compare VAR_TEMP_1, 2
    call_if_eq SetDiff_Experienced
    compare VAR_TEMP_1, 1
    call_if_eq SetDiff_Veteran
    compare VAR_TEMP_1, 0
    call_if_eq SetDiff_Expert

    copyvar VAR_0x8005, VAR_TEMP_1
    copyvar VAR_0x8006, VAR_0x8005
    compare VAR_0x8005, 5
    call_if_eq EventScript_ResetPlus_StandardMin

    @ Expert keeps nobody, so there is no party screen.
    compare VAR_0x8005, 0
    goto_if_eq EventScript_ResetPlus_CheckSpace

    @ - RRRR9 - Choose carryover
    callnative Special_ChooseResetPlusParty
    waitstate
    compare VAR_0x8004, PARTY_SIZE
    goto_if_ge EventScript_ResetPlus_Abort
    goto EventScript_ResetPlus_CheckSpace

@ --- Difficulty Mapping Helpers ---
SetDiff_Standard:
    setvar VAR_TEMP_2, 3
    return

SetDiff_Experienced:
    setvar VAR_TEMP_2, 4
    return

SetDiff_Veteran:
    setvar VAR_TEMP_2, 5
    return

SetDiff_Expert:
    setvar VAR_TEMP_2, 6
    return

@ - RRRR6 - Room check
EventScript_ResetPlus_CheckSpace::
    callnative Special_ResetPlusHasRoom
    compare VAR_RESULT, 2
    goto_if_eq EventScript_ResetPlus_AlreadyStored
    compare VAR_RESULT, 0
    goto_if_eq EventScript_ResetPlus_NeedRoom

    compare VAR_TEMP_3, 1
    goto_if_eq EventScript_ResetPlus_LockFlag
    clearflag FLAG_DIFF_LOCKED
    goto EventScript_ResetPlus_SyncDifficulty

EventScript_ResetPlus_LockFlag::
    setflag FLAG_DIFF_LOCKED

EventScript_ResetPlus_SyncDifficulty::
    copyvar VAR_0x8004, VAR_TEMP_2
    callnative SyncDifficultyToSaveBlock

    compare VAR_0x8005, 0
    goto_if_eq EventScript_ExecuteExpertSweep
    callnative Special_ExecuteResetPlusRebirth
    goto EventScript_LockBoxAndWarp

EventScript_ResetPlus_StandardMin::
    setvar VAR_0x8006, 1
    return

@ - RRRR8 - Put the difficulty back
EventScript_ResetPlus_Abort::
    callnative Special_RestoreResetDifficulty
    msgbox Text_Terminal_ResetCancelled, MSGBOX_DEFAULT
    releaseall
    end

EventScript_ResetPlus_NeedRoom::
    callnative Special_RestoreResetDifficulty
    msgbox Text_Terminal_NeedBoxSpace, MSGBOX_DEFAULT
    releaseall
    end

EventScript_ResetPlus_AlreadyStored::
    callnative Special_RestoreResetDifficulty
    msgbox Text_Terminal_ArchivePending, MSGBOX_DEFAULT
    releaseall
    end


@ - RRRR11 - Expert sweep
EventScript_ExecuteExpertSweep::
    callnative Special_ExecuteExpertSweep
    msgbox Text_Terminal_ExpertAccepted, MSGBOX_DEFAULT
    goto EventScript_LockBoxAndWarp


@ - RRRR2 - Lock boxed Pokemon
EventScript_LockBoxAndWarp::
    callnative LockAllBoxedPokemon
    msgbox Text_Terminal_SystemsLocked, MSGBOX_DEFAULT
    setvar VAR_TEMP_4, 1
    goto EventScript_ExecuteWarp


@ - RRRR10 - Reset story flags
EventScript_ExecuteWarp::
    fadescreen FADE_TO_BLACK
    compare VAR_TEMP_4, 1
    call_if_eq EventScript_ResetPlus_StoreInventory
    callnative ResetPlusInitData
    callnative Special_GetResetStartRegion
    compare VAR_RESULT, REGION_KANTO
    goto_if_eq EventScript_ResetWarp_Kanto
    compare VAR_RESULT, REGION_JOHTO
    goto_if_eq EventScript_ResetWarp_Johto
    compare VAR_RESULT, REGION_SINNOH
    goto_if_eq EventScript_ResetWarp_Sinnoh
    callnative Special_GetPlayerGender
    compare VAR_RESULT, 0
    goto_if_eq EventScript_ResetWarp_Male
    warp MAP_LITTLEROOT_TOWN_MAYS_HOUSE_2F, 7, 1
    waitstate
    releaseall
    end

EventScript_ResetWarp_Kanto::
    warp MAP_PALLET_TOWN_PLAYERS_HOUSE_2F, 6, 6
    waitstate
    releaseall
    end

EventScript_ResetWarp_Johto::
    warp MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_2F_HNS, 9, 3
    waitstate
    releaseall
    end

EventScript_ResetWarp_Sinnoh::
    warp MAP_SANDGEM_TOWN_ROWANS_LAB_SINNOH, 6, 11
    waitstate
    releaseall
    end

@ - RRRR7 - Store inventory
EventScript_ResetPlus_StoreInventory::
    callnative Special_ArchiveResetPlusInventory
    return

EventScript_ResetWarp_Male::
    warp MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, 4, 4
    waitstate
    releaseall
    end


@ --- STRING DATA ---


Text_Terminal_Init:
    .string "The Reset Terminal lets you\n"
    .string "replay your journey.\p"
    .string "Reset keeps your Pokémon and items.\n"
    .string "Reset+ clones a few Pokémon.\p"
    .string "Items, money, and boxed Pokémon\n"
    .string "return after you become Champion.$"

Text_Terminal_Offline:
    .string "The Reset Terminal is offline.\n"
    .string "Become Champion to use it.$"


Text_Menu_Reset:
    .string "Reset (Pokémon and items)$"


Text_Menu_ResetPlus:
    .string "Reset+ (A few Pokémon only)$"


Text_Terminal_ResetStandardDesc:
    .string "Reset Protocol will simulate the\n"
    .string "journey over again.\p"
    .string "You will retain your current party,\n"
    .string "items, and funds.\p"
    .string "Proceed with Reset?$"


Text_Terminal_ResetPlusDesc:
    .string "Reset+ Protocol will strip your items,\n"
    .string "funds, and lock PC access.\p"
    .string "You will simulate the journey with a\n"
    .string "limited team.\p"
    .string "Proceed with Reset+?$"


Text_Terminal_SelectDifficulty:
    .string "Select your Experience Level.$"


Text_Diff_Standard:
    .string "Standard (Up to 5)$"


Text_Diff_Experienced:
    .string "Experienced (Keep 2)$"


Text_Diff_Veteran:
    .string "Veteran (Keep 1)$"


Text_Diff_Expert:
    .string "Expert (Keep 0)$"


Text_Terminal_LockInDifficulty:
    .string "This difficulty can be locked in.\n"
    .string "A locked path cannot be changed later.\p"
    .string "Lock in this difficulty?$"


Text_Terminal_DifficultyUnlocked:
    .string "Difficulty set.\n"
    .string "You can change it later.$"


Text_Terminal_ExpertAccepted:
    .string "Expert Protocol accepted.\n"
    .string "All party members archived.$"


Text_Terminal_SystemsLocked:
    .string "PC Systems Locked.\n"
    .string "Initiating memory wipe...$"

Text_Terminal_PathLocked:
    .string "Path locked.\n"
    .string "Protocol updated.$"

Text_Terminal_DaycarePrompt:
    .string "The Day Care is still holding Pokémon.\n"
    .string "Send them to the PC?\p"
    .string "The Day Care will be emptied.\n"
    .string "A waiting Egg will not be kept.$"

Text_Terminal_DaycareMoved:
    .string "The Pokémon were sent to the PC.$"

Text_Terminal_DaycareDeclined:
    .string "Reset cancelled.\n"
    .string "The Day Care was left as it is.$"

Text_Terminal_DaycareNoRoom:
    .string "The PC does not have room for the\n"
    .string "Day Care Pokémon.\p"
    .string "Make space, then try again.$"

Text_Terminal_ResetCancelled:
    .string "Reset+ cancelled.\n"
    .string "No changes were made.$"

Text_Terminal_NeedBoxSpace:
    .string "The PC does not have room for\n"
    .string "your party.\p"
    .string "Make space in your boxes,\n"
    .string "then try again.$"

Text_Terminal_ArchivePending:
    .string "Stored items from a previous\n"
    .string "Reset+ are still waiting.\p"
    .string "Clear the Pokémon League to\n"
    .string "recover them first.$"

Text_LegendHunt_NotChampion:
    .string "I'm working on research that\n"
    .string "needs very strong Trainers.$"

Text_LegendHunt_Offer:
    .string "Welcome, Champion.\n"
    .string "The professor said you qualify.\p"
    .string "We're studying strange events\n"
    .string "tied to powerful Pokémon.\p"
    .string "Will you help?$"

Text_LegendHunt_Already:
    .string "You're already tracking\n"
    .string "{STR_VAR_1}.\p"
    .string "Search at\n"
    .string "{STR_VAR_2}.\p"
    .string "Look for a different lead?$"

Text_LegendHunt_Two:
    .string "Two reports came in.\p"
    .string "{STR_VAR_1} was seen at\n"
    .string "{STR_VAR_2}.\p"
    .string "{STR_VAR_3}$"

Text_LegendHunt_One:
    .string "One report came in.\p"
    .string "{STR_VAR_1} was seen at\n"
    .string "{STR_VAR_2}.$"

Text_LegendHunt_None:
    .string "There are no occurrences\n"
    .string "to research right now.$"

Text_LegendHunt_Accepted:
    .string "Keep an eye out for\n"
    .string "{STR_VAR_1}.\p"
    .string "Search at\n"
    .string "{STR_VAR_2}.$"

Text_LegendHunt_OfferCall:
    .string "Should I register my number\n"
    .string "in your POKéNAV?$"

Text_LegendHunt_CallRegistered:
    .string "Registered Researcher Ian.\n"
    .string "Call if you lose the trail.$"

