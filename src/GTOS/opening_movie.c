#include "gt_config.h"
#include "gt_ui_manifests.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtos_internal.h"
#include "gt_crt.h"
#include <libetc.h>
#include "vsync_node.h"
#include "heap.h"
#include "movie.h"
#include "region.h"

static DISPENV g_gtos_intro_dispenvs[4];
static short g_gtos_intro_disp_idx;
static short g_gtos_intro_decode_idx;
static short g_gtos_intro_flip_pending;
static short g_gtos_intro_vsync_ticks;

void opening_movie_flip_disp(void)
{
    PutDispEnv(&g_gtos_intro_dispenvs[g_gtos_intro_disp_idx]);
    disp_set_mask(1);
    g_gtos_intro_disp_idx++;
    if (g_gtos_intro_disp_idx == 4) {
        g_gtos_intro_disp_idx = 0;
    }
    g_gtos_intro_flip_pending = 0;
    g_gtos_intro_vsync_ticks = 0;
}

#if GT_LOCALE_EU
void intro_movie_hook_eu(void)
{
}
#endif

void opening_movie_flip_disp(void);

#if !GT_LOCALE_EU

void opening_movie_vsync(void)
{
    if (++g_gtos_intro_vsync_ticks >= 2 && g_gtos_intro_flip_pending < g_gtos_movie_ready_frame_count) {
        --g_gtos_movie_ready_frame_count;
        opening_movie_flip_disp();
    }
}
#endif

volatile short g_gtos_movie_ready_frame_count = 0;

void opening_movie_frame_ready(void)
{
    g_gtos_movie_ready_frame_count = g_gtos_movie_ready_frame_count + 1;
    (void) g_gtos_movie_ready_frame_count;
#if GT_LOCALE_EU
    g_gtos_movie_ready_frame_count = 0;
    opening_movie_flip_disp();
#endif
}

void vram_clear_screen(void)
{
    RECT rect;
    int row;
    u_long line_buf[720];

    crt_memset(line_buf, 0, sizeof(line_buf));
    DrawSync(0);
    for (row = 0; row < 480; row++) {
        rect.x = 0;
        rect.y = row;
        rect.w = 960;
        rect.h = 1;
        LoadImage(&rect, line_buf);
        DrawSync(0);
    }
}

/* Display blanking: turns the display off after the next vertical blank and clears VRAM. */

void display_blank_and_clear(void)
{
    VSync(0);
    disp_set_mask(0);
    vram_clear_screen();
}

#if GT_LOCALE_WEST
int rng_next(int);
extern int g_gtos_frame_lcg_rng_seed;
#endif

int opening_movie_check_skip(void)
{
    GtosControllerInputState *pad;

    gtos_pad_update();
    pad = (GtosControllerInputState *)read_pad0_state();
#if GT_LOCALE_WEST
    rng_next((int)&g_gtos_frame_lcg_rng_seed);
#endif
    if (pad->pressed & 8) {
        return 1;
    }
    return 0;
}

typedef struct {
    unsigned char pad_0[80];
    char *buffers[2];
} BufferConfig;

typedef struct {
    unsigned char pad_1[52];
    void (*callback)(void);
} MenuState;

extern RECT g_gtos_movie_disp_rects[4];
extern short g_gtos_movie_decode_vram_xy[4][2];
extern char g_gtos_intro_movie_buf1[];
extern char g_gtos_intro_movie_ring_pool[];

#if GT_LOCALE_EU
void intro_movie_hook_eu(void);
#else
void opening_movie_vsync(void);
#endif
void movie_init(Movie *movie, int is24);
void movie_set_ring(int capacity, u_long **frames);
void movie_set_rl_buffers(u_long *buf0, u_long *buf1);
void vsync_cb_register(VSyncNode *);

void play_opening_movie(void)
{
    VSyncNode node;
    BufferConfig config;
    unsigned int packets[2][3072];
    int count;
    char *base;
    char **buffers;
    int i;
    int time;

#if GT_LOCALE_US
    config.buffers[0] = g_gtos_us_shared_scratch_buf;
#elif GT_LOCALE_EU
    config.buffers[0] = g_gtos_eu_shared_scratch_buf;
#else
    config.buffers[0] = g_gtos_jp_shared_scratch_buf;
#endif
    config.buffers[1] = g_gtos_intro_movie_buf1;
#if GT_LOCALE_EU
    node.fn = intro_movie_hook_eu;
#else
    node.fn = opening_movie_vsync;
#endif
    node.prio = 0;
    vsync_cb_register(&node);
    count = OPENING_MOVIE_RING_COUNT;
    base = g_gtos_intro_movie_ring_pool;
    buffers = __builtin_alloca(count * sizeof(*buffers));
    for (i = 0; i < 4; i++) {
        SetDefDispEnv(&g_gtos_intro_dispenvs[i], g_gtos_movie_disp_rects[i].x, g_gtos_movie_disp_rects[i].y,
                     g_gtos_movie_disp_rects[i].w, g_gtos_movie_disp_rects[i].h);
        g_gtos_intro_dispenvs[i].isrgb24 = 1;
#if !GT_LOCALE_EU
        g_gtos_intro_dispenvs[i].isinter = 1;
#endif
    }
    movie_init((int)&config, 1);
    ((MenuState *)g_gtos_mdec_work_ptr)->callback = opening_movie_frame_ready;
    for (i = 0; i < count; i++) {
        buffers[i] = base + i * 8064;
    }
    movie_set_ring(count, (int)buffers);
    movie_set_rl_buffers((int)config.buffers[0], (int)config.buffers[1]);
    movie_set_slice_buffers((int)packets[0], (int)packets[1]);
    movie_select_clip(10);
    reset_pad();
    display_blank_and_clear();
    while (disc_check_step() != 0) {
    }
    cd_set_mode(128);
    movie_start();
    g_gtos_movie_ready_frame_count = 0;
    g_gtos_intro_decode_idx = 0;
    g_gtos_intro_disp_idx = 0;
    g_gtos_intro_flip_pending = 1;
    time = VSync(-1);
    for (;;) {
        switch (movie_poll_status()) {
        case 0:
            if (opening_movie_check_skip()) {
                break;
            }
            if (g_gtos_movie_ready_frame_count < 3) {
                movie_decode_then_vlc(g_gtos_movie_decode_vram_xy[g_gtos_intro_decode_idx][0], g_gtos_movie_decode_vram_xy[g_gtos_intro_decode_idx][1] + OPENING_MOVIE_DECODE_Y_OFF);
                if (++g_gtos_intro_decode_idx == 4) {
                    g_gtos_intro_decode_idx = 0;
                }
            }
            time = VSync(-1);
            continue;
        case 1:
            if (VSync(-1) - time >= FPS_FULL * 5) {
                break;
            }
            continue;
        case 2:
        case 3:
            break;
        default:
            time = VSync(-1);
            continue;
        }
        break;
    }
    movie_abort();
    display_blank_and_clear();
#if GT_LOCALE_JP
    heap_free(base);
#endif
    vsync_cb_unregister(&node);
}
