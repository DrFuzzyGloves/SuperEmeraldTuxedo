@ Super Emerald: the Dreamer trainer class (AUDIT pass 60), from the user's sprites. Dreamer Alice on
@ Route 120, and the Mysterious Sisters (Hex Maniac Luna and Dreamer Stella) on Mt. Pyre's slope, a
@ two-trainer double battle started by talking to either of them.

SE_EventScript_DreamerAlice::
	trainerbattle_single TRAINER_SE_DREAMER_ALICE, SE_Text_AliceIntro, SE_Text_AliceDefeat
	msgbox SE_Text_AlicePostBattle, MSGBOX_AUTOCLOSE
	end

SE_EventScript_MysteriousSisters::
	lock
	faceplayer
	goto_if_defeated TRAINER_SE_HEX_MANIAC_LUNA, SE_EventScript_MysteriousSistersAfter
	msgbox SE_Text_SistersIntro, MSGBOX_DEFAULT
	specialvar VAR_RESULT, CountPartyAliveNonEggMons
	goto_if_lt VAR_RESULT, 2, SE_EventScript_MysteriousSistersNeedTwo
	msgbox SE_Text_SistersIntro2, MSGBOX_DEFAULT
	closemessage
	trainerbattle_two_trainers TRAINER_SE_HEX_MANIAC_LUNA, SE_Text_LunaDefeat, TRAINER_SE_DREAMER_STELLA, SE_Text_StellaDefeat
SE_EventScript_MysteriousSistersAfter::
	msgbox SE_Text_SistersAfter, MSGBOX_DEFAULT
	release
	end

SE_EventScript_MysteriousSistersNeedTwo::
	msgbox SE_Text_SistersNeedTwo, MSGBOX_DEFAULT
	release
	end

SE_Text_AliceIntro:
	.string "I dreamed of a girl in a pink\n"
	.string "dress, battling on this very road…\p"
	.string "Wait, that's me! Let's battle!$"

SE_Text_AliceDefeat:
	.string "Am I still dreaming?$"

SE_Text_AlicePostBattle:
	.string "When I lose, I just go back to\n"
	.string "sleep and dream of winning.$"

SE_Text_SistersIntro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Luna:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hehehe… The spirits of the\n"
	.string "mountain told us you would come.\p"
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Stella:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} And I saw you in my dream\n"
	.string "last night! We are sisters, you see.$"

SE_Text_SistersIntro2:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Luna:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Shall we see whose dream\n"
	.string "comes true?$"

SE_Text_SistersNeedTwo:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Stella:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh… The spirits say you need\n"
	.string "two Pokémon to face us both.$"

SE_Text_LunaDefeat:
	.string "The spirits… were wrong?$"

SE_Text_StellaDefeat:
	.string "This wasn't in my dream…$"

SE_Text_SistersAfter:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Luna:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Sister dreams and I listen.\n"
	.string "Together, we see everything.\p"
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Stella:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Except how you beat us.\n"
	.string "I'll dream about that tonight!$"

@ More Dreamers across the regions (AUDIT pass 63), themed on sleep, dreams and the moon.

SE_EventScript_DreamerLucy::
	trainerbattle_single TRAINER_SE_DREAMER_LUCY, SE_Text_LucyIntro, SE_Text_LucyDefeat
	msgbox SE_Text_LucyPostBattle, MSGBOX_AUTOCLOSE
	end

SE_Text_LucyIntro:
	.string "I dreamed of a shooting star\n"
	.string "falling on Meteor Falls…\p"
	.string "Let's battle under it!$"

SE_Text_LucyDefeat:
	.string "A falling star… of defeat.$"

SE_Text_LucyPostBattle:
	.string "Swablu sings me to sleep every\n"
	.string "night. My dreams are so fluffy!$"

SE_EventScript_DreamerIvy::
	trainerbattle_single TRAINER_SE_DREAMER_IVY, SE_Text_IvyIntro, SE_Text_IvyDefeat
	msgbox SE_Text_IvyPostBattle, MSGBOX_AUTOCLOSE
	end

SE_Text_IvyIntro:
	.string "At night, the Drowzee here eat\n"
	.string "people's dreams.\p"
	.string "Will they eat yours after I win?$"

SE_Text_IvyDefeat:
	.string "That was a bad dream…$"

SE_Text_IvyPostBattle:
	.string "Hypno keeps the nightmares away.\n"
	.string "I sleep like a Snorlax!$"

SE_EventScript_DreamerClara::
	trainerbattle_single TRAINER_SE_DREAMER_CLARA, SE_Text_ClaraIntro, SE_Text_ClaraDefeat
	msgbox SE_Text_ClaraPostBattle, MSGBOX_AUTOCLOSE
	end

SE_Text_ClaraIntro:
	.string "Noctowl watches over me while I\n"
	.string "sleep. Now it watches you!$"

SE_Text_ClaraDefeat:
	.string "I must still be half asleep…$"

SE_Text_ClaraPostBattle:
	.string "Ecruteak's ghosts visit my dreams.\n"
	.string "They're nicer than they look!$"

SE_EventScript_DreamerBelle::
	trainerbattle_single TRAINER_SE_DREAMER_BELLE, SE_Text_BelleIntro, SE_Text_BelleDefeat
	msgbox SE_Text_BellePostBattle, MSGBOX_AUTOCLOSE
	end

SE_Text_BelleIntro:
	.string "A Snorlax sleeps near here, you\n"
	.string "know. I want to sleep like it!\p"
	.string "But first, a battle!$"

SE_Text_BelleDefeat:
	.string "Yawn… I lost…$"

SE_Text_BellePostBattle:
	.string "Snorlax snores so loudly that I\n"
	.string "have the strangest dreams.$"

SE_EventScript_DreamerSelene::
	trainerbattle_single TRAINER_SE_DREAMER_SELENE, SE_Text_SeleneIntro, SE_Text_SeleneDefeat
	msgbox SE_Text_SelenePostBattle, MSGBOX_AUTOCLOSE
	end

SE_Text_SeleneIntro:
	.string "They say Clefairy dance under\n"
	.string "the moon on Mt. Moon.\p"
	.string "I dream of dancing with them!$"

SE_Text_SeleneDefeat:
	.string "Even my dream has its limits…$"

SE_Text_SelenePostBattle:
	.string "One day I'll see the moon dance\n"
	.string "with my own eyes.$"

SE_EventScript_DreamerMelody::
	trainerbattle_single TRAINER_SE_DREAMER_MELODY, SE_Text_MelodyIntro, SE_Text_MelodyDefeat
	msgbox SE_Text_MelodyPostBattle, MSGBOX_AUTOCLOSE
	end

SE_Text_MelodyIntro:
	.string "A Hypno once lured a girl into\n"
	.string "Berry Forest. I dream of it…\p"
	.string "But my Hypno is a good one!$"

SE_Text_MelodyDefeat:
	.string "My dream broke into pieces…$"

SE_Text_MelodyPostBattle:
	.string "The sea breeze of Three Island\n"
	.string "is the best lullaby.$"

SE_EventScript_DreamerNina::
	trainerbattle_single TRAINER_SE_DREAMER_NINA, SE_Text_NinaIntro, SE_Text_NinaDefeat
	msgbox SE_Text_NinaPostBattle, MSGBOX_AUTOCLOSE
	end

SE_Text_NinaIntro:
	.string "In Canalave, a boy had awful\n"
	.string "nightmares. I wish him sweet ones.\p"
	.string "Will you battle me?$"

SE_Text_NinaDefeat:
	.string "A sweet dream… of losing.$"

SE_Text_NinaPostBattle:
	.string "They say a Pokémon of the full\n"
	.string "moon brings good dreams.$"

SE_EventScript_DreamerAurora::
	trainerbattle_single TRAINER_SE_DREAMER_AURORA, SE_Text_AuroraIntro, SE_Text_AuroraDefeat
	msgbox SE_Text_AuroraPostBattle, MSGBOX_AUTOCLOSE
	end

SE_Text_AuroraIntro:
	.string "The fog on this route feels like\n"
	.string "a dream, doesn't it?\p"
	.string "Let's see if you wake up!$"

SE_Text_AuroraDefeat:
	.string "I woke up from my dream…$"

SE_Text_AuroraPostBattle:
	.string "When the fog lifts, I always\n"
	.string "wish I were still dreaming.$"
