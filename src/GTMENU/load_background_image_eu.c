#include "gt_config.h"
#if GT_LOCALE_EU
/* Loads a background TIM into VRAM and draws it 16 lines lower than the other builds do. */
#include "heap.h"
#include "gtmenu_internal.h"

extern unsigned char g_gtmenu_eu_bg_redraw_flag;
void load_background_tim(int *tim, unsigned int clut_xy, unsigned int img_xy);
void draw_background_tiles(int unused, short y_off);

int load_and_draw_background_tim_eu(const char *name, unsigned int clut_xy, unsigned int img_xy)
{
    unsigned int clut_pos;
    unsigned int img_pos;
    void *tim;

    clut_pos = (clut_xy & 0xffff) | ((clut_xy >> 16) << 16);
    img_pos = (img_xy & 0xffff) | ((img_xy >> 16) << 16);
    tim = menu_img_load(name);
    load_background_tim((int *)tim, clut_pos, img_pos);
    heap_free(tim);
    g_gtmenu_eu_bg_redraw_flag = 0;
    draw_background_tiles(0, 0x10);
    return 0;
}
#endif
