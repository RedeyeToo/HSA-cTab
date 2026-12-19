#include "script_component.hpp"
/*
 	Name: HSA_cTab_fnc_drawBftMarkers
 	
 	Author(s):
		Gundy, Riouken, GrueArbre

 	Description:
		Draw BFT markers
		
		List format:
			Index 0: Unit object
			Index 1: Path to icon A
			Index 2: Path to icon B (either group size or wingmen)
			Index 3: Text to display
			Index 4: String of group index

	
	Parameters:
		0: OBJECT  - Map control to draw BFT icons on
		1: INTEGER - Mode, 0 = draw normal, 1 = draw for TAD, 2 = draw for MicroDAGR
		2: ARRAY   - (Optional) Pre-computed visible bounds [minX,maxX,minY,maxY] from HSA_cTab_fnc_ctrlMapVisibleBounds 	
 	Returns:
		BOOLEAN - TRUE if the caller should draw the player icon, FALSE otherwise
 	
 	Example:
		[_ctrlScreen,0] call HSA_cTab_fnc_drawBftMarkers;
*/

private ["_ctrlScreen","_mode","_veh","_iconB","_text","_groupID","_pos","_dir","_vehicles","_vehIndex","_mountedLabels","_mountedIndex","_drawText","_playerVehicle","_playerGroup","_teamColor"];

["HSA_ctab_drawMap", [_this select 0, _this select 1, HSA_cTabIconSize, HSA_cTabTxtSize]] call CBA_fnc_localEvent;

if (GVAR(bft_mode) == 0) exitWith { true };

if (isNil "HSA_cTabBFTvehicles" || {isNil "HSA_cTabBFTgroups"} || {isNil "HSA_cTabBFTmembers"}) exitWith { true };

_ctrlScreen = _this select 0;
_mode = _this select 1;
_vehicles = [];
_playerVehicle = vehicle HSA_cTab_player;
private _playerVehicle_marker = [objNull, _playerVehicle] select GVAR(useArmaMarker);
_playerGroup = group HSA_cTab_player;
_mountedLabels = [];
_drawText = HSA_cTabBFTtxt;

// Use pre-computed visible world bounds if provided, otherwise compute now
(if (count _this > 2) then {_this select 2} else {[_ctrlScreen, 100] call HSA_cTab_fnc_ctrlMapVisibleBounds}) params ["_visMinX","_visMaxX","_visMinY","_visMaxY"];

private _mustDrawPlayer = true;

// Anything but MicroDAGR, unless overridden by setting
if (GVAR(microDagrGroupBFT) || {_mode != 2}) then {
	// ------------------ VEHICLES ------------------
	{
		_veh = _x select 0;
		_iconB = _x select 2;
		_text = if (_drawText) then {_x select 3} else {""};
		_groupID = _x select 4;
		_pos = if ( GVAR(bft_mode) == 1) then { getPosASL _veh } else { _x select 5 };
		_dir = if ( GVAR(bft_mode) == 1) then { direction _veh } else { _x select 6 };
		
		if ((_pos select 0) >= _visMinX && (_pos select 0) <= _visMaxX && (_pos select 1) >= _visMinY && (_pos select 1) <= _visMaxY) then {
		call {
			if (_mode == 1 && {_iconB != "" && {_veh != _playerVehicle}}) exitWith {
				// Drawing on TAD && vehicle is an air contact
				call {
					if (_groupID != "") exitWith {
						// air contact is in our group
						_ctrlScreen drawIcon [_iconB,HSA_cTabTADgroupColour,_pos,HSA_cTabAirContactSize,HSA_cTabAirContactSize,_dir,"",0,HSA_cTabTxtSize,"TahomaB","right"];
						_ctrlScreen drawIcon ["\A3\ui_f\data\map\Markers\System\dummy_ca.paa",HSA_cTabTADgroupColour,_pos,0,0,0,_groupID,0,HSA_cTabAirContactGroupTxtSize * 0.8,"TahomaB","center"];
					};
					// air contact is _not_ in our group
					_ctrlScreen drawIcon [_iconB,HSA_cTabTADfontColour,_pos,HSA_cTabAirContactSize,HSA_cTabAirContactSize,_dir,"",0,HSA_cTabTxtSize,"TahomaB","right"];
					if (_drawText) then {
						_ctrlScreen drawIcon ["\A3\ui_f\data\map\Markers\System\dummy_ca.paa",HSA_cTabTADfontColour,_pos,HSA_cTabAirContactDummySize,HSA_cTabAirContactDummySize,0,_text,0,HSA_cTabTxtSize,"TahomaB","right"];
					};
				};
			};
			// Draw on anything but TAD
			call {
				if (_veh != _playerVehicle_marker) exitWith {
					// player is not sitting in this vehicle
					if (_x select 1 != "") then {
						_ctrlScreen drawIcon [_x select 1,HSA_cTabColorBlue,_pos,HSA_cTabIconSize,HSA_cTabIconSize,0,_text,0,HSA_cTabTxtSize,"TahomaB","right"];
					};
					if ( _veh == _playerVehicle ) then { _mustDrawPlayer = false; };
				};
				if (group _veh != _playerGroup) then {
					// player is not in the same group as this vehicle
					_ctrlScreen drawIcon ["\A3\ui_f\data\map\Markers\System\dummy_ca.paa",HSA_cTabColorBlue,_pos,HSA_cTabIconSize,HSA_cTabIconSize,0,_text,0,HSA_cTabTxtSize,"TahomaB","right"];
				};
			};
		};
		};
		_vehicles pushBack _veh;
	} forEach HSA_cTabBFTvehicles;

	// ------------------ GROUPS ------------------
	{
		_veh = vehicle (_x select 0);
		
		call {
			// See if the group leader's vehicle is in the list of drawn vehicles
			_vehIndex = _vehicles find _veh;
			
			// Only do this if the vehicle has not been drawn yet, or the player is sitting in the same vehicle as the group leader
			if (_vehIndex != -1 || {_veh == _playerVehicle_marker}) exitWith {
				if (_drawText) then {
					// we want to draw text and the group leader is in a vehicle that has already been drawn
					_text = _x select 3;
					// _vehIndex == -1 means that the player sits in the vehicle
					if (_vehIndex == -1 || {(groupID group _veh) != _text}) then {
						// group name is not the same as that of the vehicle the leader is sitting in
						_mountedIndex = _mountedLabels find _veh;
						if (_mountedIndex != -1) then {
							_mountedLabels set [_mountedIndex + 1,(_mountedLabels select (_mountedIndex + 1)) + "/" + (_text)];
						} else {
							_mountedLabels pushBack _veh;
							_mountedLabels pushBack _text;
						};
					};
				};
			};
			_text = if (_drawText) then {_x select 3} else {""};
			_pos = if ( GVAR(bft_mode) == 1) then { getPosASL _veh } else { _x select 5 };
			if !((_pos select 0) >= _visMinX && (_pos select 0) <= _visMaxX && (_pos select 1) >= _visMinY && (_pos select 1) <= _visMaxY) exitWith {};
			if (_x select 1 != "") then {
				_ctrlScreen drawIcon [_x select 1,HSA_cTabColorBlue,_pos,HSA_cTabIconSize,HSA_cTabIconSize,0,_text,0,HSA_cTabTxtSize,"TahomaB","right"];
			};
			if (_x select 2 != "") then {
				_ctrlScreen drawIcon [_x select 2,HSA_cTabColorBlue,_pos,HSA_cTabGroupOverlayIconSize,HSA_cTabGroupOverlayIconSize,0,"",0,HSA_cTabTxtSize,"TahomaB","right"];
			};
			if ( _veh == _playerVehicle ) then { _mustDrawPlayer = false; };
		};
	} forEach HSA_cTabBFTgroups;
};

// ------------------ MEMBERS ------------------
{
	_veh = vehicle (_x select 0);
	
	call {
		// make sure the unit object is valid and in the same team
		if (isNull (_x select 0) || {group HSA_cTab_player != group (_x select 0)}) exitWith {};
		
		// get the fire-team color
		private _teamIndex = ["MAIN","RED","GREEN","BLUE","YELLOW",""] find (assignedTeam (_x select 0));
		_teamColor = HSA_cTabColorTeam select (if (_teamIndex >= 0) then {_teamIndex} else {0});
		private _slTeam = ["Red","Blue","Green","Gold","Purple"] find ((_x select 0) getVariable ["HSA_hud_team", ""]);
		if (_slTeam >= 0) then {_teamColor = [[0.95,0.25,0.25,1],[0.30,0.55,1.00,1],[0.30,0.85,0.35,1],[1.00,0.85,0.10,1],[0.75,0.40,1.00,1]] select _slTeam};
		
		if (_mode != 2 && {_veh == _playerVehicle || {_veh in _vehicles}}) exitWith {
			if (_drawText) then {
				// we want to draw text on anything but MicroDAGR and the unit sits in a vehicle that has already been drawn
				_mountedIndex = _mountedLabels find _veh;
				if (_mountedIndex != -1) then {
					_mountedLabels set [_mountedIndex + 1,(_mountedLabels select (_mountedIndex + 1)) + "/" + (_x select 4)];
				} else {
					_mountedLabels pushBack _veh;
					_mountedLabels pushBack (_x select 4);
				};
			};
		};
		_pos = getPosASL _veh;
		_dir = direction _veh;
		if !((_pos select 0) >= _visMinX && (_pos select 0) <= _visMaxX && (_pos select 1) >= _visMinY && (_pos select 1) <= _visMaxY) exitWith {};
		if (_veh != (_x select 0)) exitWith {
			// the unit _does_ sit in a vehicle
			_mountedIndex = _mountedLabels find _veh;
			if (_mountedIndex != -1 && _drawText) then {
				_mountedLabels set [_mountedIndex + 1,(_mountedLabels select (_mountedIndex + 1)) + "/" + (_x select 4)];
			} else {
				_mountedLabels pushBack _veh;
				if  (_drawText) then {
					_mountedLabels pushBack (_x select 4);
				};
				if (_veh != _playerVehicle) then {
					_ctrlScreen drawIcon ["\A3\ui_f\data\map\VehicleIcons\iconmanvirtual_ca.paa",HSA_cTabColorBlue,_pos,HSA_cTabIconSize,HSA_cTabIconSize,_dir,"",0,HSA_cTabTxtSize,"TahomaB","right"];
				};
			};
		};
		if (_x select 1 != "") then {
			_ctrlScreen drawIcon [_x select 1,_teamColor,_pos,HSA_cTabIconManSize,HSA_cTabIconManSize,_dir,"",0,HSA_cTabTxtSize,"TahomaB","right"];
		};
		if (_drawText) then {
			_ctrlScreen drawIcon ["\A3\ui_f\data\map\Markers\System\dummy_ca.paa",_teamColor,_pos,HSA_cTabIconManSize,HSA_cTabIconManSize,0,_x select 4,0,HSA_cTabTxtSize,"TahomaB","right"];
		};
	};
} forEach HSA_cTabBFTmembers;

// ------------------ ADD LABEL TO VEHICLES WITH MOUNTED GROUPS / MEMBERS ------------------
if (_drawText && !(_mountedLabels isEqualTo [])) then {
	for "_i" from 0 to (count _mountedLabels - 2) step 2 do {
		_veh = _mountedLabels select _i;
		if (_veh != _playerVehicle_marker) then {
			_pos = getPosASL _veh; 
			if ( GVAR(bft_mode) != 1 ) then { 
				private _index = HSA_cTabBFTvehicles findIf { _x select 0 == _veh };
				if ( _index != -1 ) then {
					_pos = (HSA_cTabBFTvehicles select _index) select 5;
				};
			};
			if ((_pos select 0) >= _visMinX && (_pos select 0) <= _visMaxX && (_pos select 1) >= _visMinY && (_pos select 1) <= _visMaxY) then {
				_ctrlScreen drawIcon ["\A3\ui_f\data\map\Markers\System\dummy_ca.paa",HSA_cTabColorBlue,_pos,HSA_cTabIconSize,HSA_cTabIconSize,0,_mountedLabels select (_i + 1),0,HSA_cTabTxtSize,"TahomaB","left"];
			};
		};
	};
};

_mustDrawPlayer