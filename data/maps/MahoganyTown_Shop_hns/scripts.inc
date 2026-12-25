MahoganyTown_Shop_hns_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, MahoganyTown_Shop_OnLoad
	.byte 0

@ Super Emerald: the hideout stairs behind the boxes (Heart & Soul draws them after the raid).
@ They open when the OFFICER sends the player here (ROCKET quest stage 4) and stay open.
MahoganyTown_Shop_OnLoad::
	@ Team activity off: the hideout stairs stay closed. See team_activity_calls.txt.
	@ goto_if_ge VAR_SE_ROCKET_QUEST, 4, MahoganyTown_Shop_EventScript_SetStairs
	end

MahoganyTown_Shop_EventScript_SetStairs::
	setmetatile 8, 4, 0x28D, FALSE
	end


MahoganyTown_Shop_Text_Granny::
	.string "I'm sorry, dear. The shop is closed\n"
	.string "for now.\p"
	.string "Strange folks used to hang around\n"
	.string "in the back. It gave me the creeps.$"

SE_J_MahoganyTown_Shop_hns_MahoganyTown_Shop_EventScript_Granny::
	msgbox MahoganyTown_Shop_Text_Granny, MSGBOX_NPC
	end
