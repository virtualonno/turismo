#ifndef GTOS_DISPLAY_H
#define GTOS_DISPLAY_H

/* The display record's global and the buffer a routine acts on. */
#include "graphics/disp_state.h"
#include "graphics/graphics_decls.h"

#define DISP_FRONT 0
#define DISP_BACK 1
#define DISP_BOTH 2

extern VideoModeInfo k_gtos_video_mode_presets[];
extern RECT car_display_bg_rect;

#endif
