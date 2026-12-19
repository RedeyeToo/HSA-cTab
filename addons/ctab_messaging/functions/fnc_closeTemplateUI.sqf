#include "script_component.hpp"
#include "../defines.hpp"

params ["_button", ["_messageSent", false]];

private _display = ctrlParent _button;

private _targetControl =  _display displayCtrl IDC_TEMPLATEBLOCK;
if !( isNull _targetControl ) then {
	ctrlDelete _targetControl;
};

private _displayName = HSA_cTabIfOpen select 1;
if ( _displayName == "HSA_cTab_Tablet_dlg" ) then {
	['HSA_cTab_Tablet_dlg',[['mode','MESSAGE']]] call HSA_cTab_fnc_setSettings;
} else{
	if ( _messageSent ) then {
		['HSA_cTab_Android_dlg',[['mode','BFT']]] call HSA_cTab_fnc_setSettings;
	} else {
		['HSA_cTab_Android_dlg',[['mode','COMPOSE']]] call HSA_cTab_fnc_setSettings;
	};
};
