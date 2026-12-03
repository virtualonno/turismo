/* Draws a page image whose texture the page state already holds as a sprite at the page
   cursor (at the right margin for flag 0x40), advances the cursor and returns where it drew. */
#include "page_node.h"
#include "page_layout_types.h"

#define LINK_PRIM(ot, p) { \
    unsigned int _tmp; \
    unsigned int _sh = (unsigned int)(p) << 8; \
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(_tmp) : "r"(ot)); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_tmp), "r"(p) : "memory"); \
}

extern MenuPageCursorState g_gtmenu_page_cursor_state;

void add_page_link_rect(struct PageLinkRectBounds, struct PageLinkSource *);

PageCursorPoint draw_page_cached_image(void *ot, PageImage *image)
{
    PageCursorPoint pos;
    struct PageLinkRectBounds rect;
    SprtPrim *sprt;
    TpagePrim *tpage;

    if (image->flags & 0x40)
        g_gtmenu_page_cursor_state.cur_x = (g_gtmenu_page_cursor_state.font.right -= image->size.dim.w);

    sprt = (SprtPrim *)g_gtmenu_pkt_ptr;
    g_gtmenu_pkt_ptr = (unsigned int *)(sprt + 1);
    LINK_PRIM(ot, sprt);
    sprt->len = 4;
    sprt->code = 0x64808080;
    pos.x = g_gtmenu_page_cursor_state.cur_x;
    rect.x = sprt->x = g_gtmenu_page_cursor_state.cur_x;
    pos.y = g_gtmenu_page_cursor_state.cur_y;
    rect.y = sprt->y = g_gtmenu_page_cursor_state.cur_y;
    rect.w = sprt->w = image->size.dim.w;
    rect.h = sprt->h = image->size.dim.h;
    sprt->u = g_gtmenu_page_cursor_state.tex.tu;
    sprt->v = g_gtmenu_page_cursor_state.tex.tv;
    sprt->clut = g_gtmenu_page_cursor_state.tex.u.r.clut;

    tpage = (TpagePrim *)g_gtmenu_pkt_ptr;
    g_gtmenu_pkt_ptr = (unsigned int *)(tpage + 1);
    LINK_PRIM(ot, tpage);
    tpage->len = 1;
    tpage->code = g_gtmenu_page_cursor_state.tex.u.r.tpage | 0xe1000200;
    if (g_gtmenu_page_cursor_state.flags & 0x100)
        add_page_link_rect(rect, (struct PageLinkSource *)g_gtmenu_page_cursor_state.f64);
    g_gtmenu_page_cursor_state.flags |= (unsigned short)image->flags;
    g_gtmenu_page_cursor_state.f70 = (g_gtmenu_page_cursor_state.cur_x += rect.w);
    g_gtmenu_page_cursor_state.f72 = rect.y + rect.h;
    return pos;
}
