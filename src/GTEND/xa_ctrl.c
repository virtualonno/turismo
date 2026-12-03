#include "sound_entry.h"
#include "spu_voice.h"
#include "gtend_internal.h"
#include <sys/types.h>
#include <libapi.h>

/* Play a sound-effect entry on a free voice at the given volume and pan. */


#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_sfx_master_volume;
#endif

/* A negative prio takes the entry's own priority. */
void sound_entry_play(SoundEntry *entry, int vol, int pan, int prio)
{
    struct VoiceParam param;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_sfx_master_volume == 0) {
        return;
    }
    vol *= g_sfx_master_volume;
    vol /= 0x4000;
#endif
    voice_pan_volume(&param.vol, (vol * entry->volume) / 0x4000, pan);
    param.pitch = (short)voice_note_to_pitch(entry->note << 8, entry->base_note);
    param.adsr1 = entry->adsr1;
    param.adsr = entry->adsr;
    param.ssa = entry->ssa;
    if (prio < 0) {
        param.prio = entry->prio;
    } else {
        param.prio = prio;
    }
    param.rev = entry->rev;
    voice_play(0, &param);
}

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

int cd_set_ready_hook(int hook)
{
    int prev_hook;

    prev_hook = cd_ready_hook;
    cd_ready_hook = hook;
    return prev_hook;
}

enum {
    GTEND_XA_STOP_REQ_STOP = 2
};

void xa_request_stop(void)
{
    g_gtend_cd_pending_req = GTEND_XA_STOP_REQ_STOP;
    cd_check_xa_status(1);
}
