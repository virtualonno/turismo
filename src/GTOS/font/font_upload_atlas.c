/* Font atlas: unpacks a 64x256 texture page into VRAM and points the font
   record at it, with its CLUT, draw mode and the unmodulated (0x80) sprite colour. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gt_crt.h"
#include "font/font_glyph.h"
#include "hw/psx_intrinsics.h"
#include "cd/cd_decls.h"

void font_upload_atlas(BitmapFontAtlas *font, unsigned int page, void *src)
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
    crt_memset(font, 0, 32);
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
