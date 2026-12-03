/* Clears a kanji glyph cache and sets the colour and palette index its
   glyphs are drawn with. */
#include "glyph_cache.h"
#include "gt_crt.h"


void glyph_cache_init(MenuGlyphCache *cache)
{
    crt_memset(cache, 0, sizeof(MenuGlyphCache));
    cache->color = 0x808080;
    cache->palette = 0xf;
}
