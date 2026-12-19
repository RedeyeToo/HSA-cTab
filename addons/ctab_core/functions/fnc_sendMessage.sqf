#include "script_component.hpp"

params ["_msgBody", "_recipList"];

if (_msgBody isEqualTo "") exitWith {false};
if (_recipList isEqualTo []) exitWith {false};

private _playerEncryptionKey = call HSA_cTab_fnc_getPlayerEncryptionKey;
private _time = call HSA_cTab_fnc_currentTime;
private _msgTitle = format ["%1 - %2:%3 (%4)",_time,groupId group HSA_cTab_player,groupId HSA_cTab_player,name HSA_cTab_player];
private _recipientNames = "";

{
	private _recip = _x;
	if (_recipientNames isEqualTo "") then {
		_recipientNames = format ["%1:%2 (%3)",groupId group _recip,groupId _recip,name _recip];
	} else {
		_recipientNames = format ["%1; %2",_recipientNames,name _recip];
	};
	["HSA_cTab_msg_receive",[_recip,_msgTitle,_msgBody,_playerEncryptionKey,HSA_cTab_player]] call CBA_fnc_whereLocalEvent;
} forEach _recipList;

private _msgArray = HSA_cTab_player getVariable [format ["HSA_cTab_messages_%1",_playerEncryptionKey],[]];
_msgArray pushBack [format ["%1 - %2",_time,_recipientNames],_msgBody,2];
HSA_cTab_player setVariable [format ["HSA_cTab_messages_%1",_playerEncryptionKey],_msgArray];

if (!isNil "HSA_cTabIfOpen" && {[HSA_cTabIfOpen select 1,"mode"] call HSA_cTab_fnc_getSettings == "MESSAGE"}) then {
	call HSA_cTab_msg_gui_load;
};

// add a notification
["MSG",LLSTRING(MessageSent),3] call HSA_cTab_fnc_addNotification;
playSound "HSA_cTab_mailSent";

[QGVARMAIN(messagesUpdated)] call CBA_fnc_localEvent;

true