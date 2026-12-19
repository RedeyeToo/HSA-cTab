/*
	This is drawn every frame on the TAD display. fnc

	(previously in player_init.sqf)
*/

// is disableSerialization really required? If so, not sure this is the right place to call it
disableSerialization;

_cntrlScreen = _this select 0;
_display = ctrlParent _cntrlScreen;

if (isNil "HSA_cTab_player" || {isNull HSA_cTab_player}) exitWith {};

// current position
_veh = vehicle HSA_cTab_player;
_playerPos = getPosASL _veh;
_heading = direction _veh;
// change scale of map and centre to player position
_cntrlScreen ctrlMapAnimAdd [0, HSA_cTabMapScale, _playerPos];
ctrlMapAnimCommit _cntrlScreen;

private _visBounds = [_cntrlScreen] call HSA_cTab_fnc_ctrlMapVisibleBounds;
[_cntrlScreen,false,_visBounds] call HSA_cTab_fnc_drawUserMarkers;
[_cntrlScreen,1,_visBounds] call HSA_cTab_fnc_drawBftMarkers;

// draw vehicle icon at own location
_cntrlScreen drawIcon [HSA_cTabPlayerVehicleIcon,HSA_cTabTADfontColour,_playerPos,HSA_cTabTADownIconBaseSize,HSA_cTabTADownIconBaseSize,_heading,"", 1,HSA_cTabTxtSize,"TahomaB","right"];

// draw TAD overlay (two circles, one at full scale, the other at half scale + current heading)
_cntrlScreen drawIcon ["\z\HSA\addons\ctab\img\TAD_overlay_ca.paa",HSA_cTabTADfontColour,_playerPos,250,250,_heading,"",1,HSA_cTabTxtSize,"TahomaB","right"];

true