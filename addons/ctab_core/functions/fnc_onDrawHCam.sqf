/*
	This is drawn every frame on the tablet helmet cam screen. fnc
*/
if (isNil 'HSA_cTabHcams') exitWith {};
_camHost = HSA_cTabHcams select 2;

_cntrlScreen = _this select 0;
_display = ctrlParent _cntrlScreen;
_pos = getPosASL _camHost;

if (isNil "HSA_cTab_player" || {isNull HSA_cTab_player}) exitWith {};

private _visBounds = [_cntrlScreen] call HSA_cTab_fnc_ctrlMapVisibleBounds;
[_cntrlScreen,false,_visBounds] call HSA_cTab_fnc_drawUserMarkers;
[_cntrlScreen,0,_visBounds] call HSA_cTab_fnc_drawBftMarkers;

// draw icon at own location
_veh = vehicle HSA_cTab_player;
_cntrlScreen drawIcon ["\A3\ui_f\data\map\VehicleIcons\iconmanvirtual_ca.paa",HSA_cTabMicroDAGRfontColour,getPosASL _veh,HSA_cTabTADownIconBaseSize,HSA_cTabTADownIconBaseSize,direction _veh,"", 1,HSA_cTabTxtSize,"TahomaB","right"];

// draw icon at helmet cam location
_cntrlScreen drawIcon ["\A3\ui_f\data\map\VehicleIcons\iconmanvirtual_ca.paa",HSA_cTabTADhighlightColour,_pos,HSA_cTabTADownIconBaseSize,HSA_cTabTADownIconBaseSize,direction _camHost,"",0,HSA_cTabTxtSize,"TahomaB","right"];

_cntrlScreen ctrlMapAnimAdd [0,HSA_cTabMapScaleHCam,_pos];
ctrlMapAnimCommit _cntrlScreen;
true