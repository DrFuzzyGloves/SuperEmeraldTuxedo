PetalburgCity_WallysHouse_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PetalburgCity_WallysHouse_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PetalburgCity_WallysHouse_OnWarp
	.byte 0

PetalburgCity_WallysHouse_OnWarp:
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_WallysHouse_EventScript_PlayerWallysDadFaceEachOther
	.2byte 0

PetalburgCity_WallysHouse_EventScript_PlayerWallysDadFaceEachOther::
	turnobject LOCALID_PLAYER, DIR_EAST
	turnobject LOCALID_WALLYS_HOUSE_WALLYS_DAD, DIR_WEST
	end

PetalburgCity_WallysHouse_OnFrame:
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_WallysHouse_EventScript_GiveHMSurf
	.2byte 0

PetalburgCity_WallysHouse_EventScript_GiveHMSurf::
	lockall
	msgbox PetalburgCity_WallysHouse_Text_PleaseExcuseUs, MSGBOX_DEFAULT
	setvar VAR_PETALBURG_CITY_STATE, 5
	goto PetalburgCity_WallysHouse_EventScript_TryGiveHMSurf

PetalburgCity_WallysHouse_EventScript_TryGiveHMSurf::
	giveitem ITEM_HM_SURF
	goto_if_eq VAR_RESULT, FALSE, PetalburgCity_WallysHouse_EventScript_SurfBagFull
	setflag FLAG_RECEIVED_HM_SURF
	msgbox PetalburgCity_WallysHouse_Text_SurfGoAllSortsOfPlaces, MSGBOX_DEFAULT
	releaseall
	end

PetalburgCity_WallysHouse_EventScript_SurfBagFull::
	call Common_EventScript_BagIsFull
	msgbox PetalburgCity_WallysHouse_Text_SurfTryAgain, MSGBOX_DEFAULT
	releaseall
	end

PetalburgCity_WallysHouse_Text_SurfTryAgain:
	.string "Come back when there's room.\n"
	.string "I'll keep Surf for you.$"

PetalburgCity_WallysHouse_EventScript_WallysDad::
	lock
	faceplayer
	goto_if_ge VAR_PETALBURG_CITY_STATE, 5, PetalburgCity_WallysHouse_EventScript_DadCheckSurf
	goto PetalburgCity_WallysHouse_EventScript_DadStory

PetalburgCity_WallysHouse_EventScript_DadCheckSurf::
	checkitem ITEM_HM_SURF
	goto_if_eq VAR_RESULT, FALSE, PetalburgCity_WallysHouse_EventScript_TryGiveHMSurf

PetalburgCity_WallysHouse_EventScript_DadStory::
	goto_if_ge VAR_SE_WALLY_QUEST, 3, PetalburgCity_WallysHouse_EventScript_DadWallyHome
	goto_if_ge VAR_SE_WALLY_QUEST, 1, PetalburgCity_WallysHouse_EventScript_DadWallyAbroad
	goto_if_set FLAG_DEFEATED_WALLY_VICTORY_ROAD, PetalburgCity_WallysHouse_EventScript_DefeatedWallyInVictoryRoad
	goto_if_set FLAG_RECEIVED_HM_SURF, PetalburgCity_WallysHouse_EventScript_ReceievedHMSurf
	goto_if_set FLAG_THANKED_FOR_PLAYING_WITH_WALLY, PetalburgCity_WallysHouse_EventScript_PlayedWithWally
	msgbox PetalburgCity_WallysHouse_Text_ThanksForPlayingWithWally, MSGBOX_DEFAULT
	setflag FLAG_THANKED_FOR_PLAYING_WITH_WALLY
	release
	end

PetalburgCity_WallysHouse_EventScript_ReceievedHMSurf::
	msgbox PetalburgCity_WallysHouse_Text_WallyIsComingHomeSoon, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_DefeatedWallyInVictoryRoad::
	msgbox PetalburgCity_WallysHouse_Text_YouMetWallyInEverGrandeCity, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_PlayedWithWally::
	msgbox PetalburgCity_WallysHouse_Text_WonderHowWallyIsDoing, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_WallysMom::
	lock
	faceplayer
	goto_if_ge VAR_SE_WALLY_QUEST, 3, PetalburgCity_WallysHouse_EventScript_MomWallyHome
	goto_if_ge VAR_SE_WALLY_QUEST, 1, PetalburgCity_WallysHouse_EventScript_MomWallyAbroad
	goto_if_set FLAG_RECEIVED_HM_SURF, PetalburgCity_WallysHouse_EventScript_ReceivedHMSurf
	msgbox PetalburgCity_WallysHouse_Text_WallyWasReallyHappy, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_ReceivedHMSurf::
	msgbox PetalburgCity_WallysHouse_Text_WallyLeftWithoutTelling, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_Text_ThanksForPlayingWithWally:
	.string "You're…\n"
	.string "Ah, you must be {PLAYER}{KUN}, right?\p"
	.string "Our Wally has always looked up to\n"
	.string "trainers like you.\p"
	.string "He's been frail and sickly ever\n"
	.string "since he was a baby.\p"
	.string "We've sent him to stay with my relatives\n"
	.string "in Verdanturf Town for a while.\p"
	.string "The air is a lot cleaner there\n"
	.string "than it is here.\p"
	.string "What's that? Where's Wally?\n"
	.string "He's already left, our Wally.\p"
	.string "I wonder where he could have\n"
	.string "gotten by now?$"

PetalburgCity_WallysHouse_Text_WonderHowWallyIsDoing:
	.string "I wonder how our Wally is doing?$"

PetalburgCity_WallysHouse_Text_PleaseExcuseUs:
	.string "{PLAYER}{KUN}! Please excuse us for\n"
	.string "dragging you here this way.\p"
	.string "But our Wally's become very healthy\n"
	.string "since he went to Verdanturf Town.\p"
	.string "I hear you beat Norman at the gym!\p"
	.string "When Wally left town, he caught\n"
	.string "a Pokémon of his own.\p"
	.string "I think that made Wally really\n"
	.string "happy.\p"
	.string "Actually, not just Wally.\n"
	.string "It made me, his father, happy too.\p"
	.string "I hope he grows into a trainer\n"
	.string "as fine as you.\p"
	.string "This isn't a bribe or anything, but\n"
	.string "I'd really like you to have this.$"

PetalburgCity_WallysHouse_Text_SurfGoAllSortsOfPlaces:
	.string "If your Pokémon can SURF, you'll be\n"
	.string "able to go to all sorts of places.$"

PetalburgCity_WallysHouse_Text_WallyIsComingHomeSoon:
	.string "Wally's coming home soon.\n"
	.string "I'm looking forward to that.$"

PetalburgCity_WallysHouse_Text_YouMetWallyInEverGrandeCity:
	.string "Oh? You met Wally in\n"
	.string "Ever Grande City?\p"
	.string "Oh, {PLAYER}{KUN}, don't be silly.\p"
	.string "He may have gotten healthy, but he\n"
	.string "can't go somewhere far away like\l"
	.string "that all by himself.$"

PetalburgCity_WallysHouse_Text_WallyWasReallyHappy:
	.string "Wally was really happy when he told\n"
	.string "us that he caught a Pokémon.\p"
	.string "It's been ages since I've seen him\n"
	.string "smile like that.$"

PetalburgCity_WallysHouse_Text_WallyLeftWithoutTelling:
	.string "I want you to keep this a secret\n"
	.string "from my husband…\p"
	.string "But our Wally left Verdanturf Town\n"
	.string "without telling anyone.\p"
	.string "You know, Wally is frail, but\n"
	.string "he's surprisingly strong-willed.\p"
	.string "I'm sure that he'll come back safe\n"
	.string "and sound one day!$"

@ Super Emerald: WALLY's journey through JOHTO, KANTO and SINNOH (VAR_SE_WALLY_QUEST)
PetalburgCity_WallysHouse_EventScript_DadWallyAbroad::
	msgbox PetalburgCity_WallysHouse_Text_DadWallyAbroad, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_DadWallyHome::
	msgbox PetalburgCity_WallysHouse_Text_DadWallyHome, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_MomWallyAbroad::
	msgbox PetalburgCity_WallysHouse_Text_MomWallyAbroad, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_MomWallyHome::
	msgbox PetalburgCity_WallysHouse_Text_MomWallyHome, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_Text_DadWallyAbroad:
	.string "A letter came from Wally. He's\n"
	.string "traveling in another region!\p"
	.string "I told you he couldn't go far on his\n"
	.string "own… I was wrong, wasn't I?\p"
	.string "He wrote that you're out there too.\n"
	.string "That puts my mind at ease.$"

PetalburgCity_WallysHouse_Text_DadWallyHome:
	.string "Wally is back in Verdanturf after his\n"
	.string "long journey.\p"
	.string "He came to see us, and he looked so\n"
	.string "strong. Thank you, {PLAYER}{KUN}.$"

PetalburgCity_WallysHouse_Text_MomWallyAbroad:
	.string "Wally's letters come from so far\n"
	.string "away, from places I've never seen.\p"
	.string "I read every one of them twice.$"

PetalburgCity_WallysHouse_Text_MomWallyHome:
	.string "Wally came home! He told us all about\n"
	.string "your battles in Sinnoh.\p"
	.string "That boy has grown up so much.$"
