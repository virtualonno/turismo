#include "system_dat.h"
#include "xa_track.h"
#include "gtos_internal.h"

#ifdef VERSION_US
const char *k_gtos_bgm_track_names[26] = {
    "gar", "ash", "gar", "high", "aut", "oxy", "oxy", "skel",
    "aut", "ind", "sq", "sr", "eq", "er", "ret", "wr",
    "los", "ran", "gc", "gold", "silv", "bro", "info", "ma",
    "qm", "good",
};
#elif defined(VERSION_EU)
const char *k_gtos_bgm_track_names[26] = {
    "gar", "ash", "swt", "coab", "sha", "tan", "oxy", "skel",
    "aut", "ind", "sq", "sr", "eq", "er", "ret", "wr",
    "los", "ran", "gc", "gold", "silv", "bro", "info", "ma",
    "qm", "good",
};
#else
const char *k_gtos_bgm_track_names[26] = {
    "freedom", "nobody", "green", "gt_1", "gt_2", "motc_4", "jazz", "ltw",
    "mtl_1", "gt_3", "st_se", "st2_se", "finsh2", "finsh3", "retire", "win_se",
    "fail", "ranking", "w_cha_se", "gold", "silver", "bronze", "license", "m_menu",
    "q_menu", "goodies",
};
#endif

int music_track_from_id(int track_id)
{
    return music_track_index(k_gtos_bgm_track_names[track_id]);
}

extern int music_file_pos;
extern int xa_track_size;
#if defined(VERSION_US) || defined(VERSION_EU)
void xa_set_loop(int);
#else
void xa_set_loop_jp(int);
#endif

int xa_set_track(int track, int loop)
{
    int start, size, end;
    cd_set_mode(0);
    start = ((struct XaTrack *)GTOS_SYSTEM_DAT->music_tracks)[track].offset + music_file_pos;
    size = ((struct XaTrack *)GTOS_SYSTEM_DAT->music_tracks)[track].sectors << 11;
    xa_track_start = start;
    xa_track_size = size;
    end = cd_lba_advance(start, size);
    xa_stream_set_mode(0);
    xa_stream_set_filter(1, track & 3);
#if defined(VERSION_US) || defined(VERSION_EU)
    xa_set_loop(loop);
#else
    xa_set_loop_jp(loop);
#endif
    xa_stream_set_range(start, end, 3);
    k_gtmain_footer_choice_right_rect = start;
    return 1;
}

int xa_get_status(int poll_cd);

int xa_poll_status(void)
{
    return xa_get_status(1);
}

void xa_stream_start(void);

void xa_play_if_ready(void)
{
    if (xa_track_start != 0) {
        xa_stream_start();
    }
}
