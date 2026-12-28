ViridianCity_Gym_Frlg_MapScripts::
	.byte 0

ViridianCity_Gym_EventScript_Giovanni::
	famechecker FAMECHECKER_GIOVANNI, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	trainerbattle_single TRAINER_LEADER_GIOVANNI, ViridianCity_Gym_Text_GiovanniIntro, ViridianCity_Gym_Text_GiovanniDefeat, ViridianCity_Gym_EventScript_DefeatedGiovanni, NO_MUSIC
	goto_if_unset FLAG_GOT_TM26_FROM_GIOVANNI, ViridianCity_Gym_EventScript_GiveTM26
	goto_if_set FLAG_SE_KANTO_CHAMPION, ViridianCity_Gym_EventScript_BlueAfterLeague
	msgbox ViridianCity_Gym_Text_GiovanniPostBattle
	release
	end

ViridianCity_Gym_EventScript_BlueAfterLeague::
	msgbox ViridianCity_Gym_Text_BlueAfterLeague
	release
	end

ViridianCity_Gym_Text_BlueAfterLeague::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Blue:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} So you took my EARTHBADGE\n"
	.string "all the way past Lance, huh?\p"
	.string "Heh. Next time we battle, bring\n"
	.string "the team that beat his dragons!$"

ViridianCity_Gym_EventScript_DefeatedGiovanni::
	famechecker FAMECHECKER_GIOVANNI, 3
	setflag FLAG_HIDE_MISC_KANTO_ROCKETS
	setflag FLAG_DEFEATED_LEADER_GIOVANNI
	setflag FLAG_BADGE16_GET
	set_gym_trainers_frlg 8
	call Common_EventScript_RegionObedienceMessage
	goto ViridianCity_Gym_EventScript_GiveTM26
	end

ViridianCity_Gym_EventScript_GiveTM26::
	msgbox ViridianCity_Gym_Text_ExplainEarthBadgeTakeThis
	checkitemspace ITEM_TM26
	goto_if_eq VAR_RESULT, FALSE, ViridianCity_Gym_EventScript_NoRoomForTM26
	giveitem_msg ViridianCity_Gym_Text_ReceivedTM26FromGiovanni, ITEM_TM26
	setflag FLAG_GOT_TM26_FROM_GIOVANNI
	msgbox ViridianCity_Gym_Text_ExplainTM26
	release
	end

ViridianCity_Gym_EventScript_NoRoomForTM26::
	msgbox ViridianCity_Gym_Text_YouDoNotHaveSpace
	release
	end

ViridianCity_Gym_EventScript_Jason::
	trainerbattle_single TRAINER_TAMER_JASON, ViridianCity_Gym_Text_JasonIntro, ViridianCity_Gym_Text_JasonDefeat
	msgbox ViridianCity_Gym_Text_JasonPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Cole::
	trainerbattle_single TRAINER_TAMER_COLE, ViridianCity_Gym_Text_ColeIntro, ViridianCity_Gym_Text_ColeDefeat
	msgbox ViridianCity_Gym_Text_ColePostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Atsushi::
	trainerbattle_single TRAINER_BLACK_BELT_ATSUSHI, ViridianCity_Gym_Text_AtsushiIntro, ViridianCity_Gym_Text_AtsushiDefeat
	msgbox ViridianCity_Gym_Text_AtsushiPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Kiyo::
	trainerbattle_single TRAINER_BLACK_BELT_KIYO, ViridianCity_Gym_Text_KiyoIntro, ViridianCity_Gym_Text_KiyoDefeat
	msgbox ViridianCity_Gym_Text_KiyoPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Takashi::
	trainerbattle_double TRAINER_BLACK_BELT_TAKASHI, ViridianCity_Gym_Text_TakashiIntro, ViridianCity_Gym_Text_TakashiDefeat, SE_Text_DoubleTrainerNeedTwo
	msgbox ViridianCity_Gym_Text_TakashiPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Samuel::
	trainerbattle_single TRAINER_COOLTRAINER_SAMUEL, ViridianCity_Gym_Text_SamuelIntro, ViridianCity_Gym_Text_SamuelDefeat
	msgbox ViridianCity_Gym_Text_SamuelPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Yuji::
	trainerbattle_single TRAINER_COOLTRAINER_YUJI, ViridianCity_Gym_Text_YujiIntro, ViridianCity_Gym_Text_YujiDefeat
	msgbox ViridianCity_Gym_Text_YujiPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_Warren::
	trainerbattle_single TRAINER_COOLTRAINER_WARREN, ViridianCity_Gym_Text_WarrenIntro, ViridianCity_Gym_Text_WarrenDefeat
	msgbox ViridianCity_Gym_Text_WarrenPostBattle, MSGBOX_AUTOCLOSE
	end

ViridianCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_LEADER_GIOVANNI, ViridianCity_Gym_EventScript_GymGuyPostVictory
	msgbox ViridianCity_Gym_Text_GymGuyAdvice
	release
	end

ViridianCity_Gym_EventScript_GymGuyPostVictory::
	famechecker FAMECHECKER_GIOVANNI, 4
	msgbox ViridianCity_Gym_Text_GymGuyPostVictory
	release
	end

ViridianCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE16_GET, ViridianCity_Gym_EventScript_GymStatuePostVictory
	msgbox ViridianCity_Gym_Text_GymStatue
	releaseall
	end

ViridianCity_Gym_EventScript_GymStatuePostVictory::
	msgbox ViridianCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

ViridianCity_Gym_Text_GiovanniIntro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Blue:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Yo! Finally got here, huh?\p"
	.string "I'm Blue, the leader of this gym.\p"
	.string "…You're telling me you conquered\n"
	.string "all the gyms in Kanto?\p"
	.string "Heh! And the Hoenn LEAGUE too?\n"
	.string "Then don't hold back.\p"
	.string "I'm going to show you why I was once\n"
	.string "the champion!$"

ViridianCity_Gym_Text_GiovanniDefeat::
	.string "What?\n"
	.string "How the heck did I lose to you?\p"
	.string "…Tch, all right…\n"
	.string "Here, take this--it's the EARTHBADGE.\n"
	.string "{PAUSE_MUSIC}{PLAY_BGM}{MUS_OBTAIN_BADGE}{PAUSE 0xFE}{PAUSE 0x56}{RESUME_MUSIC}$"

ViridianCity_Gym_Text_GiovanniPostBattle::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Blue:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …Listen, you.\p"
	.string "You'd better not get too cocky just\n"
	.string "because you beat me.\p"
	.string "With all eight Kanto badges, Lance\n"
	.string "will take you on at full power.\p"
	.string "And there's someone on Mt. Silver…\n"
	.string "Red. The one guy I could never beat.\p"
	.string "Go see for yourself how strong\n"
	.string "he is!$"

ViridianCity_Gym_Text_ExplainEarthBadgeTakeThis::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Blue:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The EARTHBADGE is proof that\n"
	.string "you beat every gym in Kanto.\p"
	.string "With it, you can face the stronger\n"
	.string "Elite Four and enter Mt. Silver.\p"
	.string "Here, take this TM too.$"

ViridianCity_Gym_Text_ReceivedTM26FromGiovanni::
	.string "{PLAYER} received TM26\n"
	.string "from Blue.$"

ViridianCity_Gym_Text_ExplainTM26::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Blue:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} TM26 contains EARTHQUAKE.\p"
	.string "It's a powerful attack that causes\n"
	.string "a massive tremor.$"

ViridianCity_Gym_Text_YouDoNotHaveSpace::
	.string "You do not have space for this!$"

ViridianCity_Gym_Text_YujiIntro::
	.string "Heh!\n"
	.string "You must be running out of steam\l"
	.string "by now!$"

ViridianCity_Gym_Text_YujiDefeat::
	.string "I ran out of gas!$"

ViridianCity_Gym_Text_YujiPostBattle::
	.string "You'll need power to keep up with\n"
	.string "our gym leader.$"

ViridianCity_Gym_Text_AtsushiIntro::
	.string "Rrrroar!\n"
	.string "I'm working myself into a rage!$"

ViridianCity_Gym_Text_AtsushiDefeat::
	.string "Wargh!$"

ViridianCity_Gym_Text_AtsushiPostBattle::
	.string "I'm still not worthy!$"

ViridianCity_Gym_Text_JasonIntro::
	.string "Pokémon and I, we make wonderful\n"
	.string "music together!$"

ViridianCity_Gym_Text_JasonDefeat::
	.string "You are in perfect harmony!$"

ViridianCity_Gym_Text_JasonPostBattle::
	.string "Do you know the identity of our\n"
	.string "gym leader?$"

ViridianCity_Gym_Text_KiyoIntro::
	.string "Karate is the ultimate form of\n"
	.string "martial arts!$"

ViridianCity_Gym_Text_KiyoDefeat::
	.string "Aiyah!$"

ViridianCity_Gym_Text_KiyoPostBattle::
	.string "If my Pokémon were as good at\n"
	.string "karate as I…$"

ViridianCity_Gym_Text_WarrenIntro::
	.string "The truly talented win with style.$"

ViridianCity_Gym_Text_WarrenDefeat::
	.string "I lost my grip!$"

ViridianCity_Gym_Text_WarrenPostBattle::
	.string "The leader will scold me for\n"
	.string "losing this way…$"

ViridianCity_Gym_Text_TakashiIntro::
	.string "I'm the KARATE KING!\n"
	.string "Your fate rests with me!$"

ViridianCity_Gym_Text_TakashiDefeat::
	.string "Ayah!$"

ViridianCity_Gym_Text_TakashiPostBattle::
	.string "The Pokémon League?\n"
	.string "You? Don't get cocky!$"

ViridianCity_Gym_Text_ColeIntro::
	.string "Your Pokémon will cower at the\n"
	.string "crack of my whip!$"

ViridianCity_Gym_Text_ColeDefeat::
	.string "Yowch!\n"
	.string "Whiplash!$"

ViridianCity_Gym_Text_ColePostBattle::
	.string "Wait!\n"
	.string "I was just careless!$"

ViridianCity_Gym_Text_SamuelIntro::
	.string "Viridian Gym was closed for a\n"
	.string "long time.\p"
	.string "But now, our leader is back!$"

ViridianCity_Gym_Text_SamuelDefeat::
	.string "I was beaten?$"

ViridianCity_Gym_Text_SamuelPostBattle::
	.string "You can go on to the Pokémon\n"
	.string "LEAGUE only by defeating our gym\l"
	.string "leader!$"

ViridianCity_Gym_Text_GymGuyAdvice::
	.string "Yo!\n"
	.string "Hey there, champion!\p"
	.string "The Viridian leader is Blue,\n"
	.string "Prof. Oak's grandson.\p"
	.string "He was the champion once, so this\n"
	.string "will be the toughest of all the\l"
	.string "gym leaders.$"

ViridianCity_Gym_Text_GymGuyPostVictory::
	.string "Blow me away! You beat Blue, the\n"
	.string "former champion!$"

ViridianCity_Gym_Text_GymStatue::
	.string "Viridian POKéMON GYM\n"
	.string "Leader: Blue\p"
	.string "Winning Trainers:\n"
	.string "Red$"

ViridianCity_Gym_Text_GymStatuePlayerWon::
	.string "Viridian POKéMON GYM\n"
	.string "Leader: Blue\p"
	.string "Winning Trainers:\n"
	.string "Red, {PLAYER}$"

