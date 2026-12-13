#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "car_model_load.h"

void load_texture_page(u_char *data, int tpage)
{
    RECT rect;

    rect.x = (tpage & 0xf) << 6;
    rect.y = tpage >> 4 << 8;
    rect.w = 64;
    rect.h = 256;
    DrawSync(0);
    LoadImage(&rect, (u_long *)((CarTexture *)data)->image);
    DrawSync(0);
}

void load_car_clut(u_char *data, int clut, int index)
{
    RECT rect;

    rect.x = (clut & 0x3f) << 4;
    rect.y = clut >> 6;
    rect.w = 64;
    rect.h = 4;
    DrawSync(0);
    LoadImage(&rect, (u_long *)((CarTexture *)data)->clut[index]);
    DrawSync(0);
}
