/* Uploads a glyph cache's pixels to its VRAM area and empties the cache. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "kanji_glyph_cache.h"
#include "gtmain_internal.h"

void glyph_cache_flush(MenuGlyphCache *cache)
{
    void *entries;

    DrawSync(0);
    LoadImage((RECT *)&cache->uBase, (u_long *)cache->pixels);
    entries = (void *)cache->entry_pool;
    cache->root = 0;
    *(int *)&cache->x = 0;
    cache->next = entries;
}
asm("\t.globl\tglyph_cache_flush_gtos\nglyph_cache_flush_gtos = glyph_cache_flush\n");
