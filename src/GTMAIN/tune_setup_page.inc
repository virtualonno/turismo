/*
 * Tune menu page lookups: Japan's setup page by kind here; the Western builds
 * keep the tune group menus and the part summary screen in this unit instead.
 */
#include "gtmain_internal.h"

#if GT_LOCALE_WEST
#include "gt_screen_descriptor.h"
extern char g_gtmain_str_tune_change_parts_title[];
int tune_part_summary_input(void);
int change_parts_init(void);
int menu_screen_noop(void);
int tune_part_summary_draw(int, int, int, int, int);
struct GTScreenDescriptor g_gtmain_change_parts_screen_desc = {
    0, g_gtmain_str_tune_change_parts_title, tune_part_summary_input, tune_part_summary_draw, change_parts_init, menu_screen_noop, 10,
};
struct TuneGroupMenu;
extern struct TuneGroupMenu g_tune_group_0, g_tune_group_1, g_tune_group_2, g_tune_group_3;
void *tune_group_menus[4] = {
    &g_tune_group_0, &g_tune_group_1, &g_tune_group_2, &g_tune_group_3,
};

int tune_group_menu(int group)
{
    return ((int *)tune_group_menus)[group];
}
#else
struct SetupPage;
extern struct SetupPage *tune_setup_pages[3];

int tune_setup_page(int kind)
{
    return ((int *)tune_setup_pages)[kind];
}

extern struct SetupPage setup_suspension_page, setup_engine_page, setup_aero_page;
struct SetupPage *tune_setup_pages[3] = { &setup_suspension_page, &setup_engine_page, &setup_aero_page };
#endif
