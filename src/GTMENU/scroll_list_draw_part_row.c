#include "car_list.h"
#include "gtmenu_internal.h"

char *part_format_name(CarListItem *part, int short_only);
void scroll_list_draw_divider(int ot, int x, int y, int w, int h);
void menu_font_select(int id);
void menu_font_set_color(int color);
void menu_font_draw_text(int ot, int x, int y, char *str_in);
void font_print_amount(void *ot, int x, int y, int align, long long amount);

void scroll_list_draw_part_row(void *ctx, int x, int y, int width, void *item)
{
    int height = 30;
    short w = width;

    if (x <= 640 && y >= 0 && y <= 480) {
        menu_font_set_color(0x808080);
        menu_font_select(MENU_FONT_16);
        menu_font_draw_text((int)ctx, x + 8, y + 6, part_format_name((CarListItem *)item, 0));
        if (*(char *)&g_gtmenu_scroll_list_price_mode != 0) {
            font_print_amount(ctx, x + w - 8, y + 6, 1, (unsigned int)part_get_price(item));
        }
        scroll_list_draw_divider((int)ctx, x, y, w, height);
    }
}
