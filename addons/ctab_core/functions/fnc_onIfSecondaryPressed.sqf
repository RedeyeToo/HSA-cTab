#include "script_component.hpp"
/*
	Function handling IF_Secondary keydown event
	Based on player equipment and the vehicle type he might be in, open or close a HSA_cTab device as Secondary interface.
	No Parameters
	Returns TRUE when action was taken (interface opened or closed)
	Returns FALSE when no action was taken (i.e. player has no HSA_cTab device / is not in HSA_cTab enabled vehicle)

	(previously in player_init.sqf)
*/

if (HSA_cTabIfOpenStart) exitWith {false};
_previousInterface = "";
if (HSA_cTabUavViewActive) exitWith {
	objNull remoteControl (gunner HSA_cTabActUav);
	vehicle HSA_cTab_player switchCamera 'internal';
	HSA_cTabUavViewActive = false;
	call HSA_cTab_fnc_onIfTertiaryPressed;
	true
};
if (!isNil "HSA_cTabIfOpen" && {HSA_cTabIfOpen select 0 == 1}) exitWith {
	// close Secondary
	call HSA_cTab_fnc_close;
	true
};
if !(isNil "HSA_cTabIfOpen") then {
	_previousInterface = HSA_cTabIfOpen select 1;
	// close Main / Tertiary
	call HSA_cTab_fnc_close;
};

_player = HSA_cTab_player;
_vehicle = vehicle _player;
_interfaceName = call {
	if ([_player,_vehicle,"TAD"] call HSA_cTab_fnc_unitInEnabledVehicleSeat) exitWith {
		HSA_cTabPlayerVehicleIcon = getText (configFile/"CfgVehicles"/typeOf _vehicle/"Icon");
		"HSA_cTab_TAD_dlg"
	};
	if ([_player,_vehicle,"FBCB2"] call HSA_cTab_fnc_unitInEnabledVehicleSeat) exitWith {"HSA_cTab_FBCB2_dlg"};
	if ([_player,GVAR(androidDevices)] call HSA_cTab_fnc_checkGear) exitWith {"HSA_cTab_Android_dlg"};
	if ([_player,GVAR(dagrDevices)] call HSA_cTab_fnc_checkGear) exitWith {
		HSA_cTabMicroDAGRmode = if ([_player,GVAR(tabDevices)] call HSA_cTab_fnc_checkGear) then {0} else {2};
		"HSA_cTab_microDAGR_dlg"
	};
	if ([_player,GVAR(tabDevices)] call HSA_cTab_fnc_checkGear) exitWith {"HSA_cTab_Tablet_dlg"};
	// default
	""
};

if (_interfaceName != "" && _interfaceName != _previousInterface) exitWith {
	// queue the start up of the interface as we might still have one closing down
	[{
		if (isNil "HSA_cTabIfOpen") then {
			[_this select 1] call CBA_fnc_removePerFrameHandler;
			(_this select 0) call HSA_cTab_fnc_open;
		};
	},0,[1,_interfaceName,_player,_vehicle]] call CBA_fnc_addPerFrameHandler;
	true
};

false