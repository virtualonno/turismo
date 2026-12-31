#include "gt_config.h"
#include "../system_dat.h"
#include "gt_crt.h"
#include "../gtos_internal.h"

/* The number of music tracks. */

#if !GT_LOCALE_EU

int music_track_count(void)
{
    return GTOS_SYSTEM_DAT->music_count;
}
#endif

/* The GTENV setting naming the music file. */

int env_get_music_file(void)
{
    return crt_getenv("music.file");
}
