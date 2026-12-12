@ Super Emerald: Wonder Trade with the Wonder Pokéfans (src/se_wonder_trade.c).
@ Each Pokéfan sets VAR_0x8000 and its region's hint, then jumps to the shared script.

SE_EventScript_WonderPokefan_Slateport::
	lock
	faceplayer
	setvar VAR_0x8000, SE_WT_SLATEPORT
	goto SE_EventScript_WonderPokefan
	end

SE_EventScript_WonderPokefan_Goldenrod::
	lock
	faceplayer
	setvar VAR_0x8000, SE_WT_GOLDENROD
	goto SE_EventScript_WonderPokefan
	end

SE_EventScript_WonderPokefan_Vermilion::
	lock
	faceplayer
	setvar VAR_0x8000, SE_WT_VERMILION
	goto SE_EventScript_WonderPokefan
	end

SE_EventScript_WonderPokefan_OneIsland::
	lock
	faceplayer
	setvar VAR_0x8000, SE_WT_ONE_ISLAND
	goto SE_EventScript_WonderPokefan
	end

SE_EventScript_WonderPokefan_Jubilife::
	lock
	faceplayer
	setvar VAR_0x8000, SE_WT_JUBILIFE
	goto SE_EventScript_WonderPokefan
	end

SE_EventScript_WonderPokefan::
	setflag FLAG_SE_JOURNAL_WONDER_TRADE
	specialvar VAR_RESULT, SE_WonderTradeState
	goto_if_eq VAR_RESULT, SE_WT_STATE_LOCKED, SE_EventScript_WonderLocked
	goto_if_eq VAR_RESULT, SE_WT_STATE_WAIT_DAY, SE_EventScript_WonderWaitDay
	goto_if_eq VAR_RESULT, SE_WT_STATE_WAIT_BATTLES, SE_EventScript_WonderWaitBattles
	msgbox SE_Text_WonderIntro, MSGBOX_DEFAULT
	call_if_eq VAR_0x8000, SE_WT_SLATEPORT, SE_EventScript_WonderHintHoenn
	call_if_eq VAR_0x8000, SE_WT_GOLDENROD, SE_EventScript_WonderHintJohto
	call_if_eq VAR_0x8000, SE_WT_VERMILION, SE_EventScript_WonderHintKanto
	call_if_eq VAR_0x8000, SE_WT_ONE_ISLAND, SE_EventScript_WonderHintSevii
	call_if_eq VAR_0x8000, SE_WT_JUBILIFE, SE_EventScript_WonderHintSinnoh
	msgbox SE_Text_WonderWantToTrade, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_WonderBye
	msgbox SE_Text_WonderChooseMon, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, SE_EventScript_WonderBye
	specialvar VAR_RESULT, SE_WonderTradeCheckMon
	goto_if_eq VAR_RESULT, SE_WT_MON_EGG, SE_EventScript_WonderNoEgg
	goto_if_eq VAR_RESULT, SE_WT_MON_LAST, SE_EventScript_WonderNoLast
	bufferpartymonnick STR_VAR_1, VAR_0x8004
	msgbox SE_Text_WonderConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_WonderBye
	specialvar VAR_RESULT, SE_WonderTradeCreate
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_WonderBye
	setvar VAR_0x8005, 0
	msgbox SE_Text_WonderSending, MSGBOX_DEFAULT
	special DoInGameTradeScene
	special SE_WonderTradeDone
	lock
	faceplayer
	special SE_WonderTradeBufferReceived
	specialvar VAR_RESULT, SE_WonderTradeUsesBattles
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_WonderAfterBattles
	msgbox SE_Text_WonderAfterDay, MSGBOX_DEFAULT
	release
	end

SE_EventScript_WonderHintHoenn::
	msgbox SE_Text_WonderHint_Hoenn, MSGBOX_DEFAULT
	return

SE_EventScript_WonderHintJohto::
	msgbox SE_Text_WonderHint_Johto, MSGBOX_DEFAULT
	return

SE_EventScript_WonderHintKanto::
	msgbox SE_Text_WonderHint_Kanto, MSGBOX_DEFAULT
	return

SE_EventScript_WonderHintSevii::
	msgbox SE_Text_WonderHint_Sevii, MSGBOX_DEFAULT
	return

SE_EventScript_WonderHintSinnoh::
	msgbox SE_Text_WonderHint_Sinnoh, MSGBOX_DEFAULT
	return

SE_EventScript_WonderAfterBattles::
	msgbox SE_Text_WonderAfterBattles, MSGBOX_DEFAULT
	release
	end

SE_EventScript_WonderLocked::
	msgbox SE_Text_WonderLocked, MSGBOX_DEFAULT
	release
	end

SE_EventScript_WonderWaitDay::
	msgbox SE_Text_WonderWaitDay, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_WonderBye
	special SE_WonderTradeToggleClockMode
	msgbox SE_Text_WonderNowBattles, MSGBOX_DEFAULT
	release
	end

SE_EventScript_WonderWaitBattles::
	specialvar VAR_0x8001, SE_WonderTradeUsesBattles
	msgbox SE_Text_WonderWaitBattles, MSGBOX_DEFAULT
	goto_if_eq VAR_0x8001, FALSE, SE_EventScript_WonderBye
	special SE_WonderTradeState @ keeps STR_VAR_1
	msgbox SE_Text_WonderClockBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_WonderBye
	special SE_WonderTradeToggleClockMode
	specialvar VAR_RESULT, SE_WonderTradeUsesBattles
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_WonderClockStillBroken
	msgbox SE_Text_WonderNowClock, MSGBOX_DEFAULT
	release
	end

SE_EventScript_WonderClockStillBroken::
	special SE_WonderTradeToggleClockMode
	msgbox SE_Text_WonderClockBroken, MSGBOX_DEFAULT
	release
	end

SE_EventScript_WonderNoEgg::
	msgbox SE_Text_WonderNoEgg, MSGBOX_DEFAULT
	release
	end

SE_EventScript_WonderNoLast::
	msgbox SE_Text_WonderNoLast, MSGBOX_DEFAULT
	release
	end

SE_EventScript_WonderBye::
	msgbox SE_Text_WonderBye, MSGBOX_DEFAULT
	release
	end

SE_Text_WonderIntro:
	.string "I'm a WONDER POKéFAN! I do\n"
	.string "WONDER TRADES: You send a POKéMON\l"
	.string "and get a surprise one back.\p"
	.string "I trade once a day, so choose well!$"

SE_Text_WonderWantToTrade:
	.string "Do you want to make a\n"
	.string "WONDER TRADE?$"

SE_Text_WonderChooseMon:
	.string "Which POKéMON will you send?$"

SE_Text_WonderConfirm:
	.string "You'll send {STR_VAR_1}.\n"
	.string "It won't come back. Is that okay?$"

SE_Text_WonderSending:
	.string "Here goes!\n"
	.string "Let's see what you get…$"

SE_Text_WonderAfterDay:
	.string "You got {STR_VAR_2}! Take good\n"
	.string "care of it.\p"
	.string "Come back tomorrow for another\n"
	.string "WONDER TRADE!$"

SE_Text_WonderAfterBattles:
	.string "You got {STR_VAR_2}! Take good\n"
	.string "care of it.\p"
	.string "Win or lose ten battles, then come\n"
	.string "back for another WONDER TRADE!$"

SE_Text_WonderWaitDay:
	.string "We already traded today.\n"
	.string "Come back tomorrow!\p"
	.string "…Is your clock stuck? I can count\n"
	.string "ten battles instead. Shall I?$"

SE_Text_WonderNowBattles:
	.string "Okay! From now on I'll count\n"
	.string "battles: Ten after each trade.$"

SE_Text_WonderWaitBattles:
	.string "We traded not long ago. Come\n"
	.string "back after {STR_VAR_1}!$"

SE_Text_WonderClockBack:
	.string "Does your clock work again?\n"
	.string "Shall I go back to one a day?$"

SE_Text_WonderNowClock:
	.string "Okay, one WONDER TRADE a day!\n"
	.string "Our last trade still counts.$"

SE_Text_WonderClockBroken:
	.string "Hmm, your clock still isn't\n"
	.string "working. I'll keep counting battles.$"

SE_Text_WonderLocked:
	.string "I'm a WONDER POKéFAN, but I'm\n"
	.string "still setting up my trades.\p"
	.string "Come back later!$"

SE_Text_WonderNoEgg:
	.string "An EGG? No, no. I only trade\n"
	.string "POKéMON that have hatched.$"

SE_Text_WonderNoLast:
	.string "If you sent that one, you'd have\n"
	.string "no POKéMON left that can battle!$"

SE_Text_WonderBye:
	.string "Okay. Come back whenever you want\n"
	.string "to make a WONDER TRADE!$"

SE_Text_WonderHint_Hoenn:
	.string "Around here, folks send POKéMON\n"
	.string "from HOENN's routes and seas.$"

SE_Text_WonderHint_Johto:
	.string "In JOHTO, I mostly get POKéMON\n"
	.string "from its forests and caves.$"

SE_Text_WonderHint_Kanto:
	.string "KANTO trainers send classics:\n"
	.string "The POKéMON of the old routes.$"

SE_Text_WonderHint_Sevii:
	.string "Out here, people send POKéMON\n"
	.string "from far-off ALOLA. Exotic!$"

SE_Text_WonderHint_Sinnoh:
	.string "In SINNOH, I get POKéMON from its\n"
	.string "lakes, snow and mountains.$"
