@ - KKKK19 - Shared pre-battle script
@ - KKKK18 - Single or double choice
@ Gym leaders, Elite Four, and champions choose 3v3 single or 4v4 double.
@ Rivals and team leaders skip this and match the player's party size.
EventScript_BossRosterFormatAsk::
	callnative BossRoster_ShouldAskFormat
	goto_if_eq VAR_RESULT, FALSE, EventScript_BossRosterFormatAsk_Return

EventScript_BossRosterFormatAsk_Menu::
	message Text_BossRoster_ChooseFormat
	waitmessage
	dynmultipush Text_BossRoster_Single, 0
	dynmultipush Text_BossRoster_Double, 1
	dynmultistack 0, 0, FALSE, 2, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq EventScript_BossRosterFormatAsk_Cancel
	copyvar VAR_0x8009, VAR_RESULT
	callnative BossRoster_PrepareFormatChoice
	compare VAR_RESULT, 0
	goto_if_eq EventScript_BossRosterFormatAsk_NeedTwo
	compare VAR_RESULT, 2
	goto_if_eq EventScript_BossRosterFormatAsk_Ready
	@ - KKKK16 - Choose the party members that fight
	callnative Special_ChooseBossRosterParty
	waitstate
	compare VAR_0x8004, 6
	goto_if_ge EventScript_BossRosterFormatAsk_Menu

EventScript_BossRosterFormatAsk_Ready::
	callnative Special_ArmBossRosterBattle
	callnative BossRoster_ApplyChosenFormat
	closemessage
EventScript_BossRosterFormatAsk_Return::
	return

EventScript_BossRosterFormatAsk_NeedTwo::
	msgbox Text_BossRoster_NeedTwoMons, MSGBOX_DEFAULT
	goto EventScript_BossRosterFormatAsk_Menu

EventScript_BossRosterFormatAsk_Cancel::
	callnative BossRoster_ClearBattleFormat
	release
	end

Text_BossRoster_ChooseFormat:
	.string "How would you like to battle?$"

Text_BossRoster_Single:
	.string "Single$"

Text_BossRoster_Double:
	.string "Double$"

Text_BossRoster_NeedTwoMons:
	.string "You need at least two Pokémon\n"
	.string "for a double battle.$"
