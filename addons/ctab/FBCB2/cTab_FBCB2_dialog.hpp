#define GUI_GRID_H	(safezoneH * 1.6)
#define GUI_GRID_W	(GUI_GRID_H * 3/4)
#define GUI_GRID_X	(safezoneX + (safezoneW - GUI_GRID_W) / 2)
#define GUI_GRID_Y	(safezoneY + (safezoneH - GUI_GRID_H) / 2)

#include <\z\HSA\addons\ctab\FBCB2\cTab_FBCB2_controls.hpp>

#define MENU_sizeEx pxToScreen_H_Value(HSA_cTab_GUI_FBCB2_OSD_TEXT_STD_SIZE)
#include "\z\HSA\addons\ctab\shared\cTab_markerMenu_macros.hpp"

class HSA_cTab_FBCB2_dlg {
	idd = 1775144;
	movingEnable = 1;
	onLoad = "_this call HSA_cTab_fnc_onIfOpen;";
	onUnload = "[] call HSA_cTab_fnc_onIfclose;";
	onKeyDown = "_this call HSA_cTab_fnc_onIfKeyDown;";
	objects[] = {};
	class controlsBackground {
		class background: HSA_cTab_FBCB2_background
		{
			moving = 1;
		};
		class screen: HSA_cTab_RscMapControl
		{
			idc = IDC_CTAB_SCREEN;
			text = "#(argb,8,8,3)color(1,1,1,1)";
			x = pxToScreen_X(HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_X);
			y = pxToScreen_Y(HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_Y);
			w = pxToScreen_W(HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_W);
			h = pxToScreen_H(HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_H);
			onDraw = "nop = _this call HSA_cTabOnDrawbftVeh;";
			onMouseButtonDblClick = "_ok = [3300,_this] execVM '\z\HSA\addons\ctab\shared\cTab_markerMenu_load.sqf';";
			onMouseMoving = "HSA_cTabCursorOnMap = _this select 3;HSA_cTabMapCursorPos = _this select 0 ctrlMapScreenToWorld [_this select 1,_this select 2];";
			maxSatelliteAlpha = 10000;
			alphaFadeStartScale = 10;
			alphaFadeEndScale = 10;

			// Rendering density coefficients
			ptsPerSquareSea = QUOTE(8 / (0.86 / GUI_GRID_H));		// seas
			ptsPerSquareTxt = QUOTE(8 / (0.86 / GUI_GRID_H));		// textures
			ptsPerSquareCLn = QUOTE(8 / (0.86 / GUI_GRID_H));		// count-lines
			ptsPerSquareExp = QUOTE(8 / (0.86 / GUI_GRID_H));		// exposure
			ptsPerSquareCost = QUOTE(8 / (0.86 / GUI_GRID_H));		// cost

			// Rendering thresholds
			ptsPerSquareFor = QUOTE(3 / (0.86 / GUI_GRID_H));		// forests
			ptsPerSquareForEdge = QUOTE(100 / (0.86 / GUI_GRID_H));	// forest edges
			ptsPerSquareRoad = QUOTE(1.5 / (0.86 / GUI_GRID_H));		// roads
			ptsPerSquareObj = QUOTE(4 / (0.86 / GUI_GRID_H));		// other objects
		};
		class screenTopo: screen
		{
			idc = IDC_CTAB_SCREEN_TOPO;
			maxSatelliteAlpha = 0;
		};
	};
	class controls {
		class header: HSA_cTab_FBCB2_header {};
		class battery: HSA_cTab_FBCB2_on_screen_battery {};
		class time: HSA_cTab_FBCB2_on_screen_time {};
		class signalStrength: HSA_cTab_FBCB2_on_screen_signalStrength {};
		class satellite: HSA_cTab_FBCB2_on_screen_satellite {};
		class dirDegree: HSA_cTab_FBCB2_on_screen_dirDegree {};
		class grid: HSA_cTab_FBCB2_on_screen_grid {};
		class dirOctant: HSA_cTab_FBCB2_on_screen_dirOctant {};
		class pwrbtn: HSA_cTab_FBCB2_btnPWR
		{
			idc = IDC_CTAB_BTNOFF;
			action = "closeDialog 0;";
			tooltip = "$STR_HSA_ctab_core_CloseInterfaceHint";
		};
		class btnbrtpls: HSA_cTab_FBCB2_btnBRTplus
		{
			idc = IDC_CTAB_BTNUP;
			action = "call HSA_cTab_fnc_txt_size_inc;";
			tooltip = "$STR_HSA_ctab_core_IncreaseFontHint";
		};
		class btnbrtmns: HSA_cTab_FBCB2_btnBRTminus
		{
			idc = IDC_CTAB_BTNDWN;
			action = "call HSA_cTab_fnc_txt_size_dec;";
			tooltip = "$STR_HSA_ctab_core_DecreaseFontHint";
		};
		class btnfunction: HSA_cTab_FBCB2_btnFCN
		{
			idc = IDC_CTAB_BTNFN;
			action = "['HSA_cTab_FBCB2_dlg'] call HSA_cTab_fnc_iconText_toggle;";
			tooltip = "$STR_HSA_ctab_core_TextOnOffHint";
		};
		class btnF5: HSA_cTab_FBCB2_btnF5
		{
			idc = IDC_CTAB_BTNF5;
			tooltip = "$STR_HSA_ctab_core_MapToolsHint";
			action = "['HSA_cTab_FBCB2_dlg'] call HSA_cTab_fnc_toggleMapTools;";
		};
		class btnF6: HSA_cTab_FBCB2_btnF6
		{
			idc = IDC_CTAB_BTNF6;
			tooltip = "$STR_HSA_ctab_core_MapTexturesHint";
			action = "['HSA_cTab_FBCB2_dlg'] call HSA_cTab_fnc_mapType_toggle;";
		};
		class btnF7: HSA_cTab_FBCB2_btnF7
		{
			idc=5;
			action = "['HSA_cTab_FBCB2_dlg'] call HSA_cTab_fnc_centerMapOnPlayerPosition;";
			tooltip = "$STR_HSA_ctab_core_CenterMapHint";
		};
		class hookGrid: HSA_cTab_FBCB2_on_screen_hookGrid {};
		class hookElevation: HSA_cTab_FBCB2_on_screen_hookElevation {};
		class hookDst: HSA_cTab_FBCB2_on_screen_hookDst {};
		class hookDir: HSA_cTab_FBCB2_on_screen_hookDir {};
		//### Secondary Map Pop up	------------------------------------------------------------------------------------------------------
		#include "\z\HSA\addons\ctab\shared\cTab_markerMenu_controls.hpp"

		// ---------- NOTIFICATION ------------
		class notification: HSA_cTab_FBCB2_notification {};
		// ---------- LOADING ------------
		class loadingtxt: HSA_cTab_FBCB2_loadingtxt {};
	};
};
