@ Super Emerald: every port sails to every other port the player has unlocked.
@ Ports (VAR_SE_CRUISE_DEST values): 1 Olivine, 2 Slateport, 3 Vermilion, 4 Canalave.
@ Olivine needs the JOHTO TICKET, Vermilion the JOHTO LEAGUE, Canalave the CANALAVE TICKET.
@ VAR_0x8008 = the port the player is at. Trips to or from Vermilion use the S.S. AQUA.

@ Shows the port menu; VAR_RESULT = chosen entry, or MULTI_B_PRESSED.
@ Entries: 1 OLIVINE, 2 SLATEPORT, 3 VERMILION, 4 CANALAVE (the ports), 5 SEVII ISLANDS (VERMILION),
@ 6 LILYCOVE and 7 BATTLE FRONTIER (SLATEPORT), 8 EXIT. Only the trips this save has unlocked are listed.
@ VAR_0x800A counts the entries, so the window sits just above the message box.
SE_EventScript_ShipChooseDest::
	message SE_Text_ShipWhere
	waitmessage
SE_EventScript_ShipChooseDestNoMsg::
	setvar VAR_0x800A, 1
	goto_if_eq VAR_0x8008, 1, SE_EventScript_ShipMenuOlivine
	goto_if_eq VAR_0x8008, 2, SE_EventScript_ShipMenuSlateport
	goto_if_eq VAR_0x8008, 3, SE_EventScript_ShipMenuVermilion
	call SE_EventScript_ShipPushSlateport
	call SE_EventScript_ShipPushOlivine
	call SE_EventScript_ShipPushVermilion
	goto SE_EventScript_ShipMenuShow

SE_EventScript_ShipMenuOlivine::
	call SE_EventScript_ShipPushSlateport
	call SE_EventScript_ShipPushVermilion
	call SE_EventScript_ShipPushCanalave
	goto SE_EventScript_ShipMenuShow

SE_EventScript_ShipMenuSlateport::
	dynmultipush SE_Text_ChoiceLilycove, 6
	addvar VAR_0x800A, 1
	call SE_EventScript_ShipPushFrontier
	call SE_EventScript_ShipPushOlivine
	call SE_EventScript_ShipPushVermilion
	call SE_EventScript_ShipPushCanalave
	goto SE_EventScript_ShipMenuShow

SE_EventScript_ShipMenuVermilion::
	call SE_EventScript_ShipPushSlateport
	call SE_EventScript_ShipPushOlivine
	call SE_EventScript_ShipPushCanalave
	call SE_EventScript_ShipPushSevii
SE_EventScript_ShipMenuShow::
	dynmultipush SE_Text_ChoiceExit, 8
	switch VAR_0x800A
	case 2, SE_EventScript_ShipMenuShow2
	case 3, SE_EventScript_ShipMenuShow3
	case 4, SE_EventScript_ShipMenuShow4
	case 5, SE_EventScript_ShipMenuShow5
	dynmultistack 18, 1, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	return

SE_EventScript_ShipMenuShow2::
	dynmultistack 18, 9, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	return

SE_EventScript_ShipMenuShow3::
	dynmultistack 18, 7, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	return

SE_EventScript_ShipMenuShow4::
	dynmultistack 18, 5, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	return

SE_EventScript_ShipMenuShow5::
	dynmultistack 18, 3, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	return

@ Each entry is listed when SeIsShipRouteOpen (src/se_ships.c) allows the trip from VAR_0x8008;
@ the POKéNAV map and port card ask the same function.
SE_EventScript_ShipPushOlivine::
	setvar VAR_0x800B, SE_PORT_OLIVINE
	specialvar VAR_RESULT, SeShipRouteOpen
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	dynmultipush SE_Text_ChoiceOlivine, 1
	addvar VAR_0x800A, 1
	return

SE_EventScript_ShipPushSlateport::
	setvar VAR_0x800B, SE_PORT_SLATEPORT
	specialvar VAR_RESULT, SeShipRouteOpen
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	dynmultipush SE_Text_ChoiceSlateport, 2
	addvar VAR_0x800A, 1
	return

SE_EventScript_ShipPushVermilion::
	setvar VAR_0x800B, SE_PORT_VERMILION
	specialvar VAR_RESULT, SeShipRouteOpen
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	dynmultipush SE_Text_ChoiceVermilion, 3
	addvar VAR_0x800A, 1
	return

SE_EventScript_ShipPushCanalave::
	setvar VAR_0x800B, SE_PORT_CANALAVE
	specialvar VAR_RESULT, SeShipRouteOpen
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	dynmultipush SE_Text_ChoiceCanalave, 4
	addvar VAR_0x800A, 1
	return

SE_EventScript_ShipPushSevii::
	setvar VAR_0x800B, SE_PORT_SEVII
	specialvar VAR_RESULT, SeShipRouteOpen
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	dynmultipush SE_Text_ChoiceSevii, 5
	addvar VAR_0x800A, 1
	return

SE_EventScript_ShipPushFrontier::
	setvar VAR_0x800B, SE_PORT_FRONTIER
	specialvar VAR_RESULT, SeShipRouteOpen
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	dynmultipush SE_Text_ChoiceFrontier, 7
	addvar VAR_0x800A, 1
	return

@ True when the menu was cancelled
SE_EventScript_ShipCheckCancel::
	goto_if_eq VAR_RESULT, 1, SE_EventScript_ShipSetDest
	goto_if_eq VAR_RESULT, 2, SE_EventScript_ShipSetDest
	goto_if_eq VAR_RESULT, 3, SE_EventScript_ShipSetDest
	goto_if_eq VAR_RESULT, 4, SE_EventScript_ShipSetDest
	setvar VAR_RESULT, TRUE
	return

SE_EventScript_ShipSetDest::
	copyvar VAR_SE_CRUISE_DEST, VAR_RESULT
	setvar VAR_0x8009, FALSE
	call_if_eq VAR_SE_CRUISE_DEST, 3, SE_EventScript_ShipUseAqua
	call_if_eq VAR_0x8008, 3, SE_EventScript_ShipUseAqua
	call_if_eq VAR_SE_CRUISE_DEST, 1, SE_EventScript_ShipFirstJohto
	call_if_eq VAR_SE_CRUISE_DEST, 4, SE_EventScript_ShipFirstSinnoh
	setvar VAR_RESULT, FALSE
	return

SE_EventScript_ShipUseAqua::
	setvar VAR_0x8009, TRUE
	return

SE_EventScript_ShipFirstJohto::
	goto_if_ne VAR_SE_JOHTO_ARRIVAL, 0, Common_EventScript_NopReturn
	setvar VAR_SE_JOHTO_ARRIVAL, 1
	return

SE_EventScript_ShipFirstSinnoh::
	goto_if_ne VAR_SE_SINNOH_ARRIVAL, 0, Common_EventScript_NopReturn
	setvar VAR_SE_SINNOH_ARRIVAL, 1
	return

@ Sailors at Olivine, Vermilion and Canalave
SE_EventScript_ShipSailor::
	call SE_EventScript_RetryRegionTicket
	call SE_EventScript_ShipChooseDest
	call SE_EventScript_ShipCheckCancel
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_ShipDeclined
	call SE_EventScript_AskProfessorTravel
SE_EventScript_ShipSailorGo::
	msgbox SFR_Text_VermilionSailorAllAboard, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_SE_CRUISE_DEST, 3, SE_EventScript_InitKantoPostgame
	playse SE_SHIP
	fadescreenspeed FADE_TO_BLACK, 12
	delay 60
SE_EventScript_ShipBoard::
	goto_if_eq VAR_0x8009, TRUE, SE_EventScript_BoardAqua
	goto SE_EventScript_BoardTidal
	end

SE_EventScript_ShipDeclined::
	msgbox SFR_Text_VermilionSailorComeBackAnytime, MSGBOX_DEFAULT
	release
	end

@ Slateport harbor: the ferry clerk's one menu, HOENN trips and the other regions together
SE_EventScript_SlateportShips::
	call SE_EventScript_RetryRegionTicket
	setvar VAR_0x8008, 2
	call SE_EventScript_ShipChooseDestNoMsg
	goto_if_eq VAR_RESULT, 6, SlateportCity_Harbor_EventScript_Lilycove
	goto_if_eq VAR_RESULT, 7, SlateportCity_Harbor_EventScript_BattleFrontier
	call SE_EventScript_ShipCheckCancel
	goto_if_eq VAR_RESULT, TRUE, SlateportCity_Harbor_EventScript_CancelDestinationSelect
	call SE_EventScript_AskProfessorTravel
	call_if_eq VAR_SE_CRUISE_DEST, 3, SE_EventScript_InitKantoPostgame
	call SlateportCity_Harbor_EventScript_BoardFerry
	goto SE_EventScript_ShipBoard
	end

SE_Text_ShipWhere:
	.string "Where would you like to sail?$"

SE_Text_ChoiceSevii:
	.string "Sevii Islands$"

SE_Text_ChoiceLilycove:
	.string "Lilycove$"

SE_Text_ChoiceFrontier:
	.string "Battle Frontier$"

SE_Text_ChoiceExit:
	.string "EXIT$"
