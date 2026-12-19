/*
	Name: HSA_cTab_fnc_remoteControlUav
	
	Author(s):
		Gundy

	Description:
		Take control of the currently selected UAV's gunner turret
	
	Parameters:
		NONE
 	
	Returns:
		BOOLEAN - TRUE
	
	Example:
		[] call HSA_cTab_fnc_remoteControlUav;
*/

private ["_uavGunner"];

// see if there is a selected UAV and if it is alive before continuing
if (isNil 'HSA_cTabActUav' || {!alive HSA_cTabActUav}) exitWith {false};

// make sure there is noone currently controlling the gunner seat
// unfortunately this fails as soon as there is a driver connected as only one unit is returned using UAVControl and it will alwasys be the driver if present.
// see http://feedback.arma3.com/view.php?id=23693
if (UAVControl HSA_cTabActUav select 1 != "GUNNER") then {
	// see if there is actually a gunner AI that we can remote control
	_uavGunner = gunner HSA_cTabActUav;
	if (!isNull _uavGunner) then {
		[] call HSA_cTab_fnc_close;
		player remoteControl _uavGunner;
		HSA_cTabActUav switchCamera "Gunner";
		HSA_cTabUavViewActive = true;
		// spawn a loop in-case control of the UAV is released elsewhere
		HSA_cTabActUav spawn {
			waitUntil {(cameraOn != _this) || (!HSA_cTabUavViewActive)};
			HSA_cTabUavViewActive = false;
		};
	} else {
		// show notification
		["UAV","No gunner optics available",5] call HSA_cTab_fnc_addNotification;
	};
} else {
	// show notification
	["UAV","Another user has control",5] call HSA_cTab_fnc_addNotification;
};

true