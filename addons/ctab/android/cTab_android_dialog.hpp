// cTab - Commander's Tablet with FBCB2 Blue Force Tracking
// Battlefield tablet to access real time intel and blue force tracker.
// By - Riouken
// http://forums.bistudio.com/member.php?64032-Riouken
// You may re-use any of this work as long as you provide credit back to me.
#define GUI_GRID_H	(safezoneH * 1.4)
#define GUI_GRID_W	(GUI_GRID_H * 3/4)
#define GUI_GRID_X	(safezoneX + (safezoneW - GUI_GRID_W) / 2)
#define GUI_GRID_Y	(safezoneY + (safezoneH - GUI_GRID_H) / 2)

#define HSA_cTab_android_DLGtoDSP_fctr (0.86 / GUI_GRID_H)

#include <\z\HSA\addons\ctab\android\cTab_android_controls.hpp>

#define MENU_sizeEx pxToScreen_H_Value(27)
#include "\z\HSA\addons\ctab\shared\cTab_markerMenu_macros.hpp"

class HSA_cTab_Android_dlg {
	idd = 177382;
	movingEnable = 1;
	onLoad = "_this call HSA_cTab_fnc_onIfOpen;";
	onUnload = "[] call HSA_cTab_fnc_onIfclose;";
	onKeyDown = "_this call HSA_cTab_fnc_onIfKeyDown;";
	objects[] = {};
	class controlsBackground
	{
		class windowsBG: HSA_cTab_android_windowsBG {};
		class screen: HSA_cTab_android_RscMapControl
		{
			onDraw = "nop = _this call HSA_cTabOnDrawbftAndroid;";
			onMouseButtonDblClick = "_ok = [3300,_this] execVM '\z\HSA\addons\ctab\shared\cTab_markerMenu_load.sqf';";
			onMouseMoving = "HSA_cTabCursorOnMap = _this select 3;HSA_cTabMapCursorPos = _this select 0 ctrlMapScreenToWorld [_this select 1,_this select 2];";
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
		class hookGrid: HSA_cTab_android_on_screen_hookGrid {};
		class hookElevation: HSA_cTab_android_on_screen_hookElevation {};
		class hookDst: HSA_cTab_android_on_screen_hookDst {};
		class hookDir: HSA_cTab_android_on_screen_hookDir {};

		// ---------- MAIN MENU -----------
		class menuContainer: HSA_cTab_RscControlsGroup
		{
			idc = IDC_CTAB_GROUP_MENU;
			x = pxToScreen_X(HSA_cTab_GUI_android_OSD_MENU_X);
			y = pxToScreen_Y(HSA_cTab_GUI_android_OSD_MENU_Y);
			w = pxToScreen_W(HSA_cTab_GUI_android_OSD_MENU_W);
			h = pxToScreen_H(HSA_cTab_GUI_android_OSD_MENU_H);
			class VScrollbar {};
			class HScrollbar {};
			class Scrollbar {};
			class controls
			{
				class menuBackground: HSA_cTab_IGUIBack
				{
					idc=9;
					x = 0;
					y = 0;
					w = pxToScreen_W(HSA_cTab_GUI_android_OSD_MENU_W);
					h = pxToScreen_H(HSA_cTab_GUI_android_OSD_MENU_H);
				};
				class btnTextonoff: HSA_cTab_RscButton
				{
					idc=10;
					text = "$STR_HSA_ctab_core_TextOnOff";
					sizeEx = pxToScreen_H(HSA_cTab_GUI_android_OSD_TEXT_STD_SIZE);
					x = pxToMenu_X(HSA_cTab_GUI_android_OSD_MENU_ELEMENT_X);
					y = pxToMenu_Y(HSA_cTab_GUI_android_OSD_MENU_ELEMENT_Y(1));
					w = pxToScreen_W(HSA_cTab_GUI_android_OSD_MENU_ELEMENT_W);
					h = pxToScreen_H(HSA_cTab_GUI_android_OSD_MENU_ELEMENT_H);
					tooltip = "$STR_HSA_ctab_core_TextOnOffHint";
					action = "['HSA_cTab_Android_dlg'] call HSA_cTab_fnc_iconText_toggle;";
				};
				class btnIcnSizeup: btnTextonoff
				{
					idc=11;
					text = "$STR_HSA_ctab_core_SizeUp";
					y = pxToMenu_Y(HSA_cTab_GUI_android_OSD_MENU_ELEMENT_Y(2));
					tooltip = "$STR_HSA_ctab_core_SizeUpHint";
					action = "call HSA_cTab_fnc_txt_size_inc;";
				};
				class btnIconSizedwn: btnTextonoff
				{
					idc=12;
					text = "$STR_HSA_ctab_core_SizeDown";
					y = pxToMenu_Y(HSA_cTab_GUI_android_OSD_MENU_ELEMENT_Y(3));
					tooltip = "$STR_HSA_ctab_core_SizeDownHint";
					action = "call HSA_cTab_fnc_txt_size_dec;";
				};
				class btnF5: btnTextonoff
				{
					idc=13;
					y = pxToMenu_Y(HSA_cTab_GUI_android_OSD_MENU_ELEMENT_Y(7));
					text = "$STR_HSA_ctab_core_MapTools";
					tooltip = "$STR_HSA_ctab_core_MapToolsHint";
					action = "['HSA_cTab_Android_dlg'] call HSA_cTab_fnc_toggleMapTools;";
				};
				class btnF6: btnTextonoff
				{
					idc=14;
					y = pxToMenu_Y(HSA_cTab_GUI_android_OSD_MENU_ELEMENT_Y(5));
					text = "$STR_HSA_ctab_core_MapTextures";
					tooltip = "$STR_HSA_ctab_core_MapTexturesHint";
					action = "['HSA_cTab_Android_dlg'] call HSA_cTab_fnc_mapType_toggle;";
				};
				class btnF7: btnTextonoff
				{
					idc=15;
					y = pxToMenu_Y(HSA_cTab_GUI_android_OSD_MENU_ELEMENT_Y(6));
					text = "$STR_HSA_ctab_core_CenterMap";
					action = "['HSA_cTab_Android_dlg'] call HSA_cTab_fnc_centerMapOnPlayerPosition;";
					tooltip = "$STR_HSA_ctab_core_CenterMapHint";
				};
			};
		};
		// ---------- MESSAGING READ -----------
		class MESSAGE: HSA_cTab_RscControlsGroup
		{
			idc = IDC_CTAB_GROUP_MESSAGE;
			x = pxToScreen_X(HSA_cTab_GUI_android_SCREEN_CONTENT_X);
			y = pxToScreen_Y(HSA_cTab_GUI_android_SCREEN_CONTENT_Y);
			w = pxToScreen_W(HSA_cTab_GUI_android_SCREEN_CONTENT_W);
			h = pxToScreen_H(HSA_cTab_GUI_android_SCREEN_CONTENT_H);
			class VScrollbar {};
			class HScrollbar {};
			class Scrollbar {};
			class controls
			{
				class msgListbox: HSA_cTab_RscListBox
				{
					idc = IDC_CTAB_MSG_LIST;
					style = LB_MULTI;
					sizeEx = pxToScreen_H(HSA_cTab_GUI_android_OSD_TEXT_STD_SIZE * 0.8);
					x = pxToGroup_X(HSA_cTab_GUI_android_MESSAGE_MESSAGELIST_X);
					y = pxToGroup_Y(HSA_cTab_GUI_android_MESSAGE_MESSAGELIST_Y);
					w = pxToScreen_W(HSA_cTab_GUI_android_MESSAGE_MESSAGELIST_W);
					h = pxToScreen_H(HSA_cTab_GUI_android_MESSAGE_MESSAGELIST_H);
					onLBSelChanged = "_this call HSA_cTab_msg_get_mailTxt;";
				};
				class msgframe: HSA_cTab_RscFrame
				{
					idc=16;
					text = "$STR_HSA_ctab_core_InboxTitle";
					x = pxToGroup_X(HSA_cTab_GUI_android_MESSAGE_MESSAGETEXT_FRAME_X);
					y = pxToGroup_Y(HSA_cTab_GUI_android_MESSAGE_MESSAGETEXT_FRAME_Y);
					w = pxToScreen_W(HSA_cTab_GUI_android_MESSAGE_MESSAGETEXT_FRAME_W);
					h = pxToScreen_H(HSA_cTab_GUI_android_MESSAGE_MESSAGETEXT_FRAME_H);
				};
				class msgTxt: HSA_cTab_RscEdit
				{
					idc = IDC_CTAB_MSG_CONTENT;
					htmlControl = 1;
					style = ST_MULTI;
					lineSpacing = 0.2;
					text = "$STR_HSA_ctab_core_NoMessageSelected";
					sizeEx = pxToScreen_H(HSA_cTab_GUI_android_OSD_TEXT_STD_SIZE);
					x = pxToGroup_X(HSA_cTab_GUI_android_MESSAGE_MESSAGETEXT_X);
					y = pxToGroup_Y(HSA_cTab_GUI_android_MESSAGE_MESSAGETEXT_Y);
					w = pxToScreen_W(HSA_cTab_GUI_android_MESSAGE_MESSAGETEXT_W);
					h = pxToScreen_H(HSA_cTab_GUI_android_MESSAGE_MESSAGETEXT_H);
					canModify = 0;
				};
				class deletebtn: HSA_cTab_RscButton_Danger
				{
					idc = IDC_CTAB_MSG_BTNDELETE;
					text = "$STR_HSA_ctab_core_DeleteMessage";
					tooltip = "$STR_HSA_ctab_core_DeleteMessageHint";
					x = pxToGroup_X(HSA_cTab_GUI_android_MESSAGE_BUTTON_DELETE_X);
					y = pxToGroup_Y(HSA_cTab_GUI_android_MESSAGE_BUTTON_DELETE_Y);
					w = pxToScreen_W(HSA_cTab_GUI_android_MESSAGE_BUTTON_DELETE_W);
					h = pxToScreen_H(HSA_cTab_GUI_android_MESSAGE_BUTTON_H);
					action = "['HSA_cTab_Android_dlg'] call HSA_cTab_fnc_onMsgBtnDelete;";
				};
				class toCompose: HSA_cTab_RscButton
				{
					idc=17;
					text = "$STR_HSA_ctab_core_ComposeMessage";
					tooltip = "$STR_HSA_ctab_core_ComposeMessageHint";
					x = pxToGroup_X(HSA_cTab_GUI_android_MESSAGE_BUTTON_MODE_X);
					y = pxToGroup_Y(HSA_cTab_GUI_android_MESSAGE_BUTTON_MODE_Y);
					w = pxToScreen_W(HSA_cTab_GUI_android_MESSAGE_BUTTON_MODE_W);
					h = pxToScreen_H(HSA_cTab_GUI_android_MESSAGE_BUTTON_H);
					action = "['HSA_cTab_Android_dlg',[['mode','COMPOSE']]] call HSA_cTab_fnc_setSettings;";
				};
			};
		};
		// ---------- MESSAGING COMPOSE -----------
		class COMPOSE: HSA_cTab_RscControlsGroup
		{
			idc = IDC_CTAB_GROUP_COMPOSE;
			x = pxToScreen_X(HSA_cTab_GUI_android_SCREEN_CONTENT_X);
			y = pxToScreen_Y(HSA_cTab_GUI_android_SCREEN_CONTENT_Y);
			w = pxToScreen_W(HSA_cTab_GUI_android_SCREEN_CONTENT_W);
			h = pxToScreen_H(HSA_cTab_GUI_android_SCREEN_CONTENT_H);
			class VScrollbar {};
			class HScrollbar {};
			class Scrollbar {};
			class controls
			{
				class composeFrame: HSA_cTab_RscFrame
				{
					idc=18;
					text = "$STR_HSA_ctab_core_ComposeMessageTitle";
					x = pxToGroup_X(HSA_cTab_GUI_android_MESSAGE_COMPOSE_FRAME_X);
					y = pxToGroup_Y(HSA_cTab_GUI_android_MESSAGE_COMPOSE_FRAME_Y);
					w = pxToScreen_W(HSA_cTab_GUI_android_MESSAGE_COMPOSE_FRAME_W);
					h = pxToScreen_H(HSA_cTab_GUI_android_MESSAGE_COMPOSE_FRAME_H);
				};
				class playerlistbox: HSA_cTab_RscListBox
				{
					idc = IDC_CTAB_MSG_RECIPIENTS;
					style = LB_MULTI;
					sizeEx = pxToScreen_H(HSA_cTab_GUI_android_OSD_TEXT_STD_SIZE * 0.8);
					x = pxToGroup_X(HSA_cTab_GUI_android_MESSAGE_PLAYERLIST_X);
					y = pxToGroup_Y(HSA_cTab_GUI_android_MESSAGE_PLAYERLIST_Y);
					w = pxToScreen_W(HSA_cTab_GUI_android_MESSAGE_PLAYERLIST_W);
					h = pxToScreen_H(HSA_cTab_GUI_android_MESSAGE_PLAYERLIST_H);
				};
				class sendbtn: HSA_cTab_RscButton
				{
					idc = IDC_CTAB_MSG_BTNSEND;
					text = "$STR_HSA_ctab_core_SendMessage";
					x = pxToGroup_X(HSA_cTab_GUI_android_MESSAGE_BUTTON_SEND_X);
					y = pxToGroup_Y(HSA_cTab_GUI_android_MESSAGE_BUTTON_SEND_Y);
					w = pxToScreen_W(HSA_cTab_GUI_android_MESSAGE_BUTTON_SEND_W);
					h = pxToScreen_H(HSA_cTab_GUI_android_MESSAGE_BUTTON_H);
					action = "call HSA_cTab_msg_Send;";
				};
				class edittxtbox: HSA_cTab_RscEdit
				{
					idc = IDC_CTAB_MSG_COMPOSE;
					htmlControl = 1;
					style = ST_MULTI;
					lineSpacing = 0.2;
					text = "";
					sizeEx = pxToScreen_H(HSA_cTab_GUI_android_OSD_TEXT_STD_SIZE);
					x = pxToGroup_X(HSA_cTab_GUI_android_MESSAGE_COMPOSE_TEXT_X);
					y = pxToGroup_Y(HSA_cTab_GUI_android_MESSAGE_COMPOSE_TEXT_Y);
					w = pxToScreen_W(HSA_cTab_GUI_android_MESSAGE_COMPOSE_TEXT_W);
					h = pxToScreen_H(HSA_cTab_GUI_android_MESSAGE_COMPOSE_TEXT_H);
				};
				class toRead: HSA_cTab_RscButton
				{
					idc=19;
					text = "$STR_HSA_ctab_core_ReadMessages";
					tooltip = "$STR_HSA_ctab_core_ReadMessagesHint";
					x = pxToGroup_X(HSA_cTab_GUI_android_MESSAGE_BUTTON_MODE_X);
					y = pxToGroup_Y(HSA_cTab_GUI_android_MESSAGE_BUTTON_MODE_Y);
					w = pxToScreen_W(HSA_cTab_GUI_android_MESSAGE_BUTTON_MODE_W);
					h = pxToScreen_H(HSA_cTab_GUI_android_MESSAGE_BUTTON_H);
					action = "['HSA_cTab_Android_dlg',[['mode','MESSAGE']]] call HSA_cTab_fnc_setSettings;";
				};
				class MedEvacBtn: HSA_cTab_RscButton
				{
					idc = IDC_CTAB_MSG_MEDEVAC;
					text = "$STR_HSA_ctab_messaging_MEDEVAC";
					x = pxToGroup_X(HSA_cTab_GUI_android_MESSAGE_COMPOSE_TEXT_X + HSA_cTab_GUI_android_MESSAGE_BUTTON_SEND_W + HSA_cTab_GUI_android_MESSAGE_MARGIN_INNER);
					y = pxToGroup_Y(HSA_cTab_GUI_android_MESSAGE_BUTTON_SEND_Y);
					w = pxToScreen_W(HSA_cTab_GUI_android_MESSAGE_BUTTON_SEND_W);
					h = pxToScreen_H(HSA_cTab_GUI_android_MESSAGE_BUTTON_H);
					onButtonClick = QUOTE(_this call EFUNC(ctab_messaging,btnShowMedevacTemplate););
				};			
				class TemplatesBtn: HSA_cTab_RscButton
				{
					idc = IDC_CTAB_MSG_TEMPLATES;
					text = "$STR_HSA_ctab_messaging_Templates";
					x = pxToGroup_X(HSA_cTab_GUI_android_MESSAGE_COMPOSE_TEXT_X);
					y = pxToGroup_Y(HSA_cTab_GUI_android_MESSAGE_BUTTON_SEND_Y);
					w = pxToScreen_W(HSA_cTab_GUI_android_MESSAGE_BUTTON_SEND_W);
					h = pxToScreen_H(HSA_cTab_GUI_android_MESSAGE_BUTTON_H);
					onButtonClick = QUOTE(_this call EFUNC(ctab_messaging,btnShowTemplates););
				};
			};
		};

		/*
			### Overlays ###
		*/
		// ---------- NOTIFICATION ------------
		class notification: HSA_cTab_android_notification {};
		// ---------- LOADING ------------
		class loadingtxt: HSA_cTab_android_loadingtxt {};
		// ---------- BRIGHTNESS ------------
		class brightness: HSA_cTab_android_brightness {};
		// ---------- USER MARKERS ------------
		#include "\z\HSA\addons\ctab\shared\cTab_markerMenu_controls.hpp"
		// ---------- BACKGROUND ------------
		class background: HSA_cTab_android_background {};
		// ---------- MOVING HANDLEs ------------
		class movingHandle_T: HSA_cTab_android_movingHandle_T{};
		class movingHandle_B: HSA_cTab_android_movingHandle_B{};
		class movingHandle_L: HSA_cTab_android_movingHandle_L{};
		class movingHandle_R: HSA_cTab_android_movingHandle_R{};

		/*
			### PHYSICAL BUTTONS ###
		*/
		class btnMenu: HSA_cTab_android_btnMenu
		{
			idc = IDC_CTAB_BTNFN;
			action = "['HSA_cTab_Android_dlg'] call HSA_cTab_fnc_showMenu_toggle;";
			tooltip = "$STR_HSA_ctab_core_MapOptionsHint";
		};
		class btnPower: HSA_cTab_android_btnPower
		{
			idc = IDC_CTAB_BTNOFF;
			action = "closeDialog 0;";
			tooltip = "$STR_HSA_ctab_core_CloseInterfaceHint";
		};
		class btnHome: HSA_cTab_android_btnHome
		{
			idc = IDC_CTAB_BTNF1;
			action = "['HSA_cTab_Android_dlg'] call HSA_cTab_fnc_mode_toggle;";
			tooltip = "$STR_HSA_ctab_core_HomeAndroidHint";
		};
	};
};
