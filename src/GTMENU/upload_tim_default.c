/* Upload a TIM to the given CLUT and pixel positions in VRAM. */
#include "gtmenu_internal.h"

void upload_tim_default(int clut_xy, int pixel_xy, int *tim)
{
    upload_tim_image(tim, clut_xy, -1, pixel_xy, -1, 1);
}
