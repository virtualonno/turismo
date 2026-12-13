#include "garage_car.h"
#include "gt_crt.h"
#include "page_widget.h"
#include "gtmenu_internal.h"
#include "menu_box.h"
#include "font_glyph.h"
#include "garage_save.h"
#include "mc_request.h"
#include "menu_event.h"
#include "page_draw.h"
#include "scroll_list.h"

#include "heap.h"
#include "bss_layout.h"

BSS_ASSERT(sizeof(struct TradeState) == 0x70);
static struct TradeState trade_state;
static char *g_gtmenu_trade_save_buf_ptr;
static unsigned char trade_save_buf_ptr_gap[4]; /* rectangle starts at +0x78 */
static int trade_list_rect_lo;
static int trade_list_rect_hi;
static int g_gtmenu_trade_prev_handler;

#define TRADE_SAVE_GARAGE_OFFSET 940
#define TRADE_GARAGE_RECORD_SIZE 96

char *format_car_name(unsigned short *car, char *dst);
int car_fitted_parts_value(GarageCar *car);
int trade_garage_get_price(int idx);

void trade_select_car(void)
{
    int idx = trade_state.option;
    GarageCar *car = (GarageCar *)(g_gtmenu_trade_save_buf_ptr + TRADE_SAVE_GARAGE_OFFSET + idx * TRADE_GARAGE_RECORD_SIZE);

    trade_state.car = car;
    format_car_name(&car->code, trade_state.name);
    trade_state.costs.parts = car_fitted_parts_value(car);
    trade_state.costs.car.value = (unsigned int)trade_garage_get_price(idx);
}

typedef struct {
    unsigned char before_count_padding[90];
    short count;
    int ids[100];
    unsigned char cars[100][96];
} TradeGarageState;

#ifdef VERSION_US
int credits_get(void);
void credits_set(int);
#endif

int trade_buy_car(void)
{
    int idx = g_gtmenu_garage_car_count;
    TradeGarageState *g = &g_gtmenu_gtos_player_state;
    long long money;
    long long cost;

    if (idx >= 100) {
        return 7;
    }
#ifdef VERSION_US
    money = (long long)credits_get() * 100;
#else
    money = (long long)credits_get() * 100;
#endif
    cost = trade_state.costs.parts + trade_state.costs.car.value;
    if (money < cost) {
        return 6;
    }
#ifdef VERSION_US
    credits_set((int)__divdi3(money - cost, 100));
#else
    credits_set((int)__divdi3(money - cost, 100));
#endif
    g->ids[idx] = trade_state.costs.car.id;
    crt_memcpy(g->cars[idx], trade_state.car, 96);
    parts_mark_traded_owned(trade_state.car);
    g->count++;
    return 5;
}

#ifdef VERSION_EU
struct TradePageBox g_trade_pair_0[2] = { { 0x012e008b, 0x01970105 }, { 0x012a0165, 0x019801eb } };
struct TradePageBox g_trade_pair_1[2] = { { 0x01300101, 0x01940171 }, { 0x01300101, 0x01940171 } };
#else
struct TradePageBox g_trade_pair_0[2] = { { 0x011e008b, 0x01870105 }, { 0x011a0165, 0x018801eb } };
struct TradePageBox g_trade_pair_1[2] = { { 0x01200101, 0x01840171 }, { 0x01200101, 0x01840171 } };
#endif
static const char g_trade_htm_0[];
static const char g_trade_htm_1[];
static const char g_trade_htm_2[];
static const char g_trade_htm_3[];
static const char g_trade_htm_4[];
static const char g_trade_htm_5[];
static const char g_trade_htm_6[];
static const char g_trade_htm_7[];
static const char g_trade_htm_8[];
static const char g_trade_htm_9[];
static const char g_trade_htm_10[];
static const char g_trade_htm_11[];
static const char g_trade_htm_12[];
static const char g_trade_htm_13[];
struct TradePageEntry g_gtmenu_trade_page_table[15] = {
    { (char *)g_trade_htm_0, g_trade_pair_0 },
    { (char *)g_trade_htm_0, g_trade_pair_0 },
    { (char *)g_trade_htm_1, g_trade_pair_0 },
    { (char *)g_trade_htm_2, g_trade_pair_0 },
    { (char *)g_trade_htm_3, g_trade_pair_0 },
    { (char *)g_trade_htm_4, g_trade_pair_0 },
    { (char *)g_trade_htm_5, g_trade_pair_0 },
    { (char *)g_trade_htm_6, g_trade_pair_0 },
    { (char *)g_trade_htm_7, g_trade_pair_1 },
    { (char *)g_trade_htm_8, g_trade_pair_0 },
    { (char *)g_trade_htm_9, g_trade_pair_0 },
    { (char *)g_trade_htm_10, g_trade_pair_0 },
    { (char *)g_trade_htm_11, g_trade_pair_0 },
    { (char *)g_trade_htm_12, g_trade_pair_0 },
    { (char *)g_trade_htm_13, g_trade_pair_0 },
};
struct PulseState g_gtmenu_trade_pulse_state = { 5, 100, -1 };
int scroll_list_render_gtmenu(int ot, int widget);

void trade_draw_list_widget(int ot, PageWidget *element)
{
    ScrollList *list_handle;

    list_handle = element->list;
    if (list_handle != 0) {
        scroll_list_render_gtmenu(ot, list_handle);
    }
}

static const char g_trade_htm_13[16] = "trade-nocar.htm";
static const char g_trade_htm_12[20] = "trade-nodata.htm";
static const char g_trade_htm_11[24] = "trade-incorrectdata.htm";
static const char g_trade_htm_10[16] = "trade-error.htm";
static const char g_trade_htm_9[20] = "trade-unformat.htm";
static const char g_trade_htm_8[20] = "trade-cardbreak.htm";
static const char g_trade_htm_7[20] = "trade-nocard.htm";
static const char g_trade_htm_6[16] = "trade-full.htm";
static const char g_trade_htm_5[16] = "trade-money.htm";
static const char g_trade_htm_4[16] = "trade-buy.htm";
static const char g_trade_htm_3[20] = "trade-buy-conf.htm";
static const char g_trade_htm_2[16] = "trade-info.htm";
static const char g_trade_htm_1[20] = "trade-loading.htm";
static const char g_trade_htm_0[12] = "trade.htm";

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
    struct TradeCosts *costs = &trade_state.costs;
    struct TradeState *trade = (struct TradeState *)((char *)costs - BSS_OFFSETOF(struct TradeState, costs));
#if defined(VERSION_US) || defined(VERSION_EU)
    char *name = trade->name;
#else
    char *name = (char *)costs - sizeof(trade->name);
#endif

    total = trade_state.costs.parts + trade_state.costs.car.value;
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
    if (trade_state.state == 4) {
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

/* The trade screen's car list: up and down move the selection, triangle or square leave
 * the screen, circle or cross take the highlighted car. */

void menu_play_sfx_gtmenu(int id);
void trade_select_car(void);
void trade_set_page(int state);
void trade_close(void);
int scroll_list_get_slot(int use_secondary);

void trade_list_event(MenuEvent *event)
{
    ScrollList *list;
    int type;
    int buttons;
    int step;
    int sel;
    ItemList *items;
    int count;

    list = (ScrollList *)scroll_list_get_slot(0);
    type = event->type;
    if (type == MENU_EVENT_PAD_PRESS || type == MENU_EVENT_PAD_REPEAT) {
        buttons = event->buttons;
        step = 0 - (unsigned char)((buttons & 0x10) != 0);
        if ((buttons & 0x40) != 0) {
            step = 1;
        }
        if (step != 0) {
            sel = list->sel;
            items = list->items;
            sel += step;
            count = items->count;
            if (sel < 0 || sel >= count) {
                menu_play_sfx_gtmenu(6);
            } else {
                menu_play_sfx_gtmenu(0);
                list->sel = sel;
                trade_state.option = sel;
            }
        } else if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(3);
            trade_close();
        } else if ((event->buttons & 0x6000) != 0) {
            menu_play_sfx_gtmenu(5);
            trade_select_car();
            trade_set_page(4);
        }
    }
}

/* Trade screen: create the page's car list widget from the primary item list. */

int item_list_primary(void);
struct ScrollListObject;
struct ScrollListRect;
struct ScrollListObject *scroll_list_create_gtmenu(struct ScrollListRect *r, int list_ptr, char price_mode);
void scroll_list_set_slot_gtmenu(int widget_ptr, int slot_index);

CreatedList trade_list_create(PageWidget *widget, int keep)
{
    CreatedList res;
    int *box = (int *)widget;
    ItemList *items;
    ScrollList *list;

    if (keep == 0) {
        trade_list_rect_lo = box[0];
        trade_list_rect_hi = box[1];
    }
    items = (ItemList *)item_list_primary();
    list = (ScrollList *)scroll_list_create_gtmenu((struct ScrollListRect *)box, (int)items, 2);
    scroll_list_set_slot_gtmenu((int)list, 0);
    res.list = list;
    return res;
}

void trade_list_draw(int ot, struct PageWidget *element)
{
    trade_draw_list_widget(ot, element);
}

/* Trade screen: the number of cars in the garage read from the other memory card. */

typedef struct {
    char lead_padding[0x200];
    GarageSave garage;
} TradeSaveBuf;

int trade_garage_count(void)
{
    return ((TradeSaveBuf *)g_gtmenu_trade_save_buf_ptr)->garage.count;
}

char *trade_garage_get_car(int idx)
{
    int off = idx * 96 + 940;
    return off + g_gtmenu_trade_save_buf_ptr;
}

int trade_garage_get_price(int idx)
{
    return ((TradeSaveBuf *)g_gtmenu_trade_save_buf_ptr)->garage.car_prices[idx];
}

struct PulseState;
void pulse_box(int ot, int box, struct PulseState *state);
int darken_box(int ot, int box, int level);

void trade_draw_choice_boxes(int ot, int option)
{
    pulse_box(ot, (int)&((struct MenuBounds *)trade_state.boxes)[option], &g_gtmenu_trade_pulse_state);
    darken_box(ot, (int)&((struct MenuBounds *)trade_state.boxes)[option ^ 1], 128);
}

static void trade_draw_options(int ot)
{
    darken_box(ot, (int)trade_state.boxes, 0xff);
    darken_box(ot, (int)&trade_state.boxes[1], 0xff);
}
#ifndef VERSION_WEST
const char k_gtmenu_trade_mc_checking_jp[36] = {
    165, 225, 165, 226, 165, 234, 161, 188, 165, 171, 161, 188, 165, 201, 164, 242, 165, 193, 165,
    167, 165, 195, 165, 175, 195, 230, 164, 199, 164, 185, 161, 163, 0, 0, 0, 0,
};
const char k_gtmenu_trade_please_wait_jp[24] = {
    164, 183, 164, 208, 164, 233, 164, 175, 164, 170, 194, 212, 164, 193, 178, 188, 164, 181, 164,
    164, 161, 163, 0, 0,
};
#endif

void trade_draw_card_check(int ot)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    short rect[4];

    rect[0] = 0;
#ifdef VERSION_EU
    rect[1] = 366;
    rect[2] = 640;
    rect[3] = 382;
#else
    rect[1] = 350;
    rect[2] = 640;
    rect[3] = 366;
#endif
    draw_text_in_box(ot, rect, 0x707070, g_gtmenu_us_loc_mc_checking_str);
#else
    draw_kanji_text(ot, 0xc8, 0x154, 0x707070, 0, (int)k_gtmenu_trade_mc_checking_jp);
    draw_kanji_text(ot, 0xf0, 0x168, 0x707070, 0, (int)k_gtmenu_trade_please_wait_jp);
#endif
    trade_draw_options(ot);
}

static short g_gtmenu_trade_loading_scroll = 0;
static unsigned short g_gtmenu_trade_loading_phase = 0;
void *emit_draw_area_prim(unsigned int *ot, unsigned int offset, unsigned int top_left, unsigned int bottom_right);

void trade_draw_loading(int ot)
{
    int scroll;
    int phase;
    int pulse;
    int col;
    int i;
    int x;
    int y;

    scroll = g_gtmenu_trade_loading_scroll + 1;
    if (scroll >= 160) {
        scroll -= 160;
    }
    g_gtmenu_trade_loading_scroll = scroll;
    phase = g_gtmenu_trade_loading_phase + 8;
    g_gtmenu_trade_loading_phase = phase;
    pulse = (255 - (phase & 0x1ff)) >> 1;
    if (pulse < 0) {
        pulse = -pulse;
    }
    emit_draw_area_prim(ot, 0, 0, 0x77e7f);
    menu_font_select(MENU_FONT_24);
    col = pulse & 0xff;
    menu_font_set_color(col | (col << 8) | 0x800000);
    i = 0;
    x = 72 - scroll;
    y = 272;
    do {
        menu_font_draw_text(ot, x, y, "LOADING");
        i++;
        x += 160;
    } while (i < 3);
    emit_draw_area_prim(ot, 0, 0x36048, 0x5415d);
}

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
    page = trade_state.state;
    switch (page) {
    case TRADE_PAGE_CONFIRM_BUY:
    case TRADE_PAGE_BUY_DONE:
        trade_draw_car_info(ot);
        trade_draw_choice_boxes(ot, trade_state.option);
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
        trade_draw_choice_boxes(ot, trade_state.option);
        break;
    }
}

void trade_draw(MenuEvent *event)
{
    short delay;

    if (event->type == MENU_EVENT_DRAW) {
        delay = trade_state.delay;
        if (delay != 0) {
            trade_state.delay = delay - 1;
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

void trade_poll_card(void)
{
    mc_request_poll(&trade_state.mc_req);
}

extern const char game_data_file_name[];
int mc_request_read(MemoryCardRequest *mc, const char *name, void *buf, int blocks);

void trade_read_card(void)
{
    int next;

    switch (*(unsigned short *)&g_mc_port_state) {
    case TRADE_MC_OK:
        switch (mc_request_read((int)&trade_state.mc_req, (int)game_data_file_name, g_gtmenu_trade_save_buf_ptr, 5)) {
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

void save_unpack_car_ids(GarageSave *save);

typedef struct {
    char card_header_padding[0x200];
    int save_header_reserved;
    int credits;
    int game_day;
    char pad20c[0xe];
    short car_count;
} GameDataFile;

void shop_build_trade_list(void);

enum {
    TRADE_CHK_MC_BUSY = 0,
    TRADE_CHK_MC_OK = 1,
    TRADE_CHK_MC_NO_CARD = 2,
    TRADE_CHK_MC_UNFORMATTED = 3,
    TRADE_CHK_MC_PENDING = 4,
    TRADE_CHK_MC_IO_ERROR = 5
};

void trade_check_data(void)
{
    switch (*(unsigned short *)&g_mc_port_state) {
    case TRADE_CHK_MC_OK:
        if (save_checksum_ok(g_gtmenu_trade_save_buf_ptr + 0x200) == 0) {
            trade_set_page(12);
            break;
        }
        if (((GameDataFile *)g_gtmenu_trade_save_buf_ptr)->game_day == 0 ||
            ((GameDataFile *)g_gtmenu_trade_save_buf_ptr)->car_count == 0) {
            trade_set_page(14);
            break;
        }
        save_unpack_car_ids(g_gtmenu_trade_save_buf_ptr + 0x200);
#ifdef VERSION_WEST
        shop_build_trade_list();
#else
        shop_build_trade_list();
#endif
        trade_set_page(3);
        break;
    case TRADE_CHK_MC_NO_CARD:
    case TRADE_CHK_MC_UNFORMATTED:
    case TRADE_CHK_MC_IO_ERROR:
        trade_set_page(11);
        break;
    case TRADE_CHK_MC_BUSY:
    case TRADE_CHK_MC_PENDING:
        break;
    }
}

/* Trade screen: a choice box's pad press: left/right move the choice, circle/cross accept,
 * triangle/square cancel. */

void trade_handle_choice_pad(MenuEvent *event, void (*adjust)(int), void (*accept)(void), void (*cancel)(void))
{
    if (event->type == MENU_EVENT_PAD_PRESS) {
        if ((event->buttons & 0x80) != 0) {
            adjust(-1);
        } else if ((event->buttons & 0x20) != 0) {
            adjust(1);
        } else if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(3);
            cancel();
        } else if ((event->buttons & 0x6000) != 0) {
            menu_play_sfx_gtmenu(5);
            accept();
        }
    }
}

/* Trade screen: any face button plays the confirm sound and runs the given action. */

int trade_handle_any_btn(MenuEvent *event, int (*action)(void))
{
    int result;

    if (event->type == MENU_EVENT_PAD_PRESS) {
        result = event->buttons & 0xf000;
        if (result != 0) {
            menu_play_sfx_gtmenu(5);
            result = action();
        }
    } else {
        result = 0x18;
    }
    return result;
}

void trade_choice_noop(void)
{
}

void trade_move_choice(int delta)
{
    int v = trade_state.option + delta;

    if ((unsigned int)v >= 2) {
        menu_play_sfx_gtmenu(6);
    } else {
        menu_play_sfx_gtmenu(0);
        trade_state.option = v;
        g_gtmenu_trade_pulse_state.level = 100;
    }
}

void trade_close(void);

static void trade_accept_start(void)
{
    if (trade_state.option == 0) {
        mc_request_queue_check(&trade_state.mc_req, 4);
        trade_state.state = 1;
    } else {
        trade_close();
    }
}

void trade_set_page(int state);

static void trade_accept_retry(void)
{
    if (trade_state.option == 0) {
        trade_set_page(0);
    } else {
        trade_close();
    }
}

int trade_buy_car(void);

static void trade_accept_buy(void)
{
    if (trade_state.option == 0) {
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
    if (trade_state.option == 0) {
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
    if (trade_state.delay == 0) {
        switch (trade_state.state) {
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

void load_menu_page(char *page_name);

void trade_set_page(int state)
{
    struct TradePageEntry *page;

    trade_state.state = state;
    page = &g_gtmenu_trade_page_table[state];
    trade_state.boxes[0] = page->pairs[0];
    trade_state.boxes[1] = page->pairs[1];
    trade_state.option = 0;
    trade_state.delay = 4;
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

    crt_memset(&trade_state, 0, sizeof(trade_state));
    mc_request_init(&trade_state.mc_req);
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

    mc_request_finish(&trade_state.mc_req);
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
