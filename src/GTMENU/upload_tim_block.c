#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "tim_block.h"

int upload_tim_block(TimBlock *block, int xy, int wh)
{
    RECT rect;

    if (xy == -1) {
        xy = block->x;
        xy |= block->y << 16;
    }
    if (wh == -1) {
        wh = block->w;
        wh |= block->h << 16;
    }
    rect.x = xy;
    rect.y = (u_int)xy >> 16;
    rect.w = wh;
    rect.h = (u_int)wh >> 16;
    DrawSync(0);
    LoadImage(&rect, (u_long *)(block + 1));
    DrawSync(0);
    return xy;
}
