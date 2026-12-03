/* VS screen battle launch: copies chosen gear modes and starts 2P battle. */
#include "vs_screen.h"

extern VsState *g_gtmenu_vs_state_ptr;
extern volatile int g_gtmenu_exit_flags;
void set_game_mode(int, int, const void *, const void *, int);
void gtmenu_set_return_mode(int);
void vs_screen_free(void);

void vs_start_battle(void)
{
    g_gtmenu_vs_state_ptr->garages[0].cars[g_gtmenu_vs_state_ptr->car_index[0]][93] = g_gtmenu_vs_state_ptr->transmission[0];
    g_gtmenu_vs_state_ptr->garages[1].cars[g_gtmenu_vs_state_ptr->car_index[1]][93] = g_gtmenu_vs_state_ptr->transmission[1];
    set_game_mode(
        2,
        0,
        g_gtmenu_vs_state_ptr->garages[0].cars[g_gtmenu_vs_state_ptr->car_index[0]],
        g_gtmenu_vs_state_ptr->garages[1].cars[g_gtmenu_vs_state_ptr->car_index[1]],
        g_gtmenu_vs_state_ptr->selection
    );
    gtmenu_set_return_mode(5);
    g_gtmenu_exit_flags |= 0x80000002U;
    vs_screen_free();
}
