FourIsland_LoreleisHouse_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FourIsland_LoreleisHouse_OnTransition
	.byte 0

FourIsland_LoreleisHouse_OnTransition::
	special UpdateLoreleiDollCollection
	end

FourIsland_LoreleisHouse_EventScript_Lorelei::
	lock
	faceplayer
	@ Team activity off: keep Lorelei's pre-return dialogue. See team_activity_calls.txt.
	@ goto_if_ge VAR_SE_ROCKET_QUEST, 7, FourIsland_LoreleisHouse_EventScript_LoreleiAfterGiovanni
	@ goto_if_eq VAR_SE_ROCKET_QUEST, 6, FourIsland_LoreleisHouse_EventScript_LoreleiAfterProton
	@ goto_if_eq VAR_SE_ROCKET_QUEST, 5, FourIsland_LoreleisHouse_EventScript_LoreleiRocketsBack
	goto_if_set FLAG_TALKED_TO_LORELEI_AFTER_WAREHOUSE, FourIsland_LoreleisHouse_EventScript_Lorelei3
	goto_if_set FLAG_DEFEATED_ROCKETS_IN_WAREHOUSE, FourIsland_LoreleisHouse_EventScript_Lorelei2
	msgbox FourIsland_LoreleisHouse_Text_IfAnythingWereToHappenToIsland
	release
	end

FourIsland_LoreleisHouse_EventScript_Lorelei2::
	setflag FLAG_TALKED_TO_LORELEI_AFTER_WAREHOUSE
	msgbox FourIsland_LoreleisHouse_Text_RocketIsGone
	release
	end

FourIsland_LoreleisHouse_EventScript_Lorelei3::
	msgbox FourIsland_LoreleisHouse_Text_WillDoWhatICanHereAndNow
	release
	end

FourIsland_LoreleisHouse_EventScript_LoreleiRocketsBack::
	msgbox FourIsland_LoreleisHouse_Text_RocketsAtWarehouse
	release
	end

FourIsland_LoreleisHouse_EventScript_LoreleiAfterProton::
	msgbox FourIsland_LoreleisHouse_Text_AfterProton
	release
	end

@ Super Emerald: after the Rocket quest Lorelei offers a battle with her Sevii team (Alolan ice
@ Pokémon and her classics), different from her PWT team.
FourIsland_LoreleisHouse_EventScript_LoreleiAfterGiovanni::
	goto_if_defeated TRAINER_LORELEI_HOUSE, FourIsland_LoreleisHouse_EventScript_LoreleiAfterBattle
	msgbox FourIsland_LoreleisHouse_Text_AfterGiovanni
	msgbox FourIsland_LoreleisHouse_Text_LoreleiAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FourIsland_LoreleisHouse_EventScript_LoreleiDecline
	msgbox FourIsland_LoreleisHouse_Text_LoreleiIntro
	closemessage
	trainerbattle_no_intro TRAINER_LORELEI_HOUSE, FourIsland_LoreleisHouse_Text_LoreleiDefeat
	msgbox FourIsland_LoreleisHouse_Text_LoreleiPostBattle
	release
	end

FourIsland_LoreleisHouse_EventScript_LoreleiDecline::
	msgbox FourIsland_LoreleisHouse_Text_LoreleiDecline
	release
	end

FourIsland_LoreleisHouse_EventScript_LoreleiAfterBattle::
	msgbox FourIsland_LoreleisHouse_Text_LoreleiAfterBattle
	release
	end

FourIsland_LoreleisHouse_EventScript_Doll::
	lock
	msgbox FourIsland_LoreleisHouse_Text_StuffedMonDollsGalore
	release
	end

FourIsland_LoreleisHouse_Text_IfAnythingWereToHappenToIsland::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lorelei:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Welcome to Four Island.\p"
	.string "I left the Elite Four so I could\n"
	.string "look after the island where I was\l"
	.string "born.\p"
	.string "It's quiet here. I like it that way.$"

FourIsland_LoreleisHouse_Text_RocketIsGone::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lorelei:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Welcome to Four Island.\p"
	.string "Team Rocket used to cause trouble\n"
	.string "out here. The islands have been\l"
	.string "quieter since they left.\p"
	.string "I grew up here. Even now, I like to\n"
	.string "stay close to home.$"

FourIsland_LoreleisHouse_Text_WillDoWhatICanHereAndNow::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lorelei:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Being home lets me keep an\n"
	.string "eye on the islands.\p"
	.string "I don't know what the future holds,\n"
	.string "but I'll do what I can here and now.$"

FourIsland_LoreleisHouse_Text_RocketsAtWarehouse::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lorelei:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The fishermen say TEAM\n"
	.string "Rocket is back in the old warehouse\l"
	.string "on Five Island.\p"
	.string "I thought we were rid of them…\p"
	.string "If you're going there, be careful.$"

FourIsland_LoreleisHouse_Text_AfterProton::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lorelei:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The warehouse is quiet again.\p"
	.string "Celio says the crates were meant\n"
	.string "for Giovanni in Celadon.\p"
	.string "I'll keep watch here while you head\n"
	.string "back to Kanto.$"

FourIsland_LoreleisHouse_Text_AfterGiovanni::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lorelei:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I heard about Giovanni.\p"
	.string "The children can play in the meadow\n"
	.string "again without anyone watching over\l"
	.string "them. Thank you.$"

FourIsland_LoreleisHouse_Text_StuffedMonDollsGalore::
	.string "Stuffed Pokémon dolls galore!$"


FourIsland_LoreleisHouse_Text_LoreleiAsk::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lorelei:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The islands have changed.\n"
	.string "Alolan Pokémon live here now.\p"
	.string "I raised a new team with them.\n"
	.string "Would you like to battle it?$"

FourIsland_LoreleisHouse_Text_LoreleiIntro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lorelei:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} No one can best me\n"
	.string "when it comes to icy Pokémon.\p"
	.string "Not even on my own island.\n"
	.string "Freezing moves are powerful!$"

FourIsland_LoreleisHouse_Text_LoreleiDecline::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lorelei:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Come back anytime.\n"
	.string "My team will be waiting.$"

FourIsland_LoreleisHouse_Text_LoreleiDefeat::
	.string "You're better than I thought!$"

FourIsland_LoreleisHouse_Text_LoreleiPostBattle::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lorelei:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} My Alolan Ninetales\n"
	.string "was born on this island.\p"
	.string "The Sevii Islands and Alola have\n"
	.string "become close friends.\p"
	.string "Thank you for the battle. Look after\n"
	.string "Four Island for me, too.$"

FourIsland_LoreleisHouse_Text_LoreleiAfterBattle::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lorelei:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} It's quiet again.\n"
	.string "Just me, my Pokémon and my dolls.$"
