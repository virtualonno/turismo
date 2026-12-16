#ifndef FADE_DRAW_H
#define FADE_DRAW_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>

extern void fade_to_black(void);
extern short g_gtos_movie_decode_vram_xy[4][2];
extern RECT g_gtos_movie_disp_rects[4];

#endif
