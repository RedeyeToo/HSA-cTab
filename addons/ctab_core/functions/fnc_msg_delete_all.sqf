#include "script_component.hpp"
/*
	(previously HSA_cTab_msg_delete_all in player_init.sqf)
*/
_playerEncryptionKey = call HSA_cTab_fnc_getPlayerEncryptionKey;
HSA_cTab_player setVariable [format ["HSA_cTab_messages_%1",_playerEncryptionKey],[]];
[QGVARMAIN(messagesUpdated)] call CBA_fnc_localEvent;
