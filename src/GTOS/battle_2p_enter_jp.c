#include "arcade_bonus.h"
#include "scroll_menu.h"
#include "gtos_internal.h"

extern struct ScrollMenu g_gtos_2p_maker_menu_p1;
extern struct ScrollMenu g_gtos_2p_maker_menu_p2;
void scroll_menu_reset_gtos(struct ScrollMenu *);

enum {
    BATTLE_2P_ENTER_STEP_MAKER = 0
};

int battle_2p_enter(void)
{
    int count;
    struct ScrollMenu *list0;
    struct ScrollMenu *list1;

    count = arcade_bonus_maker_count() + 6;
    list0 = &g_gtos_2p_maker_menu_p1;
    list1 = &g_gtos_2p_maker_menu_p2;
    list0->count = count;
    list1->count = count;
    arcade_xa_stop();
    arcade_midi_start(1);
    carcade_cancel_all_loads();
    carcade_cancel_player_load(0);
    carcade_cancel_player_load(1);
    carcade_select_car_slot(0, 0);
    carcade_select_car_slot(0, 1);
    g_gtos_car_sel_step_p1 = BATTLE_2P_ENTER_STEP_MAKER;
    g_gtos_car_sel_step_p2 = BATTLE_2P_ENTER_STEP_MAKER;
    scroll_menu_reset_gtos(list0);
    scroll_menu_reset_gtos(list1);
    return 0;
}
