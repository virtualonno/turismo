/* Look up a disc file by path in the ISO 9660 directory and fill in its CdlFILE. */
#include <sys/types.h>
#include <stdio.h>
#include <libcd.h>
#include "psx_hw.h"
#include "gt_crt.h"
#include "iso9660.h"
#include "gtend_internal.h"

void dir_lookup_reset(void);
void dir_lookup_start(void);
int dir_cached_lba(char *);
unsigned char *dir_find_record(char *name, int is_dir, unsigned char *buf);
int cd_probe_poll(void);
int cd_is_idle(void);
char *path_resolve();

int cd_file_query_gtend(char *name, CdlFILE *file)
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
    if (cd_probe_poll() != 0) {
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
