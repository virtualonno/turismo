#include "iso9660.h"
#include <strings.h>
#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include "gt_crt.h"
#include "gtend_internal.h"

static unsigned char **g_cd_ring_ptrs;
static unsigned char *g_cd_ring_cur_dst;
static int g_cd_ring_write_idx;
static int g_cd_ring_queued_cnt;
static int g_cd_ring_rem_sectors;

int dir_cached_lba(char *path)
{
    if (strcmp(g_gtend_iso_cached_path, path) == 0 || (*path == 0 && dir_root_buf != 0)) {
        return dir_lba;
    }
    dir_path_next = g_gtend_iso_cached_path + 1;
    crt_strcpy(g_gtend_iso_cached_path, path);
    return -1;
}

unsigned char *dir_find_record(char *name, int is_dir, unsigned char *buf)
{
    char upper[128];
    int len = 0;
    int c;
    int flen;
    unsigned char *p;
    unsigned char *end;
    while ((c = name[len]) != 0) {
        if ((unsigned int)(c - 'a') < 26) {
            c -= 32;
        }
        upper[len] = c;
        len++;
    }
    if (is_dir != 0) {
        upper[len] = 0;
        flen = len;
    } else {
        upper[len] = ';';
        upper[len + 1] = '1';
        upper[len + 2] = 0;
        flen = len + 2;
    }
    if (buf == 0) {
        buf = g_gtend_iso_dir_sector_buf;
    }
    p = buf;
    end = p + 2048;
    while (1) {
        int rec_len = ((DirRec *)p)->len;
        unsigned char *next = p + rec_len;
        if (next >= end) {
            break;
        }
        if (rec_len == 0) {
            return 0;
        }
        if (((DirRec *)p)->name_len == flen && strncmp(upper, ((DirRec *)p)->name, flen) == 0) {
            return p;
        }
        p = next;
    }
    return 0;
}

/* Nonzero when no CD command is in progress. */

int cd_is_idle(void)
{
    return g_gtend_cd_cmd_state == 0;
}

/* Blocking CD read: start an asynchronous read and wait for it to finish. */


int cd_read_sync(int dst, int lba, int size)
{
    int ret;

    cd_set_sector_cb(0);
    cd_read_async(dst, lba, size);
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
            if (g_gtend_cd_error_code == 4) {
                return -1;
            }
            cd_set_sector_cb(cd_lz_sector_cb);
            cd_read_start_lba(g_gtend_cd_read_lba);
        }
    }
}
#else
int cd_lz_wait_sector(void)
{
    int ready_count;
    int poll_status;
    int result;

    ready_count = g_cd_ring_queued_cnt;
    poll_status = 0;
    if (ready_count == 0) {
        do {
            poll_status = cd_is_idle();
        } while (poll_status == 0 && g_cd_ring_queued_cnt == 0);
        ready_count = g_cd_ring_queued_cnt;
    }
    if (ready_count != 0) {
        EnterCriticalSection();
        g_cd_ring_queued_cnt -= 1;
        ExitCriticalSection();
        if (poll_status != 0 && g_cd_ring_rem_sectors != 0) {
            cd_read_start_lba(g_gtend_cd_read_lba);
        }
        result = 0;
    } else {
        result = -1;
    }
    return result;
}
#endif

#define CD_RING_STATIC_STORAGE
#include "cd_read_lz_stream.inc"
