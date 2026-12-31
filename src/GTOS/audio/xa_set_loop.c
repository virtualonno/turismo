#include "../gtos_data_externs.h"

void xa_set_loop(int loop_enable)
{
    *(short *)&g_gtos_xa_track_loop_enable = loop_enable;
}
