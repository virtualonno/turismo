#include "menu_overlays.h"
#include "name_value.h"

#include <ctype.h>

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
#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmenu_lang_unit_mode;
#endif
int gtmenu_strcasecmp(char *, char *);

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

typedef struct PageWidgetNode {
    int box_origin;
    int box_size;
    int list_handle;
    int widget_type;
    struct PageWidgetNode *next;
} PageWidgetNode;

struct PageWidgetChain {
    PageWidgetNode *head;
    PageWidgetNode *tail;
    int tail_state;
};

extern struct PageWidgetChain g_gtmenu_widget_list;
extern unsigned short g_gtmenu_cur_page_id;
struct PageWidget;
void trade_list_draw(int, struct PageWidget *);
void draw_press_button();
void draw_pal_letterbox(int);
void draw_shop_part_info();
int draw_game_day();

#ifdef VERSION_WEST
void list_menu_draw(int, struct PageWidget *);
#else
void dealer_list_draw(int, struct PageWidget *);
#endif
void list_garage_draw(int, struct PageWidget *);
#if defined(VERSION_US) || defined(VERSION_EU)
void dealer_list_draw(int, struct PageWidget *);
#else
void draw_scroll_list_node(int, struct PageWidget *);
#endif
#if defined(VERSION_US)
int draw_game_day_us(int);
#elif defined(VERSION_EU)
int draw_game_day_eu(int);
#else
int draw_game_day(int);
#endif

void page_widgets_draw(int ot)
{
    PageWidgetNode *node;
    int widget_type;
    int alt_type;
    int page_id;
    int hifi_locked;

    for (node = g_gtmenu_widget_list.head; node != 0; node = node->next) {
        widget_type = node->widget_type;
        if (widget_type == 1) goto draw_type;
        if (widget_type == 2) goto draw_type;
        if (widget_type == 3) goto draw_type;
        if (widget_type == 4) goto draw_type;
        if (widget_type == 5) goto draw_type;
        if (widget_type == 6) goto draw_type;
        if (widget_type == 7) goto draw_type;
        if (widget_type == 8) goto draw_type;
        if (widget_type == 9) goto draw_type;
        if (widget_type == 10) {
        draw_type:
#ifdef VERSION_WEST
            list_menu_draw(ot, (struct PageWidget *)node);
#else
            dealer_list_draw(ot, (struct PageWidget *)node);
#endif
        } else if (widget_type == 0xb) {
            list_garage_draw(ot, (struct PageWidget *)node);
        } else {
            alt_type = node->widget_type;
            if (alt_type == 0x34) continue;
            if (alt_type == 0x35) continue;
            if (alt_type == 0x36) {
                trade_list_draw(ot, (struct PageWidget *)node);
            } else {
                if (alt_type == 0xc) continue;
                if (alt_type == 0xd) continue;
                if (alt_type == 0xe) {
#if defined(VERSION_US) || defined(VERSION_EU)
                    dealer_list_draw(ot, (struct PageWidget *)node);
#else
                    draw_scroll_list_node(ot, (struct PageWidget *)node);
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
        draw_game_day_us(ot);
#elif defined(VERSION_EU)
        draw_game_day_eu(ot);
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

typedef struct {
    int val;
} PageWidgetHandle;

typedef struct {
    int box_origin;
    int box_size;
    int list_handle;
    int type;
} PageWidgetCreateSpec;

PageWidgetHandle dealer_list_create(PageWidgetCreateSpec *);
PageWidgetHandle list_garage_create(PageWidgetCreateSpec *);
PageWidgetHandle trade_list_create(PageWidgetCreateSpec *, int);
void car_preview_load_current_car(PageWidgetCreateSpec *);
void set_car_model_rect(PageWidgetCreateSpec *);
PageWidgetHandle create_parts_scroll_list(PageWidgetCreateSpec *);

static PageWidgetHandle page_widget_create_one(PageWidgetCreateSpec *spec)
{
    PageWidgetHandle res;
    res.val = 0;

    if (spec->type == 1) {
        res = dealer_list_create(spec);
    } else if (spec->type == 2) {
        res = dealer_list_create(spec);
    } else if (spec->type == 3) {
        res = dealer_list_create(spec);
    } else if (spec->type == 4) {
        res = dealer_list_create(spec);
    } else if (spec->type == 5) {
        res = dealer_list_create(spec);
    } else if (spec->type == 6) {
        res = dealer_list_create(spec);
    } else if (spec->type == 7) {
        res = dealer_list_create(spec);
    } else if (spec->type == 8) {
        res = dealer_list_create(spec);
    } else if (spec->type == 9) {
        res = dealer_list_create(spec);
    } else if (spec->type == 10) {
        dealer_list_create(spec);
    } else if (spec->type == 11) {
        res = list_garage_create(spec);
    } else if (spec->type == 52) {
    } else if (spec->type == 53) {
    } else if (spec->type == 54) {
        res = trade_list_create(spec, 0);
    } else if (spec->type == 12) {
        car_preview_load_current_car(spec);
    } else if (spec->type == 13) {
        set_car_model_rect(spec);
    } else if (spec->type == 14) {
        res = create_parts_scroll_list(spec);
    }
    return res;
}

void page_widgets_reset(void)
{
    g_gtmenu_widget_list.head = 0;
    g_gtmenu_widget_list.tail = 0;
    g_gtmenu_widget_list.tail_state = 0;
}

PageWidgetNode *page_widget_alloc(int, int);

void page_widgets_append(int widget_type, int widget_box)
{
    PageWidgetNode *n = page_widget_alloc(widget_type, widget_box);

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
    PageWidgetNode *p = g_gtmenu_widget_list.head;

    while (p != 0) {
        PageWidgetHandle created = page_widget_create_one((PageWidgetCreateSpec *)p);
        p->list_handle = created.val;
        p = p->next;
    }
}

static void page_widgets_add_vs(int list1, int list2, int box1, int box2)
{
    int i;
    PageWidgetNode *p;

    page_widgets_append(page_widget_type_from_name((char *)g_menu_key_6), box1);
    page_widgets_append(page_widget_type_from_name((char *)g_menu_key_7), box2);
    i = 0;
    p = g_gtmenu_widget_list.head;
    do {
        if (i == 0) {
            p->list_handle = list1;
        } else {
            p->list_handle = list2;
        }
        i++;
        p = p->next;
    } while (i < 2);
}
