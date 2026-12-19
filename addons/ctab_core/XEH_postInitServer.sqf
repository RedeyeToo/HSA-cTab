#include "script_component.hpp"
// cTab - Commander's Tablet with FBCB2 Blue Force Tracking
// Battlefield tablet to access real time intel and blue force tracker.
// By - Riouken
// http://forums.bistudio.com/member.php?64032-Riouken
// You may re-use any of this work as long as you provide credit back to me.

// define vehicles that have FBCB2 monitor and broadcast it
if (isArray (ConfigFile >> "HSA_cTab_settings" >> "HSA_cTab_vehicleClass_has_FBCB2")) then {
	HSA_cTab_vehicleClass_has_FBCB2_server = getArray (ConfigFile >> "HSA_cTab_settings" >> "HSA_cTab_vehicleClass_has_FBCB2");
} else {
	HSA_cTab_vehicleClass_has_FBCB2_server = ["MRAP_01_base_F","MRAP_02_base_F","MRAP_03_base_F","Wheeled_APC_F","Tank","Truck_01_base_F","Truck_03_base_F"];
};
publicVariable "HSA_cTab_vehicleClass_has_FBCB2_server";

// define vehicles that have TAD  and broadcast it
if (isArray (ConfigFile >> "HSA_cTab_settings" >> "HSA_cTab_vehicleClass_has_TAD")) then {
	HSA_cTab_vehicleClass_has_TAD_server = getArray (ConfigFile >> "HSA_cTab_settings" >> "HSA_cTab_vehicleClass_has_TAD");
} else {
	HSA_cTab_vehicleClass_has_TAD_server = ["Helicopter","Plane"];
};
publicVariable "HSA_cTab_vehicleClass_has_TAD_server";

// define items that have a helmet camera and broadcast it
if (isArray (ConfigFile >> "HSA_cTab_settings" >> "HSA_cTab_helmetClass_has_HCam")) then {
	HSA_cTab_helmetClass_has_HCam_server = getArray (ConfigFile >> "HSA_cTab_settings" >> "HSA_cTab_helmetClass_has_HCam");
} else {
	HSA_cTab_helmetClass_has_HCam_server = ["BWA3_OpsCore_Fleck_Camera","BWA3_OpsCore_Schwarz_Camera","BWA3_OpsCore_Tropen_Camera"];
};
publicVariable "HSA_cTab_helmetClass_has_HCam_server";

HSA_cTab_userMarkerLists = [];
HSA_cTab_userMarkerTransactionId = -1;

["CBA_settingsInitialized", {
	
	[] spawn {
		waituntil {time > 0};
		sleep .1;
		
		while {true} do {
			["HSA_cTab_updatePulse"] call CBA_fnc_globalEvent;
			sleep GVAR(sync_time);
		};
	};

}] call CBA_fnc_addEventHandler;