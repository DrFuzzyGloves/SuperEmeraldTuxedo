TwoIsland_House_Frlg_MapScripts::
	.byte 0

TwoIsland_House_EventScript_MoveManiac::
	lockall
	faceplayer
	goto_if_set FLAG_TEMP_1, FallarborTown_MoveRelearnersHouse_EventScript_AskTeachMove
	msgbox TwoIsland_House_Text_MoveManiac
	setflag FLAG_TEMP_1
	goto FallarborTown_MoveRelearnersHouse_EventScript_AskTeachMove
	end

TwoIsland_House_Text_MoveManiac:
	.string "I'm the Pokémon move MANIAC.\p"
	.string "I teach Egg Moves to Pokémon that\n"
	.string "can learn them by breeding.\p"
	.string "Bring me one HEART SCALE per move.$"
