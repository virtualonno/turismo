#include "gt_config.h"
#include "font_glyph.h"
#include "gtmain_internal.h"
#include "gt_render.h"

static void font_draw_text_spaced(BitmapFontState *font, void *ot, int x, int y, char *text, int spacing)
{
    void *head;
    GlyphPacket *packet;
    GlyphPair *glyphs;
    unsigned int **kern;
    unsigned int color;
    int code;
    unsigned short tpage;

#if GT_LOCALE_WEST
    y -= 4;
#endif
    head = font_emit_tpage((unsigned short *)font, ot);
    packet = (GlyphPacket *)g_gpu_pkt_ptr;
    glyphs = font->glyphs;
    kern = font->kerns;
    color = font->color;
    code = *text;
    tpage = font->clut;
    while (code != 0) {
        unsigned int uvSize, metrics, height;
        int next, idx, shift, adj;
#if GT_LOCALE_WEST
        code &= 0xff;
#endif
        uvSize = glyphs[code].w0;
        metrics = glyphs[code].w1;
        height = uvSize >> 24;
        if (height != 0) {
            unsigned int link;
            unsigned int sh;
            packet->tag = 0x04000000;
            packet->y = y + ((metrics >> 8) & 0xff);
            packet->w = (uvSize >> 16) & 0xff;
            packet->color = color;
            packet->x = x;
            packet->h = height;
            packet->uv = uvSize;
            packet->tpage = tpage;
            sh = (unsigned int)((unsigned long)packet << 8);
            __asm__ volatile("lwl %0, 0(%1)" : "=r"(link) : "r"((char *)head + 2));
            SWL_OFF(sh, head, 2);
            __asm__ volatile("swl %0, 0(%1)" : : "r"(link), "r"((char *)packet + 2) : "memory");
            packet++;
        }
        FONT_SPACED_KERN_STEP(text, next, idx, shift, adj, kern, code);
        x += ((metrics >> 16) & 0xff) - adj + spacing;
        code = next;
    }
    g_gpu_pkt_ptr = packet;
}

void draw_spaced_text(void *ot, int x, int y, const char *text, int spacing)
{
    font_draw_text_spaced(&g_gtmain_font_state, ot, x, y, (char *)text, spacing);
}

