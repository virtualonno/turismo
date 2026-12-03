#include <sys/types.h>
#include <libcd.h>

int g_gtmain_iso_cached_dir_lba = -1;
extern char g_gtmain_iso_path_buf[];
char *g_gtmain_iso_path_cursor = g_gtmain_iso_path_buf;
void *g_gtmain_iso_root_dir_buf = 0;
static void *g_gtmain_iso_active_sector_buf = 0;
signed char g_gtmain_iso_walk_state = 0;
asm("\t.globl\tg_gtmain_cd_sector_dest_ptr\ng_gtmain_cd_sector_dest_ptr = g_gtmain_iso_active_sector_buf\n"
    "\t.globl\tg_gtos_iso_walk_state\ng_gtos_iso_walk_state = g_gtmain_iso_walk_state\n");
extern unsigned char g_gtmain_iso_sector_buf[];
extern int g_gtmain_cd_read_lba;
void iso_dir_cache_reset(void);
void *iso_find_dir_entry(char *, int, unsigned char *);
int strncmp(const char *, const char *, int);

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
    case 1:
        {
            unsigned char *p = g_gtmain_iso_sector_buf;
            int type = p[0];
            if (type == 255 || strncmp((const char *)(p + 1), "CD001", 5) != 0) {
                iso_dir_cache_reset();
                state = 0;
                ret = 1;
            } else {
                if (type == 1) {
                    int lba = (*(struct { int w; } __attribute__((packed)) *)(p + 158)).w;
                    ent = g_gtmain_iso_root_dir_buf;
                    g_gtmain_cd_read_lba = lba;
                    __asm__ volatile("" : : : "memory");
                    g_gtmain_iso_path_cursor = g_gtmain_iso_path_buf;
                    state = 2;
                    if (ent != 0) {
                        g_gtmain_iso_active_sector_buf = ent;
                    }
                }
            }
        }
        break;
    case 2:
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
                        g_gtmain_iso_active_sector_buf = g_gtmain_iso_sector_buf;
                        break;
                    }
                }
            }
        }
    default:
        state = 0;
        ret = 1;
        break;
    }
    g_gtmain_iso_walk_state = state;
    return ret;
}
asm("\t.globl\tiso_dir_walk_sector_cb\niso_dir_walk_sector_cb = iso_dir_sector_cb_gtmain\n");
