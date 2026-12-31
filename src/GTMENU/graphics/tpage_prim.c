#include "gt_config.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gt_crt.h"
#include "graphics/gt_render.h"
#include "../menu_font.h"
#include "../gtmenu_internal.h"
#include "hw/psx_intrinsics.h"
#include "../gtmenu_domain_decls.h"
#include "cd/cd_decls.h"

/* Width of a string in a menu font: each glyph's advance less its kerning against the next character. */

int measure_kerned_string(MenuFont *font, char *str)
{
    int total;
    int c;
    MenuFontGlyph *glyphs;
    unsigned int **kerning;

    c = *str;
    glyphs = font->glyphs;
    kerning = font->kerns;
    total = 0;
    while (c != 0) {
#if GT_LOCALE_WEST
        unsigned int next = *(unsigned char *)++str;
        int word = next >> 3;
        int shift = (next & 7) << 2;
        int kern = (kerning[c][word] >> shift) & 0xf;
        total += glyphs[c].advance - kern + 1;
        c = next;
#else
        unsigned int *row = kerning[c];
        /* explicit shift-add preserves glyph pointer arithmetic under o1_sched_no_rerun */
        MenuFontGlyph *glyph = (MenuFontGlyph *)((c << 3) + (int)glyphs);
        int next = *++str;
        int word = next >> 3;
        int shift = (next & 7) << 2;
        c = next;
        total += glyph->advance - ((row[word] >> shift) & 0xf);
#endif
    }
    return total;
}

/* Load a menu font's packed 64x256 texture page into VRAM and point the font's CLUT, tpage and colour at it. */

void load_packed_tpage_tex(MenuFontPage *font, unsigned int page, unsigned char *src)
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
        font->base_clut = (tx >> 4) | (ty << 6);
        font->code = 0x64;
        font->tp_id = page;
        font->abr = 1;
        font->tp = 0;
        col = 0x80808000;
        /* unaligned 24-bit store writes r/g/b while preserving sprite command byte */
        PSX_SWL_MEM(col, font->b);
    }
    DrawSync(0);
}

unsigned int *emit_tpage_prim(unsigned int *ot, unsigned short tpage)
{
    unsigned int *p = g_gpu_pkt_ptr;
    unsigned int link;
    unsigned int ot_next;

    p[0] = 0x01000000;
    link = (unsigned int)p << 8;
    p[1] = 0xe1000000 | tpage;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, p, 2);
    g_gpu_pkt_ptr = p + 2;
    return p;
}
