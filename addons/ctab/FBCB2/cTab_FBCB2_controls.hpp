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
#define HSA_cTab_GUI_FBCB2_MAP_X (685)
#define HSA_cTab_GUI_FBCB2_MAP_Y (608)
#define HSA_cTab_GUI_FBCB2_MAP_W (810)
#define HSA_cTab_GUI_FBCB2_MAP_H (810)

// Height of header and footer OSD elements
#define HSA_cTab_GUI_FBCB2_OSD_HEADER_H (44)
#define HSA_cTab_GUI_FBCB2_OSD_FOOTER_H (0)

// Screen content (the stuff that changes, so map area - header and footer)
#define HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_X (HSA_cTab_GUI_FBCB2_MAP_X)
#define HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_Y (HSA_cTab_GUI_FBCB2_MAP_Y + HSA_cTab_GUI_FBCB2_OSD_HEADER_H)
#define HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_W (HSA_cTab_GUI_FBCB2_MAP_W)
#define HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_H (HSA_cTab_GUI_FBCB2_MAP_H - HSA_cTab_GUI_FBCB2_OSD_HEADER_H - HSA_cTab_GUI_FBCB2_OSD_FOOTER_H)

// Base macros to convert pixel space to screen space, but for groups (same size as map)
#define pxToGroup_X(PIXEL) QUOTE(((PIXEL) - HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_X) / GUI_GRID_PX_W * GUI_GRID_W)
#define pxToGroup_Y(PIXEL) QUOTE(((PIXEL) - HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_Y) / GUI_GRID_PX_H * GUI_GRID_H)

// Message element positions in pixels
#define HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_OUTER (10)
#define HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_INNER (5)

#define HSA_cTab_GUI_FBCB2_MESSAGE_BUTTON_W (90)
#define HSA_cTab_GUI_FBCB2_MESSAGE_BUTTON_H (30)

#define HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_FRAME_X (HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_X + HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_OUTER)
#define HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_FRAME_Y (HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_Y + HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_INNER)
#define HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_FRAME_W (HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_W - HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_OUTER * 2)
#define HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_FRAME_H ((HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_H - HSA_cTab_GUI_FBCB2_TASKBAR_H - HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_INNER * 3) / 2)

#define HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGELIST_X (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_FRAME_X + HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_INNER)
#define HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGELIST_Y (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_FRAME_Y + HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_OUTER)
#define HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGELIST_W ((HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_FRAME_W - HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_INNER * 3) / 3)
#define HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGELIST_H (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_FRAME_H - HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_INNER - HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_OUTER)

#define HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_X (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGELIST_X + HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGELIST_W + HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_INNER)
#define HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_Y (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGELIST_Y)
#define HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_W (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGELIST_W * 2)
#define HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_H (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGELIST_H - HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_INNER - HSA_cTab_GUI_FBCB2_MESSAGE_BUTTON_H)

#define HSA_cTab_GUI_FBCB2_MESSAGE_COMPOSE_FRAME_X (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_FRAME_X)
#define HSA_cTab_GUI_FBCB2_MESSAGE_COMPOSE_FRAME_Y (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_FRAME_Y + HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_FRAME_H + HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_INNER)
#define HSA_cTab_GUI_FBCB2_MESSAGE_COMPOSE_FRAME_W (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_FRAME_W)
#define HSA_cTab_GUI_FBCB2_MESSAGE_COMPOSE_FRAME_H (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_FRAME_H)

#define HSA_cTab_GUI_FBCB2_MESSAGE_PLAYERLIST_X (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGELIST_X)
#define HSA_cTab_GUI_FBCB2_MESSAGE_PLAYERLIST_Y (HSA_cTab_GUI_FBCB2_MESSAGE_COMPOSE_FRAME_Y + HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_OUTER)
#define HSA_cTab_GUI_FBCB2_MESSAGE_PLAYERLIST_W (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGELIST_W)
#define HSA_cTab_GUI_FBCB2_MESSAGE_PLAYERLIST_H (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGELIST_H)

#define HSA_cTab_GUI_FBCB2_MESSAGE_COMPOSE_TEXT_X (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_X)
#define HSA_cTab_GUI_FBCB2_MESSAGE_COMPOSE_TEXT_Y (HSA_cTab_GUI_FBCB2_MESSAGE_PLAYERLIST_Y)
#define HSA_cTab_GUI_FBCB2_MESSAGE_COMPOSE_TEXT_W (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_W)
#define HSA_cTab_GUI_FBCB2_MESSAGE_COMPOSE_TEXT_H (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_H)

#define HSA_cTab_GUI_FBCB2_MESSAGE_BUTTON_SEND_X (HSA_cTab_GUI_FBCB2_MESSAGE_COMPOSE_FRAME_X + HSA_cTab_GUI_FBCB2_MESSAGE_COMPOSE_FRAME_W - HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_INNER - HSA_cTab_GUI_FBCB2_MESSAGE_BUTTON_W)
#define HSA_cTab_GUI_FBCB2_MESSAGE_BUTTON_SEND_Y (HSA_cTab_GUI_FBCB2_MESSAGE_COMPOSE_TEXT_Y + HSA_cTab_GUI_FBCB2_MESSAGE_COMPOSE_TEXT_H + HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_INNER)

#define HSA_cTab_GUI_FBCB2_MESSAGE_BUTTON_DELETE_X (HSA_cTab_GUI_FBCB2_MESSAGE_BUTTON_SEND_X)
#define HSA_cTab_GUI_FBCB2_MESSAGE_BUTTON_DELETE_Y (HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_Y + HSA_cTab_GUI_FBCB2_MESSAGE_MESSAGETEXT_H + HSA_cTab_GUI_FBCB2_MESSAGE_MARGIN_INNER)

// On-screen edge positions (left, right, top, bottom)
#define HSA_cTab_GUI_FBCB2_OSD_MARGIN (15)
#define HSA_cTab_GUI_FBCB2_OSD_EDGE_L (HSA_cTab_GUI_FBCB2_OSD_MARGIN + HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_X)
#define HSA_cTab_GUI_FBCB2_OSD_EDGE_R (-HSA_cTab_GUI_FBCB2_OSD_MARGIN + HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_X + HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_W)
#define HSA_cTab_GUI_FBCB2_OSD_EDGE_T (HSA_cTab_GUI_FBCB2_OSD_MARGIN + HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_Y)
#define HSA_cTab_GUI_FBCB2_OSD_EDGE_B (-HSA_cTab_GUI_FBCB2_OSD_FOOTER_H + HSA_cTab_GUI_FBCB2_MAP_Y + HSA_cTab_GUI_FBCB2_MAP_H)

// On-screen element base width and height
#define HSA_cTab_GUI_FBCB2_OSD_ELEMENT_STD_W ((HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_W - HSA_cTab_GUI_FBCB2_OSD_MARGIN * 6) / 5)
#define HSA_cTab_GUI_FBCB2_OSD_ELEMENT_STD_H (HSA_cTab_GUI_FBCB2_OSD_HEADER_H - HSA_cTab_GUI_FBCB2_OSD_MARGIN)

// On-screen element X-coord for left, center and right elements
#define HSA_cTab_GUI_FBCB2_OSD_LEFT_X (HSA_cTab_GUI_FBCB2_OSD_EDGE_L)
#define HSA_cTab_GUI_FBCB2_OSD_CENTER_X (HSA_cTab_GUI_FBCB2_OSD_EDGE_L + HSA_cTab_GUI_FBCB2_OSD_MARGIN + HSA_cTab_GUI_FBCB2_OSD_ELEMENT_STD_W)
#define HSA_cTab_GUI_FBCB2_OSD_RIGHT_X (HSA_cTab_GUI_FBCB2_OSD_EDGE_R - HSA_cTab_GUI_FBCB2_OSD_ELEMENT_STD_W)

// On-screen element X-coord for left, center and right elements
#define HSA_cTab_GUI_FBCB2_OSD_X(ITEM) (HSA_cTab_GUI_FBCB2_OSD_EDGE_L + (HSA_cTab_GUI_FBCB2_OSD_MARGIN + HSA_cTab_GUI_FBCB2_OSD_ELEMENT_STD_W) * (ITEM - 1))

// On-screen text sizes, hight in pixels
// Standard text elements
#define HSA_cTab_GUI_FBCB2_OSD_TEXT_STD_SIZE (24)
#define HSA_cTab_GUI_FBCB2_OSD_ICON_STD_SIZE (28.5)

// On-screen map centre cursor
#define HSA_cTab_GUI_FBCB2_CURSOR (76)

class HSA_cTab_RscText_FBCB2: HSA_cTab_RscText
{
	style = ST_CENTER;
	w = pxToScreen_W(HSA_cTab_GUI_FBCB2_OSD_ELEMENT_STD_W);
	h = pxToScreen_H(HSA_cTab_GUI_FBCB2_OSD_ELEMENT_STD_H);
	font = QUOTE(GUI_FONT_MONO);
	colorText[] = COLOR_WHITE;
	sizeEx = pxToScreen_H(HSA_cTab_GUI_FBCB2_OSD_TEXT_STD_SIZE);
	colorBackground[] = COLOR_TRANSPARENT;
	shadow = 0;
};
class HSA_cTab_FBCB2_background: HSA_cTab_RscPicture
{
	idc = IDC_CTAB_BACKGROUND;
	text = "\z\HSA\addons\ctab\img\FBCB2.paa";
	x = QUOTE(GUI_GRID_X);
	y = QUOTE(GUI_GRID_Y);
	w = QUOTE(GUI_GRID_W);
	h = QUOTE(GUI_GRID_H);
};
class HSA_cTab_FBCB2_header: HSA_cTab_RscPicture
{
	idc=1;
	text = "#(argb,8,8,3)color(0,0,0,1)";
	x = pxToScreen_X(HSA_cTab_GUI_FBCB2_MAP_X);
	y = pxToScreen_Y(HSA_cTab_GUI_FBCB2_MAP_Y);
	w = pxToScreen_W(HSA_cTab_GUI_FBCB2_MAP_W);
	h = pxToScreen_H(HSA_cTab_GUI_FBCB2_OSD_HEADER_H);
};
class HSA_cTab_FBCB2_on_screen_battery: HSA_cTab_RscPicture
{
	idc=2;
	text = "\z\HSA\addons\ctab\img\icon_battery_ca.paa";
	x = pxToScreen_X(HSA_cTab_GUI_FBCB2_OSD_X(1));
	y = pxToScreen_Y(HSA_cTab_GUI_FBCB2_MAP_Y + (HSA_cTab_GUI_FBCB2_OSD_HEADER_H - HSA_cTab_GUI_FBCB2_OSD_ICON_STD_SIZE) / 2);
	w = pxToScreen_W(HSA_cTab_GUI_FBCB2_OSD_ICON_STD_SIZE);
	h = pxToScreen_H(HSA_cTab_GUI_FBCB2_OSD_ICON_STD_SIZE);
	colorText[] = COLOR_WHITE;
};
class HSA_cTab_FBCB2_on_screen_time: HSA_cTab_RscText_FBCB2
{
	idc = IDC_CTAB_OSD_TIME;
	style = ST_CENTER;
	x = pxToScreen_X(HSA_cTab_GUI_FBCB2_OSD_X(3));
	y = pxToScreen_Y(HSA_cTab_GUI_FBCB2_MAP_Y + (HSA_cTab_GUI_FBCB2_OSD_HEADER_H - HSA_cTab_GUI_FBCB2_OSD_TEXT_STD_SIZE) / 2);
};
class HSA_cTab_FBCB2_on_screen_signalStrength: HSA_cTab_FBCB2_on_screen_battery
{
	idc=3;
	text = "\z\HSA\addons\ctab\img\icon_signalStrength_ca.paa";
	x = pxToScreen_X(HSA_cTab_GUI_FBCB2_OSD_X(5) + HSA_cTab_GUI_FBCB2_OSD_ELEMENT_STD_W - HSA_cTab_GUI_FBCB2_OSD_ICON_STD_SIZE * 2);
	colorText[] = COLOR_WHITE;
};
class HSA_cTab_FBCB2_on_screen_satellite: HSA_cTab_FBCB2_on_screen_battery
{
	idc=4;
	text = "\a3\ui_f\data\map\Diary\signal_ca.paa";
	x = pxToScreen_X(HSA_cTab_GUI_FBCB2_OSD_X(5) + HSA_cTab_GUI_FBCB2_OSD_ELEMENT_STD_W - HSA_cTab_GUI_FBCB2_OSD_ICON_STD_SIZE);
	colorText[] = COLOR_WHITE;
};
class HSA_cTab_FBCB2_on_screen_dirDegree: HSA_cTab_FBCB2_on_screen_time
{
	idc = IDC_CTAB_OSD_DIR_DEGREE;
	style = ST_RIGHT;
	x = pxToScreen_X(HSA_cTab_GUI_FBCB2_OSD_X(2));
};
class HSA_cTab_FBCB2_on_screen_grid: HSA_cTab_FBCB2_on_screen_dirDegree
{
	idc = IDC_CTAB_OSD_GRID;
	style = ST_RIGHT;
	x = pxToScreen_X(HSA_cTab_GUI_FBCB2_OSD_X(4));
};
class HSA_cTab_FBCB2_on_screen_dirOctant: HSA_cTab_FBCB2_on_screen_dirDegree
{
	idc = IDC_CTAB_OSD_DIR_OCTANT;
	style = ST_RIGHT;
	x = pxToScreen_X(HSA_cTab_GUI_FBCB2_OSD_X(1));
};
class HSA_cTab_FBCB2_btnF1: HSA_cTab_RscButtonInv
{
	x = pxToScreen_X(762);
	y = pxToScreen_Y(1452);
	w = pxToScreen_W(70);
	h = pxToScreen_H(40);
};
class HSA_cTab_FBCB2_btnF2: HSA_cTab_FBCB2_btnF1
{
	x = pxToScreen_X(846);
};
class HSA_cTab_FBCB2_btnF3: HSA_cTab_FBCB2_btnF1
{
	x = pxToScreen_X(929);
};
class HSA_cTab_FBCB2_btnF4: HSA_cTab_FBCB2_btnF1
{
	x = pxToScreen_X(1013);
};
class HSA_cTab_FBCB2_btnF5: HSA_cTab_FBCB2_btnF1
{
	x = pxToScreen_X(1097);
};
class HSA_cTab_FBCB2_btnF6: HSA_cTab_FBCB2_btnF1
{
	x = pxToScreen_X(1180);
};
class HSA_cTab_FBCB2_btnF7: HSA_cTab_FBCB2_btnF1
{
	x = pxToScreen_X(1264);
};
class HSA_cTab_FBCB2_btnF8: HSA_cTab_FBCB2_btnF1
{
	x = pxToScreen_X(1349);
};
class HSA_cTab_FBCB2_btnPWR: HSA_cTab_RscButtonInv
{
	x = pxToScreen_X(592);
	y = pxToScreen_Y(603);
	w = pxToScreen_W(40);
	h = pxToScreen_H(70);
};
class HSA_cTab_FBCB2_btnBRTplus: HSA_cTab_FBCB2_btnPWR
{
	y = pxToScreen_Y(680);
};
class HSA_cTab_FBCB2_btnBRTminus: HSA_cTab_FBCB2_btnPWR
{
	y = pxToScreen_Y(759);
};
class HSA_cTab_FBCB2_btnBLKOUT: HSA_cTab_FBCB2_btnPWR
{
	y = pxToScreen_Y(839);
};
class HSA_cTab_FBCB2_btnESC: HSA_cTab_FBCB2_btnPWR
{
	y = pxToScreen_Y(918);
};
class HSA_cTab_FBCB2_btnRight: HSA_cTab_FBCB2_btnPWR
{
	y = pxToScreen_Y(998);
};
class HSA_cTab_FBCB2_btnUp: HSA_cTab_FBCB2_btnPWR
{
	y = pxToScreen_Y(1079);
};
class HSA_cTab_FBCB2_btnDown: HSA_cTab_FBCB2_btnPWR
{
	y = pxToScreen_Y(1161);
};
class HSA_cTab_FBCB2_btnENT: HSA_cTab_FBCB2_btnPWR
{
	y = pxToScreen_Y(1241);
};
class HSA_cTab_FBCB2_btnFCN: HSA_cTab_FBCB2_btnPWR
{
	y = pxToScreen_Y(1322);
};
class HSA_cTab_FBCB2_on_screen_hookGrid: HSA_cTab_RscText_FBCB2
{
	idc = IDC_CTAB_OSD_HOOK_GRID;
	style = ST_CENTER;
	x = pxToScreen_X(HSA_cTab_GUI_FBCB2_OSD_RIGHT_X);
	y = pxToScreen_Y(HSA_cTab_GUI_FBCB2_OSD_EDGE_B - HSA_cTab_GUI_FBCB2_OSD_MARGIN - HSA_cTab_GUI_FBCB2_OSD_ELEMENT_STD_H * 4);
	colorText[] = {1,1,1,0.75};
	colorBackground[] = {0,0,0,0.75};
};
class HSA_cTab_FBCB2_on_screen_hookElevation: HSA_cTab_FBCB2_on_screen_hookGrid
{
	idc = IDC_CTAB_OSD_HOOK_ELEVATION;
	y = pxToScreen_Y(HSA_cTab_GUI_FBCB2_OSD_EDGE_B - HSA_cTab_GUI_FBCB2_OSD_MARGIN - HSA_cTab_GUI_FBCB2_OSD_ELEMENT_STD_H * 3);
};
class HSA_cTab_FBCB2_on_screen_hookDst: HSA_cTab_FBCB2_on_screen_hookGrid
{
	idc = IDC_CTAB_OSD_HOOK_DST;
	y = pxToScreen_Y(HSA_cTab_GUI_FBCB2_OSD_EDGE_B - HSA_cTab_GUI_FBCB2_OSD_MARGIN - HSA_cTab_GUI_FBCB2_OSD_ELEMENT_STD_H * 2);
};
class HSA_cTab_FBCB2_on_screen_hookDir: HSA_cTab_FBCB2_on_screen_hookGrid
{
	idc = IDC_CTAB_OSD_HOOK_DIR;
	y = pxToScreen_Y(HSA_cTab_GUI_FBCB2_OSD_EDGE_B - HSA_cTab_GUI_FBCB2_OSD_MARGIN - HSA_cTab_GUI_FBCB2_OSD_ELEMENT_STD_H);
};
class HSA_cTab_FBCB2_loadingtxt: HSA_cTab_RscText_FBCB2
{
	idc = IDC_CTAB_LOADINGTXT;
	style = ST_CENTER;
	text = "$STR_HSA_ctab_core_Loading";
	x = pxToScreen_X(HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_X);
	y = pxToScreen_Y(HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_Y);
	w = pxToScreen_W(HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_W);
	h = pxToScreen_H(HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_H);
	colorBackground[] = COLOR_BLACK;
};
class HSA_cTab_FBCB2_notification: HSA_cTab_RscText_FBCB2 {
	idc = IDC_CTAB_NOTIFICATION;
	x = pxToScreen_X(HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_X + (HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_W * 0.2) / 2);
	y = pxToScreen_Y(HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_Y + HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_H - 2 * HSA_cTab_GUI_FBCB2_OSD_TEXT_STD_SIZE);
	w = pxToScreen_W(HSA_cTab_GUI_FBCB2_SCREEN_CONTENT_W * 0.8);
	colorBackground[] = COLOR_BLACK;
};