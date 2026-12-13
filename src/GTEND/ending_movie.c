/* The ending movie: set up the movie player, open the ending's stream, step
   frame decoding, and tell the display which frame area holds a finished frame. */
#include "movie.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "gtend_internal.h"

enum {
    ENDING_MOVIE_READY = 0,
    ENDING_MOVIE_BUSY = 1,
    ENDING_MOVIE_DONE = 2
};

unsigned int g_gtend_movie_frame_count = 1;
int g_gtend_ending_done = 0;
RECT k_gtend_clear_screen_rect = { 0, 0, 640, 480 };

static int g_gtend_movie_display_buf;
static int movie_area;

extern char g_gtend_movie_show_delay;
extern void *g_gtend_movie_ring_bufs[4];
extern Movie g_gtend_movie_work;
extern char *g_gtend_movie_slice_buf;
extern void *g_gtend_movie_rl_buf;
extern char g_gtend_movie_frame_ready;
extern int g_gtend_movie_vsync;
extern char g_gtend_movie_play[];
extern Movie *g_gtend_active_movie_ctx_buf;
extern short k_gtend_movie_vram_coords[][2];

void stream_dat_select_movie(int movie);
void movie_init(Movie *movie, int is24);
void movie_set_ring(int capacity, u_long **frames);
void movie_set_rl_buffers(u_long *buf0, u_long *buf1);
void movie_set_slice_buffers(int buf0, int buf1);
void movie_start(void);
void movie_stop(void);

static void ending_movie_frame_ready(void)
{
    if (++g_gtend_movie_display_buf == 2) {
        g_gtend_movie_display_buf = 0;
    }
    g_gtend_movie_frame_ready = 1;
    g_gtend_movie_frame_count++;
}

void ending_movie_init(void)
{
    int rl;
    int slices;

    g_gtend_movie_play[0] = 0;
    movie_init(&g_gtend_movie_work, 0);
    g_gtend_active_movie_ctx_buf->slice.callback = ending_movie_frame_ready;
    movie_set_ring(4, g_gtend_movie_ring_bufs);
    rl = g_gtend_movie_rl_buf;
    movie_set_rl_buffers(rl, rl + 0x20000);
    slices = g_gtend_movie_slice_buf;
    movie_set_slice_buffers(slices, slices + 0x1400);
}

int ending_movie_ready_frame(void)
{
    if (g_gtend_movie_frame_ready && g_gtend_movie_play[0]) {
        if (g_gtend_movie_show_delay <= 0) {
            return g_gtend_movie_display_buf;
        }
        g_gtend_movie_show_delay--;
        return -1;
    }
    return -1;
}

void ending_movie_open(int movie)
{
    char *play = g_gtend_movie_play;

    play[0] = 1;
    play[1] = 0xf;
    g_gtend_movie_show_delay = 2;
    g_gtend_movie_frame_ready = 0;
    g_gtend_movie_display_buf = 0;
    movie_area = 1;
    stream_dat_select_movie(movie & 0xff);
    g_gtend_movie_vsync = VSync(-1);
}

void ending_movie_begin(void)
{
    g_gtend_movie_frame_count = 1;
    movie_start();
}

void ending_movie_update(void)
{
    char *play = g_gtend_movie_play;

    if (play[0] != 0) {
        if (play[1] > 0) {
            play[1]--;
            if (play[1] == 0) {
                ending_movie_begin();
            }
        } else {
            switch (movie_poll_status()) {
            case ENDING_MOVIE_READY:
                movie_decode_and_kick(k_gtend_movie_vram_coords[movie_area][0], k_gtend_movie_vram_coords[movie_area][1]);
                movie_area++;
                if (movie_area == 2) {
                    movie_area = 0;
                }
                break;
            case ENDING_MOVIE_BUSY:
                VSync(-1);
                break;
            case ENDING_MOVIE_DONE:
                break;
            }
            g_gtend_movie_vsync = VSync(-1);
        }
    }
}

void movie_request_stop(void)
{
    g_gtend_movie_play[0] = 0;
    movie_stop();
}

void movie_close(void)
{
    movie_detach_callbacks();
    do {
    } while (cd_check_xa_status(0) != 0);
}
