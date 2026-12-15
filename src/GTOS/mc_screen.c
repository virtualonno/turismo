#include "gt_config.h"
#include "region.h"
#include "mc_screen_core.inc"

#if GT_LOCALE_WEST
#include "mc_set_file.inc"

/* File parameters for saving or loading the game data on a memory card. */
#include <string.h>
#include "mcfile.h"

#if GT_LOCALE_US
extern int g_gtmain_us_mc_vsync_cb;
extern char g_gtmain_us_menu_work_area[];
extern struct mc_file g_gtmain_us_mc_screen_state;
extern int g_gtmain_us_mc_screen_draw_cb;
#define MC_SCREEN_STATE   g_gtmain_us_mc_screen_state
#define MC_MENU_WORK_AREA g_gtmain_us_menu_work_area
#define MC_SCREEN_DRAW_CB g_gtmain_us_mc_screen_draw_cb
#define MC_VSYNC_CB       g_gtmain_us_mc_vsync_cb
#else
extern int g_gtmain_eu_mc_vsync_cb;
extern char g_gtmain_eu_menu_work_area[];
extern struct mc_file g_gtmain_eu_mc_screen_state;
extern int g_gtmain_eu_mc_screen_draw_cb;
#define MC_SCREEN_STATE   g_gtmain_eu_mc_screen_state
#define MC_MENU_WORK_AREA g_gtmain_eu_menu_work_area
#define MC_SCREEN_DRAW_CB g_gtmain_eu_mc_screen_draw_cb
#define MC_VSYNC_CB       g_gtmain_eu_mc_vsync_cb
#endif

void mc_setup_game_data(int is_load, void (*vsync_func)(void), void (*draw_func)(int, int, int, int))
{
    struct mc_file *mc = &MC_SCREEN_STATE;

    mc->buf = MC_MENU_WORK_AREA;
    mc->blocks = 5;
    mc->mode = 0;
    mc->is_load = is_load;
    mc->filename = SAVE_PRODUCT_CODE;
    strcpy(mc->title,
           "\xa3\xc7\xa3\xd4\xa1\xa1\xa3\xe7\xa3\xe1\xa3\xed\xa3\xe5\xa1\xa1\xa3\xe4\xa3\xe1\xa3\xf4\xa3\xe1");
    MC_SCREEN_DRAW_CB = (int)draw_func;
    MC_VSYNC_CB = (int)vsync_func;
}
#endif

#if GT_LOCALE_WEST
#include "mc_file_prepare.inc"
#endif
