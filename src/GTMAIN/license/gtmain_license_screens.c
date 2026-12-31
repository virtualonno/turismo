/* License name-entry keyboard state and session-selection screen descriptor. */

#include "gt_config.h"
#include "ui/gt_screen_descriptor.h"
#include "../gtmain_internal.h"


int g_gtmain_license_name_kbd_state[4] = { 0, 0, 0xffff, 0 };

#if GT_LOCALE_WEST
#define LICENSE_SESSION_SCREEN_TITLE g_gtmain_license_title_buf
#else
#define LICENSE_SESSION_SCREEN_TITLE g_gtmain_jp_license_title_buf
#endif

struct GTScreenDescriptor g_gtmain_license_session_screen = {
    0,
    LICENSE_SESSION_SCREEN_TITLE,
    license_menu_update,
    license_menu_draw,
    license_menu_init,
    menu_screen_noop,
    18,
};
