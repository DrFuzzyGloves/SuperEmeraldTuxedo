SurvivalArea_House2_sinnoh_MapScripts::
	.byte 0


SurvivalArea_House2_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_SN_SURVIVAL_AREA_SOUTH_HOUSE_TM42, SurvivalArea_House2_EventScript_PtNpc1_ExplainFacade
	msgbox SurvivalArea_House2_Text_PtNpc1_0, MSGBOX_DEFAULT
	giveitem ITEM_TM65, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SN_SURVIVAL_AREA_SOUTH_HOUSE_TM42
	goto SurvivalArea_House2_EventScript_PtNpc1_ExplainFacade

SurvivalArea_House2_EventScript_PtNpc1_ExplainFacade::
	msgbox SurvivalArea_House2_Text_PtNpc1_1, MSGBOX_DEFAULT
	release
	end

SurvivalArea_House2_Text_PtNpc1_1::
	.string "BODY SLAM's a good move for your Pokémon\n"
	.string "to have.\p"
	.string "It hits hard and may leave the foe\n"
	.string "paralyzed.$"

SurvivalArea_House2_Text_PtNpc1_0::
	.string "There's a move that slams the foe with\n"
	.string "the user's full body weight.\p"
	.string "It may even paralyze the target.\p"
	.string "I've got the Technical Machine for it\n"
	.string "right here. You want it?$"
