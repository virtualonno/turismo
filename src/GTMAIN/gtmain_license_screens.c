/* License name-entry keyboard state and session-selection screen descriptor. */

#include "gt_config.h"
#include "gt_screen_descriptor.h"
#include "gtmain_internal.h"

#if GT_LOCALE_JP
extern char g_gtmain_jp_license_title_buf[];
#endif

int g_gtmain_license_name_kbd_state[4] = { 0, 0, 0xffff, 0 };

struct GTScreenDescriptor g_gtmain_license_session_screen = {
    0,
#if GT_LOCALE_WEST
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
