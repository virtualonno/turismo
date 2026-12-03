/* Trade screen: enter a step, loading its page and taking its two boxes from the page table. */
#include "trade_state.h"

extern struct TradeState g_gtmenu_trade_input_delay;
extern struct TradePageEntry g_gtmenu_trade_page_table[];
void load_menu_page(char *);

void trade_set_page(int state)
{
    struct TradePageEntry *page;

    g_gtmenu_trade_input_delay.state = state;
    page = &g_gtmenu_trade_page_table[state];
    g_gtmenu_trade_input_delay.boxes[0] = page->pairs[0];
    g_gtmenu_trade_input_delay.boxes[1] = page->pairs[1];
    g_gtmenu_trade_input_delay.option = 0;
    g_gtmenu_trade_input_delay.delay = 4;
    load_menu_page(page->name);
}
