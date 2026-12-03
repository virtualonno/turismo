#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gt_render.h"
#include "heap.h"
#include "link_area.h"
#include "page_draw.h"
#include "page_layout_types.h"
#include "page_node.h"
#include "page_table.h"
#include "gtmenu_internal.h"

extern PageLayout g_gtmenu_page_layout;

void draw_page_nodes(void *ot, PageNode **head);
void draw_page_text(void *ot, PageTextDrawNode **node_p);
void draw_page_rect(unsigned int *ot, unsigned int color, PageRect r);
void measure_page_table(LayoutTable **table);
void draw_page_table_borders(void *ot, PageTableBorderLayout **table_p);

void draw_page_table(void *ot, PageTable **table_p)
{
    PageTable *tbl = *table_p;
    short pad = tbl->cellpad;
    short spc = tbl->cellspace;
    unsigned short border = tbl->border;
    short saved_left = g_gtmenu_page_layout.font.left;

    if (tbl->flags & 0x80000000) {
        return;
    }
    tbl->flags |= 0x80000000;
    g_gtmenu_page_layout.flags |= 0x200;
    g_gtmenu_page_layout.saved = g_gtmenu_page_layout.cur;

    measure_page_table((LayoutTable **)table_p);
    if ((*table_p)->flags & 0x800) {
        draw_page_table_borders(ot, (PageTableBorderLayout **)table_p);
    }

    if ((*table_p)->caption != 0) {
        g_gtmenu_page_layout.cur.x += ((*table_p)->w - (*table_p)->caption_len * (g_gtmenu_page_layout.font.w / 2)) / 2;
        if ((*table_p)->flags & 0x20) {
            g_gtmenu_page_layout.cur.y += (*table_p)->h + pad * 2;
        }
        draw_page_text(ot, (PageTextDrawNode **)table_p);
        if ((*table_p)->flags & 0x20) {
            g_gtmenu_page_layout.cur.y = g_gtmenu_page_layout.saved.y;
        }
    }

    g_gtmenu_page_layout.cur.x = g_gtmenu_page_layout.font.left + (pad + border + spc);
    g_gtmenu_page_layout.cur.y += pad + border + spc;
    g_gtmenu_page_layout.saved = g_gtmenu_page_layout.cur;

    {
        int col = 0;
        int row = 0;
        PageCell *cell;
        PageCell *next;
        for (cell = (*table_p)->head, next = cell->next; cell != 0; cell = next, next = cell->next) {
            PageRect r;
            PageCursorPoint orig;
            r.x = g_gtmenu_page_layout.cur.x;
            r.y = g_gtmenu_page_layout.cur.y;
            orig = g_gtmenu_page_layout.cur;
            if (cell->flags & 0x8000) {
                g_gtmenu_page_layout.flags |= 0x10000;
            } else {
                g_gtmenu_page_layout.flags &= ~0x10000;
            }
            g_gtmenu_page_layout.font.left = (g_gtmenu_page_layout.cur.x += pad);
            g_gtmenu_page_layout.cur.y += ((*table_p)->dims[row].h - cell->h) / 2;
            draw_page_nodes(ot, &cell->head);
            if (cell->flags & 0x10000) {
                r.w = (*table_p)->dims[col].w;
                r.h = (*table_p)->dims[row].h;
                draw_page_rect(ot, cell->bg_color, r);
            }
            g_gtmenu_page_layout.cur.x = orig.x + (*table_p)->dims[col].w + spc;
            g_gtmenu_page_layout.cur.y = orig.y;
            col++;
            if (col >= (*table_p)->cols) {
                col = 0;
                g_gtmenu_page_layout.cur.x = g_gtmenu_page_layout.saved.x;
                g_gtmenu_page_layout.cur.y = orig.y + (*table_p)->dims[row].h + spc;
                row++;
            }
        }
        if ((*table_p)->caption != 0 && (cell->flags & 0x20)) {
            g_gtmenu_page_layout.cur.y = g_gtmenu_page_layout.saved.y + (*table_p)->h + (g_gtmenu_page_layout.font.h + g_gtmenu_page_layout.font.dy);
        }
    }
    g_gtmenu_page_layout.font.left = saved_left;
}

/* Draws a page box once: a grey (or, with flag 0x1000000, black) tile of the box's
   size centred between the margins on its own line, moving the cursor below it. */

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
    p = (TileRect *)g_gpu_pkt_ptr;
    g_gpu_pkt_ptr = (unsigned int *)(p + 1);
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

typedef struct {
    unsigned short f0;
    unsigned short f2;
} PageFontDimensions;

extern PageFontDimensions g_gtmenu_page_saved_font_size;
extern PageBounds g_gtmenu_page_default_bounds;
extern PageBodyFontConfig g_gtmenu_page_body_font_cfg;
extern PageFontDimensions g_gtmenu_page_h1_font_size;
extern PageFontDimensions g_gtmenu_page_h2_font_size;
extern PageFontDimensions g_gtmenu_page_h3_font_size;
extern PageFontDimensions g_gtmenu_page_h4_font_size;
extern PageFontDimensions g_gtmenu_page_h5_font_size;

#define SET_FONT(src)                      \
    do {                                   \
        g_gtmenu_page_saved_font_size.f0 = g_gtmenu_page_cursor_state.font.w; \
        g_gtmenu_page_saved_font_size.f2 = g_gtmenu_page_cursor_state.font.h; \
        g_gtmenu_page_cursor_state.font.w = (src).f0;      \
        g_gtmenu_page_cursor_state.font.h = (src).f2;      \
    } while (0)

void apply_page_tag(TagNode *node)
{
    unsigned short w = g_gtmenu_page_cursor_state.font.w;
    int h = g_gtmenu_page_cursor_state.font.h;
    int dy = g_gtmenu_page_cursor_state.font.dy;
    short left = g_gtmenu_page_cursor_state.font.left;
    unsigned char code = node->tag;
    int line_h;
    code -= 8;
    line_h = dy + h;
    if (node->flags & 0x80000000) {
        return;
    }
    node->flags |= 0x80000000;

    if (code & 0x80) {
        switch (code & 0x7f) {
        case PAGE_TAG_ANCHOR:
            g_gtmenu_page_cursor_state.flags &= ~0x100;
            break;
        case PAGE_TAG_MAP:
            g_gtmenu_page_cursor_state.flags &= ~0x1000;
            break;
        case PAGE_TAG_BOLD:
        case PAGE_TAG_BOLD_11:
        case PAGE_TAG_STRONG:
            g_gtmenu_page_cursor_state.flags &= ~0x10000;
            break;
        case PAGE_TAG_ITALIC_02:
        case PAGE_TAG_ITALIC_03:
        case PAGE_TAG_ITALIC_04:
        case PAGE_TAG_ITALIC_06:
        case PAGE_TAG_ITALIC:
        case PAGE_TAG_ITALIC_36:
        case PAGE_TAG_VAR:
            g_gtmenu_page_cursor_state.flags &= ~0x20000;
            break;
        case PAGE_TAG_UNDERLINE:
            g_gtmenu_page_cursor_state.flags &= ~0x40000;
            break;
        case PAGE_TAG_CENTER:
            g_gtmenu_page_cursor_state.flags &= ~1;
            if (g_gtmenu_page_cursor_state.cur_x != left) {
                if (*g_gtmenu_page_cursor_state.f68 == 0x8001) {
                    g_gtmenu_page_cursor_state.cur_y = g_gtmenu_page_cursor_state.f72;
                } else {
                    g_gtmenu_page_cursor_state.cur_y = line_h + g_gtmenu_page_cursor_state.cur_y;
                }
            }
            g_gtmenu_page_cursor_state.cur_x = left;
            break;
        case PAGE_TAG_TABLE:
            g_gtmenu_page_cursor_state.flags &= ~0x200;
            break;
        case PAGE_TAG_H1:
        case PAGE_TAG_H2:
        case PAGE_TAG_H3:
        case PAGE_TAG_H4:
        case PAGE_TAG_H5:
        case PAGE_TAG_H6:
            g_gtmenu_page_cursor_state.font.w = g_gtmenu_page_saved_font_size.f0;
            g_gtmenu_page_cursor_state.font.h = g_gtmenu_page_saved_font_size.f2;
            break;
        }
    } else {
        switch (code & 0x7f) {
        case PAGE_TAG_PARAGRAPH:
            if (*g_gtmenu_page_cursor_state.f68 == 0x8001) {
                g_gtmenu_page_cursor_state.cur_y = g_gtmenu_page_cursor_state.f72;
            } else if (g_gtmenu_page_cursor_state.cur_x != left) {
                g_gtmenu_page_cursor_state.cur_y += (short)line_h * 2;
            } else {
                g_gtmenu_page_cursor_state.cur_y = line_h + g_gtmenu_page_cursor_state.cur_y;
            }
            end_image_wrap();
            g_gtmenu_page_cursor_state.cur_x = left;
            break;
        case PAGE_TAG_BR:
            if (*g_gtmenu_page_cursor_state.f68 == 0x8001) {
                g_gtmenu_page_cursor_state.cur_y = g_gtmenu_page_cursor_state.f72;
            } else {
                g_gtmenu_page_cursor_state.cur_y = line_h + g_gtmenu_page_cursor_state.cur_y;
            }
            end_image_wrap();
            g_gtmenu_page_cursor_state.cur_x = left;
            break;
        case PAGE_TAG_DT:
            if (g_gtmenu_page_cursor_state.cur_y <= g_gtmenu_page_cursor_state.f72) {
                g_gtmenu_page_cursor_state.cur_y = g_gtmenu_page_cursor_state.f72;
                g_gtmenu_page_cursor_state.font.left = g_gtmenu_page_default_bounds.left;
                g_gtmenu_page_cursor_state.font.right = g_gtmenu_page_default_bounds.right;
                left = g_gtmenu_page_default_bounds.left;
            } else if (g_gtmenu_page_cursor_state.cur_x != left) {
                g_gtmenu_page_cursor_state.cur_y = line_h + g_gtmenu_page_cursor_state.cur_y;
            }
            g_gtmenu_page_cursor_state.cur_x = left;
            break;
        case PAGE_TAG_DD:
            if (g_gtmenu_page_cursor_state.cur_y <= g_gtmenu_page_cursor_state.f72) {
                g_gtmenu_page_cursor_state.cur_y = g_gtmenu_page_cursor_state.f72;
                g_gtmenu_page_cursor_state.font.left = g_gtmenu_page_default_bounds.left;
                g_gtmenu_page_cursor_state.font.right = g_gtmenu_page_default_bounds.right;
                left = g_gtmenu_page_default_bounds.left;
            } else if (g_gtmenu_page_cursor_state.cur_x != left) {
                g_gtmenu_page_cursor_state.cur_y = line_h + g_gtmenu_page_cursor_state.cur_y;
            }
            g_gtmenu_page_cursor_state.cur_x = left + (short)w * 6;
            break;
        case PAGE_TAG_BOLD:
        case PAGE_TAG_BOLD_11:
        case PAGE_TAG_STRONG:
            g_gtmenu_page_cursor_state.flags |= 0x10000;
            break;
        case PAGE_TAG_ITALIC_02:
        case PAGE_TAG_ITALIC_03:
        case PAGE_TAG_ITALIC_04:
        case PAGE_TAG_ITALIC_06:
        case PAGE_TAG_ITALIC:
        case PAGE_TAG_ITALIC_36:
        case PAGE_TAG_VAR:
            g_gtmenu_page_cursor_state.flags |= 0x20000;
            break;
        case PAGE_TAG_UNDERLINE:
            g_gtmenu_page_cursor_state.flags |= 0x40000;
            break;
        case PAGE_TAG_CENTER:
            g_gtmenu_page_cursor_state.flags |= 1;
            break;
        case PAGE_TAG_TR:
            g_gtmenu_page_cursor_state.font.left = ((PageFontState *)g_gtmenu_page_cursor_state.f6C)->left;
            break;
        case PAGE_TAG_H1:
            SET_FONT(g_gtmenu_page_h1_font_size);
            break;
        case PAGE_TAG_H2:
            SET_FONT(g_gtmenu_page_h2_font_size);
            break;
        case PAGE_TAG_H3:
            SET_FONT(g_gtmenu_page_h3_font_size);
            break;
        case PAGE_TAG_H4:
            SET_FONT(g_gtmenu_page_h4_font_size);
            break;
        case PAGE_TAG_H5:
            SET_FONT(g_gtmenu_page_h5_font_size);
            break;
        case PAGE_TAG_H6:
            g_gtmenu_page_saved_font_size.f0 = g_gtmenu_page_cursor_state.font.w;
            g_gtmenu_page_saved_font_size.f2 = g_gtmenu_page_cursor_state.font.h;
            g_gtmenu_page_cursor_state.font.w = g_gtmenu_page_body_font_cfg.w;
            g_gtmenu_page_cursor_state.font.h = g_gtmenu_page_body_font_cfg.h;
            break;
        case PAGE_TAG_MAP_OPEN:
            g_gtmenu_page_cursor_state.flags |= 0x1000;
            break;
        }
    }
}
#undef SET_FONT

/* Frees a link area group's areas, and the data a shape 3 area points to. */

enum {
    LINK_FREE_AREA_POLY = 3
};

void free_link_areas(struct LinkAreaGroup *group)
{
    struct LinkArea *area;
    struct LinkArea *next;

    area = group->head;
    while (area != 0) {
        next = area->next;
        if (area->shape == LINK_FREE_AREA_POLY) {
            heap_free(area->coords.ptr[1]);
        }
        heap_free(area);
        area = next;
    }
}
