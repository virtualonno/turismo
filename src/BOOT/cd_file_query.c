#include <sys/types.h>
#include <libcd.h>
#include "psx_hw.h"
#include "gt_crt.h"
#include "iso9660.h"
#include "boot_internal.h"

/* Looks up a disc file by path in the ISO 9660 directory and fills in its CdlFILE. */

extern void *g_boot_cd_root_dir_buf;
extern unsigned char g_boot_cd_sector_buf[];
int cd_is_idle();
int cd_toc_step_boot(void);
void iso_dir_reset(void);
void iso_dir_start(void);
int iso_dir_cache_lookup(char *dir_path);
void *iso_dir_find_entry(char *name, int is_dir, unsigned char *dir);
char *path_resolve(char *dst, const char *src);
#if defined(VERSION_US) || defined(VERSION_EU)
int printf();
#endif

int cd_find_file(char *name, CdlFILE *file)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned int caller;
#endif
    char path[128];
    char dir[128];
    char *slash;
    unsigned char *dir_buf;
    DirRec *rec;

#if defined(VERSION_US) || defined(VERSION_EU)
    PSX_GET_RETURN_ADDRESS(caller);
#endif
    errno = 5;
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

int cd_set_sector_handler(int handler)
{
    int prev_cb;
    int v2;

    prev_cb = g_boot_cd_sector_cb;
    if (handler == 0) {
        v2 = (int)cd_read_sector_default_boot;
    } else {
        v2 = handler;
    }
    g_boot_cd_sector_cb = v2;
    return prev_cb;
}

/* Starts reading size bytes from sector lba into dst. */

void cd_read_start(int dst, int lba, int size)
{
    cd_set_read_buf(dst, size);
    cd_read_lba(lba);
}

int cd_is_idle(void)
{
    return (unsigned char)(*(unsigned char *)&g_boot_cd_io_state == 0);
}

char g_boot_pad_dma_buf[0x80];
unsigned char g_boot_pad_poll_buf[0x80];
