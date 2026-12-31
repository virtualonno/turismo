#include "gt_config.h"
#include "../system_dat.h"
#include "audio/xa_track.h"
#include "../gtos_internal.h"
#include "cd/cd_decls.h"
#include "audio/audio_decls.h"

#define XA_TRACK_NAMES_CONST
#define XA_TRACK_NAMES_TABLE k_gtos_bgm_track_names
#include "audio/xa_track_names.inc"
#undef XA_TRACK_NAMES_TABLE
#undef XA_TRACK_NAMES_CONST

int music_track_from_id(int track_id)
{
    return music_track_index(k_gtos_bgm_track_names[track_id]);
}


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
    GTOS_XA_SET_LOOP(loop);
    xa_stream_set_range(start, end, 3);
    g_gtos_xa_cur_lba = start;
    return 1;
}


int xa_poll_status(void)
{
    return xa_get_status(1);
}


void xa_play_if_ready(void)
{
    if (xa_track_start != 0) {
        xa_stream_start();
    }
}
