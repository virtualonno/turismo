#include "gtmain_internal.h"

int tim_upload_block();

int load_tim_pixels(char *base, int vram_xy)
{
    int *hdr = (int *)base;
    char *data = base + 8;

    if (hdr[1] & 8) {
        data = base + (hdr[2] + 8);
    }
    tim_upload_block(data, vram_xy, -1);
    return (int)(data + *(int *)data);
}

extern unsigned char k_gtmain_race_panel_tim_gtzip[988];

int lz_decompress_block();

void load_race_tims(void)
{
    int tim[2048];

    lz_decompress_block((int)tim, (int)k_gtmain_race_panel_tim_gtzip);
    load_tim_pixels(tim, 0xe70140);
    tim_upload_block(&tim[2], 0xff0140, -1);
    load_wheel_icon_tim();
}
