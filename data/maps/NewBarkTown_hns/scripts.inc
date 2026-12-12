NewBarkTown_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SE_EventScript_OroNewBarkOnTransition
	.byte 0

NewBarkTown_Text_FatManState3::
	.string "Yo! Welcome to New Bark Town!\p"
	.string "I hear Prof. Elm discovered some\n"
	.string "new Pokémon.$"

SE_J_NewBarkTown_hns_NewBarkTown_EventScript_FatMan::
	msgbox NewBarkTown_Text_FatManState3, MSGBOX_NPC
	end

NewBarkTown_Text_LassState5::
	.string "You came all the way from Hoenn?\n"
	.string "Your family must miss you!$"

SE_J_NewBarkTown_hns_NewBarkTown_EventScript_Lass::
	msgbox NewBarkTown_Text_LassState5, MSGBOX_NPC
	end

NewBarkTown_EventScript_Wooper::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WOOPER, CRY_MODE_NORMAL
	msgbox NewBarkTown_Text_Wooper, MSGBOX_DEFAULT
	waitmoncry
	release
	end

NewBarkTown_Text_Wooper::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Wooper:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Woooooop.$"

NewBarkTown_EventScript_TownSign::
	msgbox NewBarkTown_Text_Sign, MSGBOX_SIGN
	closemessage
	end

NewBarkTown_Text_Sign::
	.string "New Bark Town\p"
	.string "The Town Where the Winds of\n"
	.string "a New Beginning Blow$"

NewBarkTown_EventScript_Door::
	msgbox NewBarkTown_Text_Door, MSGBOX_SIGN
	end

NewBarkTown_Text_Door::
	.string "The door is locked.$"

NewBarkTown_EventScript_PlayersHouseMailbox::
	msgbox NewBarkTown_Text_PlayersHouse, MSGBOX_SIGN
	end

NewBarkTown_Text_PlayersHouse::
	.string "Gold's HOUSE$"

NewBarkTown_EventScript_ElmsHouseMailbox::
	msgbox NewBarkTown_Text_ElmsHouse, MSGBOX_SIGN
	end

NewBarkTown_Text_ElmsHouse::
	.string "Prof. Elm's HOUSE$"

NewBarkTown_EventScript_LabSign::
	msgbox NewBarkTown_Text_LabSign, MSGBOX_SIGN
	end

NewBarkTown_Text_LabSign::
	.string "Prof. Elm's LAB$"
