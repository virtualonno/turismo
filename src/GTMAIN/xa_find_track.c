#include <sys/types.h>
#include "gt_crt.h"
#include "gtmain_internal.h"
/* XA streaming: the index of the track called NAME in the XA directory, or -1. */


int xa_find_track(char *name)
{
    int count;
    int idx;

    count = music_track_count();
    for (idx = 0; idx < count; idx++) {
        if (strcmp(name, music_track_name(idx)) == 0) {
            return idx;
        }
    }
    return -1;
}

/* XA streaming: the sector after a stream of SIZE bytes starting at sector START. */
int xa_end_sector(int start, int size)
{
    return start + ((unsigned int)(size + 0x7ff) >> 0xb);
}

/* XA streaming: the CD mode byte sent by CdlSetmode before the stream is read. */
extern u_char g_gtmain_xa_cd_mode;

void xa_set_mode(int mode)
{
    g_gtmain_xa_cd_mode = mode ^ 0x68;
}

/* XA streaming: the file and channel sent by CdlSetfilter before the stream is read. */
extern u_char g_gtmain_xa_filter_file;
extern u_char g_gtmain_xa_filter_channel;

void xa_set_filter(int file, int chan)
{
    g_gtmain_xa_filter_file = file;
    g_gtmain_xa_filter_channel = chan;
}
