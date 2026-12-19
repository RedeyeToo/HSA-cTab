/*
	fnc to decrease icon and text size

	(previously in player_init.sqf)
 */
if (HSA_cTabTxtFctr > 1) then {HSA_cTabTxtFctr = HSA_cTabTxtFctr - 1};
call HSA_cTab_fnc_update_txt_size;