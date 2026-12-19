/*
	Function to toggle text next to BFT icons
	Parameter 0: String of uiNamespace variable for which to toggle showIconText for
	Returns TRUE

	(previously in player_init.sqf)
*/
_displayName = _this select 0;
if (HSA_cTabBFTtxt) then {HSA_cTabBFTtxt = false} else {HSA_cTabBFTtxt = true};
[_displayName,[["showIconText",HSA_cTabBFTtxt]]] call HSA_cTab_fnc_setSettings;
true