// cTab - Commander's Tablet with FBCB2 Blue Force Tracking
// Battlefield tablet to access real time intel and blue force tracker.
// By - Riouken
// http://forums.bistudio.com/member.php?64032-Riouken
// You may re-use any of this work as long as you provide credit back to me.

#include "script_component.hpp"

class CfgPatches 
{
	class ADDON
	{
		name = QUOTE(COMPONENT);
		units[] = {"HSA_Box_cTab_items","HSA_Box_cTabMisc_items"};
		weapons[] = {"HSA_ItemcTab","HSA_ItemAndroid","HSA_ItemMicroDAGR","HSA_ItemcTabHCam","HSA_ItemcTabMisc","HSA_ItemAndroidMisc","HSA_ItemMicroDAGRMisc"};
        requiredVersion = REQUIRED_VERSION;
		requiredAddons[] = {"CBA_MAIN","A3_Weapons_F","HSA_main","HSA_ctab_main","HSA_ctab_core"};
		author = "cTab Authors";
		authors[] = {"Gundy","Riouken","Raspu","GrueArbre"};
        VERSION_CONFIG;
	};
};

#include "ctab_settings.hpp"
#include "\z\HSA\addons\ctab\shared\cTab_gui_macros.hpp"
#include "\z\HSA\addons\ctab\shared\cTab_base_gui_classes.hpp"

#include <\z\HSA\addons\ctab\tablet\cTab_Tablet_dialog.hpp>
#include <\z\HSA\addons\ctab\android\cTab_android_dialog.hpp>
#include <\z\HSA\addons\ctab\FBCB2\cTab_FBCB2_dialog.hpp>
#include <\z\HSA\addons\ctab\TAD\cTab_TAD_dialog.hpp>
#include <\z\HSA\addons\ctab\microDAGR\cTab_microDAGR_dialog.hpp>

class CfgWeapons
{
	class ItemCore;
 	class InventoryItem_Base_F;
	class B_UavTerminal;
	class HSA_ItemcTab: B_UavTerminal {
		descriptionshort = "$STR_HSA_ctab_core_TabletShort";
		descriptionuse = "<t color='#9cf953'>Use: </t>Show Commander's Tablet";
		displayname = "$STR_HSA_ctab_core_Tablet";
		picture = "\z\HSA\addons\ctab\img\icon_dk10.paa";
		model = "\z\HSA\addons\ctab\data\itemDK10.p3d";
		scope = 2;
		author = "cTab Authors";
		HSA_ctab_devicetype = 3;
	};
	
	class HSA_ItemAndroid: ItemCore {
		scope = 2;
		simulation = "ItemGPS";
		descriptionshort = "$STR_HSA_ctab_core_AndroidShort";
		descriptionuse = "<t color='#9cf953'>Use: </t>Show Android Based BFT";
		displayname = "$STR_HSA_ctab_core_Android";
		picture = "\z\HSA\addons\ctab\img\icon_android_s7_ca.paa";
		model = "\z\HSA\addons\ctab\data\itemAndroid.p3d";
		class ItemInfo {
			mass = 5;
		};
		author = "cTab Authors";
		HSA_ctab_devicetype = 2;
	};

	class HSA_ItemMicroDAGR: ItemCore {
		scope = 2;
		simulation = "ItemGPS";
		descriptionshort = "$STR_HSA_ctab_core_MicroDAGRShort";
		descriptionuse = "<t color='#9cf953'>Use: </t>Show Android Based BFT";
		displayname = "$STR_HSA_ctab_core_MicroDAGR";
		picture = "\z\HSA\addons\ctab\img\icon_MicroDAGR.paa";
		model = "\z\HSA\addons\ctab\data\itemMicroDAGR.p3d";
		class ItemInfo {
			mass = 6;
		};
		author = "cTab Authors";
		HSA_ctab_devicetype = 1;
	};
	
	class CBA_MiscItem;
	class CBA_MiscItem_ItemInfo;
	class HSA_ItemcTabHCam: CBA_MiscItem {
		descriptionshort = "$STR_HSA_ctab_core_HCamShort";
		descriptionuse = "<t color='#9cf953'>Use: </t>Used to record and stream video";
		displayname = "$STR_HSA_ctab_core_HCam";
		picture = "\z\HSA\addons\ctab\img\cTab_helmetCam_ico.paa";
		scope = 2;
		type = 0;
		class ItemInfo: CBA_MiscItem_ItemInfo {
			mass = 4;
		};
		author = "cTab Authors";
	};	


	class HSA_ItemcTabMisc: CBA_MiscItem {
		descriptionshort = "$STR_HSA_ctab_core_TabletShort";
		descriptionuse = "<t color='#9cf953'>Use: </t>Show Commander's Tablet";
		displayname = "$STR_HSA_ctab_core_Tablet";
		picture = "\z\HSA\addons\ctab\img\icon_dk10.paa";
		model = "\z\HSA\addons\ctab\data\itemDK10.p3d";
		scope = 2;
		type = 0;
		class ItemInfo : CBA_MiscItem_ItemInfo {
			mass = 25;
		};
		author = "cTab Authors";
		HSA_ctab_devicetype = 3;
	};
	
	class HSA_ItemAndroidMisc: CBA_MiscItem {
		descriptionshort = "$STR_HSA_ctab_core_AndroidShort";
		descriptionuse = "<t color='#9cf953'>Use: </t>Show Android Based BFT";
		displayname = "$STR_HSA_ctab_core_Android";
		picture = "\z\HSA\addons\ctab\img\icon_android_s7_ca.paa";
		model = "\z\HSA\addons\ctab\data\itemAndroid.p3d";
		scope = 2;
		type = 0;
		class ItemInfo : CBA_MiscItem_ItemInfo {
			mass = 5;
		};
		author = "cTab Authors";
		HSA_ctab_devicetype = 2;
	};

	class HSA_ItemMicroDAGRMisc: CBA_MiscItem {
		descriptionshort = "$STR_HSA_ctab_core_MicroDAGRShort";
		descriptionuse = "<t color='#9cf953'>Use: </t>Show Android Based BFT";
		displayname = "$STR_HSA_ctab_core_MicroDAGR";
		picture = "\z\HSA\addons\ctab\img\icon_MicroDAGR.paa";
		model = "\z\HSA\addons\ctab\data\itemMicroDAGR.p3d";
		scope = 2;
		type = 0;
		class ItemInfo : CBA_MiscItem_ItemInfo {
			mass = 6;
		};
		author = "cTab Authors";
		HSA_ctab_devicetype = 1;
	};

};

class CfgNotifications
{
	
	class HSA_cTabUavNotAval
	{
		title = "[Solus] cTab";
		iconPicture = "\z\HSA\addons\ctab\img\15th_rugged_tab_ico.paa";
		iconText = "";
		color[] = {1,1,1,1};
		description = "%1";
		duration = 5;
		priority = 7;
		difficulty[] = {};
	};
	
	class HSA_cTabNewMsg
	{
		title = "[Solus] cTab";
		iconPicture = "\z\HSA\addons\ctab\img\icoUnopenedmail.paa";
		iconText = "";
		color[] = {1,1,1,1};
		description = "%1";
		duration = 4;
		priority = 7;
		difficulty[] = {};
	};

	class HSA_cTabMsgSent
	{
		title = "[Solus] cTab";
		iconPicture = "\z\HSA\addons\ctab\img\icoUnopenedmail.paa";
		iconText = "";
		color[] = {1,1,1,1};
		description = "$STR_HSA_ctab_core_MessageSent";
		duration = 4;
		priority = 7;
		difficulty[] = {};
	};	

};

class RscTitles
{
	titles[]={};
	#include "\z\HSA\addons\ctab\shared\cTab_mapSize_title.hpp"
	#include "\z\HSA\addons\ctab\shared\cTab_mail_title.hpp"
	#include <\z\HSA\addons\ctab\TAD\cTab_TAD_display.hpp>
	#include <\z\HSA\addons\ctab\microDAGR\cTab_microDAGR_display.hpp>
	#include <\z\HSA\addons\ctab\android\cTab_android_display.hpp>
};


class CfgVehicles
{

	class Box_NATO_WpsSpecial_F;
	class HSA_Box_cTab_items : Box_NATO_WpsSpecial_F {
		displayname = "[Solus] Computer Gear (GPS)";
		icon = "iconCrateLarge";
		model = "\A3\weapons_F\AmmoBoxes\WpnsBox_large_F";
		scope = 2;
		transportmaxmagazines = 64;
		transportmaxweapons = 12;

		class TransportItems {
			class _xx_ItemcTab {
				count = 5;
				name = "HSA_ItemcTab";
			};
			class _xx_ItemAndroid {
				count = 15;
				name = "HSA_ItemAndroid";
			};
			class _xx_ItemMicroDAGR {
				count = 25;
				name = "HSA_ItemMicroDAGR";
			};
			class _xx_ItemcTabHCam {
				count = 25;
				name = "HSA_ItemcTabHCam";
			};
		};
	
	
		class TransportMagazines {};
		class TransportWeapons {};
	
	};

	class HSA_Box_cTabMisc_items : HSA_Box_cTab_items {
		displayname = "[Solus] Computer Gear (Normal)";
		icon = "iconCrateLarge";
		model = "\A3\weapons_F\AmmoBoxes\WpnsBox_large_F";
		scope = 2;
		transportmaxmagazines = 64;
		transportmaxweapons = 12;

		class TransportItems {
			class _xx_ItemcTab {
				count = 5;
				name = "HSA_ItemcTabMisc";
			};
			class _xx_ItemAndroid {
				count = 15;
				name = "HSA_ItemAndroidMisc";
			};
			class _xx_ItemMicroDAGR {
				count = 25;
				name = "HSA_ItemMicroDAGRMisc";
			};
			class _xx_ItemcTabHCam {
				count = 25;
				name = "HSA_ItemcTabHCam";
			};
		};
	
	
		class TransportMagazines {};
		class TransportWeapons {};
	
	};
	
};

class CfgSounds
{
	sounds[] = {};
	class HSA_cTab_phoneVibrate
	{
		// filename, volume, pitch
		sound[] = {"\z\HSA\addons\ctab\sounds\phoneVibrate.wss",1,1};
		// subtitle delay in seconds, subtitle text 
		titles[] = {};
	};
	class HSA_cTab_mailSent
	{
		sound[] = {"\z\HSA\addons\ctab\sounds\mailSent.wss",1,1};
		titles[] = {};
	};
};
