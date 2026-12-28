SnowpointCity_PokemonCenter_1F_sinnoh_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SE_SnowpointCity_PC_OnTransition
	.byte 0


SnowpointCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_SNOWPOINT_CITY_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

SnowpointCity_PokemonCenter_1F_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox SnowpointCity_PokemonCenter_1F_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

SnowpointCity_PokemonCenter_1F_Text_PtNpc1_0::
	.string "You know how there are many Ice-type\n"
	.string "Pokémon around Snowpoint City?\p"
	.string "I wonder if they also live in the\n"
	.string "temple?$"

SnowpointCity_PokemonCenter_1F_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox SnowpointCity_PokemonCenter_1F_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

SnowpointCity_PokemonCenter_1F_Text_PtNpc2_0::
	.string "Sound gets swallowed up by the snow.\n"
	.string "That's why it's very quiet here.$"

SnowpointCity_PokemonCenter_1F_EventScript_PtNpc3::
	lock
	faceplayer
	playmoncry SPECIES_PSYDUCK, CRY_MODE_NORMAL
	msgbox SnowpointCity_PokemonCenter_1F_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

SnowpointCity_PokemonCenter_1F_Text_PtNpc3_0::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Psyduck:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Gaga guwawa!$"

SnowpointCity_PokemonCenter_1F_EventScript_PtNpc4::
	goto_if_set FLAG_SINNOH_BADGE7_GET, SnowpointCity_PokemonCenter_1F_EventScript_SNMayleneAfter
	msgbox SnowpointCity_PokemonCenter_1F_Text_SNMayleneBefore, MSGBOX_NPC
	end

SnowpointCity_PokemonCenter_1F_Text_SNMayleneBefore::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Maylene:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Brrr…\p"
	.string "Oh! You're the champion from Hoenn,\n"
	.string "aren't you? Are you taking the gym\l"
	.string "challenge?\p"
	.string "I'm hoping to see Candice soon, but I'm\n"
	.string "staying put until I warm up again first.\p"
	.string "Oh, you should know that Candice is a\n"
	.string "user of Ice-type Pokémon.\p"
	.string "I really admire Candice. She's so\n"
	.string "studious.\p"
	.string "She wanted to practice against me to\n"
	.string "learn about the Fighting type.\p"
	.string "It's because the Ice type matches up\n"
	.string "badly against the Fighting type.$"

SnowpointCity_PokemonCenter_1F_EventScript_SNMayleneAfter::
	msgbox SnowpointCity_PokemonCenter_1F_Text_PtNpc4, MSGBOX_NPC
	end

SnowpointCity_PokemonCenter_1F_Text_PtNpc4::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Maylene:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh! That's the Icicle badge!\n"
	.string "You must have beaten Candice.\p"
	.string "Rock Climb can be learned by Rock-type\n"
	.string "or Fighting-type Pokémon, I think.$"

SE_SnowpointCity_PC_OnTransition::
	setrespawn HEAL_LOCATION_SNOWPOINT_CITY_SINNOH
	end
