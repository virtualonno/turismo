/*
 * Tune menu page lookups: Japan's setup page by kind here; the Western builds
 * keep the tune group menus and the part summary screen in this unit instead.
 */
#include "../gtmain_internal.h"

#if GT_LOCALE_WEST
#include "ui/gt_screen_descriptor.h"
int tune_part_summary_draw(int, int, int, int, int);
struct GTScreenDescriptor g_gtmain_change_parts_screen_desc = {
    0, g_gtmain_str_tune_change_parts_title, tune_part_summary_input, tune_part_summary_draw, change_parts_init, menu_screen_noop, 10,
};
struct TuneGroupMenu;
void *tune_group_menus[4] = {
    &g_tune_group_0, &g_tune_group_1, &g_tune_group_2, &g_tune_group_3,
};

int tune_group_menu(int group)
{
    return ((int *)tune_group_menus)[group];
}
#else
struct SetupPage;

int tune_setup_page(int kind)
{
    return ((int *)tune_setup_pages)[kind];
}

struct SetupPage *tune_setup_pages[3] = { &setup_suspension_page, &setup_engine_page, &setup_aero_page };
#endif
