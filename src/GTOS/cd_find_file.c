/* Looks a file up in the disc's ISO 9660 directories, loading its directory
   first when it is not cached; returns 0 and fills *file, or -1. */
#include <sys/types.h>
#include <libcd.h>
#include <stdio.h>
#include "psx_hw.h"
#include "gt_crt.h"

/* An ISO 9660 directory record; the extent and size are read in their
   little-endian copies. */
#include "gtos_internal.h"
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

    g_crt_cwd_buf = GTOS_CD_FIND_ERR_IO;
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
        records = (int)g_gtos_iso_sector_buf;
    }
    rec = (struct IsoDirRecord *)iso_find_dir_entry(crt_strrchr(path, '/') + 1, 0, records);
    if (rec == 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        printf("CDFileQuery: %s not found, call from %08X\n", path, caller);
#endif
        g_crt_cwd_buf = GTOS_CD_FIND_ERR_NOENT;
        return -1;
    }
    CdIntToPos(rec->extent, &file->pos);
    PSX_LOAD_UNALIGNED32_OFF(size, rec, 13, 10);
    file->size = size;
    crt_strlcpy(file->name, rec->name, 0x10);
    g_crt_cwd_buf = GTOS_CD_FIND_ERR_OK;
    return 0;
}
