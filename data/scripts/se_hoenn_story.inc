@ Super Emerald: new Hoenn story scenes (AUDIT pass 57). The rival in Mossdeep City (after HM08 Dive)
@ and at the Victory Road entrance in Ever Grande City (eight badges, one last battle).

SE_EventScript_MossdeepRival::
	lock
	faceplayer
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, SE_EventScript_MossdeepBrendan
	playbgm MUS_ENCOUNTER_MAY, TRUE
	msgbox SE_Text_MossdeepMay, MSGBOX_DEFAULT
	giveitem ITEM_DIVE_BALL, 5
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_MossdeepRivalBagFull
	msgbox SE_Text_MossdeepMayAfter, MSGBOX_DEFAULT
	goto SE_EventScript_MossdeepRivalLeave

SE_EventScript_MossdeepBrendan::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	msgbox SE_Text_MossdeepBrendan, MSGBOX_DEFAULT
	giveitem ITEM_DIVE_BALL, 5
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_MossdeepRivalBagFull
	msgbox SE_Text_MossdeepBrendanAfter, MSGBOX_DEFAULT
SE_EventScript_MossdeepRivalLeave::
	setflag FLAG_SE_HOENN_RIVAL_MOSSDEEP
	goto SE_EventScript_RivalFlyAway

SE_EventScript_MossdeepRivalBagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	savebgm MUS_DUMMY
	fadedefaultbgm
	release
	end

SE_EventScript_RivalFlyAway::
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 50
	setfieldeffectargument 0, 1
	dofieldeffect FLDEFF_NPCFLY_OUT
	delay 15
	removeobject VAR_LAST_TALKED
	waitfieldeffect FLDEFF_NPCFLY_OUT
	savebgm MUS_DUMMY
	fadedefaultbgm
	release
	end

SE_EventScript_EverGrandeRival::
	lock
	faceplayer
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, SE_EventScript_EverGrandeBrendan
	playbgm MUS_ENCOUNTER_MAY, TRUE
	msgbox SE_Text_EverGrandeMay, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_EverGrandeMayNotYet
	switch VAR_STARTER_MON
	case 1, SE_EventScript_EverGrandeMayTorchic
	case 2, SE_EventScript_EverGrandeMayMudkip
	trainerbattle_no_intro TRAINER_SE_MAY_EVERGRANDE_TREECKO, SE_Text_EverGrandeMayDefeat
	goto SE_EventScript_EverGrandeMayWon
SE_EventScript_EverGrandeMayTorchic::
	trainerbattle_no_intro TRAINER_SE_MAY_EVERGRANDE_TORCHIC, SE_Text_EverGrandeMayDefeat
	goto SE_EventScript_EverGrandeMayWon
SE_EventScript_EverGrandeMayMudkip::
	trainerbattle_no_intro TRAINER_SE_MAY_EVERGRANDE_MUDKIP, SE_Text_EverGrandeMayDefeat
SE_EventScript_EverGrandeMayWon::
	msgbox SE_Text_EverGrandeMayAfter, MSGBOX_DEFAULT
	setflag FLAG_SE_HOENN_RIVAL_EVERGRANDE
	goto SE_EventScript_RivalFlyAway

SE_EventScript_EverGrandeMayNotYet::
	msgbox SE_Text_EverGrandeMayNotYet, MSGBOX_DEFAULT
	savebgm MUS_DUMMY
	fadedefaultbgm
	release
	end

SE_EventScript_EverGrandeBrendan::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	msgbox SE_Text_EverGrandeBrendan, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_EverGrandeBrendanNotYet
	switch VAR_STARTER_MON
	case 1, SE_EventScript_EverGrandeBrendanTorchic
	case 2, SE_EventScript_EverGrandeBrendanMudkip
	trainerbattle_no_intro TRAINER_SE_BRENDAN_EVERGRANDE_TREECKO, SE_Text_EverGrandeBrendanDefeat
	goto SE_EventScript_EverGrandeBrendanWon
SE_EventScript_EverGrandeBrendanTorchic::
	trainerbattle_no_intro TRAINER_SE_BRENDAN_EVERGRANDE_TORCHIC, SE_Text_EverGrandeBrendanDefeat
	goto SE_EventScript_EverGrandeBrendanWon
SE_EventScript_EverGrandeBrendanMudkip::
	trainerbattle_no_intro TRAINER_SE_BRENDAN_EVERGRANDE_MUDKIP, SE_Text_EverGrandeBrendanDefeat
SE_EventScript_EverGrandeBrendanWon::
	msgbox SE_Text_EverGrandeBrendanAfter, MSGBOX_DEFAULT
	setflag FLAG_SE_HOENN_RIVAL_EVERGRANDE
	goto SE_EventScript_RivalFlyAway

SE_EventScript_EverGrandeBrendanNotYet::
	msgbox SE_Text_EverGrandeBrendanNotYet, MSGBOX_DEFAULT
	savebgm MUS_DUMMY
	fadedefaultbgm
	release
	end

SE_Text_MossdeepMay:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}May:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}{KUN}! Is it true?\n"
	.string "You stopped Team Magma at the\l"
	.string "Space Center?\p"
	.string "Wow… You've grown so strong since\n"
	.string "Littleroot.\p"
	.string "My dad wants me to study the\n"
	.string "Pokémon that live under the sea.\p"
	.string "But with Dive, you'll get there\n"
	.string "first. Take these Dive Balls!$"

SE_Text_MossdeepMayAfter:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}May:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Dive Balls work best on\n"
	.string "Pokémon you meet underwater.\p"
	.string "The sea near Sootopolis looks\n"
	.string "strange lately… Be careful!$"

SE_Text_MossdeepBrendan:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Brendan:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hey, {PLAYER}!\n"
	.string "So it was you who stopped Team\l"
	.string "Magma at the Space Center?\p"
	.string "Heh… I guess you're the strong one\n"
	.string "between us now.\p"
	.string "My dad has me studying the Pokémon\n"
	.string "that live under the sea.\p"
	.string "But you've got Dive, so you'll beat\n"
	.string "me down there. Take these!$"

SE_Text_MossdeepBrendanAfter:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Brendan:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Dive Balls work best on\n"
	.string "Pokémon you find underwater.\p"
	.string "The sea near Sootopolis looks\n"
	.string "strange lately. Watch yourself!$"

SE_Text_EverGrandeMay:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}May:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}{KUN}!\n"
	.string "I knew you'd come this way.\p"
	.string "Eight Badges… You're going to\n"
	.string "challenge the Pokémon League!\p"
	.string "Before you enter Victory Road,\n"
	.string "will you battle me one last time?$"

SE_Text_EverGrandeMayNotYet:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}May:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh… Then heal up and come\n"
	.string "back. I'll wait right here!$"

SE_Text_EverGrandeMayDefeat:
	.string "… … … … … …\p"
	.string "You're ready, {PLAYER}{KUN}.\n"
	.string "No doubt about it.$"

SE_Text_EverGrandeMayAfter:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}May:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} On Route 103, I was the one\n"
	.string "teaching you…\p"
	.string "Now look at you! Go show the\n"
	.string "Elite Four what you can do.\p"
	.string "I'll be cheering for you from\n"
	.string "Littleroot!$"

SE_Text_EverGrandeBrendan:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Brendan:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Took you long\n"
	.string "enough, {PLAYER}.\p"
	.string "Eight Badges, huh? So you're\n"
	.string "really taking on the League.\p"
	.string "Before you go into Victory Road,\n"
	.string "battle me one last time. Ready?$"

SE_Text_EverGrandeBrendanNotYet:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Brendan:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Not yet? Fine. Heal up.\n"
	.string "I'm not going anywhere.$"

SE_Text_EverGrandeBrendanDefeat:
	.string "…Yeah. I figured.\p"
	.string "You're the real deal, {PLAYER}.$"

SE_Text_EverGrandeBrendanAfter:
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Brendan:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I had a head start on\n"
	.string "you, and you still left me behind.\p"
	.string "So you'd better win. Don't make\n"
	.string "me look bad out there!\p"
	.string "I'll be waiting back in Littleroot.$"
