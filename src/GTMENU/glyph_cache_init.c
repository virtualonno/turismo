/* Clears a kanji glyph cache and sets the colour and palette index its
   glyphs are drawn with. */
#include "kanji_glyph_cache.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"

void glyph_cache_init(MenuGlyphCache *cache)
{
    crt_memset(cache, 0, sizeof(MenuGlyphCache));
    cache->color = 0x808080;
    cache->palette = 0xf;
}

/* Give a kanji glyph cache its VRAM area: the area's origin and size, the texture page that
   holds it, and its width in 4-bit texels. */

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
