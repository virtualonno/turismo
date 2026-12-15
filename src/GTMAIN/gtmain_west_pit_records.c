/* Western pit-menu descriptor records following g_pitmenu_lang_uv
 * (Japan holds them in gtmain_jp_strings). */

#include "gt_config.h"
#include "gt_screen_descriptor.h"

#if GT_LOCALE_WEST
int race_menu_root_update(void);
int race_menu_root_init(void);
int race_menu_root_exit(void);
int race_menu_exit_update(void);
int race_menu_exit_init(void);
int menu_screen_noop(void);
int race_menu_root_draw(void);
int race_menu_exit_draw(void);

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
