@ The old ship map IDs still exist so saves keep their original numbering.
SSAnne_Exterior_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SSAnne_Retired_OnFrame
	.byte 0

SSAnne_Retired_OnFrame:
	map_script_2 VAR_TEMP_0, 0, SSAnne_Retired_ReturnToVermilion
	.2byte 0

SSAnne_Retired_ReturnToVermilion:
	warp MAP_VERMILION_CITY, 23, 31
	waitstate
	end
