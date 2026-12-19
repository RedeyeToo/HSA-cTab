/*
 	Name: HSA_cTab_fnc_centerMapOnPlayerPosition
 	
 	Author(s):
		Gundy

 	Description:
		Center BFT Map on current player position
	
	Parameters:
		0: STRING - Name of uiNamespace display / dialog variable
 	
 	Returns:
		BOOLEAN - TRUE
 	
 	Example:
		['HSA_cTab_TAD_dlg'] call HSA_cTab_fnc_centerMapOnPlayerPosition;
*/

private [];

[_this select 0,[["mapWorldPos",getPosASL vehicle HSA_cTab_player]],true,true] call HSA_cTab_fnc_setSettings;

true