/*
	Name: HSA_cTab_fnc_getPlayerSides
	
	Author(s):
		Gundy

	Description:
		Compile a list of valid sides based on the set encryption keys of the current player

	Parameters:
		NONE
	
	Returns:
		ARRAY - List of sides that share HSA_cTab data with the player unit
		
	Example:
		_validSides = call HSA_cTab_fnc_getPlayerSides;
*/

private ["_return","_playerEncryptionKey"];

_return = [];
_playerEncryptionKey = call HSA_cTab_fnc_getPlayerEncryptionKey;

if (HSA_cTab_encryptionKey_west == _playerEncryptionKey) then {_return pushBack west};
if (HSA_cTab_encryptionKey_east == _playerEncryptionKey) then {_return pushBack east};
if (HSA_cTab_encryptionKey_guer == _playerEncryptionKey) then {_return pushBack resistance};
if (HSA_cTab_encryptionKey_civ == _playerEncryptionKey) then {_return pushBack civilian};

_return