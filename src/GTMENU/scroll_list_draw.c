#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "car_list.h"
#include "font_glyph.h"
#include "heap.h"
#include "page_draw.h"
#include "scroll_list.h"
#include "gtmenu_internal.h"

extern char g_gtmenu_scroll_list_focused;

#ifdef VERSION_US
extern char g_gtmenu_us_loc_nothing_label[];
#elif defined(VERSION_EU)
extern char g_gtmenu_eu_loc_nothing_label[];
#endif
int get_menu_accent_color(void);
void scroll_list_draw_car_row(int ot, int x, int y, int width, struct CarListItem *item);
void scroll_list_draw_part_row(void *ctx, int x, int y, int width, void *item);
void menu_font_select(int id);
void menu_font_set_color(int color);
int menu_font_measure_text(int unused_mode, char *text);
void menu_font_draw_text(int ot, int x, int y, char *str_in);
void add_draw_area(void *ot, RECT *rect);
void draw_selection_bar(int ot, int x, int y, int w, int slow);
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

static int scroll_list_draw_gtmenu(int ot, ScrollListMenu *menu)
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

typedef struct {
    int items_head;
    int stride_flags;
    int count;
} ScrollListData;

typedef struct {
    int widget_type;
    short x, y, w, h;
    int draw_callback;
    ScrollListData *list;
    short sel;
    short scroll_y;
} ScrollListWidget;

typedef struct {
    unsigned int type;
    int ot;
    int data_hi;
    int buttons;
} ScrollListEvent;
int g_gtmenu_scroll_list_primary = 0;
int g_gtmenu_scroll_list_secondary = 0;
char g_gtmenu_scroll_list_price_mode = 0;
char g_gtmenu_scroll_list_focused = 0;
static short g_gtmenu_scroll_list_input_mode = 0;
short g_gtmenu_scroll_list_saved_sel = 0;
static short g_gtmenu_scroll_list_reserved = 0;
int g_gtmenu_text_brightness_scale = 7;
#if defined(VERSION_US) || defined(VERSION_EU)
int g_gtmenu_scroll_list_align_padding = 0;
#endif
#if defined(VERSION_US)
#define ALLOC_RECT_OBJECT scroll_list_alloc_gtmenu
#elif defined(VERSION_EU)
#define ALLOC_RECT_OBJECT scroll_list_alloc_gtmenu
#else
#define ALLOC_RECT_OBJECT scroll_list_alloc_gtmenu
#endif
struct ScrollListObject *ALLOC_RECT_OBJECT(void);
void menu_play_sfx_gtmenu(int id);
int scroll_list_deactivate(void);
void load_menu_page(char *page_name);
int on_menu_page_enter(char *name);
char *get_back_page(void);

static void scroll_list_event_gtmenu(ScrollListEvent *event)
{
    int step = 30;
    int page = ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->h / step;

    switch (event->type) {
    case MENU_EVENT_DRAW:
        draw_menu_page(event->ot);
        break;
    case MENU_EVENT_PAD_PRESS:
    case MENU_EVENT_PAD_REPEAT:
        if (event->buttons & 0xf0) {
            if (event->buttons & 0x10) {
                if (((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel > 0) {
                    ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel--;
                    menu_play_sfx_gtmenu(0);
                } else {
                    menu_play_sfx_gtmenu(6);
                }
            } else if (event->buttons & 0x40) {
                if (((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel < ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->list->count - 1) {
                    ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel++;
                    menu_play_sfx_gtmenu(0);
                } else {
                    menu_play_sfx_gtmenu(6);
                }
            } else if (event->buttons & 0x80) {
                if (*(signed char *)&g_gtmenu_scroll_list_input_mode == 2) {
                    menu_play_sfx_gtmenu(0);
                    scroll_list_deactivate();
                }
            }
        } else if (event->buttons & 0xa00) {
            ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel += page;
            if (((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel >= ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->list->count) {
                menu_play_sfx_gtmenu(6);
                ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel = ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->list->count - 1;
            } else {
                menu_play_sfx_gtmenu(0);
            }
        } else if (event->buttons & 0x500) {
            ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel -= page;
            if (((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel < 0) {
                menu_play_sfx_gtmenu(6);
                ((ScrollListWidget *)g_gtmenu_scroll_list_primary)->sel = 0;
            } else {
                menu_play_sfx_gtmenu(0);
            }
        } else if (event->buttons & 0x9000) {
            if (*(signed char *)&g_gtmenu_scroll_list_input_mode != 2) {
                menu_play_sfx_gtmenu(3);
                scroll_list_deactivate();
            } else {
                menu_play_sfx_gtmenu(3);
                scroll_list_deactivate();
                on_menu_page_enter(get_back_page());
                load_menu_page(get_back_page());
            }
        } else if (event->buttons & 0x6000) {
            ScrollListWidget *m;
            scroll_list_deactivate();
            m = (ScrollListWidget *)g_gtmenu_scroll_list_primary;
            g_gtmenu_scroll_list_saved_sel = m->sel;
            car_list_select_item(m->sel);
        }
        break;
    }
}

void scroll_list_activate_gtmenu(int input_mode)
{
    int previous_handler;

    previous_handler = *(int *)(char *)&g_gtmenu_active_event_handler;
    *(int *)(char *)&g_gtmenu_active_event_handler = (int)scroll_list_event_gtmenu;
    *(char *)&g_gtmenu_scroll_list_input_mode = input_mode;
    *(char *)&g_gtmenu_scroll_list_focused = 1;
    g_gtmenu_scroll_list_prev_handler = previous_handler;
}

int scroll_list_render_gtmenu(int ot, int widget)
{
    int draw_fn;
    int result;

    draw_fn = ((struct ScrollListObject *)widget)->draw_callback;
    if (draw_fn != 0) {
        result = ((int (*)())draw_fn)(ot, widget);
    } else {
        result = scroll_list_draw_gtmenu(ot, widget);
    }
    return result;
}

struct ScrollListObject *scroll_list_create_gtmenu(struct ScrollListRect *r, int list_ptr, char price_mode)
{
    struct ScrollListObject *p = ALLOC_RECT_OBJECT();

    if (p == 0) {
        return 0;
    }
    g_gtmenu_scroll_list_price_mode = price_mode;
    p->type = 3;
    p->r = *r;
    p->list_ptr = list_ptr;
    p->scroll_y = r->y;
    p->draw_callback = 0;
    return p;
}

void scroll_list_free_gtmenu(void *p)
{
    heap_free(p);
}

int scroll_list_is_active_gtmenu(void)
{
    int focused;

    focused = *(char *)&g_gtmenu_scroll_list_focused;
    return focused;
}

void scroll_list_set_active_gtmenu(int focused)
{
    g_gtmenu_scroll_list_focused = focused;
}

int scroll_list_has_items_gtmenu(int slot_index)
{
    int widget_ptr;

    if (slot_index != 0) {
        widget_ptr = g_gtmenu_scroll_list_secondary;
    } else {
        widget_ptr = g_gtmenu_scroll_list_primary;
    }
    return (unsigned char)(*(int *)*(int *)(widget_ptr + 0x10) != 0);
}

void scroll_list_set_slot_gtmenu(int widget_ptr, int slot_index)
{
    if (slot_index == 0) {
        g_gtmenu_scroll_list_primary = widget_ptr;
    } else {
        g_gtmenu_scroll_list_secondary = widget_ptr;
    }
}

int scroll_list_get_slot(int use_secondary)
{
    int slot_ptr;

    if (use_secondary != 0) {
        slot_ptr = g_gtmenu_scroll_list_secondary;
    } else {
        slot_ptr = g_gtmenu_scroll_list_primary;
    }
    return slot_ptr;
}

/* Set the selected row of the page's first or second scroll list. */

void scroll_list_set_selected(int secondary, int sel)
{
    ScrollList *list;

    if (secondary == 0) {
        list = (ScrollList *)g_gtmenu_scroll_list_primary;
    } else {
        list = (ScrollList *)g_gtmenu_scroll_list_secondary;
    }
    list->sel = sel;
}

/* Give the page's first scroll list back the selected row saved when it was left. */


void scroll_list_restore_selected(void)
{
    ((ScrollList *)g_gtmenu_scroll_list_primary)->sel = g_gtmenu_scroll_list_saved_sel;
}
