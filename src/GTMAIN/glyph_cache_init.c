#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "kanji_glyph_cache.h"
#include "gtmain_internal.h"
#include "texture_cache.h"

extern RECT g_gtmain_glyph_cache_vram_rect;

void init_glyph_cache(void)
{
    struct TextureCache *cache;

    glyph_cache_reset(&g_gtmain_text_glyph_cache);
    cache = &g_gtmain_text_glyph_cache;
    g_gtmain_text_glyph_cache.next = cache->pool;
    g_gtmain_text_glyph_cache.entries = cache->pool;
    cache->pixels = cache->pool + sizeof(cache->pool);
    g_gtmain_text_glyph_cache.clut = 0x114;
    g_gtmain_text_glyph_cache.tpage = 0x220;
    glyph_cache_set_rect(cache, (GlyphVramRect *)&g_gtmain_glyph_cache_vram_rect);
    g_gtmain_text_glyph_cache.color = 0x02c0c0c0;
}
