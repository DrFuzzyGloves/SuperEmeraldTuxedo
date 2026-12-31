@ Gym leaders give a random unowned TM of their type.
@ VAR_0x8004 = region, VAR_0x8005 = leader type.
@ VAR_RESULT is TRUE when the reward was given.

Common_EventScript_TryGiveGymLeaderTM::
	special Special_ChooseGymLeaderTM
	goto_if_eq VAR_0x8006, ITEM_NONE, Common_EventScript_GymLeaderTMMoney
	checkitemspace VAR_0x8006, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_GymLeaderTMNoRoom
	giveitem VAR_0x8006
	setvar VAR_RESULT, TRUE
	return

Common_EventScript_GymLeaderTMMoney::
	special Special_GiveGymLeaderTMMoney
	goto_if_eq VAR_0x8008, TRUE, Common_EventScript_GymLeaderTMMoneyNoType
	msgbox Common_Text_GymLeaderTMMoney, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

Common_EventScript_GymLeaderTMMoneyNoType::
	msgbox Common_Text_GymLeaderTMMoneyNoType, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

Common_EventScript_GymLeaderTMNoRoom::
	setvar VAR_RESULT, FALSE
	return

Common_Text_GymLeaderTMMoney:
	.string "You already have every TM of that\n"
	.string "type from this tier.\p"
	.string "Please take ¥{STR_VAR_1} instead.$"

Common_Text_GymLeaderTMMoneyNoType:
	.string "There is no TM of that type in\n"
	.string "this tier.\p"
	.string "Please take ¥{STR_VAR_1} instead.$"
