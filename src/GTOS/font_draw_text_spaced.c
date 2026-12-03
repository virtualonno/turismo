#include "font_glyph.h"
#include "gtos_internal.h"
/* Proportional bitmap text: glyph sprites linked into an ordering table entry,
   advanced by each glyph's width, its kerning against the next and a spacing. */

static void font_draw_string_spaced(BitmapFontState *font, void *ot, int x, int y, char *text, int spacing)
{
    void *head;
    GlyphPacket *packet;
    GlyphPair *glyphs;
    unsigned int **kern;
    unsigned int color;
    int code;
    unsigned short tpage;

#if defined(VERSION_US) || defined(VERSION_EU)
    y -= 4;
#endif
    head = add_tpage((unsigned short *)font, ot);
    packet = (GlyphPacket *)g_gtos_gpu_pkt_ptr;
    glyphs = font->glyphs;
    kern = font->kerns;
    color = font->color;
    code = *text;
    tpage = font->clut;
    while (code != 0) {
        unsigned int uvSize, metrics, height;
        int next, idx, shift, adj;
#if defined(VERSION_US) || defined(VERSION_EU)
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
            sh = (unsigned int)packet << 8;
            __asm__ volatile("lwl %0, 0(%1)" : "=r"(link) : "r"((char *)head + 2));
            __asm__ volatile("swl %0, 2(%1)" : : "r"(sh), "r"(head) : "memory");
            __asm__ volatile("swl %0, 0(%1)" : : "r"(link), "r"((char *)packet + 2) : "memory");
            packet++;
        }
#if defined(VERSION_US) || defined(VERSION_EU)
        text++;
        next = *text;
        idx = ((unsigned char)next) >> 3;
        shift = (next & 7) << 2;
        adj = (kern[code][idx] >> shift) & 0xf;
#else
        next = *(signed char *)++text;
        idx = next >> 3;
        shift = (next & 7) << 2;
        adj = (kern[code][idx] >> shift) & 0xf;
#endif
        x += ((metrics >> 16) & 0xff) - adj + spacing;
        code = next;
    }
    g_gtos_gpu_pkt_ptr = (unsigned int *)packet;
}

int draw_text_kerned(int ot, int x, int y, int text, int spacing)
{
    font_draw_string_spaced((BitmapFontState *)g_gtos_font_state, (void *)ot, x, y, (char *)text, spacing);
}

/* Bitmap font: width of a string drawn with extra spacing between characters. */
int font_string_width_gtos(int font, char *s);

int font_text_width_spaced(int font, char *str, int spacing)
{
    int len;
    char *p;

    len = 0;
    if (*str != 0) {
        p = str;
        do {
            ++p;
            ++len;
        } while (*p != 0);
    }
    return font_string_width_gtos(font, str) + len * (spacing - 1);
}
