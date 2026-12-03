/* Adds a draw-mode packet selecting a font's texture page to an ordering table. */
#include "menu_font.h"
#include "gt_render.h"
#include "gtmenu_internal.h"


void font_add_tpage(MenuFont *font, unsigned int *ot)
{
    unsigned int stat = *(volatile unsigned int *)0x1f801814;
    unsigned int cmd = font->tpage | (stat & 0x200) | 0xe1000000;
    unsigned int *p = g_gtmenu_pkt_ptr;
    unsigned int link = (unsigned int)p << 8;
    unsigned int ot_next;

    g_gtmenu_pkt_ptr = p + 2;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, p, 2);
    ((unsigned char *)p)[3] = 1;
    p[1] = cmd;
}
