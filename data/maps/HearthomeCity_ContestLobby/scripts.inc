@ Super Emerald: Hearthome's Contest Hall uses Lilycove's contest lobby scripts (contests,
@ BERRY BLENDERS for POKéBLOCKS, contest artist). FLAG_SE_HEARTHOME_CONTEST sends the player
@ back here after a contest, and makes the opponents Sinnoh's GYM LEADERS and ELITE FOUR.
HearthomeCity_ContestLobby_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, HearthomeCity_ContestLobby_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LilycoveCity_ContestLobby_OnFrame
	.byte 0

HearthomeCity_ContestLobby_OnTransition:
	setflag FLAG_SE_HEARTHOME_CONTEST
	goto SE_ContestLobby_OnTransition


SE_LisiaTour_Hearthome::
	goto_if_set FLAG_SE_LISIA_TOUR_DONE, SE_LisiaTour_LisiaAfter
	goto_if_unset FLAG_SE_LISIA_TOUR_LILYCOVE, SE_LisiaTour_LisiaBefore
	lock
	faceplayer
	msgbox SE_LisiaTour_Text_LisiaInvite, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SE_LisiaTour_Enter
	release
	end

SE_LisiaTour_LisiaBefore:
	msgbox SE_LisiaTour_Text_LisiaBefore, MSGBOX_NPC
	end

SE_LisiaTour_LisiaAfter:
	msgbox SE_LisiaTour_Text_LisiaAfter, MSGBOX_NPC
	end

SE_LisiaTour_Text_LisiaBefore:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lisia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Juan's helping me put on a\n"
	.string "Contest tour. Ask him about the\l"
	.string "first show in Lilycove City!$"

SE_LisiaTour_Text_LisiaInvite:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lisia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You made it! Altaria and I\n"
	.string "have been practicing since Lilycove.\p"
	.string "Take first place in this Cuteness\n"
	.string "Contest to finish the tour.\p"
	.string "Ready to go on stage?$"

SE_LisiaTour_Text_LisiaAfter:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lisia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The crowd loved your finale!\n"
	.string "I'm writing to Juan about it tonight.\p"
	.string "Come back for a regular Contest.\n"
	.string "We'd love to share the stage again!$"
