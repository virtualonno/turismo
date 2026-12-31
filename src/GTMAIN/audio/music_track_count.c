#include "../gtmain_internal.h"
#include "../gtmain_data_externs.h"


int music_track_count(void)
{
    int count;

    count = g_gtmain_sysdat_xa_count;
    return count;
}
