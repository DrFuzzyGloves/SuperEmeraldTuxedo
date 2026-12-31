@ Super Emerald: Goldenrod and Veilstone Game Corners have their own TM prizes,
@ none of them offered by another Game Corner. They reuse Celadon's prize clerk.

SE_GC_EventScript_JohtoPrizeClerkTMs::
	lock
	faceplayer
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, CeladonCity_GameCorner_PrizeRoom_EventScript_NeedCoinCase
	showcoinsbox 0, 0
	msgbox CeladonCity_GameCorner_PrizeRoom_Text_WeExchangeCoinsForPrizes
	message CeladonCity_GameCorner_PrizeRoom_Text_WhichPrize
	waitmessage
	multichoice 11, 0, MULTI_GAME_CORNER_TMPRIZES_JOHTO, FALSE
	switch VAR_RESULT
	case 0, SE_GC_EventScript_Johto_PSYCHIC
	case 1, SE_GC_EventScript_Johto_SLUDGE_BOMB
	case 2, SE_GC_EventScript_Johto_ROCK_SLIDE
	case 3, SE_GC_EventScript_Johto_U_TURN
	case 4, SE_GC_EventScript_Johto_STONE_EDGE
	goto CeladonCity_GameCorner_PrizeRoom_EventScript_EndPrizeExchange
	end

SE_GC_EventScript_Johto_PSYCHIC:
	setvar VAR_TEMP_1, ITEM_TM_PSYCHIC
	setvar VAR_TEMP_2, 3500
	buffermovename STR_VAR_2, MOVE_PSYCHIC
	goto CeladonCity_GameCorner_PrizeRoom_EventScript_ConfirmPrizeTM
	end

SE_GC_EventScript_Johto_SLUDGE_BOMB:
	setvar VAR_TEMP_1, ITEM_TM_SLUDGE_BOMB
	setvar VAR_TEMP_2, 3500
	buffermovename STR_VAR_2, MOVE_SLUDGE_BOMB
	goto CeladonCity_GameCorner_PrizeRoom_EventScript_ConfirmPrizeTM
	end

SE_GC_EventScript_Johto_ROCK_SLIDE:
	setvar VAR_TEMP_1, ITEM_TM_ROCK_SLIDE
	setvar VAR_TEMP_2, 3500
	buffermovename STR_VAR_2, MOVE_ROCK_SLIDE
	goto CeladonCity_GameCorner_PrizeRoom_EventScript_ConfirmPrizeTM
	end

SE_GC_EventScript_Johto_U_TURN:
	setvar VAR_TEMP_1, ITEM_TM_MEGAHORN
	setvar VAR_TEMP_2, 4000
	buffermovename STR_VAR_2, MOVE_MEGAHORN
	goto CeladonCity_GameCorner_PrizeRoom_EventScript_ConfirmPrizeTM
	end

SE_GC_EventScript_Johto_STONE_EDGE:
	setvar VAR_TEMP_1, ITEM_TM_ROCK_SLIDE
	setvar VAR_TEMP_2, 4500
	buffermovename STR_VAR_2, MOVE_ROCK_SLIDE
	goto CeladonCity_GameCorner_PrizeRoom_EventScript_ConfirmPrizeTM
	end

SE_GC_EventScript_SinnohPrizeClerkTMs::
	lock
	faceplayer
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, CeladonCity_GameCorner_PrizeRoom_EventScript_NeedCoinCase
	showcoinsbox 0, 0
	msgbox CeladonCity_GameCorner_PrizeRoom_Text_WeExchangeCoinsForPrizes
	message CeladonCity_GameCorner_PrizeRoom_Text_WhichPrize
	waitmessage
	multichoice 11, 0, MULTI_GAME_CORNER_TMPRIZES_SINNOH, FALSE
	switch VAR_RESULT
	case 0, SE_GC_EventScript_Sinnoh_WILL_O_WISP
	case 1, SE_GC_EventScript_Sinnoh_SWORDS_DANCE
	case 2, SE_GC_EventScript_Sinnoh_CALM_MIND
	case 3, SE_GC_EventScript_Sinnoh_SUBSTITUTE
	case 4, SE_GC_EventScript_Sinnoh_FOCUS_BLAST
	goto CeladonCity_GameCorner_PrizeRoom_EventScript_EndPrizeExchange
	end

SE_GC_EventScript_Sinnoh_WILL_O_WISP:
	setvar VAR_TEMP_1, ITEM_TM_SUNNY_DAY
	setvar VAR_TEMP_2, 3000
	buffermovename STR_VAR_2, MOVE_SUNNY_DAY
	goto CeladonCity_GameCorner_PrizeRoom_EventScript_ConfirmPrizeTM
	end

SE_GC_EventScript_Sinnoh_SWORDS_DANCE:
	setvar VAR_TEMP_1, ITEM_TM_SWORDS_DANCE
	setvar VAR_TEMP_2, 3500
	buffermovename STR_VAR_2, MOVE_SWORDS_DANCE
	goto CeladonCity_GameCorner_PrizeRoom_EventScript_ConfirmPrizeTM
	end

SE_GC_EventScript_Sinnoh_CALM_MIND:
	setvar VAR_TEMP_1, ITEM_TM_CALM_MIND
	setvar VAR_TEMP_2, 3500
	buffermovename STR_VAR_2, MOVE_CALM_MIND
	goto CeladonCity_GameCorner_PrizeRoom_EventScript_ConfirmPrizeTM
	end

SE_GC_EventScript_Sinnoh_SUBSTITUTE:
	setvar VAR_TEMP_1, ITEM_TM_SWORDS_DANCE
	setvar VAR_TEMP_2, 4000
	buffermovename STR_VAR_2, MOVE_SWORDS_DANCE
	goto CeladonCity_GameCorner_PrizeRoom_EventScript_ConfirmPrizeTM
	end

SE_GC_EventScript_Sinnoh_FOCUS_BLAST:
	setvar VAR_TEMP_1, ITEM_TM_FOCUS_BLAST
	setvar VAR_TEMP_2, 4500
	buffermovename STR_VAR_2, MOVE_FOCUS_BLAST
	goto CeladonCity_GameCorner_PrizeRoom_EventScript_ConfirmPrizeTM
	end
