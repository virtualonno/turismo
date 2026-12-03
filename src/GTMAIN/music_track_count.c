#include "gtmain_internal.h"

extern short g_gtmain_sysdat_xa_count;

int music_track_count(void)
{
    int count;

    count = g_gtmain_sysdat_xa_count;
    return count;
}
