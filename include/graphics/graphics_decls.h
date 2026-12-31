#ifndef GT_GRAPHICS_DECLS_H
#define GT_GRAPHICS_DECLS_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "graphics/tim_block.h"

typedef union {
    struct {
        short left, top, right, bottom;
    } edges;
    int words[2];
} Box;
struct ImageEntry {
    unsigned short location;
    unsigned char reserved[6];
    unsigned char data[68];
};
typedef struct {
    unsigned short flag;
    unsigned short w;
    unsigned short h;
    unsigned short x2;
    unsigned short y2;
    unsigned short vram_params[5];
} VideoModeInfo;

extern unsigned int *draw_filled_rect(unsigned int *ot, const void *rect, unsigned int color);
extern void fade_to_black(void);
extern short g_gtos_movie_decode_vram_xy[4][2];
extern RECT g_gtos_movie_disp_rects[4];
extern char g_boot_cd_dir_path_buf[0x7c];
extern unsigned char g_boot_cd_sector_buf[0x800];
extern void add_draw_area_rect(unsigned int *ot, RECT *rect);
extern unsigned char g_boot_cd_com;
extern int g_boot_cd_param;
extern u_long *gtmain_ot_last_tag(int idx);
extern void gtmenu_submit_frame(void);
extern int upload_tim_block(TimBlock *block, int xy, int wh);
/* A row of the PS1 display mode preset table (first 5 columns read by set_mode). */

#endif
