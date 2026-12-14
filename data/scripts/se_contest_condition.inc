SE_EventScript_ContestConditionReset::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox SE_Text_ContestConditionOffer, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SE_EventScript_ContestConditionEnd
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, SE_EventScript_ContestConditionEnd
	bufferpartymonnick STR_VAR_1, VAR_0x8004
	msgbox SE_Text_ContestConditionConfirm, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SE_EventScript_ContestConditionEnd
	specialvar VAR_RESULT, SE_ResetContestCondition
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_ContestConditionEgg
	msgbox SE_Text_ContestConditionDone
SE_EventScript_ContestConditionEnd:
	release
	end

SE_EventScript_ContestConditionEgg:
	msgbox SE_Text_ContestConditionEgg
	goto SE_EventScript_ContestConditionEnd

SE_Text_ContestConditionOffer:
	.string "Has your Pokémon had its fill of\n"
	.string "Pokéblocks? I can give it a fresh\l"
	.string "start. Shall I help?$"

SE_Text_ContestConditionConfirm:
	.string "Reset {STR_VAR_1}'s five Contest\n"
	.string "stats and Sheen to zero?\p"
	.string "Its Ribbons will be kept.$"

SE_Text_ContestConditionDone:
	.string "{STR_VAR_1} can start over with\n"
	.string "a fresh batch of Pokéblocks.$"

SE_Text_ContestConditionEgg:
	.string "Come back when that Egg hatches.$"
