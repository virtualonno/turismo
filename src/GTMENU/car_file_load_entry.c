#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "car_file_config.h"
#include "gtmenu_internal.h"
/* Load one entry of the configured car file's archive. */

void *cd_load_archive_entry();

void *car_file_load_entry(int index, void *dst, int max_size)
{
    return cd_load_archive_entry(g_gtmenu_car_file_path, g_gtmenu_car_file_arc_hdr, *(int *)g_gtmenu_car_file_arc_lba, index, dst, max_size);
}

/* Upload a car texture's 64x256 image to VRAM at its texture page. */

void car_tex_upload_image(unsigned char *tex, int tpage)
{
    RECT rect;

    rect.x = (tpage & 0xf) << 6;
    rect.y = tpage >> 4 << 8;
    rect.w = 0x40;
    rect.h = 0x100;
    DrawSync(0);
    LoadImage(&rect, (u_long *)(tex + 0x60));
    DrawSync(0);
}

void car_tex_upload_clut(unsigned char *tex, int clut, int clut_index)
{
    RECT rect;

    rect.x = (clut & 0x3f) << 4;
    rect.y = clut >> 6;
    rect.w = 0x40;
    rect.h = 4;
    DrawSync(0);
    LoadImage(&rect, (u_long *)(tex + (clut_index * 0x200 + 0x8060)));
    DrawSync(0);
}
