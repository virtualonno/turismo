#include <sys/types.h>
#include <libcd.h>
#include <strings.h>
#include "gt_crt.h"
#include "iso_walk.h"
#include "gtmain_internal.h"

int g_gtmain_iso_cached_dir_lba = -1;
extern char g_gtmain_iso_path_buf[];
char *g_gtmain_iso_path_cursor = g_gtmain_iso_path_buf;
void *g_gtmain_iso_root_dir_buf = 0;
static void *g_gtmain_iso_active_sector_buf = 0;
signed char g_gtmain_iso_walk_state = 0;
asm("\t.globl\tg_gtmain_cd_sector_dest_ptr\n"
    "g_gtmain_cd_sector_dest_ptr = g_gtmain_iso_active_sector_buf\n");
extern unsigned char g_iso_sector_buf[];
extern int g_gtmain_cd_read_lba;
void iso_dir_cache_reset(void);
void *iso_find_dir_entry(char *, int, unsigned char *);

static int iso_dir_sector_cb_gtmain(void)
{
    char name[128];
    void *buf;
    int ret;
    int state;
    unsigned char *ent;

    buf = g_gtmain_iso_active_sector_buf;
    g_gtmain_iso_cached_dir_lba = g_gtmain_cd_read_lba - 1;
    CdGetSector(buf, 512);
    ret = 0;
    state = g_gtmain_iso_walk_state;
    switch (state) {
    case ISO_WALK_PVD:
        {
            unsigned char *p = g_iso_sector_buf;
            int type = p[0];
            if (type == 255 || strncmp((const char *)(p + 1), "CD001", 5) != 0) {
                iso_dir_cache_reset();
                state = ISO_WALK_IDLE;
                ret = 1;
            } else {
                if (type == 1) {
                    int lba = (*(struct { int w; } __attribute__((packed)) *)(p + 158)).w;
                    ent = g_gtmain_iso_root_dir_buf;
                    g_gtmain_cd_read_lba = lba;
                    __asm__ volatile("" : : : "memory");
                    g_gtmain_iso_path_cursor = g_gtmain_iso_path_buf;
                    state = ISO_WALK_DIR;
                    if (ent != 0) {
                        g_gtmain_iso_active_sector_buf = ent;
                    }
                }
            }
        }
        break;
    case ISO_WALK_DIR:
        {
            char *src = g_gtmain_iso_path_cursor;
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
                g_gtmain_iso_path_cursor = src;
                *dst = 0;
                {
                    ent = iso_find_dir_entry(name, 1, buf);
                    if (ent != 0) {
                        g_gtmain_cd_read_lba = (*(struct { int w; } __attribute__((packed)) *)(ent + 2)).w;
                        __asm__ volatile("" : : : "memory");
                        g_gtmain_iso_active_sector_buf = g_iso_sector_buf;
                        break;
                    }
                }
            }
        }
    default:
        state = ISO_WALK_IDLE;
        ret = 1;
        break;
    }
    g_gtmain_iso_walk_state = state;
    return ret;
}
asm("\t.globl\tiso_dir_walk_sector_cb\niso_dir_walk_sector_cb = iso_dir_sector_cb_gtmain\n");

void iso_dir_cache_reset(void)
{
    g_gtmain_iso_walk_state = ISO_WALK_IDLE;
    g_gtmain_iso_cached_dir_lba = -1;
    g_gtmain_iso_path_buf[0] = 0;
}

/* Starts loading the ISO 9660 directory: reads from the volume descriptor at sector 16 into the
   ISO sector buffer, walking each sector with the directory callback. */

asm("\t.extern\tg_gtmain_cd_sector_dest_ptr, 4\n");
extern unsigned char *g_gtmain_cd_sector_dest_ptr;
void cd_read_start_lba(int start_lba);
int iso_dir_walk_sector_cb(void);
int cd_set_sector_cb(int callback);

void cd_dir_load_start(void)
{
    g_gtmain_iso_walk_state = ISO_WALK_PVD;
    g_gtmain_cd_sector_dest_ptr = g_iso_sector_buf;
    cd_set_sector_cb((int)iso_dir_walk_sector_cb);
    cd_read_start_lba(0x10);
}


int iso_dir_cache_lookup(char *path)
{
    if (strcmp(g_gtmain_iso_path_buf, path) == 0 || (*path == 0 && g_gtmain_iso_root_dir_buf != 0)) {
        return g_gtmain_iso_cached_dir_lba;
    }
    g_gtmain_iso_path_cursor = g_gtmain_iso_path_buf + 1;
    crt_strcpy(g_gtmain_iso_path_buf, path);
    return -1;
}
