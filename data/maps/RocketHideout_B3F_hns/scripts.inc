RocketHideout_B3F_hns_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, RocketHideout_B3F_OnLoad
	.byte 0

@ Super Emerald: the Heart & Soul password door (Lance's raid) has no password event here.
@ It opens once the OFFICER sends the player to the hideout (ROCKET quest stage 4), so the
@ Archer and Ariana double battle behind it can be reached; it stays open afterwards.
RocketHideout_B3F_OnLoad::
	@ Team activity off: the password door stays closed. See team_activity_calls.txt.
	@ goto_if_ge VAR_SE_ROCKET_QUEST, 4, RocketHideout_B3F_EventScript_OpenDoor
	end

RocketHideout_B3F_EventScript_OpenDoor::
	setmetatile 11, 11, 0x378, FALSE
	setmetatile 11, 12, 0x380, FALSE
	setmetatile 12, 11, 0x379, FALSE
	setmetatile 12, 12, 0x379, FALSE
	setmetatile 13, 11, 0x379, FALSE
	setmetatile 13, 12, 0x379, FALSE
	end

RocketHideout_B3F_EventScript_Item_Protein::
	finditem ITEM_PROTEIN
	end

RocketHideout_B3F_EventScript_Item_IceHeal::
	finditem ITEM_ICE_HEAL
	end

RocketHideout_B3F_EventScript_Item_HyperPotion::
	finditem ITEM_HYPER_POTION
	end

RocketHideout_B3F_EventScript_Item_GuardSpec::
	finditem ITEM_GUARD_SPEC
	end

RocketHideout_B3F_EventScript_Item_FullHeal::
	finditem ITEM_FULL_HEAL
	end

RocketHideout_B3F_Text_B3FLockedDoorNeedsPassword::
    .string "The door's closed…\p"
    .string "It needs two passwords to open.$"

SE_J_RocketHideout_B3F_hns_RocketHideout_B3F_EventScript_Door::
	@ Team activity off: the password door stays closed. See team_activity_calls.txt.
	@ goto_if_ge VAR_SE_ROCKET_QUEST, 4, RocketHideout_B3F_EventScript_DoorOpen
	msgbox RocketHideout_B3F_Text_B3FLockedDoorNeedsPassword, MSGBOX_SIGN
	end

RocketHideout_B3F_EventScript_DoorOpen::
	end
