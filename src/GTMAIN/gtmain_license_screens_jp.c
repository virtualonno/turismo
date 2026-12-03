/* License name-entry keyboard state and session-selection screen descriptor. */

#include "gt_screen_descriptor.h"
#include "gtmain_internal.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_license_title_buf[];
#else
extern char g_gtmain_jp_license_title_buf[];
#endif

int g_gtmain_license_name_kbd_state[4] = { 0, 0, 0xffff, 0 };

struct GTScreenDescriptor g_gtmain_license_session_screen = {
    0,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_license_title_buf,
#else
    g_gtmain_jp_license_title_buf,
#endif
    license_menu_update,
    license_menu_draw,
    license_menu_init,
    menu_screen_noop,
    18,
};
