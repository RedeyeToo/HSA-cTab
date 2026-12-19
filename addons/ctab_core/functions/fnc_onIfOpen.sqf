#include "script_component.hpp"
/*
	Name: HSA_cTab_fnc_onIfOpen
	
	Author(s):
		Gundy
	
	Description:
		Handles dialog / display setup, called by "onLoad" event
	
	Parameters:
		0: Display
	
	Returns:
		BOOLEAN - TRUE
	
	Example:
		// open TAD display as main interface type
		[_dispaly] call HSA_cTab_fnc_onIfOpen;
*/

params ["_display"];

uiNamespace setVariable [HSA_cTabIfOpen select 1,_display];

[] call HSA_cTab_fnc_updateInterface;

HSA_cTabIfOpenStart = false;

// ctab_interface_open : _display, _displayName, _player, _vehicle
[QGVARMAIN(interface_open), [_display,HSA_cTabIfOpen select 1,HSA_cTabIfOpen select 2,HSA_cTabIfOpen select 4]] call CBA_fnc_localEvent;

true