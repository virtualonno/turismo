/* The number of music tracks. */
#include "gtos_internal.h"

#ifndef VERSION_EU
extern int g_gtos_sysdat_bgm_count;

int music_track_count(void)
{
    return *(short *)&g_gtos_sysdat_bgm_count;
}
#endif
