#include "gtmain_internal.h"


int transmission_choice_update(void)
{
    int choice;
    int v2;
    int v3;

    choice = choice_box_update_input();
    if ((unsigned int)(choice < 2) != 0 && choice >= 0) {
        *(char *)&g_gtmain_prestart_gear_select = 0;
        play_race_sfx(4);
    } else {
        v2 = start_countdown_seconds;
        if (v2 == 0) {
            *(char *)&g_gtmain_prestart_gear_select = 0;
        }
    }
    v3 = g_gtmain_footer_choice_index;
    return set_player_transmission((unsigned char)(v3 != 0));
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern const char k_gtmain_hud_at_label[];
extern const char k_gtmain_hud_mt_label[];
#else
const char k_gtmain_hud_at_label[4] = "AT";
const char k_gtmain_hud_mt_label[4] = "MT";
#endif
extern short k_gtmain_transmission_right_rect[4];

void draw_transmission_choice_boxes(void)
{
    void *ot = g_gtmain_ot_cur_prio2_hud;
    int at_color = choice_box_blink_color(0);
    int mt_color = 0;
    if (g_gtmain_footer_choice_index != 0) {
        int swap_color = at_color;
        at_color = mt_color;
        mt_color = swap_color;
    }
    draw_choice_box(ot, at_color, k_gtmain_hud_at_label, k_gtmain_transmission_left_rect, 64);
    draw_choice_box(ot, mt_color, k_gtmain_hud_mt_label, k_gtmain_transmission_right_rect, 160);
}

extern int replay_mode;
extern signed char g_gtmain_prestart_gear_select;
extern signed char g_gtmain_replay_blink_counter;

void race_hud_overlay_update(void)
{
    switch (replay_mode) {
    case 0:
        if (g_gtmain_prestart_gear_select != 0) {
            transmission_choice_update();
        }
        break;
    case 1:
        g_gtmain_replay_blink_counter++;
        if (g_gtmain_replay_blink_counter >= 7) {
            g_gtmain_replay_blink_counter = -3;
        }
        break;
    }
}
