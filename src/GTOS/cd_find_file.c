#include <sys/types.h>
#include <libcd.h>
#include "gtos_internal.h"

/* Looks a file up in the disc's ISO 9660 directories, loading its directory
   first when it is not cached; returns 0 and fills *file, or -1. */
#include <stdio.h>
#include "psx_hw.h"
#include "gt_crt.h"

/* An ISO 9660 directory record; the extent and size are read in their
   little-endian copies. */
struct IsoDirRecord {
    unsigned char length;
    unsigned char ext_attr_length;
    int extent;
    int extent_be;
    int size;
    int size_be;
    unsigned char date[7];
    unsigned char flags;
    unsigned char unit_size;
    unsigned char gap_size;
    unsigned char volume_seq[4];
    unsigned char name_length;
    char name[16];
} __attribute__((packed));

char *path_resolve(char *dst, const char *src);

enum {
    GTOS_CD_FIND_ERR_OK = 0,
    GTOS_CD_FIND_ERR_NOENT = 2,
    GTOS_CD_FIND_ERR_IO = 5
};

int cd_find_file(const char *name, CdlFILE *file)
{
    char path[128];
    char dir[128];
    char *s;
    char *slash;
    int records;
    struct IsoDirRecord *rec;
    int size;
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned int caller;
    PSX_GET_RETURN_ADDRESS(caller);
#endif

    errno = GTOS_CD_FIND_ERR_IO;
    if (disc_check_step() != 0) {
        iso_dir_reset_gtos();
        return -1;
    }
    if (*(unsigned char *)&disc_check_result != 2) {
        return -1;
    }
    if (cd_is_idle() == 0 || path_resolve(path, name) == 0) {
        return -1;
    }
    s = (char *)crt_strcpy(dir, path);
    slash = (char *)crt_strrchr(s, '/');
    slash[1] = 0;
    slash[0] = 0;
    if (iso_dir_lookup_cache(dir + 1) == -1) {
        cd_dir_load_start();
        return -1;
    }
    if (dir[0] == 0) {
        records = g_gtos_iso_dir_meta_ptr;
    } else {
        records = (int)g_iso_sector_buf;
    }
    rec = (struct IsoDirRecord *)iso_find_dir_entry(crt_strrchr(path, '/') + 1, 0, records);
    if (rec == 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        printf("CDFileQuery: %s not found, call from %08X\n", path, caller);
#endif
        errno = GTOS_CD_FIND_ERR_NOENT;
        return -1;
    }
    CdIntToPos(rec->extent, &file->pos);
    PSX_LOAD_UNALIGNED32_OFF(size, rec, 13, 10);
    file->size = size;
    crt_strlcpy(file->name, rec->name, 0x10);
    errno = GTOS_CD_FIND_ERR_OK;
    return 0;
}

/* CD read: sets the destination and size, then starts reading at a sector. */
void cd_read_start_lba(int start_lba);

void cd_read_start(void *buf, int lba, int size)
{
    cd_read_set_target(buf, size);
    cd_read_start_lba(lba);
}

int cd_is_idle(void)
{
    return (unsigned char)(*(ISR_VOLATILE unsigned char *)&cd_pending_cmd == 0);
}

void cd_idle_sync_cb(unsigned char intr, int *result);
int cd_read_finish(void)
{
    CdSyncCallback((int)cd_idle_sync_cb);
    CdReadyCallback(0);
    *(char *)&cd_pending_cmd = 0;
    return 0;
}

void cd_issue_pause(void)
{
    CdReadyCallback(0);
    CdControlF(9, 0);
}

/* A CD read's interrupt other than completion: a disc error stops the read, finishing it when the shell is open. */

int cd_read_pause_stop(void);
void disc_check_reset(void);

int cd_read_on_error(int intr, int status)
{
    int result;

    if (intr == 5) {
        if ((status & 0x10) != 0) {
            g_gtos_cd_drive_ready_state = 4;
            disc_check_reset();
            result = cd_read_finish();
        } else {
            g_gtos_cd_drive_ready_state = 2;
            result = cd_read_pause_stop();
        }
    } else {
        result = 5;
    }
    return result;
}

int cd_read_seek_gtos(void)
{
    int lba;
    int v2;
    int cd_loc;

    lba = g_gtos_cd_read_cur_lba;
    *(char *)&g_gtos_cd_drive_ready_state = 0;
    v2 = CdIntToPos(lba, (int)&cd_loc);
    CdControlF(2, v2);
    *(char *)&cd_pending_cmd = 3;
    return 3;
}

int cd_read_pause_stop(void)
{
    cd_issue_pause();
    *(char *)&cd_pending_cmd = 1;
    return 1;
}

int cd_read_pause_reseek(void)
{
    cd_issue_pause();
    *(char *)&cd_pending_cmd = 2;
    return 2;
}
