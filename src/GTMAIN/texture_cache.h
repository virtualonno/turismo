#ifndef GTMAIN_TEXTURE_CACHE_H
#define GTMAIN_TEXTURE_CACHE_H

#include "graphics/texture_cache_def.h"

extern struct TextureCache g_gtmain_text_glyph_cache;

void glyph_cache_reset(struct TextureCache *cache);

#endif
