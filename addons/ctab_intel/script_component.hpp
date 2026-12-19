#define COMPONENT ctab_intel
#include "\z\HSA\addons\ctab_main\script_mod.hpp"

// #define DEBUG_MODE_FULL
// #define DISABLE_COMPILE_CACHE
// #define USE_LOCALHOST

#ifdef DEBUG_ENABLED_CORE
    #define DEBUG_MODE_FULL
#endif
    #ifdef DEBUG_SETTINGS_OTHER
    #define DEBUG_SETTINGS DEBUG_SETTINGS_CORE
#endif

#include "\z\HSA\addons\ctab_main\script_macros.hpp"
