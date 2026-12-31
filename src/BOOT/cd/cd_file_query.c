#include "gt_config.h"
#include "gt_errno.h"
#include <sys/types.h>
#include <libcd.h>
#include "hw/psx_intrinsics.h"
#include "gt_crt.h"
#include "cd/iso9660.h"
#include "../boot_internal.h"
#include "cd/cd_decls.h"
#include "graphics/graphics_decls.h"
#include <stdio.h>

/* Looks up a disc file by path in the ISO 9660 directory and fills in its CdlFILE. */

int cd_find_file(char *name, CdlFILE *file)
{
    unsigned int caller;
    char path[128];
    char dir[128];
    char *slash;
    unsigned char *dir_buf;
    DirRec *rec;

    CD_QUERY_CAPTURE_CALLER(caller);
    errno = EIO;
    if (cd_toc_step_boot() != 0) {
        iso_dir_reset();
        return -1;
    }
    if (g_boot_cd_disc_type != 2) {
        return -1;
    }
    if (cd_is_idle() == 0 || path_resolve(path, name) == 0) {
        return -1;
    }
    slash = crt_strrchr(crt_strcpy(dir, path), '/');
    slash[1] = 0;
    slash[0] = 0;
    if (iso_dir_cache_lookup(dir + 1) == -1) {
        iso_dir_start();
        return -1;
    }
    dir_buf = g_boot_cd_sector_buf;
    if (dir[0] == 0) {
        dir_buf = g_boot_cd_root_dir_buf;
    }
    rec = iso_dir_find_entry(crt_strrchr(path, '/') + 1, 0, dir_buf);
    if (rec == 0) {
        CD_QUERY_LOG_NOT_FOUND(path, caller);
        errno = ENOENT;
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

int cd_set_sector_handler(int handler)
{
    int prev_cb;
    int next_cb;

    prev_cb = g_boot_cd_sector_cb;
    if (handler == 0) {
        next_cb = (int)cd_read_sector_default_boot;
    } else {
        next_cb = handler;
    }
    g_boot_cd_sector_cb = next_cb;
    return prev_cb;
}

/* Starts reading size bytes from sector lba into dst. */

void cd_read_start(unsigned char *buf, int lba, int size)
{
    cd_set_read_buf((int)buf, size);
    cd_read_lba(lba);
}

int cd_is_idle(void)
{
    return (unsigned char)(*(unsigned char *)&g_boot_cd_io_state == 0);
}

char g_boot_pad_dma_buf[0x80];
unsigned char g_boot_pad_poll_buf[0x80];
