/* Takes the highlighted garage car for trading: records it, its name, the value of its
 * fitted parts and its price in the trade state. */
/* Trade state offsets anchored at g_gtmenu_trade_selected_opt (selected slot short;
 * not necessarily 8-byte aligned for the trailing long longs). */
#define TRADE_SAVE_GARAGE_OFFSET 940
#define TRADE_GARAGE_RECORD_SIZE 96
#define TRADE_OFF_SELECTED_OPT   0
#define TRADE_OFF_CHOSEN_CAR     26
#define TRADE_OFF_DISPLAY_NAME   30
#define TRADE_OFF_PARTS_VALUE    94
#define TRADE_OFF_PRICE          102

#include "garage_car.h"

extern short g_gtmenu_trade_selected_opt;
extern char *g_gtmenu_trade_save_buf_ptr;
char *format_car_name(unsigned short *car, char *dst);
int car_fitted_parts_value(GarageCar *car);
int trade_garage_get_price(int idx);

void trade_select_car(void)
{
    char *trade;
    int idx;
    unsigned short *car;

    trade = (char *)&g_gtmenu_trade_selected_opt;
    idx = *(short *)(trade + TRADE_OFF_SELECTED_OPT);
    car = (unsigned short *)((char *)g_gtmenu_trade_save_buf_ptr + TRADE_SAVE_GARAGE_OFFSET + idx * TRADE_GARAGE_RECORD_SIZE);
    *(unsigned short **)(trade + TRADE_OFF_CHOSEN_CAR) = car;
    format_car_name(car, trade + TRADE_OFF_DISPLAY_NAME);
    *(long long *)(trade + TRADE_OFF_PARTS_VALUE) = car_fitted_parts_value(car);
    *(long long *)(trade + TRADE_OFF_PRICE) = (unsigned int)trade_garage_get_price(idx);
}
