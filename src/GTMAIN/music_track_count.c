#include "gtmain_internal.h"

extern int g_gtmain_sysdat_xa_count;

int music_track_count(void)
{
    int count;

    count = *(short *)&g_gtmain_sysdat_xa_count;
    return count;
}
