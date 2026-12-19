#include "script_component.hpp"
// Other cTab mods and HSA systems. Other cTab mods: [their CfgPatches, their message event, their message devices]. Both send
// [recipient, title, body, side key, sender] to the recipient's machine and use the same side keys as ours (b/o/i/c).
//   RRI catTab (Rowdy Rodent Industries, formerly MokTech): from their catTab_ui (messagingLoadGUI, messagingOnMessageReceived)
//   stock cTab: from upstream core (sendMessage, XEH_postInitClient: tablets and androids by ctab_devicetype)
if (!hasInterface) exitWith {};

GVAR(systems) = [
    ["rri_catTab_ui", "rri_msg_receive", ["RRI_catTab_tablet", "RRI_catTab_phone"]],
    ["ctab_core", "cTab_msg_receive", ("(getNumber (_x >> 'ctab_devicetype') in [2, 3]) && {getNumber (_x >> 'scope') > 0}" configClasses (configFile >> "CfgWeapons")) apply {configName _x}]
] select {isClass (configFile >> "CfgPatches" >> _x select 0)};

// helmet cams: stock cTab's camera item, any other mod's item built on it, and any item named a helmet camera (RRI's
// "[SOB] Helmet Camera" and the like) count as Solus tablet helmet cams (ctab_core updateLists; helmets marked
// ctab_camera = 1 are in ctab_core's own helmet list)
GVAR(hCamItems) = ("(configName _x) isKindOf ['ItemcTabHCam', configFile >> 'CfgWeapons'] || {getNumber (_x >> 'scope') == 2 && {'helmet camera' in toLower getText (_x >> 'displayName')} && {getNumber (_x >> 'ItemInfo' >> 'type') != 605}}" configClasses (configFile >> "CfgWeapons")) apply {configName _x};

// jammers (HSA's gadgets addon keeps HSA_gadgets_jammers: [object, side, radius]): is a position jammed for a side?
// Read by ctab_core updateLists (helmet cams)
GVAR(jammed) = {
    params ["_pos", "_side"];
    (missionNamespace getVariable ["HSA_gadgets_jammers", []]) findIf {
        alive (_x select 0) && {((_x select 1) getFriend _side) < 0.6} && {(_x select 0) distance2D _pos < (_x select 2)}
    } > -1
};

// EMP (HSA's emp addon raises HSA_emp_burst on every machine: [posASL, radius, ...]): a player inside the burst carrying a
// Solus device loses the devices for 60 s (ctab_core open refuses while HSA_ctab_empUntil is ahead); an open one shuts
["HSA_emp_burst", {
    params ["_pos", "_radius"];
    if ((getPosASL ACE_player) distance _pos > _radius) exitWith {};
    if ([ACE_player, EGVAR(ctab_core,personnelDevices)] call HSA_cTab_fnc_checkGear) then {
        HSA_ctab_empUntil = time + 60;
        call HSA_cTab_fnc_close;
        ["Solus devices knocked out by the EMP (60 s)", 2] call ace_common_fnc_displayTextStructured;
    };
}] call CBA_fnc_addEventHandler;

// their players show in the Solus recipient list (ctab_messaging fillRecipientList)
GVAR(devices) = [];
{GVAR(devices) append (_x select 2)} forEach GVAR(systems);

// Solus -> them: on the recipient's machine, a message for someone with no Solus device goes to their mod's inbox
["HSA_cTab_msg_receive", {
    params ["_recip"];
    if ([_recip, EGVAR(ctab_core,leaderDevices)] call HSA_cTab_fnc_checkGear) exitWith {};
    private _i = GVAR(systems) findIf {[_recip, _x select 2] call HSA_cTab_fnc_checkGear};
    if (_i > -1) then {[GVAR(systems) select _i select 1, _this] call CBA_fnc_localEvent};
}] call CBA_fnc_addEventHandler;

// them -> Solus: a message for a player who also carries a Solus device is copied into the Solus inbox
{
    [_x select 1, {
        params ["_recip", "", "", "", "_sender"];
        if (_recip == HSA_cTab_player && {_sender != _recip} && {[_recip, EGVAR(ctab_core,leaderDevices)] call HSA_cTab_fnc_checkGear}) then {
            ["HSA_cTab_msg_receive", _this] call CBA_fnc_localEvent;
        };
    }] call CBA_fnc_addEventHandler;
} forEach GVAR(systems);
