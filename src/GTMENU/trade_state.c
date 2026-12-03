#include "mc_request.h"
#include "menu_event.h"

struct TradeConfirmState {
    short a;
    short b;
    char buf[4];
};
extern short g_gtmenu_trade_selected_opt;
void trade_close(void);

static void trade_accept_start(void)
{
    if (((struct TradeConfirmState *)&g_gtmenu_trade_selected_opt)->a == 0) {
        mc_request_queue_check(((struct TradeConfirmState *)&g_gtmenu_trade_selected_opt)->buf, 4);
        ((struct TradeConfirmState *)&g_gtmenu_trade_selected_opt)->b = 1;
    } else {
        trade_close();
    }
}

void trade_set_page(int state);

static void trade_accept_retry(void)
{
    if (((struct TradeConfirmState *)&g_gtmenu_trade_selected_opt)->a == 0) {
        trade_set_page(0);
    } else {
        trade_close();
    }
}

int trade_buy_car(void);

static void trade_accept_buy(void)
{
    if (((struct TradeConfirmState *)&g_gtmenu_trade_selected_opt)->a == 0) {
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
    if (((struct TradeConfirmState *)&g_gtmenu_trade_selected_opt)->a == 0) {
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

struct MenuSelection {
    short delay;
    short option;
    short state;
};

struct TradeState;
extern struct TradeState g_gtmenu_trade_input_delay;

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
    struct MenuSelection *selection = (struct MenuSelection *)&g_gtmenu_trade_input_delay;

    if (selection->delay == 0) {
        switch (selection->state) {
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
