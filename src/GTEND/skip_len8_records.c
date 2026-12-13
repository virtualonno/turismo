#include "gtend_internal.h"
#include <sys/types.h>
#include <stdio.h>
#include <libcd.h>
#include "psx_hw.h"
#include "gt_crt.h"
#include "iso9660.h"
#include "heap.h"

/* Steps past count records, each a length byte and that many bytes. */

char *skip_len8_records(char *p, int count)
{
    while (count != 0) {
        count--;
        p += *(unsigned char *)p + 1;
    }
    return p;
}

char *skip_len8_u16_records(char *p, int count)
{
    if (count != 0) {
        do {
            unsigned char len = *p;
            count--;
            p += (len << 1) + 1;
        } while (count != 0);
    }
    return p;
}

/* Look up a disc file by path in the ISO 9660 directory and fill in its CdlFILE. */

void dir_lookup_reset(void);
void dir_lookup_start(void);
int dir_cached_lba(char *path);
unsigned char *dir_find_record(char *name, int is_dir, unsigned char *buf);
int cd_poll_disc_ready(void);
int cd_is_idle(void);
char *path_resolve(char *dst, const char *src);

int cd_find_file(char *name, CdlFILE *file)
{
    char *slash;
    char path[128];
    unsigned char *dir_buf;
    DirRec *rec;
    char dir[128];
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned int caller;
    PSX_GET_RETURN_ADDRESS(caller);
#endif

    errno = 5;
    if (cd_poll_disc_ready() != 0) {
        dir_lookup_reset();
        return -1;
    }
    if (g_gtend_cd_disc_type != 2) {
        return -1;
    }
    if (cd_is_idle() != 0) {
        if (path_resolve(path, name) != 0) {
            slash = (char *)crt_strrchr(crt_strcpy(dir, path), '/');
            slash[1] = 0;
            slash[0] = 0;
            if (dir_cached_lba(dir + 1) == -1) {
                dir_lookup_start();
                return -1;
            }
            dir_buf = g_gtend_iso_dir_sector_buf;
            if (dir[0] == 0) {
                dir_buf = dir_root_buf;
            }
            rec = (DirRec *)dir_find_record((char *)crt_strrchr(path, '/') + 1, 0, dir_buf);
            if (rec != 0) {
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
#if defined(VERSION_US) || defined(VERSION_EU)
            printf("CDFileQuery: %s not found, call from %08X\n", path, caller);
#endif
            errno = 2;
        }
    }
    return -1;
}

/* The number of music tracks the loaded system.dat lists. */

typedef struct {
    char id[12];
    short course_count;
    short car_count;
    short extra_u16_count;
    short music_count;
} SystemDatPrefix;


int system_dat_music_count_gtend(void)
{
    return ((SystemDatPrefix *)g_system_dat_buf)->music_count;
}

int get_music_file_path_gtend(void)
{
    return crt_getenv("music.file");
}

/* Load a disc file into memory, allocating the buffer when none is given. */


int cd_file_load(char *name, int buf, unsigned int src_len, unsigned int out_len)
{
    CdlFILE file;
    int ok_mask;
    int allocated;
    int lba;

    if (cd_find_file(name, &file) == -1) {
        return 0;
    }
    if (src_len == 0) {
        src_len = out_len;
        if (out_len == 0) {
            src_len = file.size;
        }
    }
    allocated = 0;
    if (buf == 0) {
        buf = heap_alloc(src_len);
        if (buf == 0) {
            errno = 12;
            return 0;
        }
        allocated = 1;
    }
    if (file.size < src_len) {
        src_len = file.size;
    }
    lba = CdPosToInt(&file.pos);
    if (out_len == 0) {
        if (cd_read_sync((void *)buf, lba, src_len) != -1) {
            allocated = 0;
        }
    } else {
        if (cd_read_lz_stream(buf, lba << 11, src_len, out_len) != -1) {
            allocated = 0;
        }
    }
    if (allocated != 0) {
        heap_free(buf);
        buf = 0;
    }
    ok_mask = -(errno == 0);
    return ok_mask & buf;
}

void cd_retry_hook_noop(void)
{
}

int get_sound_archive_path(void)
{
    return crt_getenv("sound");
}
