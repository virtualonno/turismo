/* Entry handler for the 2P BATTLE screen. */
#include "arcade_bonus.h"

#ifdef VERSION_WEST
#include "scroll_menu.h"

extern struct ScrollMenu g_gtos_2p_maker_menu_p1_us;
extern struct ScrollMenu g_gtos_2p_maker_menu_p2_us;
extern signed char g_gtos_car_sel_step_p1[];
extern signed char g_gtos_us_versus_p2_ready_flag;
extern unsigned char g_gtos_us_selected_language;
void arcade_midi_start(int track_index);
void carcade_select_car_slot(int car, int slot);
void carcade_cancel_player_load(int player);
void carcade_cancel_all_loads(void);
void arcade_xa_stop(void);
void scroll_menu_reset_gtos(struct ScrollMenu *menu);

int battle_2p_enter(void)
{
    int count;
    struct ScrollMenu *list0;
    struct ScrollMenu *list1;

    if (g_gtos_us_selected_language == 0) {
        g_gtos_2p_maker_menu_p1_us.items[1].flags = 8;
    }
    count = arcade_bonus_maker_count() + 6;
    list0 = &g_gtos_2p_maker_menu_p1_us;
    list1 = &g_gtos_2p_maker_menu_p2_us;
    list0->count = count;
    list1->count = count;
    arcade_xa_stop();
    arcade_midi_start(1);
    carcade_cancel_all_loads();
    carcade_cancel_player_load(0);
    carcade_cancel_player_load(1);
    carcade_select_car_slot(0, 0);
    carcade_select_car_slot(0, 1);
    g_gtos_car_sel_step_p1[0] = 0;
    g_gtos_us_versus_p2_ready_flag = 0;
    scroll_menu_reset_gtos(list0);
    scroll_menu_reset_gtos(list1);
    return 0;
}
#endif
