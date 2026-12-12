OreburghCity_Gym_sinnoh_MapScripts::
	.byte 0


OreburghCity_Gym_Text_RoarkPost::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Roark:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} In this region of Sinnoh, there are\n"
	.string "seven other gym leaders.\p"
	.string "I should warn you--they're a lot\n"
	.string "tougher than I am!$"

SE_S_OreburghCity_Gym_OreburghCity_Gym_EventScript_Roark::
	msgbox OreburghCity_Gym_Text_RoarkPost, MSGBOX_NPC
	end

OreburghCity_Gym_EventScript_Jonathon::
	trainerbattle_single TRAINER_JOSH_SINNOH, OreburghCity_Gym_Text_JonathonIntro, OreburghCity_Gym_Text_JonathonDefeat
	msgbox OreburghCity_Gym_Text_JonathonPost, MSGBOX_AUTOCLOSE
	end

OreburghCity_Gym_Text_JonathonPost::
	.string "The path behind the rocks would have\n"
	.string "kept you out of my sight, you know!$"

OreburghCity_Gym_Text_JonathonDefeat::
	.string "Now I understand why you decided to\n"
	.string "battle with me.$"

OreburghCity_Gym_Text_JonathonIntro::
	.string "You came straight down the dig?\n"
	.string "Then you're ready to battle!$"

OreburghCity_Gym_EventScript_Darius::
	trainerbattle_single TRAINER_TOMMY_SINNOH, OreburghCity_Gym_Text_DariusIntro, OreburghCity_Gym_Text_DariusDefeat
	msgbox OreburghCity_Gym_Text_DariusPost, MSGBOX_AUTOCLOSE
	end

OreburghCity_Gym_Text_DariusPost::
	.string "One day, I'm going to become a tough\n"
	.string "trainer like you.$"

OreburghCity_Gym_Text_DariusDefeat::
	.string "Gggh… This is humiliating!$"

OreburghCity_Gym_Text_DariusIntro::
	.string "Only those who want to win can\n"
	.string "challenge a Pokémon gym!$"

OreburghCity_Gym_EventScript_Guide::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_BADGE1_GET, OreburghCity_Gym_EventScript_GuideWon
	msgbox OreburghCity_Gym_Text_Guide, MSGBOX_DEFAULT
	msgbox OreburghCity_Gym_Text_SNGuideInfo, MSGBOX_DEFAULT
	release
	end

OreburghCity_Gym_Text_SNGuideInfo::
	.string "Let me tell you about this gym!\p"
	.string "The gym leader is Roark, the\n"
	.string "Rock-Loving Honor Student. He is also\l"
	.string "the young boss of the Oreburgh Mine.\p"
	.string "He uses Rock-type Pokémon like\n"
	.string "Geodude, Onix and his partner\l"
	.string "Cranidos.\p"
	.string "Rock types are weak to Water, Grass,\n"
	.string "Fighting, Ground and Steel moves!\p"
	.string "This gym is a mine dig. Twice, the\n"
	.string "rocks squeeze the tunnel into a gap,\l"
	.string "and a trainer keeps watch over it.\p"
	.string "Walk through the gap and you'll have\n"
	.string "to battle.\p"
	.string "But every rock pile hides a short way\n"
	.string "around. Take it and you can reach\l"
	.string "Roark without a fight. Your call!$"

OreburghCity_Gym_Text_Guide::
	.string "Howdy! How's it going, champion?\p"
	.string "The gym leader is a user of Rock-type\n"
	.string "Pokémon.\p"
	.string "Well, listen. Rock-type Pokémon really\n"
	.string "hate water, all right?\p"
	.string "They're also weak to Grass-type moves.\p"
	.string "Gee, they sure have weaknesses!\p"
	.string "But don't think it will be easy.\p"
	.string "You don't get to be a gym leader\n"
	.string "without covering for weaknesses.\p"
	.string "Going after a Rock-type Pokémon with\n"
	.string "a Fire-type Pokémon won't be\p"
	.string "easy, either.\p"
	.string "That's all the advice I can give.\n"
	.string "Thanks for listening!$"

OreburghCity_Gym_EventScript_GuideWon::
	msgbox OreburghCity_Gym_Text_GuideWon, MSGBOX_DEFAULT
	release
	end

OreburghCity_Gym_Text_GuideWon::
	.string "Oh! {PLAYER}! You've taken care of the\n"
	.string "gym leader!\p"
	.string "So, did my advice come in handy or\n"
	.string "what?\p"
	.string "If my advice was useful, it'd be great\n"
	.string "if you'd become my fan!$"

OreburghCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_SINNOH_BADGE1_GET, OreburghCity_Gym_EventScript_GymStatuePostVictory
	msgbox OreburghCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

OreburghCity_Gym_Text_GymStatue::
	.string "Oreburgh City POKéMON GYM\n"
	.string "Leader: Roark\p"
	.string "Certified TRAINERS:\n"
	.string "Barry, Lucas$"

OreburghCity_Gym_EventScript_GymStatuePostVictory::
	msgbox OreburghCity_Gym_Text_GymStatuePlayerWon, MSGBOX_DEFAULT
	releaseall
	end

OreburghCity_Gym_Text_GymStatuePlayerWon::
	.string "Oreburgh City POKéMON GYM\n"
	.string "Leader: Roark\p"
	.string "Certified TRAINERS:\n"
	.string "Barry, Lucas, {PLAYER}$"
