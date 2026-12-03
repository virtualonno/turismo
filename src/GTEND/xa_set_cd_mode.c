#include <sys/types.h>
#include <libapi.h>
#include "gtend_internal.h"
/* Sets the CD mode byte the drive is next sent by CdlSetmode. */


void xa_set_cd_mode(int mode)
{
    g_gtend_xa_cd_mode = mode ^ 0x68;
}

/* XA streaming: the file and channel sent by CdlSetfilter before the stream is read. */
extern u_char g_gtend_xa_filter_file;
extern u_char g_gtend_xa_filter_channel;

void xa_set_filter(int file, int chan)
{
    g_gtend_xa_filter_file = file;
    g_gtend_xa_filter_channel = chan;
}

void xa_set_loop(int enable)
{
    g_gtend_xa_loop_flag = enable;
}

/* CD stream: set the sectors played, start to end, and the mask of position bits
   xa_check_end takes from start. */

void xa_set_sector_range(int start, int end, int mask)
{
    EnterCriticalSection();
    g_gtend_xa_start_lba = start;
    g_gtend_xa_end_lba = end;
    g_gtend_xa_sector_mask = mask;
    ExitCriticalSection();
}
