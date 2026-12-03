#include "menu_box.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"

extern char g_gtmenu_trade_price_info[];
void menu_font_select(int id);
void menu_font_set_color(int color);
int menu_font_measure_text(int unused_mode, char *text);
void menu_font_draw_text(int ot, int x, int y, char *str_in);
int insert_commas(char *dst, char *src);
void *draw_filled_rect(unsigned int *ot, unsigned int *rect, unsigned int color);

#ifdef VERSION_US
#define PRICE_Y 205
#elif defined(VERSION_EU)
#define PRICE_Y 221
#else
#define PRICE_Y 212
#endif

void trade_draw_car_info(int ot)
{
    struct MenuBounds box;
    char formatted[32];
    char digits[32];
    struct MenuBounds titleBox;
    struct MenuBounds priceBox;
    int x;
    int width;
    int y;
    long long total;
    struct TradeCosts *costs = (struct TradeCosts *)g_gtmenu_trade_price_info;
    struct TradeState *trade = (struct TradeState *)((char *)costs - (unsigned)&((struct TradeState *)0)->costs);
#if defined(VERSION_US) || defined(VERSION_EU)
    char *name = trade->name;
#else
    char *name = (char *)costs - sizeof(trade->name);
#endif

    total = costs->parts + costs->car;
    width = menu_font_measure_text(0, name);
    y = 158;
    x = (640 - width) / 2;
    if (trade->state == 4)
        y = 172;
#ifdef VERSION_EU
    y += 16;
#endif
    menu_font_set_color(0x7f7f7f);
    menu_font_select(MENU_FONT_16);
    menu_font_draw_text(ot, x, y, name);
    {
        short bottom = y + 23;
        titleBox.left = 0;
        titleBox.top = y;
        titleBox.right = 638;
        titleBox.bottom = bottom;
    }
    box = titleBox;
    draw_filled_rect(ot, &box, 0);
    if (*(short *)&g_gtmenu_trade_page_state == 4) {
#if defined(VERSION_US) || defined(VERSION_EU)
        total /= 100;
#endif
        crt_sprintf_gtos_alias(digits, "%Ld", total);
        insert_commas(formatted, digits);
        menu_font_select(MENU_FONT_24);
        menu_font_draw_text(ot, 320, PRICE_Y, formatted);
        priceBox.left = 314;
        priceBox.top = PRICE_Y - 10;
        priceBox.right = 470;
        priceBox.bottom = PRICE_Y + 26;
        box = priceBox;
        draw_filled_rect(ot, &box, 0);
    }
}
