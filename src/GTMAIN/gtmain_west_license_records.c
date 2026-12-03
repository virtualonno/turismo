/* Western license/menu screen records that close license_result_menu's data,
 * ahead of g_pitmenu_lang_uv (Japan holds them in gtmain_jp_strings.s). */

#include "gt_screen_descriptor.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_congratulations[];
extern char g_gtmain_str_enter_your_name[];
extern char g_gtmain_str_menu_records[];
int license_acquired_update();
int license_acquired_draw(int xbuf, int x, int y, int unused, int brightness);
int license_acquired_init();
int license_name_entry_update();
int license_name_entry_draw(int ot, int x, int y, int fb_y, int shade);
int license_name_entry_init();
int license_records_update();
int license_records_draw(int ot, int x, int y, int state, int alpha);
int license_records_init();
int menu_screen_noop();

struct GTScreenDescriptor g_gtmain_license_award_screen = {
    0x200,
    g_gtmain_str_congratulations,
    license_acquired_update,
    license_acquired_draw,
    license_acquired_init,
    menu_screen_noop,
    0x12,
};

struct GTScreenDescriptor g_gtmain_license_name_entry_screen = {
    0x200,
    g_gtmain_str_enter_your_name,
    license_name_entry_update,
    license_name_entry_draw,
    license_name_entry_init,
    menu_screen_noop,
    0x12,
};

struct GTScreenDescriptor g_gtmain_license_records_screen = {
    0x200,
    g_gtmain_str_menu_records,
    license_records_update,
    license_records_draw,
    license_records_init,
    menu_screen_noop,
    0x0e,
};
#endif
