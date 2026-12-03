#include "gtmain_internal.h"

void sfx_play_stereo(void *entry, int stereo);

void play_race_sfx(int sfx_id)
{
    int f;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    if (g_gtmain_sfx_volume_setting != 0) {
        return;
    }
#endif
    f = 0;
    if (sfx_id == 8 || sfx_id == 10) {
        f = 1;
    }
    sfx_play_stereo(g_gtmain_sfx_entry_table + sfx_id * 20, f);
}
