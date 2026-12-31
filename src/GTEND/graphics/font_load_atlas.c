#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "../gtend_internal.h"

/* Unpacks a 64x256 font texture into VRAM texture page `page` and points the
   font's sprite at it: its CLUT, texture page and a neutral colour. */

#include "../font.h"
#include "gt_crt.h"
#include "../gtend_domain_decls.h"
#include "hw/psx_intrinsics.h"
#include "cd/cd_decls.h"


void font_load_atlas(FontState *font, unsigned int page, unsigned char *src)
{
    RECT rect;
    unsigned char buf[0x8000];
    unsigned int tx = (page & 0xf) << 6;
    unsigned int ty = (page >> 4) << 8;

    rect.w = 64;
    rect.x = tx;
    rect.y = ty;
    rect.h = 256;
    DrawSync(0);
    LoadImage(&rect, gtzip_decompress(buf, src, 0x8000));
    crt_memset(font, 0, sizeof(FontState));
    {
        unsigned int col;
        font->clut = (tx >> 4) | (ty << 6);
        font->code = 0x64;
        font->tp_id = page;
        font->abr = 1;
        font->tp = 0;
        col = 0x80808000;
        PSX_SWL_MEM(col, font->b);
    }
    DrawSync(0);
}

void ot_pool_draw(int pool_idx)
{
    u_long *ot_tail;

    ot_tail = ot_pool_tail(pool_idx);
    DrawOTag(ot_tail);
}
