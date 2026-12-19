#define GUI_GRID_X	(safezoneX + (safezoneW - safezoneH * 0.8 * 3/4) / 2)
#define GUI_GRID_Y	(safezoneY + 0.1 * safezoneH)
#define GUI_GRID_W	(safezoneH * 0.8 * 3/4)
#define GUI_GRID_H	(safezoneH * 0.8)

#define HSA_cTab_TAD_DLGtoDSP_fctr (0.86 / GUI_GRID_H)

#include <cTab_TAD_controls.hpp>

#define MENU_sizeEx pxToScreen_H_Value(HSA_cTab_GUI_TAD_OSD_TEXT_STD_SIZE)
#include "\z\HSA\addons\ctab\shared\cTab_markerMenu_macros.hpp"

class HSA_cTab_TAD_dlg
{
	idd = 1755424;
	movingEnable = 1;
	onLoad = "_this call HSA_cTab_fnc_onIfOpen;";
	onUnload = "[] call HSA_cTab_fnc_onIfclose;";
	onKeyDown = "_this call HSA_cTab_fnc_onIfKeyDown;";
	objects[] = {};
	class controlsBackground
	{
		class mapBackground: HSA_cTab_TAD_Map_Background {};
		class screen: HSA_cTab_TAD_RscMapControl
		{
			idc = IDC_CTAB_SCREEN;
			onDraw = "nop = _this call HSA_cTabOnDrawbftTADdialog;";
			onMouseButtonDblClick = "_ok = [3300,_this] execVM '\z\HSA\addons\ctab\shared\cTab_markerMenu_load.sqf';";
			onMouseMoving = "HSA_cTabCursorOnMap = _this select 3;HSA_cTabMapCursorPos = _this select 0 ctrlMapScreenToWorld [_this select 1,_this select 2];";
		};
		class screenTopo: screen
		{
			idc = IDC_CTAB_SCREEN_TOPO;
			maxSatelliteAlpha = 0;
		};
		class screenBlack: HSA_cTab_TAD_RscMapControl_BLACK
		{
			idc = IDC_CTAB_SCREEN_BLACK;
			onDraw = "nop = _this call HSA_cTabOnDrawbftTADdialog;";
			onMouseButtonDblClick = "_ok = [3300,_this] execVM '\z\HSA\addons\ctab\shared\cTab_markerMenu_load.sqf';";
			onMouseMoving = "HSA_cTabCursorOnMap = _this select 3;HSA_cTabMapCursorPos = _this select 0 ctrlMapScreenToWorld [_this select 1,_this select 2];";
		};
		class screenAir: HSA_cTab_TAD_RscMapControl_AIR
		{
			idc = IDC_CTAB_SCREEN_AIR;
			onDraw = "nop = _this call HSA_cTabOnDrawbftTADdialog;";
			onMouseButtonDblClick = "_ok = [3300,_this] execVM '\z\HSA\addons\ctab\shared\cTab_markerMenu_load.sqf';";
			onMouseMoving = "HSA_cTabCursorOnMap = _this select 3;HSA_cTabMapCursorPos = _this select 0 ctrlMapScreenToWorld [_this select 1,_this select 2];";
		};
	};

	class controls
	{
		/*
			### OSD GUI controls ###
		*/
		class navMode: HSA_cTab_TAD_OSD_navModeOrScale
		{
			text = "EXT1";
		};
		class modeTAD: HSA_cTab_TAD_OSD_modeTAD {};
		class txtToggleIconBg: HSA_cTab_TAD_OSD_txtToggleIconBg {};
		class txtToggleIcon: HSA_cTab_TAD_OSD_txtToggleIcon {};
		class txtToggleText1: HSA_cTab_TAD_OSD_txtToggleText1 {};
		class txtToggleText2: HSA_cTab_TAD_OSD_txtToggleText2 {};
		class time: HSA_cTab_TAD_OSD_time {};
		class currentGrid: HSA_cTab_TAD_OSD_currentGrid {};
		class mapToggleIconBg: HSA_cTab_TAD_OSD_mapToggleIconBg {};
		class mapToggleIcon: HSA_cTab_TAD_OSD_mapToggleIcon {};
		class mapToggleText1: HSA_cTab_TAD_OSD_mapToggleText1 {};
		class mapToggleText2: HSA_cTab_TAD_OSD_mapToggleText2 {};
		class hookGrid: HSA_cTab_TAD_OSD_hookGrid {};
		class hookElevation: HSA_cTab_TAD_OSD_hookElevation {};
		class hookDir: HSA_cTab_TAD_OSD_hookDir {};
		class hookToggleIconBackground: HSA_cTab_TAD_OSD_hookToggleIconBackground {};
		class hookToggleIcon: HSA_cTab_TAD_OSD_hookToggleIcon {};
		class hookToggleText1: HSA_cTab_TAD_OSD_hookToggleText1 {};
		class hookToggleText2: HSA_cTab_TAD_OSD_hookToggleText2 {};
		class on_screen_currentDirection: HSA_cTab_TAD_OSD_currentDirection {};
		class on_screen_currentElevation: HSA_cTab_TAD_OSD_currentElevation {};
		class on_screen_centerMapText: HSA_cTab_TAD_OSD_centerMapText {};

		/*
			### Overlays ###
		*/
		// ---------- NOTIFICATION ------------
		class notification: HSA_cTab_TAD_notification {};
		// ---------- LOADING ------------
		class loadingtxt: HSA_cTab_TAD_loadingtxt {};
		// ---------- BRIGHTNESS ------------
		class brightness: HSA_cTab_TAD_brightness {};
		// ---------- USER MARKERS ------------
		#include "\z\HSA\addons\ctab\shared\cTab_markerMenu_controls.hpp"
		// ---------- BACKGROUND ------------
		class background: HSA_cTab_TAD_background {};
		// ---------- MOVING HANDLEs ------------
		class movingHandle_T: HSA_cTab_TAD_movingHandle_T {};
		class movingHandle_B: HSA_cTab_TAD_movingHandle_B {};
		class movingHandle_L: HSA_cTab_TAD_movingHandle_L {};
		class movingHandle_R: HSA_cTab_TAD_movingHandle_R {};

		/*
			### PHYSICAL BUTTONS ###
		*/
		class pwrbtn: HSA_cTab_RscButton_TAD_DNO
		{
			idc = IDC_CTAB_BTNMAIN;
			onMouseButtonUp = "if (_this select 1 == 0) then {['HSA_cTab_TAD_dlg'] call HSA_cTab_fnc_toggleNightMode} else {if (_this select 1 == 1) then {[] call HSA_cTab_fnc_close};}";
			tooltip = "$STR_HSA_ctab_core_HomeTADHint";
		};
		class btnSymInc: HSA_cTab_RscButton_TAD_SYM_INC
		{
			idc = IDC_CTAB_BTNUP;
			action = "call HSA_cTab_fnc_txt_size_inc;";
			tooltip = "$STR_HSA_ctab_core_IncreaseFontHint";
		};
		class btnSymDec: HSA_cTab_RscButton_TAD_SYM_DEC
		{
			idc = IDC_CTAB_BTNDWN;
			action = "call HSA_cTab_fnc_txt_size_dec;";
			tooltip = "$STR_HSA_ctab_core_DecreaseFontHint";
		};
		class btnBrtInc: HSA_cTab_RscButton_TAD_BRT_INC
		{
			idc=17;
			action = "['HSA_cTab_TAD_dlg'] call HSA_cTab_fnc_incBrightness;";
			tooltip = "$STR_HSA_ctab_core_IncreaseBrightnessHint";
		};
		class btnBrtDec: HSA_cTab_RscButton_TAD_BRT_DEC
		{
			idc=18;
			action = "['HSA_cTab_TAD_dlg'] call HSA_cTab_fnc_decBrightness;";
			tooltip = "$STR_HSA_ctab_core_DecreaseBrightnessHint";
		};
		class btnfunction: HSA_cTab_RscButton_TAD_OSB10
		{
			idc = IDC_CTAB_BTNFN;
			action = "['HSA_cTab_TAD_dlg'] call HSA_cTab_fnc_iconText_toggle;";
			tooltip = "$STR_HSA_ctab_core_TextOnOffHint";
		};
		class btnMapType: HSA_cTab_RscButton_TAD_OSB20
		{
			idc=19;
			action = "['HSA_cTab_TAD_dlg'] call HSA_cTab_fnc_mapType_toggle;";
			tooltip = "$STR_HSA_ctab_core_MapTexturesHint";
		};
		class btnMapTools: HSA_cTab_RscButton_TAD_OSB18
		{
			idc=20;
			action = "['HSA_cTab_TAD_dlg'] call HSA_cTab_fnc_toggleMapTools;";
			tooltip = "$STR_HSA_ctab_core_MapToolsHint";
		};
		class btnF7: HSA_cTab_RscButton_TAD_OSB19
		{
			idc=21;
			action = "['HSA_cTab_TAD_dlg'] call HSA_cTab_fnc_centerMapOnPlayerPosition;";
			tooltip = "$STR_HSA_ctab_core_CenterMapHint";
		};
	};
};