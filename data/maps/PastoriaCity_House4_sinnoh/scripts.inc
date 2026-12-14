PastoriaCity_House4_sinnoh_MapScripts::
	.byte 0


PastoriaCity_House4_EventScript_SNMoveRelearner::
	lockall
	faceplayer
	goto_if_set FLAG_TEMP_1, FallarborTown_MoveRelearnersHouse_EventScript_AskTeachMove
	msgbox PastoriaCity_House4_Text_SNIntro, MSGBOX_DEFAULT
	setflag FLAG_TEMP_1
	goto FallarborTown_MoveRelearnersHouse_EventScript_AskTeachMove
	end

PastoriaCity_House4_Text_SNIntro::
	.string "Everyone calls me the Pokémon Move\n"
	.string "Maniac. I prefer Move Tutor.\p"
	.string "I can teach your Pokémon an Egg Move\n"
	.string "it could learn by breeding.\p"
	.string "Bring me a HEART SCALE for each move.$"

PastoriaCity_House4_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox PastoriaCity_House4_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

PastoriaCity_House4_Text_PtNpc2_0::
	.string "I often go to Solaceon Town for my big\n"
	.string "brother.\p"
	.string "The newspaper there gives me Heart\n"
	.string "Scales for running errands.$"
