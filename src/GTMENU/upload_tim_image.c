/* Uploads a TIM image to VRAM: its pixels alone, or its CLUT and pixels in either order. */
#include "tim_block.h"
#include "gtmenu_internal.h"

int upload_tim_block(TimBlock *block, int xy, int wh);

void upload_tim_image(int *tim, int clut_xy, int clut_wh, int pixel_xy, int pixel_wh, int pixels_first)
{
    char *pixels;
    char *clut;

    if (!(tim[1] & 8)) { /* TIM flag bit 3: a CLUT block follows the header */
        pixels = (char *)tim + 8;
        upload_tim_block((TimBlock *)pixels, pixel_xy, -1);
    } else {
        clut = (char *)tim + 8;
        pixels = clut + tim[2];
        if (pixels_first == 0) {
            upload_tim_block((TimBlock *)clut, clut_xy, clut_wh);
            upload_tim_block((TimBlock *)pixels, pixel_xy, pixel_wh);
        } else {
            upload_tim_block((TimBlock *)pixels, pixel_xy, pixel_wh);
            upload_tim_block((TimBlock *)clut, clut_xy, clut_wh);
        }
    }
}
