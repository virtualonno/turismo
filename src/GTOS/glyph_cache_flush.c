#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gt_crt.h"
/* Glyph cache: uploads its pixels to VRAM and empties it (entry tree, node pool and cursor). */

struct GlyphCache {
    void *pixels;
    int entry_pool;
    int root;
    int next;
    RECT rect;
    int before_used_padding;
    int used;
    int before_color_padding;
    unsigned int color;
    int palette;                    /* two 4bpp pixel values, in bits 0-3 and 16-19 */
};

int glyph_cache_flush_gtos(struct GlyphCache *cache)
{
    int pool;

    DrawSync(0);
    LoadImage(&cache->rect, cache->pixels);
    pool = cache->entry_pool;
    cache->root = 0;
    cache->used = 0;
    cache->next = pool;
    return pool;
}

/* Glyph cache: clears a cache's header and sets its default colour and palette. */


void glyph_cache_init_gtos(struct GlyphCache *cache)
{
    crt_memset(cache, 0, 0x30);
    cache->color = 0x808080;
    cache->palette = 0xf;
}
