/* Western pit-menu descriptor records following g_pitmenu_lang_uv
 * (Japan holds them in gtmain_jp_strings). */

#include "gt_screen_descriptor.h"

#if defined(VERSION_US) || defined(VERSION_EU)
int race_menu_root_update();
int race_menu_root_init();
int race_menu_root_exit();
int race_menu_exit_update();
int race_menu_exit_init();
int menu_screen_noop();
int race_menu_root_draw();
int race_menu_exit_draw();

static int s_gtmain_west_pit_records_pad = 0;

struct GTScreenDescriptor g_gtmain_menu_root_screen_desc = {
    0x200,
    0,
    race_menu_root_update,
    race_menu_root_draw,
    race_menu_root_init,
    race_menu_root_exit,
    0,
};

struct GTScreenDescriptor g_gtmain_menu_exit_screen_desc = {
    0x200,
    0,
    race_menu_exit_update,
    race_menu_exit_draw,
    race_menu_exit_init,
    menu_screen_noop,
    0,
};
#endif
