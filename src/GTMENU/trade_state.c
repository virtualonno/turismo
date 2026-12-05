#include "trade_state.h"
#include "mc_request.h"
#include "heap.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"
#include "menu_event.h"

void trade_close(void);

static void trade_accept_start(void)
{
    if (g_gtmenu_trade_input_delay.option == 0) {
        mc_request_queue_check(&g_gtmenu_trade_input_delay.mc_req, 4);
        g_gtmenu_trade_input_delay.state = 1;
    } else {
        trade_close();
    }
}

void trade_set_page(int state);

static void trade_accept_retry(void)
{
    if (g_gtmenu_trade_input_delay.option == 0) {
        trade_set_page(0);
    } else {
        trade_close();
    }
}

int trade_buy_car(void);

static void trade_accept_buy(void)
{
    if (g_gtmenu_trade_input_delay.option == 0) {
        trade_set_page(trade_buy_car());
    } else {
        trade_set_page(3);
    }
}

static void trade_cancel_buy(void)
{
    trade_set_page(3);
}

static void trade_accept_continue(void)
{
    if (g_gtmenu_trade_input_delay.option == 0) {
        trade_set_page(3);
    } else {
        trade_close();
    }
}

int trade_handle_any_btn(MenuEvent *event, int (*action)(void));

int trade_event_full(int event)
{
    return trade_handle_any_btn(event, (int)trade_close);
}

void trade_list_event(MenuEvent *event);
void trade_read_card(void);
void trade_check_data(void);
void trade_handle_choice_pad(MenuEvent *event, void (*adjust)(int), void (*accept)(void), void (*cancel)(void));
void trade_choice_noop(void);
void trade_move_choice(int delta);
static void trade_accept_start(void);
static void trade_accept_retry(void);
static void trade_accept_buy(void);
static void trade_cancel_buy(void);
static void trade_accept_continue(void);
int trade_event_full(int event);

enum {
    TRADE_ST_START = 0,
    TRADE_ST_CHECK_CARD = 1,
    TRADE_ST_LOADING = 2,
    TRADE_ST_CAR_LIST = 3,
    TRADE_ST_CONFIRM_BUY = 4,
    TRADE_ST_BUY_DONE = 5,
    TRADE_ST_NO_MONEY = 6,
    TRADE_ST_GARAGE_FULL = 7,
    TRADE_ST_UNFORMATTED = 8,
    TRADE_ST_NO_CARD = 9,
    TRADE_ST_CARD_IO_ERR = 10,
    TRADE_ST_READ_ERR = 11,
    TRADE_ST_CORRUPT = 12,
    TRADE_ST_NO_DATA = 13,
    TRADE_ST_NO_CARS = 14
};

void trade_update_state(MenuEvent *event)
{
    if (g_gtmenu_trade_input_delay.delay == 0) {
        switch (g_gtmenu_trade_input_delay.state) {
        case TRADE_ST_START:
            trade_handle_choice_pad(event, trade_move_choice, trade_accept_start, trade_close);
            break;
        case TRADE_ST_CHECK_CARD:
            trade_read_card();
            break;
        case TRADE_ST_LOADING:
            trade_check_data();
            break;
        case TRADE_ST_CAR_LIST:
            trade_list_event((MenuEvent *)event);
            break;
        case TRADE_ST_CONFIRM_BUY:
            trade_handle_choice_pad(event, trade_move_choice, trade_accept_buy, trade_cancel_buy);
            break;
        case TRADE_ST_BUY_DONE:
        case TRADE_ST_NO_MONEY:
            trade_handle_choice_pad(event, trade_move_choice, trade_accept_continue, trade_close);
            break;
        case TRADE_ST_GARAGE_FULL:
            trade_event_full((int)event);
            break;
        case TRADE_ST_UNFORMATTED: {
#ifdef VERSION_WEST
            extern void trade_choice_noop(void);
            void (*adjust)(int) = (void (*)(int))trade_choice_noop;
#else
            void (*adjust)(int) = (void (*)(int))trade_choice_noop;
#endif

            trade_handle_choice_pad(event, adjust, trade_close, trade_close);
            break;
        }
        case TRADE_ST_NO_CARD:
        case TRADE_ST_CARD_IO_ERR:
        case TRADE_ST_READ_ERR:
        case TRADE_ST_CORRUPT:
        case TRADE_ST_NO_DATA:
        case TRADE_ST_NO_CARS:
            trade_handle_choice_pad(event, trade_move_choice, trade_accept_retry, trade_close);
            break;
        }
    }
}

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
