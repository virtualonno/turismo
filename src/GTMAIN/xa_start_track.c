/* XA streaming: start the set track (resumed in Japan, played from its start in the Western builds). */
#include "gt_config.h"
#include "gtmain_internal.h"

#if GT_LOCALE_WEST
void xa_play(void);
#else
void xa_resume(void);
#endif
void xa_start_track(void)
{
    if (g_gtmain_xa_track_start_lba != 0) {
#if GT_LOCALE_WEST
        xa_play();
#else
        xa_resume();
#endif
    }
}
