#include "gtos_internal.h"

extern char g_gtos_menu_xa_bgm_active_eu[];
void shell_xa_stop();

void shell_xa_play(int track_id)
{
    int active_ptr;
    char v2;
    int v3;

    active_ptr = (int)g_gtos_menu_xa_bgm_active_eu;
    v2 = *(char *)active_ptr;
    if (v2 != 0) {
        shell_xa_stop();
    }
    *(char *)active_ptr = 1;
    v3 = music_track_from_id(track_id);
    xa_set_track(v3, 1);
}


void shell_xa_stop(void)
{
    *(char *)&g_gtos_option_xa_active = 0;
    cd_pause(1);
}
