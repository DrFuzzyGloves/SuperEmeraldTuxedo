OlivineCity_Gym_hns_MapScripts::
	.byte 0


OlivineCity_Gym_Text_JasmineSteelTypeIntro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Jasmine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …Thank you for your help at the\n"
	.string "LIGHTHOUSE…\p"
	.string "But this is different.\n"
	.string "Please allow me to introduce myself.\p"
	.string "I am Jasmine, a gym leader.\n"
	.string "I use the STEEL-type.\p"
	.string "…Do you know about the STEEL-type?\p"
	.string "It's a type that was only recently\n"
	.string "discovered.\p"
	.string "…Um… May I begin?$"

SE_J_OlivineCity_Gym_hns_OlivineCity_Gym_EventScript_Jasmine::
	msgbox OlivineCity_Gym_Text_JasmineSteelTypeIntro, MSGBOX_NPC
	end

OlivineCity_Gym_EventScript_Lass::
	trainerbattle_single TRAINER_SE_OLIVINE_MIKI, OlivineCity_Gym_Text_LassSeen, OlivineCity_Gym_Text_LassBeaten
	goto_if_set FLAG_JOHTO_BADGE6_GET, OlivineCity_Gym_EventScript_Lass2
	msgbox OlivineCity_Gym_Text_LassAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Gym_Text_LassSeen::
	.string "Jasmine is waiting up ahead.\p"
	.string "She's gentle, but her STEEL-type\n"
	.string "Pokémon won't go easy on you.\l"
	.string "You'll have to get past me first!$"

OlivineCity_Gym_Text_LassBeaten::
	.string "You're ready to face her…$"

OlivineCity_Gym_Text_LassAfter::
	.string "Jasmine is so gentle, but wait\n"
	.string "until you see her battle!$"

OlivineCity_Gym_EventScript_Lass2::
	msgbox OlivineCity_Gym_Text_Lass2, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_Gym_Text_Lass2::
	.string "You are amazing…\n"
	.string "You should aim even higher, since\l"
	.string "you have such potential.\p"
	.string "Have you been to Mahogany Town?$"

OlivineCity_Gym_EventScript_Gent::
	trainerbattle_single TRAINER_SE_OLIVINE_HOWARD, OlivineCity_Gym_Text_GentSeen, OlivineCity_Gym_Text_GentBeaten
	goto_if_set FLAG_JOHTO_BADGE6_GET, OlivineCity_Gym_EventScript_Gent2
	msgbox OlivineCity_Gym_Text_GentAfter, MSGBOX_AUTOCLOSE
	end

OlivineCity_Gym_Text_GentSeen::
	.string "Jasmine is in the gym today.\p"
	.string "Listen carefully when she speaks.\n"
	.string "Her voice is soft, but her Pokémon\l"
	.string "never miss a command.\p"
	.string "Show me you can handle that!$"

OlivineCity_Gym_Text_GentBeaten::
	.string "Go on. She's waiting.$"

OlivineCity_Gym_Text_GentAfter::
	.string "Her voice is soft, but her Pokémon\n"
	.string "never miss a command.$"

OlivineCity_Gym_EventScript_Gent2::
	msgbox OlivineCity_Gym_Text_Gent2, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_Gym_Text_Gent2::
	.string "Impressive!\n"
	.string "You should continue your journey to\l"
	.string "different places.\p"
	.string "Since you can use SURF, why don't you\n"
	.string "try it on the Lake of Rage?$"

OlivineCity_Gym_Text_GymGuideText::
	.string "Jasmine's Skarmory scatters spikes.\p"
	.string "The more you switch Pokémon, the\n"
	.string "more those spikes can hurt.\p"
	.string "Save some strength for Steelix, too!$"

SE_J_OlivineCity_Gym_hns_OlivineCity_Gym_EventScript_GymGuide::
	msgbox OlivineCity_Gym_Text_GymGuideText, MSGBOX_NPC
	end

OlivineCity_Gym_EventScript_Statue::
	lock
	goto_if_set FLAG_JOHTO_BADGE6_GET, OlivineCity_Gym_EventScript_Statue2
	msgbox OlivineCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_Gym_Text_GymStatue::
	.string "Olivine City POKéMON GYM\p"
	.string "Jasmine's Certified Trainers:\n"
	.string "Gold$"

OlivineCity_Gym_EventScript_Statue2::
	msgbox OlivineCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_Gym_Text_GymStatueCertified::
	.string "Olivine City POKéMON GYM\p"
	.string "Jasmine's Certified Trainers:\n"
	.string "Gold, {PLAYER}$"
