#include <stdio.h>
#include <sys/types.h>
#include <libcd.h>
#include "cd_directory.h"
#include "psx_hw.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"
#include <libapi.h>
#include "cd_read_async.h"

static unsigned char **g_cd_ring_ptrs;
static unsigned char *g_cd_ring_cur_dst;
static int g_cd_ring_write_idx;
static int g_cd_ring_queued_cnt;
static int g_cd_ring_rem_sectors;

/* Look up a disc file by path in the ISO 9660 directory and fill in its CdlFILE. */

extern unsigned char g_gtmenu_cd_disc_ready_state;
char *path_resolve(char *dst, const char *src);

int cd_find_file(char *name, CdlFILE *file)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned int caller;
#endif
    char path[128];
    char dir[128];
    char *slash;
    unsigned char *dir_buf;
    struct CdDirectoryRecord *rec;

#if defined(VERSION_US) || defined(VERSION_EU)
    PSX_GET_RETURN_ADDRESS(caller);
#endif
    errno = 5;
    if (cd_check_disc_ready() != 0) {
        cd_dir_reset();
        return -1;
    }
    if (g_gtmenu_cd_disc_ready_state != 2) {
        return -1;
    }
    if (cd_is_idle_gtmenu() == 0 || path_resolve(path, name) == 0) {
        return -1;
    }
    slash = (char *)crt_strrchr(crt_strcpy(dir, path), '/');
    slash[1] = 0;
    slash[0] = 0;
    if (cd_dir_cache_lookup(dir + 1) == -1) {
        cd_dir_begin_read();
        return -1;
    }
    dir_buf = g_gtmenu_cd_dir_sector_buf;
    if (dir[0] == 0) {
        dir_buf = cd_dir_root_buf;
    }
    rec = cd_dir_find_entry((char *)crt_strrchr(path, '/') + 1, 0, dir_buf);
    if (rec == 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        printf("CDFileQuery: %s not found, call from %08X\n", path, caller);
#endif
        errno = 2;
        return -1;
    }
    CdIntToPos(rec->lba, &file->pos);
    {
        int size;

        PSX_LOAD_UNALIGNED32_OFF(size, rec, 13, 10);
        file->size = size;
    }
    crt_strlcpy(file->name, rec->name, 16);
    errno = 0;
    return 0;
}

/* CD: read sectors into a buffer and wait for the read; on failure errno is set to 5. */

int cd_read_sync(void *buf, int lba, unsigned int size)
{
    int result;

    cd_set_sector_cb(0);
    cd_begin_read_sectors(buf, lba, size);
    if (cd_read_wait() != 0) {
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
        if (cd_is_idle_gtmenu() != 0) {
            if (g_gtmenu_cd_status_code_west == 4) {
                return -1;
            }
            cd_set_sector_cb(cd_lz_sector_cb);
            cd_read_start_lba(g_gtmenu_cd_cur_sector_lba);
        }
    }
}
#else
int cd_lz_wait_sector(void)
{
    int buffered;
    int idle;

    buffered = g_cd_ring_queued_cnt;
    idle = 0;
    if (buffered == 0) {
        do {
            idle = cd_is_idle_gtmenu();
        } while (idle == 0 && g_cd_ring_queued_cnt == 0);
        if (g_cd_ring_queued_cnt == 0)
            return -1;
    }
    EnterCriticalSection();
    g_cd_ring_queued_cnt -= 0x1;
    ExitCriticalSection();
    if (idle != 0 && g_cd_ring_rem_sectors != 0) {
        cd_read_start_lba(g_gtmenu_cd_cur_sector_lba);
    }
    return 0;
}
#endif

#define CD_RING_STATIC_STORAGE
#include "cd_read_lz_stream.inc"
