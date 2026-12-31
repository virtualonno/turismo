#include "gt_crt.h"
#include "../gtmain_internal.h"

int find_sky_or_music_file(void)
{
#if GT_LOCALE_WEST
    return crt_getenv((int)"music.file");
#else
    return crt_getenv((int)"sky.file");
#endif
}
