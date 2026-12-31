/* Clears a kanji glyph cache and sets the colour and palette index its
   glyphs are drawn with. */
#include "font/kanji_glyph_cache.h"
#include "gt_crt.h"
#include "../gtmenu_internal.h"
#include "font/font_decls.h"

void glyph_cache_init(MenuGlyphCache *cache)
{
    crt_memset(cache, 0, sizeof(MenuGlyphCache));
    cache->color = 0x808080;
    cache->palette = 0xf;
}

/* Give a kanji glyph cache its VRAM area: the area's origin and size, the texture page that
   holds it, and its width in 4-bit texels. */

#include "font/glyph_cache_set_rect.inc"
