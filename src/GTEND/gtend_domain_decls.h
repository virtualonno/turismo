#ifndef GT_GTEND_DOMAIN_DECLS_H
#define GT_GTEND_DOMAIN_DECLS_H

#include "ot_layer.h"
#include "frame_loop.h"
#include "font.h"

extern void credits_draw_text(OtLayer *layer);
extern void credits_roll(OtLayer *layer);
extern FrameLoop *g_gtend_active_frame_loop;
extern int g_gtend_credits_color_titles;
extern int g_gtend_frame_loop_vsync_total;
extern int g_gtend_frame_vblank_count;
extern void font_load_atlas(FontState *font, unsigned int page, unsigned char *src);

#endif
