/*
	Name: HSA_cTab_fnc_close
	
	Author(s):
		Gundy
	
	Description:
		Initiates the closing of currently open interface
	
	Parameters:
		No Parameters
	
	Returns:
		BOOLEAN - TRUE
	
	Example:
		[] call HSA_cTab_fnc_close;
*/

private ["_displayName","_display"];

if !(isNil "HSA_cTabIfOpen") then {
	// [_ifType,_displayName,_player,_playerKilledEhId,_vehicle,_vehicleGetOutEhId]
	_displayName = HSA_cTabIfOpen select 1;
	_display = uiNamespace getVariable _displayName;
	
	_display closeDisplay 0;
	if !([_displayName] call HSA_cTab_fnc_isDialog) then {
		[] call HSA_cTab_fnc_onIfclose;
	};
};

true