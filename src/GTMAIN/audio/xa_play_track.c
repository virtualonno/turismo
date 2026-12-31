/* XA streaming: play the set track from its start, if one is set. */
#include "../gtmain_internal.h"

void xa_play_track(void)
{
    if (g_gtmain_xa_track_start_lba != 0) {
        xa_play();
    }
}
