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
