/*
	Name: HSA_cTab_fnc_deleteHelmetCam
	
	Author(s):
		Gundy

	Description:
		Delete helmet camera
	
	Parameters:
		NONE
	
	Returns:
		BOOLEAN - TRUE
	
	Example:
		call HSA_cTab_fnc_deleteHelmetCam;

*/

private ["_cam"];

if (!isNil "HSA_cTabHcams") then {
	_cam = HSA_cTabHcams select 0;
	{_cam cameraEffect ["TERMINATE","BACK",_x]} forEach ["rendertarget12","rendertarget13"];
	camDestroy _cam;
	deleteVehicle (HSA_cTabHcams select 1);
	HSA_cTabHcams = nil;
};

true