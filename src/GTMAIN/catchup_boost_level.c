/* Catch-up boost presets: the boost percentage and the gaps at which it starts and peaks. */
#include "gtmain_internal.h"

extern unsigned char g_gtmain_catchup_boost_cfg[3];

enum {
    CATCHUP_BOOST_LOW = 1,
    CATCHUP_BOOST_HIGH = 2
};

void set_catchup_boost_level(int level)
{
    switch (level) {
    case CATCHUP_BOOST_LOW:
        g_gtmain_catchup_boost_cfg[0] = 15;
        g_gtmain_catchup_boost_cfg[1] = 20;
        g_gtmain_catchup_boost_cfg[2] = 100;
        break;
    case CATCHUP_BOOST_HIGH:
        g_gtmain_catchup_boost_cfg[0] = 20;
        g_gtmain_catchup_boost_cfg[1] = 10;
        g_gtmain_catchup_boost_cfg[2] = 20;
        break;
    default:
        g_gtmain_catchup_boost_cfg[0] = 0;
        g_gtmain_catchup_boost_cfg[1] = 0;
        g_gtmain_catchup_boost_cfg[2] = 0;
        break;
    }
}
