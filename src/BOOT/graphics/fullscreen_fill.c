#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "../boot_internal.h"

static RECT k_boot_fullscreen_rect = { 0, 0, 640, 480 };

int add_fullscreen_fill(unsigned int *ot, int color)
{
    return add_fill_quad(ot, &k_boot_fullscreen_rect, color);
}

int g_boot_cd_result;
int s_boot_pad_fullscreen_fill;
