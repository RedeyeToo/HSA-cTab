#include "script_component.hpp"
params ["_interfaceType", "_interfaceName", "_player", "_vehicle"];

if (HSA_cTabIfOpenStart) exitWith {false};

if (HSA_cTabUavViewActive) then {
	objNull remoteControl (gunner HSA_cTabActUav);
	vehicle HSA_cTab_player switchCamera 'internal';
	HSA_cTabUavViewActive = false;
};

private _previousInterface = "";

if !(isNil "HSA_cTabIfOpen") then {
	_previousInterface = HSA_cTabIfOpen select 1;
	call HSA_cTab_fnc_close;
};

if (_interfaceName == "HSA_cTab_TAD_dsp" || _interfaceName == "HSA_cTab_TAD_dlg") then {
	HSA_cTabPlayerVehicleIcon = getText (configFile/"CfgVehicles"/typeOf _vehicle/"Icon");
} else {
	if (_interfaceName == "HSA_cTab_microDAGR_dsp" || _interfaceName == "HSA_cTab_microDAGR_dlg") then {
		HSA_cTabMicroDAGRmode = if ([_player,GVAR(tabDevices)] call HSA_cTab_fnc_checkGear) then {0} else {2};
	};
};

if (_interfaceName != "" && _interfaceName != _previousInterface) exitWith {
	// queue the start up of the interface as we might still have one closing down
	[{
		if (isNil "HSA_cTabIfOpen") then {
			[_this select 1] call CBA_fnc_removePerFrameHandler;
			(_this select 0) call HSA_cTab_fnc_open;
		};
	},0,[_interfaceType,_interfaceName,_player,_vehicle]] call CBA_fnc_addPerFrameHandler;
	true
};

false