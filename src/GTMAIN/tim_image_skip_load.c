#include "tim_block.h"
/* Uploads a TIM's image to VRAM at xy (x in the low half, y in the high) and returns the data after
   it. A TIM is an id word, a flag word whose bit 3 says a CLUT block follows, then its blocks, each
   led by its length in bytes; the CLUT is skipped. */
#include "gtmain_internal.h"

int tim_upload_block(struct TimBlock *block, int xy, int wh);

static unsigned char *load_tim_image_skip(unsigned char *tim, int xy)
{
    TimFile *file = (TimFile *)tim;
    TimBlock *block = &file->first;

    if (file->flags & TIM_HAS_CLUT)
        block = (TimBlock *)(tim + (8 + file->first.bnum));
    tim_upload_block(block, xy, -1);
    return (unsigned char *)block + block->bnum;
}

extern unsigned char k_gtmain_smoke_textures_lz[612];

#include "gtzip.h"

void *gtzip_unpack(void *dst, GtZip *zip);

void load_smoke_textures(void)
{
    unsigned char *tim;
    int buf[2048];

    gtzip_unpack(buf, (GtZip *)k_gtmain_smoke_textures_lz);
    tim = load_tim_image_skip((unsigned char *)buf, 0x1a0);
    tim = load_tim_image_skip(tim, 0x1a4);
    tim = load_tim_image_skip(tim, 0x1a8);
    load_tim_image_skip(tim, 0x1ac);
    tim_upload_block((int)&buf[2], 0x1ff0000, -1);
    clear_smoke_particles();
}
