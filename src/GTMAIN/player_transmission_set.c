#include "gtmain_internal.h"
#include "car_physics.h"

extern char g_gtmain_car0_phys_state[];
extern int g_gtmain_replay_primary_physics_opt;
void car_set_drive_modes(CarPhys *car, int physics_mode, int control_mode, int trans_mode);

int set_player_transmission(int trans_mode)
{
    car_set_drive_modes((CarPhys *)g_gtmain_car0_phys_state, -1, -1, trans_mode);
    g_gtmain_car0_trans_mode = trans_mode;
    *(char *)&g_gtmain_replay_primary_physics_opt = trans_mode;
}
