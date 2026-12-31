/* Confirm dialog: open the shop confirm or notice page of a kind over the current screen. */
#include "gt_config.h"
#include "../menu_event.h"
#include "screens/confirm_dialog.h"
#include "screens/screens_decls.h"
#include "menu/menu_decls.h"
#include "../gtmenu_internal.h"


static char *confirm_pages[26] = {
    (char *)k_gtmenu_confirm_htm_buy_confirm, (char *)k_gtmenu_confirm_htm_buy_parts_conf2, (char *)k_gtmenu_confirm_htm_sell_confirm, (char *)k_gtmenu_confirm_htm_change,
    (char *)k_gtmenu_confirm_htm_machine, (char *)k_gtmenu_confirm_htm_need_b, (char *)k_gtmenu_confirm_htm_need_a, (char *)k_gtmenu_confirm_htm_need_ia,
    (char *)k_gtmenu_confirm_htm_get_license, (char *)k_gtmenu_confirm_htm_regulation, (char *)k_gtmenu_confirm_htm_empty, (char *)k_gtmenu_confirm_htm_empty,
    (char *)k_gtmenu_confirm_htm_empty, (char *)k_gtmenu_confirm_htm_empty, (char *)k_gtmenu_confirm_htm_save_complete, (char *)k_gtmenu_confirm_htm_more_money,
    (char *)k_gtmenu_confirm_htm_need_champ, (char *)k_gtmenu_confirm_htm_need_ja, (char *)k_gtmenu_confirm_htm_need_jb, (char *)k_gtmenu_confirm_htm_need_ba,
    (char *)k_gtmenu_confirm_htm_need_normal, (char *)k_gtmenu_confirm_htm_need_ff, (char *)k_gtmenu_confirm_htm_need_fr, (char *)k_gtmenu_confirm_htm_need_4wd,
    (char *)k_gtmenu_confirm_htm_need_lightweight, (char *)k_gtmenu_confirm_htm_false_racing,
};
#if GT_LOCALE_WEST
int car_logo_load_current_west(void);
#else
int car_logo_load_current(void);
#endif

void confirm_open(int kind, int subject_text, int return_page, int subject_kind)
{
    void (**handler)(MenuEvent *);
    void (*previous)(MenuEvent *);
    unsigned short prev_306;
    unsigned short prev_page;

    handler = &g_gtmenu_active_event_handler;
    g_gtmenu_confirm_subject_text = subject_text;
    previous = *handler;
    confirm_active = 1;
    *handler = confirm_event;
    prev_306 = g_gtmenu_cur_page_sub_id;
    prev_page = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = 658;
    confirm_return_page = return_page;
    g_gtmenu_confirm_subject_kind = subject_kind;
    confirm_kind = kind;
    g_gtmenu_confirm_show_power_diff = 0;
    g_gtmenu_cur_page_sub_id = 0;
    g_gtmenu_confirm_saved_item_id = prev_306;
    g_gtmenu_confirm_prev_handler = previous;
    g_gtmenu_confirm_saved_item_id = prev_306;
    g_gtmenu_prev_page_id = prev_page;
    switch (kind) {
    case 9:
#if GT_LOCALE_WEST
        car_logo_load_current_west();
#else
        car_logo_load_current();
#endif
        break;
    case 14: {
        unsigned short p = g_gtmenu_cur_page_id;
        g_gtmenu_cur_page_id = 659;
        g_gtmenu_prev_page_id = p;
        break;
    }
    }
    load_menu_page(confirm_pages[kind]);
}
