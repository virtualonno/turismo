#include "texture_cache.h"
#include "gt_crt.h"
#include "kanji_glyph_cache.h"
#include "gtmain_internal.h"

/* Clears a glyph cache's header and sets its default colour. */

void glyph_cache_reset(struct TextureCache *cache)
{
    crt_memset(cache, 0, 0x30);
    cache->color = 0x808080;
    cache->palette = 0xf;
}

/* Give a kanji glyph cache its VRAM area and derive its texture page and row stride. */

void glyph_cache_set_rect(MenuGlyphCache *cache, GlyphVramRect *area)
{
    unsigned short x = area->x;
    unsigned short y = area->y;
    unsigned short w = area->w;
    unsigned short h = area->h;
    cache->x = 0;
    cache->y = 0;
    w &= 0xfffe;
    cache->vram.rect.w = w;
    cache->vram.rect.x = x;
    cache->vram.rect.y = y;
    cache->vram.rect.h = h;
    cache->width = w << 2;
    cache->height = h;
    cache->tex.bits.tpage_x = x >> 6;
    cache->tex.bits.tpage_y = y >> 8;
    cache->stride = (short)w >> 1;
}
