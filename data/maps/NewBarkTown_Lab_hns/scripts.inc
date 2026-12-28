NewBarkTown_Lab_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, NewBarkTown_Lab_hns_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, NewBarkTown_Lab_hns_OnFrame
	.byte 0

NewBarkTown_Lab_hns_OnTransition:
	call SE_EventScript_ArmProfessorPrompt
	call SE_StartLab_EventScript_HideBallsIfPutAway
	special SE_TrySetProfessorRespawn
	end

NewBarkTown_Lab_hns_OnFrame:
	map_script_2 VAR_SE_PROFESSOR_PROMPT, 1, SE_EventScript_ProfessorChallenge
	map_script_2 VAR_SE_START_LAB_STATE, 0, SE_StartLab_EventScript_Intro
	.2byte 0

NewBarkTown_EventScript_Aide1::
	lock
	faceplayer
	msgbox NewBarkTown_Lab_Text_AideAlwaysBusy, MSGBOX_DEFAULT
	closemessage
	release
	end

NewBarkTown_Lab_Text_AideAlwaysBusy::
	.string "There are only three of us, so\n"
	.string "we're always busy.$"

NewBarkTown_Lab_Text_ShowTogepi1::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Elm:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}, you look great!$"

SE_J_NewBarkTown_Lab_hns_NewBarkTown_Lab_EventScript_Elm::
	goto_if_le VAR_SE_START_LAB_STATE, 2, SE_StartLab_EventScript_ProfessorTalk
	call_if_unset FLAG_SE_RECEIVED_START_POKEBALLS, SE_StartLab_EventScript_CatchUpPokeBalls
	lock
	faceplayer
	goto_if_unset FLAG_SE_JOHTO_LEAGUE_CLEARED, NewBarkTown_Lab_EventScript_ElmTalk
	checkitem ITEM_PASS
	goto_if_eq VAR_RESULT, TRUE, NewBarkTown_Lab_EventScript_ElmBirch
	msgbox NewBarkTown_Lab_Text_ElmPass, MSGBOX_DEFAULT
	giveitem ITEM_PASS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox NewBarkTown_Lab_Text_ElmPassAfter, MSGBOX_DEFAULT
	goto NewBarkTown_Lab_EventScript_ElmBirch

@ Super Emerald: after the JOHTO LEAGUE, ELM passes on PROF. BIRCH's message (CANALAVE TICKET)
NewBarkTown_Lab_EventScript_ElmBirch::
	@ Team activity off. See team_activity_calls.txt.
	@ call_if_eq VAR_SE_ROCKET_QUEST, 0, NewBarkTown_Lab_EventScript_ElmRocket
	goto_if_set FLAG_SE_RECEIVED_CANALAVE_TICKET, NewBarkTown_Lab_EventScript_ElmTalk
	msgbox NewBarkTown_Lab_Text_ElmBirch, MSGBOX_DEFAULT
	release
	end

NewBarkTown_Lab_EventScript_ElmRocket::
	msgbox NewBarkTown_Lab_Text_ElmRocket, MSGBOX_DEFAULT
	return

NewBarkTown_Lab_Text_ElmRocket:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Elm:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} An officer in Goldenrod\n"
	.string "is looking into trouble near Azalea.\p"
	.string "If you want to help, ask him what\n"
	.string "he knows about Slowpoke Well.$"

NewBarkTown_Lab_Text_ElmBirch:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Elm:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Prof. Birch called from Hoenn.\n"
	.string "He has something for you, champion.\p"
	.string "Drop by his lab in Littleroot Town\n"
	.string "when you're back in Hoenn!$"

NewBarkTown_Lab_EventScript_ElmTalk::
	msgbox NewBarkTown_Lab_Text_ShowTogepi1, MSGBOX_DEFAULT
	goto SE_EventScript_ProfessorHealAsk

NewBarkTown_Lab_Text_ElmPass:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Elm:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}! You beat the Johto\n"
	.string "LEAGUE? Congratulations!\p"
	.string "Here, this is a little present.\n"
	.string "It's a PASS for the Magnet Train.$"

NewBarkTown_Lab_Text_ElmPassAfter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Elm:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The Magnet Train leaves from\n"
	.string "Goldenrod City and goes all the way\l"
	.string "to Saffron City in Kanto.\p"
	.string "Go and see what Pokémon live there!\p"
	.string "Oh, and Prof. Birch called from\n"
	.string "Hoenn. He has something for you.\p"
	.string "Drop by his lab in Littleroot Town\n"
	.string "when you're back in Hoenn!$"

NewBarkTown_Lab_Text_AideSave::
	.string "Don't forget to save your game\n"
	.string "regularly!\p"
	.string "Press the START button, then\n"
	.string "SAVE the game!$"

SE_J_NewBarkTown_Lab_hns_NewBarkTown_EventScript_Aide2::
	msgbox NewBarkTown_Lab_Text_AideSave, MSGBOX_NPC
	end

NewBarkTown_Lab_Text_ShouldntTouch::
	.string "Probably shouldn't touch!$"

NewBarkTown_Lab_EventScript_HealingMachine1::
	lock
	goto_if_set FLAG_SYS_POKEMON_GET, NewBarkTown_Lab_EventScript_HealingMachine2
	msgbox LittlerootTown_ProfessorBirchsLab_Text_SeriousLookingMachine, MSGBOX_SIGN
	closemessage
	release
	end

NewBarkTown_Lab_EventScript_HealingMachine2::
	call Common_EventScript_OutOfCenterPartyHeal
	release
	end
