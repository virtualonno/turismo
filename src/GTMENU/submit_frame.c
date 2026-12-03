#include "glyph_cache.h"
#include "gtmenu_internal.h"

void gtmenu_submit_frame(void)
{
    int vram_cache;

    vram_cache = get_kanji_vram_cache();
    glyph_cache_flush((MenuGlyphCache *)vram_cache);
}
