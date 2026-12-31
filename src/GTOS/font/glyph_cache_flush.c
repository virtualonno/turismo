#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gt_crt.h"
#include "font/kanji_glyph_cache.h"
#include "graphics/texture_cache_def.h"
/* Glyph cache: uploads its pixels to VRAM and empties it (entry tree, node pool and cursor). */

struct GlyphCache {
    void *pixels;
    int entry_pool;
    int root;
    int next;
    RECT rect;
    unsigned char pad_0[4];
    int used;
    unsigned char pad_1[4];
    unsigned int color;
    int palette;                    /* two 4bpp pixel values, in bits 0-3 and 16-19 */
};

void glyph_cache_flush(MenuGlyphCache *cache_in)
{
    struct GlyphCache *cache = (struct GlyphCache *)cache_in;
    int pool;

    DrawSync(0);
    LoadImage(&cache->rect, cache->pixels);
    pool = cache->entry_pool;
    cache->root = 0;
    cache->used = 0;
    cache->next = pool;
}

/* Glyph cache: clears a cache's header and sets its default colour and palette. */

void glyph_cache_reset(struct TextureCache *cache)
{
#include "font/glyph_cache_reset.inc"
}
