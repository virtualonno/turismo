#ifndef DRAW_GLYPH_H
#define DRAW_GLYPH_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libapi.h>
#include "kanji_glyph_cache.h"

extern void draw_glyph_12(MenuGlyphCache *cache, unsigned short code, P_TAG *ot,
                   unsigned int xy, unsigned int size);
extern void draw_glyph_16(MenuGlyphCache *cache, unsigned short code, P_TAG *ot,
                   unsigned int xy, unsigned int size);

#endif
