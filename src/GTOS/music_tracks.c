#include "gt_crt.h"
#include "gtos_internal.h"

/* The number of music tracks. */

#ifndef VERSION_EU
extern short g_gtos_sysdat_bgm_count;

int music_track_count(void)
{
    return g_gtos_sysdat_bgm_count;
}
#endif

/* The GTENV setting naming the music file. */

int env_get_music_file(void)
{
    return crt_getenv("music.file");
}
