#include "gtmenu_internal.h"
#include "menu_event.h"
#include "page_draw.h"
#include "mc_request.h"

void trade_draw_choice_boxes(int, int);
void trade_draw_card_check(int ot);
void trade_draw_loading(int ot);
void menu_font_select(int);
void menu_font_set_color(int);

enum {
    TRADE_PAGE_FONT_MAIN = 0
};

enum {
    TRADE_PAGE_START = 0,
    TRADE_PAGE_CHECK_CARD = 1,
    TRADE_PAGE_LOADING = 2,
    TRADE_PAGE_CONFIRM_BUY = 4,
    TRADE_PAGE_BUY_DONE = 5,
    TRADE_PAGE_NO_MONEY = 6,
    TRADE_PAGE_NO_CARD = 9,
    TRADE_PAGE_CARD_IO_ERR = 10,
    TRADE_PAGE_READ_ERR = 11,
    TRADE_PAGE_CORRUPT = 12,
    TRADE_PAGE_NO_DATA = 13,
    TRADE_PAGE_NO_CARS = 14
};

enum {
    TRADE_MC_BUSY = 0,
    TRADE_MC_OK = 1,
    TRADE_MC_NO_CARD = 2,
    TRADE_MC_UNFORMATTED = 3,
    TRADE_MC_PENDING = 4,
    TRADE_MC_IO_ERROR = 5
};

enum {
    TRADE_READ_NOT_FOUND = 1,
    TRADE_READ_IO_FAILED = 2
};

void trade_draw_page(int ot)
{
    int page;

    menu_font_set_color(0x808080);
    menu_font_select(TRADE_PAGE_FONT_MAIN);
    page = *(short *)&g_gtmenu_trade_page_state;
    switch (page) {
    case TRADE_PAGE_CONFIRM_BUY:
    case TRADE_PAGE_BUY_DONE:
        trade_draw_car_info(ot);
        trade_draw_choice_boxes(ot, *(short *)&g_gtmenu_trade_selected_opt);
        break;
    case TRADE_PAGE_CHECK_CARD:
        trade_draw_card_check(ot);
        break;
    case TRADE_PAGE_LOADING:
        trade_draw_loading(ot);
        break;
    case TRADE_PAGE_START:
    case TRADE_PAGE_NO_MONEY:
    case TRADE_PAGE_NO_CARD:
    case TRADE_PAGE_CARD_IO_ERR:
    case TRADE_PAGE_READ_ERR:
    case TRADE_PAGE_CORRUPT:
    case TRADE_PAGE_NO_DATA:
    case TRADE_PAGE_NO_CARS:
        trade_draw_choice_boxes(ot, *(short *)&g_gtmenu_trade_selected_opt);
        break;
    }
}


void trade_draw(MenuEvent *event)
{
    short delay;

    if (event->type == MENU_EVENT_DRAW) {
        delay = *(short *)g_gtmenu_trade_input_delay;
        if (delay != 0) {
            *(short *)g_gtmenu_trade_input_delay = delay - 1;
        }
        trade_draw_page(event->param);
        draw_menu_page(event->param);
    }
}

#ifdef VERSION_US
const char game_data_file_name[16] = "BASCUS-94194GT";
#elif defined(VERSION_EU)
const char game_data_file_name[16] = "BESCES-00984GT";
#else
const char game_data_file_name[16] = "BISCPS-10045GT";
#endif
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.text\n");


void trade_poll_card(void)
{
    mc_request_poll(g_gtmenu_trade_mc_req);
}

extern const char game_data_file_name[];
void trade_set_page(int state);
int mc_request_read(MemoryCardRequest *mc, const char *name, void *buf, int blocks);

void trade_read_card(void)
{
    int next;

    switch (*(unsigned short *)&g_gtmenu_mc_last_result) {
    case TRADE_MC_OK:
        switch (mc_request_read((int)g_gtmenu_trade_mc_req, (int)game_data_file_name, g_gtmenu_trade_save_buf_ptr, 5)) {
        case TRADE_READ_NOT_FOUND:
            next = 13;
            break;
        case TRADE_READ_IO_FAILED:
            next = 11;
            break;
        default:
            next = 2;
            break;
        }
        break;
    case TRADE_MC_UNFORMATTED:
        next = 8;
        break;
    case TRADE_MC_NO_CARD:
        next = 9;
        break;
    case TRADE_MC_IO_ERROR:
        next = 10;
        break;
    case TRADE_MC_BUSY:
    case TRADE_MC_PENDING:
    default:
        return;
    }
    trade_set_page(next);
}
