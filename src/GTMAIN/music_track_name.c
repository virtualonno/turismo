#include "gtmain_internal.h"

extern int g_gtmain_sysdat_xa_names;

int music_track_name(int track_index)
{
    return (int)(packed_str_at((char *)g_gtmain_sysdat_xa_names, track_index) + 1);
}
