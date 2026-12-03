#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include "cd_read_async.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"
/* CD: read sectors into a buffer and wait for the read; on failure errno is set to 5. */


int cd_read_sectors_sync(int buf, int sector, int size)
{
    int result;

    cd_read_set_sector_cb(0);
    cd_begin_read_sectors(buf, sector, size);
    if (cd_wait_read_done() != 0) {
        errno = 5;
        result = -1;
    } else {
        errno = 0;
        result = 0;
    }
    return result;
}

extern unsigned char g_gtmenu_cd_status_code_west;

int cd_lz_sector_cb(void)
{
    int idx;
    int cnt;
    int rem;
    int *ptrs;

    CdGetSector(g_gtmenu_cd_ring_cur_dst, 512);
    idx = g_gtmenu_cd_ring_slot_idx;
    cnt = g_gtmenu_cd_ring_buffered_count;
    rem = g_gtmenu_cd_ring_sectors_left;
    ptrs = g_gtmenu_cd_ring_sector_ptrs;
    idx++;
    if (idx >= 16) {
        idx = 0;
    }
    g_gtmenu_cd_ring_slot_idx = idx;
    g_gtmenu_cd_ring_cur_dst = ptrs[idx];
    cnt++;
    rem--;
    g_gtmenu_cd_ring_buffered_count = cnt;
    g_gtmenu_cd_ring_sectors_left = rem;
    if (cnt >= 16 || rem == 0) {
        return 1;
    }
    return 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
int cd_lz_wait_sector(void)
{
    EnterCriticalSection();
    if (g_gtmenu_cd_ring_buffered_count != 0) {
        g_gtmenu_cd_ring_buffered_count--;
    }
    ExitCriticalSection();
    for (;;) {
        if (g_gtmenu_cd_ring_buffered_count != 0) {
            return 0;
        }
        if (cd_is_idle_gtmenu() != 0) {
            if (g_gtmenu_cd_status_code_west == 4) {
                return -1;
            }
            cd_read_set_sector_cb(cd_lz_sector_cb);
            cd_read_start_sector(g_gtmenu_cd_cur_sector_lba);
        }
    }
}
#else
int cd_lz_wait_sector(void)
{
    int buffered;
    int idle;
    int result;

    buffered = g_gtmenu_cd_ring_buffered_count;
    idle = 0;
    if (buffered != 0) {
        goto consume_sector;
    }
    do {
        idle = cd_is_idle_gtmenu();
    } while (idle == 0 && g_gtmenu_cd_ring_buffered_count == 0);
    if (g_gtmenu_cd_ring_buffered_count != 0) {
consume_sector:
        EnterCriticalSection();
        g_gtmenu_cd_ring_buffered_count -= 0x1;
        ExitCriticalSection();
        if (idle != 0 && g_gtmenu_cd_ring_sectors_left != 0) {
            cd_read_start_sector(g_gtmenu_cd_cur_sector_lba);
            result = 0;
        } else {
            result = 0;
        }
    } else {
        result = -1;
    }
    return result;
}
#endif
