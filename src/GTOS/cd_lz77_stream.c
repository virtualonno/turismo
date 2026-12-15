#include "gt_config.h"
static unsigned char **g_cd_ring_ptrs;
static unsigned char *g_cd_ring_cur_dst;
static int g_cd_ring_write_idx;
static int g_cd_ring_queued_cnt;
static int g_cd_ring_rem_sectors;

#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include "gtos_internal.h"

#include "cd_lz_sector_cb.inc"

#if GT_LOCALE_WEST
int cd_is_idle(void);
void cd_read_start_lba(int start_lba);
CdSectorCb cd_set_sector_cb(CdSectorCb cb);

int cd_lz_wait_sector(void)
{
    EnterCriticalSection();
    if (g_cd_ring_queued_cnt != 0) {
        g_cd_ring_queued_cnt--;
    }
    ExitCriticalSection();
    for (;;) {
        if (g_cd_ring_queued_cnt != 0) {
            return 0;
        }
        if (cd_is_idle() != 0) {
            if (g_gtos_cd_drive_ready_state == 4) {
                return -1;
            }
            cd_set_sector_cb(cd_lz_sector_cb);
            cd_read_start_lba(g_gtos_cd_read_cur_lba);
        }
    }
}
#else

int cd_lz_wait_sector(void)
{
    int queued;
    int idle;

    queued = g_cd_ring_queued_cnt;
    idle = 0;
    if (queued == 0) {
        do {
            idle = cd_is_idle();
        } while (idle == 0 && g_cd_ring_queued_cnt == 0);
        if (g_cd_ring_queued_cnt == 0)
            return -1;
    }
    EnterCriticalSection();
    g_cd_ring_queued_cnt -= 0x1;
    ExitCriticalSection();
    if (idle != 0 && g_cd_ring_rem_sectors != 0) {
        cd_read_start_lba(g_gtos_cd_read_cur_lba);
    }
    return 0;
}
#endif

#define CD_RING_STATIC_STORAGE
#include "cd_read_lz_stream.inc"
