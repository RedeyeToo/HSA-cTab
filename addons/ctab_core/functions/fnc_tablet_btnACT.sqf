/*
	Function to execute the correct action when btnACT is pressed on Tablet
	No Parameters
	Returns TRUE
*/
_mode = ["HSA_cTab_Tablet_dlg","mode"] call HSA_cTab_fnc_getSettings;
call {
	if (_mode == "UAV") exitWith {[] call HSA_cTab_fnc_remoteControlUav;};
	if (_mode == "HCAM") exitWith {["HSA_cTab_Tablet_dlg",[["mode","HCAM_FULL"]]] call HSA_cTab_fnc_setSettings;};
	if (_mode == "HCAM_FULL") exitWith {["HSA_cTab_Tablet_dlg",[["mode","HCAM"]]] call HSA_cTab_fnc_setSettings;};
};
true