/* Uploads a TIM file's CLUT and pixel blocks to VRAM; -1 positions or sizes
   keep the block's own. */
#include <sys/types.h>
#include <libgte.h>
#include <inline_c.h>
#include "gtmain_internal.h"

struct TimBlock;
extern int tim_upload_block(struct TimBlock *block, int xy, int wh);
void tim_upload_image(int *tim, int clut_xy, int clut_wh, int pixel_xy, int pixel_wh, int pixels_first)
{
    if (!(tim[1] & 8)) {
        tim_upload_block((char *)tim + 8, pixel_xy, -1);
    } else {
        char *px = (char *)tim + 8;
        int len = tim[2];
        char *clut = px;
        px = px + len;
        if (pixels_first == 0) {
            tim_upload_block(clut, clut_xy, clut_wh);
            tim_upload_block(px, pixel_xy, pixel_wh);
        } else {
            tim_upload_block(px, pixel_xy, pixel_wh);
            tim_upload_block(clut, clut_xy, clut_wh);
        }
    }
}
