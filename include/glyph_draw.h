#ifndef GLYPH_DRAW_H
#define GLYPH_DRAW_H

#include <sys/types.h>
#include <libapi.h>
#include <libgte.h>
#include <libgpu.h>
#include "../src/GTOS/gtos_internal.h"

extern void glyph_draw(MenuGlyphCache *cache, unsigned short code, P_TAG *ot,
                   unsigned int xy, unsigned int size);

#endif
