@ - MMMM3 - Start lab setup for the chosen region
@ Shared start-lab hook for Kanto, Johto, Hoenn, and Sinnoh.
@ VAR_SE_START_LAB_STATE: 0 intro, 1 choosing, 2 starter received, 3 balls put away.

EventScript_SE_SetupStartLab::
	setvar VAR_SE_START_LAB_STATE, 0
	setflag FLAG_HIDE_OAKS_LAB_START_BALL_BULBASAUR
	setflag FLAG_HIDE_OAKS_LAB_START_BALL_CHARMANDER
	setflag FLAG_HIDE_OAKS_LAB_START_BALL_SQUIRTLE
	setflag FLAG_HIDE_ELM_LAB_START_BALL_CHIKORITA
	setflag FLAG_HIDE_ELM_LAB_START_BALL_CYNDAQUIL
	setflag FLAG_HIDE_ELM_LAB_START_BALL_TOTODILE
	setflag FLAG_HIDE_BIRCH_LAB_START_BALL_TREECKO
	setflag FLAG_HIDE_BIRCH_LAB_START_BALL_TORCHIC
	setflag FLAG_HIDE_BIRCH_LAB_START_BALL_MUDKIP
	setflag FLAG_HIDE_SANDGEM_TOWN_ROWANS_LAB_BALL_TURTWIG
	setflag FLAG_HIDE_SANDGEM_TOWN_ROWANS_LAB_BALL_CHIMCHAR
	setflag FLAG_HIDE_SANDGEM_TOWN_ROWANS_LAB_BALL_PIPLUP
	@ - MMMM3 - Every start skips the Littleroot intro and Birch rescue
	callnative Special_SkipHoennIntro
	special GetPlayerStartRegion
	goto_if_eq VAR_RESULT, REGION_KANTO, EventScript_SE_SetupStartLab_Kanto
	goto_if_eq VAR_RESULT, REGION_JOHTO, EventScript_SE_SetupStartLab_Johto
	goto_if_eq VAR_RESULT, REGION_SINNOH, EventScript_SE_SetupStartLab_Sinnoh
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	clearflag FLAG_HIDE_BIRCH_LAB_START_BALL_TREECKO
	clearflag FLAG_HIDE_BIRCH_LAB_START_BALL_TORCHIC
	clearflag FLAG_HIDE_BIRCH_LAB_START_BALL_MUDKIP
	end

EventScript_SE_SetupStartLab_Kanto::
	clearflag FLAG_HIDE_OAK_IN_HIS_LAB
	clearflag FLAG_HIDE_OAKS_LAB_START_BALL_BULBASAUR
	clearflag FLAG_HIDE_OAKS_LAB_START_BALL_CHARMANDER
	clearflag FLAG_HIDE_OAKS_LAB_START_BALL_SQUIRTLE
	end

EventScript_SE_SetupStartLab_Johto::
	clearflag FLAG_HIDE_ELM_LAB_START_BALL_CHIKORITA
	clearflag FLAG_HIDE_ELM_LAB_START_BALL_CYNDAQUIL
	clearflag FLAG_HIDE_ELM_LAB_START_BALL_TOTODILE
	end

EventScript_SE_SetupStartLab_Sinnoh::
	clearflag FLAG_HIDE_SANDGEM_TOWN_ROWANS_LAB_BALL_TURTWIG
	clearflag FLAG_HIDE_SANDGEM_TOWN_ROWANS_LAB_BALL_CHIMCHAR
	clearflag FLAG_HIDE_SANDGEM_TOWN_ROWANS_LAB_BALL_PIPLUP
	end

SE_StartLab_EventScript_HideBallsIfPutAway::
	goto_if_lt VAR_SE_START_LAB_STATE, 3, SE_StartLab_EventScript_HideBallsIfPutAwayDone
	call SE_StartLab_EventScript_HideAllStartBalls
SE_StartLab_EventScript_HideBallsIfPutAwayDone::
	return

SE_StartLab_EventScript_HideAllStartBalls::
	setflag FLAG_HIDE_OAKS_LAB_START_BALL_BULBASAUR
	setflag FLAG_HIDE_OAKS_LAB_START_BALL_CHARMANDER
	setflag FLAG_HIDE_OAKS_LAB_START_BALL_SQUIRTLE
	setflag FLAG_HIDE_ELM_LAB_START_BALL_CHIKORITA
	setflag FLAG_HIDE_ELM_LAB_START_BALL_CYNDAQUIL
	setflag FLAG_HIDE_ELM_LAB_START_BALL_TOTODILE
	setflag FLAG_HIDE_BIRCH_LAB_START_BALL_TREECKO
	setflag FLAG_HIDE_BIRCH_LAB_START_BALL_TORCHIC
	setflag FLAG_HIDE_BIRCH_LAB_START_BALL_MUDKIP
	setflag FLAG_HIDE_SANDGEM_TOWN_ROWANS_LAB_BALL_TURTWIG
	setflag FLAG_HIDE_SANDGEM_TOWN_ROWANS_LAB_BALL_CHIMCHAR
	setflag FLAG_HIDE_SANDGEM_TOWN_ROWANS_LAB_BALL_PIPLUP
	return

SE_StartLab_EventScript_Intro::
	lockall
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	special GetPlayerStartRegion
	goto_if_eq VAR_RESULT, REGION_KANTO, SE_StartLab_EventScript_IntroKanto
	goto_if_eq VAR_RESULT, REGION_JOHTO, SE_StartLab_EventScript_IntroJohto
	goto_if_eq VAR_RESULT, REGION_SINNOH, SE_StartLab_EventScript_IntroSinnoh
	msgbox SE_StartLab_Text_WelcomeHoenn, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_1, 11, SE_StartLab_EventScript_WalkHoennFromReset
	call_if_ne VAR_TEMP_1, 11, SE_StartLab_EventScript_WalkHoennFromDoor
	goto SE_StartLab_EventScript_InviteAndRelease

SE_StartLab_EventScript_IntroKanto::
	msgbox SE_StartLab_Text_WelcomeKanto, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_1, 11, SE_StartLab_EventScript_WalkNorthFromReset
	call_if_ne VAR_TEMP_1, 11, SE_StartLab_EventScript_WalkNorthFromDoor
	goto SE_StartLab_EventScript_InviteAndRelease

SE_StartLab_EventScript_IntroJohto::
	msgbox SE_StartLab_Text_WelcomeJohto, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_1, 11, SE_StartLab_EventScript_WalkNorthFromReset
	call_if_ne VAR_TEMP_1, 11, SE_StartLab_EventScript_WalkNorthFromDoor
	goto SE_StartLab_EventScript_InviteAndRelease

SE_StartLab_EventScript_IntroSinnoh::
	msgbox SE_StartLab_Text_WelcomeSinnoh, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_1, 11, SE_StartLab_EventScript_WalkNorthFromReset
	call_if_ne VAR_TEMP_1, 11, SE_StartLab_EventScript_WalkNorthFromDoor
	goto SE_StartLab_EventScript_InviteAndRelease

SE_StartLab_EventScript_WalkHoennFromDoor::
	applymovement LOCALID_PLAYER, SE_StartLab_Movement_WalkUp7
	waitmovement 0
	return

SE_StartLab_EventScript_WalkHoennFromReset::
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp6
	waitmovement 0
	return

SE_StartLab_EventScript_WalkNorthFromDoor::
	applymovement LOCALID_PLAYER, SE_StartLab_Movement_WalkUp8
	waitmovement 0
	return

SE_StartLab_EventScript_WalkNorthFromReset::
	applymovement LOCALID_PLAYER, SE_StartLab_Movement_WalkUp7
	waitmovement 0
	return

SE_StartLab_EventScript_InviteAndRelease::
	msgbox SE_StartLab_Text_ChoosePartner, MSGBOX_DEFAULT
	setvar VAR_SE_START_LAB_STATE, 1
	releaseall
	end

SE_StartLab_EventScript_ProfessorTalk::
	lock
	faceplayer
	goto_if_lt VAR_SE_START_LAB_STATE, 2, SE_StartLab_EventScript_ProfessorInvite
	call_if_unset FLAG_SE_RECEIVED_START_POKEBALLS, SE_StartLab_EventScript_GiveStartPokeBalls
	msgbox SE_StartLab_Text_ExcellentChoice, MSGBOX_DEFAULT
	release
	end

@ - MMMM3 - Saves that already chose a partner can still collect the starting balls.
SE_StartLab_EventScript_CatchUpPokeBalls::
	goto_if_unset FLAG_GOT_POKEBALLS_FROM_OAK_AFTER_22_RIVAL, SE_StartLab_EventScript_CatchUpPokeBallsGive
	setflag FLAG_SE_RECEIVED_START_POKEBALLS
	return

SE_StartLab_EventScript_CatchUpPokeBallsGive::
	lock
	faceplayer
	call SE_StartLab_EventScript_GiveStartPokeBalls
	release
	end

SE_StartLab_EventScript_GiveStartPokeBalls::
	msgbox SE_StartLab_Text_TakeThesePokeBalls, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 5
	goto_if_eq VAR_RESULT, FALSE, SE_StartLab_EventScript_NoRoomForStartPokeBalls
	setflag FLAG_SE_RECEIVED_START_POKEBALLS
	msgbox SE_StartLab_Text_CatchPokemonWithPokeBalls, MSGBOX_DEFAULT
	return

SE_StartLab_EventScript_NoRoomForStartPokeBalls::
	msgbox SE_StartLab_Text_NoRoomForPokeBalls, MSGBOX_DEFAULT
	return

SE_StartLab_EventScript_ProfessorInvite::
	msgbox SE_StartLab_Text_ChoosePartner, MSGBOX_DEFAULT
	release
	end

SE_StartLab_EventScript_BulbasaurBall::
	setvar VAR_0x8004, SPECIES_BULBASAUR
	goto SE_StartLab_EventScript_TryBall
	end

SE_StartLab_EventScript_CharmanderBall::
	setvar VAR_0x8004, SPECIES_CHARMANDER
	goto SE_StartLab_EventScript_TryBall
	end

SE_StartLab_EventScript_SquirtleBall::
	setvar VAR_0x8004, SPECIES_SQUIRTLE
	goto SE_StartLab_EventScript_TryBall
	end

SE_StartLab_EventScript_ChikoritaBall::
	setvar VAR_0x8004, SPECIES_CHIKORITA
	goto SE_StartLab_EventScript_TryBall
	end

SE_StartLab_EventScript_CyndaquilBall::
	setvar VAR_0x8004, SPECIES_CYNDAQUIL
	goto SE_StartLab_EventScript_TryBall
	end

SE_StartLab_EventScript_TotodileBall::
	setvar VAR_0x8004, SPECIES_TOTODILE
	goto SE_StartLab_EventScript_TryBall
	end

SE_StartLab_EventScript_TreeckoBall::
	setvar VAR_0x8004, SPECIES_TREECKO
	goto SE_StartLab_EventScript_TryBall
	end

SE_StartLab_EventScript_TorchicBall::
	setvar VAR_0x8004, SPECIES_TORCHIC
	goto SE_StartLab_EventScript_TryBall
	end

SE_StartLab_EventScript_MudkipBall::
	setvar VAR_0x8004, SPECIES_MUDKIP
	goto SE_StartLab_EventScript_TryBall
	end

SE_StartLab_EventScript_TryBall::
	lock
	faceplayer
	goto_if_ge VAR_SE_START_LAB_STATE, 2, SE_StartLab_EventScript_AlreadyChose
	goto_if_ne VAR_SE_START_LAB_STATE, 1, SE_StartLab_EventScript_TalkToProfessorFirst
	showmonpic VAR_0x8004, 10, 3
	bufferspeciesname STR_VAR_1, VAR_0x8004
	msgbox SE_StartLab_Text_TakeStarter, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_StartLab_EventScript_DeclineStarter
	copyvar VAR_TEMP_TRANSFERRED_SPECIES, VAR_0x8004
	givemon VAR_0x8004, 5, ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, SE_StartLab_EventScript_StarterToParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, SE_StartLab_EventScript_StarterToPC
	hidemonpic
	msgbox gText_NoMoreRoomForPokemon, MSGBOX_DEFAULT
	release
	end

SE_StartLab_EventScript_DeclineStarter::
	hidemonpic
	release
	end

SE_StartLab_EventScript_AlreadyChose::
	msgbox SE_StartLab_Text_AlreadyChose, MSGBOX_DEFAULT
	release
	end

SE_StartLab_EventScript_TalkToProfessorFirst::
	msgbox SE_StartLab_Text_ChoosePartner, MSGBOX_DEFAULT
	release
	end

SE_StartLab_EventScript_StarterToParty::
	call SE_StartLab_EventScript_RecordStarter
	playfanfare MUS_OBTAIN_ITEM
	message SE_StartLab_Text_ReceivedStarter
	waitmessage
	waitfanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_StartLab_EventScript_StarterDone
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto SE_StartLab_EventScript_StarterDone
	end

SE_StartLab_EventScript_StarterToPC::
	call SE_StartLab_EventScript_RecordStarter
	playfanfare MUS_OBTAIN_ITEM
	message SE_StartLab_Text_ReceivedStarter
	waitmessage
	waitfanfare
	call Common_EventScript_TransferredToPC
	goto SE_StartLab_EventScript_StarterDone
	end

SE_StartLab_EventScript_RecordStarter::
	setflag FLAG_SYS_POKEMON_GET
	special GetPlayerStartRegion
	goto_if_ne VAR_RESULT, REGION_SINNOH, SE_StartLab_EventScript_RecordStarterDone
	setflag FLAG_SE_RECEIVED_SINNOH_STARTER
	call_if_eq VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TURTWIG, SE_StartLab_EventScript_RecordTurtwig
	call_if_eq VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CHIMCHAR, SE_StartLab_EventScript_RecordChimchar
	call_if_eq VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_PIPLUP, SE_StartLab_EventScript_RecordPiplup
SE_StartLab_EventScript_RecordStarterDone::
	return

SE_StartLab_EventScript_RecordTurtwig::
	setvar VAR_SE_SINNOH_STARTER, 1
	setvar VAR_SN_STARTER_MON, 0
	return

SE_StartLab_EventScript_RecordChimchar::
	setvar VAR_SE_SINNOH_STARTER, 2
	setvar VAR_SN_STARTER_MON, 1
	return

SE_StartLab_EventScript_RecordPiplup::
	setvar VAR_SE_SINNOH_STARTER, 3
	setvar VAR_SN_STARTER_MON, 2
	return

SE_StartLab_EventScript_StarterDone::
	hidemonpic
	msgbox SE_StartLab_Text_ExcellentChoice, MSGBOX_DEFAULT
	call SE_StartLab_EventScript_GiveStartPokeBalls
	setvar VAR_SE_START_LAB_STATE, 2
	release
	end

SE_StartLab_EventScript_LeaveHoenn::
	lockall
	call SE_StartLab_EventScript_PutBallsAway
	warp MAP_LITTLEROOT_TOWN, 7, 17
	waitstate
	releaseall
	end

SE_StartLab_EventScript_LeaveKanto::
	lockall
	call SE_StartLab_EventScript_PutBallsAway
	warp MAP_PALLET_TOWN, 16, 14
	waitstate
	releaseall
	end

SE_StartLab_EventScript_LeaveJohto::
	lockall
	call SE_StartLab_EventScript_PutBallsAway
	warp MAP_NEW_BARK_TOWN_HNS, 10, 10
	waitstate
	releaseall
	end

SE_StartLab_EventScript_LeaveSinnoh::
	lockall
	call SE_StartLab_EventScript_PutBallsAway
	warp MAP_SANDGEM_TOWN_SINNOH, 9, 9
	waitstate
	releaseall
	end

SE_StartLab_EventScript_PutBallsAway::
	call SE_StartLab_EventScript_HideAllStartBalls
	setvar VAR_SE_START_LAB_STATE, 3
	return

@ Before a partner is chosen, stepping onto an exit stops the player.
@ Show the warning before any professor movement. A wait on that turn can
@ stall on these lab maps and leave the player locked with no dialogue.
SE_StartLab_EventScript_BlockExit::
	lockall
	special GetPlayerStartRegion
	goto_if_eq VAR_RESULT, REGION_KANTO, SE_StartLab_EventScript_BlockExitKanto
	goto_if_eq VAR_RESULT, REGION_JOHTO, SE_StartLab_EventScript_BlockExitJohto
	goto_if_eq VAR_RESULT, REGION_SINNOH, SE_StartLab_EventScript_BlockExitSinnoh
	turnobject LOCALID_BIRCHS_LAB_BIRCH, DIR_SOUTH
	goto SE_StartLab_EventScript_BlockExitMsg
	end

SE_StartLab_EventScript_BlockExitKanto::
	turnobject LOCALID_OAKS_LAB_PROF_OAK, DIR_SOUTH
	goto SE_StartLab_EventScript_BlockExitMsg
	end

SE_StartLab_EventScript_BlockExitJohto::
	turnobject LOCALID_ELM, DIR_SOUTH
	goto SE_StartLab_EventScript_BlockExitMsg
	end

SE_StartLab_EventScript_BlockExitSinnoh::
	turnobject LOCALID_SANDGEM_LAB_ROWAN, DIR_SOUTH
	goto SE_StartLab_EventScript_BlockExitMsg
	end

SE_StartLab_EventScript_BlockExitMsg::
	msgbox SE_StartLab_Text_NoPartnerYet, MSGBOX_DEFAULT
	goto SE_StartLab_EventScript_BumpBack
	end

SE_StartLab_EventScript_BumpBack::
	closemessage
	specialvar VAR_RESULT, GetPlayerFacingDirection
	call_if_eq VAR_RESULT, DIR_SOUTH, SE_StartLab_EventScript_BumpNorth
	call_if_eq VAR_RESULT, DIR_NORTH, SE_StartLab_EventScript_BumpSouth
	call_if_eq VAR_RESULT, DIR_EAST, SE_StartLab_EventScript_BumpWest
	call_if_eq VAR_RESULT, DIR_WEST, SE_StartLab_EventScript_BumpEast
	releaseall
	end

SE_StartLab_EventScript_BumpNorth::
	applymovement LOCALID_PLAYER, SE_StartLab_Movement_WalkUp1
	waitmovement LOCALID_PLAYER
	return

SE_StartLab_EventScript_BumpSouth::
	applymovement LOCALID_PLAYER, SE_StartLab_Movement_WalkDown1
	waitmovement LOCALID_PLAYER
	return

SE_StartLab_EventScript_BumpWest::
	applymovement LOCALID_PLAYER, SE_StartLab_Movement_WalkLeft1
	waitmovement LOCALID_PLAYER
	return

SE_StartLab_EventScript_BumpEast::
	applymovement LOCALID_PLAYER, SE_StartLab_Movement_WalkRight1
	waitmovement LOCALID_PLAYER
	return

SE_StartLab_Movement_WalkUp1:
	walk_up
	step_end

SE_StartLab_Movement_WalkDown1:
	walk_down
	step_end

SE_StartLab_Movement_WalkLeft1:
	walk_left
	step_end

SE_StartLab_Movement_WalkRight1:
	walk_right
	step_end

SE_StartLab_Movement_WalkUp7:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SE_StartLab_Movement_WalkUp8:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SE_StartLab_Text_WelcomeKanto:
	.string "Welcome to the Kanto region {PLAYER}!$"

SE_StartLab_Text_WelcomeJohto:
	.string "Welcome to the Johto region {PLAYER}!$"

SE_StartLab_Text_WelcomeHoenn:
	.string "Welcome to the Hoenn region {PLAYER}!$"

SE_StartLab_Text_WelcomeSinnoh:
	.string "Welcome to the Sinnoh region {PLAYER}!$"

SE_StartLab_Text_ChoosePartner:
	.string "I heard you were coming by. Each\n"
	.string "trainer starting their journey gets\l"
	.string "to choose a partner to start with.\p"
	.string "Pick who you want to share your\n"
	.string "journey with.$"

SE_StartLab_Text_TakeStarter:
	.string "Take {STR_VAR_1}?$"

SE_StartLab_Text_ReceivedStarter:
	.string "{PLAYER} received {STR_VAR_1}!$"

SE_StartLab_Text_AlreadyChose:
	.string "You already chose a partner.$"

SE_StartLab_Text_ExcellentChoice:
	.string "Excellent choice! Your journey awaits$"

SE_StartLab_Text_TakeThesePokeBalls:
	.string "Take these POKé BALLS with you.\n"
	.string "You'll need them to catch POKéMON.$"

SE_StartLab_Text_CatchPokemonWithPokeBalls:
	.string "Weaken a wild POKéMON, then throw\n"
	.string "a POKé BALL to catch it.$"

SE_StartLab_Text_NoRoomForPokeBalls:
	.string "Your BAG is full. Make room, then\n"
	.string "come back for these POKé BALLS.$"

SE_StartLab_Text_NoPartnerYet:
	.string "Wait! You haven't chosen a partner yet!$"

@ After the start sequence, a professor offers a heal unless a story scene ran first.
SE_EventScript_ProfessorHealAsk::
	call SE_EventScript_ProfessorHealAskOrContinue
	release
	end

@ Returns when the player declines, so a professor can continue with other talk.
SE_EventScript_ProfessorHealAskOrContinue::
	msgbox SE_Text_ProfessorHealAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_ProfessorHealDeclined
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox SE_Text_ProfessorHealDone, MSGBOX_DEFAULT
	release
	end

SE_EventScript_ProfessorHealDeclined::
	return

SE_Text_ProfessorHealAsk:
	.string "Would you like me to heal your\n"
	.string "POKéMON?$"

SE_Text_ProfessorHealDone:
	.string "There. Your POKéMON are in perfect\n"
	.string "health.$"
