/*
	Name: HSA_cTab_fnc_toggleIfPosition
	
	Author(s):
		Gundy
	
	Description:
		Toggle position of interface (display only) from left to right or reset dialog to default position
		
	
	Parameters:
		NONE
	
	Returns:
		BOOLEAN - TRUE
	
	Example:
		[] call HSA_cTab_fnc_toggleIfPosition;
*/

private ["_displayName"];

// bail if there is no interface open
if (isNil "HSA_cTabIfOpen") exitWith {false};

_displayName = HSA_cTabIfOpen select 1;

if ([_displayName] call HSA_cTab_fnc_isDialog) then {
	// reset position to default
	[_displayName,[["dlgIfPosition",[]]],true,true] call HSA_cTab_fnc_setSettings;
} else {
	_dspIfPosition = [_displayName,"dspIfPosition"] call HSA_cTab_fnc_getSettings;
	// toggle position
	[_displayName,[["dspIfPosition",!_dspIfPosition]]] call HSA_cTab_fnc_setSettings;
};

true