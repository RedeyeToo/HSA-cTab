#include "script_component.hpp"

// Messaging between the Solus devices and other cTab mods on the same server (MokTech catTab, stock cTab). It only
// raises and listens to their own receive events: nothing of theirs is inherited, overridden or changed, and it does
// nothing when they are not loaded. GPL-2.0 like the rest of the ctab* addons.
class CfgPatches {
    class ADDON {
        name = COMPONENT_NAME;
        units[] = {};
        weapons[] = {};
        requiredVersion = REQUIRED_VERSION;
        requiredAddons[] = {"cba_main", "HSA_main", "HSA_ctab_core", "HSA_ctab_messaging"};
        author = AUTHOR;
        VERSION_CONFIG;
    };
};

#include "CfgEventHandlers.hpp"
