#include "gt_crt.h"
#include "nav_rect.h"
#include "page_draw.h"
#include "heap.h"
#include "gtmenu_internal.h"
#include "link_area.h"
#include "font_glyph.h"
#include "screen_rect.h"
#include "page_widget.h"
#include "menu_overlays.h"
#include "name_value.h"
#include "rotary_car.h"
#include <ctype.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

void init_page_layout(void)
{
    crt_memset(&g_gtmenu_page_doc_list, 0, sizeof(g_gtmenu_page_doc_list));
    g_gtmenu_nav_rects = 0;
    g_gtmenu_nav_rect_count = 0;
    g_gtmenu_page_doc_list.font_w = g_gtmenu_page_body_font_cfg.w;
    g_gtmenu_page_doc_list.has_hit_rects = 0;
    g_gtmenu_page_doc_list.font_h = g_gtmenu_page_body_font_cfg.h;
    g_gtmenu_page_doc_list.font_dy = g_gtmenu_page_body_font_cfg.dy;
    g_gtmenu_page_doc_list.font_attr = g_gtmenu_page_body_font_cfg.attr;
}

void page_layout_free(void)
{
    free_page_nodes();
    heap_free(*(void **)&g_gtmenu_page_doc_list);
    free_page_anchors();
}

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
    struct LinkAreaGroup *g;
    struct LinkArea *it;
    struct MenuBoundingRect c;

    list = (struct RectList *)get_default_cursor_rect_list_eu();
    base = page_widget_rect_count_eu();
    list->count = count_link_areas() + base;
    page_widget_fill_rects(list->rect, 0);
    i = 0;
    g = g_gtmenu_link_group_list.head;
    first = base;
    while (g != 0) {
        it = g->head;
        while (it != 0) {
            switch ((unsigned int)it->shape) {
            case AREA_RECT:
                list->rect[first + i].x = (unsigned short)g->origin + it->coords.u[0];
                list->rect[first + i].y = ((unsigned int)g->origin >> 16) + it->coords.u[1];
                list->rect[first + i].w = (unsigned short)g->origin + it->coords.u[2] - list->rect[first + i].x;
                list->rect[first + i].h = ((unsigned int)g->origin >> 16) + it->coords.u[3] - list->rect[first + i].y;
                break;
            case AREA_CIRCLE: {
                union { struct { short x, y; } p; int word; } pt;
                pt.p.x = it->coords.u[2];
                pt.p.y = it->coords.u[3];
                c = circle_to_bounding_rect(pt.word, it->coords.u[0]);
                list->rect[first + i].x = (unsigned short)g->origin + c.x;
                list->rect[first + i].y = ((unsigned int)g->origin >> 16) + c.y;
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

/* A new page widget of the given type over a box; its scroll list and link start empty. */

PageWidget *page_widget_alloc(int type, PageWidgetBox *box)
{
    PageWidget *widget = heap_alloc(sizeof(PageWidget));

    /* kept: copying a halfword-aligned RECT gives four halfword moves, not these two words */
    *(PageWidgetBox *)&widget->x = *box;
    widget->list = 0;
    widget->type = type;
    widget->next = 0;
    return widget;
}

const char g_menu_key_27[16] = "CARINFO_NEXT";
const char g_menu_key_26[16] = "CARINFO_PREV";
const char g_menu_key_25[8] = "GOODIES";
const char g_menu_key_24[12] = "REPLAY_DEMO";
const char g_menu_key_23[20] = "NISMO-MUFFLER21.HTM";
const char g_menu_key_22[20] = "STI-MUFFLER21.HTM";
const char g_menu_key_21[24] = "RALLYART-MUFFLER21.HTM";
const char g_menu_key_20[28] = "MAZDASPEED-MUFFLER21.HTM";
const char g_menu_key_19[20] = "MUGEN-MUFFLER21.HTM";
const char g_menu_key_18[20] = "TRD-MUFFLER21.HTM";
const char g_menu_key_17[20] = "LIST_CAR_CHEVROLET";
const char g_menu_key_16[20] = "LIST_CAR_CHRYSLER";
const char g_menu_key_15[16] = "LIST_CAR_TVR";
const char g_menu_key_14[16] = "LIST_CAR_ASTON";
const char g_menu_key_13[20] = "LIST_CAR_MITSUBISHI";
const char g_menu_key_12[16] = "LIST_CAR_MAZDA";
const char g_menu_key_11[16] = "LIST_CAR_SUBARU";
const char g_menu_key_10[16] = "LIST_CAR_HONDA";
const char g_menu_key_9[16] = "LIST_CAR_NISSAN";
const char g_menu_key_8[16] = "LIST_CAR_TOYOTA";
const char g_menu_key_7[12] = "LIST_VS2";
const char g_menu_key_6[12] = "LIST_VS1";
const char g_menu_key_5[16] = "CARSPEC_PERFORM";
const char g_menu_key_4[16] = "CARSPEC_ENGINE";
const char g_menu_key_3[12] = "LIST_TRADE";
const char g_menu_key_2[12] = "CAR_SELECT";
const char g_menu_key_1[8] = "CAR_NOW";
const char g_menu_key_0[12] = "LIST_GARAGE";

extern char g_gtmenu_hide_carspec2_link;
extern char g_gtmenu_hifi_mode_locked;
extern struct NameValue g_gtmenu_special_link_table[];
int gtmenu_strcasecmp(char *str1, char *str2);

int page_widget_type_from_name(char *name)
{
    int i;
    int result = 0;
    char *p;
#if defined(VERSION_US) || defined(VERSION_EU)
    char c;
#endif

    if (name != 0) {
        if (g_gtmenu_hide_carspec2_link != 0 && gtmenu_strcasecmp(name, "CARSPEC_2") == 0) {
            result = 0;
        } else if (g_gtmenu_hifi_mode_locked != 0 && gtmenu_strcasecmp(name, "GTF-HIFI.HTM") == 0) {
            result = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
        } else if (
                   *(unsigned char *)&g_gtmenu_lang_unit_mode == 0 &&
                   (c = tolower(name[0])) == 'c' &&
                   (char)tolower(name[1]) == c) {
            if (gtmenu_strcasecmp(name + 2, "hdegn") != 0) {
                result = 56;
            }
#endif
        } else {
            for (i = 0; (p = g_gtmenu_special_link_table[i].name) != 0; i++) {
                if (gtmenu_strcasecmp(name, p) == 0) {
                    break;
                }
            }
            result = g_gtmenu_special_link_table[i].value;
        }
    }
    return result;
}

static PageWidgetList g_gtmenu_widget_list;
void trade_list_draw(int ot, PageWidget *element);
void draw_press_button(int ot);
void draw_pal_letterbox(int ot);
void draw_shop_part_info(int ot);
void draw_game_day(int ot);

void list_menu_draw(int ot, PageWidget *widget);
void dealer_list_draw(int ot, PageWidget *widget);
void list_garage_draw(int ot, PageWidget *element);
void draw_scroll_list_node(int ot, PageWidget *widget);

enum {
    PAGE_WIDGET_DEALER_TOYOTA = 1,
    PAGE_WIDGET_DEALER_NISSAN = 2,
    PAGE_WIDGET_DEALER_HONDA = 3,
    PAGE_WIDGET_DEALER_SUBARU = 4,
    PAGE_WIDGET_DEALER_MAZDA = 5,
    PAGE_WIDGET_DEALER_MITSUBISHI = 6,
    PAGE_WIDGET_DEALER_ASTON = 7,
    PAGE_WIDGET_DEALER_TVR = 8,
    PAGE_WIDGET_DEALER_CHRYSLER = 9,
    PAGE_WIDGET_DEALER_CHEVROLET = 10,
    PAGE_WIDGET_GARAGE = 11,
    PAGE_WIDGET_CAR_NOW = 12,
    PAGE_WIDGET_CAR_SELECT = 13,
    PAGE_WIDGET_PARTS = 14,
    PAGE_WIDGET_VS1 = 52,
    PAGE_WIDGET_VS2 = 53,
    PAGE_WIDGET_TRADE = 54
};

void page_widgets_draw(int ot)
{
    PageWidget *node;
    int widget_type;
    int alt_type;
    int page_id;
    int hifi_locked;

    for (node = g_gtmenu_widget_list.head; node != 0; node = node->next) {
        widget_type = node->type;
        if (widget_type == PAGE_WIDGET_DEALER_TOYOTA) {
#ifdef VERSION_WEST
            list_menu_draw(ot, node);
#else
            dealer_list_draw(ot, node);
#endif
        } else if (widget_type == PAGE_WIDGET_DEALER_NISSAN) {
#ifdef VERSION_WEST
            list_menu_draw(ot, node);
#else
            dealer_list_draw(ot, node);
#endif
        } else if (widget_type == PAGE_WIDGET_DEALER_HONDA) {
#ifdef VERSION_WEST
            list_menu_draw(ot, node);
#else
            dealer_list_draw(ot, node);
#endif
        } else if (widget_type == PAGE_WIDGET_DEALER_SUBARU) {
#ifdef VERSION_WEST
            list_menu_draw(ot, node);
#else
            dealer_list_draw(ot, node);
#endif
        } else if (widget_type == PAGE_WIDGET_DEALER_MAZDA) {
#ifdef VERSION_WEST
            list_menu_draw(ot, node);
#else
            dealer_list_draw(ot, node);
#endif
        } else if (widget_type == PAGE_WIDGET_DEALER_MITSUBISHI) {
#ifdef VERSION_WEST
            list_menu_draw(ot, node);
#else
            dealer_list_draw(ot, node);
#endif
        } else if (widget_type == PAGE_WIDGET_DEALER_ASTON) {
#ifdef VERSION_WEST
            list_menu_draw(ot, node);
#else
            dealer_list_draw(ot, node);
#endif
        } else if (widget_type == PAGE_WIDGET_DEALER_TVR) {
#ifdef VERSION_WEST
            list_menu_draw(ot, node);
#else
            dealer_list_draw(ot, node);
#endif
        } else if (widget_type == PAGE_WIDGET_DEALER_CHRYSLER) {
#ifdef VERSION_WEST
            list_menu_draw(ot, node);
#else
            dealer_list_draw(ot, node);
#endif
        } else if (widget_type == PAGE_WIDGET_DEALER_CHEVROLET) {
#ifdef VERSION_WEST
            list_menu_draw(ot, node);
#else
            dealer_list_draw(ot, node);
#endif
        } else if (widget_type == PAGE_WIDGET_GARAGE) {
            list_garage_draw(ot, node);
        } else {
            alt_type = node->type;
            if (alt_type == PAGE_WIDGET_VS1) continue;
            if (alt_type == PAGE_WIDGET_VS2) continue;
            if (alt_type == PAGE_WIDGET_TRADE) {
                trade_list_draw(ot, node);
            } else {
                if (alt_type == PAGE_WIDGET_CAR_NOW) continue;
                if (alt_type == PAGE_WIDGET_CAR_SELECT) continue;
                if (alt_type == PAGE_WIDGET_PARTS) {
#if defined(VERSION_US) || defined(VERSION_EU)
                    dealer_list_draw(ot, node);
#else
                    draw_scroll_list_node(ot, node);
#endif
                }
            }
        }
    }
    if (g_gtmenu_cur_page_id == 0x28f) {
        draw_press_button(ot);
    }
    draw_menu_page_pulse(ot);
    page_id = g_gtmenu_cur_page_id;
    if (page_id == 0x13) {
        hifi_locked = g_gtmenu_hifi_mode_locked;
        draw_hifi_overlay(ot, (unsigned char)(hifi_locked == 0));
        page_id = g_gtmenu_cur_page_id;
    }
    if (page_id == 0x27) {
        draw_hifi_overlay(ot, 2);
    }
    if ((g_gtmenu_cur_page_id != 655 && g_gtmenu_cur_page_id != 656) &&
        g_gtmenu_cur_page_id != 1 &&
        (g_gtmenu_cur_page_id != 658 && g_gtmenu_cur_page_id != 659) &&
        g_gtmenu_cur_page_id != 48 &&
        g_gtmenu_cur_page_id != 46 &&
        g_gtmenu_cur_page_id != 662 &&
        (g_gtmenu_cur_page_id != 14 && g_gtmenu_cur_page_id != 15) &&
        (g_gtmenu_cur_page_id != 16 && g_gtmenu_cur_page_id != 17) &&
        (g_gtmenu_cur_page_id != 34 && g_gtmenu_cur_page_id != 35) &&
        (g_gtmenu_cur_page_id != 36 && g_gtmenu_cur_page_id != 37) &&
        g_gtmenu_cur_page_id != 38 &&
        (g_gtmenu_cur_page_id != 20 && g_gtmenu_cur_page_id != 21) &&
        (g_gtmenu_cur_page_id != 22 && g_gtmenu_cur_page_id != 23) &&
        (g_gtmenu_cur_page_id != 24 && g_gtmenu_cur_page_id != 25) &&
        (g_gtmenu_cur_page_id != 26 && g_gtmenu_cur_page_id != 27) &&
        (g_gtmenu_cur_page_id != 28 && g_gtmenu_cur_page_id != 29) &&
        (g_gtmenu_cur_page_id != 30 && g_gtmenu_cur_page_id != 31) &&
        g_gtmenu_cur_page_id != 32 &&
        (g_gtmenu_cur_page_id != 41 && g_gtmenu_cur_page_id != 42) &&
        g_gtmenu_cur_page_id != 43 &&
        g_gtmenu_cur_page_id != 6) {
        draw_current_car_name(ot);
        draw_credit_balance(ot);
#if defined(VERSION_US)
        draw_game_day(ot);
#elif defined(VERSION_EU)
        draw_game_day(ot);
#else
        draw_game_day(ot);
#endif
    }
    draw_shop_part_info(ot);
    draw_license_results(ot);
#ifdef VERSION_EU
    draw_pal_letterbox(ot);
#endif
}

CreatedList dealer_list_create(PageWidget *widget);
CreatedList list_garage_create(PageWidget *element);
CreatedList trade_list_create(PageWidget *widget, int keep);
void car_preview_load_current_car(struct CarPreviewViewportRect *rect);
void set_car_model_rect(int *box);
CreatedList create_parts_scroll_list(PageWidget *bounds);

static CreatedList page_widget_create_one(PageWidget *spec)
{
    CreatedList res;
    res.list = 0;

    if (spec->type == PAGE_WIDGET_DEALER_TOYOTA) {
        res = dealer_list_create(spec);
    } else if (spec->type == PAGE_WIDGET_DEALER_NISSAN) {
        res = dealer_list_create(spec);
    } else if (spec->type == PAGE_WIDGET_DEALER_HONDA) {
        res = dealer_list_create(spec);
    } else if (spec->type == PAGE_WIDGET_DEALER_SUBARU) {
        res = dealer_list_create(spec);
    } else if (spec->type == PAGE_WIDGET_DEALER_MAZDA) {
        res = dealer_list_create(spec);
    } else if (spec->type == PAGE_WIDGET_DEALER_MITSUBISHI) {
        res = dealer_list_create(spec);
    } else if (spec->type == PAGE_WIDGET_DEALER_ASTON) {
        res = dealer_list_create(spec);
    } else if (spec->type == PAGE_WIDGET_DEALER_TVR) {
        res = dealer_list_create(spec);
    } else if (spec->type == PAGE_WIDGET_DEALER_CHRYSLER) {
        res = dealer_list_create(spec);
    } else if (spec->type == PAGE_WIDGET_DEALER_CHEVROLET) {
        dealer_list_create(spec);
    } else if (spec->type == PAGE_WIDGET_GARAGE) {
        res = list_garage_create(spec);
    } else if (spec->type == PAGE_WIDGET_VS1) {
    } else if (spec->type == PAGE_WIDGET_VS2) {
    } else if (spec->type == PAGE_WIDGET_TRADE) {
        res = trade_list_create(spec, 0);
    } else if (spec->type == PAGE_WIDGET_CAR_NOW) {
        car_preview_load_current_car((struct CarPreviewViewportRect *)spec);
    } else if (spec->type == PAGE_WIDGET_CAR_SELECT) {
        set_car_model_rect((int *)spec);
    } else if (spec->type == PAGE_WIDGET_PARTS) {
        res = create_parts_scroll_list(spec);
    }
    return res;
}

void page_widgets_reset(void)
{
    g_gtmenu_widget_list.head = 0;
    g_gtmenu_widget_list.tail = 0;
    g_gtmenu_widget_list.hovered = 0;
}

PageWidget *page_widget_alloc(int type, PageWidgetBox *box);

void page_widgets_append(int widget_type, PageWidgetBox *widget_box)
{
    PageWidget *n = page_widget_alloc(widget_type, widget_box);

    if (g_gtmenu_widget_list.head != 0 && g_gtmenu_widget_list.tail != 0) {
        g_gtmenu_widget_list.tail->next = n;
        g_gtmenu_widget_list.tail = n;
    } else {
        g_gtmenu_widget_list.head = n;
        g_gtmenu_widget_list.tail = n;
    }
}

void page_widgets_instantiate(void)
{
    PageWidget *p = g_gtmenu_widget_list.head;

    while (p != 0) {
        CreatedList created = page_widget_create_one(p);
        p->list = created.list;
        p = p->next;
    }
}

static void page_widgets_add_vs(ScrollList *list1, ScrollList *list2, PageWidgetBox *box1, PageWidgetBox *box2)
{
    int i;
    PageWidget *p;

    page_widgets_append(page_widget_type_from_name((char *)g_menu_key_6), box1);
    page_widgets_append(page_widget_type_from_name((char *)g_menu_key_7), box2);
    i = 0;
    p = g_gtmenu_widget_list.head;
    do {
        if (i == 0) {
            p->list = list1;
        } else {
            p->list = list2;
        }
        i++;
        p = p->next;
    } while (i < 2);
}

/* Adds the LIST_TRADE widget for an area and stores value in the list head's widget. */

extern const char g_menu_key_3[];
int page_widget_type_from_name(char *name);
void page_widgets_append(int widget_type, PageWidgetBox *widget_box);

static void page_widgets_add_trade(ScrollList *value, PageWidgetBox *area)
{
    int type;

    type = page_widget_type_from_name((int)g_menu_key_3);
    page_widgets_append(type, area);
    g_gtmenu_widget_list.head->list = value;
}

void scroll_list_free_gtmenu(void *p);
void page_widgets_reset(void);

void page_widgets_free(void)
{
    PageWidget *widget = g_gtmenu_widget_list.head;

    while (widget != 0) {
        ScrollList *list = widget->list;
        PageWidget *next = widget->next;
        if (list != 0 && list->type == 3) {
            scroll_list_free_gtmenu(list);
        }
        heap_free(widget);
        widget = next;
    }
    page_widgets_reset();
}

static int page_widgets_count(void)
{
    PageWidget *p = g_gtmenu_widget_list.head;
    int n = 0;

    while (p != 0) {
        p = p->next;
        n++;
    }
    return n;
}

static void page_widget_set_active(int widget);
int point_in_rect(RECT *rect, DVECTOR *point);

int page_widgets_hit_test(int x, int y)
{
    int found;
    PageWidget *widget;
    int point[8];

    found = 0;
    widget = g_gtmenu_widget_list.head;
    y <<= 16;
    point[0] = (x & 0xffff) | y;
    if (widget != 0) {
        do {
            if (point_in_rect((RECT *)widget, (DVECTOR *)point) != 0) {
                page_widget_set_active(widget);
                found = 1;
            }
            widget = widget->next;
        } while (widget != 0 && found == 0);
    }
    if (found == 0) {
        page_widget_set_active(0);
    }
    return found;
}

static void page_widget_set_active(int widget)
{
    g_gtmenu_widget_list.hovered = widget;
}

int page_widget_get_active(void)
{
    return g_gtmenu_widget_list.hovered;
}

struct PageWidgetState {
    int pad[3];
    int flags;
};
int page_widget_get_active(void);

static int page_widget_check_active(struct PageWidgetState *widget)
{
    int active = 0;

    if (widget->flags & 0xf0)
        return 0;
    if (page_widget_get_active())
        return active;
    return active;
}

int page_widget_rect_count_eu(void)
{
    return 0;
}

int page_widget_fill_rects(void)
{
    return 0;
}

extern const char g_menu_key_0[];
extern const char g_menu_key_1[];
extern const char g_menu_key_2[];
extern const char g_menu_key_4[];
extern const char g_menu_key_5[];
extern const char g_menu_key_6[];
extern const char g_menu_key_7[];
extern const char g_menu_key_8[];
extern const char g_menu_key_9[];
extern const char g_menu_key_10[];
extern const char g_menu_key_11[];
extern const char g_menu_key_12[];
extern const char g_menu_key_13[];
extern const char g_menu_key_14[];
extern const char g_menu_key_15[];
extern const char g_menu_key_16[];
extern const char g_menu_key_17[];
extern const char g_menu_key_18[];
extern const char g_menu_key_19[];
extern const char g_menu_key_20[];
extern const char g_menu_key_21[];
extern const char g_menu_key_22[];
extern const char g_menu_key_23[];
extern const char g_menu_key_24[];
extern const char g_menu_key_25[];
extern const char g_menu_key_26[];
extern const char g_menu_key_27[];

char g_gtmenu_hide_carspec2_link = 0;
char g_gtmenu_hifi_mode_locked = 0;
int g_gtmenu_press_button_blink_timer = 0;
struct NameValue g_gtmenu_special_link_table[29] = {
    { (char *)g_menu_key_0, 11 },
    { (char *)g_menu_key_1, 12 },
    { (char *)g_menu_key_2, 13 },
    { (char *)g_menu_key_3, 54 },
    { (char *)g_menu_key_4, 51 },
    { (char *)g_menu_key_5, 0 },
    { (char *)g_menu_key_6, 52 },
    { (char *)g_menu_key_7, 53 },
    { (char *)g_menu_key_8, 1 },
    { (char *)g_menu_key_9, 2 },
    { (char *)g_menu_key_10, 3 },
    { (char *)g_menu_key_11, 4 },
    { (char *)g_menu_key_12, 5 },
    { (char *)g_menu_key_13, 6 },
    { (char *)g_menu_key_14, 7 },
    { (char *)g_menu_key_15, 8 },
    { (char *)g_menu_key_16, 9 },
    { (char *)g_menu_key_17, 10 },
    { (char *)g_menu_key_18, 0 },
    { (char *)g_menu_key_19, 0 },
    { (char *)g_menu_key_20, 0 },
    { (char *)g_menu_key_21, 0 },
    { (char *)g_menu_key_22, 0 },
    { (char *)g_menu_key_23, 0 },
    { (char *)g_menu_key_24, 0 },
    { (char *)g_menu_key_25, 664 },
    { (char *)g_menu_key_26, 0 },
    { (char *)g_menu_key_27, 0 },
    { 0, 56 },
};

void page_set_carspec2_hidden(char hidden)
{
    g_gtmenu_hide_carspec2_link = hidden;
}

void page_set_hifi_locked(int locked)
{
    g_gtmenu_hifi_mode_locked = locked;
}
