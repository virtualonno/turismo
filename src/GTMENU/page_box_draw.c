/* Draws a page box once: a grey (or, with flag 0x1000000, black) tile of the box's
   size centred between the margins on its own line, moving the cursor below it. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gt_render.h"
#include "page_node.h"
#include "page_layout_types.h"

typedef struct {
    u_long tag;
    u_long rgbc;
    short x0, y0;
    short w, h;
} TileRect;

extern MenuPageCursorState g_gtmenu_page_cursor_state;

void draw_page_box(u_long *ot, PageBox *box)
{
    unsigned int color = 0x808080;
    short left = g_gtmenu_page_cursor_state.font.left;
    short right = g_gtmenu_page_cursor_state.font.right;
    RECT r;
    TileRect *p;

    if (box->flags & 0x80000000)
        return;
    box->flags |= 0x80000000;
    if (box->flags & 0x1000000)
        color = 0;
    if (g_gtmenu_page_cursor_state.cur_x != left) {
        g_gtmenu_page_cursor_state.cur_y += g_gtmenu_page_cursor_state.font.h;
        g_gtmenu_page_cursor_state.cur_x = left;
    }
    r.w = box->w;
    r.h = box->h;
    r.x = left + (right - left - r.w) / 2;
    r.y = g_gtmenu_page_cursor_state.cur_y += 4;
    g_gtmenu_page_cursor_state.cur_y += r.h + 4;
    p = (TileRect *)g_gtmenu_pkt_ptr;
    g_gtmenu_pkt_ptr = (unsigned int *)(p + 1);
    {
        unsigned int ot_next;
        unsigned int link = (unsigned int)p << 8;
        __asm__ volatile ("lwl %0, 2(%1)" : "=&r"(ot_next) : "r"(ot) : "memory");
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(link), "r"(ot) : "memory");
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");
    }
    setlen(p, 3);
    p->rgbc = color | 0x62000000;
    p->x0 = r.x;
    p->y0 = r.y;
    p->w = r.w;
    p->h = r.h;
}
