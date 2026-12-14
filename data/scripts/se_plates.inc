@ Super Emerald: the Arceus Plates quest (AUDIT pass 59). After "Echoes of Mt. Coronet", Cynthia gives
@ the Pixie Plate and asks for all seventeen. With every Plate (Bag or held by the party), the Hall of
@ Origin gives the Adamant Crystal, Lustrous Globe and Griseous Core (Origin Formes).

SE_EventScript_PlatesCynthia::
	goto_if_set FLAG_SE_PLATES_REWARD, SE_EventScript_PlatesCynthiaDone
	goto_if_set FLAG_SE_PLATES_STARTED, SE_EventScript_PlatesCynthiaProgress
	msgbox SE_Text_PlatesCynthiaIntro, MSGBOX_DEFAULT
	giveitem ITEM_PIXIE_PLATE
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_PlatesBagFull
	setflag FLAG_SE_PLATES_STARTED
	msgbox SE_Text_PlatesCynthiaGoal, MSGBOX_DEFAULT
	release
	end

SE_EventScript_PlatesBagFull::
	msgbox SE_Text_PlatesCynthiaBagFull, MSGBOX_DEFAULT
	release
	end

SE_EventScript_PlatesCynthiaProgress::
	special SE_CountPlates
	goto_if_eq VAR_0x8004, TRUE, SE_EventScript_PlatesCynthiaAll
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox SE_Text_PlatesCynthiaProgress, MSGBOX_DEFAULT
	release
	end

SE_EventScript_PlatesCynthiaAll::
	msgbox SE_Text_PlatesCynthiaAll, MSGBOX_DEFAULT
	release
	end

SE_EventScript_PlatesCynthiaDone::
	msgbox SE_Text_PlatesCynthiaDone, MSGBOX_DEFAULT
	release
	end

@ The spot where Arceus stands, once it has gone
SE_EventScript_HallOfOriginAltar::
	lockall
	call SE_EventScript_PlatesResonate
	goto_if_set FLAG_SE_PLATES_REWARD, SE_EventScript_HallOfOriginAltarDone
	msgbox SE_Text_HallOfOriginSilent, MSGBOX_DEFAULT
	releaseall
	end

SE_EventScript_HallOfOriginAltarDone::
	releaseall
	end

@ Called before the Arceus battle too
SE_EventScript_PlatesResonate::
	goto_if_unset FLAG_SE_PLATES_STARTED, Common_EventScript_NopReturn
	goto_if_set FLAG_SE_PLATES_REWARD, Common_EventScript_NopReturn
	special SE_CountPlates
	goto_if_ne VAR_0x8004, TRUE, Common_EventScript_NopReturn
	checkitemspace ITEM_ADAMANT_CRYSTAL
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_PlatesResonateNoRoom
	checkitemspace ITEM_LUSTROUS_GLOBE
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_PlatesResonateNoRoom
	checkitemspace ITEM_GRISEOUS_CORE
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_PlatesResonateNoRoom
	playse SE_M_HEAL_BELL
	msgbox SE_Text_PlatesResonate, MSGBOX_DEFAULT
	waitse
	setflag FLAG_SE_PLATES_REWARD
	giveitem ITEM_ADAMANT_CRYSTAL
	giveitem ITEM_LUSTROUS_GLOBE
	giveitem ITEM_GRISEOUS_CORE
	msgbox SE_Text_PlatesReturned, MSGBOX_DEFAULT
	return

SE_EventScript_PlatesResonateNoRoom::
	msgbox SE_Text_PlatesNoRoom, MSGBOX_DEFAULT
	return

SE_Text_PlatesCynthiaIntro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Cynthia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} There's one more thing the\n"
	.string "painting tells us.\p"
	.string "The Original One shaped the world\n"
	.string "with seventeen Plates.\p"
	.string "Sixteen of them are scattered\n"
	.string "across Sinnoh.\p"
	.string "The seventeenth was found here, in\n"
	.string "these ruins. Please, take it.$"

SE_Text_PlatesCynthiaGoal:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Cynthia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} If you gather all seventeen,\n"
	.string "take them to the Hall of Origin.\p"
	.string "They say the Plates answer each\n"
	.string "other there. I'd love to know if\l"
	.string "it's true.$"

SE_Text_PlatesCynthiaBagFull:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Cynthia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Your Bag is full. Make some\n"
	.string "room and come back.$"

SE_Text_PlatesCynthiaProgress:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Cynthia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You have {STR_VAR_1} of the\n"
	.string "seventeen Plates.\p"
	.string "They can be anywhere in Sinnoh,\n"
	.string "even in places you've already been.$"

SE_Text_PlatesCynthiaAll:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Cynthia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} All seventeen Plates!\p"
	.string "Take them to the Hall of Origin,\n"
	.string "beyond the altar of Spear Pillar.$"

SE_Text_PlatesCynthiaDone:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Cynthia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The Plates answered in the Hall\n"
	.string "of Origin? Then the legend is true…\p"
	.string "Thank you. I'll write this one\n"
	.string "down too.$"

SE_Text_HallOfOriginSilent:
	.string "A faint light lingers here.\n"
	.string "Nothing happens.$"

SE_Text_PlatesResonate:
	.string "The seventeen Plates began to glow…\p"
	.string "They rose and circled the hall,\n"
	.string "shining brighter and brighter…\p"
	.string "…A voice echoed in your mind.\p"
	.string "“The three who keep time, space\n"
	.string "and the other side…\p"
	.string "Show them the forms they had\n"
	.string "at the beginning.”$"

SE_Text_PlatesReturned:
	.string "The light faded, and the Plates\n"
	.string "came back to you.$"

SE_Text_PlatesNoRoom:
	.string "The Plates glowed faintly…\n"
	.string "Make room in your Bag.$"

