/*
	Name: HSA_cTab_fnc_deleteUAVcam
	
	Author(s):
		Gundy

	Description:
		Delete UAV camera
	
	Parameters:
		Optional:
		0: OBJECT - Camera to delete
 	
	Returns:
		BOOLEAN - TRUE
	
	Example:
		// delete all UAV cameras
		[] call HSA_cTab_fnc_deleteUAVcam;
		
		// delete a specific UAV camera
		[_cam] call HSA_cTab_fnc_deleteUAVcam;
*/

private ["_cam","_camToDelete","_i"];

_camToDelete = if (count _this == 1) then {_this select 0} else {objNull};

// remove cameras
for "_i" from (count HSA_cTabUAVcams -1) to 0 step -1 do {
	_cam = HSA_cTabUAVcams select _i select 2;
	if (isNull _camToDelete || {_cam == _camToDelete}) then {
		HSA_cTabUAVcams deleteAt _i;
		{_cam cameraEffect ["TERMINATE","BACK",_x]} forEach ["rendertarget8","rendertarget9"];
		camDestroy _cam;
	};
};

// remove camera direction update event handler if no more cams are present
if (count HSA_cTabUAVcams == 0) then {
	if (!isNil "HSA_cTabUavEventHandle") then {
		removeMissionEventHandler ["Draw3D",HSA_cTabUavEventHandle];
		HSA_cTabUavEventHandle = nil;
	};
};

true