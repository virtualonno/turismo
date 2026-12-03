#include "iso9660.h"
#include "gt_crt.h"
#include <sys/types.h>
#include <libcd.h>
#include "boot_internal.h"

/* ISO 9660 volume descriptor types and PVD root directory record offset. */
#define ISO_VD_PRIMARY          1
#define ISO_VD_TERMINATOR       255
#define ISO_PVD_ROOT_REC_OFFSET 156

/* Directory walker callback states. */
enum IsoDirWalkState {
    ISO_DIR_IDLE = 0,
    ISO_DIR_READ_PVD = 1,
    ISO_DIR_WALK_PATH = 2
};

extern unsigned char g_boot_cd_sector_buf[0x800];
extern char g_boot_cd_dir_path_buf[0x7c];
static int g_boot_cd_dir_lba = -1;
static char *g_boot_cd_dir_path_cursor = g_boot_cd_dir_path_buf;
void *g_boot_cd_root_dir_buf = 0;
static void *g_boot_cd_dir_read_buf = 0;
static signed char g_boot_cd_dir_walk_state = 0;
int cd_set_sector_handler(int);
void iso_dir_reset(void);
void *iso_dir_find_entry(char *, int, unsigned char *);
void cd_read_lba(int);
int strncmp(const char *, const char *, int);

static int iso_dir_sector_cb(void)
{
    char name[128];
    void *buf;
    int ret;
    int state;
    unsigned char *ent;

    buf = g_boot_cd_dir_read_buf;
    g_boot_cd_dir_lba = g_boot_cd_lba - 1;
    CdGetSector(buf, 512);
    ret = 0;
    state = g_boot_cd_dir_walk_state;
    switch (state) {
    case ISO_DIR_READ_PVD:
        {
            unsigned char *p = g_boot_cd_sector_buf;
            int type = p[0];
            if (type == ISO_VD_TERMINATOR || strncmp((const char *)(p + 1), "CD001", 5) != 0) {
                iso_dir_reset();
                state = ISO_DIR_IDLE;
                ret = 1;
            } else {
                if (type == ISO_VD_PRIMARY) {
                    int lba = ((const DirRec *)(p + ISO_PVD_ROOT_REC_OFFSET))->lba;
                    ent = g_boot_cd_root_dir_buf;
                    g_boot_cd_lba = lba;
                    __asm__ volatile("" : : : "memory");
                    g_boot_cd_dir_path_cursor = g_boot_cd_dir_path_buf;
                    state = ISO_DIR_WALK_PATH;
                    if (ent != 0) {
                        g_boot_cd_dir_read_buf = ent;
                    }
                }
            }
        }
        break;
    case ISO_DIR_WALK_PATH:
        {
            char *src = g_boot_cd_dir_path_cursor;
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
                g_boot_cd_dir_path_cursor = src;
                *dst = 0;
                ent = iso_dir_find_entry(name, 1, buf);
                if (ent != 0) {
                    g_boot_cd_lba = ((const DirRec *)ent)->lba;
                    /* kept: orders independent global stores in GCC 2.7.2 */
                    __asm__ volatile("" : : : "memory");
                    g_boot_cd_dir_read_buf = g_boot_cd_sector_buf;
                    break;
                }
            }
        }
    default:
        state = ISO_DIR_IDLE;
        ret = 1;
        break;
    }
    g_boot_cd_dir_walk_state = state;
    return ret;
}

void iso_dir_reset(void)
{
    g_boot_cd_dir_walk_state = ISO_DIR_IDLE;
    g_boot_cd_dir_lba = -1;
    g_boot_cd_dir_path_buf[0] = 0;
}

void iso_dir_start(void)
{
    g_boot_cd_dir_walk_state = ISO_DIR_READ_PVD;
    g_boot_cd_dir_read_buf = g_boot_cd_sector_buf;
    cd_set_sector_handler((int)iso_dir_sector_cb);
    cd_read_lba(0x10);
}

extern int g_boot_cd_dir_lba;
extern char *g_boot_cd_dir_path_cursor;
extern char g_boot_cd_dir_path_buf[];

int iso_dir_cache_lookup(char *dir_path)
{
    if (strcmp(g_boot_cd_dir_path_buf, dir_path) == 0 || (*dir_path == 0 && g_boot_cd_root_dir_buf != 0)) {
        return g_boot_cd_dir_lba;
    }
    g_boot_cd_dir_path_cursor = g_boot_cd_dir_path_buf + 1;
    crt_strcpy(g_boot_cd_dir_path_buf, dir_path);
    return -1;
}
