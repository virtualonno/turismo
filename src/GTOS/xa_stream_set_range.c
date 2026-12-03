#include <sys/types.h>
#include <libapi.h>
#include "gtos_internal.h"
/* Sets the XA stream's first and last sector and its interleave mask. */

void xa_stream_set_range(int start, int end, int mask)
{
    EnterCriticalSection();
    k_gtmain_footer_backdrop_rect = start;
    g_gtos_xa_track_end_lba = end;
    g_gtos_xa_interleave_mask = mask;
    ExitCriticalSection();
}

int xa_set_sector_cb(int callback)
{
    int prev_cb;

    prev_cb = g_gtos_cd_sector_callback_2;
    g_gtos_cd_sector_callback_2 = callback;
    return prev_cb;
}
