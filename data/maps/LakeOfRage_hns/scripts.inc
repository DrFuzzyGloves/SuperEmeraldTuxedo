LakeOfRage_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LakeOfRage_OnTransition
	.byte 0

@ Super Emerald: the lake has tides, like Shoal Cave (high from 9 to 15 and from 21 to 3)
LakeOfRage_OnTransition::
	setflag FLAG_HIDE_LAKE_OF_RAGE_GYARADOS @ Super Emerald: the red GYARADOS is long gone (Lois and the lass speak of it in the past)
	special UpdateShoalTideFlag
	goto_if_set FLAG_SYS_SHOAL_TIDE, LakeOfRage_EventScript_SetHighTide
	setweather WEATHER_NONE
	setmaplayoutindex LAYOUT_LAKE_OF_RAGE_LOW_TIDE_HNS
	end

LakeOfRage_EventScript_SetHighTide::
	setmaplayoutindex LAYOUT_LAKE_OF_RAGE_HNS
	random 2
	goto_if_eq VAR_RESULT, 1, LakeOfRage_EventScript_ThunderStorm
	setweather WEATHER_NONE
	end

LakeOfRage_EventScript_ThunderStorm::
	setweather WEATHER_RAIN_THUNDERSTORM
	end

LakeOfRage_EventScript_Lass::
	msgbox LakeOfRage_Text_CooltrainerF, MSGBOX_NPC
	end

LakeOfRage_Text_CooltrainerF::
    .string "Did my eyes deceive me? I saw a\n"
    .string "red Gyarados in the LAKE…\p"
    .string "But I thought Gyarados were\n"
    .string "usually blue?$"

LakeOfRage_EventScript_Andre::
	trainerbattle_single TRAINER_ANDRE_HNS, LakeOfRage_Text_FisherAndreSeen, LakeOfRage_Text_FisherAndreBeaten
	msgbox LakeOfRage_Text_FisherAndreAfter, MSGBOX_AUTOCLOSE
	end

LakeOfRage_Text_FisherAndreAfter::
    .string "I won't lose as an angler! I catch\n"
    .string "Pokémon all day.$"

LakeOfRage_Text_FisherAndreBeaten::
    .string "I might be an expert angler, but\n"
    .string "I stink as a Pokémon trainer…$"

LakeOfRage_Text_FisherAndreSeen::
    .string "Let me battle with the Pokémon I\n"
    .string "just caught!$"

LakeOfRage_Text_Gramps::
	.string "The Gyarados here went on a\n"
	.string "rampage once. A bad omen, it was!\p"
	.string "Thankfully, the LAKE is calm again.$"

SE_J_LakeOfRage_hns_LakeOfRage_EventScript_Gramps::
	msgbox LakeOfRage_Text_Gramps, MSGBOX_NPC
	end

LakeOfRage_EventScript_Raymond::
	trainerbattle_single TRAINER_RAYMOND_HNS, LakeOfRage_Text_FisherRaymondSeen, LakeOfRage_Text_FisherRaymondBeaten
	msgbox LakeOfRage_Text_FisherRaymondAfter, MSGBOX_AUTOCLOSE
	end

LakeOfRage_Text_FisherRaymondAfter::
    .string "Why can't I catch any good\n"
    .string "Pokémon?$"

LakeOfRage_Text_FisherRaymondBeaten::
    .string "My line's all tangled up…$"

LakeOfRage_Text_FisherRaymondSeen::
    .string "No matter what I do, all I catch\n"
    .string "are the same Pokémon…$"

LakeOfRage_Text_MeetWesley::
    .string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Wesley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Well, how do you do?\p"
    .string "I'm a member of the WEEKDAY family!\n"
    .string "Can you guess my favorite day?$"

SE_J_LakeOfRage_hns_LakeOfRage_EventScript_Wesley::
	msgbox LakeOfRage_Text_MeetWesley, MSGBOX_NPC
	end

LakeOfRage_EventScript_Lois::
	trainerbattle_single TRAINER_LOIS_HNS, LakeOfRage_Text_CooltrainerfLoisSeen, LakeOfRage_Text_CooltrainerfLoisBeaten
	msgbox LakeOfRage_Text_CooltrainerfLoisAfter, MSGBOX_AUTOCLOSE
	end

LakeOfRage_Text_CooltrainerfLoisAfter::
    .string "Come to think of it, I've seen a\n"
    .string "pink Butterfree.$"

LakeOfRage_Text_CooltrainerfLoisBeaten::
    .string "Good going!$"

LakeOfRage_Text_CooltrainerfLoisSeen::
    .string "What happened to the red\n"
    .string "Gyarados?\p"
    .string "It's gone?\p"
    .string "Oh, darn. I came here for\n"
    .string "nothing?\p"
    .string "I know--let's battle!$"

LakeOfRage_Text_GyaradosCry::
    .string "{TEXT_COLORS RED LIGHT_RED WHITE}Gyarados:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Gyashaa!$"

SE_J_LakeOfRage_hns_LakeOfRage_EventScript_Gyarados::
	msgbox LakeOfRage_Text_GyaradosCry, MSGBOX_NPC
	end

LakeOfRage_EventScript_Aaron::
	trainerbattle_single TRAINER_AARON_HNS, LakeOfRage_Text_CooltrainermAaronSeen, LakeOfRage_Text_CooltrainermAaronBeaten
	msgbox LakeOfRage_Text_CooltrainermAaronAfter, MSGBOX_AUTOCLOSE
	end

LakeOfRage_Text_CooltrainermAaronAfter::
    .string "Pokémon and their trainer become\n"
    .string "powerful through constant battling.$"

LakeOfRage_Text_CooltrainermAaronBeaten::
    .string "Whew… Good battle.$"

LakeOfRage_Text_CooltrainermAaronSeen::
    .string "If a trainer spots another trainer,\n"
    .string "he has to make a challenge.\p"
    .string "That is our destiny.$"

LakeOfRage_EventScript_Item_Full_Restore::
	finditem ITEM_FULL_RESTORE
	end

SE_J_LakeOfRage_hns_LakeOfRage_EventScript_Item_Secret_Power::
	finditem ITEM_TM_BODY_SLAM
	end

LakeOfRage_EventScript_Item_Red_Flute::
	finditem ITEM_RED_FLUTE
	end

LakeOfRage_EventScript_Nerd::
	msgbox LakeOfRage_Text_SuperNerd, MSGBOX_NPC
	end

LakeOfRage_Text_SuperNerd::
	.string "I heard this lake was made by\n"
	.string "rampaging Gyarados.\p"
	.string "I wonder if that's really true?$"

LakeOfRage_EventScript_Sign1::
	msgbox LakeOfRage_Text_Sign, MSGBOX_SIGN
	end

LakeOfRage_Text_Sign::
    .string "Lake of Rage,\n"
    .string "also known as Gyarados LAKE.$"

LakeOfRage_EventScript_Sign2::
	msgbox LakeOfRage_Text_FishingGuruSign, MSGBOX_SIGN
	end

LakeOfRage_Text_FishingGuruSign::
    .string "FISHING GURU'S HOUSE$"
