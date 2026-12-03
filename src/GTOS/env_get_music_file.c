/* The GTENV setting naming the music file. */
#include "gt_crt.h"
#include "gtos_internal.h"

int env_get_music_file(void)
{
    return crt_getenv("music.file");
}
