#include "car_list.h"
#include "font_glyph.h"
extern signed char g_gtmenu_scroll_list_focused;
#ifdef VERSION_US
extern char g_gtmenu_us_loc_nothing_label[];
#elif defined(VERSION_EU)
extern char g_gtmenu_eu_loc_nothing_label[];
#endif
int get_menu_accent_color(void);
void scroll_list_draw_car_row(int ot, int x, int y, int width, struct CarListItem *item);
void scroll_list_draw_part_row();
void menu_font_select(int);
void menu_font_set_color(int);
int menu_font_measure_text(int, const char *);
int menu_font_draw_text();
void add_draw_area(void *ot, void *rect);
void draw_selection_bar(int, int, int, int, int);
void *draw_filled_rect(unsigned int *ot, unsigned int *rect, unsigned int color);

typedef union {
    struct {
        short x;
        short y;
        short w;
        short h;
    } s;
    int w[2];
} ScrollListViewRect;

typedef struct ScrollListNode {
    int f0;
    struct ScrollListNode *next;
    unsigned char type;
} ScrollListNode;

typedef struct {
    int f0;
    ScrollListViewRect box;
    int f0c;
    ScrollListNode **head;
    short sel;
    short scroll_y;
} ScrollListMenu;

int scroll_list_draw_gtmenu(int ot, ScrollListMenu *menu)
{
    ScrollListViewRect box = menu->box;
    ScrollListViewRect full;
    ScrollListViewRect r;
    int step = 30;
    int sel_y = menu->scroll_y + menu->sel * step;
    int bx = box.s.x;
    int y;
    ScrollListNode *head;

    {
        ScrollListViewRect top_edge, left_edge, right_edge, bot_edge;
        unsigned int x0, y0;

        top_edge.s.x = menu->box.s.x;
        top_edge.s.y = menu->box.s.y;
        top_edge.s.w = menu->box.s.x + menu->box.s.w - 1;
        top_edge.s.h = menu->box.s.y + 1;
        r = top_edge;
        draw_filled_rect(ot, &r, 0x8080);

        left_edge.s.x = menu->box.s.x;
        left_edge.s.y = menu->box.s.y;
        left_edge.s.w = menu->box.s.x + 1;
        left_edge.s.h = menu->box.s.y + menu->box.s.h - 1;
        r = left_edge;
        draw_filled_rect(ot, &r, 0x8080);

        x0 = (unsigned short)menu->box.s.x;
        right_edge.s.x = menu->box.s.w + x0;
        right_edge.s.y = menu->box.s.y;
        right_edge.s.w = menu->box.s.x + menu->box.s.w + 1;
        right_edge.s.h = menu->box.s.y + menu->box.s.h + 1;
        r = right_edge;
        draw_filled_rect(ot, &r, 0x8080);

        sel_y += 30;
        bot_edge.s.x = menu->box.s.x;
        y0 = (unsigned short)menu->box.s.y;
        bot_edge.s.y = menu->box.s.h + y0;
        bot_edge.s.w = menu->box.s.x + menu->box.s.w - 1;
        bot_edge.s.h = menu->box.s.y + menu->box.s.h + 1;
        r = bot_edge;
        draw_filled_rect(ot, &r, 0x8080);
    }

    full.w[0] = 0;
    full.s.w = 0x27f;
    full.s.h = 0x1df;
    add_draw_area(ot, &full);

    if (box.s.y + box.s.h < sel_y) {
        menu->scroll_y -= sel_y - (box.s.y + box.s.h);
    } else if (sel_y - step < box.s.y) {
        menu->scroll_y += box.s.y - (sel_y - step);
    }

    head = *menu->head;
    y = menu->scroll_y;
    if (head != 0) {
        ScrollListNode *node = head;
        int idx = 0;
        int one = 1;
        do {
            int t = node->type;
            if (t == 0) {
                scroll_list_draw_car_row(ot, bx, y, box.w[1], (struct CarListItem *)node);
            } else if (t == one) {
                scroll_list_draw_part_row(ot, bx, y, box.w[1], node);
            }
            if (g_gtmenu_scroll_list_focused != 0) {
                if (idx == menu->sel) {
                    draw_selection_bar(ot, bx + 2, y + 1, box.w[1], get_menu_accent_color());
                }
            }
            y += step;
            node = node->next;
            bx = box.s.x;
            idx++;
        } while (node != 0);
    } else {
#ifdef VERSION_US
        const char *msg = g_gtmenu_us_loc_nothing_label;
#elif defined(VERSION_EU)
        const char *msg = g_gtmenu_eu_loc_nothing_label;
#else
        char msg[] = "Nothing!";
#endif
        int w = menu_font_measure_text(1, msg);
        int mx = menu->box.s.x + (menu->box.s.w - w) / 2;
        int my = menu->box.s.y + menu->box.s.h / 2 - 20;
        menu_font_set_color(0x808080);
        menu_font_select(MENU_FONT_24);
        menu_font_draw_text(ot, mx, my, msg);
    }
    add_draw_area(ot, &menu->box);
}
