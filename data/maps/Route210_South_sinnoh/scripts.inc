Route210_South_sinnoh_MapScripts::
	.byte 0

Route210_South_EventScript_Fabian::
	trainerbattle_single TRAINER_DEAN_SINNOH, Route210_South_Text_FabianIntro, Route210_South_Text_FabianDefeat
	msgbox Route210_South_Text_FabianPost, MSGBOX_AUTOCLOSE
	end

Route210_South_Text_FabianPost::
	.string "My cover is blown, so what should I do?\p"
	.string "Maybe I'll go catch some contests in\n"
	.string "Hearthome City. Maybe I'll do that.$"

Route210_South_Text_FabianDefeat::
	.string "I concede defeat…$"

Route210_South_Text_FabianIntro::
	.string "I am one of the Ninja Trio! Being\n"
	.string "discovered means I must battle!$"

Route210_South_EventScript_Brennan::
	trainerbattle_single TRAINER_RODNEY_SINNOH, Route210_South_Text_BrennanIntro, Route210_South_Text_BrennanDefeat
	msgbox Route210_South_Text_BrennanPost, MSGBOX_AUTOCLOSE
	end

Route210_South_Text_BrennanPost::
	.string "While I hid in the tall grass, I sensed\n"
	.string "Pokémon all around me!\p"
	.string "Furtive sounds of movement… Stifled\n"
	.string "cries… I heard them!$"

Route210_South_Text_BrennanDefeat::
	.string "I concede defeat…$"

Route210_South_Text_BrennanIntro::
	.string "I am one of the Ninja Trio! Being\n"
	.string "discovered means I must battle!$"

Route210_South_EventScript_TeriTia::
	trainerbattle_double TRAINER_RICHARD_SINNOH, Route210_South_Text_TeriTiaIntro, Route210_South_Text_TeriTiaDefeat, Route210_South_Text_TeriTiaNotEnough
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route210_South_EventScript_TeriTia_Rematch
	msgbox Route210_South_Text_TeriTiaPost, MSGBOX_AUTOCLOSE
	end

Route210_South_Text_TeriTiaPost::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Teri:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Our mommy is a twin, too.$"

Route210_South_EventScript_TeriTia_Rematch::
	trainerbattle_rematch_double TRAINER_RICHARD_SINNOH, Route210_South_Text_TeriTiaIntro, Route210_South_Text_TeriTiaDefeat, Route210_South_Text_TeriTiaNotEnough
	msgbox Route210_South_Text_TeriTiaPost, MSGBOX_AUTOCLOSE
	end

Route210_South_Text_TeriTiaNotEnough::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Teri:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} We want to battle with lots of\n"
	.string "Pokémon.$"

Route210_South_Text_TeriTiaDefeat::
	.string "Teri: We tried really hard together,\n"
	.string "but we lost anyway.$"

Route210_South_Text_TeriTiaIntro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Teri:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Yay! We're gonna battle with lots\n"
	.string "of Pokémon!$"

Route210_South_EventScript_Bruce::
	trainerbattle_single TRAINER_HERMAN_SINNOH, Route210_South_Text_BruceIntro, Route210_South_Text_BruceDefeat
	msgbox Route210_South_Text_BrucePost, MSGBOX_AUTOCLOSE
	end

Route210_South_Text_BrucePost::
	.string "A Pokémon TRAINER's good at finding\n"
	.string "stuff, I guess.$"

Route210_South_Text_BruceDefeat::
	.string "I concede defeat…$"

Route210_South_Text_BruceIntro::
	.string "I am one of the Ninja Trio! Being\n"
	.string "discovered means I must battle!\p"
	.string "But how did you discover me? Don't\n"
	.string "tell me you're a ninja, too!$"

Route210_South_EventScript_Wyatt::
	trainerbattle_single TRAINER_SANTIAGO_SINNOH, Route210_South_Text_WyattIntro, Route210_South_Text_WyattDefeat
	msgbox Route210_South_Text_WyattPost, MSGBOX_AUTOCLOSE
	end

Route210_South_Text_WyattPost::
	.string "I wish I could just run from all this…\n"
	.string "Just joking.$"

Route210_South_Text_WyattDefeat::
	.string "…Oh, serious woe. I wasn't prepared\n"
	.string "emotionally for this.$"

Route210_South_Text_WyattIntro::
	.string "I'm warmed up and limber. I'm OK to\n"
	.string "battle!$"

Route210_South_EventScript_Kahlil::
	trainerbattle_single TRAINER_GILBERT_SINNOH, Route210_South_Text_KahlilIntro, Route210_South_Text_KahlilDefeat
	msgbox Route210_South_Text_KahlilPost, MSGBOX_AUTOCLOSE
	end

Route210_South_Text_KahlilPost::
	.string "The Veilstone Department Store is\n"
	.string "pretty impressive!\p"
	.string "Did you know they even sell POKéBLOCKS?$"

Route210_South_Text_KahlilDefeat::
	.string "Hey, hey, did you take a good look?$"

Route210_South_Text_KahlilIntro::
	.string "Hey, check this out! Look at the\n"
	.string "luster of my Pokémon's fur!$"

Route210_South_EventScript_Amber::
	trainerbattle_single TRAINER_FRANKLIN_SINNOH, Route210_South_Text_AmberIntro, Route210_South_Text_AmberDefeat
	msgbox Route210_South_Text_AmberPost, MSGBOX_AUTOCLOSE
	end

Route210_South_Text_AmberPost::
	.string "The best way to raise Pokémon?\p"
	.string "…Hmm, when it comes right down to it,\n"
	.string "isn't it all about love?$"

Route210_South_Text_AmberDefeat::
	.string "It's all right! I'm still a rookie!$"

Route210_South_Text_AmberIntro::
	.string "I'm a rookie breeder, but I'll do my\n"
	.string "very best!$"

Route210_South_EventScript_AvaMatt::
	trainerbattle_double TRAINER_KEVIN_SINNOH, Route210_South_Text_AvaMattIntro, Route210_South_Text_AvaMattDefeat, Route210_South_Text_AvaMattNotEnough
	msgbox Route210_South_Text_AvaMattPost, MSGBOX_AUTOCLOSE
	end

Route210_South_Text_AvaMattPost::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Matt:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I reckon the bonds between you\n"
	.string "and your Pokémon are like the bonds\l"
	.string "parents share with their kids.$"

Route210_South_Text_AvaMattNotEnough::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Matt:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, there's no way you could\n"
	.string "beat us both with one Pokémon.$"

Route210_South_Text_AvaMattDefeat::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Matt:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Parent-and-child power couldn't\n"
	.string "get the job done.$"

Route210_South_Text_AvaMattIntro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Matt:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Uhohoho! I'll show y'all how\n"
	.string "tightly I've bonded with my daughter!$"

Route210_South_EventScript_Marco::
	trainerbattle_single TRAINER_JACK_SINNOH, Route210_South_Text_MarcoIntro, Route210_South_Text_MarcoDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route210_South_EventScript_Marco_Rematch
	msgbox Route210_South_Text_MarcoPost, MSGBOX_AUTOCLOSE
	end

Route210_South_Text_MarcoPost::
	.string "When I cuddle with my Pokémon, I can\n"
	.string "feel not just their bodies' warmth,\l"
	.string "but their compassion.$"

Route210_South_EventScript_Marco_Rematch::
	trainerbattle_rematch TRAINER_JACK_SINNOH, Route210_South_Text_MarcoIntro, Route210_South_Text_MarcoDefeat
	msgbox Route210_South_Text_MarcoPost, MSGBOX_AUTOCLOSE
	end

Route210_South_Text_MarcoDefeat::
	.string "Hahahah! Your Pokémon sure can be\n"
	.string "counted on!$"

Route210_South_Text_MarcoIntro::
	.string "My Pokémon toughened up while working\n"
	.string "on the ranch.\p"
	.string "I'm right proud of them!$"

Route210_South_EventScript_SNPtACETRAINERF::
	msgbox Route210_South_EventScript_SNPtACETRAINERF_Text, MSGBOX_NPC
	end

Route210_South_EventScript_SNPtACETRAINERF_Text::
	.string "If they had to keep flying forever,\n"
	.string "bird Pokémon would eventually crash.$"

Route210_South_EventScript_PtSign1::
	msgbox Route210_South_Text_PtSign1, MSGBOX_SIGN
	end

Route210_South_Text_PtSign1::
	.string "Rt. 210 Solaceon Town$"

Route210_South_EventScript_PtSign2::
	msgbox Route210_South_Text_PtSign2, MSGBOX_SIGN
	end

Route210_South_Text_PtSign2::
	.string "Café Cabin Freshly Squeezed Milk$"

Route210_South_sinnoh_EventScript_SNHoneyTree::
	lock
	setvar VAR_0x8004, 7
	special SinnohHoneyState
	goto_if_eq VAR_RESULT, 0, Route210_South_sinnoh_EventScript_SNHoneyTree_Fresh
	goto_if_eq VAR_RESULT, 2, Route210_South_sinnoh_EventScript_SNHoneyTree_Battle
	msgbox SN_HoneyTree_Text_Wait, MSGBOX_DEFAULT
	release
	end

Route210_South_sinnoh_EventScript_SNHoneyTree_Battle::
	setvar VAR_0x8004, 7
	special SinnohHoneyClear
	setwildbattle SPECIES_WURMPLE, 5
	special SinnohHoneyTreeMon
	msgbox SN_HoneyTree_Text_Mon, MSGBOX_DEFAULT
	closemessage
	dowildbattle
	release
	end

Route210_South_sinnoh_EventScript_SNHoneyTree_End::
	release
	end

Route210_South_sinnoh_EventScript_SNHoneyTree_Fresh::
	msgbox SN_HoneyTree_Text_Scent, MSGBOX_DEFAULT
	checkitem ITEM_HONEY
	goto_if_eq VAR_RESULT, FALSE, Route210_South_sinnoh_EventScript_SNHoneyTree_End
	msgbox SN_HoneyTree_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route210_South_sinnoh_EventScript_SNHoneyTree_End
	removeitem ITEM_HONEY
	setvar VAR_0x8004, 7
	special SinnohHoneySlather
	msgbox SN_HoneyTree_Text_Done, MSGBOX_DEFAULT
	goto Route210_South_sinnoh_EventScript_SNHoneyTree_End
