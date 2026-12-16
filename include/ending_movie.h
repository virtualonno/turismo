#ifndef ENDING_MOVIE_H
#define ENDING_MOVIE_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>

extern unsigned int g_gtend_movie_frame_count;
extern RECT k_gtend_clear_screen_rect;
extern void movie_request_stop(void);

#endif
