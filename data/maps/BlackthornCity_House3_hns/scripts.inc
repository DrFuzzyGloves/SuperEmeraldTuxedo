BlackthornCity_House3_hns_MapScripts::
	.byte 0


BlackthornCity_MoveDeletersHouse_Text_ICanMakeMonForgetMove::
	.string "Uh…\n"
	.string "Oh, yes, I'm the move DELETER.\p"
	.string "I can make Pokémon forget their moves.\p"
	.string "Would you like me to do that?$"

SE_J_BlackthornCity_House3_hns_BlackthornCity_MoveDeletersHouse_EventScript_MoveDeleter::
	lockall
	faceplayer
	msgbox BlackthornCity_MoveDeletersHouse_Text_ICanMakeMonForgetMove, MSGBOX_YESNO
	switch VAR_RESULT
	case YES, LilycoveCity_MoveDeletersHouse_EventScript_ChooseMonAndMoveToForget
	case NO, LilycoveCity_MoveDeletersHouse_EventScript_ComeAgain
	releaseall
	end

BlackthornCity_MoveRelearnersHouse_Text_ImTheMoveTutor::
	.string "I'm the move TUTOR.\p"
	.string "I teach Egg Moves to Pokémon that\n"
	.string "can learn them by breeding.\p"
	.string "One HEART SCALE per move.$"

SE_J_BlackthornCity_House3_hns_BlackthornCity_MoveRelearnersHouse_EventScript_MoveRelearner::
	lockall
	faceplayer
	goto_if_set FLAG_TEMP_1, FallarborTown_MoveRelearnersHouse_EventScript_AskTeachMove
	msgbox BlackthornCity_MoveRelearnersHouse_Text_ImTheMoveTutor, MSGBOX_DEFAULT
	setflag FLAG_TEMP_1
	goto FallarborTown_MoveRelearnersHouse_EventScript_AskTeachMove
	end
