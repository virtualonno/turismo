#include "trade_state.h"
#include "mc_request.h"
#include "heap.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"
#include "menu_event.h"

/* Trade screen: enter a step, loading its page and taking its two boxes from the page table. */

extern struct TradeState g_gtmenu_trade_input_delay;
extern struct TradePageEntry g_gtmenu_trade_page_table[];
void load_menu_page(char *page_name);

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

void trade_draw(MenuEvent *event);
void trade_poll_card(void);
void trade_update_state(MenuEvent *event);

void trade_event(int event)
{
    trade_poll_card();
    trade_update_state(event);
    trade_draw(event);
}

void trade_set_page(int state);
void scroll_list_set_active_gtmenu(int focused);
void upload_kanji_vram(void);

void trade_open(void)
{
    unsigned short prev;

    crt_memset(&g_gtmenu_trade_input_delay, 0, 0x70);
    mc_request_init(g_gtmenu_trade_mc_req);
    prev = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = 7;
    g_gtmenu_prev_page_id = prev;
    upload_kanji_vram();
    scroll_list_set_active_gtmenu(1);
    trade_set_page(0);
    g_gtmenu_trade_save_buf_ptr = heap_alloc(0xa000);
}


void trade_close(void)
{
    int handler;
    unsigned short prev;

    mc_request_finish(g_gtmenu_trade_mc_req);
    scroll_list_set_active_gtmenu(0);
    heap_free(g_gtmenu_trade_save_buf_ptr);
    handler = g_gtmenu_trade_prev_handler;
    prev = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = 2;
    g_gtmenu_active_event_handler = handler;
    g_gtmenu_prev_page_id = prev;
    load_menu_page("HOME.HTM");
}

void trade_enter(void)
{
    int prev_handler;

    prev_handler = *(int *)(char *)&g_gtmenu_active_event_handler;
    *(int *)(char *)&g_gtmenu_active_event_handler = (int)trade_event;
    g_gtmenu_trade_prev_handler = prev_handler;
    trade_open();
}
