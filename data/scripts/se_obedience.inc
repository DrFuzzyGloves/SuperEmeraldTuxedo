@ - PPPP3 - Gym leaders announce obedience from the badge count at the win.
Common_EventScript_RegionObedienceMessage::
	special Special_GetGymObedienceMessage
	goto_if_eq VAR_RESULT, 0xFF, Common_EventScript_RegionObedienceOff
	goto_if_eq VAR_RESULT, 0, Common_EventScript_RegionObedienceAll
	buffernumberstring STR_VAR_1, VAR_0x8004
	buffernumberstring STR_VAR_2, VAR_RESULT
	goto_if_eq VAR_0x8004, 1, Common_EventScript_RegionObedienceOneBadge
	msgbox Common_Text_RegionObedienceBadges, MSGBOX_DEFAULT
	return

Common_EventScript_RegionObedienceOneBadge::
	msgbox Common_Text_RegionObedienceOneBadge, MSGBOX_DEFAULT
	return

Common_EventScript_RegionObedienceAll::
	msgbox Common_Text_RegionObedienceAll, MSGBOX_DEFAULT
	return

Common_EventScript_RegionObedienceOff::
	msgbox Common_Text_RegionObedienceOff, MSGBOX_DEFAULT
	return

Common_Text_RegionObedienceOneBadge:
	.string "With 1 badge, Pokémon up to\n"
	.string "Level {STR_VAR_2} will obey you.\p"
	.string "A Pokémon you caught uses the\n"
	.string "level where you met it.\p"
	.string "A traded Pokémon uses its\n"
	.string "current level.$"

Common_Text_RegionObedienceBadges:
	.string "With {STR_VAR_1} badges, Pokémon up to\n"
	.string "Level {STR_VAR_2} will obey you.\p"
	.string "A Pokémon you caught uses the\n"
	.string "level where you met it.\p"
	.string "A traded Pokémon uses its\n"
	.string "current level.$"

Common_Text_RegionObedienceAll:
	.string "With 8 badges, every Pokémon\n"
	.string "will obey you.$"

Common_Text_RegionObedienceOff:
	.string "Pokémon will obey you here,\n"
	.string "whatever their level.$"
