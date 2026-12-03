#include "gt_render.h"
#include "page_layout_types.h"
#include "gtmenu_internal.h"


void draw_link_underline(void *ot, PageLinkUnderlineRect r)
{
    GpuLineF2 *p1 = g_gtmenu_pkt_ptr;
    unsigned int col = g_gtmenu_page_cur_text_color;
    GpuLineF2 *p2;

    g_gtmenu_pkt_ptr = p1 + 1;
    {
        unsigned int ot_next;
        unsigned int sh = (unsigned int)p1 << 8;
        __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p1) : "memory");
    }
    p1->len = 3;
    p1->color = col | 0x40000000U;
    p1->x0 = r.x + 1;
    p1->y0 = r.y + r.h - 2;
    p1->x1 = r.x + r.w - 2;
    p1->y1 = r.y + r.h - 2;

    p2 = g_gtmenu_pkt_ptr;
    g_gtmenu_pkt_ptr = p2 + 1;
    {
        unsigned int sh = (unsigned int)p2 << 8;
        unsigned int ot_next;
        __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p2) : "memory");
    }
    p2->len = 3;
    p2->color = col | 0x62000000U;
    p2->x0 = r.x;
    p2->y0 = r.y + r.h - 3;
    p2->x1 = r.w;
    p2->y1 = 3;
}
