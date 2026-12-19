/*
	This is drawn every frame on the TAD dialog. fnc
*/
// is disableSerialization really required? If so, not sure this is the right place to call it
disableSerialization;

_cntrlScreen = _this select 0;
_display = ctrlParent _cntrlScreen;

HSA_cTabMapWorldPos = [_cntrlScreen] call HSA_cTab_fnc_ctrlMapCenter;
HSA_cTabMapScale = ctrlMapScale _cntrlScreen;

if (isNil "HSA_cTab_player" || {isNull HSA_cTab_player}) exitWith {};

private _visBounds = [_cntrlScreen] call HSA_cTab_fnc_ctrlMapVisibleBounds;
[_cntrlScreen,true,_visBounds] call HSA_cTab_fnc_drawUserMarkers;
[_cntrlScreen,1,_visBounds] call HSA_cTab_fnc_drawBftMarkers;

// draw vehicle icon at own location
_veh = vehicle HSA_cTab_player;
_playerPos = getPosASL _veh;
_heading = direction _veh;
_cntrlScreen drawIcon [HSA_cTabPlayerVehicleIcon,HSA_cTabTADfontColour,_playerPos,HSA_cTabTADownIconScaledSize,HSA_cTabTADownIconScaledSize,_heading,"", 1,HSA_cTabTxtSize,"TahomaB","right"];

// update hook information
call {
	if (HSA_cTabDrawMapTools) exitWith {
		[_display,_cntrlScreen,_playerPos,HSA_cTabMapCursorPos,0,true] call HSA_cTab_fnc_drawHook;
	};
	[_display,_cntrlScreen,_playerPos,HSA_cTabMapCursorPos,1,true] call HSA_cTab_fnc_drawHook;
};
true