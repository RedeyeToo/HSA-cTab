#include "script_component.hpp"
// cTab - Commander's Tablet with FBCB2 Blue Force Tracking
// Battlefield tablet to access real time intel and blue force tracker.
// By - Riouken
// http://forums.bistudio.com/member.php?64032-Riouken
// You may re-use any of this work as long as you provide credit back to me.

#include "\a3\editor_f\Data\Scripts\dikCodes.h"
#include "\z\HSA\addons\ctab\shared\cTab_gui_macros.hpp"

// Exit if this is machine has no interface, i.e. is a headless client (HC)
if (!hasInterface) exitWith {};

// Get a rsc layer for for our displays
HSA_cTabRscLayer = ["[Solus] cTab"] call BIS_fnc_rscLayer;
HSA_cTabRscLayerMailNotification = ["HSA_cTab_mailNotification"] call BIS_fnc_rscLayer;

// Set up user markers
HSA_cTab_userMarkerTransactionId = -1;
HSA_cTab_userMarkerLists = [];
[] call HSA_cTab_fnc_getUserMarkerList;

// Set up side specific encryption keys
if (isNil "HSA_cTab_encryptionKey_west") then {
	HSA_cTab_encryptionKey_west = "b";
};
if (isNil "HSA_cTab_encryptionKey_east") then {
	HSA_cTab_encryptionKey_east = "o";
};
if (isNil "HSA_cTab_encryptionKey_guer") then {
	HSA_cTab_encryptionKey_guer = call {
		if (([west,resistance] call BIS_fnc_areFriendly) and {!([east,resistance] call BIS_fnc_areFriendly)}) exitWith {
			"b"
		};
		if (([east,resistance] call BIS_fnc_areFriendly) and {!([west,resistance] call BIS_fnc_areFriendly)}) exitWith {
			"o"
		};
		"i"
	};
};
if (isNil "HSA_cTab_encryptionKey_civ") then {
	HSA_cTab_encryptionKey_civ = "c";
};

// Set up empty lists
HSA_cTabBFTmembers = [];
HSA_cTabBFTgroups = [];
HSA_cTabBFTvehicles = [];
HSA_cTabUAVlist = [];
HSA_cTabHcamlist = [];
HSA_cTabNotificationCache = [];
HSA_cTab_player = objNull;

private _start = diag_tickTime;
private _configs = ("(getNumber (_x >> 'HSA_ctab_devicetype') > 0) && {getNumber (_x >> 'scope') > 0}") configClasses (configFile >> "CfgWeapons");

// Unit inventory items that allow access to cTab features
GVAR(tabDevices) = [];
GVAR(androidDevices) = [];
GVAR(dagrDevices) = [];
{
	switch(getNumber (_x >> 'HSA_ctab_devicetype')) do
	{
		case 3: { GVAR(tabDevices) pushBackUnique (configName _x); };
		case 2: { GVAR(androidDevices) pushBackUnique (configName _x); };
		case 1: { GVAR(dagrDevices) pushBackUnique (configName _x); };
	};
} forEach (_configs);

// Fail-safe
if (count GVAR(tabDevices) == 0) then {
	GVAR(tabDevices) = ["HSA_ItemcTab"];
};
if (count GVAR(androidDevices) == 0) then {
	GVAR(androidDevices) = ["HSA_ItemAndroid"];
};
if (count GVAR(dagrDevices) == 0) then {
	GVAR(dagrDevices) = ["HSA_ItemMicroDAGR"];
};
INFO_4("Devices detected in %1 sec : %2, %3, %4",(diag_tickTime - _start),GVAR(tabDevices),GVAR(androidDevices),GVAR(dagrDevices));

GVAR(leaderDevices) = GVAR(tabDevices) + GVAR(androidDevices);
if (GVAR(microDagrGroupBFT)) then {
	GVAR(leaderDevices) append GVAR(dagrDevices);
	// If present, add ACE MicroDAGR to leaderDevices, but NOT dagrDevices, since it would allow showing the cTab MicroDAGR dialog without having that item
	if (isClass (configFile >> "CfgWeapons" >> "ACE_microDAGR")) then {
		GVAR(leaderDevices) pushBack "ACE_microDAGR";
	};
};
GVAR(personnelDevices) = GVAR(leaderDevices) + GVAR(dagrDevices);

/*
Figure out the scaling factor based on the current map (island) being played
Requires the scale of the map control to be at 0.001
*/
call {
	private ["_displayName","_display","_mapCtrl","_mapScreenPos","_mapScreenX_left","_mapScreenH","_mapScreenY_top","_mapScreenY_middle","_mapWorldY_top","_mapWorldY_middle"];
	
	_displayName = "HSA_cTab_mapSize_dsp";
	HSA_cTabRscLayer cutRsc [_displayName,"PLAIN",0, false];
	while {isNull (uiNamespace getVariable _displayName)} do {};
	_display = uiNamespace getVariable _displayName;
	_mapCtrl = _display displayCtrl 1110;

	// get the screen postition of _mapCtrl as [x, y, w, h]
	_mapScreenPos = ctrlPosition _mapCtrl;

	// Find the screen coordinate for the left side
	_mapScreenX_left = _mapScreenPos select 0;
	// Find the screen height
	_mapScreenH	= _mapScreenPos select 3;
	// Find the screen coordinate for top Y 
	_mapScreenY_top = _mapScreenPos select 1;
	// Find the screen coordinate for middle Y 
	_mapScreenY_middle = _mapScreenY_top + _mapScreenH / 2;

	// Get world coordinate for top Y in meters
	_mapWorldY_top = (_mapCtrl ctrlMapScreenToWorld [_mapScreenX_left,_mapScreenY_top]) select 1;
	// Get world coordinate for middle Y in meters
	_mapWorldY_middle = (_mapCtrl ctrlMapScreenToWorld [_mapScreenX_left,_mapScreenY_middle]) select 1;

	// calculate the difference between top and middle world coordinates, devide by the screen height and return
	HSA_cTabMapScaleFactor = (abs(_mapWorldY_middle - _mapWorldY_top)) / _mapScreenH;

	_display closeDisplay 0;
	uiNamespace setVariable [_displayName, displayNull];
};

HSA_cTabMapScaleUAV = 0.8 / HSA_cTabMapScaleFactor;
HSA_cTabMapScaleHCam = 0.3 / HSA_cTabMapScaleFactor;

HSA_cTabDisplayPropertyGroups = [
	["HSA_cTab_Tablet_dlg","Tablet"],
	["HSA_cTab_Android_dlg","Android"],
	["HSA_cTab_Android_dsp","Android"],
	["HSA_cTab_FBCB2_dlg","FBCB2"],
	["HSA_cTab_TAD_dsp","TAD"],
	["HSA_cTab_TAD_dlg","TAD"],
	["HSA_cTab_microDAGR_dsp","MicroDAGR"],
	["HSA_cTab_microDAGR_dlg","MicroDAGR"]
];

HSA_cTabSettings = [];

[HSA_cTabSettings,"COMMON",[
	["mode","BFT"],
	["mapScaleMin",0.1],
	["mapScaleMax",2 ^ round(sqrt(2666 * HSA_cTabMapScaleFactor / 1024))]
]] call BIS_fnc_setToPairs;

[HSA_cTabSettings,"Main",[
]] call BIS_fnc_setToPairs;

[HSA_cTabSettings,"Tablet",[
	["dlgIfPosition",[]],
	["mode","DESKTOP"],
	["showIconText",true],
	["mapWorldPos",[]],
	["mapScaleDsp",2],
	["mapScaleDlg",2],
	["mapTypes",[["SAT",IDC_CTAB_SCREEN],["TOPO",IDC_CTAB_SCREEN_TOPO]]],
	["mapType","SAT"],
	["uavCam",""],
	["hCam",""],
	["mapTools",true],
	["nightMode",2],
	["brightness",0.9]
]] call BIS_fnc_setToPairs;

[HSA_cTabSettings,"Android",[
	["dlgIfPosition",[]],
	["dspIfPosition",false],
	["mode","BFT"],
	["showIconText",true],
	["mapWorldPos",[]],
	["mapScaleDsp",0.4],
	["mapScaleDlg",0.4],
	["mapTypes",[["SAT",IDC_CTAB_SCREEN],["TOPO",IDC_CTAB_SCREEN_TOPO]]],
	["mapType","SAT"],
	["showMenu",false],
	["mapTools",true],
	["nightMode",2],
	["brightness",0.9]
]] call BIS_fnc_setToPairs;

[HSA_cTabSettings,"FBCB2",[
	["dlgIfPosition",[]],
	["mapWorldPos",[]],
	["showIconText",true],
	["mapScaleDsp",2],
	["mapScaleDlg",2],
	["mapTypes",[["SAT",IDC_CTAB_SCREEN],["TOPO",IDC_CTAB_SCREEN_TOPO]]],
	["mapType","SAT"],
	["mapTools",true],
	["nightMode",0],
	["brightness",0.9]
]] call BIS_fnc_setToPairs;

/*
TAD setup
*/
// set icon size of own vehicle on TAD
HSA_cTabTADownIconBaseSize = 18;
HSA_cTabTADownIconScaledSize = HSA_cTabTADownIconBaseSize / (0.86 / (safezoneH * 0.8));
// set TAD font colour to neon green
HSA_cTabTADfontColour = [57/255, 255/255, 20/255, 1];
// set TAD group colour to purple
HSA_cTabTADgroupColour = [255/255, 0/255, 255/255, 1];
// set TAD highlight colour to neon yellow
HSA_cTabTADhighlightColour = [243/255, 243/255, 21/255, 1];

[HSA_cTabSettings,"TAD",[
	["dlgIfPosition",[]],
	["dspIfPosition",false],
	["mapWorldPos",[]],
	["showIconText",true],
	["mapScaleDsp",2],
	["mapScaleDlg",2],
	["mapScaleMin",1],
	["mapTypes",[["SAT",IDC_CTAB_SCREEN],["TOPO",IDC_CTAB_SCREEN_TOPO],["BLK",IDC_CTAB_SCREEN_BLACK],["AIR",IDC_CTAB_SCREEN_AIR]]],
	["mapType","AIR"],
	["mapTools",true],
	["nightMode",0],
	["brightness",0.8]
]] call BIS_fnc_setToPairs;

/*
microDAGR setup
*/
// set MicroDAGR font colour to neon green
HSA_cTabMicroDAGRfontColour = [57/255, 255/255, 20/255, 1];
// set MicroDAGR group colour to purple
HSA_cTabMicroDAGRgroupColour = [25/255, 25/255, 112/255, 1];
// set MicroDAGR highlight colour to neon yellow
HSA_cTabMicroDAGRhighlightColour = [243/255, 243/255, 21/255, 1];

[HSA_cTabSettings,"MicroDAGR",[
	["dlgIfPosition",[]],
	["dspIfPosition",false],
	["mapWorldPos",[]],
	["showIconText",true],
	["mapScaleDsp",0.4],
	["mapScaleDlg",0.4],
	["mapTypes",[["SAT",IDC_CTAB_SCREEN],["TOPO",IDC_CTAB_SCREEN_TOPO]]],
	["mapType","SAT"],
	["mapTools",true],
	["nightMode",2],
	["brightness",0.9]
]] call BIS_fnc_setToPairs;

// set base colors from BI -- Helps keep colors matching if user changes colors in options.
_r = profilenamespace getvariable ['Map_BLUFOR_R',0];
_g = profilenamespace getvariable ['Map_BLUFOR_G',0.8];
_b = profilenamespace getvariable ['Map_BLUFOR_B',1];
_a = profilenamespace getvariable ['Map_BLUFOR_A',0.8];
HSA_cTabColorBlue = [_r,_g,_b,_a];

_r = profilenamespace getvariable ['Map_OPFOR_R',0];
_g = profilenamespace getvariable ['Map_OPFOR_G',1];
_b = profilenamespace getvariable ['Map_OPFOR_B',1];
_a = profilenamespace getvariable ['Map_OPFOR_A',0.8];
HSA_cTabColorRed = [_r,_g,_b,_a];

_r = profilenamespace getvariable ['Map_Independent_R',0];
_g = profilenamespace getvariable ['Map_Independent_G',1];
_b = profilenamespace getvariable ['Map_Independent_B',1];
_a = profilenamespace getvariable ['Map_OPFOR_A',0.8];
HSA_cTabColorGreen = [_r,_g,_b,_a];

// Define Fire-Team colors
// MAIN,RED,GREEN,BLUE,YELLOW,(empty)
HSA_cTabColorTeam = [HSA_cTabColorBlue,[200/255,0,0,0.8],[0,199/255,0,0.8],[0,0,200/255,0.8],[225/255,225/255,0,0.8],[0,0,0,0]];

// ************ FBCB2 ************

// Utility function to keep only existing entries
private _filter_classes = {
	params ['_config', '_list'];
	private _result = [];
	{
		if (isClass (_config >> _x)) then {
			_result pushBackUnique _x;
		};
	} forEach _list;
	_result
};

// define vehicles that have FBCB2 monitor
if (isNil "HSA_cTab_vehicleClass_has_FBCB2") then {
	if (!isNil "HSA_cTab_vehicleClass_has_FBCB2_server") then {
		HSA_cTab_vehicleClass_has_FBCB2 = HSA_cTab_vehicleClass_has_FBCB2_server;
	} else {
		HSA_cTab_vehicleClass_has_FBCB2 = ["MRAP_01_base_F","MRAP_02_base_F","MRAP_03_base_F","Wheeled_APC_F","Tank","Truck_01_base_F","Truck_03_base_F"];
	};
};
// strip list of invalid config names and duplicates to save time checking through them later
HSA_cTab_vehicleClass_has_FBCB2 = [configfile >> "CfgVehicles", HSA_cTab_vehicleClass_has_FBCB2] call _filter_classes;

// ************ TAD ************
// define vehicles that have TAD
if (isNil "HSA_cTab_vehicleClass_has_TAD") then {
	if (!isNil "HSA_cTab_vehicleClass_has_TAD_server") then {
		HSA_cTab_vehicleClass_has_TAD = HSA_cTab_vehicleClass_has_TAD_server;
	} else {
		HSA_cTab_vehicleClass_has_TAD = ["Helicopter","Plane"];
	};
};
// strip list of invalid config names and duplicates to save time checking through them later
HSA_cTab_vehicleClass_has_TAD = [configfile >> "CfgVehicles", HSA_cTab_vehicleClass_has_TAD] call _filter_classes;

// ************ HELMET ************
// define items that enable head cam
if (isNil "HSA_cTab_helmetClass_has_HCam") then {
	if (!isNil "HSA_cTab_helmetClass_has_HCam_server") then {
		HSA_cTab_helmetClass_has_HCam = HSA_cTab_helmetClass_has_HCam_server;
	} else {
		HSA_cTab_helmetClass_has_HCam = ["BWA3_OpsCore_Fleck_Camera","BWA3_OpsCore_Schwarz_Camera","BWA3_OpsCore_Tropen_Camera"];
	};
};
// strip list of invalid config names and duplicates to save time checking through them later
_classNames = [configfile >> "CfgWeapons", HSA_cTab_helmetClass_has_HCam] call _filter_classes;

// iterate through all class names and add child classes, so we end up with a list of helmet classes that have the defined helmet classes as parents
{
	_childClasses = "inheritsFrom _x == (configfile >> 'CfgWeapons' >> '" + _x + "')" configClasses (configfile >> "CfgWeapons");
	{
		_childClassName = configName _x;
		if (_classNames find _childClassName == -1) then {
			_classNames pushBack configName _x;
		};
	} count _childClasses;
} forEach _classNames;

// Get helmets with explicit config (automaticly inherited)
_configs = ("(getNumber (_x >> 'HSA_ctab_camera') == 1 || {getNumber (_x >> 'HSA_hasHUD') == 1} || {getNumber (_x >> 'ctab_camera') == 1}) && {getNumber (_x >> 'scope') > 0}") configClasses (configFile >> "CfgWeapons");
{
	_classNames pushBackUnique configName _x;
} forEach _configs;

HSA_cTab_helmetClass_has_HCam = [] + _classNames;

// ************ ************

// Beginning text and icon size
HSA_cTabTxtFctr = 12;
call HSA_cTab_fnc_update_txt_size;
HSA_cTabBFTtxt = true;

// Draw Map Tolls (Hook)
HSA_cTabDrawMapTools = false;

// Base defines.
HSA_cTabUavViewActive = false;
HSA_cTabUAVcams = [];
HSA_cTabCursorOnMap = false;
HSA_cTabMapCursorPos = [0,0];
HSA_cTabMapWorldPos = [];
HSA_cTabMapScale = 0.5;

// Initialize all uiNamespace variables
uiNamespace setVariable ["HSA_cTab_Tablet_dlg", displayNull];
uiNamespace setVariable ["HSA_cTab_Android_dlg", displayNull];
uiNamespace setVariable ["HSA_cTab_Android_dsp", displayNull];
uiNamespace setVariable ["HSA_cTab_FBCB2_dlg", displayNull];
uiNamespace setVariable ["HSA_cTab_TAD_dsp", displayNull];
uiNamespace setVariable ["HSA_cTab_TAD_dlg", displayNull];
uiNamespace setVariable ["HSA_cTab_microDAGR_dsp", displayNull];
uiNamespace setVariable ["HSA_cTab_microDAGR_dlg", displayNull];

// Set up the array that will hold text messages.
player setVariable ["HSA_ctab_messages",[]];

// cTabIfOpenStart will be set to true while interface is starting and prevent further open attempts
HSA_cTabIfOpenStart = false;

// Backward compatibility
HSA_cTabOnDrawbft = HSA_ctab_fnc_onDrawbft;
HSA_cTabOnDrawbftVeh = HSA_ctab_fnc_onDrawbftVeh;
HSA_cTabOnDrawbftTAD = HSA_ctab_fnc_onDrawbftTAD;
HSA_cTabOnDrawbftTADdialog = HSA_ctab_fnc_onDrawbftTADdialog;
HSA_cTabOnDrawbftAndroid = HSA_ctab_fnc_onDrawbftAndroid;
HSA_cTabOnDrawbftAndroidDsp = HSA_ctab_fnc_onDrawbftAndroidDsp;
HSA_cTabOnDrawbftmicroDAGRdsp = HSA_ctab_fnc_onDrawbftmicroDAGRdsp;
HSA_cTabOnDrawbftMicroDAGRdlg = HSA_ctab_fnc_onDrawbftMicroDAGRdlg;
HSA_cTabOnDrawUAV = HSA_ctab_fnc_onDrawUAV;
HSA_cTabOnDrawHCam = HSA_ctab_fnc_onDrawHCam;
HSA_cTab_msg_gui_load = HSA_ctab_fnc_msg_gui_load;
HSA_cTab_msg_get_mailTxt = HSA_ctab_fnc_msg_get_mailTxt;
HSA_cTab_msg_Send = HSA_ctab_fnc_msg_Send;
HSA_cTab_msg_delete_all = HSA_ctab_fnc_msg_delete_all;
HSA_cTab_Tablet_btnACT = HSA_ctab_fnc_tablet_btnACT;

// Setup keybindings
["[Solus] cTab","ifMain",[LLSTRING(ifMain),LLSTRING(ifMainDetails)],{call HSA_cTab_fnc_onIfMainPressed},"",[DIK_H,[false,false,false]],false] call cba_fnc_addKeybind;
["[Solus] cTab","ifSecondary",[LLSTRING(ifSecondary),LLSTRING(ifSecondaryDetails)],{call HSA_cTab_fnc_onIfSecondaryPressed},"",[DIK_H,[false,true,false]],false] call cba_fnc_addKeybind;
["[Solus] cTab","ifTertiary",[LLSTRING(ifTertiary),LLSTRING(ifTertiaryDetails)],{call HSA_cTab_fnc_onIfTertiaryPressed},"",[DIK_H,[false,false,true]],false] call cba_fnc_addKeybind;
["[Solus] cTab","zoomIn",[LLSTRING(zoomIn),LLSTRING(zoomInDetails)],{call HSA_cTab_fnc_onZoomInPressed},"",[DIK_PGUP,[true,true,false]],false] call cba_fnc_addKeybind;
["[Solus] cTab","zoomOut",[LLSTRING(zoomOut),LLSTRING(zoomOutDetails)],{call HSA_cTab_fnc_onZoomOutPressed},"",[DIK_PGDN,[true,true,false]],false] call cba_fnc_addKeybind;
["[Solus] cTab","toggleIfPosition",[LLSTRING(toggleIfPosition),LLSTRING(toggleIfPositionDetails)],{[] call HSA_cTab_fnc_toggleIfPosition},"",[DIK_HOME,[true,true,false]],false] call cba_fnc_addKeybind;

["HSA_cTab_msg_receive",
	{
		_msgRecipient = _this select 0;
		_msgTitle = _this select 1;
		_msgBody = _this select 2;
		_msgEncryptionKey = _this select 3;
		_sender = _this select 4;
		_playerEncryptionKey = call HSA_cTab_fnc_getPlayerEncryptionKey;
		_msgArray = _msgRecipient getVariable [format ["HSA_cTab_messages_%1",_msgEncryptionKey],[]];
		_msgArray pushBack [_msgTitle,_msgBody,0];
		
		_msgRecipient setVariable [format ["HSA_cTab_messages_%1",_msgEncryptionKey],_msgArray];
		
		[QGVARMAIN(messagesUpdated)] call CBA_fnc_localEvent;

		if (_msgRecipient == HSA_cTab_player && _sender != HSA_cTab_player && {_playerEncryptionKey == _msgEncryptionKey} && {[HSA_cTab_player,GVAR(leaderDevices)] call HSA_cTab_fnc_checkGear}) then {
			playSound "HSA_cTab_phoneVibrate";
			
			if (!isNil "HSA_cTabIfOpen" && {[HSA_cTabIfOpen select 1,"mode"] call HSA_cTab_fnc_getSettings == "MESSAGE"}) then {
				_nop = [] call HSA_cTab_msg_gui_load;
				
				// add a notification
				["MSG",format [LLSTRING(newMessage),name _sender],6] call HSA_cTab_fnc_addNotification;
			} else {
				HSA_cTabRscLayerMailNotification cutRsc ["HSA_cTab_Mail_ico_disp", "PLAIN"]; //show
			};
		};
	}
] call CBA_fnc_addLocalEventHandler;

["CBA_settingsInitialized", {

	if (GVAR(useAceMicroDagr) && {isClass (configFile >> "CfgWeapons" >> "ACE_microDAGR")}) then {
		ace_microdagr_miniMapDrawHandlers pushBack {
			params ["_ctrl"];
			private _visBounds = [_ctrl] call HSA_cTab_fnc_ctrlMapVisibleBounds;
			[_ctrl,false,_visBounds] call HSA_cTab_fnc_drawUserMarkers;
			[_ctrl,2,_visBounds] call HSA_cTab_fnc_drawBftMarkers;
		};
		GVAR(personnelDevices) pushBack "ACE_microDAGR";
	};
	
	// set current player object in cTab_player and run a check on every frame to see if there is a change
	["HSA_cTab_checkForPlayerChange", "onEachFrame", {
		if !(HSA_cTab_player isEqualTo (missionNamespace getVariable ["BIS_fnc_moduleRemoteControl_unit",player])) then {
			HSA_cTab_player = missionNamespace getVariable ["BIS_fnc_moduleRemoteControl_unit",player];
			// close any interface that might still be open
			call HSA_cTab_fnc_close;
			//prep the arrays that will hold ctab data
			HSA_cTabBFTmembers = [];
			HSA_cTabBFTgroups = [];
			HSA_cTabBFTvehicles = [];
			HSA_cTabUAVlist = [];
			HSA_cTabHcamlist = [];
			call HSA_cTab_fnc_updateLists;
			call HSA_cTab_fnc_updateUserMarkerList;
			// remove msg notification
			HSA_cTabRscLayerMailNotification cutText ["", "PLAIN"];
			// Notify cTab_player change
			[QGVARMAIN(player)] call CBA_fnc_localEvent;
		};
	}] call BIS_fnc_addStackedEventHandler;

	// add cTab_updatePulse event handler triggered periodically by the server
	["HSA_cTab_updatePulse",HSA_cTab_fnc_updateLists] call CBA_fnc_addEventHandler;

	// setup default map style
	if (GVAR(defMapStyle) == "TOPO") then {
		["HSA_cTab_Tablet_dlg",[["mapType","TOPO"]]] call HSA_cTab_fnc_setSettings;
		["HSA_cTab_Android_dlg",[["mapType","TOPO"]]] call HSA_cTab_fnc_setSettings;
		["HSA_cTab_FBCB2_dlg",[["mapType","TOPO"]]] call HSA_cTab_fnc_setSettings;
		["HSA_cTab_TAD_dlg",[["mapType","TOPO"]]] call HSA_cTab_fnc_setSettings;
		["HSA_cTab_MicroDAGR_dlg",[["mapType","TOPO"]]] call HSA_cTab_fnc_setSettings;
	};

}] call CBA_fnc_addEventHandler;