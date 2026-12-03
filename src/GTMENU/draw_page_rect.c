#include "gt_render.h"
#include "gtmenu_internal.h"

struct PageFillRect {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
};

void draw_page_rect(unsigned int *ot, unsigned int color, struct PageFillRect r)
{
    unsigned int *p = g_gtmenu_pkt_ptr;
    unsigned int link = (unsigned int)p << 8;
    unsigned int ot_next;

    g_gtmenu_pkt_ptr = p + 4;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, p, 2);
    ((unsigned char *)p)[3] = 3;
    p[1] = color | 0x60000000;
    ((unsigned short *)p)[4] = r.x;
    ((unsigned short *)p)[5] = r.y;
    ((unsigned short *)p)[6] = r.w;
    ((unsigned short *)p)[7] = r.h;
}
