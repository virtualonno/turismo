#include "car_list.h"
#include "garage_car.h"
#include "gt_crt.h"
#include "heap.h"
#include "screen_rect.h"
#include "scroll_list.h"
#include "gtmenu_internal.h"

struct ScrollListObject *scroll_list_alloc_gtmenu(void)
{
    struct ScrollListObject *list;

    list = heap_alloc(sizeof(*list));
    if (list != 0) {
        crt_memset(list, 0, sizeof(*list));
    }
    return list;
}

extern char g_gtmenu_scroll_list_focused;

int scroll_list_deactivate(void)
{
    int prev_handler;

    prev_handler = g_gtmenu_scroll_list_prev_handler;
    *(char *)&g_gtmenu_scroll_list_focused = 0;
    g_gtmenu_active_event_handler = prev_handler;
    return prev_handler;
}

void *draw_line_f2(unsigned int *ot, unsigned int *coords, unsigned int color);

void scroll_list_draw_divider(int ot, int x, int y, int w, int h)
{
    ScreenRect r;
    ScreenRect line_rect;
    short x1 = x + w;

    line_rect.x0 = x;
    line_rect.x1 = x1;
    line_rect.y0 = y + h;
    line_rect.y1 = y + h;
    r = line_rect;
    draw_line_f2(ot, &r, 0x00606060);
}

/* A car row of a scroll list: the car's model and suffix names and, when the list shows
   prices, its list price or its trade garage price with its fitted parts. */

int car_fitted_parts_value(GarageCar *car);
char *trade_garage_get_car(int idx);
int trade_garage_get_price(int idx);
void menu_font_select(int id);
void menu_font_set_color(int color);
void menu_font_draw_text(int ot, int x, int y, char *str_in);
void font_print_amount(void *ot, int x, int y, int align, long long amount);
unsigned char *string_table_nth(unsigned char *p, int count);

void scroll_list_draw_car_row(int ot, int x, int y, int width, struct CarListItem *item)
{
    struct CarDb *db;
    unsigned int model_id;
    unsigned char *model;
    unsigned int suffix_id;
    unsigned char *names;
    unsigned char *model_text;
    unsigned char *suffix_text;
    int mode;
    int height;
    int price;
    int garage_car;
    int parts_value;
    char text[256];
    int text_y;
    int first;
    char show_price;

    db = car_db_get_table(13);
    model_id = item->entry.car->model_name;
    model = string_table_nth(db->names->tab[model_id >> 16], model_id & 0xffff);
    suffix_id = item->entry.car->suffix_name;
    names = db->names->tab[suffix_id >> 16];
    model_text = model + 1;
    suffix_text = string_table_nth(names, suffix_id & 0xffff) + 1;
    mode = g_gtmenu_scroll_list_price_mode;
    height = 30;
    if (mode == 1) {
        if (item->price == 0) {
            price = item->entry.car->price;
        } else {
            price = item->price;
        }
    } else {
        if (mode == 2) {
            garage_car = trade_garage_get_car(item->index);
            parts_value = car_fitted_parts_value((GarageCar *)garage_car);
            price = parts_value + trade_garage_get_price(item->index);
        } else {
            price = 0;
        }
    }
    if (x <= 640 && (unsigned int)y <= 480) {
        crt_strcpy((int)text, model_text);
        first = *(char *)suffix_text;
        if (first != '-') {
            crt_strcat((int)text, (int)" ");
            crt_strcat((int)text, suffix_text);
        }
        menu_font_set_color(0x808080);
        menu_font_select(MENU_FONT_16);
        text_y = y + 6;
        menu_font_draw_text(ot, x + 8, text_y, text);
        show_price = g_gtmenu_scroll_list_price_mode;
        if (show_price != 0) {
            font_print_amount((void *)ot, x + (width << 16 >> 16) - 8, text_y, 1, (long long)price);
        }
        scroll_list_draw_divider(ot, x, y, width << 16 >> 16, height);
    }
}
