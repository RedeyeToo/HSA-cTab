/*
	This is drawn every frame on the microDAGR dialog. fnc
*/

_cntrlScreen = _this select 0;
_display = ctrlParent _cntrlScreen;


HSA_cTabMapWorldPos = [_cntrlScreen] call HSA_cTab_fnc_ctrlMapCenter;
HSA_cTabMapScale = ctrlMapScale _cntrlScreen;

if (isNil "HSA_cTab_player" || {isNull HSA_cTab_player}) exitWith {};

// current position
_veh = vehicle HSA_cTab_player;
_playerPos = getPosASL _veh;
_heading = direction _veh;

private _visBounds = [_cntrlScreen] call HSA_cTab_fnc_ctrlMapVisibleBounds;
[_cntrlScreen,false,_visBounds] call HSA_cTab_fnc_drawUserMarkers;
[_cntrlScreen,HSA_cTabMicroDAGRmode,_visBounds] call HSA_cTab_fnc_drawBftMarkers;

// draw directional arrow at own location
_cntrlScreen drawIcon ["\A3\ui_f\data\map\VehicleIcons\iconmanvirtual_ca.paa",HSA_cTabMicroDAGRfontColour,_playerPos,HSA_cTabTADownIconBaseSize,HSA_cTabTADownIconBaseSize,_heading,"", 1,HSA_cTabTxtSize,"TahomaB","right"];

// update hook information
if (HSA_cTabDrawMapTools) then {
	[_display,_cntrlScreen,_playerPos,HSA_cTabMapCursorPos,0,false] call HSA_cTab_fnc_drawHook;
};

true