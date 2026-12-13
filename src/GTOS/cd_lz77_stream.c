static unsigned char **g_cd_ring_ptrs;
static unsigned char *g_cd_ring_cur_dst;
static int g_cd_ring_write_idx;
static int g_cd_ring_queued_cnt;
static int g_cd_ring_rem_sectors;

#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include "gtos_internal.h"

int cd_lz_sector_cb(void)
{
    int idx;
    int cnt;
    int rem;
    int *ptrs;

    CdGetSector(g_cd_ring_cur_dst, 512);
    idx = g_cd_ring_write_idx;
    cnt = g_cd_ring_queued_cnt;
    rem = g_cd_ring_rem_sectors;
    ptrs = g_cd_ring_ptrs;
    idx++;
    if (idx >= 16) {
        idx = 0;
    }
    g_cd_ring_write_idx = idx;
    g_cd_ring_cur_dst = ptrs[idx];
    cnt++;
    rem--;
    g_cd_ring_queued_cnt = cnt;
    g_cd_ring_rem_sectors = rem;
    if (cnt >= 16 || rem == 0) {
        return 1;
    }
    return 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
int cd_is_idle();
void cd_read_start_lba(int start_lba);
int cd_set_sector_cb(int);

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
            cd_set_sector_cb((int)cd_lz_sector_cb);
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
