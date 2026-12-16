IcePath_B2F_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, IcePath_B2F_OnTransition
	.byte 0

@ Older saves can have a dropped boulder hidden on both floors.
IcePath_B2F_OnTransition:
	goto_if_set FLAG_HIDE_ICEPATH_B1F_BOULDER1, IcePath_B2F_RevealBoulder1
IcePath_B2F_CheckBoulder2:
	goto_if_set FLAG_HIDE_ICEPATH_B1F_BOULDER2, IcePath_B2F_RevealBoulder2
IcePath_B2F_CheckBoulder3:
	goto_if_set FLAG_HIDE_ICEPATH_B1F_BOULDER3, IcePath_B2F_RevealBoulder3
IcePath_B2F_CheckBoulder4:
	goto_if_set FLAG_HIDE_ICEPATH_B1F_BOULDER4, IcePath_B2F_RevealBoulder4
	return

IcePath_B2F_RevealBoulder1:
	clearflag FLAG_HIDE_ICEPATH_B2F_BOULDER1
	goto IcePath_B2F_CheckBoulder2

IcePath_B2F_RevealBoulder2:
	clearflag FLAG_HIDE_ICEPATH_B2F_BOULDER2
	goto IcePath_B2F_CheckBoulder3

IcePath_B2F_RevealBoulder3:
	clearflag FLAG_HIDE_ICEPATH_B2F_BOULDER3
	goto IcePath_B2F_CheckBoulder4

IcePath_B2F_RevealBoulder4:
	clearflag FLAG_HIDE_ICEPATH_B2F_BOULDER4
	return

IcePath_B2F_EventScript_Item_MaxPotion::
	finditem ITEM_MAX_POTION
	end

IcePath_B2F_EventScript_Item_FullHeal::
	finditem ITEM_FULL_HEAL
	end

IcePath_B2F_EventScript_Item_Carbos::
	finditem ITEM_CARBOS
	end
