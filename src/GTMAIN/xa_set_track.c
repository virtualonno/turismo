#include "xa_track.h"
#include "gtmain_internal.h"

extern struct XaTrack *g_gtmain_sysdat_xa_tracks;
extern int g_gtmain_xa_track_byte_size;
void cd_set_drive_mode(unsigned char);
#if defined(VERSION_US) || defined(VERSION_EU)
void font_set_spacing(int);
#else
void xa_set_repeat(int);
#endif

int xa_set_track(int track, int loop)
{
    struct XaTrack *entry;
    int start;
    int size;
    int end;
    cd_set_drive_mode(0);
    entry = &g_gtmain_sysdat_xa_tracks[track];
    start = entry->offset + g_gtmain_xa_base_lba;
    size = entry->sectors << 11;
    g_gtmain_xa_track_start_lba = start;
    g_gtmain_xa_track_byte_size = size;
    end = xa_end_sector(start, size);
    xa_set_mode(0);
    xa_set_filter(1, track & 3);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_set_spacing(loop);
#else
    xa_set_repeat(loop);
#endif
    xa_set_range(start, end, 3);
    g_gtmain_xa_cur_sector = start;
    return 1;
}
