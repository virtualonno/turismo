#include "cd_load.h"
#include "cd_toc.h"
#include "ordering_table.h"
#include "boot_internal.h"

static int k_boot_splash_stage_sentinel[4] = {
    0,
    (int)draw_splash_page0,
    (int)draw_splash_page1,
    0,
};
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

int splash_is_done(void)
{
    if ((k_boot_splash_stage_sentinel + 1)[g_boot_splash_stage_idx] == 0 && g_boot_splash_frame_timer >= 34) {
        return 1;
    }
    return 0;
}

struct OtPool g_boot_ot_pool_state;
struct Toc g_boot_cd_toc_entries[104];
