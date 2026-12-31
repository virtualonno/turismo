/* Font sheets: one 64x256 texture page of glyphs unpacked into VRAM, and the sprite template that draws from it. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gt_crt.h"
#include "font/font_glyph.h"
#include "hw/psx_intrinsics.h"
#include "cd/cd_decls.h"

void font_upload_sheet(BitmapFontAtlas *info, unsigned int page, unsigned char *src)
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
    crt_memset(info, 0, 32);
    {
        unsigned int col;
        info->clut = (tx >> 4) | (ty << 6);
        info->code = 0x64;
        info->tp_id = page;
        info->abr = 1;
        info->tp = 0;
        col = 0x80808000;
        /* unaligned 24-bit store writes r/g/b while preserving sprite command byte */
        PSX_SWL_MEM(col, info->b);
    }
    DrawSync(0);
}
