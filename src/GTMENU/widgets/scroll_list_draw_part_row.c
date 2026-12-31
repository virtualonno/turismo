#include "../car_list.h"
#include "../gtmenu_internal.h"
#include "../menu_font.h"
#include "../gtmenu_domain_decls.h"
#include "menu/menu_decls.h"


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
