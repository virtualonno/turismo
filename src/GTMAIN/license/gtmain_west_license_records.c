/* Western license/menu screen records that close license_result_menu's data,
 * ahead of g_pitmenu_lang_uv (Japan holds them in gtmain_jp_strings.s). */

#include "gt_config.h"
#include "../gtmain_internal.h"
#include "ui/gt_screen_descriptor.h"
#include "../gtmain_data_externs.h"

#if GT_LOCALE_WEST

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
