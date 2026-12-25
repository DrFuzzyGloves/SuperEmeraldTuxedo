SilphCo_11F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SilphCo_11F_OnLoad
	.byte 0

SilphCo_11F_OnLoad::
	call_if_unset FLAG_SILPH_11F_DOOR, EventScript_Close11FDoor
	end

SilphCo_11F_EventScript_President::
	lock
	faceplayer
	goto_if_set FLAG_SE_GIOVANNI_REWARD_PENDING, SilphCo_11F_EventScript_GiovanniReward
	call SE_EventScript_SilphPresidentGift
	goto_if_set FLAG_GOT_MASTER_BALL_FROM_SILPH, SilphCo_11F_EventScript_AlreadyGotMasterBall
	msgbox SilphCo_11F_Text_GiftForVisitingChampion
	checkitemspace ITEM_MASTER_BALL
	goto_if_eq VAR_RESULT, FALSE, SilphCo_11F_EventScript_NoRoomForMasterBall
	giveitem_msg SilphCo_11F_Text_ObtainedMasterBallFromPresident, ITEM_MASTER_BALL, 1, MUS_RG_OBTAIN_KEY_ITEM
	msgbox SilphCo_11F_Text_ThatsOurSecretPrototype
	setflag FLAG_GOT_MASTER_BALL_FROM_SILPH
	release
	end

SilphCo_11F_EventScript_GiovanniReward::
	msgbox SilphCo_11F_Text_GiovanniReward
	call SE_EventScript_GiveGiovanniReward
	call_if_set FLAG_SE_GIOVANNI_REWARD_PENDING, Common_EventScript_BagIsFull
	release
	end

SilphCo_11F_Text_GiovanniReward:
	.string "The police returned the crates.\n"
	.string "Your Master Ball was with them.$"

SilphCo_11F_EventScript_NoRoomForMasterBall::
	msgbox SilphCo_11F_Text_YouHaveNoRoomForThis
	release
	end

SilphCo_11F_EventScript_AlreadyGotMasterBall::
	@ Team activity off: keep the pre-Giovanni welcome. See team_activity_calls.txt.
	@ goto_if_ge VAR_SE_ROCKET_QUEST, 7, SilphCo_11F_EventScript_AfterGiovanni
	msgbox SilphCo_11F_Text_WelcomeBack
	release
	end

SilphCo_11F_EventScript_AfterGiovanni::
	msgbox SilphCo_11F_Text_AfterGiovanni
	release
	end

SilphCo_11F_EventScript_Secretary::
	msgbox SilphCo_11F_Text_SilphOpenToVisitors, MSGBOX_NPC
	end

SilphCo_11F_EventScript_FloorSign::
	msgbox SilphCo_11F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_11F_Text_GiftForVisitingChampion::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}President:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Welcome to Silph!\p"
	.string "I hear you're the champion of\n"
	.string "Hoenn. I'd like you to have this.$"

SilphCo_11F_Text_ObtainedMasterBallFromPresident::
	.string "{PLAYER} obtained a Master Ball\n"
	.string "from the PRESIDENT!$"

SilphCo_11F_Text_ThatsOurSecretPrototype::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}President:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You can't buy that\n"
	.string "anywhere.\p"
	.string "It's our secret prototype Master\n"
	.string "Ball.\p"
	.string "It will catch any Pokémon without\n"
	.string "fail!\p"
	.string "You should be quiet about using it,\n"
	.string "though.$"

SilphCo_11F_Text_YouHaveNoRoomForThis::
	.string "You have no room for this.$"

SilphCo_11F_Text_WelcomeBack::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}President:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Welcome back!\n"
	.string "Our researchers have been busy.$"

SilphCo_11F_Text_AfterGiovanni::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}President:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} With Giovanni gone,\n"
	.string "Silph's research is back on track.\p"
	.string "Thank you for bringing our work\n"
	.string "back from Celadon.$"

SilphCo_11F_Text_SilphOpenToVisitors::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Secretary:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Welcome!\p"
	.string "Silph is open to visitors again.\n"
	.string "It's good to see people back here.$"

SilphCo_11F_Text_FloorSign::
	.string "Silph Co. Head Office\n"
	.string "11F$"

