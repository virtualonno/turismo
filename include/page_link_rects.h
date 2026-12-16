#ifndef PAGE_LINK_RECTS_H
#define PAGE_LINK_RECTS_H

#include <sys/types.h>
#include <libgte.h>
#include <libapi.h>
#include <libgpu.h>

extern void draw_cached_glyph(unsigned short code, P_TAG *ot, unsigned int xy, unsigned int size, int mode);
extern int rect_contains_point(RECT r, short px, short py);

#endif
