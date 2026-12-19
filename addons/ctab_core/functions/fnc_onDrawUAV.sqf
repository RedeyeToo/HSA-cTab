/*
	This is drawn every frame on the tablet uav screen. fnc
*/
if (isNil 'HSA_cTabActUav') exitWith {};
if (HSA_cTabActUav == player) exitWith {};

_cntrlScreen = _this select 0;
_display = ctrlParent _cntrlScreen;
_pos = getPosASL HSA_cTabActUav;

if (isNil "HSA_cTab_player" || {isNull HSA_cTab_player}) exitWith {};

private _visBounds = [_cntrlScreen] call HSA_cTab_fnc_ctrlMapVisibleBounds;
[_cntrlScreen,false,_visBounds] call HSA_cTab_fnc_drawUserMarkers;
[_cntrlScreen,0,_visBounds] call HSA_cTab_fnc_drawBftMarkers;

// draw icon at own location
_veh = vehicle HSA_cTab_player;
_cntrlScreen drawIcon ["\A3\ui_f\data\map\VehicleIcons\iconmanvirtual_ca.paa",HSA_cTabMicroDAGRfontColour,getPosASL _veh,HSA_cTabTADownIconBaseSize,HSA_cTabTADownIconBaseSize,direction _veh,"", 1,HSA_cTabTxtSize,"TahomaB","right"];

// draw icon at UAV location
_cntrlScreen drawIcon ["\A3\ui_f\data\map\VehicleIcons\iconmanvirtual_ca.paa",HSA_cTabTADhighlightColour,_pos,HSA_cTabTADownIconBaseSize,HSA_cTabTADownIconBaseSize,direction HSA_cTabActUav,"",0,HSA_cTabTxtSize,"TahomaB","right"];

_cntrlScreen ctrlMapAnimAdd [0,HSA_cTabMapScaleUAV,_pos];
ctrlMapAnimCommit _cntrlScreen;
true