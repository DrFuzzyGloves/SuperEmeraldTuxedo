Route213_FootstepHouse_sinnoh_MapScripts::
	.byte 0


Route213_FootstepHouse_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox Route213_FootstepHouse_Text_PtNpc1, MSGBOX_DEFAULT
	setspeaker Route213_FootstepHouse_Text_DrFootstepName
	goto VerdanturfTown_FriendshipRatersHouse_EventScript_RateLeadMon
	end

Route213_FootstepHouse_Text_DrFootstepName:
	.string "Dr. Footstep$"

Route213_FootstepHouse_Text_PtNpc1::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Dr. Footstep:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Do you want to know the\n"
	.string "feelings of your Pokémon?\p"
	.string "Let your lead Pokémon walk in front\n"
	.string "of me…\p"
	.string "From its footprints, I can tell how\n"
	.string "it feels about you!$"
