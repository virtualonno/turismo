#include "xa_track.h"
#include "gtos_internal.h"

extern struct XaTrack *g_gtos_sysdat_xa_tracks;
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
    start = g_gtos_sysdat_xa_tracks[track].offset + music_file_pos;
    size = g_gtos_sysdat_xa_tracks[track].sectors << 11;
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
