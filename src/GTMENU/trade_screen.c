#include "font_glyph.h"
#include "garage_save.h"
#include "mc_request.h"
#include "menu_box.h"
#include "menu_event.h"
#include "page_draw.h"
#include "page_widget.h"
#include "scroll_list.h"
#include "gtmenu_internal.h"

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
                g_gtmenu_trade_selected_opt = sel;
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

extern int g_gtmenu_trade_list_rect_lo;
extern int g_gtmenu_trade_list_rect_hi;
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
        g_gtmenu_trade_list_rect_lo = box[0];
        g_gtmenu_trade_list_rect_hi = box[1];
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

int trade_garage_count(void)
{
    return ((GarageSave *)(g_gtmenu_trade_save_buf_ptr + 0x200))->count;
}

char *trade_garage_get_car(int idx)
{
    int off = idx * 96 + 940;
    return off + g_gtmenu_trade_save_buf_ptr;
}

int trade_garage_get_price(int idx)
{
    return ((int *)(g_gtmenu_trade_save_buf_ptr + 0x21c))[idx];
}

struct PulseState;
extern char g_gtmenu_trade_opt_boxes[];
extern struct PulseState g_gtmenu_trade_pulse_state;
void pulse_box(int ot, int box, struct PulseState *state);
int darken_box(int ot, int box, int level);

void trade_draw_choice_boxes(int ot, int option)
{
    pulse_box(ot, (int)&((struct MenuBounds *)g_gtmenu_trade_opt_boxes)[option], &g_gtmenu_trade_pulse_state);
    darken_box(ot, (int)&((struct MenuBounds *)g_gtmenu_trade_opt_boxes)[option ^ 1], 128);
}

extern char g_gtmenu_trade_opt_box1[];

static void trade_draw_options(int ot)
{
    darken_box(ot, (int)g_gtmenu_trade_opt_boxes, 0xff);
    darken_box(ot, (int)g_gtmenu_trade_opt_box1, 0xff);
}
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmenu_us_loc_mc_checking_str[];
#else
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
void menu_font_select(int id);
void menu_font_set_color(int color);
void menu_font_draw_text(int ot, int x, int y, char *str_in);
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
        delay = *(short *)&g_gtmenu_trade_input_delay;
        if (delay != 0) {
            *(short *)&g_gtmenu_trade_input_delay = delay - 1;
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
int mc_request_read(MemoryCardRequest *mc, const char *name, void *buf, int blocks);

void trade_read_card(void)
{
    int next;

    switch (*(unsigned short *)&g_mc_port_state) {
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

extern char g_gtmenu_trade_pulse_phase;

void trade_move_choice(int delta)
{
    int v = g_gtmenu_trade_selected_opt + delta;

    if ((unsigned int)v >= 2) {
        menu_play_sfx_gtmenu(6);
    } else {
        menu_play_sfx_gtmenu(0);
        g_gtmenu_trade_selected_opt = v;
        g_gtmenu_trade_pulse_phase = 100;
    }
}
