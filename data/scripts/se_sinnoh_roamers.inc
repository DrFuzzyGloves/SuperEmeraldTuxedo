SE_EventScript_StaticMesprit::
	lock
	faceplayer
	setvar VAR_0x8004, SPECIES_MESPRIT
	special SE_StartSinnohRoamer
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_SinnohRoamerGone
	setflag FLAG_SN_HIDE_MESPRIT
	playmoncry SPECIES_MESPRIT, CRY_MODE_ENCOUNTER
	waitmoncry
	removeobject VAR_LAST_TALKED
	msgbox SE_Text_MespritRoaming
	release
	end

SE_EventScript_StaticCresselia::
	lock
	faceplayer
	setvar VAR_0x8004, SPECIES_CRESSELIA
	special SE_StartSinnohRoamer
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_SinnohRoamerGone
	setflag FLAG_SN_HIDE_CRESSELIA
	setflag FLAG_SE_CRESSELIA_LEFT_LUNAR_WING
	playmoncry SPECIES_CRESSELIA, CRY_MODE_ENCOUNTER
	waitmoncry
	removeobject VAR_LAST_TALKED
	call FullmoonIsland_Forest_EventScript_SpawnLunarWing
	msgbox SE_Text_CresseliaRoaming
	release
	end

SE_EventScript_SinnohRoamerGone::
	removeobject VAR_LAST_TALKED
	release
	end

SE_Text_MespritRoaming:
	.string "Mesprit flew off across Sinnoh!\p"
	.string "You can find its current route in\n"
	.string "your Journal or Pokédex.$"

SE_Text_CresseliaRoaming:
	.string "Cresselia left a Lunar Wing and\n"
	.string "flew off across Sinnoh.\p"
	.string "You can find its current route in\n"
	.string "your Journal or Pokédex.$"
