#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "gtos_internal.h"

int fade_frame = 0;

static RECT g_gtos_screen_clear_rect = { 0, 0, 640, 480 };
RECT g_gtos_movie_disp_rects[4] = {
    { 0, 0, 320, 240 },
    { 0, 240, 320, 240 },
    { 480, 0, 320, 240 },
    { 480, 240, 320, 240 },
};
short g_gtos_movie_decode_vram_xy[4][2] = {
    { 0, 0 },
    { 0, 240 },
    { 320, 0 },
    { 320, 240 },
};
extern int g_gtos_fade_ot_ptr;
void *add_draw_mode(unsigned int *ot, unsigned short mode);
void *add_rect_f4(unsigned int *ot, unsigned int *rect, unsigned int color);

void fade_draw(void)
{
    unsigned int *ot;

    ot = add_draw_mode((unsigned int *)g_gtos_fade_ot_ptr, 0x40);
    add_rect_f4(ot, (unsigned int *)&g_gtos_screen_clear_rect, 0x2101010);
}

void fade_count(void)
{
    fade_frame += 1;
}

extern int fade_frame;

int fade_done(void)
{
    return fade_frame >= 36;
}

int fade_vsync(void)
{
    return VSync(0);
}
