@ Super Emerald: the villain bases after the story.
@  Rocket's return goes on after Archer (VAR_SE_ROCKET_QUEST):
@   4 the Mahogany hideout (Johto): three grunts, then Archer and Ariana together
@   5 the Five Island Rocket Warehouse (Sevii): three grunts and Proton
@   6 the Celadon Rocket Hideout (Kanto): three grunts and Giovanni
@   7 done; the Silph Co. president gives a Porygon2
@  Looker's last case goes on after Charon (VAR_SE_GALACTIC_QUEST):
@   6 the Eterna Galactic Building: two grunts and a Galactic scientist
@   7 Cyrus in the Galactic HQ of Veilstone
@   8 report back to Looker, 9 closed
@ The characters use FLAG_SE_QUEST_MAHOGANY..FLAG_SE_QUEST_CYRUS (sSEQuestObjects).

@ ===========================================================================
@ Rocket grunts
@ ===========================================================================
SE_EventScript_MahoganyGrunt1::
	trainerbattle_single TRAINER_SE_MAHOGANY_GRUNT_1, SE_Text_MahoganyGruntIntro, SE_Text_RocketGruntDefeat
	msgbox SE_Text_MahoganyGruntAfter, MSGBOX_AUTOCLOSE
	end
SE_EventScript_MahoganyGrunt2::
	trainerbattle_single TRAINER_SE_MAHOGANY_GRUNT_2, SE_Text_MahoganyGruntIntro2, SE_Text_RocketGruntDefeat
	msgbox SE_Text_MahoganyGruntAfter, MSGBOX_AUTOCLOSE
	end
SE_EventScript_MahoganyGrunt3::
	trainerbattle_single TRAINER_SE_MAHOGANY_GRUNT_3, SE_Text_MahoganyGruntIntro3, SE_Text_RocketGruntDefeat
	msgbox SE_Text_MahoganyGruntAfter3, MSGBOX_AUTOCLOSE
	end

SE_EventScript_WarehouseGrunt1::
	trainerbattle_single TRAINER_SE_WAREHOUSE_GRUNT_1, SE_Text_WarehouseGruntIntro, SE_Text_RocketGruntDefeat
	msgbox SE_Text_WarehouseGruntAfter, MSGBOX_AUTOCLOSE
	end
SE_EventScript_WarehouseGrunt2::
	trainerbattle_single TRAINER_SE_WAREHOUSE_GRUNT_2, SE_Text_WarehouseGruntIntro2, SE_Text_RocketGruntDefeat
	msgbox SE_Text_WarehouseGruntAfter, MSGBOX_AUTOCLOSE
	end
SE_EventScript_WarehouseGrunt3::
	trainerbattle_single TRAINER_SE_WAREHOUSE_GRUNT_3, SE_Text_WarehouseGruntIntro3, SE_Text_RocketGruntDefeat
	msgbox SE_Text_WarehouseGruntAfter3, MSGBOX_AUTOCLOSE
	end

SE_EventScript_CeladonGrunt1::
	trainerbattle_single TRAINER_SE_CELADON_GRUNT_1, SE_Text_CeladonGruntIntro, SE_Text_RocketGruntDefeat
	msgbox SE_Text_CeladonGruntAfter, MSGBOX_AUTOCLOSE
	end
SE_EventScript_CeladonGrunt2::
	trainerbattle_single TRAINER_SE_CELADON_GRUNT_2, SE_Text_CeladonGruntIntro2, SE_Text_RocketGruntDefeat
	msgbox SE_Text_CeladonGruntAfter, MSGBOX_AUTOCLOSE
	end
SE_EventScript_CeladonGrunt3::
	trainerbattle_single TRAINER_SE_CELADON_GRUNT_3, SE_Text_CeladonGruntIntro3, SE_Text_RocketGruntDefeat
	msgbox SE_Text_CeladonGruntAfter3, MSGBOX_AUTOCLOSE
	end

@ ===========================================================================
@ Mahogany hideout: Archer and Ariana
@ ===========================================================================
SE_EventScript_RocketFinal::
	lock
	faceplayer
	goto_if_defeated TRAINER_SE_ARIANA_FINAL, SE_EventScript_RocketFinal_Reward
	msgbox SE_Text_RocketFinalIntro, MSGBOX_DEFAULT
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, SE_EventScript_RocketFinalNeedTwo
	closemessage
	cleartrainerflag TRAINER_SE_ARCHER_FINAL
	cleartrainerflag TRAINER_SE_ARIANA_FINAL
	trainerbattle_two_trainers_sn TRAINER_SE_ARCHER_FINAL, SE_Text_ArcherFinalDefeat, TRAINER_SE_ARIANA_FINAL, SE_Text_ArianaFinalDefeat
SE_EventScript_RocketFinal_Reward::
	msgbox SE_Text_RocketFinalAfter, MSGBOX_DEFAULT
	givemon SPECIES_LARVITAR, 50
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, SE_EventScript_BaseRewardNoRoom
	bufferspeciesname STR_VAR_1, SPECIES_LARVITAR
	call SE_EventScript_BaseMonReceived
	msgbox SE_Text_RocketFinalBye, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SE_ROCKET_QUEST, 5
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_SE_FINAL_ARCHER
	removeobject LOCALID_SE_FINAL_ARIANA
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

SE_EventScript_RocketFinalNeedTwo::
	msgbox SE_Text_RocketFinalNeedTwo, MSGBOX_DEFAULT
	release
	end

@ ===========================================================================
@ Five Island warehouse: Proton
@ ===========================================================================
SE_EventScript_WarehouseProton::
	lock
	faceplayer
	goto_if_defeated TRAINER_SE_WAREHOUSE_ADMIN, SE_EventScript_WarehouseProton_Reward
	msgbox SE_Text_WarehouseProtonIntro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SE_WAREHOUSE_ADMIN
	trainerbattle_no_intro TRAINER_SE_WAREHOUSE_ADMIN, SE_Text_WarehouseProtonDefeat
SE_EventScript_WarehouseProton_Reward::
	msgbox SE_Text_WarehouseProtonAfter, MSGBOX_DEFAULT
	checkitemspace ITEM_CHOICE_SCARF
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	call_if_unset FLAG_CAN_USE_ROCKET_HIDEOUT_LIFT, SE_EventScript_WarehouseProtonGiveKey
	giveitem ITEM_CHOICE_SCARF
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
	msgbox SE_Text_WarehouseProtonBye, MSGBOX_DEFAULT
	setflag FLAG_OPENED_ROCKET_HIDEOUT
	setvar VAR_SE_ROCKET_QUEST, 6
	goto SE_EventScript_QuestLeave

SE_EventScript_WarehouseProtonGiveKey::
	checkitem ITEM_LIFT_KEY
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_WarehouseProtonUnlockLift
	giveitem ITEM_LIFT_KEY
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_QuestBagFull
SE_EventScript_WarehouseProtonUnlockLift::
	setflag FLAG_CAN_USE_ROCKET_HIDEOUT_LIFT
	setflag FLAG_HIDE_LIFT_KEY
	return

@ ===========================================================================
@ Celadon hideout: Giovanni
@ ===========================================================================
SE_EventScript_GiovanniFinal::
	lock
	faceplayer
	goto_if_defeated TRAINER_SE_GIOVANNI_FINAL, SE_EventScript_GiovanniFinal_Reward
	msgbox SE_Text_GiovanniFinalIntro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SE_GIOVANNI_FINAL
	trainerbattle_no_intro TRAINER_SE_GIOVANNI_FINAL, SE_Text_GiovanniFinalDefeat
SE_EventScript_GiovanniFinal_Reward::
	msgbox SE_Text_GiovanniFinalAfter, MSGBOX_DEFAULT
	setflag FLAG_SE_GIOVANNI_REWARD_PENDING
	call SE_EventScript_GiveGiovanniReward
	call_if_set FLAG_SE_GIOVANNI_REWARD_PENDING, SE_EventScript_GiovanniRewardAtSilph
	msgbox SE_Text_GiovanniFinalBye, MSGBOX_DEFAULT
	setvar VAR_SE_ROCKET_QUEST, 7
	goto SE_EventScript_QuestLeave

SE_EventScript_GiveGiovanniReward::
	giveitem ITEM_MASTER_BALL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	clearflag FLAG_SE_GIOVANNI_REWARD_PENDING
	return

SE_EventScript_GiovanniRewardAtSilph::
	msgbox SE_Text_GiovanniRewardAtSilph, MSGBOX_DEFAULT
	return

SE_Text_GiovanniRewardAtSilph:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Giovanni:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Your Bag is full. I'll leave the\n"
	.string "Master Ball with the Silph president.$"

@ Called by the Silph Co. president: once Giovanni is beaten, he gives a Porygon2 (once)
SE_EventScript_SilphPresidentGift::
	goto_if_lt VAR_SE_ROCKET_QUEST, 7, SE_EventScript_SilphPresidentGiftNone
	goto_if_set FLAG_SE_SILPH_GIFT, SE_EventScript_SilphPresidentGiftNone
	msgbox SE_Text_SilphPresidentGift, MSGBOX_DEFAULT
	givemon SPECIES_PORYGON2, 50, ITEM_DUBIOUS_DISC
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, SE_EventScript_BaseRewardNoRoom
	bufferspeciesname STR_VAR_1, SPECIES_PORYGON2
	call SE_EventScript_BaseMonReceived
	setflag FLAG_SE_SILPH_GIFT
	msgbox SE_Text_SilphPresidentGiftAfter, MSGBOX_DEFAULT
	release
	end
SE_EventScript_SilphPresidentGiftNone::
	return

@ ===========================================================================
@ Galactic grunts, the Eterna scientist and Cyrus
@ ===========================================================================
SE_EventScript_EternaGrunt1::
	trainerbattle_single TRAINER_SE_ETERNA_GRUNT_1, SE_Text_EternaGruntIntro, SE_Text_GalacticGruntDefeat
	msgbox SE_Text_EternaGruntAfter, MSGBOX_AUTOCLOSE
	end
SE_EventScript_EternaGrunt2::
	trainerbattle_single TRAINER_SE_ETERNA_GRUNT_2, SE_Text_EternaGruntIntro2, SE_Text_GalacticGruntDefeat
	msgbox SE_Text_EternaGruntAfter2, MSGBOX_AUTOCLOSE
	end

SE_EventScript_EternaScientist::
	lock
	faceplayer
	goto_if_defeated TRAINER_SE_ETERNA_SCIENTIST, SE_EventScript_EternaScientist_Reward
	msgbox SE_Text_EternaScientistIntro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SE_ETERNA_SCIENTIST
	trainerbattle_no_intro TRAINER_SE_ETERNA_SCIENTIST, SE_Text_EternaScientistDefeat
SE_EventScript_EternaScientist_Reward::
	msgbox SE_Text_EternaScientistAfter, MSGBOX_DEFAULT
	givemon SPECIES_GIBLE, 50
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, SE_EventScript_BaseRewardNoRoom
	bufferspeciesname STR_VAR_1, SPECIES_GIBLE
	call SE_EventScript_BaseMonReceived
	msgbox SE_Text_EternaScientistBye, MSGBOX_DEFAULT
	setvar VAR_SE_GALACTIC_QUEST, 7
	goto SE_EventScript_QuestLeave

SE_EventScript_CyrusFinal::
	lock
	faceplayer
	goto_if_defeated TRAINER_SE_CYRUS_FINAL, SE_EventScript_CyrusFinal_Reward
	msgbox SE_Text_CyrusFinalIntro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SE_CYRUS_FINAL
	trainerbattle_no_intro TRAINER_SE_CYRUS_FINAL, SE_Text_CyrusFinalDefeat
SE_EventScript_CyrusFinal_Reward::
	msgbox SE_Text_CyrusFinalAfter, MSGBOX_DEFAULT
	setflag FLAG_SE_CYRUS_REWARD_PENDING
	call SE_EventScript_GiveCyrusReward
	call_if_set FLAG_SE_CYRUS_REWARD_PENDING, SE_EventScript_CyrusRewardWithLooker
	msgbox SE_Text_CyrusFinalBye, MSGBOX_DEFAULT
	setvar VAR_SE_GALACTIC_QUEST, 8
	goto SE_EventScript_QuestLeave

SE_EventScript_GiveCyrusReward::
	giveitem ITEM_GOLD_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	clearflag FLAG_SE_CYRUS_REWARD_PENDING
	return

SE_EventScript_CyrusRewardWithLooker::
	msgbox SE_Text_CyrusRewardWithLooker, MSGBOX_DEFAULT
	return

SE_Text_CyrusRewardWithLooker:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cyrus:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Your Bag is full. I'll leave this for\n"
	.string "you with Looker.$"

@ ===========================================================================
@ Shared
@ ===========================================================================
SE_EventScript_BaseMonReceived::
	playfanfare MUS_OBTAIN_ITEM
	message SE_Text_BaseMonReceived
	waitmessage
	waitfanfare
	call_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Common_EventScript_TransferredToPC @ full party: say where it went
	return

SE_EventScript_BaseRewardNoRoom::
	msgbox SE_Text_BaseRewardNoRoom, MSGBOX_DEFAULT
	release
	end

@ ===========================================================================
@ Texts
@ ===========================================================================
SE_Text_BaseMonReceived:
	.string "{PLAYER} received {STR_VAR_1}!$"

SE_Text_BaseRewardNoRoom:
	.string "Your party and your PC boxes are\n"
	.string "full… Make some room first!$"

SE_Text_RocketGruntDefeat:
	.string "Gah! The champion again?!$"

SE_Text_MahoganyGruntIntro:
	.string "This hideout is ours again!\n"
	.string "Nobody gets past me!$"

SE_Text_MahoganyGruntIntro2:
	.string "Archer said Team Rocket is coming\n"
	.string "back for real this time!$"

SE_Text_MahoganyGruntIntro3:
	.string "Intruder! You won't reach the\n"
	.string "executives!$"

SE_Text_MahoganyGruntAfter:
	.string "Our executives are on the bottom\n"
	.string "floor. They'll crush you!$"

SE_Text_MahoganyGruntAfter3:
	.string "The stairs on the left lead to\n"
	.string "Archer's room… Oops.$"

SE_Text_RocketFinalIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Archer:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} So you followed us all the\n"
	.string "way to Mahogany.\p"
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Ariana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} This hideout is where it all\n"
	.string "began. It's where we'll rise again!\p"
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Archer:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Two against one, champion.\n"
	.string "Let's see you handle that!$"

SE_Text_RocketFinalNeedTwo:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Ariana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Only one Pokémon that can\n"
	.string "fight? Come back with two, at least!$"

SE_Text_ArcherFinalDefeat:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Archer:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Impossible… Again?!$"

SE_Text_ArianaFinalDefeat:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Ariana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ugh! You're a nightmare!$"

SE_Text_RocketFinalAfter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Archer:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …Fine. You win.\p"
	.string "We took this Larvitar from MT.\n"
	.string "Silver as an egg, to raise the\l"
	.string "strongest Pokémon of Team Rocket.\p"
	.string "Take it. It likes you better.$"

SE_Text_RocketFinalBye:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Ariana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Giovanni answered at last.\n"
	.string "Proton has his supplies in a\l"
	.string "warehouse on Five Island.\p"
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Archer:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Those crates are all he\n"
	.string "needs to start over.\p"
	.string "Our boss is waiting in Kanto.\n"
	.string "You'll never find him!$"

SE_Text_WarehouseGruntIntro:
	.string "This warehouse is off limits!\n"
	.string "Get out of here!$"

SE_Text_WarehouseGruntIntro2:
	.string "These crates are for Giovanni.\n"
	.string "Hands off!$"

SE_Text_WarehouseGruntIntro3:
	.string "Proton is in charge here.\n"
	.string "You'll have to beat me first!$"

SE_Text_WarehouseGruntAfter:
	.string "Once Giovanni is back, we'll take\n"
	.string "Kanto and Johto in one go!$"

SE_Text_WarehouseGruntAfter3:
	.string "Proton is guarding the stolen goods\n"
	.string "at the back of the warehouse.$"

SE_Text_WarehouseProtonIntro:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Proton:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You again? Do you enjoy\n"
	.string "ruining everything?\p"
	.string "This time I'm not losing. The boss\n"
	.string "is counting on me!$"

SE_Text_WarehouseProtonDefeat:
	.string "Why does this keep happening?!$"

SE_Text_WarehouseProtonAfter:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Proton:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Fine, fine… Take one of\n"
	.string "these. We have no use for it now.$"

SE_Text_WarehouseProtonBye:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Proton:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …And now you've got the\n"
	.string "cargo manifest too. Great.\p"
	.string "Every crate goes to the boss, in\n"
	.string "the old hideout under the Celadon\l"
	.string "Game Corner. Go, if you're so brave.\p"
	.string "Here, the key to its lift. He'll\n"
	.string "teach you what real power is!$"

SE_Text_CeladonGruntIntro:
	.string "Giovanni is back! Team Rocket is\n"
	.string "back! You're too late!$"

SE_Text_CeladonGruntIntro2:
	.string "The boss doesn't want visitors.\n"
	.string "Especially not you!$"

SE_Text_CeladonGruntIntro3:
	.string "You beat our executives? Then I'm\n"
	.string "the last wall before the boss!$"

SE_Text_CeladonGruntAfter:
	.string "Just wait until the boss sees you…$"

SE_Text_CeladonGruntAfter3:
	.string "The boss is waiting on the lowest\n"
	.string "floor…$"

SE_Text_GiovanniFinalIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Giovanni:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} So you're the champion who\n"
	.string "beat my executives in Johto.\p"
	.string "Years ago, another young trainer\n"
	.string "beat me. I disbanded Team Rocket.\p"
	.string "I came back to see if that defeat\n"
	.string "was a fluke.\p"
	.string "With the money from Johto and the\n"
	.string "machines stolen from Silph, I will\l"
	.string "rebuild Team Rocket from this room.\p"
	.string "Unless you can stop me. Show me\n"
	.string "your power!$"

SE_Text_GiovanniFinalDefeat:
	.string "…I see. It was no fluke.$"

SE_Text_GiovanniFinalAfter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Giovanni:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Your bond with your\n"
	.string "Pokémon is stronger than my ambition.\p"
	.string "Take this Master Ball we took from\n"
	.string "Silph. A true trainer should have it.$"

SE_Text_GiovanniFinalBye:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Giovanni:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Team Rocket is finished.\n"
	.string "The crates go back to Silph. Tell\l"
	.string "the police they can have this room.\p"
	.string "I'll train alone, far from here.\p"
	.string "Until we meet again, champion.$"

SE_Text_SilphPresidentGift:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}President:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I heard the news!\n"
	.string "You stopped Giovanni for good!\p"
	.string "The police brought back every crate\n"
	.string "from Celadon: Our prototype parts,\l"
	.string "and the data that was stolen.\p"
	.string "Silph can finally work in peace.\n"
	.string "Please, accept our latest creation!$"

SE_Text_SilphPresidentGiftAfter:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}President:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That Porygon2 was made\n"
	.string "right here at Silph.\p"
	.string "It holds a DUBIOUS DISC… Our\n"
	.string "engineers say it does something odd.$"

SE_Text_GalacticGruntDefeat:
	.string "No way! Team Galactic can't lose!$"

SE_Text_EternaGruntIntro:
	.string "This building still belongs to\n"
	.string "Team Galactic! Get lost!$"

SE_Text_EternaGruntIntro2:
	.string "Our scientist is working upstairs.\n"
	.string "Don't you dare disturb him!$"

SE_Text_EternaGruntAfter:
	.string "We're just following orders…$"

SE_Text_EternaGruntAfter2:
	.string "The scientist is on the top floor.\p"
	.string "He got a message signed by our\n"
	.string "old boss. It gave me chills.\p"
	.string "No one had heard from him since\n"
	.string "he vanished at Spear Pillar.$"

SE_Text_EternaScientistIntro:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Travis:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Charon's\n"
	.string "assistant? No, I work for Cyrus!\p"
	.string "Cyrus came back from the other world.\n"
	.string "I won't let you get in his way!$"

SE_Text_EternaScientistDefeat:
	.string "My calculations were off…$"

SE_Text_EternaScientistAfter:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Travis:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Cyrus wanted this\n"
	.string "Gible for his new team…\p"
	.string "Take it. It never liked me anyway.$"

SE_Text_EternaScientistBye:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Travis:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Cyrus is waiting\n"
	.string "in his old office, at the Galactic\l"
	.string "HQ in Veilstone.$"

SE_Text_CyrusFinalIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cyrus:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You're the Champion who\n"
	.string "stopped my commanders this time.\p"
	.string "I saw a world without spirit,\n"
	.string "without strife. And yet…\p"
	.string "I came back. I must know why.\n"
	.string "Perhaps battling you will tell me.$"

SE_Text_CyrusFinalDefeat:
	.string "…This feeling. I remember it.$"

SE_Text_CyrusFinalAfter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cyrus:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The strength of your spirit…\n"
	.string "It is what I tried to erase.\p"
	.string "Perhaps I was the one who was wrong.\n"
	.string "Take this. I no longer need it.$"

SE_Text_CyrusFinalBye:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cyrus:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Team Galactic is over.\n"
	.string "Tell Looker he can rest.\p"
	.string "Farewell… Champion.$"
