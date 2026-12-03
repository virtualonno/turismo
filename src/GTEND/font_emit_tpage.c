#include "psx_hw.h"
#include "gtend_internal.h"
#include "font_glyph.h"
/* Links a texture page command for the font's page (halfword 5 of its state) after
   ot, keeping GPUSTAT's dither and draw-to-display bits; returns the packet. */


void *font_emit_tpage(unsigned short *font, void *ot)
{
    unsigned int gpu_stat = *(volatile unsigned int *)GPU_STATUS_ADDR;
    unsigned int cmd = (font[5] | (gpu_stat & 0x600)) | 0xe1000000;
    unsigned int *p = g_gtend_prim_buf_cur;
    p[0] = 0x01000000;
    p[1] = cmd;
    __asm__ volatile(
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(cmd) : "r"(ot), "r"((unsigned int)p << 8), "r"(p) : "memory");
    g_gtend_prim_buf_cur = p + 2;
    return p;
}

void font_render_string(BitmapFontState *fs, void *ot, int x, int y, char *s)
{
    void *cur_ot;
    GlyphPacket *p;
    GlyphPair *glyphs;
    unsigned int **kerns;
    unsigned int color;
    unsigned short clut;
    int c;

    cur_ot = font_emit_tpage(fs, ot);
    p = (GlyphPacket *)g_gtend_prim_buf_cur;
    glyphs = fs->glyphs;
    kerns = fs->kerns;
    color = fs->color;
    clut = fs->clut;
    c = *s;
    while (c != 0) {
        unsigned int w0;
        unsigned int w1;
        unsigned int gh;
        int next;
        unsigned int *row;
        int idx;
        int shift;
        int kern;
        int x1;
#if defined(VERSION_US) || defined(VERSION_EU)
        c &= 0xff;
#endif
        w0 = glyphs[c].w0;
        w1 = glyphs[c].w1;
        gh = w0 >> 24;
        if (gh != 0) {
            unsigned int link;
            unsigned int ot_next;
#if defined(VERSION_US) || defined(VERSION_EU)
            p->y = y + ((w1 >> 8) & 0xff) - 4;
#else
            p->y = y + ((w1 >> 8) & 0xff);
#endif
            p->w = (w0 >> 16) & 0xff;
            link = (unsigned int)p << 8;
            p->tag = 0x04000000;
            p->color = color;
            p->x = x;
            p->h = gh;
            p->uv = w0;
            p->tpage = clut;
            __asm__ volatile("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(cur_ot));
            __asm__ volatile("swl %0, 2(%1)" : : "r"(link), "r"(cur_ot) : "memory");
            __asm__ volatile("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");
            p++;
        }
        row = kerns[c];
        next = *++s;
#if defined(VERSION_US) || defined(VERSION_EU)
        idx = ((unsigned char)next) >> 3;
#else
        idx = next >> 3;
#endif
        shift = next & 7;
        kern = (row[idx] >> (shift << 2)) & 0xf;
        x1 = x + 1;
        x = x1 + ((int)((w1 >> 16) & 0xff) - kern);
        c = next;
    }
    g_gtend_prim_buf_cur = (unsigned int *)p;
}
