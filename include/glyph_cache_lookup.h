#ifndef GLYPH_CACHE_LOOKUP_H
#define GLYPH_CACHE_LOOKUP_H

#include "kanji_glyph_cache.h"

extern unsigned char *glyph_cache_lookup(MenuGlyphCache *cache, unsigned short code, int *u, int *v);

#endif
