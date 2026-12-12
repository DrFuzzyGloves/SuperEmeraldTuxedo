@ Super Emerald: side quests of Johto, Kanto and Sinnoh.
@  Johto:  Rocket's return (VAR_SE_ROCKET_QUEST), the sick Miltank of Route 39 (VAR_SE_MOOMOO)
@  Kanto:  the Pewter Museum thief (VAR_SE_THIEF_QUEST), the restless spirits of Pokemon Tower (VAR_SE_SPIRIT_QUEST)
@  Sinnoh: Looker's last case (VAR_SE_GALACTIC_QUEST), the Rotom Catalog of the Old Chateau
@ The quest characters use FLAG_SE_QUEST_* flags: see sSEQuestObjects in event_object_movement.c.

@ ===========================================================================
@ JOHTO: Rocket's return
@ ===========================================================================
SE_EventScript_RocketOfficer::
	lock
	faceplayer
	switch VAR_SE_ROCKET_QUEST
	case 0, SE_EventScript_RocketOfficer0
	case 1, SE_EventScript_RocketOfficer1
	case 2, SE_EventScript_RocketOfficer2
	case 3, SE_EventScript_RocketOfficer3
	case 4, SE_EventScript_RocketOfficer4
	case 5, SE_EventScript_RocketOfficer5
	case 6, SE_EventScript_RocketOfficer6
	msgbox SE_Text_RocketOfficerDone, MSGBOX_DEFAULT
	release
	end
SE_EventScript_RocketOfficer0::
	msgbox SE_Text_RocketOfficer0, MSGBOX_DEFAULT
	setflag FLAG_SE_JOURNAL_ROCKET_OFFICER
	release
	end
SE_EventScript_RocketOfficer1::
	msgbox SE_Text_RocketOfficer1, MSGBOX_DEFAULT
	release
	end
SE_EventScript_RocketOfficer2::
	msgbox SE_Text_RocketOfficer2, MSGBOX_DEFAULT
	release
	end
SE_EventScript_RocketOfficer3::
	msgbox SE_Text_RocketOfficer3, MSGBOX_DEFAULT
	release
	end

SE_EventScript_RocketOfficer4::
	msgbox SE_Text_RocketOfficer4, MSGBOX_DEFAULT
	release
	end
SE_EventScript_RocketOfficer5::
	msgbox SE_Text_RocketOfficer5, MSGBOX_DEFAULT
	release
	end
SE_EventScript_RocketOfficer6::
	msgbox SE_Text_RocketOfficer6, MSGBOX_DEFAULT
	release
	end

SE_EventScript_Proton::
	lock
	faceplayer
	goto_if_defeated TRAINER_SE_PROTON_RETURN, SE_EventScript_Proton_Reward
	msgbox SE_Text_ProtonIntro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SE_PROTON_RETURN
	trainerbattle_no_intro TRAINER_SE_PROTON_RETURN, SE_Text_ProtonDefeat
SE_EventScript_Proton_Reward::
	msgbox SE_Text_ProtonAfter, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE, 2
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_ROCKET_QUEST, 1
	goto SE_EventScript_QuestLeave

SE_EventScript_Petrel::
	lock
	faceplayer
	goto_if_defeated TRAINER_SE_PETREL_RETURN, SE_EventScript_Petrel_Reward
	msgbox SE_Text_PetrelIntro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SE_PETREL_RETURN
	trainerbattle_no_intro TRAINER_SE_PETREL_RETURN, SE_Text_PetrelDefeat
SE_EventScript_Petrel_Reward::
	msgbox SE_Text_PetrelAfter, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP, 2
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_ROCKET_QUEST, 2
	goto SE_EventScript_QuestLeave

SE_EventScript_Ariana::
	lock
	faceplayer
	goto_if_defeated TRAINER_SE_ARIANA_RETURN, SE_EventScript_Ariana_Reward
	msgbox SE_Text_ArianaIntro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SE_ARIANA_RETURN
	trainerbattle_no_intro TRAINER_SE_ARIANA_RETURN, SE_Text_ArianaDefeat
SE_EventScript_Ariana_Reward::
	msgbox SE_Text_ArianaAfter, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 3
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_ROCKET_QUEST, 3
	goto SE_EventScript_QuestLeave

SE_EventScript_Archer::
	lock
	faceplayer
	goto_if_defeated TRAINER_SE_ARCHER_RETURN, SE_EventScript_Archer_Reward
	msgbox SE_Text_ArcherIntro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SE_ARCHER_RETURN
	trainerbattle_no_intro TRAINER_SE_ARCHER_RETURN, SE_Text_ArcherDefeat
SE_EventScript_Archer_Reward::
	msgbox SE_Text_ArcherAfter, MSGBOX_DEFAULT
	giveitem ITEM_EXP_CHARM
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	msgbox SE_Text_ArcherBye, MSGBOX_DEFAULT
	setvar VAR_SE_ROCKET_QUEST, 4
	goto SE_EventScript_QuestLeave

@ ===========================================================================
@ JOHTO: the sick Miltank of Route 39
@ ===========================================================================
SE_EventScript_MoomooMiltank::
	lock
	faceplayer
	goto_if_ge VAR_SE_MOOMOO, 7, SE_EventScript_MoomooHealthy
	playmoncry SPECIES_MILTANK, CRY_MODE_WEAK
	msgbox SE_Text_MoomooSick, MSGBOX_DEFAULT
	setflag FLAG_SE_JOURNAL_MOOMOO
	waitmoncry
	checkitem ITEM_ORAN_BERRY
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_MoomooNoBerry
	msgbox SE_Text_MoomooFeed, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_MoomooEnd
	removeitem ITEM_ORAN_BERRY
	addvar VAR_SE_MOOMOO, 1
	goto_if_ge VAR_SE_MOOMOO, 7, SE_EventScript_MoomooCured
	goto_if_ge VAR_SE_MOOMOO, 4, SE_EventScript_MoomooBetter
	msgbox SE_Text_MoomooAte, MSGBOX_DEFAULT
	release
	end
SE_EventScript_MoomooBetter::
	msgbox SE_Text_MoomooBetter, MSGBOX_DEFAULT
	release
	end
SE_EventScript_MoomooCured::
	playmoncry SPECIES_MILTANK, CRY_MODE_NORMAL
	msgbox SE_Text_MoomooCured, MSGBOX_DEFAULT
	waitmoncry
	release
	end
SE_EventScript_MoomooHealthy::
	playmoncry SPECIES_MILTANK, CRY_MODE_NORMAL
	msgbox SE_Text_MoomooHealthy, MSGBOX_DEFAULT
	waitmoncry
	release
	end
SE_EventScript_MoomooNoBerry::
	msgbox SE_Text_MoomooNoBerry, MSGBOX_DEFAULT
SE_EventScript_MoomooEnd::
	release
	end

SE_EventScript_MoomooTwins::
	lock
	faceplayer
	goto_if_ge VAR_SE_MOOMOO, 7, SE_EventScript_MoomooTwinsHappy
	msgbox SE_Text_MoomooTwinsSick, MSGBOX_DEFAULT
	setflag FLAG_SE_JOURNAL_MOOMOO
	release
	end
SE_EventScript_MoomooTwinsHappy::
	msgbox SE_Text_MoomooTwinsHappy, MSGBOX_DEFAULT
	release
	end

SE_EventScript_MoomooFarmer::
	lock
	faceplayer
	goto_if_ge VAR_SE_MOOMOO, 7, SE_EventScript_MoomooFarmerShop
	msgbox SE_Text_MoomooFarmerSick, MSGBOX_DEFAULT
	release
	end
SE_EventScript_MoomooFarmerShop::
	msgbox SE_Text_MoomooFarmerShop, MSGBOX_DEFAULT
	pokemart SE_MoomooFarmer_Mart
	msgbox SE_Text_MoomooFarmerBye, MSGBOX_DEFAULT
	release
	end

	.align 2
SE_MoomooFarmer_Mart:
	.2byte ITEM_MOOMOO_MILK
	pokemartlistend

SE_EventScript_MoomooFarmerWife::
	lock
	faceplayer
	goto_if_eq VAR_SE_MOOMOO, 9, SE_EventScript_MoomooGiveMilk
	goto_if_ge VAR_SE_MOOMOO, 8, SE_EventScript_MoomooFarmerWifeDone
	goto_if_ge VAR_SE_MOOMOO, 7, SE_EventScript_MoomooFarmerWifeThanks
	msgbox SE_Text_MoomooWifeSick, MSGBOX_DEFAULT
	release
	end
SE_EventScript_MoomooFarmerWifeThanks::
	msgbox SE_Text_MoomooWifeThanks, MSGBOX_DEFAULT
	giveitem ITEM_LEFTOVERS
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_MOOMOO, 9
SE_EventScript_MoomooGiveMilk::
	giveitem ITEM_MOOMOO_MILK, 6
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_MOOMOO, 8
	msgbox SE_Text_MoomooWifeAfter, MSGBOX_DEFAULT
	release
	end
SE_EventScript_MoomooFarmerWifeDone::
	msgbox SE_Text_MoomooWifeDone, MSGBOX_DEFAULT
	release
	end

@ ===========================================================================
@ KANTO: the Pewter Museum thief
@ ===========================================================================
SE_EventScript_MuseumCurator::
	lock
	faceplayer
	switch VAR_SE_THIEF_QUEST
	case 0, SE_EventScript_MuseumCurator0
	case 1, SE_EventScript_MuseumCurator1
	case 2, SE_EventScript_MuseumCurator2
	case 3, SE_EventScript_MuseumCurator3
	case 5, SE_EventScript_MuseumGiveShard
	msgbox SE_Text_CuratorDone, MSGBOX_DEFAULT
	release
	end
SE_EventScript_MuseumCurator0::
	msgbox SE_Text_Curator0, MSGBOX_DEFAULT
	setvar VAR_SE_THIEF_QUEST, 1
	release
	end
SE_EventScript_MuseumCurator1::
	msgbox SE_Text_Curator1, MSGBOX_DEFAULT
	release
	end
SE_EventScript_MuseumCurator2::
	msgbox SE_Text_Curator2, MSGBOX_DEFAULT
	release
	end
SE_EventScript_MuseumCurator3::
	msgbox SE_Text_Curator3, MSGBOX_DEFAULT
	giveitem ITEM_OLD_AMBER
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_THIEF_QUEST, 5
SE_EventScript_MuseumGiveShard::
	giveitem ITEM_COMET_SHARD
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_THIEF_QUEST, 4
	msgbox SE_Text_CuratorReward, MSGBOX_DEFAULT
	release
	end

SE_EventScript_ThiefMtMoon::
	lock
	faceplayer
	playse SE_PIN
	applymovement VAR_LAST_TALKED, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox SE_Text_ThiefMtMoon, MSGBOX_DEFAULT
	setvar VAR_SE_THIEF_QUEST, 2
	goto SE_EventScript_QuestLeave

SE_EventScript_ThiefRoute24::
	lock
	faceplayer
	msgbox SE_Text_ThiefRoute24, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SE_MUSEUM_THIEF
	trainerbattle_no_intro TRAINER_SE_MUSEUM_THIEF, SE_Text_ThiefDefeat
	msgbox SE_Text_ThiefAfter, MSGBOX_DEFAULT
	setvar VAR_SE_THIEF_QUEST, 3
	goto SE_EventScript_QuestLeave

@ ===========================================================================
@ KANTO: the restless spirits of Pokemon Tower
@ ===========================================================================
SE_EventScript_SpiritElder::
	lock
	faceplayer
	switch VAR_SE_SPIRIT_QUEST
	case 0, SE_EventScript_SpiritElder0
	case 4, SE_EventScript_SpiritElder4
	case 5, SE_EventScript_SpiritElder5
	case 6, SE_EventScript_SpiritGiveTag
	case 7, SE_EventScript_SpiritGiveStone
	msgbox SE_Text_SpiritElderWaiting, MSGBOX_DEFAULT
	release
	end
SE_EventScript_SpiritElder0::
	msgbox SE_Text_SpiritElder0, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_SpiritElderNo
	msgbox SE_Text_SpiritElderYes, MSGBOX_DEFAULT
	setvar VAR_SE_SPIRIT_QUEST, 1
	release
	end
SE_EventScript_SpiritElderNo::
	msgbox SE_Text_SpiritElderNo, MSGBOX_DEFAULT
	release
	end
SE_EventScript_SpiritElder4::
	msgbox SE_Text_SpiritElder4, MSGBOX_DEFAULT
	giveitem ITEM_REAPER_CLOTH
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_SPIRIT_QUEST, 6
SE_EventScript_SpiritGiveTag::
	giveitem ITEM_SPELL_TAG
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_SPIRIT_QUEST, 7
SE_EventScript_SpiritGiveStone::
	giveitem ITEM_DUSK_STONE
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setvar VAR_SE_SPIRIT_QUEST, 5
	msgbox SE_Text_SpiritElderBye, MSGBOX_DEFAULT
	release
	end
SE_EventScript_SpiritElder5::
	msgbox SE_Text_SpiritElder5, MSGBOX_DEFAULT
	release
	end

SE_EventScript_Spirit1::
	lock
	faceplayer
	msgbox SE_Text_Spirit1, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SE_SPIRIT_CHANNELER_1
	trainerbattle_no_intro TRAINER_SE_SPIRIT_CHANNELER_1, SE_Text_SpiritDefeat
	msgbox SE_Text_Spirit1After, MSGBOX_DEFAULT
	setvar VAR_SE_SPIRIT_QUEST, 2
	goto SE_EventScript_QuestLeave

SE_EventScript_Spirit2::
	lock
	faceplayer
	msgbox SE_Text_Spirit2, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SE_SPIRIT_CHANNELER_2
	trainerbattle_no_intro TRAINER_SE_SPIRIT_CHANNELER_2, SE_Text_SpiritDefeat
	msgbox SE_Text_Spirit2After, MSGBOX_DEFAULT
	setvar VAR_SE_SPIRIT_QUEST, 3
	goto SE_EventScript_QuestLeave

SE_EventScript_Spirit3::
	lock
	faceplayer
	msgbox SE_Text_Spirit3, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SE_SPIRIT_CHANNELER_3
	trainerbattle_no_intro TRAINER_SE_SPIRIT_CHANNELER_3, SE_Text_SpiritDefeat
	msgbox SE_Text_Spirit3After, MSGBOX_DEFAULT
	setvar VAR_SE_SPIRIT_QUEST, 4
	goto SE_EventScript_QuestLeave

@ ===========================================================================
@ SINNOH: Looker's last case
@ ===========================================================================
SE_EventScript_LookerCase::
	lock
	faceplayer
	goto_if_unset FLAG_SE_SINNOH_LEAGUE_CLEARED, SE_EventScript_LookerBeforeLeague
	call_if_set FLAG_SE_LOOKER_OVAL_CHARM_PENDING, SE_EventScript_TryGiveLookerOvalCharm
	switch VAR_SE_GALACTIC_QUEST
	case 0, SE_EventScript_LookerCase0
	case 1, SE_EventScript_LookerMars
	case 2, SE_EventScript_LookerJupiter
	case 3, SE_EventScript_LookerSaturn
	case 4, SE_EventScript_LookerCharon
	case 5, SE_EventScript_LookerCase5
	case 6, SE_EventScript_LookerCase6
	case 7, SE_EventScript_LookerCase7
	case 8, SE_EventScript_LookerCase8
	case 9, SE_EventScript_LookerCaseClosed
	release
	end
SE_EventScript_LookerBeforeLeague::
	msgbox SE_Text_LookerBeforeLeague, MSGBOX_DEFAULT
	setflag FLAG_SE_JOURNAL_LOOKER_MET
	release
	end

SE_Text_LookerBeforeLeague:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Looker:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'm following a lead\n"
	.string "from Team Galactic's old warehouse.\p"
	.string "Come see me after the League. I\n"
	.string "should know more by then.$"

SE_EventScript_LookerMars::
	msgbox SE_Text_LookerMars, MSGBOX_DEFAULT
	release
	end
SE_EventScript_LookerJupiter::
	msgbox SE_Text_LookerJupiter, MSGBOX_DEFAULT
	release
	end
SE_EventScript_LookerSaturn::
	msgbox SE_Text_LookerSaturn, MSGBOX_DEFAULT
	release
	end
SE_EventScript_LookerCharon::
	msgbox SE_Text_LookerCharon, MSGBOX_DEFAULT
	release
	end
SE_EventScript_LookerCase0::
	msgbox SE_Text_Looker0, MSGBOX_DEFAULT
	setvar VAR_SE_GALACTIC_QUEST, 1
	release
	end
SE_EventScript_LookerCase5::
	msgbox SE_Text_Looker5, MSGBOX_DEFAULT
	setvar VAR_SE_GALACTIC_QUEST, 6
	setflag FLAG_SE_LOOKER_OVAL_CHARM_PENDING
	call SE_EventScript_TryGiveLookerOvalCharm
	msgbox SE_Text_LookerNext, MSGBOX_DEFAULT
	release
	end

SE_EventScript_TryGiveLookerOvalCharm::
	checkitemspace ITEM_OVAL_CHARM
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_LookerKeepsOvalCharm
	giveitem ITEM_OVAL_CHARM
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_LookerKeepsOvalCharm
	clearflag FLAG_SE_LOOKER_OVAL_CHARM_PENDING
	msgbox SE_Text_LookerOvalCharmEffect, MSGBOX_DEFAULT
	return

SE_EventScript_LookerKeepsOvalCharm::
	msgbox SE_Text_LookerKeepsOvalCharm, MSGBOX_DEFAULT
	return

SE_Text_LookerKeepsOvalCharm:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Looker:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'll hold on to the Oval Charm until\n"
	.string "you have space for it.$"

SE_EventScript_LookerCase6::
	msgbox SE_Text_Looker6, MSGBOX_DEFAULT
	release
	end
SE_EventScript_LookerCase7::
	msgbox SE_Text_Looker7, MSGBOX_DEFAULT
	release
	end
SE_EventScript_LookerCase8::
	msgbox SE_Text_LookerBye, MSGBOX_DEFAULT
	setvar VAR_SE_GALACTIC_QUEST, 9
	call_if_set FLAG_SE_CYRUS_REWARD_PENDING, SE_EventScript_LookerCyrusReward
	release
	end
SE_EventScript_LookerCaseClosed::
	goto_if_set FLAG_SE_CYRUS_REWARD_PENDING, SE_EventScript_LookerCollectCyrusReward
	msgbox SE_Text_LookerClosed, MSGBOX_DEFAULT
	release
	end

SE_EventScript_LookerCollectCyrusReward::
	call SE_EventScript_LookerCyrusReward
	release
	end

SE_EventScript_LookerCyrusReward::
	msgbox SE_Text_LookerCyrusReward, MSGBOX_DEFAULT
	call SE_EventScript_GiveCyrusReward
	call_if_set FLAG_SE_CYRUS_REWARD_PENDING, Common_EventScript_BagIsFull
	return

SE_Text_LookerCyrusReward:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Looker:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Cyrus left something for you. I've\n"
	.string "been keeping it safe.$"

SE_EventScript_Mars::
	lock
	faceplayer
	msgbox SE_Text_MarsIntro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SE_MARS_RETURN
	trainerbattle_no_intro TRAINER_SE_MARS_RETURN, SE_Text_MarsDefeat
	msgbox SE_Text_MarsAfter, MSGBOX_DEFAULT
	setvar VAR_SE_GALACTIC_QUEST, 2
	goto SE_EventScript_QuestLeave

SE_EventScript_Jupiter::
	lock
	faceplayer
	msgbox SE_Text_JupiterIntro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SE_JUPITER_RETURN
	trainerbattle_no_intro TRAINER_SE_JUPITER_RETURN, SE_Text_JupiterDefeat
	msgbox SE_Text_JupiterAfter, MSGBOX_DEFAULT
	setvar VAR_SE_GALACTIC_QUEST, 3
	goto SE_EventScript_QuestLeave

SE_EventScript_Saturn::
	lock
	faceplayer
	msgbox SE_Text_SaturnIntro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SE_SATURN_RETURN
	trainerbattle_no_intro TRAINER_SE_SATURN_RETURN, SE_Text_SaturnDefeat
	msgbox SE_Text_SaturnAfter, MSGBOX_DEFAULT
	setvar VAR_SE_GALACTIC_QUEST, 4
	goto SE_EventScript_QuestLeave

SE_EventScript_Charon::
	lock
	faceplayer
	msgbox SE_Text_CharonIntro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SE_CHARON_RETURN
	trainerbattle_no_intro TRAINER_SE_CHARON_RETURN, SE_Text_CharonDefeat
	msgbox SE_Text_CharonAfter, MSGBOX_DEFAULT
	setvar VAR_SE_GALACTIC_QUEST, 5
	goto SE_EventScript_QuestLeave

@ ===========================================================================
@ SINNOH: the Rotom Catalog of the Old Chateau
@ ===========================================================================
SE_EventScript_RotomCollector::
	lock
	faceplayer
	goto_if_set FLAG_SE_RECEIVED_ROTOM_CATALOG, SE_EventScript_RotomCollectorDone
	msgbox SE_Text_RotomCollector, MSGBOX_DEFAULT
	setflag FLAG_SE_JOURNAL_ROTOM
	checkspecies SPECIES_ROTOM
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_RotomCollectorShow
	checkspecies SPECIES_ROTOM_HEAT
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_RotomCollectorShow
	checkspecies SPECIES_ROTOM_WASH
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_RotomCollectorShow
	checkspecies SPECIES_ROTOM_FROST
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_RotomCollectorShow
	checkspecies SPECIES_ROTOM_FAN
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_RotomCollectorShow
	checkspecies SPECIES_ROTOM_MOW
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_RotomCollectorShow
	msgbox SE_Text_RotomCollectorNoRotom, MSGBOX_DEFAULT
	release
	end
SE_EventScript_RotomCollectorShow::
	msgbox SE_Text_RotomCollectorShow, MSGBOX_DEFAULT
	giveitem ITEM_ROTOM_CATALOG
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	setflag FLAG_SE_RECEIVED_ROTOM_CATALOG
	msgbox SE_Text_RotomCollectorAfter, MSGBOX_DEFAULT
	release
	end
SE_EventScript_RotomCollectorDone::
	msgbox SE_Text_RotomCollectorDone, MSGBOX_DEFAULT
	release
	end

@ ===========================================================================
@ Texts
@ ===========================================================================
SE_Text_RocketOfficer0:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Officer:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You're the new Johto\n"
	.string "champion, right? I need your help.\p"
	.string "Team Rocket's old executives were\n"
	.string "seen in Johto again.\p"
	.string "One of them was hanging around the\n"
	.string "Slowpoke Well in Azalea Town.\l"
	.string "Could you check it out?$"

SE_Text_RocketOfficer1:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Officer:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You beat Proton? Great!\p"
	.string "That shipping slip he dropped is\n"
	.string "addressed to the Lake of Rage.\l"
	.string "Petrel must be there. Please hurry!$"

SE_Text_RocketOfficer2:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Officer:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Petrel's receipt matches a\n"
	.string "storage room in Goldenrod's\l"
	.string "Underground. Ariana is guarding the\l"
	.string "money there. Be careful!$"

SE_Text_RocketOfficer3:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Officer:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Archer wants to call every\n"
	.string "old Rocket member back with a\l"
	.string "broadcast from the Radio Tower!\l"
	.string "Stop him before it goes out!$"

SE_Text_RocketOfficer4:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Officer:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The broadcast was cut, but\n"
	.string "Archer fled to Mahogany Town.\p"
	.string "They're using their old hideout\n"
	.string "under the souvenir shop!$"

SE_Text_RocketOfficer5:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Officer:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Look for Rocket supplies\n"
	.string "in the warehouse on Five Island.\p"
	.string "If you need a ferry pass, Bill can\n"
	.string "help. His cottage is north of\l"
	.string "Cerulean City.\p"
	.string "With his pass, take the ferry from\n"
	.string "Vermilion City.$"

SE_Text_RocketOfficer6:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Officer:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Proton's cargo manifest\n"
	.string "sends every crate to Celadon.\p"
	.string "Giovanni himself is back, in the old\n"
	.string "hideout under the Game Corner…\l"
	.string "Please, stop him!$"

SE_Text_RocketOfficerDone:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Officer:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Team Rocket is gone for\n"
	.string "good, thanks to you. Johto owes you\l"
	.string "one, champion!$"

SE_Text_ProtonIntro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Proton:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You again? We're only here\n"
	.string "for a few SLOWPOKETAILS…\p"
	.string "Team Rocket needs money to bring\n"
	.string "back Giovanni. Get lost!$"

SE_Text_ProtonDefeat:
	.string "Still the same nasty brat…$"

SE_Text_ProtonAfter:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Proton:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Fine, fine… But Petrel's plan\n"
	.string "at the Lake of Rage will work!\p"
	.string "…Huh? Where's my shipping slip?\n"
	.string "Forget you saw that!\p"
	.string "Here, take this junk and leave me\n"
	.string "alone!$"

SE_Text_PetrelIntro:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Petrel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The red Gyarados made us\n"
	.string "famous once. Let's do it again!\p"
	.string "And you won't stop us this time!$"

SE_Text_PetrelDefeat:
	.string "Not again!$"

SE_Text_PetrelAfter:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Petrel:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Okay, okay! I'm out!\p"
	.string "…Wait, give that receipt back!\p"
	.string "Ariana is guarding our money under\n"
	.string "Goldenrod. You'll never find it!$"

SE_Text_ArianaIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Ariana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} So you're the one beating\n"
	.string "my boys. How annoying.\p"
	.string "This money is for Giovanni's return.\n"
	.string "I won't let you touch it!$"

SE_Text_ArianaDefeat:
	.string "You really are strong…$"

SE_Text_ArianaAfter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Ariana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Archer will finish this at\n"
	.string "the Radio Tower.\p"
	.string "One broadcast, and every Rocket\n"
	.string "in the country will come back.\p"
	.string "Here. Consider it a gift from the\n"
	.string "losing side.$"

SE_Text_ArcherIntro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Archer:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} So it's you. Johto's new\n"
	.string "champion… and Hoenn's too, I hear.\p"
	.string "I'll broadcast one last call to\n"
	.string "Giovanni from this tower.\p"
	.string "Nothing will stop Team Rocket's\n"
	.string "return! Not even you!$"

SE_Text_ArcherDefeat:
	.string "…So this is the end of Team Rocket.$"

SE_Text_ArcherAfter:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Archer:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Grr… Giovanni hasn't\n"
	.string "answered us… yet.\p"
	.string "Take this. We stole it from a lab\n"
	.string "in Kanto. I have no use for it now.$"

SE_Text_ArcherBye:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Archer:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} But this isn't over. We\n"
	.string "always keep a second way out.\p"
	.string "We'll regroup where it all began,\n"
	.string "under Mahogany…\p"
	.string "Don't follow us, champion!$"

SE_Text_MoomooSick:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Miltank:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …Moo…\n"
	.string "It looks very weak.$"

SE_Text_MoomooFeed:
	.string "Give an Oran Berry to Miltank?$"

SE_Text_MoomooAte:
	.string "Miltank ate the Oran Berry.\n"
	.string "It still looks a little weak…$"

SE_Text_MoomooBetter:
	.string "Miltank ate the Oran Berry.\n"
	.string "It's looking a lot better!$"

SE_Text_MoomooCured:
	.string "Miltank ate the Oran Berry.\p"
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Miltank:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Mooo!\n"
	.string "Miltank is full of energy again!$"

SE_Text_MoomooHealthy:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Miltank:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Mooo!\n"
	.string "It looks healthy and happy.$"

SE_Text_MoomooNoBerry:
	.string "Maybe an Oran Berry would help it…$"

SE_Text_MoomooTwinsSick:
	.string "Moomoo is sick…\p"
	.string "She needs lots of Oran Berries.\n"
	.string "Can you give her some?$"

SE_Text_MoomooTwinsHappy:
	.string "Moomoo is all better!\n"
	.string "Thank you so much!$"

SE_Text_MoomooFarmerSick:
	.string "Our Miltank's sick, so there's no\n"
	.string "MOOMOO MILK to sell right now.\p"
	.string "Our milk even goes out to Kanto,\n"
	.string "you know. We're in big trouble!$"

SE_Text_MoomooFarmerShop:
	.string "Thanks to you, Moomoo's healthy\n"
	.string "again! Want some fresh MOOMOO MILK?$"

SE_Text_MoomooFarmerBye:
	.string "Give it to Pokémon to restore HP!$"

SE_Text_MoomooWifeSick:
	.string "Moomoo won't give any milk…\n"
	.string "The twins say she needs berries.$"

SE_Text_MoomooWifeThanks:
	.string "You cured Moomoo? Bless you!\n"
	.string "Please, take these as thanks.$"

SE_Text_MoomooWifeAfter:
	.string "Have your Pokémon hold LEFTOVERS and\n"
	.string "it'll slowly restore HP in battle.$"

SE_Text_MoomooWifeDone:
	.string "Moomoo's milk is the best it's ever\n"
	.string "been. Come back anytime!$"

SE_Text_Curator0:
	.string "Oh, a champion! Please, you must\n"
	.string "help me!\p"
	.string "Our MOON STONE, the pride of this\n"
	.string "MUSEUM, was stolen last night!\p"
	.string "A guard saw a man in a striped shirt\n"
	.string "running toward Mt. Moon.\l"
	.string "Could you look for him?$"

SE_Text_Curator1:
	.string "The thief ran toward Mt. Moon.\n"
	.string "Please, find him!$"

SE_Text_Curator2:
	.string "He ran away again? He must be going\n"
	.string "north, past Cerulean City!$"

SE_Text_Curator3:
	.string "Our MOON STONE! You got it back!\p"
	.string "I can't thank you enough. Please,\n"
	.string "take these from our collection.$"

SE_Text_CuratorReward:
	.string "The OLD AMBER holds an ancient\n"
	.string "Pokémon. A lab on Cinnabar Island\l"
	.string "can bring it back to life!$"

SE_Text_CuratorDone:
	.string "Our MOON STONE is safe again.\n"
	.string "Thank you, champion!$"

SE_Text_ThiefMtMoon:
	.string "Huh?! Are you from the MUSEUM?\p"
	.string "You'll never catch me!\n"
	.string "Bye-bye!$"

SE_Text_ThiefRoute24:
	.string "You followed me all the way here?\n"
	.string "Fine! If I win, the MOON STONE is\l"
	.string "mine for good!$"

SE_Text_ThiefDefeat:
	.string "Okay, okay! I give up!$"

SE_Text_ThiefAfter:
	.string "Here, take the MOON STONE back to\n"
	.string "the MUSEUM. I'm done with stealing!$"

SE_Text_SpiritElder0:
	.string "Ah, you have a strong spirit.\p"
	.string "Since Team Rocket's time, the\n"
	.string "spirits in Pokémon Tower can't rest.\p"
	.string "Three channelers went up to calm\n"
	.string "them, but the spirits took them over.\p"
	.string "Will you go to the TOWER and free\n"
	.string "them with a Pokémon battle?$"

SE_Text_SpiritElderYes:
	.string "Thank you. The first one is on the\n"
	.string "3rd floor. Be careful in there.$"

SE_Text_SpiritElderNo:
	.string "I see… The spirits will wait.$"

SE_Text_SpiritElderWaiting:
	.string "The spirits still can't rest. Please,\n"
	.string "keep going up the Pokémon Tower.$"

SE_Text_SpiritElder4:
	.string "The TOWER feels calm again.\n"
	.string "The spirits are finally at peace.\p"
	.string "Please take these. They were left in\n"
	.string "the TOWER long ago.$"

SE_Text_SpiritElderBye:
	.string "Some GHOST Pokémon evolve when traded\n"
	.string "holding a REAPER CLOTH, they say.$"

SE_Text_SpiritElder5:
	.string "Now the spirits can rest, and so\n"
	.string "can I. Thank you.$"

SE_Text_Spirit1:
	.string "…Leave… this place…\n"
	.string "…Or join us… forever…$"

SE_Text_Spirit2:
	.string "…Why do you climb…?\n"
	.string "…The dead… want silence…$"

SE_Text_Spirit3:
	.string "…This is the top…\n"
	.string "…There is no way back…$"

SE_Text_SpiritDefeat:
	.string "…Ah… I can see the light…$"

SE_Text_Spirit1After:
	.string "Wh-where am I? The spirit is gone…\n"
	.string "The others are still up there!$"

SE_Text_Spirit2After:
	.string "Thank you… One of us is still on the\n"
	.string "top floor. Please, save her!$"

SE_Text_Spirit3After:
	.string "It's over… The TOWER is quiet now.\n"
	.string "Please tell the elder in Lavender.$"

SE_Text_Looker0:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Looker:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'm with the International\n"
	.string "Police. I could use your help.\p"
	.string "Team Galactic fell, but its former\n"
	.string "commanders escaped. We think they\l"
	.string "plan to use the three LAKES again.\p"
	.string "Mars was last seen at Lake Verity.\n"
	.string "That's where I'd start.$"

SE_Text_LookerMars:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Looker:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Start at Lake Verity.\n"
	.string "Mars was seen near Twinleaf Town.$"

SE_Text_LookerJupiter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Looker:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Mars pointed us north.\n"
	.string "Try Lake Acuity near Snowpoint City.\l"
	.string "Jupiter has the readings.$"

SE_Text_LookerSaturn:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Looker:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Next is Lake Valor.\n"
	.string "Look for Saturn off Valor Lakefront.\l"
	.string "He knows what the readings are for.$"

SE_Text_LookerCharon:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Looker:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Charon is here in\n"
	.string "Veilstone, in the Galactic Warehouse.\p"
	.string "I'll wait here while you go in.$"

SE_Text_Looker5:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Looker:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You caught Charon! But his\n"
	.string "notes worry me…\p"
	.string "The INTERNATIONAL POLICE thanks you.\n"
	.string "Please, accept this.$"

SE_Text_LookerOvalCharmEffect:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Looker:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} With that charm, Pokémon eggs will\n"
	.string "be found more often at the Day Care.$"

SE_Text_LookerNext:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Looker:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Charon's notes mention a\n"
	.string "scientist working for Cyrus himself!\p"
	.string "He is hiding in the old Galactic\n"
	.string "BUILDING of Eterna City. Go!$"

SE_Text_Looker6:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Looker:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The scientist is in the\n"
	.string "Galactic BUILDING of Eterna City.\l"
	.string "Be careful, my friend!$"

SE_Text_Looker7:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Looker:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Cyrus is back?! In the\n"
	.string "Galactic HQ, here in Veilstone?\p"
	.string "This is beyond the INTERNATIONAL\n"
	.string "POLICE. Only you can face him!$"

SE_Text_LookerBye:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Looker:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Cyrus gave up for good…\n"
	.string "The case of Team Galactic is closed\l"
	.string "at last, thanks to you.\p"
	.string "The machines, the readings and\n"
	.string "Charon's plans are with the police\l"
	.string "now. The LAKE trio is safe.\p"
	.string "I'll send my report before I leave.\n"
	.string "Thank you for seeing this through.$"

SE_Text_LookerClosed:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Looker:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} My report is on its way.\p"
	.string "If you visit the lakes again, I hope\n"
	.string "it's to enjoy the scenery.$"

SE_Text_MarsIntro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mars:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The champion, here?\n"
	.string "Looker must have sent you.\p"
	.string "Cyrus is gone, but his dream isn't!$"

SE_Text_MarsDefeat:
	.string "Ugh! So that's why he sent you!$"

SE_Text_MarsAfter:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mars:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Fine, take the machines. They\n"
	.string "only measure the lake. Jupiter has\l"
	.string "the readings, at Lake Acuity.\l"
	.string "She won't go easy on you!$"

SE_Text_JupiterIntro:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Jupiter:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You beat Mars? Then I'll\n"
	.string "freeze you out right here!$"

SE_Text_JupiterDefeat:
	.string "How annoying…$"

SE_Text_JupiterAfter:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Jupiter:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The readings? They show the\n"
	.string "LAKE trio's power, nothing more.\p"
	.string "Only Saturn knows what they're for.\n"
	.string "He's at Lake Valor. Go on, if you\l"
	.string "can.$"

SE_Text_SaturnIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Saturn:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I thought it would be you.\p"
	.string "Honestly, I don't believe in Cyrus's\n"
	.string "plan anymore. But I'll battle you to\l"
	.string "see if I'm right to quit.$"

SE_Text_SaturnDefeat:
	.string "…Yes. I think I'm done.$"

SE_Text_SaturnAfter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Saturn:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The readings were meant to\n"
	.string "build a machine that controls the\l"
	.string "LAKE trio, like Cyrus's red chain.\p"
	.string "Charon is the one pushing this.\n"
	.string "He's in the Galactic WAREHOUSE in\l"
	.string "Veilstone. Stop him.$"

SE_Text_CharonIntro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Charon:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Heh heh heh… You found me.\p"
	.string "With Cyrus gone, Team Galactic is\n"
	.string "mine! The LAKE trio will obey ME!$"

SE_Text_CharonDefeat:
	.string "Wh-what?! My genius, defeated?!$"

SE_Text_CharonAfter:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Charon:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Fine… I'll go quietly.\p"
	.string "But my plans already left this\n"
	.string "warehouse. They went to someone\l"
	.string "in Eterna, heh heh…\p"
	.string "Looker is waiting outside, isn't he?$"

SE_Text_RotomCollector:
	.string "I collect old appliances. This\n"
	.string "CHATEAU has an old TV that people\l"
	.string "say moves on its own at night…\p"
	.string "If you ever catch the ghost in it,\n"
	.string "please show it to me!$"

SE_Text_RotomCollectorNoRotom:
	.string "It's in the room upstairs, I think.\n"
	.string "Go and look, if you dare!$"

SE_Text_RotomCollectorShow:
	.string "That's Rotom! It can get inside\n"
	.string "appliances and change its form!\p"
	.string "Here, take my catalog. With it,\n"
	.string "Rotom can enter any appliance!$"

SE_Text_RotomCollectorAfter:
	.string "Use the ROTOM CATALOG from your Bag\n"
	.string "to choose Rotom's appliance.$"

SE_Text_RotomCollectorDone:
	.string "How's Rotom? Has it tried the\n"
	.string "lawn mower yet?$"
