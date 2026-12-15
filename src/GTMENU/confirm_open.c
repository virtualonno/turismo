/* Confirm dialog: open the shop confirm or notice page of a kind over the current screen. */
#include "gt_config.h"
#include "menu_event.h"

extern void (*g_gtmenu_active_event_handler)(MenuEvent *);
extern void (*g_gtmenu_confirm_prev_handler)(MenuEvent *);
void confirm_event(MenuEvent *event);
extern int confirm_active;
extern short confirm_return_page;
extern unsigned short g_gtmenu_confirm_saved_item_id;
extern int g_gtmenu_confirm_subject_text;
extern char g_gtmenu_confirm_subject_kind;
extern char confirm_kind;
extern char g_gtmenu_confirm_show_power_diff;

extern const char k_gtmenu_confirm_htm_false_racing[20];
extern const char k_gtmenu_confirm_htm_need_lightweight[24];
extern const char k_gtmenu_confirm_htm_need_4wd[16];
extern const char k_gtmenu_confirm_htm_need_fr[12];
extern const char k_gtmenu_confirm_htm_need_ff[12];
extern const char k_gtmenu_confirm_htm_need_normal[16];
extern const char k_gtmenu_confirm_htm_need_ba[12];
extern const char k_gtmenu_confirm_htm_need_jb[12];
extern const char k_gtmenu_confirm_htm_need_ja[12];
extern const char k_gtmenu_confirm_htm_need_champ[16];
extern const char k_gtmenu_confirm_htm_more_money[16];
extern const char k_gtmenu_confirm_htm_save_complete[20];
extern const char k_gtmenu_confirm_htm_empty[4];
extern const char k_gtmenu_confirm_htm_regulation[16];
extern const char k_gtmenu_confirm_htm_get_license[16];
extern const char k_gtmenu_confirm_htm_need_ia[12];
extern const char k_gtmenu_confirm_htm_need_a[12];
extern const char k_gtmenu_confirm_htm_need_b[12];
extern const char k_gtmenu_confirm_htm_machine[12];
extern const char k_gtmenu_confirm_htm_change[12];
extern const char k_gtmenu_confirm_htm_sell_confirm[20];
extern const char k_gtmenu_confirm_htm_buy_parts_conf2[20];
extern const char k_gtmenu_confirm_htm_buy_confirm[16];
static char *confirm_pages[26] = {
    (void *)&k_gtmenu_confirm_htm_buy_confirm, (void *)&k_gtmenu_confirm_htm_buy_parts_conf2, (void *)&k_gtmenu_confirm_htm_sell_confirm, (void *)&k_gtmenu_confirm_htm_change,
    (void *)&k_gtmenu_confirm_htm_machine, (void *)&k_gtmenu_confirm_htm_need_b, (void *)&k_gtmenu_confirm_htm_need_a, (void *)&k_gtmenu_confirm_htm_need_ia,
    (void *)&k_gtmenu_confirm_htm_get_license, (void *)&k_gtmenu_confirm_htm_regulation, (void *)&k_gtmenu_confirm_htm_empty, (void *)&k_gtmenu_confirm_htm_empty,
    (void *)&k_gtmenu_confirm_htm_empty, (void *)&k_gtmenu_confirm_htm_empty, (void *)&k_gtmenu_confirm_htm_save_complete, (void *)&k_gtmenu_confirm_htm_more_money,
    (void *)&k_gtmenu_confirm_htm_need_champ, (void *)&k_gtmenu_confirm_htm_need_ja, (void *)&k_gtmenu_confirm_htm_need_jb, (void *)&k_gtmenu_confirm_htm_need_ba,
    (void *)&k_gtmenu_confirm_htm_need_normal, (void *)&k_gtmenu_confirm_htm_need_ff, (void *)&k_gtmenu_confirm_htm_need_fr, (void *)&k_gtmenu_confirm_htm_need_4wd,
    (void *)&k_gtmenu_confirm_htm_need_lightweight, (void *)&k_gtmenu_confirm_htm_false_racing,
};
extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
extern unsigned short g_gtmenu_cur_page_sub_id;
#if GT_LOCALE_WEST
int car_logo_load_current_west(void);
#else
int car_logo_load_current(void);
#endif
void load_menu_page(char *page_name);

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
