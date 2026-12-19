#define GUI_MARGIN_X	(0.05)
#define GUI_MARGIN_Y	(0.2)
#define GUI_TAD_W	(0.86)
#define GUI_TAD_H	(0.86)

#define HSA_cTab_TAD_DLGtoDSP_fctr (1)

#define GUI_GRID_X	(safeZoneX + GUI_MARGIN_X * 3/4)
#define GUI_GRID_Y	(safeZoneY + safeZoneH - GUI_TAD_H - GUI_MARGIN_Y)
#define GUI_GRID_W	(GUI_TAD_W * 3/4)
#define GUI_GRID_H	(GUI_TAD_H)

#include <cTab_TAD_controls.hpp>

class HSA_cTab_TAD_dsp
{
	idd = 1775134;
	movingEnable = 1;
	duration = 10e10;
	fadeIn = 0;
	fadeOut = 0;
	onLoad = "_this call HSA_cTab_fnc_onIfOpen;";
	class controlsBackground
	{
		class mapBackground: HSA_cTab_TAD_Map_Background {};
		class screen: HSA_cTab_TAD_RscMapControl
		{
			idc = IDC_CTAB_SCREEN;
			onDraw = "nop = _this call HSA_cTabOnDrawbftTAD;";
			// set initial map scale
			scaleDefault = "missionNamespace getVariable 'HSA_cTabMapScale'";
			// hide grid lines
			colorGrid[] = {0.1,0.1,0.1,0};
			colorGridMap[] = {0.1,0.1,0.1,0};
		};
		class screenTopo: screen
		{
			idc = IDC_CTAB_SCREEN_TOPO;
			maxSatelliteAlpha = 0;
		};
		class screenBlack: HSA_cTab_TAD_RscMapControl_BLACK
		{
			idc = IDC_CTAB_SCREEN_BLACK;
			onDraw = "nop = _this call HSA_cTabOnDrawbftTAD;";
			// set initial map scale
			scaleDefault = "missionNamespace getVariable 'HSA_cTabMapScale'";
			// hide grid lines
			colorGrid[] = {0.1,0.1,0.1,0};
			colorGridMap[] = {0.1,0.1,0.1,0};
		};
		class screenAir: HSA_cTab_TAD_RscMapControl_AIR
		{
			idc = IDC_CTAB_SCREEN_AIR;
			onDraw = "nop = _this call HSA_cTabOnDrawbftTAD;";
			// set initial map scale
			scaleDefault = "missionNamespace getVariable 'HSA_cTabMapScale'";
		};
	};

	class controls
	{
		/*
			### OSD GUI controls ###
		*/
		class navModeOrScale: HSA_cTab_TAD_OSD_navModeOrScale
		{
			x = pxToScreen_X(HSA_cTab_GUI_TAD_OSD_EDGE_R - HSA_cTab_GUI_TAD_OSD_ELEMENT_MODE_W * 2);
			w = pxToScreen_W(HSA_cTab_GUI_TAD_OSD_ELEMENT_MODE_W * 2);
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
		// ---------- BACKGROUND ------------
		class background: HSA_cTab_TAD_background {};
	};
};