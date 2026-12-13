#include "iso9660.h"
#include <sys/types.h>
#include <libcd.h>
#include <libetc.h>
#include <string.h>
#include <strings.h>
#include "cd_directory.h"
#include "cd_read_async.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"

/* Scan ISO 9660 volume descriptors and follow the directory path by sector. */

enum {
    ISO_FIRST_VOLUME_SECTOR = 16,
    ISO_VOLUME_PRIMARY = 1,
    ISO_VOLUME_TERMINATOR = 255
};

struct CdVolumeDescriptor {
    unsigned char type;
    char id[5];
    unsigned char before_root_padding[150];
    struct CdDirectoryRecord root;
} __attribute__((packed));

int cd_dir_lba = -1;
char *cd_dir_path_next = g_gtmenu_cd_dir_cached_path;
void *cd_dir_root_buf = 0;
#if defined(VERSION_US) || defined(VERSION_EU)

#endif
static void *cd_dir_read_buf = 0;
signed char cd_dir_lookup_state = CD_DIR_IDLE;

static int cd_dir_sector_cb(void)
{
    char name[128];
    void *buf;
    int ret;
    int state;
    struct CdDirectoryRecord *ent;

    buf = cd_dir_read_buf;
    cd_dir_lba = g_gtmenu_cd_cur_sector_lba - 1;
    CdGetSector(buf, 512);
    ret = 0;
    state = cd_dir_lookup_state;
    switch (state) {
    case CD_DIR_SCAN_VOLUME:
        {
            struct CdVolumeDescriptor *p = (struct CdVolumeDescriptor *)g_gtmenu_cd_dir_sector_buf;
            int type = p->type;
            if (type == ISO_VOLUME_TERMINATOR || strncmp(p->id, "CD001", 5) != 0) {
                cd_dir_reset();
                state = CD_DIR_IDLE;
                ret = 1;
            } else {
                if (type == ISO_VOLUME_PRIMARY) {
                    do {
                        int lba = p->root.lba;
                        ent = cd_dir_root_buf;
                        g_gtmenu_cd_cur_sector_lba = lba;
                    } while (0);
                    cd_dir_path_next = g_gtmenu_cd_dir_cached_path;
                    state = CD_DIR_WALK_PATH;
                    if (ent != 0) {
                        cd_dir_read_buf = ent;
                    }
                }
            }
        }
        break;
    case CD_DIR_WALK_PATH:
        {
            char *src = cd_dir_path_next;
            if (*src != 0) {
                char *dst = name;
                char c;
                while ((c = *src) != 0) {
                    src++;
                    if (c == '/') {
                        break;
                    }
                    *dst++ = c;
                }
                cd_dir_path_next = src;
                *dst = 0;
                ent = cd_dir_find_entry(name, 1, buf);
                if (ent != 0) {
                    do {
                        g_gtmenu_cd_cur_sector_lba = ent->lba;
                    } while (0);
                    cd_dir_read_buf = g_gtmenu_cd_dir_sector_buf;
                    break;
                }
            }
        }
    default:
        state = CD_DIR_IDLE;
        ret = 1;
        break;
    }
    cd_dir_lookup_state = state;
    return ret;
}

void cd_dir_reset(void)
{
    cd_dir_lookup_state = CD_DIR_IDLE;
    cd_dir_lba = -1;
    g_gtmenu_cd_dir_cached_path[0] = 0;
}

void cd_dir_begin_read(void)
{
    cd_dir_lookup_state = CD_DIR_SCAN_VOLUME;
    cd_dir_read_buf = g_gtmenu_cd_dir_sector_buf;
    cd_set_sector_cb(cd_dir_sector_cb);
    cd_read_start_lba(ISO_FIRST_VOLUME_SECTOR);
}

/* Reuse the cached directory sector or remember a new path. */

int cd_dir_cache_lookup(char *path)
{
    if (strcmp(g_gtmenu_cd_dir_cached_path, path) == 0 || (*path == 0 && cd_dir_root_buf != 0)) {
        return cd_dir_lba;
    }
    cd_dir_path_next = g_gtmenu_cd_dir_cached_path + 1;
    crt_strcpy(g_gtmenu_cd_dir_cached_path, path);
    return -1;
}

void *cd_dir_find_entry(char *name, int is_dir, unsigned char *dir)
{
    char buf[128];
    int i;
    int len;
    int c;
    unsigned char *end;
    unsigned char *cur;
    int rec_len;
    unsigned char *next;

    c = name[0];
    i = 0;
    while (c != 0) {
        if ((unsigned int)(c - 'a') < 26) {
            c -= 32;
        }
        buf[i] = c;
        i++;
        c = name[i];
    }
    if (is_dir != 0) {
        buf[i] = 0;
        len = i;
    } else {
        len = i + 2;
        buf[i] = ';';
        buf[i + 1] = '1';
        buf[i + 2] = 0;
    }
    if (dir == 0) {
        dir = g_gtmenu_cd_dir_sector_buf;
    }
    cur = dir;
    end = cur + 2048;
    while (1) {
        rec_len = ((DirRec *)cur)->len;
        next = cur + rec_len;
        if (next >= end) {
            break;
        }
        if (rec_len == 0) {
            return 0;
        }
        if (((DirRec *)cur)->name_len == len && strncmp(buf, ((DirRec *)cur)->name, len) == 0) {
            return cur;
        }
        cur = next;
    }
    return 0;
}

extern unsigned char g_gtmenu_cd_mode_param[];

void model_lod_square_dists(unsigned char mode_bits)
{
    unsigned char old = g_gtmenu_cd_mode_param[0];

    g_gtmenu_cd_mode_param[0] = mode_bits;
    if ((old ^ mode_bits) & 0x80) {
        CdControl(0xe, g_gtmenu_cd_mode_param, 0);
        VSync(0);
        VSync(3);
    }
}
