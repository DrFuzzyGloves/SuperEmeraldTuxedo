@ Super Emerald: L-button quick menu (Portable PC, Auto Run, Infinite Repel).
SE_EventScript_QuickMenu::
	lockall
	dynmultipush SE_Text_QuickMenuPC, SE_QUICK_MENU_PC
	special SE_IsAutoRunEnabled
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_QuickMenuRunOn
	dynmultipush SE_Text_QuickMenuRunOff, SE_QUICK_MENU_RUN
	goto SE_EventScript_QuickMenuRepel
SE_EventScript_QuickMenuRunOn::
	dynmultipush SE_Text_QuickMenuRunOn, SE_QUICK_MENU_RUN
SE_EventScript_QuickMenuRepel::
	goto_if_set FLAG_SE_INFINITE_REPEL, SE_EventScript_QuickMenuRepelOn
	dynmultipush SE_Text_QuickMenuRepelOff, SE_QUICK_MENU_REPEL
	goto SE_EventScript_QuickMenuShow
SE_EventScript_QuickMenuRepelOn::
	dynmultipush SE_Text_QuickMenuRepelOn, SE_QUICK_MENU_REPEL
SE_EventScript_QuickMenuShow::
	special SE_CanQuickFly
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuickMenuShowList
	dynmultipush SE_Text_QuickMenuFly, SE_QUICK_MENU_FLY
SE_EventScript_QuickMenuShowList::
	dynmultipush SE_Text_QuickMenuExit, SE_QUICK_MENU_EXIT
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_SE_QUICK_MENU
	switch VAR_RESULT
	case SE_QUICK_MENU_PC, SE_EventScript_QuickMenuPC
	case SE_QUICK_MENU_RUN, SE_EventScript_QuickMenuToggleRun
	case SE_QUICK_MENU_REPEL, SE_EventScript_QuickMenuToggleRepel
	case SE_QUICK_MENU_FLY, SE_EventScript_QuickMenuFly
	releaseall
	end

SE_EventScript_QuickMenuPC::
	checkitem ITEM_PORTABLE_PC
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuickMenuNeedPC
	special SE_CanUsePortablePC
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuickMenuNoPC
	playse SE_PC_LOGIN
	special ShowPokemonStorageSystemPC
	releaseall
	end

SE_EventScript_QuickMenuFly::
	releaseall
	special SE_QuickFly
	end

SE_EventScript_QuickMenuNoPC::
	msgbox SE_Text_QuickMenuNoPC, MSGBOX_DEFAULT
	releaseall
	end

SE_EventScript_QuickMenuNeedPC::
	msgbox SE_Text_QuickMenuNeedPC, MSGBOX_DEFAULT
	releaseall
	end

SE_EventScript_QuickMenuToggleRun::
	special SE_IsAutoRunEnabled
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_QuickMenuRunDisable
	goto_if_unset FLAG_SYS_B_DASH, SE_EventScript_QuickMenuNoShoes
	special SE_EnableAutoRun
	msgbox SE_Text_QuickMenuRunEnabled, MSGBOX_DEFAULT
	releaseall
	end
SE_EventScript_QuickMenuRunDisable::
	special SE_DisableAutoRun
	msgbox SE_Text_QuickMenuRunDisabled, MSGBOX_DEFAULT
	releaseall
	end

SE_EventScript_QuickMenuNoShoes::
	msgbox SE_Text_QuickMenuNoShoes, MSGBOX_DEFAULT
	releaseall
	end

SE_EventScript_QuickMenuToggleRepel::
	goto_if_set FLAG_SE_INFINITE_REPEL, SE_EventScript_QuickMenuRepelDisable
	setflag FLAG_SE_INFINITE_REPEL
	msgbox SE_Text_QuickMenuRepelEnabled, MSGBOX_DEFAULT
	releaseall
	end
SE_EventScript_QuickMenuRepelDisable::
	clearflag FLAG_SE_INFINITE_REPEL
	msgbox SE_Text_QuickMenuRepelDisabled, MSGBOX_DEFAULT
	releaseall
	end

SE_Text_QuickMenuPC:
	.string "PC BOXES$"
SE_Text_QuickMenuRunOff:
	.string "AUTO RUN: OFF$"
SE_Text_QuickMenuRunOn:
	.string "AUTO RUN: ON$"
SE_Text_QuickMenuRepelOff:
	.string "INF. REPEL: OFF$"
SE_Text_QuickMenuRepelOn:
	.string "INF. REPEL: ON$"
SE_Text_QuickMenuFly:
	.string "FLY$"
SE_Text_QuickMenuExit:
	.string "EXIT$"
SE_Text_QuickMenuNoPC:
	.string "The PC can't be reached from here.$"
SE_Text_QuickMenuNeedPC:
	.string "You need the Portable PC\nto open the boxes from here.$"
SE_Text_QuickMenuRunEnabled:
	.string "Auto Run is on.\nHold B to walk.$"
SE_Text_QuickMenuRunDisabled:
	.string "Auto Run is off.\nHold B to run.$"
SE_Text_QuickMenuRepelEnabled:
	.string "Infinite Repel is on. Wild Pokémon\nweaker than your lead won't appear.$"
SE_Text_QuickMenuNoShoes:
	.string "You need Running Shoes to run.$"
SE_Text_QuickMenuRepelDisabled:
	.string "Infinite Repel is off.$"
