/* Upload the glyph cache's pixels to its VRAM rectangle and empty the cache. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "glyph_cache.h"
#include "gtmenu_internal.h"

void glyph_cache_flush(MenuGlyphCache *cache)
{
    int pool;

    DrawSync(0);
    LoadImage((RECT *)&cache->uBase, (u_long *)cache->pixels);
    pool = cache->entry_pool;
    cache->root = 0;
    *(int *)&cache->x = 0;
    cache->next = (void *)pool;
}
