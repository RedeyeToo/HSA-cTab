// Background definition
#define GUI_GRID_PX_W 2048 // width in pixels
#define GUI_GRID_PX_H 2048 // hight in pixels

// Base macros to convert pixel space to screen space
#define pxToScreen_X(PIXEL) QUOTE((PIXEL) / GUI_GRID_PX_W * GUI_GRID_W + GUI_GRID_X)
#define pxToScreen_Y(PIXEL) QUOTE((PIXEL) / GUI_GRID_PX_H * GUI_GRID_H + GUI_GRID_Y)
#define pxToScreen_W(PIXEL) QUOTE((PIXEL) / GUI_GRID_PX_W * GUI_GRID_W)
#define pxToScreen_H_Value(PIXEL) (PIXEL) / GUI_GRID_PX_H * GUI_GRID_H
#define pxToScreen_H(PIXEL) QUOTE(pxToScreen_H_Value(PIXEL))

// Map position within background, pixel based
#define HSA_cTab_GUI_tablet_MAP_X (257)
#define HSA_cTab_GUI_tablet_MAP_Y (491)
#define HSA_cTab_GUI_tablet_MAP_W (1341)
#define HSA_cTab_GUI_tablet_MAP_H (993)

// Height of header and footer OSD elements
#define HSA_cTab_GUI_tablet_OSD_HEADER_H (42)
#define HSA_cTab_GUI_tablet_OSD_FOOTER_H (0)

// Screen content (the stuff that changes, so map area - header and footer)
#define HSA_cTab_GUI_tablet_SCREEN_CONTENT_X (HSA_cTab_GUI_tablet_MAP_X)
#define HSA_cTab_GUI_tablet_SCREEN_CONTENT_Y (HSA_cTab_GUI_tablet_MAP_Y + HSA_cTab_GUI_tablet_OSD_HEADER_H)
#define HSA_cTab_GUI_tablet_SCREEN_CONTENT_W (HSA_cTab_GUI_tablet_MAP_W)
#define HSA_cTab_GUI_tablet_SCREEN_CONTENT_H (HSA_cTab_GUI_tablet_MAP_H - HSA_cTab_GUI_tablet_OSD_HEADER_H - HSA_cTab_GUI_tablet_OSD_FOOTER_H)

// Base macros to convert pixel space to screen space, but for groups (same size as map)
#define pxToGroup_X(PIXEL) QUOTE(((PIXEL) - HSA_cTab_GUI_tablet_SCREEN_CONTENT_X) / GUI_GRID_PX_W * GUI_GRID_W)
#define pxToGroup_Y(PIXEL) QUOTE(((PIXEL) - HSA_cTab_GUI_tablet_SCREEN_CONTENT_Y) / GUI_GRID_PX_H * GUI_GRID_H)

// Task bar absolute size, pixel based (from source)
#define HSA_cTab_GUI_tablet_TASKBAR_PX_W (1335)
#define HSA_cTab_GUI_tablet_TASKBAR_PX_H (50)

// Translate task bar size to pixel based size in background
#define HSA_cTab_GUI_tablet_TASKBAR_W (HSA_cTab_GUI_tablet_MAP_W)
#define HSA_cTab_GUI_tablet_TASKBAR_H (HSA_cTab_GUI_tablet_TASKBAR_W / HSA_cTab_GUI_tablet_TASKBAR_PX_W * HSA_cTab_GUI_tablet_TASKBAR_PX_H)

// Set task bar position at the bottom of the screen area
#define HSA_cTab_GUI_tablet_TASKBAR_X (HSA_cTab_GUI_tablet_MAP_X)
#define HSA_cTab_GUI_tablet_TASKBAR_Y (HSA_cTab_GUI_tablet_MAP_Y + HSA_cTab_GUI_tablet_MAP_H - HSA_cTab_GUI_tablet_TASKBAR_H)

// Window background (application windows) absolute size, pixel based (from source)
#define HSA_cTab_GUI_tablet_WINDOW_BACK_PX_W (560)
#define HSA_cTab_GUI_tablet_WINDOW_BACK_PX_H (408)

// Window content (application windows) position within window background, pixel based
#define HSA_cTab_GUI_tablet_WINDOW_CONTENT_PX_X (1)
#define HSA_cTab_GUI_tablet_WINDOW_CONTENT_PX_Y (38)
#define HSA_cTab_GUI_tablet_WINDOW_CONTENT_PX_W (558)
#define HSA_cTab_GUI_tablet_WINDOW_CONTENT_PX_H (369)

// Translate window background size to pixel based position in background (heith is 49 % of tablet screen height)
#define HSA_cTab_GUI_tablet_WINDOW_BACK_H ((HSA_cTab_GUI_tablet_SCREEN_CONTENT_H - HSA_cTab_GUI_tablet_TASKBAR_H) * 0.49)
#define HSA_cTab_GUI_tablet_WINDOW_BACK_W (HSA_cTab_GUI_tablet_WINDOW_BACK_PX_W / HSA_cTab_GUI_tablet_WINDOW_BACK_PX_H * HSA_cTab_GUI_tablet_WINDOW_BACK_H)

// Translate window content size to pixel based position in background
#define HSA_cTab_GUI_tablet_WINDOW_CONTENT_W (HSA_cTab_GUI_tablet_WINDOW_CONTENT_PX_W / HSA_cTab_GUI_tablet_WINDOW_BACK_PX_W * HSA_cTab_GUI_tablet_WINDOW_BACK_W)
#define HSA_cTab_GUI_tablet_WINDOW_CONTENT_H (HSA_cTab_GUI_tablet_WINDOW_CONTENT_PX_H / HSA_cTab_GUI_tablet_WINDOW_BACK_PX_H * HSA_cTab_GUI_tablet_WINDOW_BACK_H)

// Translate window content offsets (from edges of window background) to pixel based positions in background
#define HSA_cTab_GUI_tablet_WINDOW_CONTENT_OFFSET_X (HSA_cTab_GUI_tablet_WINDOW_CONTENT_PX_X / HSA_cTab_GUI_tablet_WINDOW_BACK_PX_W * HSA_cTab_GUI_tablet_WINDOW_BACK_W)
#define HSA_cTab_GUI_tablet_WINDOW_CONTENT_OFFSET_Y (HSA_cTab_GUI_tablet_WINDOW_CONTENT_PX_Y / HSA_cTab_GUI_tablet_WINDOW_BACK_PX_H * HSA_cTab_GUI_tablet_WINDOW_BACK_H)

// Distribute window backgrounds evenly on the available screen space for 2x2 windows
#define HSA_cTab_GUI_tablet_WINDOW_BACK_L_X (HSA_cTab_GUI_tablet_SCREEN_CONTENT_X + (HSA_cTab_GUI_tablet_SCREEN_CONTENT_W - 2 * HSA_cTab_GUI_tablet_WINDOW_BACK_W) / 3)
#define HSA_cTab_GUI_tablet_WINDOW_BACK_R_X (HSA_cTab_GUI_tablet_SCREEN_CONTENT_X + HSA_cTab_GUI_tablet_WINDOW_BACK_W + (HSA_cTab_GUI_tablet_SCREEN_CONTENT_W - 2 * HSA_cTab_GUI_tablet_WINDOW_BACK_W) / 3 * 2)
#define HSA_cTab_GUI_tablet_WINDOW_BACK_T_Y (HSA_cTab_GUI_tablet_SCREEN_CONTENT_Y + (HSA_cTab_GUI_tablet_SCREEN_CONTENT_H - HSA_cTab_GUI_tablet_TASKBAR_H - 2 * HSA_cTab_GUI_tablet_WINDOW_BACK_H) / 3)
#define HSA_cTab_GUI_tablet_WINDOW_BACK_B_Y (HSA_cTab_GUI_tablet_SCREEN_CONTENT_Y + HSA_cTab_GUI_tablet_WINDOW_BACK_H + (HSA_cTab_GUI_tablet_SCREEN_CONTENT_H - HSA_cTab_GUI_tablet_TASKBAR_H - 2 * HSA_cTab_GUI_tablet_WINDOW_BACK_H) / 3 * 2)

// Place window content within window background
#define HSA_cTab_GUI_tablet_WINDOW_CONTENT_L_X (HSA_cTab_GUI_tablet_WINDOW_BACK_L_X + HSA_cTab_GUI_tablet_WINDOW_CONTENT_OFFSET_X)
#define HSA_cTab_GUI_tablet_WINDOW_CONTENT_R_X (HSA_cTab_GUI_tablet_WINDOW_BACK_R_X + HSA_cTab_GUI_tablet_WINDOW_CONTENT_OFFSET_X)
#define HSA_cTab_GUI_tablet_WINDOW_CONTENT_T_Y (HSA_cTab_GUI_tablet_WINDOW_BACK_T_Y + HSA_cTab_GUI_tablet_WINDOW_CONTENT_OFFSET_Y)
#define HSA_cTab_GUI_tablet_WINDOW_CONTENT_B_Y (HSA_cTab_GUI_tablet_WINDOW_BACK_B_Y + HSA_cTab_GUI_tablet_WINDOW_CONTENT_OFFSET_Y)

// Desktop icon size and offset from tablet screen edge in pixels
#define HSA_cTab_GUI_tablet_DESKTOP_ICON_OFFSET_X (25)
#define HSA_cTab_GUI_tablet_DESKTOP_ICON_OFFSET_Y (25)
#define HSA_cTab_GUI_tablet_DESKTOP_ICON_W (100)
#define HSA_cTab_GUI_tablet_DESKTOP_ICON_H (100)

// Message element positions in pixels
#define HSA_cTab_GUI_tablet_MESSAGE_MARGIN_OUTER (20)
#define HSA_cTab_GUI_tablet_MESSAGE_MARGIN_INNER (10)

#define HSA_cTab_GUI_tablet_MESSAGE_BUTTON_W (200)
#define HSA_cTab_GUI_tablet_MESSAGE_BUTTON_H (50)

#define HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_FRAME_X (HSA_cTab_GUI_tablet_SCREEN_CONTENT_X + HSA_cTab_GUI_tablet_MESSAGE_MARGIN_OUTER)
#define HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_FRAME_Y (HSA_cTab_GUI_tablet_SCREEN_CONTENT_Y + HSA_cTab_GUI_tablet_MESSAGE_MARGIN_INNER)
#define HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_FRAME_W (HSA_cTab_GUI_tablet_SCREEN_CONTENT_W - HSA_cTab_GUI_tablet_MESSAGE_MARGIN_OUTER * 2)
#define HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_FRAME_H ((HSA_cTab_GUI_tablet_SCREEN_CONTENT_H - HSA_cTab_GUI_tablet_TASKBAR_H - HSA_cTab_GUI_tablet_MESSAGE_MARGIN_INNER * 3) / 2)

#define HSA_cTab_GUI_tablet_MESSAGE_MESSAGELIST_X (HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_FRAME_X + HSA_cTab_GUI_tablet_MESSAGE_MARGIN_INNER)
#define HSA_cTab_GUI_tablet_MESSAGE_MESSAGELIST_Y (HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_FRAME_Y + HSA_cTab_GUI_tablet_MESSAGE_MARGIN_OUTER)
#define HSA_cTab_GUI_tablet_MESSAGE_MESSAGELIST_W ((HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_FRAME_W - HSA_cTab_GUI_tablet_MESSAGE_MARGIN_INNER * 3) / 3)
#define HSA_cTab_GUI_tablet_MESSAGE_MESSAGELIST_H (HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_FRAME_H - HSA_cTab_GUI_tablet_MESSAGE_MARGIN_INNER - HSA_cTab_GUI_tablet_MESSAGE_MARGIN_OUTER)

#define HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_X (HSA_cTab_GUI_tablet_MESSAGE_MESSAGELIST_X + HSA_cTab_GUI_tablet_MESSAGE_MESSAGELIST_W + HSA_cTab_GUI_tablet_MESSAGE_MARGIN_INNER)
#define HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_Y (HSA_cTab_GUI_tablet_MESSAGE_MESSAGELIST_Y)
#define HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_W (HSA_cTab_GUI_tablet_MESSAGE_MESSAGELIST_W * 2)
#define HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_H (HSA_cTab_GUI_tablet_MESSAGE_MESSAGELIST_H - HSA_cTab_GUI_tablet_MESSAGE_MARGIN_INNER - HSA_cTab_GUI_tablet_MESSAGE_BUTTON_H)

#define HSA_cTab_GUI_tablet_MESSAGE_COMPOSE_FRAME_X (HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_FRAME_X)
#define HSA_cTab_GUI_tablet_MESSAGE_COMPOSE_FRAME_Y (HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_FRAME_Y + HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_FRAME_H + HSA_cTab_GUI_tablet_MESSAGE_MARGIN_INNER)
#define HSA_cTab_GUI_tablet_MESSAGE_COMPOSE_FRAME_W (HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_FRAME_W)
#define HSA_cTab_GUI_tablet_MESSAGE_COMPOSE_FRAME_H (HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_FRAME_H)

#define HSA_cTab_GUI_tablet_MESSAGE_PLAYERLIST_X (HSA_cTab_GUI_tablet_MESSAGE_MESSAGELIST_X)
#define HSA_cTab_GUI_tablet_MESSAGE_PLAYERLIST_Y (HSA_cTab_GUI_tablet_MESSAGE_COMPOSE_FRAME_Y + HSA_cTab_GUI_tablet_MESSAGE_MARGIN_OUTER)
#define HSA_cTab_GUI_tablet_MESSAGE_PLAYERLIST_W (HSA_cTab_GUI_tablet_MESSAGE_MESSAGELIST_W)
#define HSA_cTab_GUI_tablet_MESSAGE_PLAYERLIST_H (HSA_cTab_GUI_tablet_MESSAGE_MESSAGELIST_H)

#define HSA_cTab_GUI_tablet_MESSAGE_COMPOSE_TEXT_X (HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_X)
#define HSA_cTab_GUI_tablet_MESSAGE_COMPOSE_TEXT_Y (HSA_cTab_GUI_tablet_MESSAGE_PLAYERLIST_Y)
#define HSA_cTab_GUI_tablet_MESSAGE_COMPOSE_TEXT_W (HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_W)
#define HSA_cTab_GUI_tablet_MESSAGE_COMPOSE_TEXT_H (HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_H)

#define HSA_cTab_GUI_tablet_MESSAGE_BUTTON_SEND_X (HSA_cTab_GUI_tablet_MESSAGE_COMPOSE_FRAME_X + HSA_cTab_GUI_tablet_MESSAGE_COMPOSE_FRAME_W - HSA_cTab_GUI_tablet_MESSAGE_MARGIN_INNER - HSA_cTab_GUI_tablet_MESSAGE_BUTTON_W)
#define HSA_cTab_GUI_tablet_MESSAGE_BUTTON_SEND_Y (HSA_cTab_GUI_tablet_MESSAGE_COMPOSE_TEXT_Y + HSA_cTab_GUI_tablet_MESSAGE_COMPOSE_TEXT_H + HSA_cTab_GUI_tablet_MESSAGE_MARGIN_INNER)

#define HSA_cTab_GUI_tablet_MESSAGE_BUTTON_DELETE_X (HSA_cTab_GUI_tablet_MESSAGE_BUTTON_SEND_X)
#define HSA_cTab_GUI_tablet_MESSAGE_BUTTON_DELETE_Y (HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_Y + HSA_cTab_GUI_tablet_MESSAGE_MESSAGETEXT_H + HSA_cTab_GUI_tablet_MESSAGE_MARGIN_INNER)

// On-screen edge positions (left, right, top, bottom)
#define HSA_cTab_GUI_tablet_OSD_MARGIN (10)
#define HSA_cTab_GUI_tablet_OSD_EDGE_L (HSA_cTab_GUI_tablet_OSD_MARGIN + HSA_cTab_GUI_tablet_SCREEN_CONTENT_X)
#define HSA_cTab_GUI_tablet_OSD_EDGE_R (-HSA_cTab_GUI_tablet_OSD_MARGIN + HSA_cTab_GUI_tablet_SCREEN_CONTENT_X + HSA_cTab_GUI_tablet_SCREEN_CONTENT_W)
#define HSA_cTab_GUI_tablet_OSD_EDGE_T (HSA_cTab_GUI_tablet_OSD_MARGIN + HSA_cTab_GUI_tablet_SCREEN_CONTENT_Y)
#define HSA_cTab_GUI_tablet_OSD_EDGE_B (-HSA_cTab_GUI_tablet_OSD_FOOTER_H + HSA_cTab_GUI_tablet_MAP_Y + HSA_cTab_GUI_tablet_MAP_H)

// On-screen element base width and height
#define HSA_cTab_GUI_tablet_OSD_ELEMENT_STD_W ((HSA_cTab_GUI_tablet_SCREEN_CONTENT_W - HSA_cTab_GUI_tablet_OSD_MARGIN * 8) / 7)
#define HSA_cTab_GUI_tablet_OSD_ELEMENT_STD_H (HSA_cTab_GUI_tablet_OSD_HEADER_H - HSA_cTab_GUI_tablet_OSD_MARGIN)

// On-screen element X-coord for left, center and right elements
#define HSA_cTab_GUI_tablet_OSD_LEFT_X (HSA_cTab_GUI_tablet_OSD_EDGE_L)
#define HSA_cTab_GUI_tablet_OSD_CENTER_X (HSA_cTab_GUI_tablet_OSD_EDGE_L + HSA_cTab_GUI_tablet_OSD_MARGIN + HSA_cTab_GUI_tablet_OSD_ELEMENT_STD_W)
#define HSA_cTab_GUI_tablet_OSD_RIGHT_X (HSA_cTab_GUI_tablet_OSD_EDGE_R - HSA_cTab_GUI_tablet_OSD_ELEMENT_STD_W)

// On-screen element X-coord for left, center and right elements
#define HSA_cTab_GUI_tablet_OSD_X(ITEM) (HSA_cTab_GUI_tablet_OSD_EDGE_L + (HSA_cTab_GUI_tablet_OSD_MARGIN + HSA_cTab_GUI_tablet_OSD_ELEMENT_STD_W) * (ITEM - 1))

// On-screen text sizes, hight in pixels
// Standard text elements
#define HSA_cTab_GUI_tablet_OSD_TEXT_STD_SIZE (27)
#define HSA_cTab_GUI_tablet_OSD_ICON_STD_SIZE (35)

// On-screen map centre cursor
#define HSA_cTab_GUI_tablet_CURSOR (32)

class HSA_cTab_RscText_Tablet: HSA_cTab_RscText
{
	style = ST_CENTER;
	w = pxToScreen_W(HSA_cTab_GUI_tablet_OSD_ELEMENT_STD_W);
	h = pxToScreen_H(HSA_cTab_GUI_tablet_OSD_ELEMENT_STD_H);
	font = QUOTE(GUI_FONT_MONO);
	colorText[] = COLOR_WHITE;
	sizeEx = pxToScreen_H(HSA_cTab_GUI_tablet_OSD_TEXT_STD_SIZE);
	colorBackground[] = COLOR_TRANSPARENT;
	shadow = 0;
};
class HSA_cTab_RscListBox_Tablet: HSA_cTab_RscListBox
{
	sizeEx = pxToScreen_H(HSA_cTab_GUI_tablet_OSD_TEXT_STD_SIZE * 1.2);
};
class HSA_cTab_RscEdit_Tablet: HSA_cTab_RscEdit
{
	sizeEx = pxToScreen_H(HSA_cTab_GUI_tablet_OSD_TEXT_STD_SIZE * 1.2);
};
class HSA_cTab_RscButton_Tablet: HSA_cTab_RscButton
{
	font = QUOTE(GUI_FONT_MONO);
	sizeEx = pxToScreen_H(HSA_cTab_GUI_tablet_OSD_TEXT_STD_SIZE);
};
class HSA_cTab_RscButton_Tablet_Danger: HSA_cTab_RscButton_Danger
{
	font = QUOTE(GUI_FONT_MONO);
	sizeEx = pxToScreen_H(HSA_cTab_GUI_tablet_OSD_TEXT_STD_SIZE);
};
class HSA_cTab_Tablet_background: HSA_cTab_RscPicture
{
	idc = IDC_CTAB_BACKGROUND;
	text = "";
	x = QUOTE(GUI_GRID_X);
	y = QUOTE(GUI_GRID_Y);
	w = QUOTE(GUI_GRID_W);
	h = QUOTE(GUI_GRID_H);
};
class HSA_cTab_tablet_header: HSA_cTab_RscPicture
{
	idc=1;
	text = "#(argb,8,8,3)color(0,0,0,1)";
	x = pxToScreen_X(HSA_cTab_GUI_tablet_MAP_X);
	y = pxToScreen_Y(HSA_cTab_GUI_tablet_MAP_Y);
	w = pxToScreen_W(HSA_cTab_GUI_tablet_MAP_W);
	h = pxToScreen_H(HSA_cTab_GUI_tablet_OSD_HEADER_H);
};
class HSA_cTab_Tablet_OSD_battery: HSA_cTab_RscPicture
{
	idc=2;
	text = "\z\HSA\addons\ctab\img\icon_battery_ca.paa";
	x = pxToScreen_X(HSA_cTab_GUI_tablet_OSD_X(1));
	y = pxToScreen_Y(HSA_cTab_GUI_tablet_MAP_Y + (HSA_cTab_GUI_tablet_OSD_HEADER_H - HSA_cTab_GUI_tablet_OSD_ICON_STD_SIZE) / 2);
	w = pxToScreen_W(HSA_cTab_GUI_tablet_OSD_ICON_STD_SIZE);
	h = pxToScreen_H(HSA_cTab_GUI_tablet_OSD_ICON_STD_SIZE);
	colorText[] = COLOR_WHITE;
};
class HSA_cTab_Tablet_OSD_time: HSA_cTab_RscText_Tablet
{
	idc = IDC_CTAB_OSD_TIME;
	style = ST_CENTER;
	x = pxToScreen_X(HSA_cTab_GUI_tablet_OSD_X(4));
	y = pxToScreen_Y(HSA_cTab_GUI_tablet_MAP_Y + (HSA_cTab_GUI_tablet_OSD_HEADER_H - HSA_cTab_GUI_tablet_OSD_TEXT_STD_SIZE) / 2);
};
class HSA_cTab_Tablet_OSD_signalStrength: HSA_cTab_Tablet_OSD_battery
{
	idc=3;
	text = "\z\HSA\addons\ctab\img\icon_signalStrength_ca.paa";
	x = pxToScreen_X(HSA_cTab_GUI_tablet_OSD_X(7) + HSA_cTab_GUI_tablet_OSD_ELEMENT_STD_W - HSA_cTab_GUI_tablet_OSD_ICON_STD_SIZE * 2);
	colorText[] = COLOR_WHITE;
};
class HSA_cTab_Tablet_OSD_satellite: HSA_cTab_Tablet_OSD_battery
{
	idc=4;
	text = "\a3\ui_f\data\map\Diary\signal_ca.paa";
	x = pxToScreen_X(HSA_cTab_GUI_tablet_OSD_X(7) + HSA_cTab_GUI_tablet_OSD_ELEMENT_STD_W - HSA_cTab_GUI_tablet_OSD_ICON_STD_SIZE);
	colorText[] = COLOR_WHITE;
};
class HSA_cTab_Tablet_OSD_dirDegree: HSA_cTab_Tablet_OSD_time
{
	idc = IDC_CTAB_OSD_DIR_DEGREE;
	style = ST_RIGHT;
	x = pxToScreen_X(HSA_cTab_GUI_tablet_OSD_X(2));
};
class HSA_cTab_Tablet_OSD_grid: HSA_cTab_Tablet_OSD_dirDegree
{
	idc = IDC_CTAB_OSD_GRID;
	style = ST_RIGHT;
	x = pxToScreen_X(HSA_cTab_GUI_tablet_OSD_X(6));
};
class HSA_cTab_Tablet_OSD_dirOctant: HSA_cTab_Tablet_OSD_dirDegree
{
	idc = IDC_CTAB_OSD_DIR_OCTANT;
	style = ST_RIGHT;
	x = pxToScreen_X(HSA_cTab_GUI_tablet_OSD_X(1));
};
class HSA_cTab_Tablet_window_back_TL: HSA_cTab_RscPicture
{
	text = "\z\HSA\addons\ctab\img\window_co.paa";
	x = pxToScreen_X(HSA_cTab_GUI_tablet_WINDOW_BACK_L_X);
	y = pxToScreen_Y(HSA_cTab_GUI_tablet_WINDOW_BACK_T_Y);
	w = pxToScreen_W(HSA_cTab_GUI_tablet_WINDOW_BACK_W);
	h = pxToScreen_H(HSA_cTab_GUI_tablet_WINDOW_BACK_H);
};
class HSA_cTab_Tablet_window_back_BL: HSA_cTab_Tablet_window_back_TL
{
	y = pxToScreen_Y(HSA_cTab_GUI_tablet_WINDOW_BACK_B_Y);
};
class HSA_cTab_Tablet_window_back_TR: HSA_cTab_Tablet_window_back_TL
{
	x = pxToScreen_X(HSA_cTab_GUI_tablet_WINDOW_BACK_R_X);
};
class HSA_cTab_Tablet_window_back_BR: HSA_cTab_Tablet_window_back_TR
{
	y = pxToScreen_Y(HSA_cTab_GUI_tablet_WINDOW_BACK_B_Y);
};
class HSA_cTab_RscText_WindowTitle: HSA_cTab_RscText_Tablet
{
	style = ST_LEFT;
	w = pxToScreen_W(HSA_cTab_GUI_tablet_WINDOW_BACK_W);
	h = pxToScreen_H(HSA_cTab_GUI_tablet_WINDOW_CONTENT_OFFSET_Y);
	font = QUOTE(GUI_FONT_NORMAL);
	colorText[] = {0.84,0.67,0.16,1};
};
class HSA_cTab_Tablet_btnF1: HSA_cTab_RscButtonInv
{
	x = pxToScreen_X(506);
	y = pxToScreen_Y(1545);
	w = pxToScreen_W(52);
	h = pxToScreen_H(52);
};
class HSA_cTab_Tablet_btnF2: HSA_cTab_Tablet_btnF1
{
	x = pxToScreen_X(569);
};
class HSA_cTab_Tablet_btnF3: HSA_cTab_Tablet_btnF1
{
	x = pxToScreen_X(639);
};
class HSA_cTab_Tablet_btnF4: HSA_cTab_Tablet_btnF1
{
	x = pxToScreen_X(703);
};
class HSA_cTab_Tablet_btnF5: HSA_cTab_Tablet_btnF1
{
	x = pxToScreen_X(768);
};
class HSA_cTab_Tablet_btnF6: HSA_cTab_Tablet_btnF1
{
	x = pxToScreen_X(833);
};
class HSA_cTab_Tablet_btnFn: HSA_cTab_Tablet_btnF1
{
	x = pxToScreen_X(970);
};
class HSA_cTab_Tablet_btnPower: HSA_cTab_Tablet_btnFn
{
	x = pxToScreen_X(1034);
};
class HSA_cTab_Tablet_btnBrtDn: HSA_cTab_Tablet_btnFn
{
	x = pxToScreen_X(1100);
};
class HSA_cTab_Tablet_btnBrtUp: HSA_cTab_Tablet_btnFn
{
	x = pxToScreen_X(1163);
};
class HSA_cTab_Tablet_btnTrackpad: HSA_cTab_Tablet_btnFn
{
	x = pxToScreen_X(1262);
	y = pxToScreen_Y(1550);
	w = pxToScreen_W(48);
	h = pxToScreen_H(43);
};
class HSA_cTab_Tablet_btnMouse: HSA_cTab_Tablet_btnFn
{
	x = pxToScreen_X(1401);
	w = pxToScreen_W(91);
};
class HSA_cTab_Tablet_btnHome: HSA_cTab_Tablet_btnMouse
{
	x = pxToScreen_X(897);
	y = pxToScreen_Y(1534);
	w = pxToScreen_W(61);
	h = pxToScreen_H(49);
};
class HSA_cTab_Tablet_OSD_hookGrid: HSA_cTab_RscText_Tablet
{
	idc = IDC_CTAB_OSD_HOOK_GRID;
	style = ST_CENTER;
	x = pxToScreen_X(HSA_cTab_GUI_tablet_OSD_RIGHT_X);
	y = pxToScreen_Y(HSA_cTab_GUI_tablet_OSD_EDGE_B - HSA_cTab_GUI_tablet_OSD_MARGIN - HSA_cTab_GUI_tablet_OSD_ELEMENT_STD_H * 4);
	colorText[] = {1,1,1,0.75};
	colorBackground[] = {0,0,0,0.75};
};
class HSA_cTab_Tablet_OSD_hookElevation: HSA_cTab_Tablet_OSD_hookGrid
{
	idc = IDC_CTAB_OSD_HOOK_ELEVATION;
	y = pxToScreen_Y(HSA_cTab_GUI_tablet_OSD_EDGE_B - HSA_cTab_GUI_tablet_OSD_MARGIN - HSA_cTab_GUI_tablet_OSD_ELEMENT_STD_H * 3);
};
class HSA_cTab_Tablet_OSD_hookDst: HSA_cTab_Tablet_OSD_hookGrid
{
	idc = IDC_CTAB_OSD_HOOK_DST;
	y = pxToScreen_Y(HSA_cTab_GUI_tablet_OSD_EDGE_B - HSA_cTab_GUI_tablet_OSD_MARGIN - HSA_cTab_GUI_tablet_OSD_ELEMENT_STD_H * 2);
};
class HSA_cTab_Tablet_OSD_hookDir: HSA_cTab_Tablet_OSD_hookGrid
{
	idc = IDC_CTAB_OSD_HOOK_DIR;
	y = pxToScreen_Y(HSA_cTab_GUI_tablet_OSD_EDGE_B - HSA_cTab_GUI_tablet_OSD_MARGIN - HSA_cTab_GUI_tablet_OSD_ELEMENT_STD_H);
};
class HSA_cTab_Tablet_loadingtxt: HSA_cTab_RscText_Tablet
{
	idc = IDC_CTAB_LOADINGTXT;
	style = ST_CENTER;
	text = "$STR_HSA_ctab_core_Loading";
	x = pxToScreen_X(HSA_cTab_GUI_tablet_SCREEN_CONTENT_X);
	y = pxToScreen_Y(HSA_cTab_GUI_tablet_SCREEN_CONTENT_Y);
	w = pxToScreen_W(HSA_cTab_GUI_tablet_SCREEN_CONTENT_W);
	h = pxToScreen_H(HSA_cTab_GUI_tablet_SCREEN_CONTENT_H);
	colorBackground[] = COLOR_LIGHT_BLUE;
};
// Define areas around the screen as interaction areas to allow screen movement
class HSA_cTab_Tablet_movingHandle_T: HSA_cTab_RscText_Tablet
{
	idc=5;
	moving = 1;
	colorBackground[] = COLOR_TRANSPARENT;
	x = pxToScreen_X(0);
	y = pxToScreen_Y(0);
	w = pxToScreen_W(GUI_GRID_PX_W);
	h = pxToScreen_H(HSA_cTab_GUI_tablet_MAP_Y);
};
class HSA_cTab_Tablet_movingHandle_B: HSA_cTab_Tablet_movingHandle_T
{
	idc=6;
	y = pxToScreen_Y(HSA_cTab_GUI_tablet_MAP_Y + HSA_cTab_GUI_tablet_MAP_H);
	h = pxToScreen_H(GUI_GRID_PX_H - (HSA_cTab_GUI_tablet_MAP_Y + HSA_cTab_GUI_tablet_MAP_H));
};
class HSA_cTab_Tablet_movingHandle_L: HSA_cTab_Tablet_movingHandle_T
{
	idc=7;
	y = pxToScreen_Y(HSA_cTab_GUI_tablet_MAP_Y);
	w = pxToScreen_W(HSA_cTab_GUI_tablet_MAP_X);
	h = pxToScreen_H(HSA_cTab_GUI_tablet_MAP_H);
};
class HSA_cTab_Tablet_movingHandle_R: HSA_cTab_Tablet_movingHandle_L
{
	idc=8;
	x = pxToScreen_X(HSA_cTab_GUI_tablet_MAP_X + HSA_cTab_GUI_tablet_MAP_W);
	w = pxToScreen_W(GUI_GRID_PX_W - (HSA_cTab_GUI_tablet_MAP_X + HSA_cTab_GUI_tablet_MAP_W));
};

// transparent control that gets placed on top of the GUI to adjust brightness
class HSA_cTab_Tablet_brightness: HSA_cTab_RscText_Tablet
{
	idc = IDC_CTAB_BRIGHTNESS;
	x = pxToScreen_X(HSA_cTab_GUI_tablet_MAP_X);
	y = pxToScreen_Y(HSA_cTab_GUI_tablet_MAP_Y);
	w = pxToScreen_W(HSA_cTab_GUI_tablet_MAP_W);
	h = pxToScreen_H(HSA_cTab_GUI_tablet_MAP_H);
	colorBackground[] = COLOR_TRANSPARENT;
};
class HSA_cTab_Tablet_RscMapControl: HSA_cTab_RscMapControl
{
	text = "#(argb,8,8,3)color(1,1,1,1)";
	x = pxToScreen_X(HSA_cTab_GUI_tablet_SCREEN_CONTENT_X);
	y = pxToScreen_Y(HSA_cTab_GUI_tablet_SCREEN_CONTENT_Y);
	w = pxToScreen_W(HSA_cTab_GUI_tablet_SCREEN_CONTENT_W);
	h = pxToScreen_H(HSA_cTab_GUI_tablet_SCREEN_CONTENT_H);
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
class HSA_cTab_Tablet_notification: HSA_cTab_RscText_Tablet {
    idc = IDC_CTAB_NOTIFICATION;
    x = pxToScreen_X(HSA_cTab_GUI_tablet_SCREEN_CONTENT_X + (HSA_cTab_GUI_tablet_SCREEN_CONTENT_W * 0.5) / 2);
    y = pxToScreen_Y(HSA_cTab_GUI_tablet_SCREEN_CONTENT_Y + HSA_cTab_GUI_tablet_SCREEN_CONTENT_H - 2 * HSA_cTab_GUI_tablet_OSD_TEXT_STD_SIZE);
    w = pxToScreen_W(HSA_cTab_GUI_tablet_SCREEN_CONTENT_W * 0.5);
    colorBackground[] = COLOR_BLACK;
};