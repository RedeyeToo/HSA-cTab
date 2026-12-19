#define GUI_MARGIN_X	(-0.05)
#define GUI_MARGIN_Y	(0.2)
#define GUI_microDAGR_W	(0.86)
#define GUI_microDAGR_H	(0.86)

#define HSA_cTab_microDAGR_DLGtoDSP_fctr (1)

#define GUI_GRID_X	(safeZoneX + GUI_MARGIN_X * 3/4)
#define GUI_GRID_Y	(safeZoneY + safeZoneH - GUI_microDAGR_H - GUI_MARGIN_Y)
#define GUI_GRID_W	(GUI_microDAGR_W * 3/4)
#define GUI_GRID_H	(GUI_microDAGR_H)

#include <cTab_microDAGR_controls.hpp>

class HSA_cTab_microDAGR_dsp
{
	idd = 1776135;
	movingEnable = 1;
	duration = 10e10;
	fadeIn = 0;
	fadeOut = 0;
	onLoad = "_this call HSA_cTab_fnc_onIfOpen;";
	class controlsBackground
	{
		class screen: HSA_cTab_microDAGR_RscMapControl
		{
			onDraw = "nop = _this call HSA_cTabOnDrawbftmicroDAGRdsp;";
			// set initial map scale
			scaleDefault = "missionNamespace getVariable 'HSA_cTabMapScale'";
		};
		class screenTopo: screen
		{
			idc = IDC_CTAB_SCREEN_TOPO;
			maxSatelliteAlpha = 0;
		};
	};

	class controls
	{
		/*
			### OSD GUI controls ###
		*/
		class header: HSA_cTab_microDAGR_header {};
		class footer: HSA_cTab_microDAGR_footer {};
		class battery: HSA_cTab_microDAGR_on_screen_battery {};
		class time: HSA_cTab_microDAGR_on_screen_time {};
		class signalStrength: HSA_cTab_microDAGR_on_screen_signalStrength {};
		class satellite: HSA_cTab_microDAGR_on_screen_satellite {};
		class dirDegree: HSA_cTab_microDAGR_on_screen_dirDegree {};
		class grid: HSA_cTab_microDAGR_on_screen_grid {};
		class dirOctant: HSA_cTab_microDAGR_on_screen_dirOctant {};

		/*
			### Overlays ###
		*/
		// ---------- LOADING ------------
		class loadingtxt: HSA_cTab_microDAGR_loadingtxt {};
		// ---------- BRIGHTNESS ------------
		class brightness: HSA_cTab_microDAGR_brightness {};
		// ---------- BACKGROUND ------------
		class background: HSA_cTab_microDAGR_background {};
	};
};
