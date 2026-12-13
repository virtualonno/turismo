#include "texture_cache.h"
#include "gt_crt.h"
#include "kanji_glyph_cache.h"
#include "gtmain_internal.h"

/* Clears a glyph cache's header and sets its default colour. */

void glyph_cache_reset(struct TextureCache *cache)
{
#include "glyph_cache_reset.inc"
}

/* Give a kanji glyph cache its VRAM area and derive its texture page and row stride. */

#include "glyph_cache_set_rect.inc"
