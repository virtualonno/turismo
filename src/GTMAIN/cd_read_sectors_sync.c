#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include "gt_crt.h"
#include "gtmain_internal.h"
/* Synchronous CD sector read: no per-sector callback, failure reported through errno. */


int cd_read_sectors_sync(void *buf, int lba, unsigned int size)
{
    int ret;

    cd_set_sector_cb(0);
    cd_read_start(buf, lba, size);
    if (cd_read_wait() != 0) {
        errno = 5;
        ret = -1;
    } else {
        errno = 0;
        ret = 0;
    }
    return ret;
}


int cd_lz_sector_cb(void)
{
    int idx;
    int cnt;
    int rem;
    int *ptrs;

    CdGetSector((void *)g_gtmain_cd_stream_cur_dst, 512);
    idx = g_gtmain_cd_stream_ring_idx;
    cnt = g_gtmain_cd_stream_buffered_cnt;
    rem = g_gtmain_cd_stream_rem_sectors;
    ptrs = g_gtmain_cd_stream_ring_ptrs;
    idx++;
    if (idx >= 16) {
        idx = 0;
    }
    g_gtmain_cd_stream_ring_idx = idx;
    g_gtmain_cd_stream_cur_dst = ptrs[idx];
    cnt++;
    rem--;
    g_gtmain_cd_stream_buffered_cnt = cnt;
    g_gtmain_cd_stream_rem_sectors = rem;
    if (cnt >= 16 || rem == 0) {
        return 1;
    }
    return 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtmain_cd_status_code_us;
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int cd_lz_next_sector(void)
{
    EnterCriticalSection();
    if (g_gtmain_cd_stream_buffered_cnt != 0) {
        g_gtmain_cd_stream_buffered_cnt--;
    }
    ExitCriticalSection();
    for (;;) {
        if (g_gtmain_cd_stream_buffered_cnt != 0) {
            return 0;
        }
        if (cd_read_is_idle() != 0) {
            if (g_gtmain_cd_status_code_us == 4) {
                return -1;
            }
            cd_set_sector_cb(cd_lz_sector_cb);
            cd_read_from_sector(g_gtmain_cd_read_lba);
        }
    }
}
#else
int cd_lz_next_sector(void)
{
    int buffered;
    int v2;

    buffered = g_gtmain_cd_stream_buffered_cnt;
    v2 = 0;
    if (buffered == 0) {
        do {
            v2 = cd_read_is_idle();
        } while (v2 == 0 && g_gtmain_cd_stream_buffered_cnt == 0);
        if (g_gtmain_cd_stream_buffered_cnt == 0) {
            return -1;
        }
    }
    EnterCriticalSection();
    g_gtmain_cd_stream_buffered_cnt -= 0x1;
    ExitCriticalSection();
    if (v2 != 0 && g_gtmain_cd_stream_rem_sectors != 0) {
        cd_read_from_sector(g_gtmain_cd_read_lba);
    }
    return 0;
}
#endif
