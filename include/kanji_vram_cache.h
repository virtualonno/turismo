#ifndef KANJI_VRAM_CACHE_H
#define KANJI_VRAM_CACHE_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

extern void init_kanji_vram_cache(RECT *rect, unsigned int clut_xy);

#endif
