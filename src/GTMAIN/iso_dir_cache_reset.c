#include "gtmain_internal.h"
#include "gt_crt.h"

void iso_dir_cache_reset(void)
{
    g_gtmain_iso_walk_state = 0;
    g_gtmain_iso_cached_dir_lba = -1;
    g_gtmain_iso_path_buf[0] = 0;
}

/* Starts loading the ISO 9660 directory: reads from the volume descriptor at sector 16 into the
   ISO sector buffer, walking each sector with the directory callback. */

asm("\t.extern\tg_gtmain_cd_sector_dest_ptr, 4\n");
extern unsigned char *g_gtmain_cd_sector_dest_ptr;
void cd_read_begin_lba(int);
int iso_dir_walk_sector_cb(void);
int cd_set_sector_cb_gtos(int);

void cd_dir_load_start(void)
{
    g_gtmain_iso_walk_state = 1;
    g_gtmain_cd_sector_dest_ptr = g_gtmain_iso_sector_buf;
    cd_set_sector_cb_gtos((int)iso_dir_walk_sector_cb);
    cd_read_begin_lba(0x10);
}

extern char *g_gtmain_iso_path_cursor;

int iso_dir_cache_lookup(char *path)
{
    if (strcmp(g_gtmain_iso_path_buf, path) == 0 || (*path == 0 && g_gtmain_iso_root_dir_buf != 0)) {
        return g_gtmain_iso_cached_dir_lba;
    }
    g_gtmain_iso_path_cursor = g_gtmain_iso_path_buf + 1;
    crt_strcpy(g_gtmain_iso_path_buf, path);
    return -1;
}
