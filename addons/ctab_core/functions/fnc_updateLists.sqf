#include "script_component.hpp"
/*
	Name: HSA_cTab_fnc_updateLists
	
	Author(s):
		Gundy, Riouken

	Description:
		Update lists of HSA_cTab units and vehicles
		Lists updated:
			HSA_cTabBFTmembers
			HSA_cTabBFTgroups
			HSA_cTabBFTvehicles
			HSA_cTabUAVlist
			HSA_cTabHcamlist
		
		List format (all except HSA_cTabHcamlist):
			Index 0: Unit object
			Index 1: Path to icon A
			Index 2: Path to icon B (either group size or wingmen)
			Index 3: Text to display
			Index 4: String of group index
	
	Parameters:
		NONE
	
	Returns:
		BOOLEAN - Always TRUE
	
	Example:
		call HSA_cTab_fnc_updateLists;
*/

private _cTabBFTmembers = []; // members of player's group
private _cTabBFTgroups = []; // other groups
private _cTabBFTvehicles = []; // all vehicles
private _cTabUAVlist =  []; // all remote controllable UAVs
private _cTabHcamlist = [];  // units with a helmet cam

private _validSides = call HSA_cTab_fnc_getPlayerSides;

private _playerVehicle = vehicle HSA_cTab_player;
private _playerGroup = group HSA_cTab_player;

TRACE_3("pulse", GVAR(bft_mode), GVAR(uav_mode), GVAR(helmetcam_mode));

if (GVAR(bft_mode) > 0) then {
	/*
	HSA_cTabBFTmembers --- GROUP MEMBERS
	*/
	{
		if ((_x != HSA_cTab_player) && {[_x,GVAR(personnelDevices)] call HSA_cTab_fnc_checkGear}) then {
			_cTabBFTmembers pushBack [_x,_x call HSA_cTab_fnc_getInfMarkerIcon,"",name _x,str(groupId _x), getPosASL _x, direction _x];
		};
	} forEach units HSA_cTab_player;

	/*
	HSA_cTabBFTgroups --- GROUPS
	Groups on our side that player is not a member of. Use the leader for positioning if he has a Tablet or Android.
	Else, search through the group and use the first member we find equipped with a Tablet or Android for positioning.
	*/
	{
		{
			private _leader = objNull;
			call {
				if ([leader _x,GVAR(leaderDevices)] call HSA_cTab_fnc_checkGear) exitWith {_leader = leader _x;};
				{
					if ([_x,GVAR(leaderDevices)] call HSA_cTab_fnc_checkGear) exitWith {_leader = _x;};
				} forEach units _x;
			};
			if !(IsNull _leader) then {
				_groupSize = count units _x;
				_sizeIcon = call {
					if (_groupSize <= 3) exitWith {"\A3\ui_f\data\map\markers\nato\group_0.paa"};
					if (_groupSize <= 9) exitWith {"\A3\ui_f\data\map\markers\nato\group_1.paa"};
					"\A3\ui_f\data\map\markers\nato\group_2.paa"
				};
				_cTabBFTgroups pushBack [_leader,"\A3\ui_f\data\map\markers\nato\b_inf.paa",_sizeIcon,groupID _x, "", getPosASL _leader];
			};
		} forEach groups _x;
	} forEach _validSides;

	/*
	HSA_cTabBFTvehicles --- VEHICLES
	Vehciles on our side, that are not empty and that player is not sitting in.
	*/
	{
		if ((side _x in _validSides) && {count (crew _x) > 0}) then {
			_groupID = "";
			_name = "";
			_customName = _x getVariable ["HSA_cTab_groupId",""];
			call {
				if !(_customName isEqualTo "") exitWith {
					_name = _customName;
				};
				if (group _x == _playerGroup) then {
					_groupID = str(groupId _x)
				};
				_name = groupID group _x;
			};
			_iconA = "";
			_iconB = "";
			call {
				if (_x isKindOf "MRAP_01_base_F") exitWith {_iconA = "\z\HSA\addons\ctab\img\b_mech_inf_wheeled.paa";};
				if (_x isKindOf "MRAP_02_base_F") exitWith {_iconA = "\z\HSA\addons\ctab\img\b_mech_inf_wheeled.paa";};
				if (_x isKindOf "MRAP_03_base_F") exitWith {_iconA = "\z\HSA\addons\ctab\img\b_mech_inf_wheeled.paa";};
				if (_x isKindOf "Wheeled_APC_F") exitWith {_iconA = "\z\HSA\addons\ctab\img\b_mech_inf_wheeled.paa";};
				if (_x isKindOf "Truck_F" && {getNumber (configfile >> "cfgVehicles" >> typeOf _x >> "transportSoldier") > 2}) exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_motor_inf.paa";};
				if (_x isKindOf "Truck_F") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_support.paa";};
				if (_x isKindOf "Car_F") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_motor_inf.paa";};
				if (_x isKindOf "UAV") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_uav.paa";};
				if (_x isKindOf "UAV_01_base_F") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_uav.paa";};
				if (_x isKindOf "Helicopter") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_air.paa"; _iconB = "\z\HSA\addons\ctab\img\icon_air_contact_ca.paa";};
				if (_x isKindOf "Plane") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_plane.paa"; _iconB = "\z\HSA\addons\ctab\img\icon_air_contact_ca.paa";};
				if (_x isKindOf "Tank" && {getNumber (configfile >> "cfgVehicles" >> typeOf _x >> "transportSoldier") > 6}) exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_mech_inf.paa";};
				if (_x isKindOf "MBT_01_arty_base_F") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_art.paa";};
				if (_x isKindOf "MBT_01_mlrs_base_F") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_art.paa";};
				if (_x isKindOf "MBT_02_arty_base_F") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_art.paa";};
				if (_x isKindOf "Tank") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_armor.paa";};
				if (_x isKindOf "StaticMortar") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_mortar.paa";};
			};
			call {
				if (_iconA isEqualTo "" && {!(_x isKindOf "Static")} && {!(_x isKindOf "StaticWeapon")}) then {_iconA = "\A3\ui_f\data\map\markers\nato\b_unknown.paa";};
				if (_iconA isEqualTo "") exitWith {};
				_cTabBFTvehicles pushBack [_x,_iconA,_iconB,_name,_groupID, getPosASL _x, direction _x];
			};
		};
	} forEach vehicles;
};

if (GVAR(uav_mode) == 1) then {
	/*
	HSA_cTabUAVlist --- UAVs
	*/
	{
		if (side _x in _validSides) then {
			_cTabUAVlist pushBack _x;
		};
	} forEach allUnitsUav;
};

if (GVAR(helmetcam_mode) == 1) then {
	/*
	HSA_cTabHcamlist --- HELMET CAMS
	Units on our side, that have either helmets that have been specified to include a helmet cam, or ItemCTabHCAM in their inventory.
	*/
	{
		{
			if (headgear _x in HSA_cTab_helmetClass_has_HCam || {"HSA_ItemcTabHCam" in items _x} || {(items _x) arrayIntersect (missionNamespace getVariable ["HSA_ctab_bridge_hCamItems", []]) isNotEqualTo []}) then {
				if !([getPosASL _x, side group _x] call (missionNamespace getVariable ["HSA_ctab_bridge_jammed", {false}])) then {_cTabHcamlist pushBack _x};
			};
		} forEach units _x;
	} forEach _validSides;
};

// array to hold interface update commands
private _updateInterface = [];

// replace the global list arrays in the end so that we avoid them being empty unnecessarily
HSA_cTabBFTmembers = _cTabBFTmembers;
HSA_cTabBFTgroups = _cTabBFTgroups;
HSA_cTabBFTvehicles = _cTabBFTvehicles;
if !(HSA_cTabUAVlist isEqualTo _cTabUAVlist) then {
	HSA_cTabUAVlist = _cTabUAVlist;
	_updateInterface pushBack ["uavListUpdate",true];
};
if !(HSA_cTabHcamlist isEqualTo _cTabHcamlist) then {
	HSA_cTabHcamlist = _cTabHcamlist;
	_updateInterface pushBack ["hCamListUpdate",true];
};

// call interface updates
if (count _updateInterface > 0) then {
	[_updateInterface] call HSA_cTab_fnc_updateInterface;
};

[QGVARMAIN(listsUpdated)] call CBA_fnc_localEvent;

TRACE_5("lists", count HSA_cTabBFTmembers, count HSA_cTabBFTgroups, count HSA_cTabBFTvehicles, count HSA_cTabUAVlist, count HSA_cTabHcamlist);

true