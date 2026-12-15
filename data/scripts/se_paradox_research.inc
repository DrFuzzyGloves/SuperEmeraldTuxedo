SE_TERA_EventScript_ParadoxResearch::
	goto_if_set FLAG_SE_GEETA_PARADOX_IRON_TREADS, SE_TERA_EventScript_ParadoxComplete
	goto_if_set FLAG_SE_GEETA_PARADOX_GREAT_TUSK, SE_TERA_EventScript_ParadoxFuture
	checkspecies SPECIES_DONPHAN
	goto_if_eq VAR_RESULT, FALSE, SE_TERA_EventScript_ParadoxBringDonphan
	msgbox SE_TERA_Text_ParadoxPast, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_TERA_EventScript_ParadoxLater
	givemon SPECIES_GREAT_TUSK, 62
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, SE_EventScript_BaseRewardNoRoom
	setflag FLAG_SE_GEETA_PARADOX_GREAT_TUSK
	bufferspeciesname STR_VAR_1, SPECIES_GREAT_TUSK
	call SE_EventScript_BaseMonReceived
	msgbox SE_TERA_Text_ParadoxBringTusk
	release
	end

SE_TERA_EventScript_ParadoxFuture::
	checkspecies SPECIES_GREAT_TUSK
	goto_if_eq VAR_RESULT, FALSE, SE_TERA_EventScript_ParadoxNeedTusk
	msgbox SE_TERA_Text_ParadoxIron, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_TERA_EventScript_ParadoxLater
	givemon SPECIES_IRON_TREADS, 62
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, SE_EventScript_BaseRewardNoRoom
	setflag FLAG_SE_GEETA_PARADOX_IRON_TREADS
	bufferspeciesname STR_VAR_1, SPECIES_IRON_TREADS
	call SE_EventScript_BaseMonReceived
	goto SE_TERA_EventScript_ParadoxComplete

SE_TERA_EventScript_ParadoxBringDonphan::
	msgbox SE_TERA_Text_ParadoxNeedDonphan
	release
	end

SE_TERA_EventScript_ParadoxNeedTusk::
	msgbox SE_TERA_Text_ParadoxBringTusk
	release
	end

SE_TERA_EventScript_ParadoxComplete::
	msgbox SE_TERA_Text_ParadoxComplete
	release
	end

SE_TERA_EventScript_ParadoxLater::
	msgbox SE_TERA_Text_ParadoxLater
	release
	end

SE_TERA_Text_ParadoxReturn:
	.string "I'm going back to the Safari Zone\n"
	.string "to study some reports from Paldea.\p"
	.string "Come see me at the gate.$"

SE_TERA_Text_ParadoxNeedDonphan:
	.string "Have you heard of Paradox Pokémon?\n"
	.string "Some resemble familiar species.\p"
	.string "I'd like to compare one of them\n"
	.string "with a Donphan from Johto.\p"
	.string "Could you show me a Donphan\n"
	.string "in your party?$"

SE_TERA_Text_ParadoxPast:
	.string "Your Donphan's tusks are much\n"
	.string "shorter than a Great Tusk's.\p"
	.string "I've been caring for one from\n"
	.string "Paldea. Would you take it along\l"
	.string "and observe how it behaves?$"

SE_TERA_Text_ParadoxBringTusk:
	.string "Bring a Great Tusk in your party\n"
	.string "when you're ready to compare it\l"
	.string "with another Paradox Pokémon.$"

SE_TERA_Text_ParadoxIron:
	.string "See how Great Tusk walks?\n"
	.string "Iron Treads rolls instead.\p"
	.string "Both resemble Donphan, but they're\n"
	.string "each a species in their own right.\p"
	.string "Would you care for Iron Treads\n"
	.string "and observe it, too?$"

SE_TERA_Text_ParadoxComplete:
	.string "Thank you for helping with my\n"
	.string "research. Now you can observe both\l"
	.string "Pokémon for yourself.$"

SE_TERA_Text_ParadoxLater:
	.string "Of course. Come back when you're\n"
	.string "ready to take it with you.$"
