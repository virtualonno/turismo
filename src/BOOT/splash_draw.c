#include "cd_load.h"
#include "ordering_table.h"
#include "boot_internal.h"

static int k_boot_splash_stage_sentinel[4] = {
    0,
    (int)draw_splash_page0,
    (int)draw_splash_page1,
    0,
};
asm("\t.globl\tk_boot_splash_draw_stages\nk_boot_splash_draw_stages = k_boot_splash_stage_sentinel + 4\n");
int g_boot_splash_stage_idx = 0;
int g_boot_splash_frame_timer = 0;

void splash_draw(void)
{
    int a = g_boot_splash_frame_timer;
    int alpha;
    int idx;

    if (a >= 30) {
        a = 0;
    } else {
        a = (a << 7) / 30;
    }
    alpha = 128 - a;
    idx = g_boot_splash_stage_idx;
    splash_crossfade(k_boot_splash_stage_sentinel[idx], k_boot_splash_stage_sentinel[idx + 1], alpha);
}

void splash_update(void)
{
    cd_load_poll();
    switch (++g_boot_splash_frame_timer) {
    case 30:
        g_boot_splash_stage_idx++;
        break;
    case 150:
        g_boot_splash_frame_timer = 0;
        break;
    }
}

extern int k_boot_splash_draw_stages[3];

int splash_is_done(void)
{
    if (k_boot_splash_draw_stages[g_boot_splash_stage_idx] == 0 && g_boot_splash_frame_timer >= 34) {
        return 1;
    }
    return 0;
}

struct OtPool g_boot_ot_pool_state;
unsigned char g_boot_cd_toc_entries[104][2];
