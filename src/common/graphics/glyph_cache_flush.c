/* Uploads a glyph cache's pixels to its VRAM area and empties the cache. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "font/kanji_glyph_cache.h"

void glyph_cache_flush(MenuGlyphCache *cache)
{
    void *entries;

    DrawSync(0);
    LoadImage((RECT *)&cache->vram.rect, (u_long *)cache->pixels);
    entries = cache->entry_pool;
    cache->root = 0;
    *(int *)&cache->x = 0;
    cache->next = entries;
}
