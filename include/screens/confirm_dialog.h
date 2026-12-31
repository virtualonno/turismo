#ifndef CONFIRM_DIALOG_H
#define CONFIRM_DIALOG_H

#include "../../src/GTMENU/menu_event.h"

extern void confirm_event(MenuEvent *event);
extern char confirm_kind;
extern short confirm_return_page;
extern unsigned short g_gtmenu_confirm_saved_item_id;
extern char g_gtmenu_confirm_show_power_diff;
extern char g_gtmenu_confirm_subject_kind;
extern int g_gtmenu_confirm_subject_text;
extern const char k_gtmenu_confirm_htm_buy_confirm[16];
extern const char k_gtmenu_confirm_htm_buy_parts_conf2[20];
extern const char k_gtmenu_confirm_htm_change[12];
extern const char k_gtmenu_confirm_htm_empty[4];
extern const char k_gtmenu_confirm_htm_false_racing[20];
extern const char k_gtmenu_confirm_htm_get_license[16];
extern const char k_gtmenu_confirm_htm_machine[12];
extern const char k_gtmenu_confirm_htm_more_money[16];
extern const char k_gtmenu_confirm_htm_need_4wd[16];
extern const char k_gtmenu_confirm_htm_need_a[12];
extern const char k_gtmenu_confirm_htm_need_b[12];
extern const char k_gtmenu_confirm_htm_need_ba[12];
extern const char k_gtmenu_confirm_htm_need_champ[16];
extern const char k_gtmenu_confirm_htm_need_ff[12];
extern const char k_gtmenu_confirm_htm_need_fr[12];
extern const char k_gtmenu_confirm_htm_need_ia[12];
extern const char k_gtmenu_confirm_htm_need_ja[12];
extern const char k_gtmenu_confirm_htm_need_jb[12];
extern const char k_gtmenu_confirm_htm_need_lightweight[24];
extern const char k_gtmenu_confirm_htm_need_normal[16];
extern const char k_gtmenu_confirm_htm_regulation[16];
extern const char k_gtmenu_confirm_htm_save_complete[20];
extern const char k_gtmenu_confirm_htm_sell_confirm[20];

#endif
