#include "gtmenu_internal.h"
#include "menu_event.h"

void save_unpack_car_ids(void *save);
void trade_set_page(int state);

typedef struct {
    char card_header_padding[0x200];
    int save_header_reserved;
    int credits;
    int game_day;
    char pad20c[0xe];
    short car_count;
} GameDataFile;

#ifdef VERSION_WEST
void rebuild_garage_catalogs(void);
#else
void shop_build_trade_list(void);
#endif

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
    switch (*(unsigned short *)&g_gtmenu_mc_last_result) {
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
        rebuild_garage_catalogs();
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

void menu_play_sfx_gtmenu(int);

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
