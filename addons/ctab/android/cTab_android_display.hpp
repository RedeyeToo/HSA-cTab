// cTab - Commander's Tablet with FBCB2 Blue Force Tracking
// Battlefield tablet to access real time intel and blue force tracker.
// By - Riouken
// http://forums.bistudio.com/member.php?64032-Riouken
// You may re-use any of this work as long as you provide credit back to me.

#define GUI_GRID_W	(0.86)
#define GUI_GRID_H	(GUI_GRID_W * 4/3)
#define GUI_GRID_X	(safezoneX - GUI_GRID_W * 0.17)
#define GUI_GRID_Y	(safezoneY + safezoneH * 0.88 - GUI_GRID_H * 0.72)

#define HSA_cTab_android_DLGtoDSP_fctr (1)

#include <\z\HSA\addons\ctab\android\cTab_android_controls.hpp>

#define MENU_sizeEx pxToScreen_H_Value(HSA_cTab_GUI_android_OSD_TEXT_STD_SIZE)
#include "\z\HSA\addons\ctab\shared\cTab_markerMenu_macros.hpp"

class HSA_cTab_Android_dsp {
	idd = 177383;
	duration = 10e10;
	fadeIn = 0;
	fadeOut = 0;
	onLoad = "_this call HSA_cTab_fnc_onIfOpen;";
	objects[] = {};
	class controlsBackground
	{
		class windowsBG: HSA_cTab_android_windowsBG {};
		class screen: HSA_cTab_android_RscMapControl
		{
			onDraw = "nop = _this call HSA_cTabOnDrawbftAndroidDsp;";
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
		class header: HSA_cTab_android_header {};
		class battery: HSA_cTab_android_on_screen_battery {};
		class time: HSA_cTab_android_on_screen_time {};
		class signalStrength: HSA_cTab_android_on_screen_signalStrength {};
		class satellite: HSA_cTab_android_on_screen_satellite {};
		class dirDegree: HSA_cTab_android_on_screen_dirDegree {};
		class grid: HSA_cTab_android_on_screen_grid {};
		class dirOctant: HSA_cTab_android_on_screen_dirOctant {};

		/*
			### Overlays ###
		*/
		// ---------- NOTIFICATION ------------
		class notification: HSA_cTab_android_notification {};
		// ---------- LOADING ------------
		class loadingtxt: HSA_cTab_android_loadingtxt {};
		// ---------- BRIGHTNESS ------------
		class brightness: HSA_cTab_android_brightness {};
		// ---------- BACKGROUND ------------
		class background: HSA_cTab_android_background {};
	};
};
