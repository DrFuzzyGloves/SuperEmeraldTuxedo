CelesticTown_Ruins_sinnoh_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SE_Coronet_OnTransition
	.byte 0

SE_Coronet_OnTransition:
	setflag FLAG_SE_HIDE_CORONET_CYNTHIA
	goto_if_unset FLAG_SE_SINNOH_LEAGUE_CLEARED, SE_Coronet_TransitionEnd
	@ Team activity off: Cynthia stays hidden. See team_activity_calls.txt.
	@ goto_if_lt VAR_SE_GALACTIC_QUEST, 9, SE_Coronet_TransitionEnd
	goto SE_Coronet_TransitionEnd
	@ clearflag FLAG_SE_HIDE_CORONET_CYNTHIA
SE_Coronet_TransitionEnd:
	end

SE_EventScript_CoronetCynthia::
	lock
	faceplayer
	goto_if_set FLAG_SE_CORONET_COMPLETED, SE_Coronet_CynthiaAfter
	goto_if_unset FLAG_SE_CORONET_STARTED, SE_Coronet_CynthiaIntro
	goto_if_unset FLAG_SE_CORONET_PILLAR_NOTE, SE_Coronet_CynthiaPillar
	goto_if_unset FLAG_SE_CORONET_CAVE_NOTE, SE_Coronet_CynthiaCave
	msgbox SE_Coronet_Text_CynthiaConclusion, MSGBOX_DEFAULT
	setflag FLAG_SE_CORONET_COMPLETED
	release
	end

SE_Coronet_CynthiaIntro:
	msgbox SE_Coronet_Text_CynthiaIntro, MSGBOX_DEFAULT
	setflag FLAG_SE_CORONET_STARTED
	release
	end

SE_Coronet_CynthiaPillar:
	msgbox SE_Coronet_Text_CynthiaPillar, MSGBOX_DEFAULT
	release
	end

SE_Coronet_CynthiaCave:
	msgbox SE_Coronet_Text_CynthiaCave, MSGBOX_DEFAULT
	release
	end

SE_Coronet_CynthiaAfter:
	goto SE_EventScript_PlatesCynthia

SE_Coronet_Text_CynthiaIntro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Cynthia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Looker has closed his case,\n"
	.string "but Cyrus left us with a question.\p"
	.string "Why did he choose Spear Pillar?\p"
	.string "My grandmother noticed the same sign\n"
	.string "in this painting and in two other\l"
	.string "places: the altar on Mt. Coronet,\l"
	.string "and the stones in Turnback Cave.\p"
	.string "Could you read them both? The Journal\n"
	.string "will help you keep track.$"

SE_Coronet_Text_CynthiaPillar:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Cynthia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Look at the altar high up\n"
	.string "on Spear Pillar, on Mt. Coronet.$"

SE_Coronet_Text_CynthiaCave:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Cynthia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Check the stones in the\n"
	.string "deepest room of Turnback Cave, near\n"
	.string "Sendoff Spring.$"

SE_Coronet_Text_CynthiaConclusion:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Cynthia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The altar speaks of two\n"
	.string "forces holding the world together.\p"
	.string "The cave remembers a third, on the\n"
	.string "other side. See the same shape here?\p"
	.string "Cyrus read the altar as instructions.\n"
	.string "I think the people who carved it\n"
	.string "meant it as a warning.\p"
	.string "I'll make sure both accounts stay\n"
	.string "here in Celestic. Thank you.$"

CelesticTown_Ruins_EventScript_SNElder::
	call CelesticTown_Ruins_EventScript_SNCharm
	lock
	faceplayer
	@ Super Emerald: HMs are only found in Hoenn, so the elder no longer gives SURF
	msgbox CelesticTown_Ruins_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

CelesticTown_Ruins_Text_PtNpc1_0::
	.string "That cave painting isn't protected\n"
	.string "simply because it's old.\p"
	.string "We've preserved it because we value\n"
	.string "the memories that it represents.\p"
	.string "It is a legacy of people and Pokémon\n"
	.string "beyond measure.\p"
	.string "A man who fails to understand that…\n"
	.string "What world could he dream of?$"

CelesticTown_Ruins_EventScript_SNCharmEnd::
	return

CelesticTown_Ruins_EventScript_SNCharm::
	goto_if_unset FLAG_SN_RECEIVED_OLD_CHARM, CelesticTown_Ruins_EventScript_SNCharmEnd
	lock
	faceplayer
	msgbox CelesticTown_Ruins_Text_SNCharm, MSGBOX_DEFAULT
	clearflag FLAG_SN_RECEIVED_OLD_CHARM
	playse SE_SUCCESS
	msgbox CelesticTown_Ruins_Text_SNCharm2, MSGBOX_DEFAULT
	msgbox CelesticTown_Ruins_Text_SNCharm3, MSGBOX_DEFAULT
	release
	goto CelesticTown_Ruins_EventScript_SNCharmEnd

CelesticTown_Ruins_Text_SNCharm3::
	.string "This Old CHARM is something made in\n"
	.string "Celestic Town long, long ago.\p"
	.string "It was made in honor of a mythical\n"
	.string "deity said to have created Sinnoh.\p"
	.string "These Old Charms are still discovered\n"
	.string "now and again.\p"
	.string "Since you're in Celestic Town, why not\n"
	.string "look around inside the ruins?$"

CelesticTown_Ruins_Text_SNCharm2::
	.string "{PLAYER} handed over the Old CHARM to\n"
	.string "the elder.$"

CelesticTown_Ruins_Text_SNCharm::
	.string "Oh, you were magnificent! Aren't you\n"
	.string "quite the trainer?\p"
	.string "As the elder of Celestic Town, I give\n"
	.string "you my thanks.\p"
	.string "Oh? That Old CHARM… May I see that,\n"
	.string "dear?\p"
	.string "… What's that?\p"
	.string "You say Cynthia entrusted you with it\n"
	.string "to deliver to me?\p"
	.string "That Cynthia… She's my granddaughter.$"

CelesticTown_Ruins_EventScript_PtSign1::
	msgbox CelesticTown_Ruins_Text_PtSign1, MSGBOX_SIGN
	end

CelesticTown_Ruins_Text_PtSign1::
	.string "{PLAYER} examined the ancient cave\n"
	.string "painting.\p"
	.string "Mysterious designs cover a whole\n"
	.string "section of the wall.\p"
	.string "There are three strange things forming\n"
	.string "a triangle.\p"
	.string "In the middle of them, a shining\n"
	.string "sphere?\p"
	.string "What is this all about?$"

CelesticTown_Ruins_EventScript_PtSign2::
	msgbox CelesticTown_Ruins_Text_PtSign2, MSGBOX_SIGN
	end

CelesticTown_Ruins_Text_PtSign2::
	.string "{PLAYER} examined the ancient cave\n"
	.string "painting.\p"
	.string "Mysterious designs cover a whole\n"
	.string "section of the wall.\p"
	.string "There are three strange things forming\n"
	.string "a triangle.\p"
	.string "In the middle of them, a shining\n"
	.string "sphere?\p"
	.string "What is this all about?$"
