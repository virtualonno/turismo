#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "car_model_load.h"
#include "gtmain_internal.h"
/* Uploads a car texture file's 64x256 image (at +0x60) to VRAM texture page tpage. */
void car_upload_texture(unsigned char *tex, int tpage)
{
    RECT rect;

    rect.x = (tpage & 0xf) << 6;
    rect.y = tpage >> 4 << 8;
    rect.w = 0x40;
    rect.h = 0x100;
    DrawSync(0);
    LoadImage(&rect, (u_long *)((CarTexture *)tex)->image);
    DrawSync(0);
}

void car_upload_clut(unsigned char *tex, int clut, int clut_index)
{
    RECT rect;

    rect.x = (clut & 0x3f) << 4;
    rect.y = clut >> 6;
    rect.w = 0x40;
    rect.h = 4;
    DrawSync(0);
    LoadImage(&rect, (u_long *)((CarTexture *)tex)->clut[clut_index]);
    DrawSync(0);
}
