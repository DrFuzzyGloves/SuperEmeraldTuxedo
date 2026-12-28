@ - PPPP3 - Gym leaders announce the obedience level battles use.
Common_EventScript_RegionObedienceMessage::
	special Special_GetGymObedienceMessage
	goto_if_eq VAR_RESULT, 0, Common_EventScript_RegionObedienceAll
	buffernumberstring STR_VAR_2, VAR_RESULT
	msgbox Common_Text_RegionObedienceLevel, MSGBOX_DEFAULT
	return

Common_EventScript_RegionObedienceAll::
	msgbox Common_Text_RegionObedienceAll, MSGBOX_DEFAULT
	return

Common_Text_RegionObedienceLevel:
	.string "Pokémon up to Level {STR_VAR_2}\n"
	.string "will obey you.\p"
	.string "A Pokémon you caught uses the\n"
	.string "level where you met it.\p"
	.string "A traded Pokémon uses its\n"
	.string "current level.$"

Common_Text_RegionObedienceAll:
	.string "Every Pokémon will obey you.$"
