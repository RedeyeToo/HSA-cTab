#include "script_component.hpp"

if (!hasInterface) exitWith {};

["HSA_ctab_userMarkerListUpdated", { GVAR(markersHaveChanged) = true; }] call CBA_fnc_addEventHandler;
