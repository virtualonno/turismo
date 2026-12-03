/* Glyph cache: places a cache's image at a VRAM area and derives its texture page,
   size in pixels and row stride. */
#include "kanji_glyph_cache.h"

void glyph_cache_set_rect(MenuGlyphCache *cache, GlyphVramRect *rect)
{
    unsigned short x = rect->x;
    unsigned short y = rect->y;
    unsigned short w = rect->w;
    unsigned short h = rect->h;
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
