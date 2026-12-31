/* Memory-card screen with externally defined caption strings. */
#include "gt_config.h"
#include "region.h"
#include "../gtos_internal.h"
#include "memcard/mcfile.h"
#include "gt_crt.h"
#include "memcard/memcard_decls.h"
#include "font/font_glyph.h"
#include "font/kanji_glyph_cache.h"
#include "graphics/ordering_table.h"
#include "memcard/mc_screen_state.h"
#include "screens/choice.h"
#include "system/system_decls.h"
#include "ui/ui_decls.h"
#include "../gtos_domain_decls.h"
#include "../gtos_data_externs.h"

#define GTOS_MC_JOINED
#define GTMAIN_EXTERNAL_MC_STRINGS
#include "mc_screen_core.inc"

#if GT_LOCALE_JP
#include "memcard/mc_set_file.inc"

/* File parameters for saving or loading the game data on a memory card. */


static void mc_prepare_game_data_jp(int is_load, void (*vsync_func)(void), void (*draw_func)(int, int, int, int))
{
    struct mc_file *mc = (struct mc_file *)g_gtmain_mc_screen_state;

    mc->buf = g_gtmain_menu_work_area;
    mc->blocks = 5;
    mc->is_load = is_load;
    mc->mode = 0;
    mc->filename = "BISCPS-10045GT";
    crt_strcpy(mc->title, mc_game_data_title);
    g_gtmain_mc_screen_draw_cb = (int)draw_func;
    g_gtmain_mc_done_callback = (int)vsync_func;
}
#endif

#include "mc_file_prepare.inc"
