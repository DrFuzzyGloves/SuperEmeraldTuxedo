VermilionCity_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VermilionCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, VermilionCity_OnFrame
	.byte 0

VermilionCity_OnFrame::
	map_script_2 VAR_SE_KANTO_ARRIVAL, 1, SE_EventScript_VermilionOakArrivalCheck @ Super Emerald
	.2byte 0

VermilionCity_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_VERMILION_CITY
	call_if_set FLAG_TALKED_TO_OAKS_AIDE_IN_VERMILION, VermilionCity_EventScript_HideOaksAide
	call_if_eq VAR_SE_KANTO_ARRIVAL, 3, SE_EventScript_VermilionShowOak @ Super Emerald
	end

VermilionCity_EventScript_HideOaksAide::
	setflag FLAG_HIDE_VERMILION_CITY_OAKS_AIDE
	return

VermilionCity_EventScript_Woman::
	msgbox VermilionCity_Text_GrimerMultipliesInSludge, MSGBOX_NPC
	end

VermilionCity_EventScript_OldMan1::
	msgbox VermilionCity_Text_SSAnneHasDepartedForYear, MSGBOX_NPC
	end

@ Super Emerald: the SEAGALLOP sailor runs every trip from VERMILION: the S.S. AQUA to SLATEPORT,
@ OLIVINE and CANALAVE (data/scripts/se_ships.inc) and the SEAGALLOP to the SEVII ISLANDS (with the
@ RAINBOW PASS from BILL). NAVEL ROCK and BIRTH ISLAND are only reached from LILYCOVE.
VermilionCity_EventScript_FerrySailor::
	lock
	faceplayer
	call SE_EventScript_RetryRegionTicket
VermilionCity_EventScript_FerryGreet::
	checkitem ITEM_RAINBOW_PASS
	call_if_eq VAR_RESULT, FALSE, VermilionCity_EventScript_FerryNoPassHint
VermilionCity_EventScript_FerryMenu::
	setvar VAR_0x8008, 3
	call SE_EventScript_ShipChooseDest
	goto_if_eq VAR_RESULT, 5, VermilionCity_EventScript_FerrySevii
	call SE_EventScript_ShipCheckCancel
	goto_if_eq VAR_RESULT, TRUE, EventScript_CancelSail
	call SE_EventScript_AskProfessorTravel
	goto SE_EventScript_ShipSailorGo
	end

VermilionCity_EventScript_FerryNoPassHint::
	msgbox VermilionCity_Text_NeedRainbowPass
	return

@ The SEVII ISLANDS pages; EXIT or B on them goes back to the port menu
VermilionCity_EventScript_FerrySevii::
	setvar VAR_0x8004, SEAGALLOP_VERMILION_CITY
	message VermilionCity_Text_WhichIsland
	waitmessage
VermilionCity_EventScript_FerrySeviiPage1::
	setvar VAR_0x8005, 0
	special DrawSeagallopDestinationMenu
	waitstate
	specialvar VAR_0x8006, GetSelectedSeagallopDestination
	switch VAR_0x8006
	case SEAGALLOP_ONE_ISLAND,     EventScript_SailToOneIsland
	case SEAGALLOP_TWO_ISLAND,     EventScript_SailToTwoIsland
	case SEAGALLOP_THREE_ISLAND,   EventScript_SailToThreeIsland
	case SEAGALLOP_FOUR_ISLAND,    EventScript_SailToFourIsland
	case SEAGALLOP_MORE,           VermilionCity_EventScript_FerrySeviiPage2
	goto VermilionCity_EventScript_FerryMenu
	end

VermilionCity_EventScript_FerrySeviiPage2::
	setvar VAR_0x8005, 1
	special DrawSeagallopDestinationMenu
	waitstate
	specialvar VAR_0x8006, GetSelectedSeagallopDestination
	switch VAR_0x8006
	case SEAGALLOP_FOUR_ISLAND,  EventScript_SailToFourIsland
	case SEAGALLOP_FIVE_ISLAND,  EventScript_SailToFiveIsland
	case SEAGALLOP_SIX_ISLAND,   EventScript_SailToSixIsland
	case SEAGALLOP_SEVEN_ISLAND, EventScript_SailToSevenIsland
	case SEAGALLOP_MORE,         VermilionCity_EventScript_FerrySeviiPage1
	goto VermilionCity_EventScript_FerryMenu
	end

VermilionCity_Text_WhichIsland:
	.string "Which island would you like\n"
	.string "to visit?$"

@ Unreachable
Vermilion_EventScript_Unused::
	release
	end

VermilionCity_EventScript_CheckTicketLeft::
	lockall
	goto VermilionCity_EventScript_CheckTicket
	end

VermilionCity_EventScript_CheckTicketRight::
	lockall
	goto VermilionCity_EventScript_CheckTicket
	end

VermilionCity_EventScript_ExitedTicketCheck::
	lockall
	setvar VAR_VERMILION_CITY_TICKET_CHECK_TRIGGER, 0
	releaseall
	end

VermilionCity_EventScript_CheckTicket::
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_VERMILION_FERRY_SAILOR, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	goto VermilionCity_EventScript_FerryGreet
	end

VermilionCity_Text_NeedRainbowPass:
	.string "The Seagallop ferries sail to the\n"
	.string "Sevii Islands from here.\p"
	.string "You'll need a RAINBOW PASS to board.\n"
	.string "Bill, up on Cerulean Cape, has them.$"

VermilionCity_EventScript_Sailor::
	msgbox VermilionCity_Text_SSAnneVisitsOnceAYear, MSGBOX_NPC
	end

VermilionCity_EventScript_OaksAide::
	lock
	faceplayer
	setflag FLAG_TALKED_TO_OAKS_AIDE_IN_VERMILION
	msgbox VermilionCity_Text_Route2AideHasPackageForYou
	release
	end

VermilionCity_EventScript_OldMan2::
	msgbox VermilionCity_Text_BuildingOnThisLand, MSGBOX_NPC
	end

VermilionCity_EventScript_Machop::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MACHOP, CRY_MODE_NORMAL
	msgbox VermilionCity_Text_Machop
	waitmoncry
	msgbox VermilionCity_Text_MachopStompingLandFlat
	release
	end

VermilionCity_EventScript_CitySign::
	msgbox VermilionCity_Text_CitySign, MSGBOX_SIGN
	end

VermilionCity_EventScript_SnorlaxNotice::
	msgbox VermilionCity_Text_SnorlaxBlockingRoute12, MSGBOX_SIGN
	end

VermilionCity_EventScript_PokemonFanClubSign::
	msgbox VermilionCity_Text_PokemonFanClubSign, MSGBOX_SIGN
	end

VermilionCity_EventScript_GymSign::
	lockall
	famechecker FAMECHECKER_LTSURGE, 0
	msgbox VermilionCity_Text_GymSign
	releaseall
	end

VermilionCity_EventScript_HarborSign::
	msgbox VermilionCity_Text_VermilionHarbor, MSGBOX_SIGN
	end

VermilionCity_Text_GrimerMultipliesInSludge::
	.string "We're careful about pollution here.\p"
	.string "We've heard Grimer multiplies in\n"
	.string "toxic sludge.$"

VermilionCity_Text_SSAnneHasDepartedForYear::
	.string "The S.S. Anne has already set sail.\p"
	.string "She only visits Vermilion about\n"
	.string "once every year.$"

VermilionCity_Text_BuildingOnThisLand::
	.string "I'm putting up a building on this\n"
	.string "plot of land. I own it all.\p"
	.string "My Pokémon is tamping the land\n"
	.string "to lay the foundation.$"

VermilionCity_Text_Machop::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Machop:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Guoh! Gogogoh!$"

VermilionCity_Text_MachopStompingLandFlat::
	.string "A Machop is stomping the land flat.$"

VermilionCity_Text_SSAnneVisitsOnceAYear::
	.string "The S.S. Anne is a famous luxury\n"
	.string "cruise ship.\p"
	.string "It visits Vermilion once a year.$"

VermilionCity_Text_CitySign::
	.string "Vermilion City\n"
	.string "The Port of Exquisite Sunsets$"

VermilionCity_Text_SnorlaxBlockingRoute12::
	.string "NOTICE!\p"
	.string "Sleeping POKéMON have blocked roads\n"
	.string "around Vermilion before.\p"
	.string "If Route 12 is blocked, detour\n"
	.string "through Rock Tunnel to Lavender.\p"
	.string "Vermilion POLICE$"

VermilionCity_Text_PokemonFanClubSign::
	.string "Pokémon Fan Club\n"
	.string "All POKéMON fans welcome!$"

VermilionCity_Text_GymSign::
	.string "Vermilion City POKéMON GYM\n"
	.string "Leader: Lt. Surge\l"
	.string "The Lightning American!$"

VermilionCity_Text_VermilionHarbor::
	.string "Vermilion Harbor$"

VermilionCity_Text_BoardSeagallopTriPass::
	.string "Ah, you have a TRI-PASS.\p"
	.string "Would you like to board\n"
	.string "a Seagallop ferry?$"

VermilionCity_Text_Seagallop7Departing::
	.string "Okay, everything's in order.\p"
	.string "Seagallop HI-SPEED 7 will be\n"
	.string "departing immediately.$"

VermilionCity_Text_BoardSeagallopRainbowPass::
	.string "Ah, you have a RAINBOW PASS.\p"
	.string "Would you like to board\n"
	.string "a Seagallop ferry?$"

VermilionCity_Text_OhMysticTicketTakeYouToNavelRock::
	.string "Oh! That's a MYSTICTICKET!\n"
	.string "Now that is rare.\p"
	.string "We'll be happy to take you to\n"
	.string "Navel Rock anytime.$"

VermilionCity_Text_OhAuroraTicketTakeYouToBirthIsland::
	.string "Oh! That's an AURORATICKET!\n"
	.string "Now that is rare.\p"
	.string "We'll be happy to take you to\n"
	.string "Birth Island anytime.$"

VermilionCity_Text_BoardSeagallopFerry::
	.string "Would you like to board\n"
	.string "a Seagallop ferry?$"

VermilionCity_Text_Seagallop10Departing::
	.string "Okay, everything's in order for you\n"
	.string "to board a special ferry.\p"
	.string "Seagallop HI-SPEED 10 will be\n"
	.string "departing immediately.$"

VermilionCity_Text_Seagallop12Departing::
	.string "Okay, everything's in order for you\n"
	.string "to board a special ferry.\p"
	.string "Seagallop HI-SPEED 12 will be\n"
	.string "departing immediately.$"

VermilionCity_Text_Route2AideHasPackageForYou::
	.string "Oh, hello, {PLAYER}!\n"
	.string "How are you doing?\p"
	.string "It's me, one of Prof. Oak's AIDES.\p"
	.string "Did you meet the other AIDE?\p"
	.string "He had a package from Prof. Oak\n"
	.string "for you, {PLAYER}.\p"
	.string "He said he'd look for you around\n"
	.string "Route 2, {PLAYER}.\p"
	.string "If you're in the Route 2 area,\n"
	.string "please look for him.$"

