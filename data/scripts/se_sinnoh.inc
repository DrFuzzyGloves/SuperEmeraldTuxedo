@ Super Emerald: Sinnoh (post-story free world, maps from LiderMorti00's Sinnoh repo)

@ ---------------------------------------------------------------------------
@ Birch's Canalave Ticket (after the Johto League) and the ship from Slateport
SE_EventScript_BirchCanalaveTicket::
	goto_if_unset FLAG_SE_JOHTO_LEAGUE_CLEARED, Common_EventScript_NopReturn
	goto_if_set FLAG_SE_RECEIVED_CANALAVE_TICKET, Common_EventScript_NopReturn
	checkitem ITEM_CANALAVE_TICKET
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_BirchCanalaveTicketReceived
	msgbox SE_Text_BirchCanalaveTicket, MSGBOX_DEFAULT
	giveitem ITEM_CANALAVE_TICKET
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_BirchCanalaveTicketBagFull
SE_EventScript_BirchCanalaveTicketReceived::
	setflag FLAG_SE_RECEIVED_CANALAVE_TICKET
	msgbox SE_Text_BirchCanalaveTicketExplain, MSGBOX_DEFAULT
	release
	end

SE_EventScript_BirchCanalaveTicketBagFull::
	call Common_EventScript_BagIsFull
	release
	end

SE_Text_BirchCanalaveTicket:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Prof. Birch:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}! You're the\n"
	.string "champion of Johto now, too?\l"
	.string "That's incredible!\p"
	.string "Listen, I have a friend who is a\n"
	.string "Pokémon professor in Sinnoh.\l"
	.string "His name is Prof. Rowan.\p"
	.string "I told him all about you, and he\n"
	.string "said he'd love to meet you.\p"
	.string "So I got you this. Here!$"

SE_Text_BirchCanalaveTicketExplain:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Prof. Birch:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That Canalave Ticket\n"
	.string "gets you to Sinnoh. You can sail\l"
	.string "from Slateport, Olivine or Vermilion.\p"
	.string "Prof. Rowan's lab is in Sandgem Town.\n"
	.string "He looks stern, but he's a\l"
	.string "great researcher. Say hi for me!\p"
	.string "And don't worry about Kanto. It'll\n"
	.string "still be there when you get back.$"

SE_EventScript_SlateportOfferJohtoSinnoh::
	message SE_Text_SlateportWhere
	waitmessage
	dynmultipush SE_Text_ChoiceOlivine, 0
	dynmultipush SE_Text_ChoiceCanalave, 1
	dynmultistack 18, 6, FALSE, 2, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, SE_EventScript_SlateportToOlivine
	case 1, SE_EventScript_SlateportToCanalave
	return

SE_EventScript_SlateportToCanalave::
	goto_if_ne VAR_SE_SINNOH_ARRIVAL, 0, SE_EventScript_SlateportToCanalaveGo
	setvar VAR_SE_SINNOH_ARRIVAL, 1
SE_EventScript_SlateportToCanalaveGo::
	call SlateportCity_Harbor_EventScript_BoardFerry
	setvar VAR_SE_CRUISE_DEST, 4
	goto SE_EventScript_BoardTidal
	waitstate
	release
	end

SE_Text_SlateportWhere:
	.string "Where would you like to sail?$"

SE_Text_ChoiceCanalave:
	.string "Canalave$"

@ ---------------------------------------------------------------------------
@ Canalave City: ships to other regions leave from the north port, where Dawn
@ welcomes the player
SE_EventScript_HideCanalaveDawn::
	setflag FLAG_SE_HIDE_CANALAVE_DAWN
	return

SE_EventScript_ShowCanalaveDawn::
	clearflag FLAG_SE_HIDE_CANALAVE_DAWN
	return

SE_EventScript_CanalaveDawnScene::
	lockall
	turnobject LOCALID_CANALAVE_SE_DAWN, DIR_NORTH
	turnobject LOCALID_PLAYER, DIR_SOUTH
	msgbox SE_Text_DawnWelcome, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SE_SINNOH_ARRIVAL, 2
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_CANALAVE_SE_DAWN
	setflag FLAG_SE_HIDE_CANALAVE_DAWN
	fadescreen FADE_FROM_BLACK
	releaseall
	end

SE_Text_DawnWelcome:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Dawn:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hi! You must be {PLAYER}!\p"
	.string "I'm DAWN. I help Prof. Rowan with\n"
	.string "his research.\p"
	.string "Welcome to Sinnoh! The professor\n"
	.string "asked me to meet you at the port.\p"
	.string "His lab is in Sandgem Town, far to\n"
	.string "the south. He has a Pokémon he'd\l"
	.string "like to give you.\p"
	.string "Sinnoh has eight gyms and its own\n"
	.string "Pokémon League, too. Have fun!$"

SE_EventScript_CanalaveSailor::
	lock
	faceplayer
	setvar VAR_0x8008, 4
	goto SE_EventScript_ShipSailor
	end

SE_EventScript_CanalaveToSlateport::
	msgbox SFR_Text_VermilionSailorAllAboard, MSGBOX_DEFAULT
	closemessage
	playse SE_SHIP
	fadescreenspeed FADE_TO_BLACK, 12
	delay 60
	setvar VAR_SE_CRUISE_DEST, 2
	goto SE_EventScript_BoardTidal
	waitstate
	release
	end

SE_EventScript_CanalaveToOlivine::
	msgbox SFR_Text_VermilionSailorAllAboard, MSGBOX_DEFAULT
	closemessage
	playse SE_SHIP
	fadescreenspeed FADE_TO_BLACK, 12
	delay 60
	setvar VAR_SE_CRUISE_DEST, 1
	goto SE_EventScript_BoardTidal
	waitstate
	release
	end

@ ---------------------------------------------------------------------------
@ Sandgem Town: Professor Rowan gives a Sinnoh starter
SE_EventScript_Rowan::
	goto_if_le VAR_SE_START_LAB_STATE, 2, SE_StartLab_EventScript_ProfessorTalk
	call_if_unset FLAG_SE_RECEIVED_START_POKEBALLS, SE_StartLab_EventScript_CatchUpPokeBalls
	lock
	faceplayer
	goto_if_set FLAG_SE_RECEIVED_SINNOH_STARTER, SE_EventScript_RowanAfter
	goto_if_unset FLAG_HIDE_SANDGEM_TOWN_ROWANS_LAB_BALL_TURTWIG, SE_EventScript_RowanBalls
	msgbox SE_Text_RowanIntro, MSGBOX_DEFAULT
SE_EventScript_RowanChoose::
	message SE_Text_RowanWhich
	waitmessage
	dynmultipush SE_Text_ChoiceTurtwig, 0
	dynmultipush SE_Text_ChoiceChimchar, 1
	dynmultipush SE_Text_ChoicePiplup, 2
	dynmultistack 17, 4, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, SE_EventScript_RowanTurtwig
	case 1, SE_EventScript_RowanChimchar
	case 2, SE_EventScript_RowanPiplup
	goto SE_EventScript_RowanChoose
	end

SE_EventScript_RowanTurtwig::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TURTWIG
	bufferspeciesname STR_VAR_1, SPECIES_TURTWIG
	givemon SPECIES_TURTWIG, 5, ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, SE_EventScript_RowanNoRoom
	setvar VAR_SE_SINNOH_STARTER, 1
	setvar VAR_SN_STARTER_MON, 0
	goto SE_EventScript_RowanGave

SE_EventScript_RowanChimchar::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CHIMCHAR
	bufferspeciesname STR_VAR_1, SPECIES_CHIMCHAR
	givemon SPECIES_CHIMCHAR, 5, ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, SE_EventScript_RowanNoRoom
	setvar VAR_SE_SINNOH_STARTER, 2
	setvar VAR_SN_STARTER_MON, 1
	goto SE_EventScript_RowanGave

SE_EventScript_RowanPiplup::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_PIPLUP
	bufferspeciesname STR_VAR_1, SPECIES_PIPLUP
	givemon SPECIES_PIPLUP, 5, ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, SE_EventScript_RowanNoRoom
	setvar VAR_SE_SINNOH_STARTER, 3
	setvar VAR_SN_STARTER_MON, 2
	goto SE_EventScript_RowanGave

SE_EventScript_RowanGave::
	playfanfare MUS_OBTAIN_ITEM
	message SE_Text_ReceivedSinnohStarter
	waitmessage
	waitfanfare
	call_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Common_EventScript_TransferredToPC @ full party: say where it went
	setflag FLAG_SE_RECEIVED_SINNOH_STARTER
	msgbox SE_Text_RowanAfterGift, MSGBOX_DEFAULT
	release
	end

SE_EventScript_RowanNoRoom::
	msgbox SE_Text_RowanNoRoom, MSGBOX_DEFAULT
	release
	end

SE_EventScript_RowanBalls::
	msgbox SE_Text_RowanChooseFromBalls, MSGBOX_DEFAULT
	release
	end

SE_EventScript_RowanAfter::
	msgbox SE_Text_RowanAfter, MSGBOX_DEFAULT
	goto SE_EventScript_ProfessorHealAsk

SE_EventScript_RowanAssistant::
	msgbox SE_Text_RowanAssistant, MSGBOX_NPC
	end

SE_Text_RowanIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rowan:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} So you are {PLAYER}.\n"
	.string "I am Prof. Rowan.\p"
	.string "The champion of Hoenn and Johto…\n"
	.string "Your Pokémon trust you deeply.\p"
	.string "Sinnoh's Pokémon should meet a\n"
	.string "trainer like you.\p"
	.string "Choose one of these three. They are\n"
	.string "strong, and each holds an EVERSTONE.$"

SE_Text_RowanWhich:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Prof. Rowan:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Which Pokémon will you take?$"

SE_Text_ChoiceTurtwig:
	.string "Turtwig$"

SE_Text_ChoiceChimchar:
	.string "Chimchar$"

SE_Text_ChoicePiplup:
	.string "Piplup$"

SE_Text_ReceivedSinnohStarter:
	.string "{PLAYER} received {STR_VAR_1}!$"

SE_Text_RowanAfterGift:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rowan:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Take good care of it.\p"
	.string "Sinnoh's gym leaders and its\n"
	.string "Pokémon League will test you well.$"

SE_Text_RowanNoRoom:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rowan:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You have no room for another\n"
	.string "Pokémon. Make some room first.$"

SE_Text_RowanChooseFromBalls:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rowan:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Those three POKé BALLS\n"
	.string "are for you. Choose one.$"

SE_Text_RowanAfter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Rowan:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Pokémon and people grow\n"
	.string "together. Remember that.$"

SE_Text_RowanAssistant:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Dawn:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The professor looks stern,\n"
	.string "but he's really kind!$"

@ ---------------------------------------------------------------------------
@ Lucas, the Sinnoh rival (he takes the starter strong against the player's)
@ VAR_SE_LUCAS_STATE: 1 after Sandgem, 2 after Hearthome, 3 after Victory Road.
SE_EventScript_LucasSandgemOnTransition::
	setflag FLAG_SE_HIDE_LUCAS_SANDGEM
	goto_if_unset FLAG_SE_RECEIVED_SINNOH_STARTER, Common_EventScript_NopReturn
	goto_if_ne VAR_SE_LUCAS_STATE, 0, Common_EventScript_NopReturn
	clearflag FLAG_SE_HIDE_LUCAS_SANDGEM
	return

SE_EventScript_LucasHearthomeOnTransition::
	setflag FLAG_SE_HIDE_LUCAS_HEARTHOME
	goto_if_ne VAR_SE_LUCAS_STATE, 1, Common_EventScript_NopReturn
	clearflag FLAG_SE_HIDE_LUCAS_HEARTHOME
	return

SE_EventScript_LucasVictoryRoadOnTransition::
	setflag FLAG_SE_HIDE_LUCAS_VICTORY_ROAD
	goto_if_unset FLAG_SE_RECEIVED_SINNOH_STARTER, Common_EventScript_NopReturn
	goto_if_ge VAR_SE_LUCAS_STATE, 3, Common_EventScript_NopReturn
	clearflag FLAG_SE_HIDE_LUCAS_VICTORY_ROAD
	return

SE_EventScript_LucasSandgem::
	lock
	faceplayer
	playbgm MUS_ENCOUNTER_BRENDAN, FALSE
	msgbox SE_Text_LucasSandgemIntro, MSGBOX_DEFAULT
	goto_if_eq VAR_SE_SINNOH_STARTER, 2, SE_EventScript_LucasSandgemEmpoleon
	goto_if_eq VAR_SE_SINNOH_STARTER, 3, SE_EventScript_LucasSandgemTorterra
	trainerbattle_no_intro TRAINER_SE_LUCAS_1_INFERNAPE, SE_Text_LucasSandgemDefeat
	goto SE_EventScript_LucasSandgemWon

SE_EventScript_LucasSandgemEmpoleon::
	trainerbattle_no_intro TRAINER_SE_LUCAS_1_EMPOLEON, SE_Text_LucasSandgemDefeat
	goto SE_EventScript_LucasSandgemWon

SE_EventScript_LucasSandgemTorterra::
	trainerbattle_no_intro TRAINER_SE_LUCAS_1_TORTERRA, SE_Text_LucasSandgemDefeat
	goto SE_EventScript_LucasSandgemWon

SE_EventScript_LucasSandgemWon::
	msgbox SE_Text_LucasSandgemAfter, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SE_LUCAS_STATE, 1
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SANDGEM_SE_LUCAS
	setflag FLAG_SE_HIDE_LUCAS_SANDGEM
	fadescreen FADE_FROM_BLACK
	release
	end

SE_EventScript_LucasHearthome::
	lock
	faceplayer
	playbgm MUS_ENCOUNTER_BRENDAN, FALSE
	msgbox SE_Text_LucasHearthomeIntro, MSGBOX_DEFAULT
	goto_if_eq VAR_SE_SINNOH_STARTER, 2, SE_EventScript_LucasHearthomeEmpoleon
	goto_if_eq VAR_SE_SINNOH_STARTER, 3, SE_EventScript_LucasHearthomeTorterra
	trainerbattle_no_intro TRAINER_SE_LUCAS_2_INFERNAPE, SE_Text_LucasHearthomeDefeat
	goto SE_EventScript_LucasHearthomeWon

SE_EventScript_LucasHearthomeEmpoleon::
	trainerbattle_no_intro TRAINER_SE_LUCAS_2_EMPOLEON, SE_Text_LucasHearthomeDefeat
	goto SE_EventScript_LucasHearthomeWon

SE_EventScript_LucasHearthomeTorterra::
	trainerbattle_no_intro TRAINER_SE_LUCAS_2_TORTERRA, SE_Text_LucasHearthomeDefeat
	goto SE_EventScript_LucasHearthomeWon

SE_EventScript_LucasHearthomeWon::
	msgbox SE_Text_LucasHearthomeAfter, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SE_LUCAS_STATE, 2
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_HEARTHOME_SE_LUCAS
	setflag FLAG_SE_HIDE_LUCAS_HEARTHOME
	fadescreen FADE_FROM_BLACK
	release
	end

SE_EventScript_LucasVictoryRoad::
	lock
	faceplayer
	playbgm MUS_ENCOUNTER_BRENDAN, FALSE
	msgbox SE_Text_LucasVictoryRoadIntro, MSGBOX_DEFAULT
	goto_if_eq VAR_SE_SINNOH_STARTER, 2, SE_EventScript_LucasVictoryRoadEmpoleon
	goto_if_eq VAR_SE_SINNOH_STARTER, 3, SE_EventScript_LucasVictoryRoadTorterra
	trainerbattle_no_intro TRAINER_SE_LUCAS_3_INFERNAPE, SE_Text_LucasVictoryRoadDefeat
	goto SE_EventScript_LucasVictoryRoadWon

SE_EventScript_LucasVictoryRoadEmpoleon::
	trainerbattle_no_intro TRAINER_SE_LUCAS_3_EMPOLEON, SE_Text_LucasVictoryRoadDefeat
	goto SE_EventScript_LucasVictoryRoadWon

SE_EventScript_LucasVictoryRoadTorterra::
	trainerbattle_no_intro TRAINER_SE_LUCAS_3_TORTERRA, SE_Text_LucasVictoryRoadDefeat
	goto SE_EventScript_LucasVictoryRoadWon

SE_EventScript_LucasVictoryRoadWon::
	msgbox SE_Text_LucasVictoryRoadAfter, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SE_LUCAS_STATE, 3
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_VICTORYROAD_SE_LUCAS
	setflag FLAG_SE_HIDE_LUCAS_VICTORY_ROAD
	fadescreen FADE_FROM_BLACK
	release
	end

SE_Text_LucasSandgemIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lucas:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hey, you're {PLAYER}, right?\p"
	.string "I'm Lucas. I help Prof. Rowan\n"
	.string "with his Pokédex.\p"
	.string "The professor gave you a Pokémon?\n"
	.string "Then I got the one that beats it!\p"
	.string "Let's see how a champion battles!$"

SE_Text_LucasSandgemDefeat:
	.string "Wow… That's a champion for you.$"

SE_Text_LucasSandgemAfter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lucas:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Prof. Rowan gave me a field study:\n"
	.string "How Pokémon change between the\l"
	.string "coast, the cities and the mountains.\p"
	.string "It's just lab homework for now, but\n"
	.string "I'll fill in the Pokédex on the way.\p"
	.string "Next time, I'll be stronger!$"

SE_Text_LucasHearthomeIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lucas:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}! Here in Hearthome?\p"
	.string "My field study is going great. The\n"
	.string "same species act differently in the\l"
	.string "snow, by the sea, in the city…\p"
	.string "I built my team around what I saw.\n"
	.string "Let's battle again!$"

SE_Text_LucasHearthomeDefeat:
	.string "Still not enough…$"

SE_Text_LucasHearthomeAfter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lucas:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You and your Pokémon really are\n"
	.string "something else.\p"
	.string "I'll see you near the Pokémon\n"
	.string "LEAGUE. Don't lose before then!$"

SE_Text_LucasVictoryRoadIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lucas:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} There you are, {PLAYER}.\p"
	.string "I finished my study. My conclusion:\n"
	.string "Pokémon grow to fit where they live,\l"
	.string "and trainers do too.\p"
	.string "You've trained in four regions, so\n"
	.string "you're the perfect test.\p"
	.string "The Pokémon League is right behind\n"
	.string "me. One last battle before you go!$"

SE_Text_LucasVictoryRoadDefeat:
	.string "…Okay. You win, fair and square.$"

SE_Text_LucasVictoryRoadAfter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lucas:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Looks like my conclusion holds. I'll\n"
	.string "send it to Prof. Rowan today.\p"
	.string "Go show the Elite Four and Cynthia\n"
	.string "what you can do.\p"
	.string "Prof. Rowan will be proud of us both!$"

SE_EventScript_SinnohLeader_Roark::
	trainerbattle_single TRAINER_SE_LEADER_ROARK, SE_Text_RoarkIntro, SE_Text_RoarkDefeat, SE_EventScript_RoarkDefeated, NO_MUSIC
	goto_if_unset FLAG_SE_RECEIVED_SINNOH_TM1, SE_EventScript_RoarkGiveTM
	msgbox SE_Text_RoarkPost, MSGBOX_DEFAULT
	release
	end

SE_EventScript_RoarkDefeated::
	message SE_Text_ReceivedRoarkBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_SINNOH_BADGE1_GET
	call Common_EventScript_RegionObedienceMessage
	goto SE_EventScript_RoarkGiveTM
	end

SE_EventScript_RoarkGiveTM::
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, TYPE_ROCK
	call Common_EventScript_TryGiveGymLeaderTM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SE_RECEIVED_SINNOH_TM1
	release
	end

SE_Text_RoarkIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Roark:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Welcome! I'm Roark, the\nOREBURGH gym leader.\pI heard a champion was coming.\nMy rock Pokémon are ready!$"

SE_Text_RoarkDefeat:
	.string "Whoa… You're the real deal.\nHere's the Coal Badge!$"

SE_Text_RoarkPost:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Roark:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Rock Pokémon are as tough as the\nOREBURGH MINE. Visit anytime!$"

SE_Text_ReceivedRoarkBadge:
	.string "{PLAYER} received the Coal Badge\nfrom Roark.$"

SE_EventScript_SinnohLeader_Gardenia::
	trainerbattle_single TRAINER_SE_LEADER_GARDENIA, SE_Text_GardeniaIntro, SE_Text_GardeniaDefeat, SE_EventScript_GardeniaDefeated, NO_MUSIC
	goto_if_unset FLAG_SE_RECEIVED_SINNOH_TM2, SE_EventScript_GardeniaGiveTM
	msgbox SE_Text_GardeniaPost, MSGBOX_DEFAULT
	release
	end

SE_EventScript_GardeniaDefeated::
	message SE_Text_ReceivedGardeniaBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_SINNOH_BADGE2_GET
	call Common_EventScript_RegionObedienceMessage
	goto SE_EventScript_GardeniaGiveTM
	end

SE_EventScript_GardeniaGiveTM::
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, TYPE_GRASS
	call Common_EventScript_TryGiveGymLeaderTM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SE_RECEIVED_SINNOH_TM2
	release
	end

SE_Text_GardeniaIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gardenia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'm Gardenia, the Eterna Gym leader!\pMy grass Pokémon have grown strong\njust like the Eterna Forest!$"

SE_Text_GardeniaDefeat:
	.string "Amazing! You deserve the Forest\nBadge!$"

SE_Text_GardeniaPost:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gardenia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The Eterna Forest is my favorite\nplace. You should visit it!$"

SE_Text_ReceivedGardeniaBadge:
	.string "{PLAYER} received the Forest Badge\nfrom Gardenia.$"

SE_EventScript_SinnohLeader_Maylene::
	trainerbattle_single TRAINER_SE_LEADER_MAYLENE, SE_Text_MayleneIntro, SE_Text_MayleneDefeat, SE_EventScript_MayleneDefeated, NO_MUSIC
	goto_if_unset FLAG_SE_RECEIVED_SINNOH_TM3, SE_EventScript_MayleneGiveTM
	msgbox SE_Text_MaylenePost, MSGBOX_DEFAULT
	release
	end

SE_EventScript_MayleneDefeated::
	message SE_Text_ReceivedMayleneBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_SINNOH_BADGE3_GET
	call Common_EventScript_RegionObedienceMessage
	goto SE_EventScript_MayleneGiveTM
	end

SE_EventScript_MayleneGiveTM::
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, TYPE_FIGHTING
	call Common_EventScript_TryGiveGymLeaderTM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SE_RECEIVED_SINNOH_TM3
	release
	end

SE_Text_MayleneIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Maylene:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'm Maylene, Veilstone's gym leader.\pI train my body and spirit with my\nfighting Pokémon. Let's go!$"

SE_Text_MayleneDefeat:
	.string "I lost… Please take the Cobble\nBadge.$"

SE_Text_MaylenePost:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Maylene:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I still have a lot to learn.\nThank you for the battle.$"

SE_Text_ReceivedMayleneBadge:
	.string "{PLAYER} received the Cobble Badge\nfrom Maylene.$"

SE_EventScript_SinnohLeader_Wake::
	trainerbattle_single TRAINER_SE_LEADER_WAKE, SE_Text_WakeIntro, SE_Text_WakeDefeat, SE_EventScript_WakeDefeated, NO_MUSIC
	goto_if_unset FLAG_SE_RECEIVED_SINNOH_TM4, SE_EventScript_WakeGiveTM
	msgbox SE_Text_WakePost, MSGBOX_DEFAULT
	release
	end

SE_EventScript_WakeDefeated::
	message SE_Text_ReceivedWakeBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_SINNOH_BADGE4_GET
	call Common_EventScript_RegionObedienceMessage
	goto SE_EventScript_WakeGiveTM
	end

SE_EventScript_WakeGiveTM::
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, TYPE_WATER
	call Common_EventScript_TryGiveGymLeaderTM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SE_RECEIVED_SINNOH_TM4
	release
	end

SE_Text_WakeIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Crasher Wake:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} WAHAHAHA! I'm Crasher Wake!\pMy water Pokémon will wash you\naway! Here comes the wave!$"

SE_Text_WakeDefeat:
	.string "You crashed right through me!\nThe Fen Badge is yours!$"

SE_Text_WakePost:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Crasher Wake:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} WAHAHA! What a splash of a battle!$"

SE_Text_ReceivedWakeBadge:
	.string "{PLAYER} received the Fen Badge\nfrom Wake.$"

SE_EventScript_SinnohLeader_Fantina::
	trainerbattle_single TRAINER_SE_LEADER_FANTINA, SE_Text_FantinaIntro, SE_Text_FantinaDefeat, SE_EventScript_FantinaDefeated, NO_MUSIC
	goto_if_unset FLAG_SE_RECEIVED_SINNOH_TM5, SE_EventScript_FantinaGiveTM
	msgbox SE_Text_FantinaPost, MSGBOX_DEFAULT
	release
	end

SE_EventScript_FantinaDefeated::
	message SE_Text_ReceivedFantinaBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_SINNOH_BADGE5_GET
	call Common_EventScript_RegionObedienceMessage
	goto SE_EventScript_FantinaGiveTM
	end

SE_EventScript_FantinaGiveTM::
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, TYPE_GHOST
	call Common_EventScript_TryGiveGymLeaderTM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SE_RECEIVED_SINNOH_TM5
	release
	end

SE_Text_FantinaIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Fantina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I am Fantina, Hearthome's gym\nleader.\pMy ghost Pokémon will dance you\ninto defeat!$"

SE_Text_FantinaDefeat:
	.string "Magnifique! Take the Relic Badge.$"

SE_Text_FantinaPost:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Fantina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Your Pokémon dance beautifully!$"

SE_Text_ReceivedFantinaBadge:
	.string "{PLAYER} received the Relic Badge\nfrom Fantina.$"

SE_EventScript_SinnohLeader_Byron::
	trainerbattle_single TRAINER_SE_LEADER_BYRON, SE_Text_ByronIntro, SE_Text_ByronDefeat, SE_EventScript_ByronDefeated, NO_MUSIC
	goto_if_unset FLAG_SE_RECEIVED_SINNOH_TM6, SE_EventScript_ByronGiveTM
	msgbox SE_Text_ByronPost, MSGBOX_DEFAULT
	release
	end

SE_EventScript_ByronDefeated::
	message SE_Text_ReceivedByronBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_SINNOH_BADGE6_GET
	call Common_EventScript_RegionObedienceMessage
	goto SE_EventScript_ByronGiveTM
	end

SE_EventScript_ByronGiveTM::
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, TYPE_STEEL
	call Common_EventScript_TryGiveGymLeaderTM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SE_RECEIVED_SINNOH_TM6
	release
	end

SE_Text_ByronIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Byron:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'm Byron, Canalave's gym leader\nand Roark's father!\pMy steel Pokémon are unbreakable!$"

SE_Text_ByronDefeat:
	.string "Gwahaha! Splendid! The Mine\nBadge is yours!$"

SE_Text_ByronPost:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Byron:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Tell Roark his father lost to\na great trainer!$"

SE_Text_ReceivedByronBadge:
	.string "{PLAYER} received the Mine Badge\nfrom Byron.$"

SE_EventScript_SinnohLeader_Candice::
	trainerbattle_single TRAINER_SE_LEADER_CANDICE, SE_Text_CandiceIntro, SE_Text_CandiceDefeat, SE_EventScript_CandiceDefeated, NO_MUSIC
	goto_if_unset FLAG_SE_RECEIVED_SINNOH_TM7, SE_EventScript_CandiceGiveTM
	msgbox SE_Text_CandicePost, MSGBOX_DEFAULT
	release
	end

SE_EventScript_CandiceDefeated::
	message SE_Text_ReceivedCandiceBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_SINNOH_BADGE7_GET
	call Common_EventScript_RegionObedienceMessage
	goto SE_EventScript_CandiceGiveTM
	end

SE_EventScript_CandiceGiveTM::
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, TYPE_ICE
	call Common_EventScript_TryGiveGymLeaderTM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SE_RECEIVED_SINNOH_TM7
	release
	end

SE_Text_CandiceIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Candice:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'm Candice, Snowpoint's gym leader!\pFocus! My ice Pokémon are all\nfired up!$"

SE_Text_CandiceDefeat:
	.string "Wow, you're great! Here's the\nICICLE badge!$"

SE_Text_CandicePost:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Candice:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'll keep focusing hard!$"

SE_Text_ReceivedCandiceBadge:
	.string "{PLAYER} received the Icicle Badge\nfrom Candice.$"

SE_EventScript_SinnohLeader_Volkner::
	trainerbattle_single TRAINER_SE_LEADER_VOLKNER, SE_Text_VolknerIntro, SE_Text_VolknerDefeat, SE_EventScript_VolknerDefeated, NO_MUSIC
	goto_if_unset FLAG_SE_RECEIVED_SINNOH_TM8, SE_EventScript_VolknerGiveTM
	msgbox SE_Text_VolknerPost, MSGBOX_DEFAULT
	release
	end

SE_EventScript_VolknerDefeated::
	message SE_Text_ReceivedVolknerBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_SINNOH_BADGE8_GET
	call Common_EventScript_RegionObedienceMessage
	goto SE_EventScript_VolknerGiveTM
	end

SE_EventScript_VolknerGiveTM::
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, TYPE_ELECTRIC
	call Common_EventScript_TryGiveGymLeaderTM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SE_RECEIVED_SINNOH_TM8
	release
	end

SE_Text_VolknerIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Volkner:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'm Volkner, Sunyshore's gym leader.\pI was bored of battles… Show me\nsomething that sparks!$"

SE_Text_VolknerDefeat:
	.string "…That was fun. You earned the\nBEACON badge.$"

SE_Text_VolknerPost:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Volkner:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Go on to the Pokémon League.\nCynthia is waiting.$"

SE_Text_ReceivedVolknerBadge:
	.string "{PLAYER} received the Beacon Badge\nfrom Volkner.$"

@ ---------------------------------------------------------------------------
@ Pokémon League
SE_SinnohLeague_OnWarp::
	map_script_2 VAR_TEMP_1, 0, SE_SinnohLeague_TurnPlayerNorth
	.2byte 0

SE_SinnohLeague_TurnPlayerNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

SE_SinnohLeague_OpenDoor::
	setmetatile 6, 1, METATILE_EliteFour_OpenDoor_Frame, FALSE
	setmetatile 6, 2, METATILE_EliteFour_OpenDoor_Opening, FALSE
	return

SE_SinnohAaronRoom_OnLoad::
	call_if_set FLAG_SN_DEFEATED_ELITE_4_SIDNEY, SE_SinnohLeague_OpenDoor
	end

SE_SinnohBerthaRoom_OnLoad::
	call_if_set FLAG_SN_DEFEATED_ELITE_4_PHOEBE, SE_SinnohLeague_OpenDoor
	end

SE_SinnohFlintRoom_OnLoad::
	call_if_set FLAG_SN_DEFEATED_ELITE_4_GLACIA, SE_SinnohLeague_OpenDoor
	end

SE_SinnohLucianRoom_OnLoad::
	call_if_set FLAG_SN_DEFEATED_ELITE_4_DRAKE, SE_SinnohLeague_OpenDoor
	end

SE_SinnohNorthPC_OnTransition::
	setrespawn HEAL_LOCATION_POKEMON_LEAGUE_NORTH_SINNOH
	@ the guards stand in front of the door until they let the player through (as in EVER GRANDE)
	call_if_unset FLAG_SN_ENTERED_ELITE_FOUR, SE_SinnohNorthPC_GuardsBlockDoor
	clearflag FLAG_SN_DEFEATED_ELITE_4_SIDNEY
	clearflag FLAG_SN_DEFEATED_ELITE_4_PHOEBE
	clearflag FLAG_SN_DEFEATED_ELITE_4_GLACIA
	clearflag FLAG_SN_DEFEATED_ELITE_4_DRAKE
	end

SE_SinnohNorthPC_GuardsBlockDoor:
	setobjectxyperm LOCALID_POKEMON_LEAGUE_NORTH_POKEMON_CENTER_1F_LEAGUE_GUARD_1, 9, 2
	setobjectxyperm LOCALID_POKEMON_LEAGUE_NORTH_POKEMON_CENTER_1F_LEAGUE_GUARD_2, 10, 2
	return

PokemonLeague_ChampionRoom_sinnoh_MapScripts::
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SE_SinnohLeague_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SE_SinnohChampion_OnFrame
	.byte 0

SE_SinnohChampion_OnFrame::
	map_script_2 VAR_TEMP_1, 0, SE_SinnohChampion_EnterRoom
	.2byte 0

SE_SinnohChampion_EnterRoom::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp4
	waitmovement 0
	delay 40
	applymovement LOCALID_PLAYER, SE_SinnohChampion_Movement_Approach
	waitmovement 0
	setvar VAR_TEMP_1, 1
	playbgm MUS_DPP_VS_CYNTHIA, FALSE
	goto_if_set FLAG_SE_SINNOH_LEAGUE_CLEARED, SE_SinnohChampion_Rematch
	msgbox SE_Text_CynthiaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_SE_CHAMPION_CYNTHIA, SE_Text_CynthiaDefeat
SE_SinnohChampion_AfterBattle::
	setflag FLAG_DAILY_SE_SINNOH_LEAGUE
	playse SE_DOOR
	setmetatile 6, 1, METATILE_EliteFour_OpenDoorChampion_Frame, FALSE
	setmetatile 6, 2, METATILE_EliteFour_OpenDoorChampion_Opening, FALSE
	special DrawWholeMapView
	msgbox SE_Text_CynthiaPost, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_SN_CHAMP_CYNTHIA, SE_SinnohChampion_Movement_CynthiaExitStart
	applymovement LOCALID_PLAYER, SE_SinnohChampion_Movement_Approach
	waitmovement 0
	applymovement LOCALID_SN_CHAMP_CYNTHIA, SE_SinnohChampion_Movement_CynthiaExit
	applymovement LOCALID_PLAYER, SE_SinnohChampion_Movement_PlayerExit
	waitmovement 0
	warp MAP_POKEMON_LEAGUE_HALL_OF_FAME_ROOM_SINNOH, 7, 16
	waitstate
	releaseall
	end

SE_SinnohChampion_Rematch::
	msgbox SE_Text_CynthiaRematchIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_SE_CHAMPION_CYNTHIA_REMATCH, SE_Text_CynthiaRematchDefeat
	goto SE_SinnohChampion_AfterBattle

SE_SinnohChampion_Movement_Approach:
	walk_up
	walk_up
	step_end

SE_SinnohChampion_Movement_PlayerExit:
	walk_up
	delay_16
	walk_up
	delay_8
	set_invisible
	step_end

SE_SinnohChampion_Movement_CynthiaExitStart:
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

SE_SinnohChampion_Movement_CynthiaExit:
	walk_up
	delay_8
	set_invisible
	step_end

SE_Text_CynthiaIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cynthia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'm Cynthia, the champion of the\n"
	.string "Sinnoh Pokémon League.\p"
	.string "I heard about you, {PLAYER}. The\n"
	.string "champion of Hoenn and Johto…\p"
	.string "There's something about you that\n"
	.string "makes me want to battle with all\l"
	.string "my strength.\p"
	.string "As the champion, I accept your\n"
	.string "challenge!$"

SE_Text_CynthiaRematchIntro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Cynthia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}, welcome back.\p"
	.string "I haven't forgotten our last battle.\n"
	.string "I've been training ever since.\p"
	.string "This time, I won't hold back\n"
	.string "anything. Let's begin!$"

SE_Text_CynthiaRematchDefeat:
	.string "You won again…\p"
	.string "You're still the most powerful\n"
	.string "trainer I know.$"

SE_Text_CynthiaDefeat:
	.string "Just a moment ago, you were the\n"
	.string "most powerful challenger.\p"
	.string "And just now, you became the most\n"
	.string "powerful of all trainers!$"

SE_Text_CynthiaPost:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Cynthia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That was wonderful.\p"
	.string "You and your Pokémon have a bond\n"
	.string "that I can feel from here.\p"
	.string "Come. Let's record your name in the\n"
	.string "Hall of Fame.$"

PokemonLeague_HallOfFameRoom_sinnoh_MapScripts::
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SE_SinnohLeague_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SE_SinnohHallOfFame_OnFrame
	map_script MAP_SCRIPT_ON_TRANSITION, SE_SinnohHallOfFame_OnTransition
	.byte 0

SE_SinnohHallOfFame_OnTransition::
	setflag FLAG_SN_HIDE_HOF_ROWAN
	end

SE_SinnohHallOfFame_OnFrame::
	map_script_2 VAR_TEMP_1, 0, SE_SinnohHallOfFame_Enter
	.2byte 0

SE_SinnohHallOfFame_Enter::
	lockall
	applymovement LOCALID_SN_HOF_CYNTHIA, SE_SinnohHallOfFame_Movement_Walk
	applymovement LOCALID_PLAYER, SE_SinnohHallOfFame_Movement_Walk
	waitmovement 0
	applymovement LOCALID_SN_HOF_CYNTHIA, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox SE_Text_CynthiaHallOfFame, MSGBOX_DEFAULT
	call SE_EventScript_AwardRegionTicket
	closemessage
	applymovement LOCALID_SN_HOF_CYNTHIA, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	setvar VAR_TEMP_1, 1
	setflag FLAG_SE_SINNOH_LEAGUE_CLEARED
	setflag FLAG_SN_ENTERED_ELITE_FOUR
	setrespawn HEAL_LOCATION_SANDGEM_TOWN_SINNOH
	setvar VAR_0x8004, 2 @ Sinnoh League ribbon
	special SE_GiveLeagueRibbon
	fadescreenspeed FADE_TO_BLACK, 24
	special EnterHallOfFame
	waitstate
	releaseall
	end

SE_SinnohHallOfFame_Movement_Walk:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SE_Text_CynthiaHallOfFame:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Cynthia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} This is where the names of\n"
	.string "the champions and their Pokémon\l"
	.string "are recorded forever.\p"
	.string "Hoenn, Johto and now Sinnoh…\n"
	.string "Your journey is truly legendary.$"

@ ---------------------------------------------------------------------------
@ Canalave City map scripts (Dawn's welcome)
CanalaveCity_sinnoh_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SE_CanalaveCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SE_CanalaveCity_OnFrame
	.byte 0

SE_CanalaveCity_OnTransition::
	setrespawn HEAL_LOCATION_CANALAVE_CITY_SINNOH
	end

SE_CanalaveCity_OnFrame::
	map_script_2 VAR_SE_SINNOH_ARRIVAL, 1, SE_EventScript_CanalaveDawnScene
	.2byte 0

@ ---------------------------------------------------------------------------
@ Runs on every map transition in Sinnoh (from script.c)
SE_EventScript_SinnohOnTransition::
	call_if_ne VAR_SE_SINNOH_ARRIVAL, 1, SE_EventScript_HideCanalaveDawn
	call_if_eq VAR_SE_SINNOH_ARRIVAL, 1, SE_EventScript_ShowCanalaveDawn
	call SE_EventScript_LucasSandgemOnTransition
	call SE_EventScript_LucasHearthomeOnTransition
	call SE_EventScript_LucasVictoryRoadOnTransition
	call SE_EventScript_SinnohLegendaries
	call SE_EventScript_RileyOnTransition
	@ Super Emerald: BYRON and MAYLENE are at their GYMS after the story, not at Iron Island or Snowpoint
	setflag FLAG_SE_HIDE_IRON_ISLAND_BYRON
	setflag FLAG_SE_HIDE_SNOWPOINT_MAYLENE
	end

@ ---------------------------------------------------------------------------
@ Riley waits outside Iron Island with the Riolu Egg (the story escort is skipped)
SE_EventScript_RileyOnTransition::
	setflag FLAG_SN_HIDE_IRON_RILEY
	goto_if_set FLAG_SN_RECEIVED_RIOLU_EGG, Common_EventScript_NopReturn
	clearflag FLAG_SN_HIDE_IRON_RILEY
	return

SE_EventScript_RileyEgg::
	lock
	faceplayer
	msgbox SE_Text_RileyEgg, MSGBOX_DEFAULT
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SE_EventScript_RileyEggNoRoom
	giveegg SPECIES_RIOLU
	playfanfare MUS_OBTAIN_ITEM
	message SE_Text_RileyGotEgg
	waitfanfare
	waitmessage
	setflag FLAG_SN_RECEIVED_RIOLU_EGG
	msgbox SE_Text_RileyEggBye, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SN_HIDE_IRON_RILEY
	fadescreen FADE_FROM_BLACK
	release
	end

SE_EventScript_RileyEggNoRoom::
	msgbox SE_Text_RileyEggNoRoom, MSGBOX_DEFAULT
	release
	end

SE_Text_RileyEgg:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Riley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} So you're the champion from\n"
	.string "Hoenn challenging Sinnoh. I'm Riley.\p"
	.string "I have a Pokémon egg here.\n"
	.string "Would you take it with you?$"

SE_Text_RileyGotEgg:
	.string "{PLAYER} received an egg from Riley!$"

SE_Text_RileyEggBye:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Riley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Show the Pokémon inside the\n"
	.string "egg all sorts of new places.\p"
	.string "I'll be training at the Battleground.\n"
	.string "Let's meet again!$"

SE_Text_RileyEggNoRoom:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Riley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Your party is full.\n"
	.string "Come back when you have room.$"

@ Super Emerald: NPCs that had nothing to say
SE_EventScript_RowanAideA::
	msgbox SE_EventScript_RowanAideA_Text, MSGBOX_NPC
	end

SE_EventScript_RowanAideA_Text:
	.string "Prof. Rowan studies how Pokémon\n"
	.string "evolve.\p"
	.string "He says evolution is a mystery\n"
	.string "we've barely begun to solve.$"

SE_EventScript_RowanAideB::
	msgbox SE_EventScript_RowanAideB_Text, MSGBOX_NPC
	end

SE_EventScript_RowanAideB_Text:
	.string "Prof. Rowan looks scary, but he\n"
	.string "really cares about Pokémon!$"


@ ---------------------------------------------------------------
@ Super Emerald: access to the Hall of Origin, Rock Peak Ruins and
@ Iceberg Ruins (postgame, after the SINNOH LEAGUE)
@ ---------------------------------------------------------------
SE_EventScript_SpearPillarAltar::
	lockall
	call_if_set FLAG_SE_CORONET_STARTED, SE_Coronet_ReadPillar
	goto_if_unset FLAG_SE_SINNOH_LEAGUE_CLEARED, SE_EventScript_SpearPillarAltarSealed
	goto_if_set FLAG_SN_DONE_ARCEUS, SE_EventScript_SpearPillarAltarAfterArceus
SE_EventScript_SpearPillarAltarOpen::
	msgbox SE_Text_SpearPillarAltarStairs, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_RuinsEntranceEnd
	playse SE_M_DETECT
	waitse
	fadescreen FADE_TO_WHITE
	warp MAP_HALL_OF_ORIGIN_SINNOH, 0
	waitstate
	releaseall
	end

@ After Arceus: the stairs still appear while the Plates quest is open, so its reward is never lost (AUDIT pass 61)
SE_EventScript_SpearPillarAltarAfterArceus::
	goto_if_unset FLAG_SE_PLATES_STARTED, SE_EventScript_SpearPillarAltarQuiet
	goto_if_set FLAG_SE_PLATES_REWARD, SE_EventScript_SpearPillarAltarQuiet
	goto SE_EventScript_SpearPillarAltarOpen

SE_Coronet_ReadPillar:
	goto_if_set FLAG_SE_CORONET_PILLAR_NOTE, Common_EventScript_NopReturn
	msgbox SE_Coronet_Text_PillarNote, MSGBOX_DEFAULT
	setflag FLAG_SE_CORONET_PILLAR_NOTE
	return

SE_Coronet_Text_PillarNote:
	.string "Two powers keep the world in balance.\p"
	.string "Where their lines meet, a third\n"
	.string "mark has been worn away.\p"
	.string "{PLAYER} copied the inscription.$"

SE_EventScript_SpearPillarAltarSealed::
	msgbox SE_Text_SpearPillarAltarSealed, MSGBOX_DEFAULT
	releaseall
	end

SE_EventScript_SpearPillarAltarQuiet::
	msgbox SE_Text_SpearPillarAltarQuiet, MSGBOX_DEFAULT
	releaseall
	end

SE_EventScript_RockPeakRuinsEntrance::
	lockall
	goto_if_unset FLAG_SE_SINNOH_LEAGUE_CLEARED, SE_EventScript_RuinsEntranceSealed
	msgbox SE_Text_RockPeakRuinsEntrance, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_RuinsEntranceEnd
	playse SE_EXIT
	warp MAP_ROCK_PEAK_RUINS_SINNOH, 0
	waitstate
	releaseall
	end

SE_EventScript_IcebergRuinsEntrance::
	lockall
	goto_if_unset FLAG_SE_SINNOH_LEAGUE_CLEARED, SE_EventScript_RuinsEntranceSealed
	msgbox SE_Text_IcebergRuinsEntrance, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_RuinsEntranceEnd
	playse SE_EXIT
	warp MAP_ICEBERG_RUINS_SINNOH, 0
	waitstate
	releaseall
	end

SE_EventScript_RuinsEntranceSealed::
	msgbox SE_Text_RuinsEntranceSealed, MSGBOX_DEFAULT
SE_EventScript_RuinsEntranceEnd::
	releaseall
	end

SE_Text_SpearPillarAltarSealed:
	.string "An ancient altar stands here.\n"
	.string "It feels like it's waiting for\l"
	.string "someone worthy…$"

SE_Text_SpearPillarAltarStairs:
	.string "The altar is shining softly…\p"
	.string "A stairway of light seems to lead\n"
	.string "up into the sky.\p"
	.string "Climb the stairway?$"

SE_Text_SpearPillarAltarQuiet:
	.string "The altar is silent now.$"

SE_Text_RockPeakRuinsEntrance:
	.string "There's a hollow in the sand…\n"
	.string "An old doorway is hidden inside.\p"
	.string "Go down into the ruins?$"

SE_Text_IcebergRuinsEntrance:
	.string "A freezing wind blows out of a\n"
	.string "crack in the wall…\p"
	.string "Go into the crack?$"

SE_Text_RuinsEntranceSealed:
	.string "There are strange markings here.\n"
	.string "The way is sealed by an unknown\l"
	.string "power…$"
