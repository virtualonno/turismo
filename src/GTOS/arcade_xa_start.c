#include <sys/types.h>
#include <stdio.h>
#include "gtos_internal.h"

void arcade_xa_start(void)
{
    int track;

    *(char *)&g_gtos_arcade_xa_active = 1;
    track = music_track_from_id(0x17);
    xa_set_track(track, 1);
    printf((int)"set xa\n");
}

void arcade_xa_stop(void)
{
    *(char *)&g_gtos_arcade_xa_active = 0;
    cd_pause(0);
    printf((int)"stop xa\n");
}

void arcade_xa_poll(void)
{
    int active;

    active = *(char *)&g_gtos_arcade_xa_active;
    if (active == 1) {
        if (xa_poll_status() == 0) {
            xa_play_if_ready();
            printf((int)"restart xa\n");
        }
    }
}
