NewBarkTown_PlayersHouse_1F_hns_MapScripts::
	.byte 0

NewBarkTown_PlayersHouse_1F_Text_MomHurryUpElmIsWaiting::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Woman:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, hello! Are you a friend\n"
	.string "of my son's?\p"
	.string "He left to travel all over Johto\n"
	.string "with the Pokémon Prof. Elm gave him.\p"
	.string "If you see him, tell him his mom\n"
	.string "says to eat properly!$"

SE_J_NewBarkTown_PlayersHouse_1F_hns_NewBarkTown_PlayersHouse_1F_EventScript_Mom::
	goto_if_eq VAR_SE_ORO_STATE, 0, SE_NewBarkMom_OroOutside_Script
	msgbox NewBarkTown_PlayersHouse_1F_Text_MomHurryUpElmIsWaiting, MSGBOX_NPC
	end

SE_NewBarkMom_OroOutside_Script::
	msgbox SE_NewBarkMom_OroOutside_Text, MSGBOX_NPC
	end

SE_NewBarkMom_OroOutside_Text::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Woman:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, hello! You must be the\n"
	.string "trainer from Hoenn!\p"
	.string "My son Gold is right outside.\n"
	.string "He's been dying to battle you!$"
