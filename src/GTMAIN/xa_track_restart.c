#include "gtmain_internal.h"

extern signed char g_gtmain_xa_music_playing;
extern unsigned char g_gtmain_xa_track_finished_flag;

#ifdef VERSION_WEST
int xa_resume_if_active(void);
#endif

void restart_xa_track(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_gtmain_bgm_music_setting != 0 &&
#else
    if (g_gtmain_bgm_music_setting == 0 &&
#endif
        g_gtmain_xa_music_playing != 0) {
        if (xa_repeat == 0 && g_gtmain_xa_track_finished_flag != 0) {
            g_gtmain_xa_music_playing = 0;
        } else {
#ifdef VERSION_WEST
            xa_resume_if_active();
#else
            xa_start_track();
#endif
        }
    }
}
