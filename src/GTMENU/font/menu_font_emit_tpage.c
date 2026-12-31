#include "graphics/gt_render.h"
#include "hw/psx_hw.h"
#include "../gtmenu_internal.h"
#include "../gtmenu_data_externs.h"


unsigned int *menu_font_emit_tpage(unsigned int *ot)
{
    unsigned int stat = *(volatile unsigned int *)GPU_STATUS_ADDR;
    unsigned int cmd = g_gtmenu_ascii_font_tpage;
    unsigned int *p;
    unsigned int link;
    unsigned int ot_next;

    cmd |= stat & 0x200;
    cmd |= 0xe1000000U;
    cmd &= ~0x400U;
    p = g_gpu_pkt_ptr;
    p[0] = 0x01000000;
    link = (unsigned int)p << 8;
    p[1] = cmd;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, p, 2);
    g_gpu_pkt_ptr = p + 2;
    return p;
}

/* Starts a run of ASCII menu-font text: emits its texture page into the
   ordering table and sets the pen position. */


static unsigned int *menu_font_begin_draw(unsigned int *ot, int x, int y)
{
    unsigned int *tail;

    tail = menu_font_emit_tpage(ot);
    g_gtmenu_ascii_font_ot_tail = tail;
    *(short *)&g_gtmenu_ascii_font_pen_x = x;
    *(short *)&g_gtmenu_ascii_font_pen_y = y;
    return tail;
}
