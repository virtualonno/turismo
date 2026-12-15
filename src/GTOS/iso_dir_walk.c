#include "iso9660.h"
#include "gt_crt.h"
#include <sys/types.h>
#include <libcd.h>
#include "gtos_internal.h"
#include "iso_walk.h"
#include <strings.h>

extern int g_gtos_iso_cached_file_lba;
void *g_gtmain_cd_sector_dest_ptr = 0;
static signed char g_gtos_iso_walk_state = ISO_WALK_IDLE;

int iso_dir_walk_sector_cb(void)
{
    char name[128];
    void *buf;
    int ret;
    int state;
    unsigned char *ent;

    buf = g_gtmain_cd_sector_dest_ptr;
    g_gtos_iso_cached_file_lba = g_gtos_cd_read_cur_lba - 1;
    CdGetSector(buf, 512);
    ret = 0;
    state = g_gtos_iso_walk_state;
    switch (state) {
    case ISO_WALK_PVD:
        {
            const IsoVolumeDescriptor *p = (const IsoVolumeDescriptor *)g_iso_sector_buf;
            int type = p->type;
            if (type == 255 || strncmp(p->identifier, "CD001", 5) != 0) {
                iso_dir_reset_gtos();
                state = ISO_WALK_IDLE;
                ret = 1;
            } else {
                if (type == 1) {
                    /* kept: loop-note boundary stops GCC 2.7.2 CSE/sched from merging sector walk (+7 insns). */
                    do {
                        int lba = p->root.lba;
                        ent = g_gtos_iso_dir_meta_ptr;
                        g_gtos_cd_read_cur_lba = lba;
                    } while (0);
                    g_gtos_iso_path_cursor_ptr = g_gtos_cd_cached_dir_path;
                    state = ISO_WALK_DIR;
                    if (ent != 0) {
                        g_gtmain_cd_sector_dest_ptr = ent;
                    }
                }
            }
        }
        break;
    case ISO_WALK_DIR:
        {
            char *src = g_gtos_iso_path_cursor_ptr;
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
                g_gtos_iso_path_cursor_ptr = src;
                *dst = 0;
                ent = iso_find_dir_entry(name, 1, buf);
                if (ent != 0) {
                    /* kept: loop-note boundary keeps LBA store separate from sector_dest_ptr setup. */
                    do {
                        g_gtos_cd_read_cur_lba = ((DirRec *)ent)->lba;
                    } while (0);
                    g_gtmain_cd_sector_dest_ptr = g_iso_sector_buf;
                    break;
                }
            }
        }
        /* fallthrough */
    default:
        state = ISO_WALK_IDLE;
        ret = 1;
        break;
    }
    g_gtos_iso_walk_state = state;
    return ret;
}

void iso_dir_reset_gtos(void)
{
    g_gtos_iso_walk_state = ISO_WALK_IDLE;
    g_gtos_iso_cached_file_lba = -1;
    g_gtos_cd_cached_dir_path[0] = 0;
}

void cd_dir_load_start(void)
{
    g_gtos_iso_walk_state = ISO_WALK_PVD;
    g_gtmain_cd_sector_dest_ptr = g_iso_sector_buf;
    cd_set_sector_cb(iso_dir_walk_sector_cb);
    cd_read_start_lba(0x10);
}

int iso_dir_lookup_cache(char *dir_path)
{
    if (strcmp(g_gtos_cd_cached_dir_path, dir_path) == 0 || (*dir_path == 0 && g_gtos_iso_dir_meta_ptr != 0)) {
        return g_gtos_iso_cached_file_lba;
    }
    g_gtos_iso_path_cursor_ptr = g_gtos_cd_cached_dir_path + 1;
    crt_strcpy(g_gtos_cd_cached_dir_path, dir_path);
    return -1;
}
