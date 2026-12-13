#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtmenu_internal.h"

typedef struct {
    unsigned short ot_len;
    unsigned short pad_02;
    int prim_buf_size;
} MenuGfxPoolConfig;

extern MenuGfxPoolConfig g_gtmenu_gfx_pool_config;
extern char g_gtmenu_disp_draw0_isbg[];
#ifdef VERSION_WEST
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
#if defined(VERSION_US)
    disp_set_video_mode(14);
#elif defined(VERSION_EU)
    disp_set_video_mode(47);
#else
    disp_set_video_mode(13);
#endif
#ifdef VERSION_EU
    rect[3] = 512;
#else
    rect[3] = 480;
#endif
    g_gtmenu_disp_draw0_isbg[0] = g_gtmenu_disp_draw0_isbg[92] = 0;
    disp_reset_and_apply();
    DrawSync(0);
    ClearImage(rect, 0, 0, 0);
    DrawSync(0);
    init_menu_ot_pools(g_gtmenu_gfx_pool_config.ot_len, g_gtmenu_gfx_pool_config.prim_buf_size);
    upload_kanji_vram();
    load_menu_fonts(14);
#ifdef VERSION_WEST
    pulse_box_reset_west();
    pulse_box_reset();
#else
    pulse_box_reset();
    page_pulse_reset();
#endif
}
