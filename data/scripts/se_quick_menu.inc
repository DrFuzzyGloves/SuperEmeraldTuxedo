@ Super Emerald: L-button quick menu (Portable PC, Auto Run, Infinite Repel).
SE_EventScript_QuickMenu::
	lockall
	dynmultipush SE_Text_QuickMenuPC, 0
	goto_if_set FLAG_SE_AUTO_RUN, SE_EventScript_QuickMenuRunOn
	dynmultipush SE_Text_QuickMenuRunOff, 1
	goto SE_EventScript_QuickMenuRepel
SE_EventScript_QuickMenuRunOn::
	dynmultipush SE_Text_QuickMenuRunOn, 1
SE_EventScript_QuickMenuRepel::
	goto_if_set FLAG_SE_INFINITE_REPEL, SE_EventScript_QuickMenuRepelOn
	dynmultipush SE_Text_QuickMenuRepelOff, 2
	goto SE_EventScript_QuickMenuShow
SE_EventScript_QuickMenuRepelOn::
	dynmultipush SE_Text_QuickMenuRepelOn, 2
SE_EventScript_QuickMenuShow::
	special SE_CanQuickFly
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuickMenuShowList
	dynmultipush SE_Text_QuickMenuFly, 4
SE_EventScript_QuickMenuShowList::
	dynmultipush SE_Text_QuickMenuExit, 3
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_SE_QUICK_MENU
	switch VAR_RESULT
	case 0, SE_EventScript_QuickMenuPC
	case 1, SE_EventScript_QuickMenuToggleRun
	case 2, SE_EventScript_QuickMenuToggleRepel
	case 4, SE_EventScript_QuickMenuFly
	releaseall
	end

SE_EventScript_QuickMenuPC::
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

SE_EventScript_QuickMenuToggleRun::
	goto_if_set FLAG_SE_AUTO_RUN, SE_EventScript_QuickMenuRunDisable
	goto_if_unset FLAG_SYS_B_DASH, SE_EventScript_QuickMenuNoShoes
	setflag FLAG_SE_AUTO_RUN
	msgbox SE_Text_QuickMenuRunEnabled, MSGBOX_DEFAULT
	releaseall
	end
SE_EventScript_QuickMenuRunDisable::
	clearflag FLAG_SE_AUTO_RUN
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
