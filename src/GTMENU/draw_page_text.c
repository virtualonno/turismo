#include "page_draw.h"
#include "page_layout_types.h"

typedef struct {
    int f0;
    int flags;
    int f8;
    unsigned char *text;
    int len;
} PageTextDrawNode;

extern PageBounds g_gtmenu_page_default_bounds;
extern MenuPageCursorState g_gtmenu_page_cursor_state;

void draw_link_underline(void *, PageLinkUnderlineRect);
void add_page_link_rect();

void draw_page_text(void *ot, PageTextDrawNode **node_p)
{
    int saved_color = g_gtmenu_page_cursor_state.cur_color;
    unsigned short fh = g_gtmenu_page_cursor_state.font.h;
    unsigned short line_h = g_gtmenu_page_cursor_state.font.dy + fh;
    int total_w = (*node_p)->len * g_gtmenu_page_cursor_state.font.w / 2;
    short fw = g_gtmenu_page_cursor_state.font.w;
    int idx = 0;
    PageLinkUnderlineRect r = { 0, 0, 0, 0 };

    if ((*node_p)->flags & 0x80000000) {
        return;
    }
    (*node_p)->flags |= 0x80000000;

    if (*g_gtmenu_page_cursor_state.f68 == 0x8001) {
        apply_text_align();
    }

    g_gtmenu_page_cursor_state.cur_x = page_align_x(total_w);
    r.x = g_gtmenu_page_cursor_state.cur_x;
    r.y = g_gtmenu_page_cursor_state.cur_y;

    if (g_gtmenu_page_cursor_state.flags & 0x100) {
        g_gtmenu_page_cursor_state.cur_color = g_gtmenu_page_cursor_state.link_color;
    }

    while ((*node_p)->text[idx] != 0) {
        if ((*node_p)->text[idx] & 0x80) {
            unsigned short code = (((*node_p)->text[idx] << 8) | (*node_p)->text[idx + 1]) & 0x7f7f;
            draw_outlined_glyph(jis_to_sjis(code), ot, (fw & 0xffff) | ((fh & 0xffff) << 16), 1);
            idx += 2;
            g_gtmenu_page_cursor_state.cur_x += fw;
        } else {
            idx++;
            g_gtmenu_page_cursor_state.cur_x += fw / 2;
        }

        if ((int)g_gtmenu_page_cursor_state.cur_x + fw >= g_gtmenu_page_cursor_state.font.right) {
            g_gtmenu_page_cursor_state.cur_y += line_h;
            r.h = g_gtmenu_page_cursor_state.cur_y - r.y;
            r.w = g_gtmenu_page_cursor_state.cur_x - r.x;
            end_image_wrap();
            g_gtmenu_page_cursor_state.cur_x = g_gtmenu_page_cursor_state.font.left;

            if (g_gtmenu_page_cursor_state.flags & 0x100) {
                draw_link_underline(ot, r);
                add_page_link_rect(r, g_gtmenu_page_cursor_state.f64);
            }
            if (g_gtmenu_page_cursor_state.flags & 0x40000) {
                draw_link_underline(ot, r);
            }

            g_gtmenu_page_cursor_state.cur_x = page_align_x(total_w - idx * fw);
            r.x = g_gtmenu_page_cursor_state.cur_x;
            if (g_gtmenu_page_cursor_state.flags & 0xc0) {
                r.y = g_gtmenu_page_cursor_state.cur_y;
            } else if (g_gtmenu_page_cursor_state.flags & 0x38) {
                g_gtmenu_page_cursor_state.flags &= ~0x38;
                g_gtmenu_page_cursor_state.cur_y = g_gtmenu_page_cursor_state.f72;
                r.y = g_gtmenu_page_cursor_state.cur_y;
                g_gtmenu_page_cursor_state.font.left = g_gtmenu_page_default_bounds.left;
                g_gtmenu_page_cursor_state.cur_x = g_gtmenu_page_default_bounds.left;
                r.x = g_gtmenu_page_default_bounds.left;
            }
            if (g_gtmenu_page_cursor_state.cur_y >= g_gtmenu_page_cursor_state.bottom) {
                break;
            }
        }
    }

    r.w = g_gtmenu_page_cursor_state.cur_x - r.x;
    r.h = g_gtmenu_page_cursor_state.cur_y - r.y;
    if (r.h == 0) {
        r.h = line_h;
    }

    if (g_gtmenu_page_cursor_state.flags & 0x100) {
        draw_link_underline(ot, r);
        g_gtmenu_page_cursor_state.cur_color = saved_color;
        add_page_link_rect(r, g_gtmenu_page_cursor_state.f64);
    }
    if (g_gtmenu_page_cursor_state.flags & 0x40000) {
        draw_link_underline(ot, r);
    }
    if (*g_gtmenu_page_cursor_state.f68 == 0x8001 && (g_gtmenu_page_cursor_state.f6C->flags & 0x40)) {
        g_gtmenu_page_cursor_state.font.right = g_gtmenu_page_default_bounds.right;
    }
    g_gtmenu_page_cursor_state.flags &= ~0x20;
}
