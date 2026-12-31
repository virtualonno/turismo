#include "gt_config.h"
#include "region.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "../gtmenu_internal.h"
#include "../gtmenu_data_externs.h"

typedef struct MenuGfxPoolConfig {
    unsigned short ot_len;
    int prim_buf_size;
} MenuGfxPoolConfig;

extern MenuGfxPoolConfig g_gtmenu_gfx_pool_config;
#if GT_LOCALE_WEST
void pulse_box_reset_west(void);
#else
void page_pulse_reset(void);
#endif

void init_menu_display(void)
{
    short rect[4];

    rect[1] = 0;
    rect[0] = 0;
    rect[2] = 640;
    SetDispMask(0);
    disp_set_video_mode(MENU_DISP_VIDEO_MODE);
    rect[3] = MENU_DISP_HEIGHT;
    g_gtmenu_disp_draw0_isbg[0] = g_gtmenu_disp_draw0_isbg[92] = 0;
    disp_reset_and_apply();
    DrawSync(0);
    ClearImage(rect, 0, 0, 0);
    DrawSync(0);
    init_menu_ot_pools(g_gtmenu_gfx_pool_config.ot_len, g_gtmenu_gfx_pool_config.prim_buf_size);
    upload_kanji_vram();
    load_menu_fonts(14);
#if GT_LOCALE_WEST
    pulse_box_reset_west();
    pulse_box_reset();
#else
    pulse_box_reset();
    page_pulse_reset();
#endif
}
