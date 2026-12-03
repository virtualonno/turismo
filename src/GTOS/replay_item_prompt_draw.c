#include "scroll_menu.h"
#include "gtos_internal.h"

extern char *k_gtos_replay_mc_action_table[][5];
#if defined(VERSION_US) || defined(VERSION_EU)
int kanji_string_width(int);
void draw_kanji_string(int, int, int, int);
#else
int kanji_string_width(unsigned char *text);
void draw_kanji_string(void *ot, int x, int y, unsigned char *str);
#endif

void replay_item_prompt_draw(int ot, int x, int y, int item_idx, int mode)
{
    char *str;
    if ((mode == 0) & (g_gtos_replay_delete_chord != 0)) {
        mode = 1;
    }
    str = k_gtos_replay_mc_action_table[g_gtos_replay_list_items[item_idx].param][mode];
#if defined(VERSION_US) || defined(VERSION_EU)
    draw_kanji_string(ot, x - (kanji_string_width((int)str) >> 1), y, (int)str);
#else
    draw_kanji_string((void *)ot, x - (kanji_string_width((unsigned char *)str) >> 1), y, (unsigned char *)str);
#endif
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_tune_empty[];
extern char k_gtmain_eu_mc_overwrite_txt[], g_rpl_mc_str_1[], g_rpl_mc_str_2[], g_rpl_mc_str_3[], g_rpl_mc_str_4[], g_rpl_mc_str_5[], k_gtmain_eu_mc_new_file_txt[], k_gtmain_eu_mc_cancel_txt[], g_rpl_mc_str_8[];

char g_gtos_replay_list_menu_state[16] = { 0, 0, 0, 4, 0, 0, 0, 0, 0, 36, 4, 1, 0, 0, 0, 0 };
asm("\t.globl\tg_gtos_replay_list_menu_cursor\ng_gtos_replay_list_menu_cursor = g_gtos_replay_list_menu_state + 1\n");

char *k_gtos_replay_mc_action_table[6][5] = {
    { (char *)k_gtmain_eu_mc_overwrite_txt, (char *)g_rpl_mc_str_1, (char *)g_rpl_mc_str_2, (char *)g_rpl_mc_str_3, (char *)g_rpl_mc_str_3 },
    { (char *)g_rpl_mc_str_4, (char *)g_rpl_mc_str_1, (char *)g_rpl_mc_str_2, g_tune_empty, (char *)g_rpl_mc_str_5 },
    { (char *)k_gtmain_eu_mc_new_file_txt, g_tune_empty, g_tune_empty, g_tune_empty, g_tune_empty },
    { (char *)g_rpl_mc_str_4, g_tune_empty, g_tune_empty, g_tune_empty, g_tune_empty },
    { (char *)k_gtmain_eu_mc_cancel_txt, (char *)k_gtmain_eu_mc_cancel_txt, (char *)k_gtmain_eu_mc_cancel_txt, (char *)k_gtmain_eu_mc_cancel_txt, (char *)k_gtmain_eu_mc_cancel_txt },
    { (char *)g_rpl_mc_str_8, (char *)g_rpl_mc_str_8, (char *)g_rpl_mc_str_8, g_tune_empty, g_tune_empty },
};
#endif
