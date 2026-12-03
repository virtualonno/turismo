#include "gt_crt.h"
#include "nav_rect.h"
#include "page_draw.h"
#include "heap.h"
#include "gtmenu_internal.h"
#include "link_area.h"
#include "font_glyph.h"
#include "screen_rect.h"

extern PageBodyFontConfig g_gtmenu_page_body_font_cfg;
extern NavRect *g_gtmenu_nav_rects;
extern int g_gtmenu_nav_rect_count;

void init_page_layout(void)
{
    crt_memset(&g_gtmenu_page_doc_list, 0, sizeof(g_gtmenu_page_doc_list));
    g_gtmenu_nav_rects = 0;
    g_gtmenu_nav_rect_count = 0;
    g_gtmenu_page_doc_list.font_w = g_gtmenu_page_body_font_cfg.w;
    g_gtmenu_page_doc_list.has_hit_rects = 0;
    g_gtmenu_page_doc_list.font_h = g_gtmenu_page_body_font_cfg.h;
    g_gtmenu_page_doc_list.font_dy = g_gtmenu_page_body_font_cfg.dy;
    g_gtmenu_page_doc_list.font_attr = g_gtmenu_page_body_font_cfg.f6;
}

void page_layout_free(void)
{
    free_page_nodes();
    heap_free(*(void **)&g_gtmenu_page_doc_list);
    free_page_anchors();
}

struct Item {
    struct Item *next;
    char pad[32];
    unsigned int type;
    unsigned short x, y, w, h;
};
struct Group {
    struct Group *next;
    unsigned short x, y;
    char pad[32];
    struct Item *items;
};
struct RectList {
    int count;
    struct MenuBoundingRect rect[1];
};
int page_widget_rect_count_eu(void);
int page_widget_fill_rects();
void set_cursor_rect_list(struct CursorRectListBuf *rect_list);
struct MenuBoundingRect circle_to_bounding_rect(int pt, int r);

int page_build_hit_rects(void)
{
    struct RectList *list;
    int base, first;
    int i;
    struct Group *g;
    struct Item *it;
    struct MenuBoundingRect c;

    list = (struct RectList *)get_default_cursor_rect_list_eu();
    base = page_widget_rect_count_eu();
    list->count = count_link_areas() + base;
    page_widget_fill_rects(list->rect, 0);
    i = 0;
    g = (struct Group *)g_gtmenu_link_group_list.head;
    first = base;
    while (g != 0) {
        it = g->items;
        while (it != 0) {
            switch (it->type) {
            case AREA_RECT:
                list->rect[first + i].x = g->x + it->x;
                list->rect[first + i].y = g->y + it->y;
                list->rect[first + i].w = g->x + it->w - list->rect[first + i].x;
                list->rect[first + i].h = g->y + it->h - list->rect[first + i].y;
                break;
            case AREA_CIRCLE: {
                union { struct { short x, y; } p; int word; } pt;
                pt.p.x = it->w;
                pt.p.y = it->h;
                c = circle_to_bounding_rect(pt.word, it->x);
                list->rect[first + i].x = g->x + c.x;
                list->rect[first + i].y = g->y + c.y;
                list->rect[first + i].w = c.w;
                list->rect[first + i].h = c.h;
                break;
            }
            case AREA_POLY:
                break;
            }
            it = it->next;
            i++;
        }
        g = g->next;
    }
    g_gtmenu_nav_rects_built = 1;
    set_cursor_rect_list(0);
    return 1;
}

void page_invalidate_hit_rects(void)
{
    g_gtmenu_nav_rects_built = 0;
}

extern int g_gtmenu_press_button_blink_timer;

int menu_font_measure_text(int unused_mode, char *text);
void menu_font_select(int id);
void menu_font_set_color(int color);
void menu_font_draw_text(int ot, int x, int y, char *str_in);

void draw_press_button(int ot)
{
    char *msg = "Press Button";
    int w = menu_font_measure_text(0, msg);
    int x = (640 - w) / 2;
    menu_font_select(MENU_FONT_16);
    if (g_gtmenu_press_button_blink_timer >= 14) {
        menu_font_set_color(0x00ffffff);
    } else {
        menu_font_set_color(0);
    }
#ifdef VERSION_EU
    menu_font_draw_text(ot, x, 376, msg);
#else
    menu_font_draw_text(ot, x, 360, msg);
#endif
    g_gtmenu_press_button_blink_timer++;
    if (g_gtmenu_press_button_blink_timer >= 28) {
        g_gtmenu_press_button_blink_timer = 0;
    }
}

void *draw_filled_rect(unsigned int *ot, unsigned int *rect, unsigned int color);

void draw_pal_letterbox(int ot)
{
    ScreenRect r;
    ScreenRect top_bar;
    ScreenRect bot_bar;

    top_bar.x0 = 0;
    top_bar.y0 = 0;
    top_bar.x1 = 639;
    top_bar.y1 = 15;
    r = top_bar;
    draw_filled_rect((unsigned int *)ot, (unsigned int *)&r, 0);
    bot_bar.x0 = 0;
    bot_bar.y0 = 496;
    bot_bar.x1 = 639;
    bot_bar.y1 = 511;
    r = bot_bar;
    draw_filled_rect((unsigned int *)ot, (unsigned int *)&r, 0);
}
