#include "gt_config.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libapi.h>

#include "kanji_glyph_cache.h"
#include "gtmenu_internal.h"
#include "gt_render.h"

extern unsigned char *glyph_cache_lookup(MenuGlyphCache *cache, unsigned short code, int *u, int *v);
extern void glyph_expand_1bpp_4bpp(unsigned int *dst, const unsigned short *src, unsigned int colors, int stride);
extern void glyph_rasterize_4bpp(unsigned char *dst, const unsigned short *src, int stride);

void draw_glyph_16(MenuGlyphCache *cache, unsigned short code, P_TAG *ot,
                   unsigned int xy, unsigned int size)
{
    int u, v;
    unsigned char *bitmap;
    POLY_FT4 *p;
    unsigned int uv, texture, color;
    int x, y, w, h, x1, y1, w1;
    unsigned int next, tag;
    int inset;

    bitmap = glyph_cache_lookup(cache, code, &u, &v);
    if (bitmap)
        glyph_expand_1bpp_4bpp((unsigned int *)bitmap, (const unsigned short *)Krom2RawAdd2(code), cache->palette, cache->stride);

    color = cache->color | 0x2c000000;
    x = (short)xy;
    w = size << 16;
    w >>= 16;
    y = xy >> 16;
    h = (size >> 16) - 1;
    w1 = w - 1;
    uv = ((v & 255) << 8) | (u & 255);
    texture = cache->tex.word;
    texture += (u & 0xf00) << 8;
    texture += (v & 0x100) << 12;
    p = (POLY_FT4 *)g_gpu_pkt_ptr;
    g_gpu_pkt_ptr = (unsigned int *)(p + 1);
    tag = (unsigned int)((unsigned long)p << 8);
    LWL_OFF(next, ot, 2);
    SWL_OFF(tag, ot, 2);
    SWL_OFF(next, p, 2);
    p->clut = texture;
    setlen(p, 9);
    *(unsigned int *)&p->r0 = color;
    p->tpage = texture >> 16;
    inset = cache->inset;
    x1 = x + w1;
    p->y0 = y;
    p->y1 = y;
    y1 = y + h;
    p->x1 = x1;
    p->x2 = x;
    p->y2 = y1;
    p->x3 = x1;
    p->y3 = y1;
    *(unsigned short *)&p->u1 = uv + 15;
    *(unsigned short *)&p->u0 = uv;
    *(unsigned short *)&p->u2 = uv + 0xf00;
    *(unsigned short *)&p->u3 = uv + 0xf0f;
    x += inset;
    p->x0 = x;
}

void draw_glyph_12(MenuGlyphCache *cache, unsigned short code, P_TAG *ot,
                   unsigned int xy, unsigned int size)
{
    int u, v;
    unsigned char *bitmap;
    PolyFT4Packed *p;
    unsigned int uv, texture, color;
    int x, y, w, h;
    unsigned int next, tag;
    int inset;

    bitmap = glyph_cache_lookup(cache, code, &u, &v);
    if (bitmap)
        glyph_rasterize_4bpp(bitmap, (const unsigned short *)Krom2RawAdd2(code), cache->stride);

    color = cache->color | 0x2c000000;
    x = (short)xy;
    w = (short)size;
    y = xy >> 16;
    h = size >> 16;
    uv = ((v & 255) << 8) | (u & 255);
    texture = cache->tex.word;
    texture += (u & 0xf00) << 8;
    texture += (v & 0x100) << 12;
    p = (PolyFT4Packed *)g_gpu_pkt_ptr;
    g_gpu_pkt_ptr = p + 1;
    tag = (unsigned int)((unsigned long)p << 8);
    LWL_OFF(next, ot, 2);
    SWL_OFF(tag, ot, 2);
    SWL_OFF(next, p, 2);
    p->s.clut = texture;
    setlen(p, 9);
    p->w.rgb0 = color;
    p->s.tpage = texture >> 16;
    inset = cache->inset;
    w = x + (short)size;
    p->s.y0 = y;
    p->s.y1 = y;
    p->s.x1 = w;
    p->s.x2 = x;
    p->s.y2 = y + h;
    p->s.x3 = w;
    p->s.y3 = y + h;
    p->w.uv1 = uv + 12;
    p->w.uv0 = uv;
    p->w.uv2 = uv + 0xc00;
    p->w.uv3 = uv + 0xc0c;
    x += inset;
    p->s.x0 = x;
}
