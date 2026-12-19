#include "script_component.hpp"
/*
	(previously HSA_cTab_msg_gui_load in player_init.sqf)
*/
#include "\z\HSA\addons\ctab\shared\cTab_gui_macros.hpp"

disableSerialization;
_return = true;
_display = uiNamespace getVariable (HSA_cTabIfOpen select 1);
_playerEncryptionKey = call HSA_cTab_fnc_getPlayerEncryptionKey;
_msgArray = HSA_cTab_player getVariable [format ["HSA_cTab_messages_%1",_playerEncryptionKey],[]];
_msgControl = _display displayCtrl IDC_CTAB_MSG_LIST;
lbClear _msgControl;
_plrList = playableUnits;
// since playableUnits will return an empty array in single player, add the player if array is empty
if (_plrList isEqualTo []) then {_plrList pushBack HSA_cTab_player};
_validSides = call HSA_cTab_fnc_getPlayerSides;

// turn this on for testing, otherwise not really usefull, since sending to an AI controlled, but switchable unit will send the message to the player himself
/*if (count _plrList < 1) then { _plrList = switchableUnits;};*/

uiNamespace setVariable ['HSA_cTab_msg_playerList', _plrList];
// Messages
{
	_title =  _x select 0;
	_msgState = _x select 2;
	_img = call {
		if (_msgState == 0) exitWith {"\z\HSA\addons\ctab\img\icoUnopenedmail.paa"};
		if (_msgState == 1) exitWith {"\z\HSA\addons\ctab\img\icoOpenmail.paa"};
		if (_msgState == 2) exitWith {"\z\HSA\addons\ctab\img\icon_sentMail_ca.paa"};
	};
	_index = _msgControl lbAdd _title;
	_msgControl lbSetPicture [_index,_img];
	_msgControl lbSetTooltip [_index,_title];
} count _msgArray;

[(_display displayCtrl IDC_CTAB_MSG_RECIPIENTS)] call EFUNC(ctab_messaging,fillRecipientList);

_return;